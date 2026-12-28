// wkbai - the ministry AI's departments (Ministries.h): each made by its file
#pragma once

#include <memory>
#include "Ministries.h"

#include <cstdlib>
struct GameSet;
struct GameObjBlueprint;
struct Vector3;
namespace Ministry {
	// (experiments: parts switched off by WKB_MINOFF bits)
	inline int MinOff() { static const int v = getenv("WKB_MINOFF") ? atoi(getenv("WKB_MINOFF")) : 0; return v; }
	// (the tuning, improvement 8: hand-set numbers a tuning run may change, WKB_MINTUNE="name=value,...";
	// the same for the whole process, so a game stays deterministic)
	inline float Tune(const char* name, float otherwise) {
		static const std::map<std::string, float> values = [] {
			std::map<std::string, float> m;
			if (const char* e = getenv("WKB_MINTUNE")) {
				std::string s(e);
				size_t at = 0;
				while (at < s.size()) {
					size_t end = s.find(',', at);
					if (end == std::string::npos) end = s.size();
					const std::string item = s.substr(at, end - at);
					const size_t eq = item.find('=');
					if (eq != std::string::npos)
						m[item.substr(0, eq)] = (float)atof(item.c_str() + eq + 1);
					at = end + 1;
				}
			}
			return m;
		}();
		auto it = values.find(name);
		return it == values.end() ? otherwise : it->second;
	}
	// a siege engine, by its type's name (Tactics trains a few, War sends them with the attacks on buildings)
	inline bool IsSiegeName(const std::string& n) {
		for (const char* s : { "Mangonel", "Trebuchet", "Ballista", "Battering Ram", "Rock Thrower", "Catapult", "Cannon" })
			if (n.find(s) != std::string::npos)
				return true;
		return false;
	}
	// a unit type's role (MinistryTactics.cpp, RoleOf): the line (classes 1-4), supports (priests,
	// monks, druids, succubi), engines, monsters, saboteurs (spies); none for the rest
	enum UnitRoleKind { ROLE_NONE, ROLE_LINE, ROLE_SUPPORT, ROLE_ENGINE, ROLE_MONSTER, ROLE_SABOTEUR, ROLE_COUNT };
	int UnitRole(const GameSet* gs, const GameObjBlueprint* type);
	// AIUtil's searches of the same names, for a player with ministries only what it knows: the units in
	// its sight at Intelligence's last look, the buildings it has ever seen that still stand (the user's
	// rule: the ministry AI knows only what a player sees). WKB_MINTUNE fog=0: all there are, as before
	// 2026-12-25 (MinistryIntelligence.cpp)
	namespace Seen {
		bool Knows(ServerGameObject* me, const ServerGameObject* o);
		std::vector<ServerGameObject*> EnemiesNear(ServerGameObject* me, const Vector3& centre, float radius, bool towers);
		std::vector<ServerGameObject*> EnemyBuildingsNear(ServerGameObject* me, const Vector3& centre, float radius);
		std::vector<ServerGameObject*> EnemyPeasantsNear(ServerGameObject* me, const Vector3& centre, float radius);
	}
	// The posture (MinistryPosture.cpp). An enemy's army by what was seen of it: the fighters known, their
	// power with what it may have grown by, the training buildings known, and how old the last look at any
	// of its people or buildings is (-1: none)
	struct ArmyEstimate { int fighters = 0, trainers = 0; float power = 0.0f, age = -1.0f; };
	ArmyEstimate EstimateArmy(const Picture& pic, uint32_t player, float now, float populationLimit);
	struct PostureInput {
		float now = 0.0f, aggression = 0.5f;
		bool known = false; // an enemy's army has been seen, so there is a ratio
		float ratio = 0.0f, age = -1.0f; // our power to theirs; the look's age
		int fighters = 0; // ours
		bool danger = false; // at home, for an army at home
		bool homeLost = false; // the same for an army that is out: what is at home or soon there can't meet it
		bool broken = false; // the enemy's economy
		int lookoutsLost = 0; // so far
	};
	// the next posture; why it changed, or null
	const char* NextPosture(PostureState& s, const PostureInput& in);
	// (the Strategist's, every think; WKB_MINTUNE posture=0 off)
	void ThinkPosture(Government& g);
	// An attack's progress clock: whether it came nearer (10 m), razed, killed or wore its target down (by
	// 1 %) since the last look; else how long ago it did (MinistryWar.cpp)
	float SinceProgress(Mission& m, float now, uint32_t target, float left, float dist, int kills);
	// The recall in part (MinistryWar.cpp): the soldiers of the attacks out that can be home in
	// "recallWithin" seconds, raiders first, the nearest first, until their power is `need`; an attack left
	// with too few comes home whole. False, and nothing done, when all of them together are not enough
	bool RecallPart(Government& g, ServerGameObject* me, float need, float threat);
	std::unique_ptr<Department> MakeEconomy();
	std::unique_ptr<Department> MakeLabour();
	std::unique_ptr<Department> MakeIntelligence();   // MinistryIntelligence.cpp
	std::unique_ptr<Department> MakeStrategist();     // MinistryWar.cpp
	std::unique_ptr<Department> MakeWar();
	std::unique_ptr<Department> MakeGenerals();
	std::unique_ptr<Department> MakeAdmiralty();      // (the navy, Naval.h)
	std::unique_ptr<Department> MakeDiplomacy();      // MinistryDiplomacy.cpp
	std::unique_ptr<Department> MakeBuilders();       // MinistryEconomy.cpp
	std::unique_ptr<Department> MakeResearch();
	// Economy's asks (from Economy::think) and Labour & Population's acts (from Labour::think; its
	// gold miners: peasant id -> since when)
	void EconomyNeeds(Government& g);
	void LabourActs(Government& g, std::map<uint32_t, float>& goldMiners);
	// the farmers the winter doesn't need, to the wood (improvement 6; peasant id -> since when)
	void WinterWork(Government& g, std::map<uint32_t, float>& workers);
	// the General's character from its items, and the departments' weights from it, once when the
	// government is formed (MinistryWar.cpp)
	void ReadPersonality(Government& g);
	void SetWeightsFromCharacter(Government& g);
	// MinistryTactics.cpp: the units' abilities by the rule table (cooldowns: unit id << 8 | rule ->
	// the game time it may again), how many used; fighters trained by counters, how many ordered
	int UseAbilities(Government& g, const std::vector<ServerGameObject*>& units, std::map<uint64_t, float>& ready);
	int TrainByCounters(Government& g);
	// a sapper lays the foundation of the first engine of `commands` ("Build Battering Ram", ...) its
	// commands allow and the player can afford, on a valid site in rings rMin..rMax round `at`, and
	// builds it; the foundation, or null (MinistryTactics.cpp)
	ServerGameObject* LayEngine(Government& g, ServerGameObject* sapper, const Vector3& at, float rMin, float rMax, const std::vector<const char*>& commands);
	// the opening (MinistryTactics.cpp, WKB_MINOFF 1024 off): how many fighters short of the home
	// guard the first 20 minutes want (0: none short, or the opening over)
	int OpeningShort(Government& g);
	// the warning (MinistryTactics.cpp, WKB_MINOFF 2048 off): how many fighters short of 1.2 times
	// the enemy fighters Intelligence saw within 500 m of the palace in the last minute
	int DangerShort(Government& g);
	// soldiers before more peasants (MinistryTactics.cpp, WKB_MINTUNE armyShare=0 off): how many
	// fighters short of the army's share of fighters and peasants, from minute 20
	int ArmyShort(Government& g);
	// a mission given (by the Strategist, or a Lua AI's ai.giveMission): its id
	uint32_t GiveMission(Government& g, Mission& m, const char* why);
}
