// wkbai - the ministry AI's framework: each AI player a government of departments that share a
// blackboard (the RE repo's docs/engine/ai-ministries.md and ministry-framework.md)
//
// - Deterministic: every department runs on the simulation thread, at its own rate in game time,
//   staggered by player and department; the governments in player id order, the departments in
//   a fixed order. Nothing depends on the computer, and a save keeps it all (the "ai" section).
// - The blackboard: what the departments report (named numbers), what they ask for (requests
//   weighed by value x urgency x the asker's weight), the budgets the strategist sets, and which
//   department each worker is lent to (with a minimum time, so they don't swing back and forth).
// - The trace: "aiTrace" (wkconfig.json, or WKB_TRACE_AI): 1 for every AI, or a player's id;
//   lines "AITRACE player <id> t=<s> <department>: <text>".
//
// The departments of this first step only report (Economy, Labour). The game plays as before.

#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct Server;
struct ServerGameObject;

namespace Ministry {

	// the departments, in the order they run
	enum Dept : uint8_t { STRATEGIST, ECONOMY, LABOUR, BUILDERS, RESEARCH, WAR, GENERALS, INTELLIGENCE, DIPLOMACY, ADMIRALTY, DEPT_COUNT };
	const char* DeptName(int dept);
	int DeptFromName(const std::string& name); // -1 if none

	struct Request {
		uint32_t id = 0;
		uint8_t from = 0; // the department asking
		std::string what; // "peasants", "food", "wood", "gold", "stone", ... (no spaces)
		float amount = 0.0f, value = 0.0f, urgency = 0.0f;
		bool emergency = false;
		float since = 0.0f; // the game time it was asked
	};

	struct Grant {
		uint32_t request = 0;
		uint8_t to = 0;
		float amount = 0.0f;
	};

	struct Blackboard {
		std::map<std::string, double> reports; // "economy.food" -> 1200 (ordered: saved in order)
		std::vector<Request> requests; // in the order they were asked
		float weights[DEPT_COUNT] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
		std::map<std::string, double> budgets; // "war.income" -> 0.4 (shares the strategist sets)
		struct Assignment { uint8_t dept = 0; float since = 0.0f; };
		std::map<uint32_t, Assignment> assignments; // worker id -> the department it is lent to
		uint32_t nextRequestId = 1;

		void report(const std::string& key, double value) { reports[key] = value; }
		double get(const std::string& key, double otherwise = 0.0) const;

		// a request; returns its id. A department asking again for the same thing replaces its
		// request (keeping its id and since)
		uint32_t ask(uint8_t from, const std::string& what, float amount, float value, float urgency, bool emergency, float now);
		void withdraw(uint8_t from, const std::string& what);
		const Request* find(uint8_t from, const std::string& what) const;
		// a request's weight: value x urgency x the asker's weight
		float priority(const Request& r) const { return r.value * r.urgency * weights[r.from]; }
		// Shares out an amount of a thing among its requests: emergencies first, then by priority;
		// ties by department order, then by id. A request gets what it asked for while there is
		// enough, the last one what is left.
		std::vector<Grant> allocate(const std::string& what, float available) const;

		// lends a worker to a department: refused (false) while it has been with another for less
		// than minHold seconds, unless it is an emergency
		bool assign(uint32_t worker, uint8_t dept, float now, float minHold, bool emergency);
		int assignedTo(uint32_t worker) const; // -1: none
	};

	// What the AI knows of the others (Intelligence): only what its units and buildings saw (or all,
	// with "aiVision" 1), with when; and the threat map drawn from it
	struct Sighting {
		uint32_t id = 0, player = 0;
		bool building = false, peasant = false, fighter = false, palace = false, tower = false;
		uint8_t cls = 0; // the soldier's class (AIUtil::ClassOf)
		float power = 0.0f; // AIUtil::UnitPower when seen
		float x = 0.0f, z = 0.0f;
		float seen = 0.0f; // the game time it was last seen
		bool unwatched = false; // its last place has been out of our sight since
		// the movement (step 1 of the observations, 2026-12-20): the unit's own velocity (m/s,
		// smoothed over its sightings) and its army's (the mean of the fighters of its player within
		// 60 m of each other, seen in the same think: one soldier in a melee runs about, an army
		// marches); 0 for buildings and what stood still
		float vx = 0.0f, vz = 0.0f, avx = 0.0f, avz = 0.0f;
		std::string type; // the blueprint's name
	};
	// where a fighter probably is now: the last place moved on by its army's velocity for its age
	// (at most "predictMax" seconds), and how much its heading counts against us there: 1 + w cos,
	// cos between the army's heading and the way to the nearest of our buildings (towards: up to
	// 1 + w, away: down to 1 - w, alongside: 1; standing still: 1)
	struct Heading {
		float x = 0.0f, z = 0.0f, factor = 1.0f;
	};
	Heading Predict(const Sighting& s, float now, const std::vector<std::pair<float, float>>& ours, float weight, float predictMax);
	// how sure the picture still is of a sighting (step 2 of the observations, 2026-12-20): 1 when
	// seen, fading by its kind: a marching army fastest (it is elsewhere soon), a standing fighter
	// slower, a tower or building slowest (it stays where it was built). The seconds to fall to 37%,
	// WKB_MINTUNE decayArmy, decayUnit, decayBuilding (all 80 and spreadRate=0: as before step 2)
	struct Decay {
		float army = 60.0f, unit = 120.0f, building = 600.0f;
		static Decay Tuned();
	};
	float Certainty(const Sighting& s, float now, const Decay& d);
	struct Picture {
		std::map<uint32_t, Sighting> sightings; // by object id
		// the enemies' people seen in the last 10 minutes (fighters) or 20 (peasants) and not known to be
		// dead, by object id: longer than the sightings of characters, which War plans by (the posture's
		// estimate of an army, MinistryPosture.cpp)
		struct Known { uint32_t player = 0; bool peasant = false; float power = 0.0f, seen = 0.0f; };
		std::map<uint32_t, Known> known;
		float looked = -1.0f; // when Intelligence looked last: seen then, a sighting is in sight now
		// the threat map: per cell of CELL metres, the enemy fighters' and towers' power there and
		// in the cells around, fading with the sighting's age (a sighting a minute and a half old
		// counts a third); worked out from the sightings of the last think (on a worker thread)
		static constexpr float CELL = 40.0f;
		int width = 0, height = 0;
		std::vector<float> threat;
		float threatAt(float x, float z) const;
		// the most threat within the radius
		float threatNear(float x, float z, float radius) const;
		// the sightings of a player, of a kind
		std::vector<const Sighting*> of(uint32_t player) const;
	};

	// The AI General's character (the strategist's), each 0..1: from the Kingmaker personality's
	// items ("Aggression", "Treachery", ...), or an editor-made General's 14 stats
	struct Personality {
		float aggression = 0.5f, impatience = 0.5f, treachery = 0.5f, sneakiness = 0.5f;
		float raiding = 0.5f, siege = 0.5f, combined = 0.5f;
		float pride = 0.5f, greed = 0.5f, friendliness = 0.5f;
		bool read = false;
	};

	// A military mission (the strategist gives it, a General carries it out): a goal, a budget, an
	// abort condition
	struct Mission {
		enum Kind : uint8_t { SCOUT, RAZE, PALACE, RAID, KILL, DECOY, DEFEND, WATCH, CAMPAIGN, KIND_COUNT };
		enum State : uint8_t { ASSEMBLING, OUT, RETURNING };
		static const char* KindName(int k);
		uint32_t id = 0;
		uint8_t kind = RAZE, state = ASSEMBLING;
		uint32_t enemy = 0, target = 0; // the enemy player, the object aimed at (0: a place)
		float tx = 0.0f, tz = 0.0f; // where
		int want = 0; // units asked for
		int goal = 0; // buildings to raze, peasants or units to kill
		int progress = 0; // buildings razed so far
		float maxLoss = 0.6f; // the losses (share of the units) at which it may give up
		float duration = 0.0f; // a decoy's time out there
		float since = 0.0f, stateSince = 0.0f;
		int startUnits = 0, kills0 = 0;
		bool reinforced = false;
		// a defence's place: its radius, and since when no enemy has been there (-1: enemies there)
		float radius = 0.0f, clearSince = -1.0f;
		std::vector<uint32_t> units; // its units, the dead too (their kills count to its goal)
		// a target across the sea (Naval::Overseas): the ferry it went out on (Naval.h), and whether
		// it landed; saved (MISSION_SEA), as the ferries are (Naval::SaveText)
		uint32_t ferry = 0;
		std::vector<uint32_t> moreFerries; // (more than one cog's load: the others' ferries)
		bool landed = false;
		// A General's requisition (a campaign's; WKB_MINTUNE requisition=0 off). War gives the list with
		// the campaign: what is to be raised for it ("line": soldiers of any line type, else a unit type)
		// and how many were ordered. The General claims a budget for it (food, wood, gold), kept back from
		// every other spender (AIController::reserveWar), and spends it only on the list. Its sappers
		// march with it and build "fieldEngines" engines (Battering Rams, a Trebuchet where researched)
		// at a siege camp before the assault (cx, cz; until campUntil); the foundations they laid.
		struct Requisition { std::string name; int want = 0, got = 0; };
		std::vector<Requisition> reqs;
		float funds[3] = { 0.0f, 0.0f, 0.0f }, lastStock[3] = { -1.0f, -1.0f, -1.0f };
		float lastBuy = -1000.0f, lineCost[3] = { 60.0f, 0.0f, 20.0f };
		int fieldEngines = 0;
		float campUntil = 0.0f, cx = 0.0f, cz = 0.0f;
		std::vector<uint32_t> foundations;
		// The progress clock (MinistryWar.cpp, Progress): when it last came nearer, razed, killed or wore
		// its target down (-1: not looked yet), and the values then. And: called home as a whole
		float progressAt = -1.0f, bestLeft = 2.0f, bestDist = -1.0f;
		uint32_t progressTarget = 0;
		int progressRazed = 0, progressKills = 0;
		bool recalled = false;
	};

	// What another player did to this one and for it (Diplomacy's grudges and gratitude): the value
	// lost to it (units and buildings at their cost, peasants weighing more) and received from it
	// (tributes), both fading (a half-life of about 10 game minutes, shorter for a friendly General)
	struct Ledger {
		double lost = 0.0, received = 0.0;
		float at = 0.0f; // the game time the values are for
		int betrayals = 0; // losses while it was trusted
		int kills = 0; // units and buildings lost to it
	};

	// The posture (the strategist's goal; the RE repo's docs/engine/ministry-ai-posture.md)
	enum Posture : uint8_t { GROW, HOLD, STRIKE, SIEGE };
	const char* PostureName(int p);
	struct PostureState {
		uint8_t posture = GROW;
		float since = 0.0f;
		int changes = 0;
		// since when (-1: not now): the danger is over; a strike would be right; our army is too weak for
		// the attack; strong enough for a siege. And the lookouts lost when the strike became right
		float clear = -1.0f, ready = -1.0f, weak = -1.0f, strong = -1.0f;
		int lost = 0;
	};

	struct Government;

	struct Department {
		virtual ~Department() = default;
		virtual uint8_t id() const = 0;
		// game seconds between two thinks
		virtual float period() const = 0;
		virtual void think(Government& g) = 0;
		// the department's own state, as "<key> <value...>" lines (no line breaks in a value)
		virtual void save(const Government& g, std::vector<std::string>& lines) const {}
		virtual void load(Government& g, const std::string& line) {}
		float nextAt = -1.0f; // the game time of its next think (-1: not scheduled yet)
		uint64_t thinks = 0;
	};

	struct Government {
		Server& server;
		uint32_t playerId = 0;
		Blackboard board;
		Picture picture;
		Personality personality;
		std::vector<Mission> missions;
		PostureState posture;
		uint32_t nextMission = 1;
		std::map<uint32_t, Ledger> ledger; // by the other player's id
		// the ledger faded to now; the trust in the other player (below 0: a grudge)
		Ledger& ledgerOf(uint32_t other);
		float trust(uint32_t other);
		// the mission's units alive now
		std::vector<ServerGameObject*> alive(Mission& m) const;
		std::vector<std::unique_ptr<Department>> departments; // in Dept order
		bool trace = false;

		Government(Server& server, uint32_t playerId);
		ServerGameObject* player() const;
		Department* department(uint8_t id) const;
		float now() const;
		// the game time since the government began (the "minute 4 to 20" of the opening and such:
		// a level's clock needn't start at 0)
		float played() const;
		// a trace line (only with the trace on for this player)
		void log(uint8_t dept, const char* fmt, ...);
		// runs the departments due at this step
		void step();
	};

	// the profile ("profileSim"): ms in each department, and thinks, since the last print
	extern double g_deptMs[DEPT_COUNT];
	extern uint64_t g_deptThinks[DEPT_COUNT];

	// The server's governments
	struct Ministries {
		std::map<uint32_t, std::unique_ptr<Government>> governments; // by player id

		// every step (Server::simulate, with "aiMinistries" on): a government for each AI player
		// not yet having one, then the departments due, the players by id
		void update(Server& server);
		void clear() { governments.clear(); }
		// the ledgers: a unit or building of victimPlayer's killed by killerPlayer's
		// (UnitHistory::terminated), a tribute (Server::giveTribute)
		void onLoss(ServerGameObject* victimPlayer, ServerGameObject* killerPlayer, const ServerGameObject* victim);
		void onGift(ServerGameObject* from, ServerGameObject* to, float amount);
		// the save's "ai" section, and back (after the world: the players exist)
		std::string saveText() const;
		void loadText(Server& server, const std::string& text);
		// the profile line's text ("economy 0.01 labour 0.02 ...", ms per step over `steps`)
		static std::string profileText(uint64_t steps);
	};
}
