// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include <list>
#include <map>
#include <deque>
#include <vector>
#include <map>
#include <set>
#include <unordered_set>
#include "common.h"
#include "file.h"
#include "util/vecmat.h"
#include "NetMaps.h"
#include "Camera.h"
#include "Wind.h"
#include "scene.h"
#include <cstdarg>
#include "TimeManager.h"
#include "GameObjectRef.h"

struct GameSet;
struct GSFileParser;
struct GameObjBlueprint;
struct Server;
struct NetLink;
struct Command;
struct Terrain;
struct ClientInterface;
struct FogOfWar;
struct Client;
struct CameraPath;

struct ClientGameObject : SpecificGameObject<Client, ClientGameObject> {
	using Program = Client;
	ClientGameObject(uint32_t id, const GameObjBlueprint *blueprint) : SpecificGameObject<Client, ClientGameObject>(id, blueprint) {}
	SceneEntity sceneEntity;
	std::unordered_map<int, int> buildingOrderCountMap;
	// ENABLE_/DISABLE_SHADOW (mods): -1 as its type has it, 0 no static shadow, 1 one
	int8_t shadowSwitch = -1;
	// The forest (gfx/Forest.h, ClientInterface::drawObject): this tree's slot while forestGen is
	// the forest's, and what its look was worked out from (checked each frame; zeroed before it
	// is filled, so that it compares with memcmp)
	struct ForestKey {
		Vector3 position, orientation, scale;
		const GameObjBlueprint* blueprint;
		int subtype, appearance, animationIndex, animationVariant;
		uint32_t flags;
		int color;
	};
	int forestSlot = -1;
	uint32_t forestGen = 0;
	// set by every change the client makes to it (its messages, updatePosition): the forest's
	// still trees not set are not looked at again (ClientInterface::forestStill)
	bool forestDirty = true;
	// sets it, and lists it for the drawing if its blueprint has groups of still trees
	// (Client::forestMarks): always this, never forestDirty alone
	void markForest();
	// the drawing's frame (ClientInterface::forestFrame) it was last drawn in
	uint64_t drawnFrame = 0;
	ForestKey forestKey;
	// the server's associations, mirrored (NETCLIMSG_OBJECT_ASSOCIATION): FINDER_ASSOCIATES and
	// FINDER_ASSOCIATORS on the client (command buttons' conditions)
	std::map<int, std::set<CliGORef>> associates, associators;

	void updatePosition(const Vector3& newposition);
	void updateOccupiedTiles(const Vector3& oldposition, const Vector3& oldorientation, const Vector3& newposition, const Vector3& neworientation);
};

struct Client : SpecificGameState<ClientGameObject, ProgramType::CLIENT>
{
	using GameObject = ClientGameObject;
	static Client *instance;

	//GameSet *gameSet;

	TimeManager timeManager;
	// the game started paused and hasn't begun (Server::holdStart): the hint on the screen
	bool startHeld = false;
	// a multiplayer game's pause allowance (NETCLIMSG_TIME_SYNC, Server::pauseMinutes): on, the
	// player who paused (0 none), the minutes in each window as ms, the window's length, the times
	// used by player id; the speed is fixed
	struct PauseInfo {
		bool limited = false;
		uint32_t owner = 0, allowanceMs = 0, windowMs = 0;
		std::map<uint32_t, uint32_t> usedMs;
		uint32_t at = 0; // SDL ticks when it came (the owner's time goes down meanwhile)
		uint32_t leftMs(uint32_t player) const
		{
			const auto it = usedMs.find(player);
			const uint32_t used = it != usedMs.end() ? it->second : 0;
			return used < allowanceMs ? allowanceMs - used : 0;
		}
	} pauseInfo;
	// counts the colour changes (a player's: all its trees' look; ClientInterface::forestStill)
	uint32_t forestEpoch = 0;
	// the objects marked since the last drawing whose blueprint has groups of still trees
	// (ClientGameObject::markForest): drawn one by one when their group is passed over
	std::vector<uint32_t> forestMarks;
	// the objects tick() steps each frame, by id: marked when a movement or a flight starts and
	// at creation for a type laid on the ground or sounding from its animations; dropped once
	// none of that holds (tickActiveIds: the same ids, for marking once)
	std::vector<uint32_t> tickActive;
	std::unordered_set<uint32_t> tickActiveIds;
	void tickMark(const ClientGameObject* obj) {
		if (tickActiveIds.insert(obj->id).second)
			tickActive.push_back(obj->id);
	}
	static bool needsTick(const GameObjBlueprint* bp);

	//ClientGameObject *level;
	//std::map<uint32_t, ClientGameObject*> idmap;

	// the chat and the game's lines, the last MAX_CHAT at most: past it the oldest half goes
	// (chatTrimmed counts them, so a reader's place stays right). A host or a relay anyone may run
	// that sent lines without end had each kept, and the lobby copied all of them every time
	std::vector<std::string> chatMessages;
	size_t chatTrimmed = 0;
	static constexpr size_t MAX_CHAT = 1000;
	LineRate chatLogged{ 200.0f, 20.0f }; // (the lines the log takes; the chat has them all)
	void addChat(std::string line);
	// Multiplayer guests: the lobby as the host shows it (NETCLIMSG_LOBBY_STATE), and its parts so far
	std::string lobbyState, lobbyStateParts;
	// Agent control: the players an agent plays, by name (NETCLIMSG_AGENT_PLAYERS); and what this
	// client told its server last (NETSRVMSG_AGENT_STATE; -1: not yet, on this link)
	std::vector<std::string> agentPlayers;
	int agentStateSent = -1;
	NetLink* agentStateLink = nullptr;
	// a running game's places for this guest (NETCLIMSG_SEATS), as lobbyState; awaitingSeat until
	// it takes one or watches
	std::string seats, seatsParts;
	bool awaitingSeat = false;
	// it watches the game (NETCLIMSG_SPECTATOR)
	bool spectator = false;
	// the host turned it away (NETCLIMSG_JOIN_REFUSED): why
	std::string refusedReason;
	// Watching through the spectator relay (relay/RelayProtocol.h; QuickStartMenu): the game asked
	// for and the password given (its proof answers the relay's challenge, the password itself is
	// never sent); the relay's welcome came, with how late the game is shown (s)
	std::string relayGame, relayPassword;
	// the host's mods through the relay: the session's list (sessionMods once their files came)
	std::string relayModSession;
	// one of the host's mod files, under HostMods\<index>\ (from the host or the relay)
	void writeHostModFile(const std::string& index, const std::string& path, uint64_t time, std::string_view data);
	// a path of a host's mod file as it may be written: folders and a name, each one Windows takes
	// as a file's (no device as CON or COM1, nothing it refuses or drops: writeHostModFile)
	static bool HostModPathOk(const std::string& path);
	static constexpr uint32_t MAX_HOST_MOD_FILES = 100000;
	static constexpr size_t MAX_HOST_MODS = 1000;
	uint32_t hostModFiles = 0; // (written under HostMods this session)
	// why the host's mods aren't whole here (a full disk, too many): the game isn't joined with
	// them (QuickStartMenu)
	std::string hostModsFailed;
	bool hostModNamesBad = false; // (one left out for its name: logged once)
	bool relayWelcomed = false;
	uint32_t relayDelay = 0;
	// the link to the relay (sendRelayHello; none on a host's): until the game starts on this
	// computer's own server, only the relay's packets are read from it. Its challenge answered
	// (once: each answer is a password hash of 64 MB and a tenth of a second)
	NetLink* relayLink = nullptr;
	bool relayAnswered = false;
	uint64_t hostModBytes = 0; // (written under HostMods this session: writeHostModFile)
	void sendRelayHello(const std::string& game, const std::string& name);
	// the host's map regions (NETCLIMSG_HOST_DATA), counted up with each that arrives; the parts
	// of the ones arriving
	std::string hostRegions;
	int hostRegionsSerial = 0;
	// wkbai's day and night, seasons and weather, as the server last sent them (NETCLIMSG_ENVIRONMENT);
	// environmentActive false: none (the map's own sun, no weather)
	bool environmentActive = false;
	bool environmentSkyKnown = false; // the game's sky (environmentSettings.skyWeather, skyCover) came
	EnvironmentSettings environmentSettings;
	EnvironmentState environment;
	int environmentWeatherHeld = -1; // the debug panel's weather held on the server (-1: none)
	float environmentWeatherEnds = 0.0f; // the game time the weather changes next (1e30: never)
	int environmentCloudsAbove = -1; // a script's clouds from above (-1: this client's own setting, 0 off, 1 on)
	int environmentWeatherNext = -1; // the weather that comes then (-1: not known), for the veils ahead of it
	// the lobby's Clear Fog Of War (Server::clearFogOfWar, with NETCLIMSG_ENVIRONMENT): on, no fog
	// of war (everything on the map shown); off until the server says
	bool clearFogOfWar = false;
	// wkbai's wind as the server last sent it (NETCLIMSG_WIND; its settings in environmentSettings):
	// windActive false: the lobby's wind is off (the fixed look from before)
	bool windActive = false;
	// wkbai's tides as the server last sent them (NETCLIMSG_TIDE; the settings in
	// environmentSettings): tideActive false: off (the sea at the map's level); tideSerial counts
	// the messages (the tide's map worked out again)
	bool tideActive = false;
	int tideSerial = 0;
	WindState wind;
	// EXIT_TO_MAIN_MENU for this client's player (NETCLIMSG_EXIT_TO_MENU): a guest leaves the game
	bool exitToMenu = false;
	// the players whose game is over (NETCLIMSG_PLAYER_FINISHED, Server::finishedPlayers): 1 won,
	// 2 lost, by id. The client's own in it: no fog of war, every player's statistics.
	std::map<uint32_t, uint8_t> finishedPlayers;
	// the client's player's outcome: 0 still playing, 1 won, 2 lost
	int ownOutcome() const;
	// wkbai's unit history (NETCLIMSG_UNIT_HISTORY): the tracked units' names, births, kinds
	// (UnitHistory::Kind) and flags (UnitHistory::Flags), by id; the kills to become a hero; the
	// heroes made since the interface last looked (their ids)
	struct UnitInfo { std::string name, birthName; float birth = 0.0f; uint8_t kind = 0, flags = 0; };
	std::unordered_map<uint32_t, UnitInfo> unitInfo;
	int heroThreshold = 0;
	std::vector<uint32_t> newHeroes;
	// the server's timeline lines (NETCLIMSG_CHRONICLE), for the interface's GameChronicle, and
	// the parts of the one arriving
	std::vector<std::string> chronicleIn;
	std::string chronicleParts;
	// the trees and bushes a wildfire burned (their ids): drawn charred, bare of leaves
	std::set<uint32_t> charredTrees;
	// those a fire reached while this client watched (not the ones of a save or a game joined): the
	// game time it did, for their burning (ClientInterface: the tree burns, chars while burning,
	// then the fire dies down); dropped when it has
	std::unordered_map<uint32_t, float> treeBurnStart;
	// how far each of them has burned: the time last seen, its fire's age (faster in rain and cold)
	std::unordered_map<uint32_t, std::pair<float, float>> treeBurnAges;
	// the burning ground's flames (ClientInterface): how large, by what burns there; when looked up
	std::unordered_map<uint32_t, std::pair<float, float>> groundFireScales;
	// the burning buildings' fires the weather is putting out (NETCLIMSG_FIRE_SHARES): id, the
	// share left (0..1); the flames drawn that much smaller (FireFx::SetShares)
	std::unordered_map<uint32_t, float> fireShares;
	// wkbai's peasant lodging (NETCLIMSG_SHELTERED): the sleepers inside each shelter, by id, and
	// why they are in (1 the night, 2 the winter); shelteredOf: the count shown for a building (0:
	// none, or another player's: only the own are shown, or all with no player of its own)
	std::unordered_map<uint32_t, uint16_t> sheltered, shelteredParts;
	uint8_t shelteredWhy = 0;
	int shelteredOf(const ClientGameObject* building) const;
	std::map<int, std::string> hostDataParts;
	// the host's mods for this game (NETCLIMSG_HOST_DATA 3): the session to mount, JSON; the
	// folder its sent files went to
	std::string sessionMods;
	bool sessionModsReady = false;
	// this computer's mods (ModManifest), to the host before the hello
	void sendModManifest();
	// The loading screen's rows (NETCLIMSG_LOADING_STAGES): stage, colour index, this client's own
	struct LoadingRow { int stage, colour; bool own; std::string name; }; // (stage: wkbai's loading percentage, 0-100)
	std::vector<LoadingRow> loadingRows;
	// the host waits for the players' loads (the game's clock stands): the loading screen stays
	bool loadingWaitForOthers = false;
	// The host's AI General files being received (NETCLIMSG_GAME_SET_FILE)
	std::map<std::string, std::string> hostFiles;
	std::set<std::string> hostFilesComplete;
	// (what hostFiles holds, and whether more was left out: 4096 files, 64 MB at most)
	uint64_t hostFilesBytes = 0;
	bool hostFilesOver = false;

	NetLink *serverLink;

	Camera camera;
	Vector3 storedCameraPosition, storedCameraOrientation;
	int cameraMode = 0;
	const CameraPath* cameraCurrentPath = nullptr;
	int cameraPathIndex = -1;
	std::vector<std::pair<Vector3, Vector3>> cameraPathPos;
	std::vector<float> cameraPathDur;
	uint32_t cameraStartTime;
	// as WKB.exe's (RE repo docs/re/campaign-comparison.md): game time, or the real clock when the
	// time was locked or paused as the path started; looping from the first INTERPOLATE_TO
	bool cameraRealClock = true, cameraPathLoop = false;
	float cameraStartGameTime = 0.0f;
	size_t cameraLoopFrom = 0;

	ClientInterface *cliInterface;
	// the player's memory of the trees under the fog of war (FogOfWar, the client interface's):
	// told before a server message changes a tree, and of new objects
	FogOfWar* treeMemory = nullptr;

	bool localServer;
	// a lockstep game's start from the host (NETCLIMSG_LOCKSTEP 'B', JSON): the guest's menu then
	// sets the game up on a server of its own (QuickStartMenu, SetUpLockstepGame); this client
	// reads nothing more from the host
	std::string lockstepBegin;
	std::string lockstepPrepare; // the level to load meanwhile ('P', before the start)
	std::string lockstepFile; // its save game's file ('F'), when the start is one
	// The host's map (NetMaps.h): its offer (NETCLIMSG_MAP_OFFER; serial counts the offers), the
	// parts coming (NETCLIMSG_MAP_FILE, after NETSRVMSG_MAP_STATE asked for them)
	struct MapOffer {
		std::string gamePath, title, hash;
		uint64_t bytes = 0;
		int serial = 0;
	} mapOffer;
	NetMaps::Receiver mapReceiver;
	void sendMapState(uint8_t state, const std::string& hash);
	CliGORef clientPlayer;

	// The game text windows showing: window index -> its page (-1: closed by its button);
	// gtwOrder: when each was shown (a serial number, the newest on top)
	std::map<int, int> gtwStates;
	// the text windows whose last page has been shown since they opened (WKB.exe greys a
	// several-page window's Close until then)
	std::set<int> gtwReadAll;
	std::map<int, uint32_t> gtwOrder;
	uint32_t gtwSerial = 0;
	// The player's mission objectives (NETCLIMSG_MISSION_OBJECTIVES_*): the active set (-1: none),
	// its entries' keys and states (MissionObjectives::State), a counter of the entries shown
	std::vector<std::pair<std::string, uint8_t>> objectiveEntries;
	int missionObjectives = -1;
	uint32_t objectivesChanged = 0;
	// Diplomacy (ServerDiplomacy.cpp): the offers between players ((from, to) -> status), the top
	// bar's Diplomacy, Global Diplomacy and Tributes buttons, the AI Generals' messages to show
	// one after another, and the notices (Language keys, with the player in whose colour)
	std::map<std::pair<uint32_t, uint32_t>, int> diplomaticOffers;
	// Disguises (NETCLIMSG_DISGUISE, _UNMASK): by object id, the look the player's enemies see,
	// unless unmasked for this client's player; disguiseFor: the one this client sees (none for
	// its own and its allies' objects)
	struct Disguise {
		const GameObjBlueprint* blueprint = nullptr;
		int subtype = 0, appearance = 0;
		bool unmasked = false;
	};
	std::map<uint32_t, Disguise> disguises;
	const Disguise* disguiseFor(CommonGameObject* obj);
	// REVEAL_FOG_OF_WAR for this client's player (NETCLIMSG_FOG_REVEAL): the object seen around
	// it until the game time `until` (< 0: for good), radius in 5 m tiles
	struct FogReveal { uint32_t object; float until, radius; };
	std::vector<FogReveal> fogReveals;
	// the mods' script actions (RE repo docs/re/keyword-coverage.md): DISPLAY_SAVE_GAME_MENU,
	// SET_ACTIVE_MISSION_OBJECTIVES_MAP_GRAPHIC's picture, PLAY_LOOPED_SOUND's sounds (until
	// STOP_SOUND of their source or either object is gone)
	bool saveMenuRequested = false;
	std::string objectivesMapGraphic;
	struct LoopedSound { uint32_t source; int soundTag; uint32_t target; };
	std::vector<LoopedSound> loopedSounds;
	// the minimap alerts going (NETCLIMSG_MINIMAP_ALERT): a blinking dot or collapsing circles at
	// (x, z), colour 0xRRGGBB or 0xFF0000nn (player colour nn), from SDL tick `start`
	struct MinimapAlert {
		bool circle = false;
		float x = 0, z = 0;
		uint32_t colour = 0xFFFFFF;
		float seconds = 1;
		int circles = 1;
		uint32_t start = 0;
	};
	std::vector<MinimapAlert> minimapAlerts;
	// the last four warnings' places (x, z), the latest first (one per place: a new alert within
	// 25 m of a kept one moves it to the front), for Home; warningCycle: Home's next pick
	std::vector<std::pair<float, float>> warningPlaces;
	// DISABLE_GAME_INTERFACE: no HUD and no orders for this player (NETCLIMSG_GAME_INTERFACE)
	bool gameInterfaceEnabled = true;
	// UNLOCK_LEVEL this session (also noted in saved\Unlocked Levels.txt)
	std::set<std::string> unlockedLevels;
	// the mission objectives entries' position markers, by entry key (kind 1: a place, 2: an
	// object, followed)
	struct ObjectiveMarker { int kind = 0; float x = 0, z = 0; uint32_t object = 0; };
	std::map<std::string, ObjectiveMarker> objectiveMarkers;
	size_t warningCycle = 0;
	struct DiplomacyButton {
		bool enabled = false, set = false; // set: by ENABLE_/DISABLE_..._WINDOW (else the default)
		std::string tooltip;
		bool news = false;                  // flashes until its window is opened
	};
	DiplomacyButton diplomacyButtons[3];
	struct ChatDisplay {
		uint32_t from = 0;
		std::string key;
		std::vector<float> values;
	};
	std::deque<ChatDisplay> chatDisplays;
	struct Notice {
		std::string key;
		uint32_t player = 0;
		uint32_t time = 0; // SDL ticks
	};
	std::vector<Notice> notices;
	void addNotice(const std::string& key, uint32_t player);
	void sendDiplomaticStatus(uint32_t player, int status);
	void sendDiplomaticOffer(uint32_t player, int status);
	void sendTribute(uint32_t player, int item, float amount);
	void sendPatrol(CommonGameObject* obj, bool more, const Vector3& point);
	// Sets a showing window's page and plays that page's ACTIVATION_SOUND
	void setGameTextWindowPage(int gtwIndex, int page);
	bool isMusicPlaying = false;

	struct SpecialEffect {
		SceneEntity entity;
		CliGORef attachedObj;
		float startTime;
	};
	std::list<SpecialEffect> specialEffects;
	std::multimap<std::pair<CliGORef, int>, SceneEntity> loopingSpecialEffects;

	int dbgNumMessagesPerTick = 0, dbgNumMessagesInCurrentSec = 0, dbgNumMessagesPerSec = 0;
	uint32_t dbgLastMessageCountTime = 0;

	//void loadSaveGame(const char *filename);
	//ClientGameObject *createObject(GameObjBlueprint *blueprint, uint32_t id = 0);

	Client(bool localServer = false) : 
		serverLink(nullptr), cliInterface(nullptr), localServer(localServer) {instance = this;}

	//ClientGameObject* findObject(uint32_t id) { auto it = idmap.find(id); if (it != idmap.end()) return it->second; else return nullptr; }

	void loadFromServerObject(Server &server);

	void tick();

	void sendMessage(const std::string &msg);
	void sendLobbyHello(const std::string& name, const std::string& password = std::string());
	// a running game: the place to take (a player id from seats), 0: watch
	void sendTakeSeat(uint32_t playerId);
	void sendLobbyRequest(const std::string& request);
	// faceTo: where to face at the end (a formation's right-drag; x < 0: nowhere)
	void sendCommand(ClientGameObject *obj, const Command *cmd, int assignmentMode, ClientGameObject *target = nullptr, const Vector3 & destination = Vector3(), const Vector3& faceTo = Vector3(-1,0,0));
	void sendPauseRequest(uint8_t pauseState);
	void sendLoadingStage(int stage);
	void readLoadingRows(struct BinaryReader& br);
	void peekLoadingRows();
	void sendStampdown(const GameObjBlueprint *blueprint, ClientGameObject *player, const Vector3 &position, bool sendEvent = false, bool inGameplay = false,
		const Vector3 &orientation = Vector3(0, 0, 0));
	void sendStartLevelRequest();
	void sendGameTextWindowButtonClicked(int gtwIndex, int buttonIndex);
	void sendCameraPathEnded(int camPathIndex);
	void sendGameSpeedChange(float nextSpeed);
	void sendTerminateObject(ClientGameObject* obj);
	void sendBuildLastStampdownedObject(ClientGameObject* obj, int assignmentMode);
	void sendCancelCommand(ClientGameObject* obj, const Command* cmd);
	// the environment's debug panel (F9): "name" = value (ServerEnvironment::debugSet)
	void sendEnvironmentDebug(const std::string& name, float value);
	// the F2 debugger's test tools at a place (ServerEnvironment::debugAt): "fire", "bigFire", "lightning"
	void sendEnvironmentDebugAt(const std::string& name, const Vector3& at);
	void sendPutUnitIntoNewFormation(ClientGameObject* obj);
	void sendCreateNewFormation();
	void sendSetBuildingSpawnedUnitOrderToTarget(ClientGameObject* obj, int commandIndex, ClientGameObject* target);
	void sendSetBuildingSpawnedUnitOrderToDestination(ClientGameObject* obj, int commandIndex, Vector3 destination, Vector3 faceTo = Vector3{ -1.0f, 0.0f, 0.0f });

	void attachInterface(ClientInterface *cliIface) { cliInterface = cliIface; }

private:
	//ClientGameObject * loadObject(GSFileParser & gsf, const std::string & clsname);
	ClientGameObject *createObject(const GameObjBlueprint *blueprint, uint32_t id = 0);
	void info(const char *fmt, ...) {
		va_list args;
		va_start(args, fmt);
		//vprintf(fmt, args);
		va_end(args);
	}
};
