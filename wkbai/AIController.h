// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include "gameset/Plan.h"
#include "GameObjectRef.h"
#include "Naval.h"
#include "util/vecmat.h"
#include <map>
#include <set>
#include <memory>
#include <string>
#include <vector>

struct ServerGameObject;
struct OrderBlueprint;
struct GSFileParser;
struct GameSet;
struct WorkOrder;
struct ObjectFinder;
struct GSCommission;
struct GameObjBlueprint;
struct SrvScriptContext;
template <typename T> struct SpecificFinderResult;

struct WorkOrderInstance {
	SrvGORef city;
	ObjectFinder* unitFinder;
	const WorkOrder* workOrder;
};

struct CommissionInstance {
	struct RequirementInstance {
		//const T* gsRequirement;
		int state = 0; // active, complete, stalled
	};
	struct CharacterRequirementInstance : RequirementInstance {

	};
	struct BuildingRequirementInstance : RequirementInstance {
		std::vector<SrvGORef> foundations;
	};
	struct UpgradeRequirementInstance : RequirementInstance {
		bool done = false;
	};

	const GSCommission* blueprint;
	bool forceBalance = false; // ACTIVATE_COMMISSION ... FORCE_BALANCE
	float suspendedSince = -1.0f; // game time the suspension condition became true, -1 when not suspended
	SrvGORef handlerObject;
	
	std::vector<CharacterRequirementInstance> characterReqInsts;
	std::vector<BuildingRequirementInstance> buildingReqInsts;
	std::vector<UpgradeRequirementInstance> upgradeReqInsts;
};

struct AIController {
	ServerGameObject* gameObj;
	const PlanNodeSequence* planBlueprint = nullptr; PlanNodeSequence::State planState;
	std::vector<WorkOrderInstance> workOrderInstances;
	// unit id -> the (city id, work order) that had the unit at the last update: a unit listed by
	// several work orders stays with that one while it still lists the unit
	std::map<uint32_t, std::pair<uint32_t, const WorkOrder*>> unitWorkOrder;
	// wounded attackers sent home: the next check (game time), how many so far
	float nextRetreatCheck = 0.0f;
	int retreated = 0;
	// attack waves sent: the next check (game time), how many, their units
	float nextWaveCheck = 0.0f;
	int waves = 0, waveUnits = 0;
	// focus fire: the next check (game time), the attack orders given so far
	float nextFocusFireCheck = 0.0f;
	int focusOrders = 0;
	// the first barracks: the next check (game time), the foundation laid down (none yet: null)
	float nextBarracksCheck = 0.0f;
	SrvGORef firstBarracks;
	bool firstBarracksDone = false;
	// the opponent model (aiAdapt): enemy soldiers met, by "I'm A Military Unit" (1 heavy
	// infantry, 2 light infantry, 3 heavy cavalry, 4 light cavalry), fading; the personality's
	// army make-up as it was set up (-1: not read yet); the enemy who attacked the base most
	// lately, and when; the next checks
	float enemySeen[5] = {};
	float baseMix[4] = { -1.0f, -1.0f, -1.0f, -1.0f };
	uint32_t grudgePlayer = 0;
	float grudgeTime = -1.0f;
	float nextAdaptScan = 0.0f, nextAdaptMix = 0.0f;
	int mixChanges = 0;
	// waves walking to their rally point before they attack together; wait: the longest they wait
	// for the slow ones (the walk of the farthest at 2 m/s, and 30 s)
	struct GatheringWave { uint32_t army, target; Vector3 rally; float since, wait; };
	std::vector<GatheringWave> gatheringWaves;
	// waves' formations marching in Column to 50 m short of their target, then in Line (Wedge:
	// heavy cavalry) before they charge; lined: the game time they were put in Line, else < 0
	struct MarchingFormation { uint32_t formation, target; Vector3 point; float since, lined; };
	std::vector<MarchingFormation> marchingFormations;
	int formationsSent = 0;
	std::vector<CommissionInstance> commissionInstances;

	// The advanced AI (AIAdvanced.cpp, "aiAdvanced"): whether this player has it (-1: not yet
	// decided), the defenders out (unit id: where, since when), its waves (to bring home when
	// losing, or on to the next building), and counts for the census
	int advancedState = -1;
	float nextAdvancedCheck = 0.0f, nextAdvancedWaveCheck = 0.0f;
	struct Defending { Vector3 at; float since; };
	std::map<uint32_t, Defending> defenders;
	struct AdvancedWave { uint32_t army, target; Vector3 targetAt; size_t size; };
	std::vector<AdvancedWave> advancedWaves;
	float nextLifelineCheck = 0.0f, nextFreePeasant = 0.0f;
	float nextGuardCheck = 0.0f;
	int guardTrained = 0; // the home guard's soldiers ordered (homeGuard)
	int surplusTrained = 0; // the surplus's soldiers ordered (homeGuard, with aiWar)
	int homeGuard(float now);
	int trained = 0; // soldiers ordered by a Lua AI's ai.train
	int lifelines = 0; // the food given by the lifeline (AIController::update)
	int freePeasants = 0; // the opening's gifts of a peasant's food (the same place)
	// wkbai's seasons: the food kept back for the winter (no spending below it, canAffordObject)
	float winterReserve = 0.0f, nextWinterCheck = 0.0f;
	// the ministry AI's resources kept back (food, wood, gold; no spending below them): the Builders' for a
	// mill or the plan's next building, Research's for a top-tier research (MinistryEconomy.cpp)
	float reserveBuild[3] = { 0.0f, 0.0f, 0.0f }, reserveResearch[3] = { 0.0f, 0.0f, 0.0f };
	// and the Generals' budgets for their requisitions (Ministry::Mission::funds), on top
	float reserveWar[3] = { 0.0f, 0.0f, 0.0f };
	// the ministry AI's answer to a rush at home (MinistryEconomy.cpp, Labour): the peasants may fight,
	// and the war layer's militia rule (no militia while 5 soldiers are free) leaves the switch alone
	bool ministryMilitia = false;
	// the ministry AI's Labour, farms before walls (MinistryEconomy.cpp): the work orders put nobody on
	// the walls ("Build Wall"), whose wood is paid when a builder begins a piece
	bool ministryNoWalls = false;
	// farms placed before the Stables and the other buildings that train fighters, the first Barracks
	// apart (Labour sets it, MinistryEconomy.cpp; 0: aiEarlyFarms for everyone)
	int ministryEarlyFarms = 0;
	float ministryReserve(int r) const { return (reserveBuild[r] > reserveResearch[r] ? reserveBuild[r] : reserveResearch[r]) + reserveWar[r]; }
	// wkbai's seasons and weather, the AI's answers (AIWeather.cpp, "aiWeather"): whether this
	// player has them (-1: not decided yet); the units the weather moved, out of the work orders',
	// the war layer's and focus fire's hands until released (the scripts' army or formation they
	// were taken out of, why, until when, when last sent); the burning buildings whose garrison was
	// let out; when a wave was first held; counts for the census
	// (and the order it had, given back on release: the scripts' first builders have theirs from
	// the scripts, not from a work order, and their opening waited for good when it was lost)
	struct WeatherHold { float until = 0.0f, sent = 0.0f; uint32_t parent = 0, target = 0; const OrderBlueprint* order = nullptr; uint8_t why = 0; };
	std::map<uint32_t, WeatherHold> weatherHeld;
	std::map<uint32_t, float> weatherUngarrisoned;
	int weatherState = -1;
	float nextWeatherCheck = 0.0f, waveHeldSince = -1.0f;
	int weatherCurrentRetreats = 0; // out of the river currents' harmful water (AIWeather.cpp)
	int weatherSheltered = 0, weatherIceRetreats = 0, weatherFloodRetreats = 0, weatherTideRetreats = 0, weatherFireRetreats = 0, weatherExtinguish = 0, weatherUngarrisons = 0;
	int wavesHeldCold = 0, wavesHeldIce = 0, wavesHeldNight = 0, nightWaves = 0, wavesHeldTide = 0;
	bool weatherActive();
	void weatherUpdate();
	bool weatherHolds(uint32_t id) const { return !weatherHeld.empty() && weatherHeld.count(id) != 0; }
	// whether the war layer may take the unit: not held, or only kept home from the cold or heat
	bool weatherPoolable(uint32_t id) const { auto it = weatherHeld.find(id); return it == weatherHeld.end() || it->second.why <= 2; }
	void weatherWaveSent();
	void weatherHold(ServerGameObject* u, int why, float until, const Vector3* moveTo, ServerGameObject* target = nullptr, int order = -1);
	void weatherRelease(uint32_t id);
	// a new wave from base at the target: whether the weather says wait (harmful cold or heat, the
	// thaw, the coming night)
	bool weatherHoldsWave(const Vector3& base, ServerGameObject* target, bool striking);
	// the soldiers kept home: more at night
	size_t weatherKeep(size_t available, size_t keep);
	// no foundation where a flood could reach
	bool weatherAvoidsSite(const Vector3& pos);
	std::string weatherCensus() const;
	int threatsMet = 0, defendersSent = 0, peasantsFled = 0, wavesHeld = 0, wavesRecalled = 0, wavesRetargeted = 0;
	bool advanced();
	// the war layer (AIAdvanced.cpp, "aiWar"): its defence forces (an army of its own at a
	// place, until no enemy has been there for 6 s), its waves (army, target, the enemy player,
	// size at launch), the enemy to strike back at and until when, and counts for the census
	struct WarDefence { uint32_t army; Vector3 at; float radius, clearSince; };
	std::vector<WarDefence> warDefences;
	struct WarWave { uint32_t army, target, enemy; size_t size; std::vector<uint32_t> members; };
	std::vector<WarWave> warWaves;
	float nextWarCheck = 0.0f, lastWarWave = -1.0f;
	bool lastWaveAtHuman = false; // every other wave goes for a human
	uint32_t counterPlayer = 0;
	float counterUntil = -1.0f;
	int warThreats = 0, warDefenders = 0, warWavesSent = 0, warWaveUnits = 0, warCounters = 0, warRetargets = 0, warRetreats = 0, warEngaged = 0, warBreaches = 0;
	void warUpdate();
	// the ministry AI (Ministries.h) commands this player's attacks: the war layer defends but sends
	// no waves, and leaves the missions' armies and units alone (set by its War department)
	// (ministryDefence: the ministry AI's War defends too, the war layer not at all)
	bool ministryWaves = false, ministryTraining = false, ministryDefence = false;
	std::set<uint32_t> ministryArmies, ministryUnits;
	// the ministry AI's Labour: the peasants it gave work of its own (the work orders leave them
	// alone), the most peasants it wants (-1: no cap) and how many there are (AISpawnAllowed
	// refuses peasants at the cap)
	std::set<uint32_t> ministryHeld;
	int ministryPeasantCap = -1, ministryPeasants = 0;
	// the AI at sea (Naval.h, "aiNaval"): its navy and ferries; the units on a ferry (boarding,
	// aboard, landing), which the war layer, the waves and the ministries leave alone
	Naval::State naval;
	std::set<uint32_t> navalUnits;
	// the war layer's pool: the fighters at home, and the scripts' idle or not-fighting attackers
	// near the base; not those in the armies `mine` nor the units `inWaves`
	std::vector<ServerGameObject*> warPool(const Vector3& base, const std::set<uint32_t>& mine, const std::set<uint32_t>& inWaves);
	// for the ministry AI: the same, without the war layer's own defenders and waves
	std::vector<ServerGameObject*> freeFighters(const Vector3& base);
	// the characters under this player that fight (soldiers, armed ones without a class: Monks)
	int fighters() const;
	// a Lua AI (AIAdvanced.cpp, LuaAI\<name>.lua) steering this player: whether it has one (made
	// the first time), its state, when it thinks next, its errors
	std::shared_ptr<struct LuaAIState> luaAI;
	float nextLuaThink = 0.0f;
	int luaErrors = 0;
	// its state for a save game (the script's saveState(): numbers, strings, booleans and tables,
	// as JSON), empty: none to keep (no Lua AI running); saveable: false when one runs without
	// saveState and loadState (a lockstep guest then can't join from a snapshot)
	std::string luaStateText(bool* saveable = nullptr);
	// a loaded game's, given to the script's loadState() once it is started (luaActive)
	std::string luaPendingState;
	bool luaActive();
	void startLuaAI(const std::string& name);
	void luaThink();
	// the Lua AI's name and its census() text (the AI test), empty without one
	std::string luaCensus();
	ServerGameObject* launchWave(const std::vector<ServerGameObject*>& members, ServerGameObject* target, ServerGameObject* home);
	// walks the units to a point as the original's scripts do: the game set's "Move To" at a
	// marker there; returns whether they were sent
	static bool moveUnitsTo(const std::vector<ServerGameObject*>& units, ServerGameObject* player, const Vector3& point);
	void advancedUpdate();
	// the enemy settlement worth attacking most for what guards it, among those the wave would
	// outmatch (1.4 times their strength; any, if anyway), as the building to attack; null: none
	ServerGameObject* advancedWaveTarget(const std::vector<ServerGameObject*>& wave, const Vector3& home, bool anyway);
	static float forceStrength(const std::vector<ServerGameObject*>& units, const std::vector<ServerGameObject*>& against);
	
	// whether an AI runs this player (a plan, commissions or work orders, and no client)
	bool isAI() const;
	// its own state (the timers, waves, holds, counts: not the plan's progress, the work orders
	// and commissions, which the save's AI_CONTROLLER has, nor a Lua AI's), as a JSON object's
	// text, and back (the save's "aistate" section, ServerSave.cpp); empty: as a new one
	std::string stateText() const;
	void loadState(const std::string& text);
	AIController(ServerGameObject* obj) : gameObj(obj) {}
	void parse(GSFileParser& gsf, const GameSet& gs);
	void update();

	void activatePlan(int planTag);
	void abandonPlan();
	void registerWorkOrder(ServerGameObject* city, ObjectFinder* unitFinder, const WorkOrder* workOrder);
	// DEREGISTER_WORK_ORDER (mods; WKB.exe 0x4cf830): the city's work orders for those units dropped
	void deregisterWorkOrder(ServerGameObject* city, ObjectFinder* unitFinder);
	void activateCommission(const GSCommission* commission, ServerGameObject* handler, bool forceBalance = false);
	void deactivateCommission(const GSCommission* commission, ServerGameObject* handler);
};

// IS_DISCOVERED's memory (which objects each player has discovered), for the save's "discovered"
// section, and back (gameset/values.cpp)
std::string DiscoveredSaveText();
void DiscoveredLoadText(const std::string& text);
// Whether one of the buildings may spawn the type now (gameset/values.cpp)
bool AISpawnAllowed(const GameObjBlueprint* type, const SpecificFinderResult<ServerGameObject>& buildings);
// Whether the type is a peasant and the player's ministry AI has its peasants at the cap (gameset/values.cpp)
bool AIPeasantCapped(const GameObjBlueprint* type, const ServerGameObject* player);
// How many characters each character requirement of the commission needs, evaluated for its
// handler; with forceBalance, a requirement none of whose ladder's types can be spawned now
// gives what it still misses to the others that can and need some (gameset/values.cpp)
std::vector<int> AICharacterNeeds(const GSCommission* commission, SrvScriptContext* handlerCtx, bool forceBalance);
// The aggressive AI (Server::aggressiveAI): wraps the Kingmaker equations it changes (gameset/values.cpp)
void InstallAIAggressionOverrides(GameSet& gs);

// the Lua AIs there are (LuaAI\*.lua, redata's and the mods'), by name; one's game path
std::vector<std::string> ListLuaAIs();
std::string LuaAIPath(const std::string& name);

// an AI unit attacks: its DEFAULT_ATTACK_COMMAND (else the "Attack" order)
void AIAttack(ServerGameObject* unit, ServerGameObject* target);
