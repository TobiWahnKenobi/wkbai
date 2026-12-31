// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once
#include <atomic>
#include <functional>
#include <deque>
#include <filesystem>
#include <mutex>
#include <memory>

#include <cstdint>
#include <map>
#include <vector>
#include "common.h"
#include "file.h"
#include "TimeManager.h"
#include "Order.h"
#include "GameObjectRef.h"
#include <unordered_set>
#include <unordered_map>
#include <set>
#include <atomic>
#include <string>
#include "MovementController.h"

struct RelayHost; // the host's spectator relay connection (ServerRelay.cpp)
#include "AIController.h"
#include "FormationController.h"
#include "ServerEnvironment.h"
#include "UnitHistory.h"
#include "Ministries.h"
#include "IntensityMaps.h"
#include "network.h"
#include "NetMaps.h"
#include <nlohmann/json.hpp>

struct GameSet;
struct GSFileParser;
struct GameObjBlueprint;
struct NetLink;
struct NetPacket;
struct NetPacketWriter;
struct Terrain;
struct ActionSequence;
struct Server;
struct Reaction;

struct ServerGameObject : SpecificGameObject<Server, ServerGameObject> {
	using Program = Server;

	bool deleted = false; ServerGameObject* nextDeleted = nullptr;

	OrderConfiguration orderConfig;
	std::unordered_set<const Reaction*> individualReactions;
	// ordered by object id (see CommonGameState::aliases)
	std::map<int, std::set<SrvGORef>> associates, associators;
	// when each associator registered this object ((category, associator id) -> Server::
	// associationSeq): WKB.exe keeps an object's associators in registration order and its
	// FINDER_ASSOCIATORS lists them so (Object_Finder_Associators, 0x446d40, walks a vector),
	// which ITEM_VALUE's first object depends on (0x465870: a guarding army's "My Attack Range"
	// FINDER_ASSOCIATORS "My Guarding Target": the army registered before its units). Saved in
	// the "associators" section, so a loaded game walks them as the live one did.
	std::map<std::pair<int, uint32_t>, uint64_t> associatorSeq;
	std::vector<SrvGORef> referencers;
	std::vector<uint32_t> seenObjects; // ids of the objects in sight range, sorted
	// a fingerprint of seenObjects (two sums of mixed ids): the same objects in range again are
	// seen as such without sorting them (lookForSightRangeEvents)
	uint64_t seenHashA = 0, seenHashB = 0;
	int sightBlock = -1; // its block in Server::sightBlocks, if it generates sight range events
	int sightSlot = -1; // its place in that block's list
	// loaded from a save: the first sight update only notes what is in range, without events
	// (WKB.exe's saves don't store what each object sees, and its units don't react to the
	// objects already around them after loading; wkbre2's did: on the Marjoria's Keep save the
	// human archers newly "saw" everyone nearby and formed an army against a spy)
	bool sightFromSave = false;
	std::set<std::pair<int, int>> zoneTiles;
	int clientIndex = -1;
	bool isMusicPlaying = false;
	float currentSpeed = 0.0f;
	// a formation member's share of its speed, set by its FormationController (forming up so that
	// everyone arrives at once, keeping pace while marching); only while it is in a formation
	float formationPace = 1.0f;
	MovementController movementController{ this };
	AIController aiController{ this };
	FormationController formationController{ this };
	Vector3 playerStartCameraPosition, playerStartCameraOrientation;
	// wkbai's unit history (UnitHistory; kills and buildingsDestroyed are CommonGameObject's):
	// who made it (OBJECT_CREATION's creator; a missile: who fired it), the troop credited with a
	// garrisoned building's missile, the unit that sent the last attack package and when, and a
	// garrisoned building's last troop credited (its shooters take turns)
	uint32_t creatorId = 0, creditId = 0, lastHitBy = 0, garrisonCredit = 0;
	float lastHitTime = -1.0f;
	// wkbai's peasant lodging (PeasantLodging.h): where the peasant is in its night or winter
	// (LodgeState: 0 none, going in, inside, waiting without a shelter, returning to work), and
	// the factor its walk to shelter and back is sped up by (1: none)
	uint8_t lodging = 0;
	float lodgeSpeed = 1.0f;

	ServerGameObject(uint32_t id, const GameObjBlueprint *blueprint) : SpecificGameObject<Server, ServerGameObject>(id, blueprint), orderConfig(this) {}

	void setItem(int index, float value);
	void setParent(ServerGameObject *newParent);
	void setPosition(const Vector3 &position);
	void setOrientation(const Vector3 &orientation);
	void setSubtypeAndAppearance(int new_subtype, int new_appearance);
	void setColor(int color);
	// startTime: when the animation began (< 0: now)
	void setAnimation(int animationIndex, bool isClamped = false, int synchronizedTask = -1, float startTime = -1.0f, float speed = 1.0f);
	void startMovement(const Vector3 &destination);
	void stopMovement();
	// the walk animation of the last movement, to go on with it when the next movement follows
	// at once (a formation member reaching its moving place stops and starts again)
	int lastWalkAnim = -1;
	float lastWalkAnimSpeed = 1.0f;
	float lastWalkAnimStart = 0.0f, lastWalkStop = -1.0f;
	void sendEvent(int evt, ServerGameObject *sender = nullptr);
	void associateObject(int category, ServerGameObject *associated);
	void dissociateObject(int category, ServerGameObject *associated);
	void clearAssociates(int category);
	void convertTo(const GameObjBlueprint *postbp);
	// removes what can be built upon (CAN_BE_BUILT_UPON: tree stumps) from the footprint's tiles
	void removeBuiltUponUnderFootprint(bool propsOnly = false);
	void setScale(const Vector3& scale);
	void terminate();
	void destroy();
	void updateFlags(int value);
	void disable();
	void enable();
	void setIndexedItem(int item, int index, float value);
	void startTrajectory(const Vector3& initPos, const Vector3& initVel, float startTime);
	void playSoundAtObject(int soundTag, ServerGameObject* target);
	void playSoundAtPosition(int soundTag, const Vector3& target);
	void playSpecialEffectAt(int sfxTag, const Vector3& position);
	void playSpecialEffectBetween(int sfxTag, const Vector3& position1, const Vector3& position2);
	void playAttachedSpecialEffect(int sfxTag, ServerGameObject* target);
	void setName(const std::string& name);
	void reportCurrentOrder(const OrderBlueprint* orderBp);
	void attachLoopingSpecialEffect(int sfxTag, const Vector3& position);
	void detachLoopingSpecialEffect(int sfxTag);
	void updateBuildingOrderCount(const OrderBlueprint* orderBp);
	void addCityRectangle(const CityRectangle& rectangle);
	void setBuildingSpawnedUnitOrderToTarget(int orderIndex, ServerGameObject* target);
	void setBuildingSpawnedUnitOrderToDestination(int orderIndex, Vector3 destination, Vector3 positionToFace = Vector3{ -1.0f, 0.0f, 0.0f });
	// the client message of the building's order for its spawned units (its owner's)
	void sendSpawnedUnitOrder(NetLink* link = nullptr) const; // to the owner, or to that link
	// where the spawned units' target was last (a rally point on a tree): when it is gone (felled),
	// the next spawned unit takes the nearest object there that the command accepts
	// (x < 0: none)
	Vector3 spawnedUnitTargetPlace = Vector3(-1.0f, 0.0f, 0.0f);

	void updatePosition(const Vector3 &newposition, bool events = false);
	void lookForSightRangeEvents();
	// lookForSightRangeEvents in three parts, for "parallelSight": the range (scripts: the
	// server's thread; <= 0 none), the scan and sort (no scripts, nothing changed: any thread)
	// and the events (the server's thread)
	struct SightScan { std::vector<uint32_t> found; uint64_t hashA = 0, hashB = 0; bool same = false; uint64_t candidates = 0; };
	float sightRange();
	void sightScan(float dist, SightScan& out) const;
	void sightEvents(SightScan& scan);
	// attack at will ("Become Aggressive"): idle with an enemy character in sight, "On Idle" again
	void wakeAggressiveIdle();
	void addZoneTile(int tx, int tz);
	void removeZoneTile(int tx, int tz);
	//void removeZoneTile(int tx, int tz);
	void updateSightRange();
	void updateOccupiedTiles(const Vector3& oldposition, const Vector3& oldorientation, const Vector3& newposition, const Vector3& neworientation);
	void removeIfNotReferenced();
	float computeSpeed();
	// the speed of its own: its movement equation (in a formation, the game set's "Formation ..."
	// one) and the weather, without a formation's pace
	float baseSpeed();
	void notifySubordinateRemoved();

	bool canAffordObject(const GameObjBlueprint* blueprint);
	void payObjectCost(const GameObjBlueprint* blueprint);
	void reclaimObjectCost(const GameObjBlueprint* blueprint);
};

struct Server : SpecificGameState<ServerGameObject, ProgramType::SERVER>
{
	using GameObject = ServerGameObject;
	static Server *instance;

	//GameSet *gameSet;

	uint32_t randomSeed;
	TimeManager timeManager;
	uint32_t nextUniqueId;

	//ServerGameObject *level;
	//std::map<uint32_t, ServerGameObject*> idmap;

	struct DelayedSequence {
		const ActionSequence* actionSequence;
		SrvGORef executor;
		std::vector<SrvGORef> selfs;
	};
	struct OverPeriodSequence {
		const ActionSequence* actionSequence;
		SrvGORef executor;
		float startTime, period;
		int numTotalExecutions, numExecutionsDone;
		std::vector<SrvGORef> remainingObjects;
	};
	std::multimap<game_time_t, DelayedSequence> delayedSequences;
	std::vector<OverPeriodSequence> overPeriodSequences;
	std::vector<OverPeriodSequence> repeatOverPeriodSequences;

	std::vector<std::string> chatMessages;

	std::vector<NetLink*> clientLinks;
	std::vector<SrvGORef> clientPlayerObjects;

	struct ClientInfo {
		std::string name; // the player name a guest gave in the lobby
		std::vector<std::string> lobbyRequests; // NETSRVMSG_LOBBY_REQUEST, for the lobby to handle
		SrvGORef lastStampdown;
		std::vector<SrvGORef> unitsForNewFormation;
		int loadingStage = 0; // NETSRVMSG_LOADING_STAGE, 0: none reported
		bool spectator = false; // it watches (NETCLIMSG_SPECTATOR): its orders are ignored
		// it gave the spectators' password, not the players': it may only watch (no place in the
		// lobby, none in a running game)
		bool watchOnly = false;
		bool refused = false; // turned away (NETCLIMSG_JOIN_REFUSED): the host disconnects it
		bool joinedRunning = false; // it joined the running game: sent its state and the places
		bool awaitingState = false; // it joined the running game: no broadcasts before its state
		bool cameWhileLocked = false; // connected while the lobby's Lock Server was on: refused
		std::string modManifest, modManifestParts; // its mods (NETSRVMSG_MOD_MANIFEST)
		// the build check: the challenge sent, the answer (NETSRVMSG_BUILD_ANSWER), a hello held
		// until the answer came (buildPolicy IDENTICAL)
		std::string buildChallenge, buildAnswer, pendingHello;
		bool buildAnswered = false;
		bool agent = false; // agent control on at this client (NETSRVMSG_AGENT_STATE)
		// the host's map (NetMaps.h): offered to it, what it said it has (NETSRVMSG_MAP_STATE,
		// NetMaps::State; -1 nothing yet), the parts being sent
		bool mapOffered = false;
		int mapState = -1;
		NetMaps::Sender mapSending;
		// its chat lines' budget (chatAllowed): lines it may send now, when it was counted (SDL ticks)
		float chatLines = 5.0f;
		uint64_t chatCountedAt = 0;
	};
	std::vector<ClientInfo> clientInfos;

	time_t lastSync;

	std::vector<std::tuple<ServerGameObject*, int, int>> postAssociations;
	// task targets read from a save game, set once all objects are loaded (a target can come later in the file)
	std::vector<std::pair<Task*, int>> postTaskTargets;
	// a save's AI work orders, registered in their order once all objects are loaded (their
	// cities come after the players): player, city id, unit finder, work order
	std::vector<std::tuple<ServerGameObject*, uint32_t, ObjectFinder*, const WorkOrder*>> postWorkOrders;

	ServerGameObject* objToDelete = nullptr, * objToDeleteLast = nullptr;

	Server();

	// Loads a wkbai save file (SaveFile.h), or an original save game or level (the world alone;
	// an older wkbai save's side files <save>.ai.txt, .env.txt, .paths.txt, .history.txt with it)
	void loadSaveGame(const char *filename);
	// loadSaveGame keeps each object's height as saved (a lockstep snapshot: the game as it was,
	// not put back on the ground as a save game normally is)
	bool exactPositions = false;
	// Writes the game to a save game file (a file system path, its folders are created) that
	// loadSaveGame reads back (ServerSave.cpp): a wkbai save file; a level (savingLevel), or any
	// save with saveOriginalFormat (or the setting "saveFormat": "original"), in the original's
	// format, with the side files
	bool saveGame(const char* filename);
	// the same save as wkbai's file (never the original's format: its side files), into `out`, not
	// on the disk (a lockstep host's snapshot for a joining guest: no wait for the disk while the
	// game is held)
	bool saveGameToMemory(std::string& out);
	bool saveGameTo(const char* filename, std::string* memory); // (the two above)
	bool saveOriginalFormat = false;
	// a save game's parts as loadSaveGame applies them: from a wkbai save file's sections, or an
	// original-format file and its side files (ServerSave.cpp)
	struct SaveParts {
		bool saveFile = false;
		std::string world, settings, environment, paths, history, movement, ai, discovered, intensity, treeMemory, naval, associators, ground, aiState, timing, tasks;
		// the indexed items (SET_INDEXED_ITEM): "<object> <index> <value> <item name>" a line each
		std::string indexed;
		// the AI Generals' files the game was played with (GameSet::aiGeneralFiles):
		// "<length> <name>" lines, each followed by the file's text
		std::string generals;
		// the mission played (mission.json compiled, Mission.h): Missions::SaveText's JSON
		std::string mission;
	};
	// the generals section's text, and back (name -> text)
	static std::string GeneralFilesText(const std::map<std::string, std::string>& files);
	static std::map<std::string, std::string> ReadGeneralFiles(const std::string& text);
	// The players' memory of the trees under the fog of war (FogOfWar's tree memory, the
	// treeMemory section): kept by each player's client on this machine, by player id, its text
	// as FogOfWar::treeMemoryText writes it; as saved until the client sends its own. Only for
	// what the server's own simulation never reads (a guest's memory stays on the guest).
	std::mutex treeMemoryMutex;
	std::map<uint32_t, std::string> treeMemory;
	void setTreeMemory(uint32_t player, std::string text);
	std::string getTreeMemory(uint32_t player);
	std::string treeMemorySaveText();
	void treeMemoryLoadText(const std::string& text);
	static SaveParts ReadSaveParts(const char* filename);
	// the walks going on, as a save keeps them (the movement section), and back
	std::string movementSaveText() const;
	void restoreMovements(const std::string& text);
	// what the game was loaded from, for saving
	std::string gameSetFile, mapFile;
	// GAME_TYPE: 4 in every shipped level, 1 in the original's skirmish saves (its Load Game
	// lists a file by it). Saving writes it; a game started from a level is saved as 1, and the
	// map editor saves levels as 4
	int gameType = 4;
	bool savingLevel = false;
	// the LANDSCAPE object's id (the original's level holds its MAP in one); 0: none read, a new
	// id on saving
	uint32_t landscapeId = 0;
	// NUM_HUMAN_PLAYERS as read: a level saved by the map editor lists them again
	std::vector<uint32_t> humanPlayerIds;
	// The Kingmaker campaign: CONQUER_LEVEL (the province is won, the game ends) and
	// UPDATE_USER_PROFILE (the USER object's items, kept in the campaign profile)
	std::atomic<bool> levelConquered = false;
	// CONQUER_LEVEL "<outcome>" (step 17.11): the outcome the level was won with ("" none), set
	// before levelConquered
	std::string levelOutcome;
	// the campaign's named flags (SET_CAMPAIGN_FLAG, CAMPAIGN_FLAG; step 17.11): the profile's at
	// the start of a campaign mission (QuickSkirmishMenu::applySettings), changed by the scripts;
	// saved with the game (its settings, "campaignFlag.<name>=<value>")
	std::map<std::string, float> campaignFlags;
	// EXIT_TO_MAIN_MENU and BOOT_LEVEL "<level>" (the game endings, the tutorials' next lesson):
	// the game ends; bootLevel is set before the flag
	std::string bootLevel;
	std::atomic<bool> exitToMenu = false, levelBooted = false;
	bool userProfileUpdated = false;
	// the aggressive AI (InstallAIAggressionOverrides): the skirmish setting "aggressiveAI"
	bool aggressiveAI = true;
	// the skirmish setting "cheatMode": the environment's debug panel (F9) works only with it
	// (recorded, so a replay applies the panel's changes too)
	bool cheatMode = false;
	// loadSaveGame read the game's settings from the save game (its settings section, or an
	// older save's <save>.ai.txt): the lobby's
	// applySettings then keeps them (all the game's settings go with its save game)
	bool settingsFromSave = false;
	// the lobby's "clearFogOfWar" (the original's Clear Fog Of War: on, everything on the map is
	// shown; off, the default, the fog of war: FogOfWar, the clients told with
	// NETCLIMSG_ENVIRONMENT; the campaign always has it) and "teamReconnaissance" (allies share their
	// sight: applied as the players' Reconnaissance Upgrade Status), kept with the game settings
	// (kept outside the struct: a member here moved the layout that a still unfound memory bug
	// depends on, docs/engine/playtest-2026-11-07.md)
	static bool clearFogOfWar, teamReconnaissance;
	// with it, AIs found villages at gold (ValueGoldExpansion): the setting "aiGoldExpansion", off
	// (25-minute tournament: 341 soldiers raised with it, 358 without; more gold, much less wood)
	bool aiGoldExpansion = false;
	// with it, an AI's armies attack the nearest enemy (FinderFocusedEnemyPalaces): "aiFocusAttacks"
	bool aiFocusAttacks = true;
	// with it, an AI places its first this many farms before its fighter buildings (AIController):
	// "aiEarlyFarms"; 0: fighter buildings first, as before
	int aiEarlyFarms = 0;
	// with it, an AI with no building that trains fighters this many game seconds in lays down a
	// barracks itself (AIController): "aiFirstBarracks"; 0: off
	int aiFirstBarracks = 90;
	// with it, an AI keeps a model of its enemies (AIController): the soldiers it meets, by type,
	// steer its armies' make-up towards counters, and the enemy who attacked its base is the
	// one its armies go for: "aiAdapt"
	bool aiAdapt = true;
	// with it, an AI wants at least this many peasants, at war too (ValuePeasantFloor): "aiMinPeasants"
	int aiMinPeasants = 40;
	// with it, a fighter building is wanted once more per aiSurplusPerBuilding of food and wood
	// in stock, up to aiSurplusBuildings more (AIController): "aiSurplusBuildings", "aiSurplusPerBuilding"
	int aiSurplusBuildings = 3;
	float aiSurplusPerBuilding = 800.0f;
	// with it, a settlement whose farms have no peasants borrows them (AIController): "aiLendFarmers"
	bool aiLendFarmers = true;
	// with it, attackers below this share of their hit points go home to the defensive army
	// (AIController): "aiRetreatHealth" in percent; 0: they fight on
	float aiRetreatHealth = 0.0f;
	// with it, a defensive army of more than this many units sends all but 10 to attack
	// (AIController): "aiAttackWave"; 0: off
	int aiAttackWave = 50;
	// with it, a wave gathers 120 m short of its target before it attacks: "aiWaveGather";
	// off: waves stream in (they razed more buildings in the AI tests)
	bool aiWaveGather = false;
	// with it, waves take every siege engine along, never keeping one home: "aiWaveSiege";
	// off: with it on the waves razed fewer buildings (the scripts' sapper armies lose them)
	bool aiWaveSiege = false;
	// with it, a wave's unit types of 4 or more march in Column, form a Line (heavy cavalry:
	// a Wedge) 50 m short of the target and charge from there, as the original's Siege Armies:
	// "aiWaveFormations"
	bool aiWaveFormations = true;
	// with it, the ranged units of each attacking army shoot at the weakest enemy near it together:
	// "aiFocusFire"
	bool aiFocusFire = true;
	// the advanced AI (AIAdvanced.cpp): unit power, defence of every settlement, attacks chosen by
	// strength: "aiAdvanced" 1 for every AI, 2 or 3 for every other one (comparisons), 0 off
	int aiAdvanced = 0;
	// with it, an AI left with fewer than 4 peasants and under 50 food (a peasant's cost) is given
	// what is short of 50, at most every 30 s (AIController): "aiLifeline"
	bool aiLifeline = true;
	// with it, every AI is given a peasant's 50 food every 30 s of the first 20 minutes, the same
	// for each (AIController): the lobby's "aiFreePeasants"
	bool aiFreePeasants = true;
	// with it, an AI keeps a home guard growing to 10 soldiers from minute 2 (AIController::homeGuard)
	bool aiHomeGuard = true;
	// the war layer (AIAdvanced.cpp, AIController::warUpdate), in place of the fixed waves above:
	// soldiers (not peasants) meet enemies at every settlement and the palace, waves sized to the
	// AI's population limit also take the scripts' idle attackers, waves fight what defends their
	// target and go on to the next building, and the attacker is attacked back: "aiWar"
	bool aiWar = true;
	// the AI at sea (Naval.h): every AI player builds a dock and ships where the map has water
	// between it and an enemy, ferries armies over, fights at sea: "aiNaval"
	bool aiNaval = true;
	// the ministry AI (Ministries.h): every AI player a government of departments; off by default
	// while it is being built (Phase 16): "aiMinistries"
	bool aiMinistries = false;
	// what the ministry AI knows of the others: 0 only what its units and buildings saw (the
	// default), 1 everything (a difficulty setting): "aiVision"
	int aiVision = 0;
	// the most missions (Generals) a ministry AI runs at once: "aiGenerals"
	int aiGenerals = 4;
	// the ministry AI's reaction time, in percent of its departments' periods (a difficulty: 100 the
	// default, 200 thinks half as often, 50 twice as often): "aiReaction"
	int aiReaction = 100;
	// which AI positions get a government: bit i for the i-th player (by id, the neutral player not
	// counted); 0, the default, every AI: "aiMinistriesSlots" (for comparing it with the others)
	int aiMinistriesSlots = 0;
	Ministry::Ministries ministries;
	// with it, a human enemy counts as this much (percent) of its distance when an AI picks whom
	// its armies attack (FinderFocusedEnemyPalaces): "aiHumanFocus"; 100: by distance alone
	int aiHumanFocus = 50;
	// with the day and night, seasons and weather on, the AIs answer them (AIWeather.cpp): shelter
	// from the cold and heat, off the ice before it thaws, out of floods and fires, fires put out,
	// waves timed for the night: "aiWeather" 1 for every AI, 2 or 3 for every other one
	// (comparisons), 0 off
	int aiWeather = 1;
	// each AI player's Lua AI (LuaAI\<name>.lua), by player id; none: the scripts and the C++ AI
	std::map<uint32_t, std::string> aiScripts;
	// per player, its buildings destroyed (removed with no hit points left): the AI tests
	std::map<uint32_t, int> buildingsDestroyed;
	// and their hit point capacities summed (with the damage to standing buildings, a steadier
	// measure of the attacks than the count)
	std::map<uint32_t, float> buildingHpDestroyed;
	// (shooting player, target's player) -> missiles buildings fired (ServerGameObject::associateObject)
	std::map<std::pair<uint32_t, uint32_t>, int> buildingShots;
	// the registrations' counter (ServerGameObject::associatorSeq) and its save section
	uint64_t associationSeq = 0;
	std::string associatorsSaveText() const;
	void associatorsLoadText(const std::string& text);
	std::map<std::string, float> userProfileItems;
	// wkbai's day and night, seasons and weather (the skirmish settings "dayNight", "seasons", ...): off
	ServerEnvironment environment;
	// wkbai's unit history: who killed whom (UnitHistory.h)
	UnitHistory unitHistory;
	// the players' intensity maps (IntensityMaps.h)
	IntensityMaps intensityMaps;
	// the players whose game is over, by id: 1 won, 2 lost. The game set's REMOVE_MULTIPLAYER_PLAYER
	// (Game Endings.cpp: the beaten one after "Alive Multiplayer Player" 0, the winners while still
	// alive). The view's state only (that client lifts its fog of war and shows every player's
	// statistics); the simulation never reads it. Saved in <save>.ai.txt ("finished.<id>=<outcome>").
	std::map<uint32_t, uint8_t> finishedPlayers;
	void playerFinished(ServerGameObject* player);
	// to every client, or to one link (a guest joining): id 0 first (the list starts over), then each
	void sendFinishedPlayers(NetLink* link = nullptr);
	// the client's player is finished while a player of another client still plays: it only
	// watches, and what it says goes to the other watchers only
	bool watchesOnly(int clientIndex) const;
	// The USER object (under the first player, as FINDER_USER), or null
	ServerGameObject* findUser();
	ServerGameObject *createObject(const GameObjBlueprint *blueprint, uint32_t id = 0);
	// spawner: the building that trained it, the sender of the character's "On Spawn"
	ServerGameObject* spawnObject(const GameObjBlueprint* blueprint, ServerGameObject* parent, const Vector3& initialPosition, const Vector3& initialOrientation, ServerGameObject* spawner = nullptr);
	ServerGameObject* stampdownObject(const GameObjBlueprint* blueprint, ServerGameObject* player, const Vector3& position, const Vector3& orientation,
		bool sendEvent, bool inGameplay);
	void deleteObject(ServerGameObject *obj);
	void destroyObject(ServerGameObject* obj);
	void freeDeletedObjects();

	//ServerGameObject* findObject(uint32_t id) { auto it = idmap.find(id); return (it != idmap.end()) ? it->second : nullptr; }

	void addClient(NetLink* link);
	void removeClient(NetLink* link);
	// a lockstep game's host: a guest's real link (addClient's, before its 'J' turn)
	void addClientNow(NetLink* link);

	// Multiplayer: an AI General takes over the player of a guest who leaves the game: "aiTakeOver"
	bool aiTakeOver = true;
	// guests with no position watch the game (spectators), at most maxSpectators of them
	bool allowSpectators = false;
	int maxSpectators = 4;
	// How spectators watch (docs/engine/spectator-relay.md): 0 as guests of the host (at most
	// MAX_DIRECT_SPECTATORS), 1 through a spectator relay (wkconfig.json "spectatorRelay", its
	// "spectatorRelayKey"), which the host sends the game to spectatorDelay seconds late (the
	// host holds the delay) and which passes it on (at most MAX_RELAY_SPECTATORS). A late
	// spectator gets a snapshot the host made at most every relaySnapshotEvery minutes. Kept with
	// the save game (the lobby's settings).
	int spectatorMode = 0;
	int spectatorDelay = 120;
	int relaySnapshotEvery = 5;
	static constexpr int MAX_DIRECT_SPECTATORS = 12, MAX_RELAY_SPECTATORS = 200, MAX_SPECTATOR_DELAY = 600;
	// the spectators' password ("" the players' password, if any, is theirs too); not saved, as
	// the players' password isn't
	std::string spectatorPassword;
	// a guest may watch here, as the host's guest: spectators allowed, direct mode, a place left
	bool directSpectatorPlace() const;
	// the password a spectator gives: the spectators' own, else the players'
	const std::string& spectatorsPassword() const { return spectatorPassword.empty() ? password : spectatorPassword; }
	// The relay's state, for the lobby, the listing and the screen (any thread): its game id once
	// registered, how many watch, a line saying how it goes ("connecting to ...", "refused: ..."),
	// the fingerprint of the game's own key its hashes are signed with (Relay::HostKeyFingerprint)
	struct RelayInfo { std::string address, game, status, fingerprint; uint32_t spectators = 0; bool registered = false; };
	// a spectator through the relay: the host's key's fingerprint it was given outside the relay
	// (the listing, the host's places screen, typed); "" none (its hashes then can't be trusted)
	std::string watchHostFingerprint;
	RelayInfo relayInfo() const { std::lock_guard<std::mutex> lock(relayInfoMutex); return relayInfoData; }
	void setRelayInfo(const std::function<void(RelayInfo&)>& change) { std::lock_guard<std::mutex> lock(relayInfoMutex); change(relayInfoData); }
	mutable std::mutex relayInfoMutex;
	RelayInfo relayInfoData;
	// the listing the relay is given (the lobby's: QuickStartMenu::updateListing), JSON; any thread
	void setRelayListing(const std::string& json) { std::lock_guard<std::mutex> lock(relayInfoMutex); relayListingJson = json; }
	std::string relayInfoListing() const;
	std::string relayListingJson;
	// the packets a spectator gets first, besides the map (the host's AI General files:
	// QuickStartMenu::sendGameSetFiles), sent into the link given
	std::function<void(NetLink*)> relayPreamble;
	// A multiplayer game (a lockstep game, or one where a guest has a player): its speed stays
	// (the speed keys are refused), and each player may pause for pauseMinutes in every
	// pauseWindowMinutes of game time (the lobby's "pauseMinutes", "pauseWindowMinutes": 5 in 30;
	// 0 minutes: no pausing). The time paused counts against the player who paused (a lockstep
	// game: its paused steps, the same on every computer; else the host's clock); when it is used
	// up the game goes on. The allowance starts over at each window's start (game time, which
	// stands still while paused). Anyone may go on. Kept with the save game (a snapshot join).
	int pauseMinutes = 5, pauseWindowMinutes = 30;
	struct PauseState {
		uint32_t owner = 0;    // the player who paused the game (0: none, or not counted)
		uint32_t window = 0;   // the window the used times are of (game time / its length)
		std::map<uint32_t, uint32_t> usedMs; // by player id
		uint32_t lastTicks = 0; // a classic game's host: its clock at the last paused frame (not saved)
	} pauseState;
	bool multiplayerGame() const;
	uint32_t pauseAllowanceMs() const { return (uint32_t)std::max(0, pauseMinutes) * 60000u; }
	uint32_t pauseWindowMs() const { return (uint32_t)std::max(1, pauseWindowMinutes) * 60000u; }
	// a pause the player of clientIndex may not make (a multiplayer game: its time used up, or
	// the game paused already), or a speed change in a multiplayer game: refused before it is
	// recorded or played (applyClientMessage)
	bool clientMessageRefused(int clientIndex, const std::string& data);
	// the game paused for ms more: counted against the player who paused; used up, the game goes on
	void pauseElapsed(uint32_t ms);
	// the used times start over at a new window
	void pauseWindowCheck();
	// the pause time left of a player (ms)
	uint32_t pauseLeftMs(uint32_t playerId) const;
	// the pause of player `owner` ended without a key (its time used up, it left): the game goes
	// on, recorded, with a line in every chat saying why
	void pauseEnd(uint32_t owner, const std::string& why);
	// the password a guest has to give (NETSRVMSG_LOBBY_HELLO); empty: none
	std::string password;
	// The map the host plays, for the guests who lack it (NetMaps.h): set by the lobby (the level
	// chosen) and the game; offered to every guest who said hello, its parts sent to those who ask
	void setMapOffer(const std::string& level);
	// the guests the start waits for (their map not here yet), "" none; a sentence for the lobby
	std::string mapWaitingFor() const;
	// the guest has the map the host plays (or there is none to send: an original level)
	bool hasHostMap(int clientIndex) const;
	std::string mapOfferLevel; // the level setMapOffer was given
	std::string mapOfferGamePath, mapOfferHash, mapOfferTitle;
	uint64_t mapOfferBytes = 0;
	std::shared_ptr<const NetMaps::Package> mapOfferPackage;
	uint32_t mapOfferTriedAt = 0;
	void serveMaps();
	// the lobby's Lock Server: guests who aren't in yet are refused
	bool lockServer = false;
	// Which mods guests may have ("modPolicy"): every one must have the host's game logic (the
	// same mods with logic files: ModManifest, CompareModLogic), and
	enum ModPolicy { MODS_MATCH = 0, // that is all (mods that only change looks are free)
		MODS_SEND = 1, // the host sends its logic mods to a guest who lacks them, for this game
		MODS_NONE = 2, // no mods at all, of any kind
		MODS_ALLOWED = 3 }; // only the host's own mods and those in wkconfig.json "modAllowList"
	int modPolicy = MODS_MATCH;
	// agent control's harness: the simulation steps only when told ("harness.advance")
	// The players' commands (NETSRVMSG_COMMAND, one per unit) run as they come, up to
	// commandsPerStep in a step ("commandsPerStep" in wkconfig.json, default 500; 0 no limit);
	// the rest wait here and run at the start of the next steps, in the order they came: a
	// 10,000-unit order spreads over 20 steps instead of stalling one. Also no new one once the
	// step's commands have done commandWorkPerStep of the scripts' work (g_scriptWork: finder
	// candidates and actions, counted; "commandWorkPerStep", default 50,000, about 75 attack orders; 0 no limit): an attack order runs
	// the army scripts, hundreds of times a move's work. The same on every computer and in a
	// replay (by the messages' order and counts, not by time).
	struct PendingCommand { int command; uint32_t object, target; int mode; Vector3 destination, faceTo; };
	std::deque<PendingCommand> pendingCommands;
	uint32_t commandsThisStep = 0, commandsPerStep = 500;
	uint64_t commandWorkThisStep = 0, commandWorkPerStep = 50000, commandWorkTotal = 0, commandsRun = 0;
	bool commandMayStart() const {
		return (!commandsPerStep || commandsThisStep < commandsPerStep) && (!commandWorkPerStep || commandWorkThisStep < commandWorkPerStep);
	}
	void runCommand(int command, uint32_t object, uint32_t target, int mode, const Vector3& destination, const Vector3& faceTo);
	void issueCommand(int command, uint32_t object, int mode, uint32_t target, const Vector3& destination, const Vector3& faceTo = Vector3(-1, 0, 0));
	void runPendingCommands();
	// "parallelSight": the step's sight scans after the object loop, on the worker threads
	// (Server::simulate); off, each in the loop as before
	bool parallelSight = false;
	// Options of the player's that change how the game plays, taken when a game is loaded
	// (readPlayOptions), then the game's own: in aiSettingsText, so a lockstep guest plays by its
	// host's, a loaded game and a recording by those they were played with. "improvedFormations"
	// (the options' "Improved mixed formations", FormationController.cpp), "formationsFaceAttacks",
	// "threatAvoidance"
	bool improvedFormations = true, formationsFaceAttacks = false, threatAvoidance = false;
	void readPlayOptions();
	uint64_t serial = 0; // which server this is, counted from 1 (Server::Server)
	std::vector<SrvGORef> sightQueue;
	bool lockstep = false;
	uint32_t lockstepSteps = 0;  // steps still to run
	uint64_t lockstepDone = 0;   // steps run in lockstep so far
	// Which wkbai guests must run ("buildPolicy", BuildIdentity::Policy): 0 the same network
	// version, 1 the same version (the default), 2 an identical build (its code proved by a challenge)
	int buildPolicy = 1;
	// a guest's build against the policy ("" fits)
	std::string checkGuestBuild(int clientIndex);
	// NETSRVMSG_LOBBY_HELLO (again when a held hello's build answer comes)
	void lobbyHello(int clientIndex, const std::string& data);
	// Agent control ("allowAgents", on by default): guests whose game an agent plays may join;
	// off, a guest that says so is turned away. Everyone is told who has it on
	// (NETCLIMSG_AGENT_PLAYERS, a chat line when it changes)
	bool allowAgents = true;
	// every player an agent played at some time in this game (player id: name), kept by saves
	// ("agentPlayer.<id>=<name>"), for telling agent games from people's
	std::map<uint32_t, std::string> agentPlayersEver;
	std::string clientDisplayName(int clientIndex);
	void sendAgentPlayers();
	void noteAgentPlayer(int clientIndex);
	// a guest's mods checked at its hello: "" when it may join; a reason to turn it away; or
	// "sent" when the host sent it its mods (it says hello again with them mounted)
	std::string checkGuestMods(int clientIndex);
	void sendModsTo(int clientIndex);
	// the players a human whose client left played, before an AI General took them over
	std::map<uint32_t, const GameObjBlueprint*> humanBlueprints;
	// those of a save's settings by full id, found once its game set is loaded (loadSaveGame)
	std::map<uint32_t, uint32_t> humanBlueprintIds;
	// a running game's state, for a guest who joins it: every object with what the clients
	// know of it, the diplomacy, the aliases, the levelled ground, the time
	void sendStateTo(NetLink* link);
	// the players a guest who joins the running game can take: those an AI plays and those
	// whose human left
	std::vector<ServerGameObject*> freeSeats();
	int spectatorCount() const;
	// the running game's places to the client (NETCLIMSG_SEATS), or it is turned away when there
	// are none and it can't watch
	void offerSeats(int clientIndex);
	void refuseClient(int clientIndex, const std::string& reason);
	// the client watches the game, through the host's player's eyes
	void makeSpectator(int clientIndex);
	// an AI General plays the player from now on ("Setup My AI Player Stuff" starts its AI)
	// (general: that one, else a random one; returns the one chosen)
	const GameObjBlueprint* takeOverByAI(ServerGameObject* player, const GameObjBlueprint* general = nullptr);
	// a message to one client (none in a replay to the recorded clients beyond its viewer)
	void sendToClient(int clientIndex, const NetPacket& packet);
	void sendToClient(int clientIndex, const NetPacketWriter& packet) { sendToClient(clientIndex, NetPacket(packet.getString())); }
	// a client that left a running game: its player's control goes, an AI takes it over if
	// takeOver; recorded ('R'), so that a replay does the same
	void clientLeftGame(size_t clientIndex, bool takeOver);
	// the vertices levelTerrainUnder changed (for sendStateTo, and saved: the ground section,
	// "<vertex> <height in steps>" a line each)
	std::set<int> levelledVertices;
	std::string levelledSaveText() const;
	// a save game's ground section, put on its map once it is read (loadSaveGame)
	std::string groundToLoad;
	void restoreLevelled(const std::string& text);
	// the levelled vertices' heights to a client (null: to all)
	void sendLevelled(NetLink* to);
	// What the host works out from its own files (NETCLIMSG_HOST_DATA), so that every client has
	// the same: the timeline's map regions (its saved\Regions, or worked out on its map) and the
	// map's water design. To every client (only: that one); prepareHostData works out the regions
	// once the game is set up (the trees standing then) and sends them
	void sendHostData(int kind, const std::string& text, NetLink* only = nullptr);
	void prepareHostData();
	std::string hostRegionsText;

	void syncTime();

	void setClientPlayerControl(int clientIndex, uint32_t playerObjId);
	// a building stamped down in play levels the ground under the tiles of its footprint that
	// flatten (DEFORM_TERRAIN), and the clients are told
	void levelTerrainUnder(ServerGameObject* building);
	// each client's loading percentage, its player's colour and its name to every client (the
	// count's top bit: still waiting for the players' loads)
	void sendLoadingStages();
	// A multiplayer game starts when every human player has loaded it (its NETSRVMSG_LOADING_STAGE
	// at 100): until then the clock stands and the players' orders aren't taken, so that a faster
	// computer gets no head start; after LOAD_WAIT_MS it starts anyway
	bool waitingForLoads = false;
	uint64_t waitingForLoadsSince = 0;
	static constexpr uint64_t LOAD_WAIT_MS = 180000;
	void waitForLoads();
	void checkLoadsDone();
	// The screen on this computer still loads the game (set by QuickStartMenu before the load; its
	// NETSRVMSG_LOADING_STAGE at 100 clears it). Until then the game time stands, in a single-
	// player game too (waitForLoads, no time-out: a first load that compiles the shaders takes
	// minutes, which ran the clock from the morning into the night), and a lockstep game's first
	// step waits (the host for its own screen, a guest's 'R' for its own): every new game starts
	// at its start hour when it is first seen. False where no screen loads (tests, a headless run)
	bool localLoadPending = false;
	bool pauseAfterLoads = false; // a pause asked for while the game waited for the loads
	uint64_t localLoadedAt = 0;   // (SDL ticks: localLoadPending cleared; the guests' time-out counts from then)
	bool isLocalClient(int clientIndex) const;
	// A single-player game that starts paused (the menus' "Start paused": a skirmish, a mission, a
	// tutorial, a save game; a replay, with its viewer's pause): not one step is simulated until the player unpauses (the pause key). An ordinary
	// pause only stops the clock, its steps go on at that time and the AI with them. An order
	// given meanwhile is taken at once, and carried out from the first step on. Without one the game
	// then goes as if it had started at once. Refused (false) in a multiplayer game
	bool startHeld = false;
	bool startShown = false; // the clients were sent the light it starts in
	bool holdStart();
	// Diplomacy as WKB.exe's players have it (ServerDiplomacy.cpp, docs/engine/diplomacy.md).
	// A status change is symmetric; it drops the offers it makes pointless, sets the items
	// "Diplomatic Status Player ID/Old/New" on both and sends them "On Diplomatic Status Changed"
	// (events: false while a save is read). initiator: who changed it (the clients' notices).
	void setDiplomaticStatus(ServerGameObject *a, ServerGameObject *b, int status, ServerGameObject* initiator = nullptr, bool events = true);
	// from's offer of a better status to `to` (-1: none, cancelled): sends "Diplomatic Offer -
	// <status>" to `to` with from as the sender
	void makeDiplomaticOffer(ServerGameObject* from, ServerGameObject* to, int status);
	int getDiplomaticOffer(const ServerGameObject* from, const ServerGameObject* to) const;
	std::map<std::pair<uint32_t, uint32_t>, int> diplomaticOffers; // (from, to) -> status offered
	// SEND_CHAT_MESSAGE: one of the sender blueprint's MAP_CHAT_MESSAGE texts for its chat
	// personality and that display, its values evaluated, to the receiver's client
	void sendChatDisplay(ServerGameObject* from, ServerGameObject* to, const std::string& display);
	std::map<uint32_t, std::string> chatPersonalities; // SET_CHAT_PERSONALITY, by player id
	// A tribute: up to `amount` of the sender's item `item` (a TRIBUTE_ITEM) to the receiver,
	// "Tribute Received Player ID/Amount/Type" set on it and "On Tribute Received" sent
	void giveTribute(ServerGameObject* from, ServerGameObject* to, int item, float amount);
	// ENABLE_/DISABLE_DIPLOMACY_WINDOW, _DIPLOMATIC_REPORT_WINDOW, _TRIBUTES_WINDOW: the top
	// bar's buttons on that player's screen (window 0, 1, 2), with a tooltip (Language key)
	enum DiplomacyWindow : uint8_t { WINDOW_DIPLOMACY = 0, WINDOW_REPORT = 1, WINDOW_TRIBUTES = 2 };
	void setDiplomacyWindow(ServerGameObject* player, int window, bool enabled, const std::string& tooltip);
	std::map<std::pair<uint32_t, int>, std::pair<bool, std::string>> diplomacyWindows; // (player, window)
	// the diplomacy state for a client that joins or loads: offers and window switches
	void sendDiplomacyState(int clientIndex);
	// Disguises (ADOPT_APPEARANCE_FOR): an object drawn to its player's enemies as another
	// blueprint's subtype and appearance (a spy as a peasant), except to the players it has been
	// unmasked for (ADOPT_DEFAULT_APPEARANCE_FOR); by object id (ServerDiplomacy.cpp)
	struct Disguise {
		uint32_t blueprint = 0; // full id
		int subtype = 0, appearance = 0;
		std::set<uint32_t> unmaskedFor; // player ids; 0: for everyone (the disguise dropped)
	};
	std::map<uint32_t, Disguise> disguises;
	void setDisguise(ServerGameObject* obj, const GameObjBlueprint* bp, int subtype, int appearance);
	// players: unmasked for these; the object's own player among them drops the disguise
	void unmaskDisguise(ServerGameObject* obj, const std::vector<ServerGameObject*>& players);
	// REVEAL_FOG_OF_WAR: the object seen by that player for `duration` seconds (0: for good)
	// within `radius` tiles (5 m) around it, wherever it goes
	void revealFogOfWar(ServerGameObject* obj, ServerGameObject* player, float duration, float radius);
	struct FogReveal { uint32_t object, player; float until, radius; }; // until < 0: for good
	std::vector<FogReveal> fogReveals;
	// a joining or loading client's disguises and reveals
	void sendDisguiseState(int clientIndex);
	// SHOW_BLINKING_DOT_ON_MINIMAP / COLLAPSING_CIRCLE_ON_MINIMAP on that player's minimap (only
	// the moment: not saved). colour: 0xRRGGBB, or ALERT_PLAYER_COLOUR | the player colour index
	static constexpr uint32_t ALERT_PLAYER_COLOUR = 0xFF000000;
	void sendMinimapAlert(ServerGameObject* player, bool circle, const Vector3& position, uint32_t colour, float seconds, int circles);
	// STOP_SOUND: the sounds the object plays stopped on every client
	void stopSound(ServerGameObject* obj);
	void showGameTextWindow(ServerGameObject* player, int gtwIndex);
	// The mission objectives on a player's screen (its client's objectives window)
	void setMissionObjectives(ServerGameObject* player, int objectivesIndex);
	void setMissionObjectivesEntry(ServerGameObject* player, const std::string& key, int state);
	void hideGameTextWindow(ServerGameObject* player, int gtwIndex);
	void hideCurrentGameTextWindow(ServerGameObject* player);
	void snapCameraPosition(ServerGameObject* player, const Vector3& position, const Vector3& orientation);
	void storeCameraPosition(ServerGameObject* player);
	void restoreCameraPosition(ServerGameObject* player);
	void playCameraPath(ServerGameObject* player, int camPathIndex);
	void stopCameraPath(ServerGameObject* player, bool skipActions);
	void skipCameraPath(ServerGameObject* player, bool skipActions = false);
	void interpolateCameraToPosition(ServerGameObject* player, const Vector3& position, const Vector3& orientation, float duration);
	// What a guest may answer (handlePacket): the text windows shown to each player and not
	// hidden, by player id, and the camera paths played for it whose end hasn't come back, by
	// (player id, path), a count. A changed client ran any window's button and any path's
	// sequence as often as it sent them; kept in the save's players section, so that a guest
	// joining from a snapshot answers as the others do.
	std::map<uint32_t, std::set<int>> textWindowsShown;
	std::map<std::pair<uint32_t, int>, int> cameraPathsPlaying;
	void interpolateCameraToStoredPosition(ServerGameObject* player, float duration);
	// the speeds a player's message may set (the replay's buttons go from 0.5 to 16)
	static constexpr float MIN_GAME_SPEED = 1.0f / 64.0f, MAX_GAME_SPEED = 64.0f;
	void setGameSpeed(float nextSpeed);
	void playMusic(ServerGameObject* player, int musicTag);
	// STOP_MUSIC, FADE_STOP_MUSIC: the player's music stops (fading out over 2 s)
	void stopMusic(ServerGameObject* player, bool fade);
	// ENABLE_/DISABLE_GAME_INTERFACE: the players whose interface is off (a campaign intro, the
	// end of a level): no HUD, no orders, only the game's windows and the menu
	std::set<uint32_t> interfaceDisabled;
	void setGameInterface(ServerGameObject* player, bool enabled);
	// the mods' script actions (RE repo docs/re/keyword-coverage.md)
	void sendShadowSwitch(ServerGameObject* obj, bool on);
	void resetFogOfWar(ServerGameObject* obj, ServerGameObject* player);
	void openSaveGameMenu(ServerGameObject* player);
	void setObjectivesMapGraphic(ServerGameObject* player, const std::string& path);
	void playLoopedSound(ServerGameObject* from, int soundTag, ServerGameObject* to);
	void setTileStatus(int tx, int tz, int status);
	// INDICATE_POSITION_OF_ / TRACK_OBJECT_POSITION_FROM_ / STOP_INDICATING_POSITION_OF_
	// MISSION_OBJECTIVES_ENTRY: a marker for an entry on a player's minimap, by (player, key)
	struct ObjectiveMarker { uint8_t kind = 0; float x = 0, z = 0; uint32_t object = 0; };
	std::map<std::pair<uint32_t, std::string>, ObjectiveMarker> objectiveMarkers;
	void setObjectiveMarker(ServerGameObject* player, const std::string& key, const ObjectiveMarker& marker);
	// UNLOCK_LEVEL: the clients note the level as unlocked
	void unlockLevel(const std::string& level);
	void assignAlias(int aliasIndex, ServerGameObject* object);
	void unassignAlias(int aliasIndex, ServerGameObject* object);
	void clearAlias(int aliasIndex);

	void startLevel();

	void tick();
	// tick's parts: the game for one time step, then the clients' messages and the time sync
	void simulate();
	// the players' peasant activity counts (Idle Peasant Count, Wood Chopper Count, ...), which
	// WKB.exe's engine keeps and the peasant activity interface shows; once a game second
	void updatePeasantActivity();
	float nextPeasantActivityUpdate = 0.0f;
	// simulate() calls so far (staggers the work that doesn't need every step)
	uint64_t simStepIndex = 0;
	// the clock when the game began (its first step; most original maps' clocks don't start at 0:
	// Battleground's at 5916 s), -1 before; in the settings text
	float gameStart = -1.0f;
	float played() const { return gameStart >= 0.0f ? timeManager.currentTime - gameStart : 0.0f; }
	// The objects that generate sight range events, by blocks of SIGHT_BLOCK x SIGHT_BLOCK tiles
	// (in no order). The sight updates search these: the tiles' own lists hold every tree
	// and prop, and going through all of them, tile by tile, was a third of the simulation's
	// time late in a 6-AI game. The objects themselves, not their ids: looking each candidate
	// up by id was most of a step with 1500 units walking together (RE repo docs/engine/fast-movement.md). An
	// object leaves its block when it is destroyed (Server::destroyObject), as it leaves idmap.
	// The block keeps each one's position too (updatePosition keeps it), so the search goes
	// through one array.
	static constexpr int SIGHT_BLOCK = 4;
	struct SightEntry { float x, y, z; uint32_t id; ServerGameObject* obj; };
	std::vector<std::vector<SightEntry>> sightBlocks;
	int sightBlocksWidth = 0, sightBlocksHeight = 0;
	// the game time of the previous step's sight scans (each object is scanned once a second)
	double sightScanTime = -1.0;
	void updateSightBlock(ServerGameObject* obj, bool removed = false);
	void network();
	// one client message (NETSRVMSG_*), as network() receives it
	void handlePacket(int clientIndex, const std::string& data);
	// a message that changes the game, as it runs: recorded, logged ("commandLog"), handled
	void applyClientMessage(int clientIndex, const std::string& data);
	// the messages that are only between a client and this server (joining, the lobby, the
	// loading stages, the mods and the build check): not recorded, not in a lockstep turn
	static bool IsLocalMessage(uint8_t type);
	// network()'s filter: a guest with no player only joins and talks, one turned away nothing,
	// nobody plays while the players load
	bool acceptsMessage(int clientIndex, uint8_t type) const;
	// a spectator's client in a running game (its chat goes to the watchers only)
	bool spectatorInGame(int clientIndex) const;
	// a spectator's chat line to every spectator only (the host relays it; lockstep: 'X', no turn)
	void spectatorChat(const std::string& text);
	// a chat line's first check, where it comes in (the host's, before it is a turn: real time is
	// fine): 5 lines at once, then one a second; over that told the sender and dropped
	bool chatAllowed(int clientIndex, const std::string& data);
	// a line on one client's screen only (lockstep host: its peer's 'X')
	void tellClient(int clientIndex, const std::string& text);
	// a guest's orders reach only its own player's objects (the host's any)
	bool clientControls(int clientIndex, uint32_t objectId);
	// a place a client sends (a click on the map): finite and on the map's terrain
	bool clientPlaceOk(const Vector3& v) const;

	// Lockstep multiplayer: every peer (the host and each guest) runs the whole game on its own
	// server, from the same start; the host puts every client's messages in turns, one per step,
	// delay steps after it got them, and every peer plays the same turns in the same order before
	// the same simulate() calls, so all play the same game. The clients see their own peer's
	// server (a guest's server has the others' clients as NetNullLinks). The state's hash every
	// hashEvery steps tells when a peer went out of sync. The clients that come and go are turns
	// too ('J', 'L'), so the client indexes stay the same on every peer. A guest who comes later
	// gets the start and every turn so far, and plays them as fast as it can until it is there.
	// (RE repo docs/engine/lockstep.md)
	struct LockNet {
		bool host = false;
		uint32_t delay = 4;       // steps between a message reaching the host and its turn ("lockstepDelay")
		uint32_t hashEvery = 10;  // ("lockstepHashEvery")
		uint32_t maxLead = 50;    // the host: steps it may be ahead of the slowest guest ("lockstepMaxLead")
		bool realtime = true;     // false (tests): the host goes as fast as the guests follow
		struct Msg { uint8_t client; std::string data; };
		std::map<uint32_t, std::vector<Msg>> turns; // received, not played yet (by step)
		// the memory those turns take, about (LockNet's TurnHeldBytes); a guest stops the game
		// past maxHeldBytes: a relay anyone may run could send millions of turns ahead, each of
		// 65535 empty messages (3 bytes sent, 40 kept), until this computer ran out
		uint64_t heldBytes = 0;
		uint64_t maxHeldBytes = 1ull << 30;
		uint32_t step = 0;        // the next step to play (turns played so far)
		uint32_t received = 0;    // a guest: the turns received so far (all before this step)
		bool started = false;     // the steps go (the host: every guest of the start has set it up)
		bool stopped = false;     // out of sync, or the host gone: no more steps
		std::string stopReason;
		uint32_t budgetMs = 0, lastTicks = 0;
		std::map<uint32_t, uint64_t> hashes; // this peer's, by step (the host: for its guests')
		uint64_t hashesCompared = 0;
		uint32_t desyncStep = UINT32_MAX;
		// the host: the messages waiting for the next turn; by peer (0 the host), 'J' a peer
		// joined, 'L' one left (takeOver: an AI General takes its player), 'N' its name
		struct Pending { uint32_t peer; char control; std::string data; bool takeOver = false; };
		std::vector<Pending> pending;
		uint32_t closed = 0;      // the host: the turns sent (all before this step)
		std::vector<uint32_t> projected; // the host: the peers by client index, as the turns sent so far leave them
		std::vector<uint32_t> applied;   // the peers by client index, as the turns played so far leave them
		std::vector<std::string> log; // the host: every turn sent, for a guest who comes later
		struct Peer {
			NetLink* link = nullptr; uint32_t id = 0;
			bool begun = false;    // sent the start
			bool prepared = false; // sent the level to load ('P', and a save game's 'F')
			// its state differed from the host's at outOfSyncStep: it leaves (lockstepDropOutOfSync)
			bool outOfSync = false;
			uint32_t outOfSyncStep = 0;
			bool ready = false;    // it has set the game up (and caught up)
			bool gone = false;
			uint32_t played = 0;   // the steps it has played
			uint32_t heardAt = 0;  // SDL ticks
			std::map<uint32_t, uint64_t> hashes;
			std::string fingerprint;
			// it holds the game back (maxLead steps behind) since these SDL ticks (0 not); after
			// "lockstepDropStalledAfter" seconds (60, 0 never) it leaves the game, as one out of sync
			uint32_t behindSince = 0;
			bool tooSlow = false;
			// the time from a turn sent to the guest saying it has it (its 'A'), the last 40, and
			// the shortest of them: the network's part of how far behind it is (LockNet::leadAllowed)
			std::deque<uint32_t> rtts;
			uint32_t rttMs = 0;
			// its messages for the turns: a burst of MESSAGE_BURST, MESSAGE_RATE more a second (a
			// right-click orders each selected unit with one; a changed client's flood went to every
			// peer); those past it are dropped here, before any turn, so every peer plays the same
			float messageTokens = 20000.0f;
			uint32_t messagesCountedAt = 0, messagesDropped = 0;
			// the spectator relay (ServerRelay.cpp): never waited for, nothing of it in a turn, its
			// hashes not compared; everything to it spectatorDelay late
			bool relay = false;
		};
		static constexpr float MESSAGE_BURST = 20000.0f, MESSAGE_RATE = 5000.0f;
		std::vector<Peer> peers; // the host's guests
		std::deque<std::pair<uint32_t, uint32_t>> sentAt; // the host: the last turns sent (step, SDL ticks)
		uint32_t nextPeerId = 1;
		std::string beginJson;    // the host: the start (without the guest's own fields)
		// the host: a guest who joins the running game gets the game as it is (a save, 'F', with
		// "snapshot" in its 'B') and the turns from there, not every turn so far: a save plays the
		// same game (test 129) but for a Lua AI's (its state isn't saved), and not while orders are
		// being spread over steps ("lockstepSnapshotJoins", default on; snapshotWait: the steps it
		// waited for the orders)
		bool snapshotJoins = true;
		std::map<uint32_t, uint32_t> snapshotWait;
		uint32_t snapshotAt = UINT32_MAX; // the step of the last snapshot sent (a guest: its own)
		// the host: a guest out of sync leaves the game (an AI General plays its side, as when one
		// leaves) and the others play on; it can join again (a snapshot, the game as it is).
		// "lockstepDesyncDrops" (on); off: every computer stops. desyncs: how many left so
		uint32_t desyncs = 0;
		bool desyncDrops = true;
		// the host: a save game's start, the file itself ('F', before 'B'): the guests have no copy
		std::string startFile;
		// the host's set-up after the lobby's settings, for the guests to do the same: a save
		// game's players (QuickStartMenu::applySavedPlayers): ["control", client, player, name],
		// ["ai", player, the AI General's blueprint]
		nlohmann::json setupActions = nlohmann::json::array();
		// a guest
		NetLink* hostLink = nullptr, * localLink = nullptr;
		uint32_t me = 0;          // its peer id
		bool caughtUp = false, joined = false;
		bool readyHeld = false;   // a guest: its 'R' waits for its own screen's load (localLoadPending)
		bool hostGone = false;    // a guest: its connection to the host is lost (QuickStartMenu)
		// what the game waits for, on the screen: the host's ("Waiting for Bob... 5 s", sent to the
		// guests as 'W'), a guest's own when no turn comes (lastPlayedAt: SDL ticks)
		std::string waitingSent, waitingFromHost;
		LineRate hostLines{ 300.0f, 100.0f }; // (a guest: the host's lines for its screen, 'X')
		uint32_t lastPlayedAt = 0;
		uint32_t reportedAt = 0; // a guest: its last 'A' (SDL ticks)
		// a guest's pace: it keeps bufferTarget turns in hand (more after each time it ran out,
		// fewer after 10 s without), going a tenth slower below it and faster above, so that turns
		// coming unevenly (an internet connection's jitter) play evenly. starved: out of turns now
		uint32_t bufferTarget = 2, bufferChangedAt = 0;
		bool starved = false, paceBuffer = true; // ("lockstepPaceBuffer")
		uint32_t starvations = 0;
		// tests: called before each step's hash (after its turn's messages), with the step
		std::function<void(uint32_t)> beforeStep;
		uint32_t ackedAt = 0;
		// the host: its connection to the spectator relay (ServerRelay.cpp; shared_ptr: the type
		// is that file's)
		std::shared_ptr<RelayHost> relay;
		// a guest who watches (the start's "watch": a spectator through the relay): no player, its
		// state checked against the host's hashes the relay passes on (RELAY 'H'), the first
		// that differs stops it (it can join again); hostHashesCompared for the log
		bool watch = false;
		std::map<uint32_t, uint64_t> hostHashes;
		uint64_t hostHashesCompared = 0;
		// ... and against the host's signatures of its hashes (RELAY 'S', made with the game's own
		// key: the start's "hostKey", checked against watchHostFingerprint): each kept until this
		// computer has its own hashes of the steps; once caught up, one must check out at least
		// every 3 signatures' steps (signedThrough the last step checked), else the relay holds them
		// back and the game it shows can't be trusted
		std::string hostKey;
		bool badHostKey = false; // (not the key given: stopped once it starts)
		struct Signature { uint32_t from, to, every; std::string signature; };
		std::deque<Signature> signatures;
		uint32_t signedThrough = 0;
		uint64_t signaturesChecked = 0;
		std::vector<std::unique_ptr<NetNullLink>> nullLinks;
		NetLink* nullLink() { nullLinks.push_back(std::make_unique<NetNullLink>()); return nullLinks.back().get(); }
	};
	std::unique_ptr<LockNet> lockNet;
	// a lockstep game's late guest still playing the turns so far
	bool lockstepCatchingUp() const { return lockNet && !lockNet->host && !lockNet->caughtUp; }
	// what a lockstep game waits for, for the screen ("Waiting for Bob... 5 s"), empty while it
	// goes; any thread
	std::string lockstepWaiting() const { std::lock_guard<std::mutex> lock(lockstepWaitingMutex); return lockstepWaitingText; }
	mutable std::mutex lockstepWaitingMutex;
	std::string lockstepWaitingText;
	void lockstepSetWaiting(const std::string& text) { std::lock_guard<std::mutex> lock(lockstepWaitingMutex); lockstepWaitingText = text; }
	// why the game stopped (empty while it plays; the window's thread asks), and whether this
	// computer can join it again (the host dropped it from the game, which goes on)
	std::string lockstepStopped(bool* rejoinable) const
	{
		std::lock_guard<std::mutex> lock(lockstepWaitingMutex);
		if (rejoinable)
			*rejoinable = lockstepRejoinable;
		return lockstepStoppedText;
	}
	std::string lockstepStoppedText;
	bool lockstepRejoinable = false;
	// the host, each tick: the guests holding the game back (the screen's line, 'W' to the others),
	// those stalled too long leave
	void lockstepWaitCheck(uint32_t now);
	// the host: the steps it may be ahead of this guest (maxLead, and the network's round trip)
	uint32_t lockstepLeadAllowed(const LockNet::Peer& p) const;
	// the host, before the level loads: its guests' clients get none of the game (their own
	// servers will send them theirs); their links are kept as the lockstep game's peers. With the
	// level file, the guests get it ('P', a save game's file 'F'): they load it meanwhile
	void lockstepHostPrepare(const std::string& levelFile = std::string());
	// the host, once the game is set up: its start (QuickSkirmishMenu::setupJson's, the level
	// file) to every guest; the steps go once all have set it up
	void lockstepHostStart(const std::string& setupJson, const std::string& levelFile);
	// a set-up step after the lobby's settings (LockNet::setupActions), done here and, in a
	// lockstep game, kept for the guests: a player to a client (its name), a player to an AI General
	void setupPlayerControl(int client, uint32_t playerId, const std::string& name);
	void setupPlayerAI(uint32_t playerId, const GameObjBlueprint* general);
	void lockstepSetupActions(const nlohmann::json& actions);
	// the host: the clients' players, names and who watches, as they are (the start's fields)
	void lockstepClientsJson(nlohmann::json& b);
	// the host: the guests who joined the running game and have a place get their start (at a
	// step's beginning, before its messages: lockstepPlayTurn)
	void lockstepSendJoins();
	// a guest from a snapshot (SetUpLockstepGame): the step and the clock it was saved at
	void lockstepGuestSnapshot(const nlohmann::json& begin);
	// a guest's client index by its connection (a lockstep game's host: by its peer); -1 none
	int clientIndexOf(NetLink* link) const;
	// a guest, before the level loads: its clients as the host's (NetNullLinks, its own local),
	// from the start ('B') or the level to load ('P')
	void lockstepGuestClients(const nlohmann::json& begin, NetLink* localLink);
	// a guest, the start ('B') there: its turns' settings, the host's Lua AIs (the clients again
	// if they changed since 'P')
	void lockstepGuestBegin(const nlohmann::json& begin);
	void keepLuaScripts(const nlohmann::json& begin); // (its "luaScripts", to keptScripts)
	// a guest, once the game is set up as the host's (SetUpLockstepGame): the host's settings and
	// players, then it tells the host it is ready
	// (hostLink null: lockstepGuestConnect later, which tells the host)
	void lockstepGuestStart(const nlohmann::json& begin, NetLink* hostLink);
	void lockstepGuestConnect(NetLink* hostLink);
	// tick() of a lockstep game: the peers' messages, the turns, the steps
	void lockstepTick();
	void lockstepHostNetwork();
	void lockstepGuestNetwork();
	void lockstepCloseTurn();
	void lockstepPlayTurn();
	void lockstepCompare(uint32_t peerIndex, uint32_t step);
	void lockstepDropOutOfSync();
	void lockstepStop(uint32_t step, const std::string& reason, bool rejoinable = false);
	void lockstepAddClient(NetLink* link);
	// the host: the game as it is now, for a guest who joins (a save and its start); 1 made, 0
	// not possible (a Lua AI's state, a replay, snapshots off), -1 not yet (orders being spread)
	int lockstepSnapshot(uint32_t peerId, nlohmann::json& begin, std::string& snapshot);
	// a guest who watches: its hash of the step against the host's (both there: compared)
	void lockstepCheckHostHash(uint32_t step);
	// a spectator through the relay: the host's signatures it can check now (lockstepCheckHostHash's)
	void lockstepCheckHostSignatures();
	// the host: its relay link's signature of its hashes up to this hashed step, when one is due
	void relaySignHashes(uint32_t step);
	// the host: its public key for the relay's start ("hostKey", hex), "" none
	std::string relayHostKey() const;
	// the spectator relay, the host's side (ServerRelay.cpp): connected once the game starts
	// (spectatorMode 1), served each tick; it joins the game as a spectator, sent everything
	// spectatorDelay late; a fresh snapshot when it asks, at most every relaySnapshotEvery minutes
	void relayHostStart();
	// a relay's refusal ('r'): its reason as the host's chat shows it (200 bytes at most, UTF-8,
	// no control characters: a relay anyone may run sent megabytes, or lines of its own), and
	// the seconds until it may take the game (0: never; else 5-3600)
	static std::string relayRefusalReason(const std::string& packet, uint32_t& retrySeconds);
	void relayHostTick();
	void relaySendJoins();
	// the host left the game (or the program closes): what the relay link holds goes out at once,
	// each packet with the time the relay holds it ('Q'), and the link is closed
	void relayHostEnd();
	// the simulation's settings line of simFingerprint ("simStepMs=20 commandsPerStep=500 ...") taken
	void applySimSettings(const std::string& list);

	// Game recordings: the game as it starts (a save game) and then, in order, each simulate()
	// with how far the clock moved and whether the game was paused, and each client message.
	// From the same start the simulation is deterministic, so a replay that feeds them in the
	// same order plays the same game (the AIs included).
	struct Recording {
		// 'S' <ms> <paused> <count>: count simulate() calls with the clock moved by ms each;
		// 'M' <client> <length> <bytes>: a client message; 'R' <client> <takeover>: a client left;
		// 'H' <step> <hash>: the state's hash (stateHash) before simulate() call number step
		// (counted from the recording's start), every stateHashEvery steps
		FILE* file = nullptr;
		uint32_t runMs = 0, runCount = 0;
		bool runPaused = false;
		uint32_t lastTime = 0;
		uint32_t steps = 0;
		// events.bin and its size at the last flush that worked (whole events up to there)
		std::filesystem::path path;
		uintmax_t wholeSize = 0;
		void flushRun();
		// the events so far on the disk; false when a write failed
		bool flush();
		~Recording(); // (the last run written, the file closed)
	};
	// Lockstep's check: a hash of the simulation's state, every object by id (its type, position,
	// orientation, items, indexed items, its current order and that order's state and task) and
	// the random numbers' state. Two peers that play the same commands from the same start have
	// the same hash at every step; the first step where it differs is where they split. A
	// recording keeps one every stateHashEvery steps ("stateHashEvery", default 10, 0 none) and
	// a replay checks them (Replay::desyncStep).
	uint64_t stateHash();
	// debugging: stateHash writes each object's hashed state to this file too (as WKB_STATE_DUMP)
	std::string stateDumpTo;
	uint32_t stateHashEvery = 10;
	// What the peers of a lockstep game, and a replay, must share besides the start and the
	// commands for the same game to come out: "<part> <value>" lines. build: the source commit;
	// lua: the Lua the AIs run on; settings: the simulation's own (simStepMs, commandsPerStep,
	// commandWorkPerStep, parallelSight); switches: the WKB_ environment switches that change the
	// game ("none"); gameset: a hash of the game set's files as read (GameSet::sourceHash, the
	// mods included); map: a hash of the map as read (mapHash: its size, heights, tiles and
	// water, as this machine compiled it). A recording keeps it (fingerprint.txt); a replay takes
	// the recorded settings and reports the other parts that differ (Replay::fingerprintDiffs).
	std::string simFingerprint() const;
	uint64_t mapHash = 0;
	std::unique_ptr<Recording> recording;
	// the AI settings above (not in a save game), for a recording: "name=value" lines
	std::string aiSettingsText() const;
	// (scriptsOnly: only the players' Lua AIs, as a save game's companion file has them)
	void applyAiSettingsText(const std::string& text, bool scriptsOnly = false);
	// The Lua AIs this game plays, by luaAIKey(name): a replay's from its recording
	// (LuaAI\<name>.lua in its folder), a lockstep game's as the host sent them at its start (the
	// host's too: a script changed on its disk since plays in nobody's game). In memory: two
	// wkbais on one computer had one folder for them.
	std::map<std::string, std::string> keptScripts;
	static std::string luaAIKey(std::string name); // (lower case, as the files' names)
	// the code of a Lua AI for this game: the kept one, else this computer's file (a lockstep
	// guest: only the host's); false when there is none
	bool luaAICode(const std::string& name, std::string& code) const;
	// starts recording into the folder (start.sav, events.bin, ai.txt, fingerprint.txt); false if it can't be written
	bool startRecording(const std::filesystem::path& folder, const std::string& setupJson = std::string());
	// the seed startLevel gave the random numbers (a recording's setup)
	uint32_t lastSeed = 0;
	void stopRecording();
	// a recording being played: its events, where it is, how many calls of the current run are
	// left; replayPaused: the viewer's pause (the recorded pauses are part of the events)
	struct Replay {
		struct Event { char type; uint32_t ms = 0; bool paused = false; uint32_t count = 0; int client = 0; std::string data; bool takeOver = false; uint64_t hash = 0; };
		std::vector<Event> events;
		size_t next = 0;
		// simulate() calls so far; the recorded hashes checked, and the first that differed
		// (its step, UINT32_MAX none, and both hashes)
		uint32_t steps = 0, hashesChecked = 0, desyncStep = UINT32_MAX;
		uint64_t desyncRecorded = 0, desyncReplayed = 0;
		// the fingerprint's parts that differ from the recording's: "<part>: recorded <value>, here <value>"
		std::vector<std::string> fingerprintDiffs;
		uint32_t leftInRun = 0;
		uint32_t budgetMs = 0, lastSDLTime = 0;
		std::vector<uint32_t> clientPlayers;
	};
	std::unique_ptr<Replay> replay;
	// the viewer's playback (atomic: its interface reads them, and sets replaySeekMs, from its
	// own thread): its pause, the game time played and the whole recording's (the stepped
	// calls' ms), and a jump forward to replaySeekMs of played time (0: none), run as fast as
	// it goes
	std::atomic<bool> replayPaused = false;
	std::atomic<uint32_t> replayPlayedMs = 0, replayTotalMs = 0, replaySeekMs = 0;
	// reads a recording's events (its start.sav is loaded as a save game first); false if none
	bool startReplay(const std::filesystem::path& folder);
	// one event of the replay; false at its end
	bool replayEvent();
	bool replayFinished() const { return replay && replay->next >= replay->events.size(); }

private:
	std::map<uint32_t, const GameObjBlueprint*> predec;

	ServerGameObject * loadObject(GSFileParser & gsf, const std::string & clsname);
	void loadSavePredec(GSFileParser & gsf);

	void sendToAll(const NetPacket &packet);
	void sendToAll(const NetPacketWriter &packet);
	void sendTo(ServerGameObject* player, const NetPacket& packet);
	void sendTo(ServerGameObject* player, const NetPacketWriter& packet) { sendTo(player, NetPacket(packet.getString())); }

	friend struct ServerGameObject;
	friend struct UnitHistory;
	friend struct ServerChronicle;
};
// The simulation's time per part so far (ms, summed over the steps since the program started;
// the "profileSim" report every 10 s starts them again unless g_simProfileQuiet), for the
// simulation profiling test (Test_SimProfile). "tree" includes "ai".
struct SimProfileTotals {
	double total = 0, sequences = 0, tree = 0, ai = 0, orders = 0, movement = 0, sight = 0;
	uint64_t steps = 0, objects = 0, movers = 0;
	// with profileSim only: orders' time per order, the walking objects' movement parts
	std::map<std::string, double> byOrder;
	double mvPosition = 0, mvUpdate = 0, mvSpeed = 0, mvController = 0;
};
SimProfileTotals GetSimProfileTotals();
extern bool g_simProfileQuiet;
