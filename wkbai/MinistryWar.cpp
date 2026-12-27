// wkbai - the ministry AI's Strategist, War department and Generals (Ministries.h, the RE repo's
// docs/engine/ministry-ai.md, step 5)
//
// - The Strategist (every 5 s) reads the General's character, sets the departments' weights and
//   War's share, and gives missions: a scout while no enemy building is known; then attacks by
//   what Intelligence knows, each a goal (raze buildings, destroy the palace, kill peasants), sized
//   to outmatch what guards the target on the threat map, with a decoy before a big one if the
//   General is sneaky.
// - War (every 3 s): the soldiers at home, a home guard kept back, the others given to the
//   missions that ask, those that counter the target's known army first. With the ministries the
//   war layer (AIController::warUpdate) keeps defending but sends no waves of its own.
// - The Generals (every second): a mission assembles, goes out (a wave in formations for an
//   attack; a walk for a scout or a decoy), carries on to the next building, chases peasants,
//   gives up when it has lost its budget and is outmatched where it stands, and comes home.

#include "MinistryDepartments.h"
#include "util/DetMath.h"
#include "AIUtil.h"
#include "Naval.h"
#include "PeasantLodging.h"
#include "NNSearch.h"
#include "server.h"
#include "gameset/gameset.h"
#include "gameset/ScriptContext.h"
#include "settings.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <set>

namespace Ministry {

const char* Mission::KindName(int k)
{
	static const char* const names[KIND_COUNT] = { "scout", "raze", "palace", "raid", "kill", "decoy", "defend", "watch", "campaign" };
	return k >= 0 && k < KIND_COUNT ? names[k] : "?";
}

std::vector<ServerGameObject*> Government::alive(Mission& m) const
{
	std::vector<ServerGameObject*> list;
	for (uint32_t id : m.units) {
		ServerGameObject* u = server.findObject(id);
		if (u && !u->deleted && !(u->flags & ServerGameObject::fTerminated))
			list.push_back(u);
	}
	return list;
}

namespace {
	float Unit01(float v) { return std::clamp(v > 1.5f ? v / 100.0f : v, 0.0f, 1.0f); }

	// a mission's units by type for the trace, "Spearman 5, Mangonel 2" (names sorted; log only)
	// C, the General's way of war (castle proposal; WKB_MINTUNE profiles=0 off): two axes from the
	// character and the alignment. Build-up (against pressure): siege, patience and calm; guile (against
	// force): raiding and sneakiness. The alignment, by the palace's name: Pagan leans to pressure and
	// guile (succubi, the horde), Celestial (Imperial) to build-up, Tech (Renaissance) a little to build-up.
	// the player's own characters of a type, and whether it owns a building of a name (walking its
	// cities and armies)
	template<class F> void Walk(ServerGameObject* me, F&& f)
	{
		std::vector<ServerGameObject*> todo{ me };
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [t, children] : o->children)
				for (CommonGameObject* ch : children) {
					auto* u = (ServerGameObject*)ch;
					if (u->deleted)
						continue;
					f(u);
					if (u->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER && u->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
						todo.push_back(u);
				}
		}
	}
	int CountOwn(ServerGameObject* me, const std::string& name)
	{
		int n = 0;
		Walk(me, [&](ServerGameObject* u) { n += u->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && u->blueprint->name == name && !(u->flags & ServerGameObject::fTerminated); });
		return n;
	}
	bool Owns(ServerGameObject* me, const std::string& name)
	{
		bool yes = false;
		Walk(me, [&](ServerGameObject* u) { yes |= u->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && u->blueprint->name == name; });
		return yes;
	}
	// a blueprint's cost (food, wood, gold)
	void CostOf(const GameObjBlueprint* bp, float c[3])
	{
		c[0] = bp ? bp->getStartingItemValue(Tags::PDITEM_FOOD_COST) : 0.0f;
		c[1] = bp ? bp->getStartingItemValue(Tags::PDITEM_WOOD_COST) : 0.0f;
		c[2] = bp ? bp->getStartingItemValue(Tags::PDITEM_GOLD_COST) : 0.0f;
	}
	// the Generals' budgets kept back from every other spender (their sum over the missions)
	void KeepBudgets(Government& g, ServerGameObject* me)
	{
		for (float& r : me->aiController.reserveWar)
			r = 0.0f;
		for (const Mission& m : g.missions)
			for (int r = 0; r < 3; r++)
				me->aiController.reserveWar[r] += m.funds[r];
	}
	// a field engine's cost: the Battering Ram's foundation (200 wood), what a sapper lays
	void FieldEngineCost(const GameSet* gs, float c[3])
	{
		const int ci = gs->commands.names.getIndex("Build Battering Ram");
		const GameObjBlueprint* f = ci >= 0 ? gs->commands[ci].stampdownObject : nullptr;
		CostOf(f, c);
		if (c[0] + c[1] + c[2] <= 0.0f)
			CostOf(gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, "Battering Ram"), c);
		if (c[0] + c[1] + c[2] <= 0.0f)
			c[1] = 200.0f;
	}

	struct Profile { float buildup = 0.5f, guile = 0.5f; };
	Profile ProfileOf(Government& g, ServerGameObject* me)
	{
		Profile p;
		if (Tune("profiles", 1.0f) <= 0.0f)
			return p;
		const Personality& c = g.personality;
		p.buildup = 0.4f * c.siege + 0.3f * (1.0f - c.impatience) + 0.3f * (1.0f - c.aggression);
		p.guile = 0.5f * c.raiding + 0.5f * c.sneakiness;
		if (ServerGameObject* palace = AIUtil::Palace(me)) {
			const std::string& n = palace->blueprint->name;
			if (n.find("Pagan") != std::string::npos) { p.buildup -= 0.15f; p.guile += 0.15f; }
			else if (n.find("Celestial") != std::string::npos) p.buildup += 0.15f;
			else if (n.find("Tech") != std::string::npos) p.buildup += 0.05f;
		}
		p.buildup = std::clamp(p.buildup, 0.0f, 1.0f);
		p.guile = std::clamp(p.guile, 0.0f, 1.0f);
		return p;
	}

	std::string Composition(const std::vector<ServerGameObject*>& units)
	{
		std::vector<std::string> names;
		for (ServerGameObject* u : units)
			names.push_back(u->blueprint->name);
		std::sort(names.begin(), names.end());
		std::string s;
		for (size_t i = 0; i < names.size();) {
			size_t j = i;
			while (j < names.size() && names[j] == names[i])
				j++;
			s += (s.empty() ? "" : ", ") + names[i] + " " + std::to_string(j - i);
			i = j;
		}
		return s.empty() ? "none" : s;
	}

	// the kills of a unit, alive or dead (the unit history keeps the dead's)
	int KillsOf(Server& srv, uint32_t id)
	{
		if (ServerGameObject* u = srv.findObject(id); u && !u->deleted)
			return u->kills;
		const UnitHistory::Record* r = srv.unitHistory.find(id);
		return r ? r->kills : 0;
	}
	int KillsOf(Server& srv, const Mission& m)
	{
		int k = 0;
		for (uint32_t id : m.units)
			k += KillsOf(srv, id);
		return k;
	}

	// the player's supports and spies free at home (in no mission, not held by another department,
	// not at sea), by id
	std::vector<ServerGameObject*> SupportsAtHome(ServerGameObject* me, AIController& ai)
	{
		const GameSet* gs = Server::instance->gameSet.get();
		std::vector<ServerGameObject*> list, todo{ me };
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [t, children] : o->children)
				for (CommonGameObject* c : children) {
					auto* u = (ServerGameObject*)c;
					if (u->deleted)
						continue;
					if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
						const int role = UnitRole(gs, u->blueprint);
						if ((role == ROLE_SUPPORT || role == ROLE_SABOTEUR) && u->isInteractable() && !(u->flags & ServerGameObject::fTerminated)
							&& !ai.ministryUnits.count(u->id) && !ai.ministryHeld.count(u->id) && !ai.navalUnits.count(u->id))
							list.push_back(u);
					}
					else if (u->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
						todo.push_back(u);
				}
		}
		std::sort(list.begin(), list.end(), [](auto* a, auto* b) { return a->id < b->id; });
		return list;
	}

	std::vector<ServerGameObject*> EnemyPlayers(Server& srv, ServerGameObject* me)
	{
		std::vector<ServerGameObject*> list;
		ServerGameObject* level = (ServerGameObject*)srv.getLevel();
		if (!level || !me)
			return list;
		for (const auto& [type, children] : level->children)
			for (CommonGameObject* c : children) {
				auto* p = (ServerGameObject*)c;
				if (p != me && !p->deleted && p->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && p->blueprint->name != "Neutral Player"
					&& !(p->flags & (ServerGameObject::fTerminated | ServerGameObject::fPlayerTerminated)) && AIUtil::IsEnemy(me, p)) {
					// (not an empty slot: the evaluations' "human" has nothing on the map, and four players,
					// seed 9, a soldier walked to its start (0, 0) every 40 s from minute 19 to scout it)
					bool any = false;
					for (const auto& [t, objs] : p->children)
						for (CommonGameObject* o : objs)
							any |= !((ServerGameObject*)o)->deleted;
					if (any)
						list.push_back(p);
				}
			}
		std::sort(list.begin(), list.end(), [](auto* a, auto* b) { return a->id < b->id; });
		return list;
	}

	Vector3 Centre(const std::vector<ServerGameObject*>& units)
	{
		Vector3 c(0, 0, 0);
		for (ServerGameObject* u : units)
			c += u->position;
		return units.empty() ? c : c / (float)units.size();
	}
}

// how much of a building's structure is left (0-1); -1: no building, or none given
static float StructureLeft(Server& srv, ServerGameObject* target)
{
	if (!target || target->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
		return -1.0f;
	const int si = srv.gameSet->items.names.getIndex("Structural Integrity"), cap = srv.gameSet->items.names.getIndex("Structural Integrity Capacity");
	return si >= 0 && cap >= 0 && target->getItem(cap) > 0.0f ? target->getItem(si) / target->getItem(cap) : -1.0f;
}
// Engines raze, soldiers hunt (2026-12-27; off, WKB_MINTUNE razeEngine=1 on: 288 games won no more with it). A soldier's blow takes 0.1 from a
// building, an engine's 40 and more; a farm or a piece of stockade has 100, a Keep 1500. In six traced games
// 14 razes without an engine were out for 57 minutes and razed nothing, 9 with one razed 10 buildings; and
// the enemy's peasants worked on beside our soldiers. So: a raze needs an engine; without one a hunt goes
// (a raid of a raze's size at the farms and villages). Two parts with switches of their own: in a raze with
// engines the soldiers go for the peasants near (off too, razePrey=1 on), and a building that is gone (goneTargets=0 off).
static bool RazeByEngines() { return Tune("razeEngine", 0.0f) > 0.0f; }
static const int HUNT_GOAL = 20; // (peasants; a raid's is 8)
// (by the unit's own items, not its name; the sapper builds the engines and doesn't go)
static bool CanRaze(const GameSet* gs, const ServerGameObject* u)
{
	if (u->blueprint->name == "Sapper")
		return false;
	const int blow = gs->items.names.getIndex("Structural Integrity Damage"), shot = gs->items.names.getIndex("Missile Structural Integrity Damage");
	return (blow >= 0 && u->getItem(blow) >= 5.0f) || (shot >= 0 && u->getItem(shot) >= 5.0f);
}
static bool AnyCanRaze(const GameSet* gs, const std::vector<ServerGameObject*>& units)
{
	return std::any_of(units.begin(), units.end(), [gs](const ServerGameObject* u) { return CanRaze(gs, u); });
}
static bool IsAttack(const Mission& m)
{
	return m.kind == Mission::PALACE || m.kind == Mission::RAZE || m.kind == Mission::RAID || m.kind == Mission::KILL || m.kind == Mission::CAMPAIGN;
}

float SinceProgress(Mission& m, float now, uint32_t target, float left, float dist, int kills)
{
	bool on = m.progressAt < 0.0f || m.progress > m.progressRazed || kills > m.progressKills;
	if (target != m.progressTarget || m.progressAt < 0.0f) {
		// (another target: its own strength and way; new targets alone are no progress)
		m.progressTarget = target;
		m.bestLeft = left;
		m.bestDist = dist;
	}
	if (left >= 0.0f && left < m.bestLeft - 0.01f) {
		m.bestLeft = left;
		on = true;
	}
	// (the walk: nearer than ever; within 40 m it is there, and pacing about counts for nothing)
	if (dist > 40.0f && dist < m.bestDist - 10.0f) {
		m.bestDist = dist;
		on = true;
	}
	m.progressRazed = m.progress;
	m.progressKills = kills;
	if (on)
		m.progressAt = now;
	return now - m.progressAt;
}

bool RecallPart(Government& g, ServerGameObject* me, float need, float threat)
{
	Server& srv = g.server;
	ServerGameObject* palace = AIUtil::Palace(me);
	if (!palace)
		return false;
	struct Help { int rank; float seconds; ServerGameObject* unit; Mission* mission; };
	std::vector<Help> help;
	for (Mission& m : g.missions) {
		if (!IsAttack(m) || m.state != Mission::OUT || m.landed || m.recalled)
			continue;
		ServerGameObject* target = m.target ? srv.findObject(m.target) : nullptr;
		if (target && (target->deleted || (target->flags & ServerGameObject::fTerminated)))
			target = nullptr;
		if (const float left = StructureLeft(srv, target); left >= 0.0f && left < 0.5f)
			continue; // (winning: the same exceptions as the whole recall's, Generals::command)
		const std::vector<ServerGameObject*> units = g.alive(m);
		if (m.kind == Mission::CAMPAIGN) {
			float own = 0.0f;
			for (ServerGameObject* u : units)
				own += AIUtil::UnitPower(u);
			if (threat <= Tune("campaignRecall", 0.5f) * own)
				continue;
		}
		for (ServerGameObject* u : units) {
			if (!AIUtil::IsFighter(u))
				continue;
			const float seconds = (u->position - palace->position).len2xz() / std::max(u->baseSpeed(), 0.75f);
			if (seconds <= Tune("recallWithin", 90.0f))
				help.push_back({ m.kind == Mission::RAID || m.kind == Mission::KILL ? 0 : m.kind == Mission::CAMPAIGN ? 2 : 1, seconds, u, &m });
		}
	}
	std::sort(help.begin(), help.end(), [](const Help& a, const Help& b) {
		return a.rank != b.rank ? a.rank < b.rank : a.seconds != b.seconds ? a.seconds < b.seconds : a.unit->id < b.unit->id; });
	float power = 0.0f;
	size_t n = 0;
	while (n < help.size() && power < need)
		power += AIUtil::UnitPower(help[n++].unit);
	if (power < need)
		return false;
	for (Mission& m : g.missions) {
		std::vector<ServerGameObject*> home;
		for (size_t i = 0; i < n; i++)
			if (help[i].mission == &m)
				home.push_back(help[i].unit);
		if (home.empty())
			continue;
		const int left = (int)g.alive(m).size() - (int)home.size();
		if (left < std::max(3, m.startUnits / 2)) {
			m.recalled = true; // (the Generals end it, within a second)
			g.log(WAR, "mission %u (%s) comes home whole: %d would be left", m.id, Mission::KindName(m.kind), left);
			continue;
		}
		for (ServerGameObject* u : home) {
			m.kills0 -= KillsOf(srv, u->id); // (its kills so far stay the mission's)
			m.units.erase(std::remove(m.units.begin(), m.units.end(), u->id), m.units.end());
			me->aiController.ministryUnits.erase(u->id);
		}
		m.startUnits = std::max(1, m.startUnits - (int)home.size());
		m.want = left;
		m.reinforced = true; // (no new soldiers for it from the home they were called to)
		AIUtil::SendHome(me, home);
		g.log(WAR, "mission %u (%s): %zu come home, %d go on", m.id, Mission::KindName(m.kind), home.size(), left);
	}
	if (n > 0) {
		g.board.report("war.partRecalls", g.board.get("war.partRecalls") + 1);
		g.board.report("war.partRecalled", g.board.get("war.partRecalled") + (double)n);
	}
	return true;
}

void ReadPersonality(Government& g)
{
	ServerGameObject* p = g.player();
	if (!p || !g.server.gameSet)
		return;
	const GameSet* gs = g.server.gameSet.get();
	auto item = [&](const char* name, float otherwise) {
		const int i = gs->items.names.getIndex(name);
		const float v = i >= 0 ? p->getItem(i) : 0.0f;
		return i >= 0 && v != 0.0f ? Unit01(v) : otherwise;
	};
	Personality& c = g.personality;
	c.aggression = item("Aggression", 0.5f);
	c.impatience = item("Impatience", 0.5f);
	c.treachery = item("Treachery", 0.3f);
	c.sneakiness = item("Sneakiness", 0.3f);
	c.raiding = item("My Raiding Party Preference", 0.4f);
	c.siege = item("My Siege Weapon Preference", 0.4f);
	c.combined = item("My Combined Arms Preference", 0.5f);
	// an editor-made General's stats, where it has them
	auto stat = [&](const char* name) { const int i = gs->items.names.getIndex(name); return i >= 0 ? p->getItem(i) : 0.0f; };
	if (stat("I Am A Player Designed AI General") > 0.0f) {
		c.aggression = Unit01(stat("Economic - Military AI Stat"));
		c.siege = Unit01(stat("Raiding - Siege AI Stat"));
		c.raiding = 1.0f - c.siege;
		c.treachery = Unit01(stat("Treachery AI Stat"));
		c.pride = Unit01(stat("Pride AI Stat"));
		c.greed = Unit01(stat("Greediness AI Stat"));
		c.friendliness = Unit01(stat("Friendliness AI Stat"));
	}
	c.read = true;
	g.log(STRATEGIST, "character: aggression %.2f, impatience %.2f, treachery %.2f, sneakiness %.2f, raiding %.2f, siege %.2f",
		c.aggression, c.impatience, c.treachery, c.sneakiness, c.raiding, c.siege);
}

namespace {
	// ---- The Strategist ----
	struct Strategist : Department {
		uint8_t id() const override { return STRATEGIST; }
		float period() const override { return 5.0f; }
		float lastAttack = -1000.0f;
		float lastCampaign = -1000.0f; // (B: when the last campaign was given)
		int campaignDecoy = 0; // (C: the decoy for the campaign out given)
		double lastSucceeded = 0.0; // the successful missions when the last attack was given

		void think(Government& g) override {
			if (MinOff() & 64) return;
			ServerGameObject* me = g.player();
			if (!me)
				return;
			if (!g.personality.read)
				ReadPersonality(g);
			ThinkPosture(g);
			const Personality& c = g.personality;
			const float now = g.now();
			Blackboard& b = g.board;
			// (the weights come from the character when the government is formed, SetWeightsFromCharacter;
			// a Lua AI may change them later: ai.setWeight)

			const int maxMissions = std::clamp(g.server.aiGenerals, 1, 8);
			int attacks = 0, given = 0, watching = 0;
			bool scouting = false;
			for (const Mission& m : g.missions) {
				if (m.kind == Mission::DEFEND)
					continue; // (War's own, not the Strategist's)
				watching += m.kind == Mission::WATCH;
				if (m.kind == Mission::WATCH)
					continue; // (a watch post takes no attack's place)
				given++;
				attacks += m.kind != Mission::SCOUT && m.kind != Mission::DECOY;
				scouting |= m.kind == Mission::SCOUT;
			}
			const std::vector<ServerGameObject*> enemies = EnemyPlayers(g.server, me);
			if (enemies.empty() || given >= maxMissions)
				return;
			ServerGameObject* palace = AIUtil::Palace(me);
			const Vector3 home = palace ? palace->position : Vector3(0, 0, 0);

			// One look at a time with an enemy army at the door (WKB_MINTUNE rescout=0 off): with the
			// warning (enemy fighters within 500 m) or a threat at home, a new scout or watch post only
			// "rescout" (75) s after the last lookout was lost. On Lakes (2026-12-19) an army camped
			// 250-500 m out, outside the defence's places, and every few seconds a new lookout walked into
			// it (four lost in two minutes). None at all was worse (8 and 12 of 24 against 11 and 14): the
			// lookouts' sightings keep the warning and the guard's measure fresh; one a minute and more
			// keeps that. Meanwhile the defence sallies out when the home is strong enough (Defend).
			const bool lookNow = Tune("rescout", 0.0f) <= 0.0f || (b.get("intel.approach") < 1.0 && b.get("intel.threat.home") < 20.0)
				|| now - (float)b.get("war.lookLostAt", -1.0e9) > Tune("rescout", 0.0f);
			// a scout while nothing of the enemies' buildings is known: towards the nearest enemy's start
			bool anyKnown = false;
			for (const auto& [id, s] : g.picture.sightings)
				anyKnown |= s.building;
			if (!anyKnown && !scouting && b.get("war.available") >= 1) {
				if (!lookNow)
					return; // (as without the rule: nothing known, nothing else to plan)
				ServerGameObject* nearest = nullptr;
				float best = 0.0f;
				for (ServerGameObject* e : enemies) {
					const Vector3 at = e->playerStartCameraPosition;
					const float d = (at - home).sqlen2xz();
					if (!nearest || d < best) { nearest = e; best = d; }
				}
				if (nearest) {
					Mission m;
					m.kind = Mission::SCOUT;
					m.enemy = nearest->id;
					m.tx = nearest->playerStartCameraPosition.x;
					m.tz = nearest->playerStartCameraPosition.z;
					m.want = 1;
					m.maxLoss = 1.0f;
					give(g, m, "nothing of the enemies' buildings known");
				}
				return;
			}

			// A watch post (A2 of the castle proposal, 2026-12-02; WKB_MINTUNE watchPosts=0 off): one fast
			// unit 40 % of the way to the nearest enemy's palace (its start while the palace isn't known),
			// from minute 8. In the long games the ministry lost its home twice to an army nothing had seen
			// coming; a lookout keeps Intelligence's picture of the enemy's army (the guard's measure) fresh
			// and warns earlier. A careful General keeps two (the second at 25 %).
			if (const int posts = (int)Tune("watchPosts", 1.0f) + (c.aggression < 0.4f ? 1 : 0); posts > 0 && watching < posts && lookNow && g.played() > 480.0f
				&& b.get("war.available") >= 1 && palace) {
				ServerGameObject* nearest = nullptr;
				Vector3 at;
				float best = 0.0f;
				for (ServerGameObject* e : enemies) {
					ServerGameObject* ep = AIUtil::Palace(e);
					const Vector3 p = ep && b.get("intel." + std::to_string(e->id) + ".palace") > 0.0 ? ep->position : e->playerStartCameraPosition;
					const float d = (p - home).sqlen2xz();
					if (!nearest || d < best) { nearest = e; best = d; at = p; }
				}
				if (nearest) {
					const float f = watching == 0 ? 0.4f : 0.25f;
					Mission m;
					m.kind = Mission::WATCH;
					m.enemy = nearest->id;
					m.tx = home.x + (at.x - home.x) * f;
					m.tz = home.z + (at.z - home.z) * f;
					m.want = 1;
					m.maxLoss = 1.0f;
					give(g, m, "a watch post towards the nearest enemy");
				}
			}

			// A new look (step 3 of the observations, 2026-12-20; WKB_MINTUNE lookBelow=0 off): an enemy army
			// (5 or more fighters of one player within 80 m of each other when last seen) whose picture has
			// faded below "lookBelow" (0.3) certainty, the bar raised by its heading (marching towards us:
			// up to 1.5 times, away: down to half), within "lookRange" (1200) m of home, gets one lookout:
			// the cheapest fast unit (the lookouts' order: light cavalry, then heavy, the weakest first),
			// never militia; one at a time, "lookEvery" (90) s apart. The most dangerous first: power by
			// heading, nearer counts more.
			if (getenv("WKB_LOOKDIAG") && now - (float)b.get("war.lookDiag", -1.0e9) > 60.0f) {
				b.report("war.lookDiag", now);
				int groups5 = 0, faded = 0, near = 0;
				{
					const Decay decay = Decay::Tuned();
					for (const auto& [id, s] : g.picture.sightings)
						if (s.fighter) {
							int n = 0;
							for (const auto& [id2, s2] : g.picture.sightings)
								n += s2.fighter && s2.player == s.player && (s2.x - s.x) * (s2.x - s.x) + (s2.z - s.z) * (s2.z - s.z) < 80.0f * 80.0f;
							groups5 += n >= 5;
							faded += Certainty(s, now, decay) < 0.3f;
							near += dm::hypot(s.x - home.x, s.z - home.z) < 1200.0f;
						}
				}
				g.log(GENERALS, "look gates: scouting %d, lookNow %d, available %.0f, since %.0f, fighters in 5-groups %d, faded %d, near %d, missions %d of %d",
					(int)scouting, (int)lookNow, b.get("war.available"), now - (float)b.get("war.lookAt", -1.0e9), groups5, faded, near, given, maxMissions);
			}
			if (const float below = Tune("lookBelow", 0.3f); below > 0.0f && !scouting && lookNow && palace && b.get("war.available") + b.get("war.guard") >= 3
				&& now - (float)b.get("war.lookAt", -1.0e9) > Tune("lookEvery", 90.0f)) {
				const Decay decay = Decay::Tuned();
				const std::vector<std::pair<float, float>> ours{ { home.x, home.z } };
				std::vector<const Sighting*> fighters;
				for (const auto& [id, s] : g.picture.sightings)
					if (s.fighter)
						fighters.push_back(&s);
				std::vector<int> group(fighters.size(), -1);
				float bestScore = 0.0f, bx = 0.0f, bz = 0.0f, bSure = 0.0f;
				int bN = 0;
				uint32_t bPlayer = 0;
				for (size_t i = 0; i < fighters.size(); i++) {
					if (group[i] >= 0)
						continue;
					group[i] = (int)i;
					std::vector<size_t> members{ i };
					for (size_t k = 0; k < members.size(); k++) {
						const Sighting* a = fighters[members[k]];
						for (size_t j = 0; j < fighters.size(); j++)
							if (group[j] < 0 && fighters[j]->player == a->player
								&& (fighters[j]->x - a->x) * (fighters[j]->x - a->x) + (fighters[j]->z - a->z) * (fighters[j]->z - a->z) < 80.0f * 80.0f) {
								group[j] = (int)i;
								members.push_back(j);
							}
					}
					if (members.size() < 5)
						continue;
					float power = 0.0f, sure = 0.0f, factor = 0.0f, x = 0.0f, z = 0.0f;
					for (size_t k : members) {
						const Heading h = Predict(*fighters[k], now, ours, Tune("headingWeight", 0.5f), Tune("predictMax", 60.0f));
						power += fighters[k]->power;
						sure += Certainty(*fighters[k], now, decay);
						factor += h.factor;
						x += h.x;
						z += h.z;
					}
					const float n = (float)members.size();
					sure /= n; factor /= n; x /= n; z /= n;
					const float d = dm::hypot(x - home.x, z - home.z);
					if (sure >= below * factor || d > Tune("lookRange", 1200.0f))
						continue;
					const float score = power * factor / (1.0f + d / 500.0f);
					if (score > bestScore) {
						bestScore = score; bx = x; bz = z; bSure = sure; bN = (int)members.size(); bPlayer = fighters[i]->player;
					}
				}
				if (bN > 0) {
					Mission m;
					m.kind = Mission::SCOUT;
					m.goal = 1; // (a new look, not the first search for the enemy's buildings)
					m.enemy = bPlayer;
					m.tx = bx;
					m.tz = bz;
					m.want = 1;
					m.maxLoss = 1.0f;
					b.report("war.lookAt", now);
					g.log(GENERALS, "a new look at an army of %d, %.0f m from home, known %.0f%% sure", bN, dm::hypot(bx - home.x, bz - home.z), 100.0f * bSure);
					give(g, m, "a new look at a fading army");
					return;
				}
			}

			// an attack: not too soon after the last one (the more impatient, the sooner; half as long
			// after a mission that did what it set out to do)
			const double succeeded = b.get("missions.raze.done") + b.get("missions.palace.done") + b.get("missions.raid.done");
			// striking back (the war layer's): who attacked with 5 or more in the last 5 minutes, once
			// home is clear, is the first target, and sooner
			auto struck = [&](uint32_t player) {
				const double at = b.get("war.struckBy." + std::to_string(player), -1.0);
				return at >= 0.0 && now - at < 300.0f;
			};
			bool striking = false;
			for (ServerGameObject* e : enemies)
				striking |= struck(e->id);
			striking &= b.get("war.threats") == 0.0;
			// no new attack while home is in danger (the warning, or the missions called home)
			if (b.get("war.recall") > 0.0 || b.get("war.recallPart") > 0.0 || b.get("intel.approach") >= 5.0)
				return;
			// the night (peasant lodging, PeasantLodging.h): when most of the own peasants are going in
			// or indoors, so are the enemy's (the same rule for every player, nothing seen needed).
			// Their peasants can't come out as militia and none are in the fields: no raids, the next
			// attack sooner and with a smaller margin (the lodging doc's "night waves" for the ministries)
			bool night = false;
			if (!(MinOff() & 65536)) {
				int in = 0, all = 0;
				for (ServerGameObject* p : AIUtil::Peasants(me)) {
					all++;
					in += p->lodging != LODGE_NONE && p->lodging != LODGE_RETURNING;
				}
				night = all >= 6 && in * 2 >= all;
			}
			b.report("war.night", night ? 1.0 : 0.0);
			// B, the campaign (castle proposal, 2026-12-02; WKB_MINTUNE campaign=0 off). Four 150-minute
			// games: every raze 6-11 units whatever the army, one palace attack in four games, the engines
			// left at home: the strength never came together. From minute "campaignFrom" (25), with an
			// enemy palace known: a field army of "campaignMargin" (1.5) x what guards the palace and half
			// the enemy's known army, at least "campaignMin" (30), given once the fighters reach 70 % of it.
			// It musters (up to 10 minutes) with the engines and supports, then goes at the palace as a
			// palace attack does (the engines shoot the towers first). While it musters only raids and
			// decoys go out (B2: they keep the enemy busy), and no other attack takes its soldiers.
			const Mission* campaign = nullptr;
			for (const Mission& m : g.missions)
				if (m.kind == Mission::CAMPAIGN)
					campaign = &m;
			const bool mustering = campaign && campaign->state == Mission::ASSEMBLING;
			const Profile prof = ProfileOf(g, me);
			b.report("war.buildup", prof.buildup);
			b.report("war.guile", prof.guile);
			// (C: a General of guile sends a decoy the other way as the campaign marches: 6 at a building
			// 200 m and more from its target, for a minute)
			if (campaign && campaign->state == Mission::OUT && !campaignDecoy && prof.guile > Tune("guileDecoy", 0.5f)
				&& (int)b.get("war.available") >= 4) {
				campaignDecoy = 1;
				const Sighting* other = nullptr;
				float bestD = 0.0f;
				for (const auto& [id, s] : g.picture.sightings)
					if (s.building && s.player == campaign->enemy && s.id != campaign->target) {
						const float away = dm::hypot(s.x - campaign->tx, s.z - campaign->tz);
						const float d = dm::hypot(s.x - home.x, s.z - home.z);
						if (away > 200.0f && (!other || d < bestD)) { other = &s; bestD = d; }
					}
				if (other) {
					Mission d;
					d.kind = Mission::DECOY;
					d.enemy = other->player;
					d.target = other->id;
					d.tx = other->x;
					d.tz = other->z;
					d.want = std::min(6, (int)b.get("war.available"));
					d.maxLoss = 1.0f;
					d.duration = 60.0f;
					give(g, d, "to draw the defenders from the campaign's target");
				}
			}
			// (the siege column: "campaignEngines" (1) and one more for a General who likes siege; Tactics
			// trains them while the campaign musters, and it waits for them up to 8 minutes. Four long
			// games: 29 soldiers without an engine lost 28 at a Keep that kept 94 %)
			const int columnEngines = (int)Tune("campaignEngines", 1.0f) + (c.siege > 0.5f ? 1 : 0);
			b.report("war.campaignEngines", mustering && Tune("requisition", 1.0f) <= 0.0f ? columnEngines : 0);
			if (!campaign && Tune("campaign", 1.0f) > 0.0f && g.played() > Tune("campaignFrom", 1500.0f) && now - lastCampaign > Tune("campaignCooldown", 600.0f)
				&& b.get("war.recall") <= 0.0 && b.get("war.recallPart") <= 0.0 && b.get("intel.approach") < 5.0) {
				const Sighting* best = nullptr;
				float bestD = 0.0f;
				for (const auto& [id, s] : g.picture.sightings)
					if (s.palace) {
						const float d = dm::hypot(s.x - home.x, s.z - home.z);
						if (!best || d < bestD) { best = &s; bestD = d; }
					}
				if (best) {
					const float defence = g.picture.threatNear(best->x, best->z, 150.0f);
					const float known = (float)b.get("intel." + std::to_string(best->player) + ".power");
					// (C: a build-up General brings more (x 0.8-1.2 the margin), a pressing one less)
					const float need = Tune("campaignMargin", 1.5f) * (0.8f + 0.4f * prof.buildup) * (defence + 0.5f * known);
					const int free = (int)b.get("war.available");
					const float avg = free > 0 ? (float)b.get("war.availablePower") / free : 60.0f;
					const int want = std::max((int)Tune("campaignMin", 30.0f), (int)std::ceil(need / std::max(avg, 1.0f)));
					const int fighters = me->aiController.fighters();
					b.report("war.campaignWant", want);
					if (fighters >= (int)std::ceil(want * Tune("campaignStart", 0.7f))) {
						Mission m;
						m.kind = Mission::CAMPAIGN;
						m.enemy = best->player;
						m.target = best->id;
						m.tx = best->x;
						m.tz = best->z;
						m.want = want;
						m.goal = 1;
						m.maxLoss = 0.6f + 0.2f * c.aggression;
						// (the requisition: the soldiers still to raise, sappers to march with it (one more for a
						// General who likes siege) and the engines they build in the field (Battering Rams: 200
						// wood, no food, from the start), a Mangonel from an Armoury for one who likes siege.
						// Before, Tactics trained the engines from the surplus: the food stood at 0-50 and in
						// ten 150-minute games no campaign had more than 1 engine)
						if (Tune("requisition", 1.0f) > 0.0f) {
							const int siegeMore = c.siege > 0.5f ? 1 : 0;
							const int line = std::max(0, want - fighters);
							if (line > 0)
								m.reqs.push_back({ "line", line, 0 });
							const int sappers = 1 + siegeMore;
							if (g.server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, "Sapper")) {
								const int more = std::max(0, sappers - CountOwn(me, "Sapper"));
								if (more > 0)
									m.reqs.push_back({ "Sapper", more, 0 });
								m.fieldEngines = (int)Tune("fieldEngines", 2.0f) + siegeMore;
							}
							if (siegeMore && Owns(me, "Armoury Stone"))
								m.reqs.push_back({ "Mangonel", 1, 0 });
						}
						char why[160];
						snprintf(why, sizeof(why), "a campaign: the palace guarded with %.0f, the enemy's army %.0f; %d fighters, %d free", defence, known, fighters, free);
						give(g, m, why);
						lastCampaign = now;
						campaignDecoy = 0;
						return;
					}
				}
			}
			const float cooldown = Tune("attackCooldown", 120.0f) * (1.6f - c.impatience - 0.4f * c.aggression) * (succeeded > lastSucceeded || striking ? 0.5f : 1.0f)
				* (night ? 0.5f : 1.0f);
			// (one more attack for every 30 free soldiers: in a stage-1 game 114 waited at home while two
			// small missions were out)
			const int freeNow = (int)b.get("war.available");
			if (attacks - (mustering ? 1 : 0) >= 1 + (int)(c.aggression * 2.0f) + freeNow / 30 || now - lastAttack < cooldown)
				return;
			const float poolPower = (float)b.get("war.availablePower");
			const int pool = (int)b.get("war.available");
			if (pool < (int)Tune("attackPool", 6.0f))
				return;
			// candidate targets: every known building (and peasant groups for raids), scored by what it
			// is worth against what guards it, nearer ones first
			struct Candidate { const Sighting* s; uint8_t kind; float defence, score; bool hunt; };
			std::vector<Candidate> cands;
			// (no engine free: no raze, but a hunt where the peasants work. Not across the sea, where no raid goes)
			const bool noEngine = RazeByEngines() && b.get("war.availableEngines") < 1.0;
			for (const auto& [id, s] : g.picture.sightings) {
				if (!s.building && !s.peasant)
					continue;
				const float defence = g.picture.threatNear(s.x, s.z, 80.0f);
				const float dist = dm::hypot(s.x - home.x, s.z - home.z);
				const float trust = (float)b.get("trust." + std::to_string(s.player), 0.0); // (Diplomacy's: below 0 a grudge)
				const float grudge = 1.0f + std::max(0.0f, -trust) / 500.0f;
				const float peace = 1.0f / (1.0f + std::max(0.0f, trust) / 500.0f * (1.0f - c.treachery));
				float worth;
				uint8_t kind;
				bool hunt = false;
				// (improvement 10, WKB_MINOFF 131072 off: the palace only with "palaceMin" soldiers free; 24
				// traced games: every palace mission went with 6-10 (24 at most) as soon as 6 were free, its
				// guard seen as 0, and none of 51 razed it: 8 minutes too long, recalled or gave up. 72 games each,
				// wins of 72: none 49, 12 48, 20 48, 30 48 (won by army value: a palace never falls in 45
				// minutes, 24-29 soldiers left it at 70-84 % after 8); with 20 the razes done 0 -> 51, raids 6 -> 20)
				if (s.palace && !(MinOff() & 131072) && pool < (int)Tune("palaceMin", 20.0f))
					continue;
				if (s.building && noEngine && !Naval::PlaceOverseas(me, Vector3(s.x, 0, s.z))) {
					const bool work = s.type.find("Foundation") == std::string::npos && (s.type.find("Farm") != std::string::npos || s.type.rfind("Village", 0) == 0);
					if (!work || night || pool < 10)
						continue;
					worth = 1.0f;
					kind = Mission::RAID;
					hunt = true;
				}
				else if (s.palace) { worth = (3.0f + 2.0f * c.siege) * Tune("palaceWorth", 1.0f); kind = Mission::PALACE; }
				else if (s.building) { worth = 1.0f; kind = Mission::RAZE; }
				else {
					// (a raid only with 6 melee soldiers free: archers make none of the kills, improvement 4)
					if (!(MinOff() & 4096) && b.get("war.availableMelee") < Tune("raidMelee", 6.0f))
						continue;
					if (night) // (indoors: the sighting is of an empty field)
						continue;
					worth = 0.6f + 1.4f * c.raiding;
					kind = Mission::RAID;
				}
				// (B: while the campaign musters only raids)
				if (mustering && (kind != Mission::RAID || hunt)) // (a hunt takes as many as a raze)
					continue;
				// (C: a build-up General sends no small razes before its first campaign: the strength
				// comes together; raids still keep the enemy busy)
				if (prof.buildup > Tune("buildupHold", 0.6f) && lastCampaign < 0.0f && g.played() < Tune("campaignFrom", 1500.0f) + 1200.0f
					&& (kind != Mission::RAID || hunt) && Tune("campaign", 1.0f) > 0.0f)
					continue;
				const float revenge = striking && struck(s.player) ? 3.0f : 1.0f;
				const float score = worth * grudge * peace * revenge / ((defence + 30.0f) * (1.0f + dist / 600.0f));
				cands.push_back({ &s, kind, defence, score, hunt });
			}
			std::sort(cands.begin(), cands.end(), [](const Candidate& a, const Candidate& b) {
				return a.score != b.score ? a.score > b.score : a.s->id < b.s->id; });
			// the first that the pool outmatches (the more aggressive, the smaller the margin)
			const float margin = (1.6f - 0.6f * c.aggression) * (night ? 0.8f : 1.0f);
			for (const Candidate& cand : cands) {
				// what guards it, and a share of the enemy's whole known army (which can come)
				const float known = (float)b.get("intel." + std::to_string(cand.s->player) + ".power");
				const float need = std::sqrt(margin) * std::max(cand.defence, 0.2f * known) * (cand.kind == Mission::PALACE ? Tune("palaceNeed", 1.0f) : 1.0f);
				if (poolPower < need)
					continue;
				Mission m;
				m.kind = cand.kind;
				m.enemy = cand.s->player;
				m.target = cand.hunt ? 0 : cand.s->id;
				m.tx = cand.s->x;
				m.tz = cand.s->z;
				// enough to outmatch it, a raid small and quick
				const float avg = poolPower / std::max(1, pool);
				int want = (int)std::ceil((need + 40.0f) / std::max(avg, 1.0f));
				want = std::max(want, m.kind == Mission::RAID && !cand.hunt ? 6 : 10);
				// and a share of the free soldiers (35-70 % by aggression): the war layer sent 15 % of the
				// population limit a wave, and did four times the damage in the stage-1 games
				if (m.kind != Mission::RAID || cand.hunt)
					want = std::max(want, (int)(pool * (0.35f + 0.35f * c.aggression)));
				// the palace is decisive: most of what is free
				if (m.kind == Mission::PALACE)
					want = std::max(want, (int)(pool * 0.8f));
				m.want = std::min(want, pool);
				// across the sea (Naval.h): one crossing that counts, not a trickle (on 3 Isles six-unit
				// razes went over one after another and were lost on the beach while 1,700 power waited
				// at home): at least 15 and three fifths of the free soldiers; no raid that far
				if (Naval::PlaceOverseas(me, Vector3(m.tx, 0, m.tz))) {
					if (m.kind == Mission::RAID)
						continue;
					m.want = std::min(pool, std::max({ m.want, 15, (int)(pool * 0.6f) }));
					if (m.want < 12)
						continue;
				}
				m.goal = cand.hunt ? HUNT_GOAL : m.kind == Mission::RAID ? 8 : m.kind == Mission::RAZE ? 3 : 1;
				m.maxLoss = 0.5f + 0.3f * c.aggression;
				// a decoy first, the other way, if the General is sneaky and there are soldiers to spare
				if (c.sneakiness > 0.5f && m.kind != Mission::RAID && pool - m.want >= 6 && given + 2 <= maxMissions) {
					for (const Candidate& other : cands)
						if (other.s->building && other.s->id != cand.s->id && dm::hypot(other.s->x - cand.s->x, other.s->z - cand.s->z) > 200.0f) {
							Mission d;
							d.kind = Mission::DECOY;
							d.enemy = other.s->player;
							d.target = other.s->id;
							d.tx = other.s->x;
							d.tz = other.s->z;
							d.want = std::min(6, pool - m.want);
							d.maxLoss = 1.0f; // (it may die doing it)
							d.duration = 60.0f;
							give(g, d, "to draw the defenders away");
							break;
						}
				}
				char why[160];
				snprintf(why, sizeof(why), "it guards with %.0f, we have %.0f at home (margin %.2f)", cand.defence, poolPower, margin);
				give(g, m, why);
				lastAttack = now;
				lastSucceeded = succeeded;
				return;
			}
			// none outmatched, but an army of a wave's size waiting does nothing: as the war layer, a wave
			// of 15 % of the population limit (at least 12) goes at the best target anyway
			const int popItem = g.server.gameSet->items.names.getIndex("Total Population Count");
			const float popLimit = popItem >= 0 ? me->getItem(popItem) : 200.0f;
			int waveSize = std::max(12, (int)(popLimit * 0.15f));
			// (across the sea the cogs carry 40 weight each, two or three of them a crossing: a wave of 15
			// goes; at 30 the ministries waited with 21 free while the others' ferries landed 120)
			if (!cands.empty() && Naval::PlaceOverseas(me, Vector3(cands.front().s->x, 0, cands.front().s->z)))
				waveSize = 15;
			if (pool >= waveSize && !cands.empty() && !mustering) {
				const Candidate& cand = cands.front();
				Mission m;
				const bool hunt = cand.kind == Mission::RAID && noEngine;
				m.kind = cand.kind == Mission::RAID && !hunt ? Mission::RAZE : cand.kind;
				m.enemy = cand.s->player;
				m.target = hunt && cand.hunt ? 0 : cand.s->id;
				m.tx = cand.s->x;
				m.tz = cand.s->z;
				m.want = std::max(waveSize, (int)(pool * (0.5f + 0.3f * c.aggression)));
				m.want = std::min(m.want, pool);
				m.goal = hunt ? HUNT_GOAL : m.kind == Mission::RAZE ? 3 : 1;
				m.maxLoss = 0.6f;
				char why[160];
				snprintf(why, sizeof(why), "a wave's worth waiting (%d free), its guard %.0f", pool, cand.defence);
				give(g, m, why);
				lastAttack = now;
				lastSucceeded = succeeded;
			}
		}

		void give(Government& g, Mission& m, const char* why) { GiveMission(g, m, why); }

		void save(const Government& g, std::vector<std::string>& lines) const override {
			char buf[160];
			const PostureState& p = g.posture;
			snprintf(buf, sizeof(buf), "posture %d %.9g %d %.9g %.9g %.9g %.9g %d", (int)p.posture, p.since, p.changes, p.clear, p.ready, p.weak, p.strong, p.lost);
			lines.push_back(buf);
			snprintf(buf, sizeof(buf), "lastAttack %.9g %.17g", lastAttack, lastSucceeded);
			lines.push_back(buf);
			snprintf(buf, sizeof(buf), "lastCampaign %.9g %d", lastCampaign, campaignDecoy);
			lines.push_back(buf);
		}
		void load(Government& g, const std::string& line) override {
			PostureState p;
			int posture = 0;
			if (sscanf(line.c_str(), "posture %d %f %d %f %f %f %f %d", &posture, &p.since, &p.changes, &p.clear, &p.ready, &p.weak, &p.strong, &p.lost) == 8 && posture >= GROW && posture <= SIEGE) {
				p.posture = (uint8_t)posture;
				g.posture = p;
			}
			sscanf(line.c_str(), "lastAttack %f %lf", &lastAttack, &lastSucceeded);
			sscanf(line.c_str(), "lastCampaign %f %d", &lastCampaign, &campaignDecoy);
		}
	};

	// ---- The defence (War's; the war layer's before) ----
	// The places: the palace (250 m), each town away from it (150 m), the peasants out working
	// (40 m, a sample of 30). At each with enemy soldiers, the defence mission there (one per place)
	// gets soldiers from home, the nearest first, until it is 1.5 times the enemies' strength; at
	// the palace any soldier, elsewhere only those within 500 m. Away from the palace, when no help
	// would win (under 0.8 times), the peasants there walk home instead. The soldiers sent leave
	// `home`. Returns whether the palace's attackers outmatch all that could be sent (the Generals
	// then recall the attacks).
	constexpr float REACH = 80.0f; // how far beyond a place its attackers may shoot from

	bool Defend(Government& g, ServerGameObject* me, std::vector<ServerGameObject*>& home, bool sallyOnly = false)
	{
		Server& srv = g.server;
		ServerGameObject* palace = AIUtil::Palace(me);
		struct Place { Vector3 at; float radius; bool palace; bool sally = false; };
		std::vector<Place> places;
		if (palace && !sallyOnly)
			places.push_back({ palace->position, 250.0f, true });
		// The sally (WKB_MINTUNE sally=0 off): an enemy army Intelligence warns of within 500 m, standing
		// outside the palace's 250 m, is a place too, at the middle of those seen; the soldiers at home
		// go out only when they are "sallyRatio" (1.3) times its strength, else they stay home and the
		// barracks build up (no peasants flee from it). On Lakes (2026-12-19) 11 to 20 enemy fighters
		// camped there for minutes and nothing met them.
		if (palace && Tune("sally", 0.0f) > 0.0f && g.board.get("intel.approach") >= 3.0) {
			const Vector3 at((float)g.board.get("intel.approachX"), 0.0f, (float)g.board.get("intel.approachZ"));
			if ((at - palace->position).sqlen2xz() > 200.0f * 200.0f)
				places.push_back({ at, 80.0f, false, true });
		}
		std::vector<ServerGameObject*> towns;
		if (!sallyOnly)
			AIUtil::CollectTowns(me, towns);
		std::sort(towns.begin(), towns.end(), [](auto* a, auto* b) { return a->id < b->id; });
		for (ServerGameObject* t : towns)
			if (!palace || (t->position - palace->position).sqlen2xz() > 200.0f * 200.0f)
				places.push_back({ t->position, 150.0f, false });
		const std::vector<ServerGameObject*> peasants = AIUtil::Peasants(me);
		for (size_t i = 0; !sallyOnly && i < peasants.size(); i += std::max<size_t>(1, peasants.size() / 30))
			places.push_back({ peasants[i]->position, 40.0f, false });
		std::set<ServerGameObject*> seen;
		struct Threat { Place place; std::vector<ServerGameObject*> enemies; };
		std::vector<Threat> threats;
		for (const Place& p : places) {
			std::vector<ServerGameObject*> enemies;
			// (found inside the place; counted with those shooting into it from up to REACH beyond: in a
			// four-player game Lady Elinor's archers shot 14 defenders of a peasants' place from outside
			// its 40 m, and the defence, fighting only inside, killed none)
			// (a place whose enemies are all another's already is that one's threat; but each is sized
			// against all the enemies near it: counting only those not yet seen, the peasants' defence
			// saw 1 of 16 next to the palace's and sent soldiers into them)
			bool fresh = false;
			for (ServerGameObject* e : Seen::EnemiesNear(me, p.at, p.radius, false))
				fresh |= seen.insert(e).second;
			if (!fresh)
				continue;
			enemies = Seen::EnemiesNear(me, p.at, p.radius + REACH, false);
			for (ServerGameObject* e : enemies)
				seen.insert(e);
			threats.push_back({ p, std::move(enemies) });
		}
		// the palace first, then the biggest
		std::stable_sort(threats.begin(), threats.end(), [](const Threat& a, const Threat& b) {
			return a.place.palace != b.place.palace ? a.place.palace : a.enemies.size() > b.enemies.size(); });
		bool palaceUnmet = false;
		int sentNow = 0;
		for (Threat& t : threats) {
			int mi = -1;
			for (size_t i = 0; i < g.missions.size(); i++)
				if (g.missions[i].kind == Mission::DEFEND && dm::hypot(g.missions[i].tx - t.place.at.x, g.missions[i].tz - t.place.at.z) < 100.0f) {
					mi = (int)i;
					break;
				}
			std::vector<ServerGameObject*> meeting = mi >= 0 ? g.alive(g.missions[mi]) : std::vector<ServerGameObject*>();
			if (AIUtil::Strength(meeting, t.enemies) >= 1.5f * AIUtil::Strength(t.enemies, meeting))
				continue;
			std::stable_sort(home.begin(), home.end(), [&](ServerGameObject* a, ServerGameObject* b) {
				return (a->position - t.place.at).sqlen2xz() < (b->position - t.place.at).sqlen2xz(); });
			std::vector<ServerGameObject*> sent = meeting;
			size_t used = 0;
			while (used < home.size() && AIUtil::Strength(sent, t.enemies) < 1.5f * AIUtil::Strength(t.enemies, sent)) {
				if (!t.place.palace && (home[used]->position - t.place.at).sqlen2xz() > 500.0f * 500.0f)
					break;
				sent.push_back(home[used++]);
			}
			const float ratio = AIUtil::Strength(sent, t.enemies) / std::max(1.0f, AIUtil::Strength(t.enemies, sent));
			// striking back: who came with 5 or more is the Strategist's first target for 5 minutes
			if (t.enemies.size() >= 5)
				if (ServerGameObject* owner = t.enemies.front()->getPlayer())
					g.board.report("war.struckBy." + std::to_string(owner->id), g.now());
			if (t.place.sally && ratio < Tune("sallyRatio", 1.3f))
				continue; // (not strong enough: home, building up)
			if (!t.place.palace && ratio < 0.8f) {
				// no help that would win: the peasants there walk home
				std::vector<ServerGameObject*> flee;
				for (ServerGameObject* p : peasants)
					if ((p->position - t.place.at).sqlen2xz() < 50.0f * 50.0f)
						flee.push_back(p);
				AIUtil::SendHome(me, flee);
				g.board.report("war.peasantsFled", g.board.get("war.peasantsFled") + (double)flee.size());
				continue;
			}
			// (unmet: outmatched with enemies close, within 150 m; not an army passing at the edge)
			if (t.place.palace && ratio < 1.0f && !Seen::EnemiesNear(me, t.place.at, 150.0f, false).empty())
				palaceUnmet = true;
			if (!used)
				continue;
			if (mi < 0) {
				Mission m;
				m.kind = Mission::DEFEND;
				ServerGameObject* owner = t.enemies.front()->getPlayer();
				m.enemy = owner ? owner->id : 0;
				m.tx = t.place.at.x;
				m.tz = t.place.at.z;
				m.radius = t.place.radius;
				m.state = Mission::OUT;
				m.maxLoss = 1.0f; // (a defence doesn't give up: if it can't win, it isn't sent)
				char why[120];
				snprintf(why, sizeof(why), "%zu enemies at the %s", t.enemies.size(), t.place.palace ? "palace" : t.place.sally ? "door (a sally)" : t.place.radius > 100.0f ? "town" : "peasants");
				GiveMission(g, m, why);
				mi = (int)g.missions.size() - 1;
			}
			Mission& m = g.missions[mi];
			const std::vector<ServerGameObject*> given(home.begin(), home.begin() + used);
			AIUtil::Hold(me, given, t.place.at, nullptr);
			// outmatched at the palace: no one goes in alone; they gather at the palace (the Generals
			// fight only near it then) until the recalled missions are back (seed 3 of the four-player
			// games: the last soldiers went in one to three at a time, 0.07-0.6 times the attackers, and died)
			const bool gather = t.place.palace && ratio < 1.0f;
			for (ServerGameObject* u : given) {
				m.units.push_back(u->id);
				me->aiController.ministryUnits.insert(u->id);
				if (gather)
					continue;
				if (ServerGameObject* best = AIUtil::NearestReachable(u, t.enemies))
					AIUtil::Attack({ u }, best);
			}
			m.startUnits += (int)used;
			home.erase(home.begin(), home.begin() + used);
			sentNow += (int)used;
			g.log(WAR, "%zu soldiers to defend at (%.0f, %.0f) against %zu (mission %u, %.2f times their strength)", used, t.place.at.x, t.place.at.z,
				t.enemies.size(), m.id, ratio);
		}
		if (sallyOnly)
			return false;
		g.board.report("war.threats", (double)threats.size());
		g.board.report("war.defenders", g.board.get("war.defenders") + sentNow);
		// (the rest stays sorted by id, as the guard below takes it)
		std::sort(home.begin(), home.end(), [](auto* a, auto* b) { return a->id < b->id; });
		return palaceUnmet;
	}

	// ---- War ----
	struct War : Department {
		uint8_t id() const override { return WAR; }
		float period() const override { return 3.0f; }
		std::map<uint64_t, float> ready; // the abilities' cooldowns
		void save(const Government&, std::vector<std::string>& lines) const override {
			for (const auto& [key, until] : ready) {
				char buf[64];
				snprintf(buf, sizeof(buf), "ready %llu %.9g", (unsigned long long)key, until);
				lines.push_back(buf);
			}
		}
		void load(Government&, const std::string& line) override {
			unsigned long long key = 0;
			float until = 0.0f;
			if (sscanf(line.c_str(), "ready %llu %f", &key, &until) == 2)
				ready[key] = until;
		}

		void think(Government& g) override {
			ServerGameObject* me = g.player();
			if (!me)
				return;
			AIController& ai = me->aiController;
			ai.ministryWaves = !(MinOff() & 128);
			// The war layer defends home, with its militia (while fewer than 5 soldiers are there to
			// send), unless the budget "war.defence" asks War to (a test's, or a script's), and then only
			// against one rival. Step 14: with War's defence, which allowed no militia but for a falling
			// palace and held its soldiers at the palace while outnumbered, the peasants died to the
			// enemy's waves. Four players, 30 seeds: 93.5 characters both ways now (75 against 90 before,
			// 15 seeds). One against one, 15 seeds: the ministry side won 17 of 30 games, against 13
			// with War's defence (the same Generals without the ministries: 15).
			{
				auto it = g.board.budgets.find("war.defence");
				const bool asked = it != g.board.budgets.end() && it->second != 0.0;
				const bool several = g.board.get("intel.rivals") > 1.0;
				const bool was = ai.ministryDefence;
				ai.ministryDefence = !(MinOff() & 256) && asked && !several;
				if (was != ai.ministryDefence && thinks > 1)
					g.log(WAR, ai.ministryDefence ? "War defends home" : "the war layer defends home (%.0f rivals)", g.board.get("intel.rivals"));
			}
			ai.ministryTraining = !(MinOff() & 32);
			// the surplus into fighters, by counters
			if (!(MinOff() & 16))
				TrainByCounters(g);
			// the missions' units, for the war layer to leave alone
			ai.ministryUnits.clear();
			for (Mission& m : g.missions)
				for (ServerGameObject* u : g.alive(m))
					ai.ministryUnits.insert(u->id);
			// the fighters free at home: the war layer's pool (the defensive army, the scripts' idle
			// or not-fighting attackers near the palace), not its own defenders and waves nor the missions'
			ServerGameObject* myPalace = AIUtil::Palace(me);
			std::vector<ServerGameObject*> home = ai.freeFighters(myPalace ? myPalace->position : me->playerStartCameraPosition);
			std::sort(home.begin(), home.end(), [](auto* a, auto* b) { return a->id < b->id; });
			// the defence first: soldiers from home to every threat, as many as it needs (they leave the pool)
			// (with the war layer defending home, only the sally: an army camped at the door, Defend)
			const bool palaceUnmet = ai.ministryDefence ? Defend(g, me, home) : Defend(g, me, home, true);
			g.board.report("war.palaceUnmet", palaceUnmet ? 1.0 : 0.0);
			// a home guard: more for a careful General, more with a threat at home, and at home at least
			// as much power as (1.2 - 0.4 x aggression) times the strongest enemy army Intelligence knows
			// (one against one, missions with most of the soldiers left the peasants to the enemy's waves:
			// the ministry side ended with half the characters of the same General without it)
			const float threat = (float)g.board.get("intel.threat.home");
			int guard = std::max((int)Tune("guardFloor", 6.0f), (int)std::ceil(home.size() * (Tune("guardBase", 0.15f) + 0.25f * (1.0f - g.personality.aggression))));
			const float landed = (float)g.board.get("intel.landed"), landedPower = (float)g.board.get("intel.landedPower");
			if (threat > 0.0f || landed >= 3.0f)
				guard = std::max(guard, (int)home.size() / 2);
			{
				// (against all the known neighbours: the strongest and half of each other's army; with three
				// enemies the strongest alone left home open to the next one)
				float strongest = 0.0f, all = 0.0f;
				int armies = 0;
				for (const auto& [key, v] : g.board.reports)
					if (key.rfind("intel.", 0) == 0 && key.size() > 6 && key.compare(key.size() - 6, 6, ".power") == 0) {
						strongest = std::max(strongest, (float)v);
						all += (float)v;
						armies += v > 0.0;
					}
				const float against = strongest + 0.5f * (all - strongest);
				// (0.6-1.0 x, and at most 60 % of the soldiers at home, 75 % with more than one enemy army
				// known: with all of it kept, a General facing a big army never attacked at all and lost to
				// the war layer's waves)
				const float keep = against * (1.0f - 0.4f * g.personality.aggression);
				// without nights (no night waves to hold against) 40 %: 72-game checks per opponent, nights off
				// 163 vs 156 of 216 (Plus 60/57, plain 52/49, v9.5 51/50); with nights 40 % lost (144 vs 154), so 60 % stays
				const bool nights = g.server.environment.enabled() && g.server.environment.settings.dayNight;
				const float share = armies > 1 ? Tune("guardShareMany", 0.75f) : (nights ? Tune("guardShare", 0.6f) : Tune("guardShareDay", 0.4f));
				// the strongest stay home first
				std::vector<ServerGameObject*> byPower = home;
				std::stable_sort(byPower.begin(), byPower.end(), [](ServerGameObject* a, ServerGameObject* b) { return AIUtil::UnitPower(a) > AIUtil::UnitPower(b); });
				float kept = 0.0f;
				int n = 0;
				while (n < (int)byPower.size() && kept < keep)
					kept += AIUtil::UnitPower(byPower[n++]);
				guard = std::max(guard, std::min(n, (int)(home.size() * share)));
				g.board.report("war.guardPower", keep);
			}
			guard = std::min(guard, (int)home.size());
			// (the engines last: the guard is the first of the list, and an engine guards nothing)
			if (RazeByEngines())
				std::stable_partition(home.begin(), home.end(), [&](ServerGameObject* u) { return !CanRaze(g.server.gameSet.get(), u); });
			const int available = std::max(0, (int)home.size() - guard);
			float power = 0.0f;
			for (int i = guard; i < (int)home.size(); i++)
				power += AIUtil::UnitPower(home[i]);
			g.board.report("war.home", (double)home.size());
			g.board.report("war.guard", guard);
			// the recall (the Generals'): a threat at home over 1.2 times what is there to meet it
			bool part = false;
			{
				float homePower = 0.0f;
				for (ServerGameObject* u : home)
					homePower += AIUtil::UnitPower(u);
				// (without War's defence: the threat map's threat over what is at home)
				// (and with the warning: 5 or more enemy fighters within 500 m, more than 1.2 times what is
				// at home; the threat map's 250 m called them back when the wave was in the town already)
				// (improvement 9: one factor for all three, by the General's aggression, WKB_MINOFF 1073741824
				// off: x (0.5 + aggression), so a General of 0.5 has "recallFactor" itself, a careful one comes
				// home sooner, down to half of it, an aggressive one later, up to 1.5 times. 24 traced games:
				// 10 of 15 razes and 7 of 20 palace missions ended recalled, counted as failed; 72 games each, wins
				// of 72: unscaled 1.2 45, scaled 0.8 44, 1.2 45, 2.0 41, 3.0 42: later recalls finished a few more
				// razes and raids but lost the home more often; kept 1.2, the personality's say)
				const float recallFactor = Tune("recallFactor", 1.2f) * ((MinOff() & 1073741824) ? 1.0f : 0.5f + g.personality.aggression);
				const float approach = (float)g.board.get("intel.approachPower");
				const bool warned = g.board.get("intel.approach") >= 5.0 && approach > recallFactor * homePower + 50.0f;
				// (and a landing anywhere on the home's island over what is at home: Intelligence's intel.landed)
				const bool landing = landed >= 3.0f && landedPower > recallFactor * homePower + 50.0f;
				const bool recall = (ai.ministryDefence ? palaceUnmet : threat > ((MinOff() & 1073741824) ? 1.2f : recallFactor) * homePower + 50.0f) || warned || landing;
				const float against = std::max({ threat, warned ? approach : 0.0f, landing ? landedPower : 0.0f });
				// (in part, the attack plan's step 2a, off by default: 288 games, no gain; WKB_MINTUNE recallPart=1 on: only what is missing against
				// 1.2 times the threat, with the soldiers defending already and the towers at the palace; all of
				// them when those near enough are too few. Of the razes called back 54 % had 1.5 times the
				// enemy's whole army)
				if (recall && Tune("recallPart", 0.0f) > 0.0f) {
					float there = homePower;
					for (const Mission& m : g.missions)
						if (m.kind == Mission::DEFEND)
							for (uint32_t id : m.units)
								if (ServerGameObject* u = g.server.findObject(id); u && !u->deleted && !(u->flags & ServerGameObject::fTerminated))
									there += AIUtil::UnitPower(u);
					for (const auto& d : ai.warDefences)
						if (ServerGameObject* army = g.server.findObject(d.army); army && !army->deleted) {
							std::vector<ServerGameObject*> defenders;
							AIUtil::CollectUnits(army, defenders);
							for (ServerGameObject* u : defenders)
								there += AIUtil::UnitPower(u);
						}
					if (myPalace)
						Walk(me, [&](ServerGameObject* u) {
							if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && (u->position - myPalace->position).sqlen2xz() < 250.0f * 250.0f)
								there += AIUtil::UnitPower(u);
						});
					const float need = std::max(1.2f * against - there, palaceUnmet ? 0.2f * against : 0.0f);
					part = RecallPart(g, me, need, against);
				}
				g.board.report("war.recallPart", part ? 1.0 : 0.0);
				if (recall && !part && g.board.get("war.recall") == 0.0)
					g.log(WAR, "the missions come home: %s", palaceUnmet ? "the palace's attackers outmatch what is at home"
						: landing && !warned ? "a landing on the home's island" : "a threat at home");
				g.board.report("war.recall", recall && !part ? 1.0 : 0.0);
				g.board.report("war.homeThreat", against);
			}
			g.board.report("war.available", available);
			g.board.report("war.availablePower", power);
			{
				// (the free melee soldiers, for the Strategist's raids)
				int melee = 0, engines = 0;
				for (int i = guard; i < (int)home.size(); i++)
					engines += CanRaze(g.server.gameSet.get(), home[i]);
				g.board.report("war.availableEngines", engines);
				for (int i = guard; i < (int)home.size(); i++)
					melee += AIUtil::ClassOf(home[i]) != 2 && AIUtil::ClassOf(home[i]) != 0;
				g.board.report("war.availableMelee", melee);
			}
			g.board.report("war.inMissions", (double)ai.ministryUnits.size());
			if (thinks % 10 == 0) // (every 30 s)
				g.log(WAR, "%zu fighters free at home (guard %d, %d may go, power %.0f), %zu in missions; the war layer's defenders %zu",
					home.size(), guard, available, power, ai.ministryUnits.size(), ai.warDefences.size());
			// abilities at home, with enemies there
			if (threat > 0.0f)
				UseAbilities(g, home, ready);
			// (a new look's lookout (step 3) may come out of the guard: on Battleground the guard held every
			// soldier at home all game, "available" 0, and no look ever had a unit; one fast unit for two minutes)
			bool lookWaiting = false;
			for (Mission& m : g.missions)
				lookWaiting |= m.kind == Mission::SCOUT && m.goal == 1 && (int)g.alive(m).size() < m.want;
			if ((available <= 0 || part) && !lookWaiting)
				return;
			// the soldiers that may go: the guard stays (the first, by id: the oldest)
			std::vector<ServerGameObject*> free(home.begin() + (available > 0 ? guard : 0), home.end());
			for (Mission& m : g.missions) {
				if (available <= 0 && !(m.kind == Mission::SCOUT && m.goal == 1))
					continue;
				// (one lookout per new look: if it falls, that says where the army is; no second after it)
				if (m.kind == Mission::SCOUT && m.goal == 1 && !m.units.empty())
					continue;
				const std::vector<ServerGameObject*> have = g.alive(m);
				const int need = m.want - (int)have.size();
				// (a campaign's sappers march with it, two at most: they build its engines in the field, as
				// the game's own Sapper Army does at its siege target)
				if (m.kind == Mission::CAMPAIGN && m.state == Mission::ASSEMBLING && m.fieldEngines > 0) {
					int with = 0;
					for (ServerGameObject* u : have)
						with += u->blueprint->name == "Sapper";
					std::vector<ServerGameObject*> joining;
					for (auto it = free.begin(); it != free.end() && with < 2;)
						if ((*it)->blueprint->name == "Sapper") {
							joining.push_back(*it);
							it = free.erase(it);
							with++;
						}
						else
							++it;
					if (!joining.empty()) {
						for (ServerGameObject* u : joining) {
							m.units.push_back(u->id);
							ai.ministryUnits.insert(u->id);
						}
						ServerGameObject* palace = AIUtil::Palace(me);
						const Vector3 from = palace ? palace->position : Centre(joining);
						Vector3 dir = Vector3(m.tx, 0, m.tz) - from;
						dir.y = 0;
						const float len = dir.len2xz();
						AIUtil::Hold(me, joining, len > 1.0f ? from + dir * (std::min(60.0f, len * 0.5f) / len) : from, nullptr);
						g.log(WAR, "%zu sappers to campaign %u", joining.size(), m.id);
					}
				}
				// (reinforcements in groups of 4 at least, or all that is needed: one at a time, they
				// walked to the target alone and died there)
				// (none for a mission at sea or landed across it: they can't walk there)
				if (m.kind == Mission::DEFEND || need <= 0 || free.empty() || m.state == Mission::RETURNING || m.ferry || (m.state == Mission::OUT && (int)free.size() < std::min(need, 4)))
					continue;
				// those that counter the target's known army first (its classes' shares), then the strongest
				float shares[5] = {};
				float total = 0.0f;
				for (const Sighting* s : g.picture.of(m.enemy))
					if (s->fighter) { shares[s->cls] += s->power; total += s->power; }
				auto score = [&](ServerGameObject* u) {
					const int cls = AIUtil::ClassOf(u);
					float f = 1.0f;
					if (total > 0.0f) {
						f = 0.0f;
						for (int k = 0; k < 5; k++)
							f += shares[k] / total * AIUtil::ClassFactor(cls, k);
					}
					// a scout: the fastest (light cavalry first)
					if (m.kind == Mission::SCOUT || m.kind == Mission::WATCH)
						return (cls == 4 ? 1000.0f : cls == 3 ? 500.0f : 0.0f) - AIUtil::UnitPower(u);
					// a raid (improvement 4): fast melee first, light then heavy cavalry, then foot, archers
					// last (archers chasing peasants ended in melee, and raids made no kills)
					// siege engines go with the attacks on buildings first, and never on a raid
					// (every engine with the specialists: Bombard, Rocket Launcher, Infernal Engine, Rock Thrower, ...)
					if (u->blueprint->name == "Sapper" && Tune("sapperHome", 1.0f) > 0.0f)
						return -1e9f; // (the sapper stays home and builds the engines; removed below)
					if ((IsSiegeName(u->blueprint->name) || (!(MinOff() & 524288) && UnitRole(g.server.gameSet.get(), u->blueprint) == ROLE_ENGINE)) && !(MinOff() & 8192))
						return m.kind == Mission::RAZE || m.kind == Mission::PALACE || m.kind == Mission::CAMPAIGN ? 5000.0f : -5000.0f;
					if (m.kind == Mission::RAID && !(MinOff() & 4096))
						return (cls == 4 ? 3000.0f : cls == 3 ? 2000.0f : cls == 1 ? 1000.0f : cls == 2 ? 0.0f : 500.0f) + AIUtil::UnitPower(u) * 0.01f;
					return f * 100.0f + AIUtil::UnitPower(u) * 0.01f;
				};
				if (Tune("sapperHome", 1.0f) > 0.0f)
					free.erase(std::remove_if(free.begin(), free.end(), [](ServerGameObject* u) { return u->blueprint->name == "Sapper"; }), free.end());
				std::stable_sort(free.begin(), free.end(), [&](ServerGameObject* a, ServerGameObject* b) {
					const float sa = score(a), sb = score(b);
					return sa != sb ? sa > sb : a->id < b->id; });
				// (no militia as lookouts, WKB_MINTUNE militiaLook=1 allows them: they are the farmers and
				// builders after the fight, and a lookout is lost more often than not; the last resort only,
				// no other free unit and the enemy seen near home)
				std::vector<ServerGameObject*> pick = free;
				if ((m.kind == Mission::SCOUT || m.kind == Mission::WATCH) && Tune("militiaLook", 0.0f) <= 0.0f) {
					auto isMilitia = [](ServerGameObject* u) { return u->blueprint->name.find("Militia") != std::string::npos; };
					const bool other = std::any_of(pick.begin(), pick.end(), [&](ServerGameObject* u) { return !isMilitia(u); });
					const bool danger = g.board.get("intel.approach") >= 1.0 || g.board.get("intel.threat.home") >= 20.0;
					if (other || !danger || m.goal == 1)
						pick.erase(std::remove_if(pick.begin(), pick.end(), isMilitia), pick.end());
					if (pick.empty())
						continue;
				}
				std::vector<ServerGameObject*> given(pick.begin(), pick.begin() + std::min<size_t>(need, pick.size()));
				for (ServerGameObject* u : given)
					free.erase(std::find(free.begin(), free.end(), u));
				// the supports with an attack (WKB_MINOFF 524288 off): one per 8 soldiers of those
				// the free fighters leave at home (priests, bishops, inquisitors, priestesses, spies:
				// not fighters, so no mission ever took them; they heal, curse, bless and set fires
				// where the mission fights, by the abilities' rules)
				if (!(MinOff() & 524288) && (m.kind == Mission::PALACE || m.kind == Mission::RAZE || m.kind == Mission::CAMPAIGN)) {
					const GameSet* gs = g.server.gameSet.get();
					int room = std::max(1, (int)given.size() / 8);
					for (ServerGameObject* u : SupportsAtHome(me, ai)) {
						if (room <= 0)
							break;
						const int role = UnitRole(gs, u->blueprint);
						// (the spies work alone since improvement 2: Saboteurs below)
						if ((role != ROLE_SUPPORT && (role != ROLE_SABOTEUR || !(MinOff() & 33554432))) || std::find(given.begin(), given.end(), u) != given.end())
							continue;
						given.push_back(u);
						room--;
					}
				}
				for (ServerGameObject* u : given) {
					m.units.push_back(u->id);
					ai.ministryUnits.insert(u->id);
				}
				// assembling: they gather on the way out; out already (reinforcements): to the mission
				ServerGameObject* palace = AIUtil::Palace(me);
				const Vector3 from = palace ? palace->position : Centre(given);
				Vector3 to(m.tx, 0, m.tz);
				if (m.state == Mission::ASSEMBLING) {
					Vector3 dir = to - from;
					dir.y = 0;
					const float len = dir.len2xz();
					const Vector3 rally = len > 1.0f ? from + dir * (std::min(60.0f, len * 0.5f) / len) : from;
					AIUtil::Hold(me, given, rally, nullptr);
				}
				else if (ServerGameObject* t = g.server.findObject(m.target); t && !t->deleted)
					AIUtil::Attack(given, t);
				else
					AIUtil::Hold(me, given, Centre(g.alive(m)), nullptr);
				g.log(WAR, "%zu soldiers to mission %u (%s)", given.size(), m.id, Mission::KindName(m.kind));
			}
		}
	};

	// ---- The Generals ----
	struct Generals : Department {
		uint8_t id() const override { return GENERALS; }
		float period() const override { return 1.0f; }
		std::map<uint64_t, float> ready; // the abilities' cooldowns
		std::map<uint32_t, std::pair<uint32_t, float>> spyJobs; // spy -> (its target, since)
		std::set<uint32_t> spiedOn; // the enemies whose foot soldiers a spy has shown
		void save(const Government&, std::vector<std::string>& lines) const override {
			for (const auto& [key, until] : ready) {
				char buf[64];
				snprintf(buf, sizeof(buf), "ready %llu %.9g", (unsigned long long)key, until);
				lines.push_back(buf);
			}
			for (const auto& [spy, job] : spyJobs) {
				char buf[80];
				snprintf(buf, sizeof(buf), "spy %u %u %.9g", spy, job.first, job.second);
				lines.push_back(buf);
			}
			for (uint32_t e : spiedOn)
				lines.push_back("spied " + std::to_string(e));
		}
		void load(Government& g, const std::string& line) override {
			unsigned long long key = 0;
			unsigned spy = 0, tgt = 0;
			float until = 0.0f;
			if (sscanf(line.c_str(), "ready %llu %f", &key, &until) == 2)
				ready[key] = until;
			else if (sscanf(line.c_str(), "spy %u %u %f", &spy, &tgt, &until) == 3) {
				spyJobs[spy] = { tgt, until };
				if (ServerGameObject* me = g.player())
					me->aiController.ministryHeld.insert(spy);
			}
			else if (sscanf(line.c_str(), "spied %u", &tgt) == 1)
				spiedOn.insert(tgt);
		}

		void think(Government& g) override {
			ServerGameObject* me = g.player();
			if (!me)
				return;
			Server& srv = g.server;
			const float now = g.now();
			for (Mission& m : g.missions)
				if (m.kind == Mission::CAMPAIGN && m.state == Mission::ASSEMBLING && (!m.reqs.empty() || m.fieldEngines > 0))
					requisition(g, me, m, now);
			KeepBudgets(g, me);
			for (size_t i = 0; i < g.missions.size();) {
				Mission& m = g.missions[i];
				const char* end = command(g, me, m, now);
				if (!end) {
					i++;
					continue;
				}
				const std::vector<ServerGameObject*> units = g.alive(m);
				if (m.landed && !units.empty()) {
					// landed across the sea: no walk home; they fight on as one of the scripts' waves
					const std::vector<ServerGameObject*> near = Seen::EnemyBuildingsNear(me, Centre(units), 400.0f);
					ServerGameObject* home = AIUtil::HomeArmy(me);
					if (!near.empty())
						me->aiController.launchWave(units, near.front(), home ? home : me);
				}
				else
					AIUtil::SendHome(me, units);
				for (uint32_t id : m.units)
					me->aiController.ministryUnits.erase(id);
				const int kills = KillsOf(srv, m) - m.kills0;
				// (improvement 10: the target's structure left, -1 if none or gone)
				float left = -1.0f;
				if (ServerGameObject* t = m.target ? srv.findObject(m.target) : nullptr; t && !t->deleted && !(t->flags & ServerGameObject::fTerminated)) {
					const int si = srv.gameSet->items.names.getIndex("Structural Integrity"), cap = srv.gameSet->items.names.getIndex("Structural Integrity Capacity");
					if (si >= 0 && cap >= 0 && t->getItem(cap) > 0.0f)
						left = t->getItem(si) / t->getItem(cap);
				}
				g.log(GENERALS, "mission %u (%s) ends: %s; %zu of %d back, %d kills, %d buildings razed, %.0f s, target left %.2f", m.id, Mission::KindName(m.kind), end,
					units.size(), std::max(m.startUnits, (int)m.units.size()), kills, m.progress, now - m.since, left);
				g.log(GENERALS, "mission %u back: %s", m.id, Composition(units).c_str());
				if ((m.kind == Mission::SCOUT || m.kind == Mission::WATCH) && units.empty())
					g.board.report("war.lookLostAt", now);
				const std::string k = std::string("missions.") + Mission::KindName(m.kind) + "." + (strcmp(end, "done") == 0 ? "done" : "failed");
				g.board.report(k, g.board.get(k) + 1);
				// (why, and the buildings razed whatever its end: the census, test.cpp. No spaces in a report's name:
				// the save's)
				if (strcmp(end, "done") != 0) {
					std::string why = std::string("missions.") + Mission::KindName(m.kind) + ".why." + end;
					std::replace(why.begin(), why.end(), ' ', '_');
					g.board.report(why, g.board.get(why) + 1);
				}
				if (m.progress > 0) {
					const std::string kr = std::string("missions.") + Mission::KindName(m.kind) + ".razed";
					g.board.report(kr, g.board.get(kr) + m.progress);
				}
				const std::string kk = std::string("missions.") + Mission::KindName(m.kind) + ".kills";
				g.board.report(kk, g.board.get(kk) + kills);
				g.missions.erase(g.missions.begin() + i);
			}
			if (!(MinOff() & 33554432) && !(MinOff() & 524288) && (int)now % 5 == 0)
				saboteurs(g, me, now);
		}

		// The spies (improvement 2, WKB_MINOFF 33554432 off): alone, not with the attacks (a spy that
		// attacks with a wave fights no better than a peasant and is seen). Each free spy at home takes
		// a job at the nearest enemy's town: first "Spy on Infantry" at a Barracks or Hall of Warriors
		// (that enemy's foot soldiers shown), then "Arson" at the building with the fewest enemy soldiers
		// near it (no towers or forts). A job ends when its target is gone, after 150 s, or when the spy
		// is idle again; the spy is held from the scripts meanwhile.
		void saboteurs(Government& g, ServerGameObject* me, float now) {
			Server& srv = g.server;
			const GameSet* gs = srv.gameSet.get();
			AIController& ai = me->aiController;
			const int arson = gs->commands.names.getIndex("Arson"), spyOn = gs->commands.names.getIndex("Spy on Infantry");
			if (arson < 0)
				return;
			for (auto it = spyJobs.begin(); it != spyJobs.end();) {
				ServerGameObject* s = srv.findObject(it->first);
				ServerGameObject* t = srv.findObject(it->second.first);
				const bool alive = s && !s->deleted && !(s->flags & ServerGameObject::fTerminated);
				const bool over = !alive || !t || t->deleted || now - it->second.second > 150.0f
					|| (now - it->second.second > 10.0f && !s->orderConfig.getCurrentOrder());
				if (over) {
					ai.ministryHeld.erase(it->first);
					if (alive)
						g.board.report("war.spyJobsDone", g.board.get("war.spyJobsDone") + 1);
					it = spyJobs.erase(it);
				}
				else
					++it;
			}
			// (B2, castle proposal: while a campaign musters the spies wait at home, and their fires go
			// with its march, as the Warrior Kings guide times spies with the main attack; WKB_MINTUNE
			// campaignSpies=0 off)
			if (Tune("campaignSpies", 1.0f) > 0.0f)
				for (const Mission& m : g.missions)
					if (m.kind == Mission::CAMPAIGN && m.state == Mission::ASSEMBLING)
						return;
			std::vector<ServerGameObject*> free;
			for (ServerGameObject* u : SupportsAtHome(me, ai))
				if (UnitRole(gs, u->blueprint) == ROLE_SABOTEUR && !spyJobs.count(u->id))
					free.push_back(u);
			if (free.empty())
				return;
			// the nearest enemy with a palace
			ServerGameObject* palace = AIUtil::Palace(me);
			ServerGameObject* enemy = nullptr, * enemyPalace = nullptr;
			for (ServerGameObject* e : EnemyPlayers(srv, me))
				if (ServerGameObject* ep = AIUtil::Palace(e); ep && Seen::Knows(me, ep)) // (one it has seen)
					if (!enemyPalace || (palace && (ep->position - palace->position).sqlen2xz() < (enemyPalace->position - palace->position).sqlen2xz())) {
						enemy = e;
						enemyPalace = ep;
					}
			if (!enemyPalace)
				return;
			std::vector<ServerGameObject*> buildings = Seen::EnemyBuildingsNear(me, enemyPalace->position, 300.0f);
			std::set<uint32_t> taken;
			for (const auto& [spy, job] : spyJobs)
				taken.insert(job.first);
			for (ServerGameObject* s : free) {
				ServerGameObject* pick = nullptr;
				int cmd = -1;
				if (spyOn >= 0 && !spiedOn.count(enemy->id))
					for (ServerGameObject* b : buildings)
						if ((b->blueprint->name.rfind("Barracks", 0) == 0 || b->blueprint->name.rfind("Hall of Warriors", 0) == 0) && gs->commands[spyOn].canBeExecuted(s, b)) {
							pick = b;
							cmd = spyOn;
							spiedOn.insert(enemy->id);
							break;
						}
				if (!pick) {
					size_t fewest = 1000;
					for (ServerGameObject* b : buildings) {
						const std::string& n = b->blueprint->name;
						if (taken.count(b->id) || n.find("Tower") != std::string::npos || n.find("Fort") != std::string::npos || n.find("Foundation") != std::string::npos
							|| !gs->commands[arson].canBeExecuted(s, b))
							continue;
						const size_t guards = Seen::EnemiesNear(me, b->position, 40.0f, true).size();
						if (guards < fewest) {
							fewest = guards;
							pick = b;
							cmd = arson;
						}
					}
				}
				if (!pick)
					continue;
				gs->commands[cmd].execute(s, pick, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
				ai.ministryHeld.insert(s->id);
				spyJobs[s->id] = { pick->id, now };
				taken.insert(pick->id);
				g.board.report(cmd == arson ? "war.spyArson" : "war.spyScout", g.board.get(cmd == arson ? "war.spyArson" : "war.spyScout") + 1);
				g.log(GENERALS, "spy %u: %s at %s %u", s->id, gs->commands.getString(cmd).c_str(), pick->blueprint->name.c_str(), pick->id);
			}
		}

		// The General's requisition (every 3 s): it claims a budget for what is left on its list and buys
		// from it. The claim, per resource: "reqShare" (0.6) of what came in since the last claim and of
		// the free stock (over the other reserves and budgets) per 30 s, up to what the list still costs.
		// The purchases: sappers, then the named units, then line soldiers (the class furthest under the
		// army's mix: heavy infantry 35 %, archers 30, heavy cavalry 20, light cavalry 15), each only
		// when the budget covers it. The engines its sappers will build keep their wood in the budget.
		void requisition(Government& g, ServerGameObject* me, Mission& m, float now) {
			// (the claims every think, 1 s: every 3 s the others had spent what came in between, and the
			// budgets stood still for minutes, food at 9-42 of 500; the purchases every 3 s)
			const bool buying = now - m.lastBuy >= 3.0f;
			const float dt = 1.0f;
			if (buying)
				m.lastBuy = now;
			const GameSet* gs = g.server.gameSet.get();
			AIController& ai = me->aiController;
			// (the budgets off while the General looks and buys: they are its own)
			float kept[3];
			for (int r = 0; r < 3; r++) {
				kept[r] = ai.reserveWar[r];
				ai.reserveWar[r] = 0.0f;
			}
			std::vector<std::pair<ServerGameObject*, std::vector<std::string>>> trainers;
			if (buying)
				trainers = AIUtil::Trainers(me, false);
			// what the list still costs
			float* lineCost = m.lineCost;
			if (buying) {
				float sum[3] = {};
				int n = 0;
				for (const auto& [b, names] : trainers)
					for (const std::string& name : names) {
						const GameObjBlueprint* bp = gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, name);
						if (UnitRole(gs, bp) != ROLE_LINE || AIUtil::TypeClass(bp) < 1)
							continue;
						float c[3];
						CostOf(bp, c);
						for (int r = 0; r < 3; r++)
							sum[r] += c[r];
						n++;
					}
				if (n > 0)
					for (int r = 0; r < 3; r++)
						lineCost[r] = sum[r] / n;
			}
			float owed[3] = {};
			for (const Mission::Requisition& q : m.reqs) {
				const int left = std::max(0, q.want - q.got);
				float c[3];
				if (q.name == "line")
					std::copy(lineCost, lineCost + 3, c);
				else
					CostOf(gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, q.name), c);
				for (int r = 0; r < 3; r++)
					owed[r] += left * c[r];
			}
			float engine[3];
			FieldEngineCost(gs, engine);
			for (int r = 0; r < 3; r++)
				owed[r] += m.fieldEngines * engine[r];
			// the claim
			static const int RES[3] = { Tags::PDITEM_FOOD, Tags::PDITEM_WOOD, Tags::PDITEM_GOLD };
			const float share = Tune("reqShare", 0.6f);
			for (int r = 0; r < 3; r++) {
				const float stock = me->getItem(RES[r]);
				// (before the Builders' and Research's plan-ahead reserves: War gives the campaign its budget.
				// Over them, the Fortress General's budget stood at 36 food of 500 for six minutes while the
				// Builders kept 1000 food back for a Michael Statue; only the winter's food and the other
				// Generals' budgets come first; WKB_MINTUNE reqFirst=0 after the reserves)
				float others = (r == 0 ? ai.winterReserve : 0.0f) + (Tune("reqFirst", 1.0f) > 0.0f ? 0.0f : ai.ministryReserve(r));
				others += kept[r] - m.funds[r]; // (the other Generals' budgets)
				const float free = std::max(0.0f, stock - others - m.funds[r]);
				const float came = m.lastStock[r] >= 0.0f ? std::max(0.0f, stock - m.lastStock[r]) : 0.0f;
				const float claim = std::min({ std::max(0.0f, owed[r] - m.funds[r]), share * (came + free * dt / 30.0f), free });
				m.funds[r] = std::min({ m.funds[r] + claim, owed[r], stock });
			}
			// the purchases (three at most each time)
			int bought = 0;
			auto buy = [&](Mission::Requisition& q) {
				if (!buying || q.got >= q.want || bought >= 3)
					return;
				ServerGameObject* where = nullptr;
				const GameObjBlueprint* type = nullptr;
				if (q.name == "line") {
					// the class furthest under the mix among the campaign's own
					static const float MIX[5] = { 0.0f, 0.35f, 0.30f, 0.20f, 0.15f };
					int own[5] = {}, total = 0;
					for (ServerGameObject* u : g.alive(m)) {
						const int k = AIUtil::ClassOf(u);
						if (k >= 1 && k <= 4) { own[k]++; total++; }
					}
					float best = -1e9f;
					for (const auto& [b, names] : trainers)
						for (const std::string& name : names) {
							const GameObjBlueprint* bp = gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, name);
							const int k = AIUtil::TypeClass(bp);
							if (UnitRole(gs, bp) != ROLE_LINE || k < 1 || k > 4)
								continue;
							float c[3];
							CostOf(bp, c);
							if (c[0] > m.funds[0] || c[1] > m.funds[1] || c[2] > m.funds[2])
								continue;
							const float score = MIX[k] - (total > 0 ? (float)own[k] / total : 0.0f) - (c[0] + c[1] + c[2]) * 0.0001f;
							if (score > best) { best = score; where = b; type = bp; }
						}
				}
				else
					for (const auto& [b, names] : trainers)
						if (!where && std::find(names.begin(), names.end(), q.name) != names.end()) {
							where = b;
							type = gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, q.name);
						}
				if (!where || !type)
					return;
				float c[3];
				CostOf(type, c);
				if (c[0] > m.funds[0] || c[1] > m.funds[1] || c[2] > m.funds[2])
					return;
				if (!AIUtil::Train(me, where, type->name))
					return;
				for (int r = 0; r < 3; r++)
					m.funds[r] = std::max(0.0f, m.funds[r] - c[r]);
				q.got++;
				bought++;
				trainers.erase(std::remove_if(trainers.begin(), trainers.end(), [&](const auto& t) { return t.first == where; }), trainers.end());
				const std::string k = "war.req." + type->name;
				g.board.report(k, g.board.get(k) + 1);
				g.log(GENERALS, "campaign %u's General orders a %s (%d of %d %s; budget %.0f %.0f %.0f)", m.id, type->name.c_str(), q.got, q.want, q.name.c_str(),
					m.funds[0], m.funds[1], m.funds[2]);
			};
			for (Mission::Requisition& q : m.reqs)
				if (q.name == "Sapper")
					buy(q);
			for (Mission::Requisition& q : m.reqs)
				if (q.name != "Sapper" && q.name != "line")
					buy(q);
			for (int i = 0; i < 3; i++)
				for (Mission::Requisition& q : m.reqs)
					if (q.name == "line")
						buy(q);
			for (int r = 0; r < 3; r++) {
				m.lastStock[r] = me->getItem(RES[r]);
				ai.reserveWar[r] = kept[r];
			}
			if (g.trace && buying && (int)(now / 3.0f) % 10 == 0) {
				std::string list;
				for (const Mission::Requisition& q : m.reqs)
					list += " " + q.name + " " + std::to_string(q.got) + "/" + std::to_string(q.want);
				g.log(GENERALS, "campaign %u requisition:%s, field engines %d; budget %.0f %.0f %.0f of %.0f %.0f %.0f", m.id, list.c_str(), m.fieldEngines,
					m.funds[0], m.funds[1], m.funds[2], owed[0], owed[1], owed[2]);
			}
		}

		// the list fulfilled: every unit ordered, and the field engines' budget there with a sapper
		bool requisitioned(Government& g, const Mission& m, const std::vector<ServerGameObject*>& units) {
			for (const Mission::Requisition& q : m.reqs)
				if (q.name != "line" && q.got < q.want)
					return false;
			// (the field engines built at the muster: none left to lay, no foundation standing)
			(void)g; (void)units;
			return m.fieldEngines <= 0 && m.foundations.empty();
		}

		// The siege camp: the campaign stops "campDist" (170) m short of its target, its sappers build
		// the field engines there from its budget (a Trebuchet first where researched and affordable, else
		// Battering Rams), the engines built join it, and it fights what comes to the camp. Then the
		// assault (with all of them), when the engines are built or after "campTime" (300) s. True while
		// it camps.
		// The sappers' field work at `at` (the muster's rally, or a camp): the engines built there join the
		// mission; with `lay` the sappers lay the field engines from its budget (a Trebuchet first where
		// researched and affordable, else Battering Rams); an idle sapper builds a foundation another left
		void fieldWork(Government& g, ServerGameObject* me, Mission& m, std::vector<ServerGameObject*>& units, const Vector3& at, bool lay) {
			Server& srv = g.server;
			const GameSet* gs = srv.gameSet.get();
			AIController& ai = me->aiController;
			// the foundations still standing
			m.foundations.erase(std::remove_if(m.foundations.begin(), m.foundations.end(), [&](uint32_t id) {
				ServerGameObject* f = srv.findObject(id);
				return !f || f->deleted; }), m.foundations.end());
			// the engines built at the camp join it
			Walk(me, [&](ServerGameObject* u) {
				if (u->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER || ai.ministryUnits.count(u->id) || (u->flags & ServerGameObject::fTerminated))
					return;
				const std::string& n = u->blueprint->name;
				if ((n == "Battering Ram" || n == "Trebuchet" || n == "Rocket Launcher") && (u->position - at).sqlen2xz() < 90.0f * 90.0f) {
					m.units.push_back(u->id);
					ai.ministryUnits.insert(u->id);
					units.push_back(u);
					g.board.report("war.fieldEngines", g.board.get("war.fieldEngines") + 1);
					g.log(GENERALS, "campaign %u: a %s joins it", m.id, n.c_str());
				}
			});
			std::vector<ServerGameObject*> sappers;
			for (ServerGameObject* u : units)
				if (u->blueprint->name == "Sapper")
					sappers.push_back(u);
			// the sappers lay the engines (from the budget: kept back from every other spender, not from
			// the General's own)
			if (lay && m.fieldEngines > 0)
				for (ServerGameObject* s : sappers) {
					if (m.fieldEngines <= 0)
						break;
					if (s->orderConfig.getCurrentOrder() && (s->position - at).sqlen2xz() < 60.0f * 60.0f) {
						const std::string o = gs->orders.getString(s->orderConfig.getCurrentOrder()->blueprint->bpid);
						if (o.rfind("Build", 0) == 0)
							continue;
					}
					float kept[3];
					for (int r = 0; r < 3; r++) {
						kept[r] = ai.reserveWar[r];
						ai.reserveWar[r] = std::max(0.0f, kept[r] - m.funds[r]);
					}
					std::vector<const char*> cmds;
					if (Tune("fieldTrebuchet", 1.0f) > 0.0f)
						cmds.push_back("Build Trebuchet");
					cmds.push_back("Build Battering Ram");
					ServerGameObject* f = LayEngine(g, s, at, 10.0f, 50.0f, cmds);
					for (int r = 0; r < 3; r++)
						ai.reserveWar[r] = kept[r];
					if (!f)
						break;
					float c[3];
					CostOf(f->blueprint, c);
					for (int r = 0; r < 3; r++) {
						m.funds[r] = std::max(0.0f, m.funds[r] - c[r]);
						ai.reserveWar[r] = std::max(0.0f, ai.reserveWar[r] - c[r]);
					}
					m.foundations.push_back(f->id);
					m.fieldEngines--;
				}
			// an idle sapper builds a foundation another left
			if (!m.foundations.empty()) {
				const int build = gs->orders.names.getIndex("Build");
				for (ServerGameObject* s : sappers)
					if (!s->orderConfig.getCurrentOrder() && build >= 0)
						if (ServerGameObject* f = srv.findObject(m.foundations.front()))
							s->orderConfig.addOrder(&gs->orders[build], Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, f);
			}
		}

		// The siege camp, for engines still to build when the campaign marched (the muster builds them
		// now): it stops "campDist" (250) m short of its target, its sappers build them there, and it
		// fights what comes to the camp. Then the assault (with all of them), when the engines are built
		// or after "campTime" (240) s. True while it camps. (At 170 m the Keep's defenders came out: 14 of
		// 20 died in the 5 minutes, the sapper too, and no engine was built)
		bool camp(Government& g, ServerGameObject* me, Mission& m, std::vector<ServerGameObject*>& units, ServerGameObject* target, float now) {
			const Vector3 at(m.cx, 0, m.cz);
			int near = 0;
			for (ServerGameObject* u : units)
				near += (u->position - at).sqlen2xz() < 60.0f * 60.0f;
			const bool arrived = near * 10 >= (int)units.size() * 6;
			std::vector<ServerGameObject*> sappers, others;
			for (ServerGameObject* u : units)
				(u->blueprint->name == "Sapper" ? sappers : others).push_back(u);
			if (sappers.empty())
				m.fieldEngines = 0;
			fieldWork(g, me, m, units, at, arrived);
			// the camp defends itself
			const std::vector<ServerGameObject*> enemies = Seen::EnemiesNear(me, at, 80.0f, false);
			if (!enemies.empty())
				for (ServerGameObject* u : others)
					if (!u->orderConfig.getCurrentOrder() || (u->position - at).sqlen2xz() > 100.0f * 100.0f)
						if (ServerGameObject* e = AIUtil::NearestReachable(u, enemies))
							AIUtil::Attack({ u }, e);
			const bool built = m.fieldEngines <= 0 && m.foundations.empty();
			if (!target || built || now > m.campUntil) {
				m.campUntil = 0.0f;
				m.fieldEngines = 0;
				for (float& f : m.funds)
					f = 0.0f;
				KeepBudgets(g, me);
				m.stateSince = now;
				m.startUnits = (int)units.size();
				int engines = 0;
				for (ServerGameObject* u : units)
					engines += IsSiegeName(u->blueprint->name);
				g.log(GENERALS, "campaign %u breaks camp%s: %zu units, %d engines; %s", m.id, built ? "" : " (time)", units.size(), engines, Composition(units).c_str());
				if (target && AIUtil::Launch(me, units, target))
					g.log(GENERALS, "mission %u out: a wave of %zu at %s %u", m.id, units.size(), target->blueprint->name.c_str(), target->id);
				return false;
			}
			// on the way: they walk to the camp
			if (!arrived)
				for (ServerGameObject* u : units)
					if (!u->orderConfig.getCurrentOrder())
						AIUtil::Hold(me, { u }, at, nullptr);
			return true;
		}

		// a mission's step; its end ("done", "lost", "too long", "outmatched", ...: counted by reason) or null while it goes on
		const char* command(Government& g, ServerGameObject* me, Mission& m, float now) {
			Server& srv = g.server;
			std::vector<ServerGameObject*> units = g.alive(m);
			ServerGameObject* target = m.target ? srv.findObject(m.target) : nullptr;
			if (target && (target->deleted || (target->flags & ServerGameObject::fTerminated)))
				target = nullptr;
			if (m.state == Mission::ASSEMBLING) {
				// all there; or after a minute 60% of them, after two half; after three it gives up
				int have = (int)units.size();
				// (B: a campaign musters longer: 70 % after 8 minutes, half (at least 12) after 10, else it gives up)
				int engines = 0;
				for (ServerGameObject* u : units)
					engines += u->blueprint->name != "Sapper" && (IsSiegeName(u->blueprint->name) || (!(MinOff() & 524288) && UnitRole(srv.gameSet.get(), u->blueprint) == ROLE_ENGINE));
				// (the requisition's field engines: the sappers build them at the rally while the army gathers,
				// from the budget, once it covers one, and the army marches with them; a sapper with the
				// mission near the rally lays them)
				if (m.kind == Mission::CAMPAIGN && (m.fieldEngines > 0 || !m.foundations.empty())) {
					ServerGameObject* palace = AIUtil::Palace(me);
					const Vector3 from = palace ? palace->position : Centre(units);
					Vector3 dir = Vector3(m.tx, 0, m.tz) - from;
					dir.y = 0;
					const float len = dir.len2xz();
					const Vector3 rally = len > 1.0f ? from + dir * (std::min(60.0f, len * 0.5f) / len) : from;
					bool sapperThere = false;
					for (ServerGameObject* u : units)
						sapperThere |= u->blueprint->name == "Sapper" && (u->position - rally).sqlen2xz() < 80.0f * 80.0f;
					fieldWork(g, me, m, units, rally, sapperThere);
					have = (int)units.size();
				}
				// (the column by the character, not the board: the board's value came a think after the campaign
				// was given, read as 0, and every campaign went out at once without one)
				const int column = (int)Tune("campaignEngines", 1.0f) + (g.personality.siege > 0.5f ? 1 : 0);
				const bool columnReady = m.kind != Mission::CAMPAIGN || now - m.since > 480.0f
					|| (Tune("requisition", 1.0f) > 0.0f ? requisitioned(g, m, units) : engines >= column);
				const bool ready = m.kind == Mission::CAMPAIGN
					? (have >= m.want && columnReady) || (now - m.since > 480.0f && have >= std::max(1, m.want * 7 / 10)) || (now - m.since > 600.0f && have >= std::max(12, m.want / 2))
					: have >= m.want || (now - m.since > 60.0f && have >= std::max(1, m.want * 6 / 10))
					|| (now - m.since > 120.0f && have >= std::max(1, m.want / 2));
				if (now - m.since > (m.kind == Mission::CAMPAIGN ? 600.0f : 180.0f) && !ready && !m.ferry)
					return "never assembled";
				if (!ready && !m.ferry)
					return nullptr;
				// across the sea (the Admiralty's ferries, Naval.h): they embark, sail and land, and the
				// mission goes out from the shore where they landed, with those that landed
				{
					const Vector3 dest = target ? target->position : Vector3(m.tx, 0, m.tz);
					if (m.ferry || (!units.empty() && Naval::Overseas(me, units.front(), dest))) {
						if (!m.ferry) {
							m.ferry = Naval::SendFerry(me, units, target, dest, Naval::Ferry::MINISTRY, m.id);
							if (!m.ferry)
								return now - m.since > 420.0f ? "no ship" : nullptr;
							// more than one cog's load (40 weight): the rest on the other free cogs (one load went,
							// and the rest were sent home)
							auto aboardAny = [&](uint32_t id) {
								for (uint32_t fid : std::vector<uint32_t>{ m.ferry })
									if (const Naval::Ferry* f = Naval::FindFerry(me, fid); f && std::find(f->passengers.begin(), f->passengers.end(), id) != f->passengers.end())
										return true;
								for (uint32_t fid : m.moreFerries)
									if (const Naval::Ferry* f = Naval::FindFerry(me, fid); f && std::find(f->passengers.begin(), f->passengers.end(), id) != f->passengers.end())
										return true;
								return false;
							};
							for (int more = 0; more < 4; more++) {
								std::vector<ServerGameObject*> rest;
								for (ServerGameObject* u : units)
									if (!aboardAny(u->id))
										rest.push_back(u);
								if (rest.empty())
									break;
								const uint32_t id = Naval::SendFerry(me, rest, target, dest, Naval::Ferry::MINISTRY, m.id);
								if (!id)
									break;
								m.moreFerries.push_back(id);
							}
							g.log(GENERALS, "mission %u (%s) embarks on %zu ferries (the first %u): %zu units for (%.0f, %.0f) across the sea", m.id, Mission::KindName(m.kind),
								1 + m.moreFerries.size(), m.ferry, units.size(), dest.x, dest.z);
							g.board.report("naval.missionsAtSea", g.board.get("naval.missionsAtSea") + 1);
						}
						// its ferries: the first to land takes the mission ashore; those at sea still land after it
						std::vector<const Naval::Ferry*> fs;
						if (const Naval::Ferry* f = Naval::FindFerry(me, m.ferry))
							fs.push_back(f);
						for (uint32_t fid : m.moreFerries)
							if (const Naval::Ferry* f = Naval::FindFerry(me, fid))
								fs.push_back(f);
						const Naval::Ferry* first = nullptr;
						for (const Naval::Ferry* f : fs)
							if (f->landed > 0 && !first)
								first = f;
						if (first && !m.landed) {
							// the mission is those on its ferries (the rest went home)
							m.landed = true;
							std::vector<uint32_t> kept;
							int landed = 0;
							for (uint32_t id : m.units) {
								bool on = false;
								for (const Naval::Ferry* f : fs)
									on |= std::find(f->passengers.begin(), f->passengers.end(), id) != f->passengers.end();
								if (on)
									kept.push_back(id);
								else
									me->aiController.ministryUnits.erase(id);
							}
							for (const Naval::Ferry* f : fs)
								landed += f->landed;
							m.units = kept;
							units = g.alive(m);
							// (those still aboard are disabled: the attack goes with those ashore)
							units.erase(std::remove_if(units.begin(), units.end(), [](ServerGameObject* u) { return !u->isInteractable(); }), units.end());
							g.log(GENERALS, "mission %u landed %d at (%.0f, %.0f), %zu ferries", m.id, landed, first->landing.x, first->landing.z, fs.size());
						}
						if (!m.landed) {
							if (fs.empty())
								return "lost at sea";
							return nullptr;
						}
						if (units.empty())
							return "lost";
					}
				}
				m.state = Mission::OUT;
				m.stateSince = now;
				m.startUnits = (int)units.size();
				m.kills0 = KillsOf(srv, m);
				g.log(GENERALS, "mission %u army: %s", m.id, Composition(units).c_str());
				const bool attack = m.kind == Mission::PALACE || m.kind == Mission::RAZE || m.kind == Mission::CAMPAIGN;
				if (m.kind == Mission::CAMPAIGN && m.fieldEngines > 0 && target && !m.landed) {
					bool sapper = false;
					for (ServerGameObject* u : units)
						sapper |= u->blueprint->name == "Sapper";
					if (sapper) {
						ServerGameObject* palace = AIUtil::Palace(me);
						const Vector3 from = palace ? palace->position : Centre(units);
						Vector3 dir = target->position - from;
						dir.y = 0;
						const float len = dir.len2xz();
						const float back = std::min(Tune("campDist", 250.0f), len * 0.5f);
						const Vector3 c = len > 1.0f ? target->position - dir * (back / len) : from;
						m.cx = c.x;
						m.cz = c.z;
						m.campUntil = now + Tune("campTime", 240.0f);
						AIUtil::Hold(me, units, c, nullptr);
						g.log(GENERALS, "mission %u out: %zu to a siege camp at (%.0f, %.0f), %.0f m short of %s %u, %d engines to build", m.id, units.size(), c.x, c.z, back,
							target->blueprint->name.c_str(), target->id, m.fieldEngines);
						return nullptr;
					}
				}
				if (attack && target && AIUtil::Launch(me, units, target))
					g.log(GENERALS, "mission %u out: a wave of %zu at %s %u", m.id, units.size(), target->blueprint->name.c_str(), target->id);
				else {
					AIUtil::Hold(me, units, Vector3(m.tx, 0, m.tz), nullptr);
					g.log(GENERALS, "mission %u out: %zu walking to (%.0f, %.0f)", m.id, units.size(), m.tx, m.tz);
				}
				return nullptr;
			}
			if (units.empty())
				return "lost";
			// a watch post (A2): it stands at its place and looks; after 20 minutes another takes over (the
			// unit goes home); it fights only what comes to it
			if (m.kind == Mission::WATCH) {
				if (now - m.stateSince > 1200.0f)
					return "done";
				const Vector3 place(m.tx, 0, m.tz);
				for (ServerGameObject* u : units)
					if (!u->orderConfig.getCurrentOrder() && (u->position - place).sqlen2xz() > 15.0f * 15.0f)
						AIUtil::Hold(me, { u }, place, nullptr);
				return nullptr;
			}
			// the units' abilities, where there is something to use them on
			UseAbilities(g, units, ready);
			// a defence: each fights the nearest enemy at the place; done 6 s after the last has gone
			if (m.kind == Mission::DEFEND) {
				const Vector3 place(m.tx, 0, m.tz);
				const std::vector<ServerGameObject*> enemies = Seen::EnemiesNear(me, place, m.radius + 50.0f, false);
				if (enemies.empty()) {
					if (m.clearSince < 0.0f)
						m.clearSince = now;
					return now - m.clearSince > 6.0f ? "done" : nullptr;
				}
				m.clearSince = -1.0f;
				// (those inside the place and those shooting into it are attacked, and a defender doesn't chase
				// one further: the test's raiders walked home as fast as the Spearmen, who followed them
				// across the map)
				const bool palace = m.radius >= 200.0f;
				std::vector<ServerGameObject*> inside = Seen::EnemiesNear(me, place, m.radius + REACH, false);
				const float ratio = AIUtil::Strength(units, inside) / std::max(1.0f, AIUtil::Strength(inside, units));
				// away from the palace, losing (half lost, outmatched): the rest go home, the peasants with them
				if (!palace && ((m.startUnits > 0 && (int)units.size() * 2 <= m.startUnits && ratio < 0.8f) || (ratio < 0.5f && now - m.since > 10.0f))) {
					std::vector<ServerGameObject*> flee;
					for (ServerGameObject* p : AIUtil::Peasants(me))
						if ((p->position - place).sqlen2xz() < (m.radius + 20.0f) * (m.radius + 20.0f))
							flee.push_back(p);
					AIUtil::SendHome(me, flee);
					return "gave up";
				}
				// outmatched at the palace: they gather at its centre and fight only what comes within 60 m
				// of it (with the palace's own arrows), until the recalled missions are back
				// (and with no clear win, under 1.5 times, only 120 m out: at 1.08 times the defence went 330 m
				// out after archers, and died)
				const bool gather = palace && ratio < 1.0f;
				const float zone = gather ? 60.0f : palace && ratio < 1.5f ? 120.0f : m.radius + REACH;
				if (zone < m.radius + REACH)
					inside = Seen::EnemiesNear(me, place, zone, false);
				if (g.trace && (int)now % 10 == 0) {
					// (the trace: what the defence is doing)
					int idle = 0, fighting = 0, other = 0;
					float dmin = 1e9f;
					for (ServerGameObject* u : units) {
						Order* o = u->orderConfig.getCurrentOrder();
						Task* t = o ? o->getCurrentTask() : nullptr;
						ServerGameObject* tg = t ? t->target.get() : nullptr;
						if (!o) idle++;
						else if (tg && AIUtil::IsSoldier(tg)) fighting++;
						else other++;
					}
					std::string seen;
					for (ServerGameObject* e : enemies) {
						const float d = (e->position - place).len2xz();
						dmin = std::min(dmin, d);
						if (seen.size() < 120)
							seen += e->blueprint->name + "@" + std::to_string((int)d) + " ";
					}
					g.log(GENERALS, "defence %u: %zu units (%d idle, %d fighting, %d other), %zu enemies (%zu inside the zone %.0f), ratio %.2f%s; %s", m.id,
						units.size(), idle, fighting, other, enemies.size(), inside.size(), zone, ratio, gather ? ", gathering" : "", seen.c_str());
				}
				std::vector<ServerGameObject*> back;
				for (ServerGameObject* u : units) {
					Order* o = u->orderConfig.getCurrentOrder();
					Task* t = o ? o->getCurrentTask() : nullptr;
					ServerGameObject* tg = t ? t->target.get() : nullptr;
					const bool tgInside = tg && !tg->deleted && (tg->position - place).sqlen2xz() <= (zone + 20.0f) * (zone + 20.0f);
					if ((u->position - place).sqlen2xz() > (zone + 60.0f) * (zone + 60.0f) && !tgInside) {
						back.push_back(u);
						continue;
					}
					// fighting a soldier in the zone: on with it, unless another is 15 m nearer (one
					// fast rider led a whole defence round the town: the play test, 2026-11-16)
					ServerGameObject* nearer = inside.empty() ? nullptr : AIUtil::NearestReachable(u, inside);
					// (a fighter: Gibbering Hordes and Monks have no soldier class; WKB_FIGHTING_SOLDIERS=1 the old way)
					static const bool soldiersOnly = getenv("WKB_FIGHTING_SOLDIERS") != nullptr;
					if (tg && !tg->deleted && (soldiersOnly ? AIUtil::IsSoldier(tg) : AIUtil::IsFighter(tg)) && tgInside
						&& !(nearer && nearer != tg && (nearer->position - u->position).len2xz() + 15.0f < (tg->position - u->position).len2xz()))
						continue;
					if (inside.empty()) {
						// (gathering: one fighting out beyond the zone comes back to the others)
						if (gather && tg && !tg->deleted && !tgInside && (u->position - place).sqlen2xz() > zone * zone)
							back.push_back(u);
						continue;
					}
					if (nearer)
						AIUtil::Attack({ u }, nearer);
				}
				if (!back.empty())
					AIUtil::Hold(me, back, place, nullptr);
				return nullptr;
			}
			const Vector3 at = Centre(units);
			// (a raze without an engine, none came or it is lost: a hunt where it stands. Not across the sea)
			if (m.kind == Mission::RAZE && RazeByEngines() && !m.landed && !AnyCanRaze(srv.gameSet.get(), units)) {
				g.log(GENERALS, "mission %u has no engine: it hunts the peasants there", m.id);
				m.kind = Mission::RAID;
				m.target = 0;
				target = nullptr;
				m.goal = HUNT_GOAL;
				m.stateSince = now;
				m.kills0 = KillsOf(srv, m);
				g.board.report("war.hunts", g.board.get("war.hunts") + 1);
				for (ServerGameObject* u : units)
					AIUtil::Hold(me, { u }, Vector3(m.tx, 0, m.tz), nullptr);
			}
			const int kills = KillsOf(srv, m) - m.kills0;
			const float losses = m.startUnits > 0 ? 1.0f - (float)units.size() / m.startUnits : 0.0f;
			const bool attacking = m.kind == Mission::PALACE || m.kind == Mission::RAZE || m.kind == Mission::RAID || m.kind == Mission::KILL || m.kind == Mission::CAMPAIGN;
			// giving up: the budget lost and outmatched where it stands
			if (losses > m.maxLoss && m.maxLoss < 1.0f) {
				const std::vector<ServerGameObject*> enemies = Seen::EnemiesNear(me, at, 70.0f, true);
				if (AIUtil::Strength(units, enemies) < 0.5f * AIUtil::Strength(enemies, units))
					return "outmatched";
			}
			// (8 minutes out, 15 while its target is below half its strength: winning, slowly)
			const float left = StructureLeft(srv, target);
			const bool winning = left >= 0.0f && left < 0.5f;
			// (B: a campaign 15 minutes, 20 while winning: 24-29 soldiers left a palace at 70-84 % in 8)
			// (the attack plan's step 2b, off by default: 288 games, no gain; WKB_MINTUNE progressClock=1 on: an attack goes on as long as it gets on,
			// and ends after 3 minutes, a palace's 5, without any. The razes that ended "too long" had 7.8 times
			// the enemy's army, the median. Not counted: the siege camp, and a raid's night, the peasants indoors)
			if (attacking && Tune("progressClock", 0.0f) > 0.0f) {
				const float still = SinceProgress(m, now, m.target, left, (at - Vector3(m.tx, 0, m.tz)).len2xz(), kills);
				if (m.campUntil > 0.0f || (m.kind == Mission::RAID && g.board.get("war.night") > 0.0))
					m.progressAt = now;
				else if (still > (m.kind == Mission::PALACE || m.kind == Mission::CAMPAIGN ? Tune("palaceStill", 300.0f) : Tune("attackStill", 180.0f)))
					return "no progress";
			}
			else if (now - m.stateSince > (m.kind == Mission::CAMPAIGN ? (winning ? 1200.0f : 900.0f) : winning ? 900.0f : 480.0f))
				return "too long";
			// home in danger: the threat there over what guards it, the attacks come back to defend it
			// (not a decoy, nor one at its last building)
			// (B: a campaign only for a threat at home over "campaignRecall" (0.5) of its own strength: with
			// all the army out one enemy scout (power 52) called 27 soldiers home 3 minutes from the Keep)
			if (m.recalled)
				return "recalled";
			if (attacking && g.board.get("war.recall") > 0.0 && !winning && !m.landed) {
				float own = 0.0f;
				for (ServerGameObject* u : units)
					own += AIUtil::UnitPower(u);
				if (m.kind != Mission::CAMPAIGN || g.board.get("war.homeThreat") > Tune("campaignRecall", 0.5f) * own)
					return "recalled";
			}
			// reinforcements once, for an attack that has lost a third and isn't winning
			if (!m.reinforced && attacking && m.kind != Mission::RAID && losses > 0.35f) {
				m.reinforced = true;
				m.want = (int)units.size() + std::max(4, m.startUnits / 2);
				g.log(GENERALS, "mission %u asks for reinforcements: %d more", m.id, m.want - (int)units.size());
			}
			if (m.campUntil > 0.0f && camp(g, me, m, units, target, now))
				return nullptr;
			switch (m.kind) {
			case Mission::SCOUT: {
				// a new look (step 3): to the army's likely place; done there (what it saw is in the picture
				// now) or after 2 minutes, then home
				if (m.goal == 1) {
					if ((at - Vector3(m.tx, 0, m.tz)).len2xz() < 40.0f || now - m.stateSince > 120.0f)
						return "done";
					if (!units.front()->orderConfig.getCurrentOrder())
						AIUtil::Hold(me, units, Vector3(m.tx, 0, m.tz), nullptr);
					return nullptr;
				}
				ServerGameObject* e = srv.findObject(m.enemy);
				const bool palaceKnown = g.board.get("intel." + std::to_string(m.enemy) + ".palace") > 0.0;
				bool buildings = false;
				for (const Sighting* s : g.picture.of(m.enemy))
					buildings |= s->building;
				if (palaceKnown || buildings)
					return "done";
				if ((at - Vector3(m.tx, 0, m.tz)).len2xz() < 40.0f) {
					// nothing at its start: on to another enemy's start, else home
					(void)e;
					return "done";
				}
				if (!units.front()->orderConfig.getCurrentOrder())
					AIUtil::Hold(me, units, Vector3(m.tx, 0, m.tz), nullptr);
				return nullptr;
			}
			case Mission::DECOY:
				if (now - m.stateSince > m.duration)
					return "done";
				// it stands its ground there, fighting what comes
				for (ServerGameObject* u : units)
					if (!u->orderConfig.getCurrentOrder()) {
						std::vector<ServerGameObject*> near = Seen::EnemiesNear(me, u->position, 40.0f, false);
						if (ServerGameObject* n = AIUtil::NearestReachable(u, near))
							AIUtil::Attack({ u }, n);
						else if (target)
							AIUtil::Attack({ u }, target);
					}
				return nullptr;
			case Mission::PALACE: case Mission::CAMPAIGN:
				if (!target)
					return "done";
				break;
			case Mission::RAZE:
				// (a building known that stands no more, and nobody has seen that yet: they go and look, and
				// Intelligence forgets it. One game sent 19 razes in a row at the same one, each over in 3 s)
				if (!target && Tune("goneTargets", 1.0f) > 0.0f && g.picture.sightings.count(m.target)) {
					if ((at - Vector3(m.tx, 0, m.tz)).len2xz() < 20.0f)
						g.picture.sightings.erase(m.target);
					else if (!units.front()->orderConfig.getCurrentOrder())
						AIUtil::Hold(me, units, Vector3(m.tx, 0, m.tz), nullptr);
					return nullptr;
				}
				if (!target) {
					m.progress++;
					if (m.progress >= m.goal) {
						// winning: no one defends there and few lost: three more (the stage-1 games: a
						// mission that came home after three buildings left the war layer's waves to do
						// four times the damage)
						if (losses < 0.3f && Seen::EnemiesNear(me, at, 100.0f, true).empty() && m.goal < 30) {
							m.goal += 3;
							g.log(GENERALS, "mission %u is winning: %d more buildings", m.id, 3);
						}
						else
							return "done";
					}
					// on to the next building near where the last one stood
					std::vector<ServerGameObject*> next = Seen::EnemyBuildingsNear(me, Vector3(m.tx, 0, m.tz), 150.0f);
					if (next.empty())
						return "done";
					target = next.front();
					m.target = target->id;
					m.tx = target->position.x;
					m.tz = target->position.z;
					AIUtil::Attack(units, target);
					g.log(GENERALS, "mission %u: on to %s %u (%d of %d razed)", m.id, target->blueprint->name.c_str(), target->id, m.progress, m.goal);
				}
				break;
			case Mission::RAID: case Mission::KILL: {
				if (kills >= m.goal)
					return "done";
				// three minutes out without a kill: home (archers chasing peasants fought them in melee,
				// and the enemy's monks healed them: 222 blows on one peasant in 200 s, 8 minutes for none)
				// (and the walk there: 600 m on Heavy Forest took most of the three minutes)
				float walk = 0.0f;
				if (RazeByEngines())
					if (ServerGameObject* palace = AIUtil::Palace(me))
						walk = (palace->position - Vector3(m.tx, 0, m.tz)).len2xz() / 2.5f;
				if (kills == 0 && now - m.stateSince > 180.0f + walk)
					return "no kill";
				std::vector<ServerGameObject*> prey = m.kind == Mission::RAID ? Seen::EnemyPeasantsNear(me, at, 120.0f) : Seen::EnemiesNear(me, at, 120.0f, false);
				if (g.trace && (int)now % 30 == 0) {
					int idle = 0;
					float spread = 0.0f;
					std::string doing;
					for (ServerGameObject* u : units) {
						Order* o = u->orderConfig.getCurrentOrder();
						Task* t = o ? o->getCurrentTask() : nullptr;
						ServerGameObject* tg = t ? t->target.get() : nullptr;
						idle += !o;
						spread = std::max(spread, (u->position - at).len2xz());
						if (doing.size() < 400)
							doing += " " + std::to_string(u->id) + "(k" + std::to_string(u->kills) + ")" + u->blueprint->name + (u->getParent() && u->getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION ? "[f]" : "") + ":"
								+ (o ? srv.gameSet->orders.getString(o->blueprint->bpid) : std::string("-")) + (tg ? "->" + tg->blueprint->name + "@" + std::to_string((int)(tg->position - u->position).len2xz()) + "#" + std::to_string(tg->id) + " hp "
									+ std::to_string((int)tg->getItem(srv.gameSet->items.names.getIndex("Hit Points"))) : "");
					}
					g.log(GENERALS, "mission %u (%s): %zu at (%.0f, %.0f), %.0f m from (%.0f, %.0f), spread %.0f m, %d idle, %zu prey, %d kills;%s", m.id, Mission::KindName(m.kind),
						units.size(), at.x, at.z, (at - Vector3(m.tx, 0, m.tz)).len2xz(), m.tx, m.tz, spread, idle, prey.size(), kills, doing.c_str());
				}
				if (prey.empty()) {
					if ((at - Vector3(m.tx, 0, m.tz)).len2xz() < 30.0f && now - m.stateSince > 30.0f) {
						// none here: the nearest peasants Intelligence knows of that player, else home
						const Sighting* best = nullptr;
						float bd = 0.0f;
						for (const Sighting* s : g.picture.of(m.enemy))
							if ((m.kind == Mission::RAID ? s->peasant : s->fighter)) {
								const float d = dm::hypot(s->x - at.x, s->z - at.z);
								if (d > 40.0f && (!best || d < bd)) { best = s; bd = d; }
							}
						if (!best)
							return "done";
						m.tx = best->x;
						m.tz = best->z;
						AIUtil::Hold(me, units, Vector3(m.tx, 0, m.tz), nullptr);
					}
					else if (!units.front()->orderConfig.getCurrentOrder())
						AIUtil::Hold(me, units, Vector3(m.tx, 0, m.tz), nullptr);
					return nullptr;
				}
				// Improvement 4 (WKB_MINOFF 134217728 off): the enemy's monks first, then the prey. A monk heals
				// what the raid wounds (a traced raid: 222 blows on one peasant in 200 s), and runs into its
				// Monastery when a soldier is within 50 m, so the raiders take the nearest within 90 m while
				// one is out. The archers keep their distance: with an enemy soldier within 12 m they step 20 m
				// away from it before they shoot again (raids of archers chasing peasants ended in melee).
				if (!(MinOff() & 134217728)) {
					std::vector<ServerGameObject*> monks;
					NNSearch search;
					search.start(&srv, at, 90.0f);
					while (ServerGameObject* o = (ServerGameObject*)search.next())
						if (!o->deleted && o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && o->blueprint->name.find("Monk") != std::string::npos
							&& o->blueprint->name.find("Knight") == std::string::npos && AIUtil::IsEnemy(me, o) && Seen::Knows(me, o) && o->isInteractable() && (o->position - at).sqlen2xz() <= 90.0f * 90.0f)
							monks.push_back(o);
					std::sort(monks.begin(), monks.end(), [&](ServerGameObject* a, ServerGameObject* b) {
						const float da = (a->position - at).sqlen2xz(), db = (b->position - at).sqlen2xz();
						return da != db ? da < db : a->id < b->id; });
					for (ServerGameObject* u : units) {
						Order* o = u->orderConfig.getCurrentOrder();
						Task* t = o ? o->getCurrentTask() : nullptr;
						ServerGameObject* cur = t ? t->target.get() : nullptr;
						if (AIUtil::ClassOf(u) == 2) {
							const std::vector<ServerGameObject*> close = Seen::EnemiesNear(me, u->position, 12.0f, false);
							if (!close.empty()) {
								Vector3 away = u->position - close.front()->position;
								away.y = 0.0f;
								const float l = away.len2xz();
								away = l > 0.5f ? away * (20.0f / l) : Vector3(20.0f, 0, 0);
								AIController::moveUnitsTo({ u }, me, Vector3(u->position.x + away.x, 0, u->position.z + away.z));
								g.board.report("war.raidSteps", g.board.get("war.raidSteps") + 1);
								continue;
							}
						}
						if (!monks.empty() && !(cur && cur->blueprint->name.find("Monk") != std::string::npos && cur->blueprint->name.find("Knight") == std::string::npos)) {
							if (ServerGameObject* monk = AIUtil::NearestReachable(u, monks)) {
								AIUtil::Attack({ u }, monk);
								g.board.report("war.raidMonks", g.board.get("war.raidMonks") + 1);
								continue;
							}
						}
						// (a hunt stays among the enemy's: its melee soldiers meet the soldiers who come at them)
						if (m.goal >= HUNT_GOAL && RazeByEngines() && AIUtil::ClassOf(u) != 2 && !(cur && AIUtil::IsFighter(cur)))
							if (ServerGameObject* foe = AIUtil::NearestReachable(u, Seen::EnemiesNear(me, u->position, 20.0f, false))) {
								AIUtil::Attack({ u }, foe);
								continue;
							}
						if (!o)
							if (ServerGameObject* best = AIUtil::NearestReachable(u, prey))
								AIUtil::Attack({ u }, best);
					}
					return nullptr;
				}
				// each idle raider takes the nearest
				for (ServerGameObject* u : units)
					if (!u->orderConfig.getCurrentOrder()) {
						if (ServerGameObject* best = AIUtil::NearestReachable(u, prey))
							AIUtil::Attack({ u }, best);
					}
				return nullptr;
			}
			default:
				break;
			}
			// Improvement 2 (WKB_MINOFF 33554432 off; with the specialists only): the supports keep 18 m
			// behind the fighters, on the home side, and step back from a soldier within 12 m (they had
			// Attack with the rest, and a priest with 80 hit points walked into the front); their powers
			// still go from there (Bless reaches 50 m). The engines shoot the towers, gatehouses and forts
			// within 90 m first, then the target, and never soldiers (rams and mangonels took the nearest
			// enemy within 40 m, a soldier, as every idle unit).
			std::set<uint32_t> placed;
			if (target && !(MinOff() & 33554432) && !(MinOff() & 524288)) {
				const GameSet* gs = srv.gameSet.get();
				std::vector<ServerGameObject*> fighters, supports, engines;
				for (ServerGameObject* u : units) {
					const int role = UnitRole(gs, u->blueprint);
					if (role == ROLE_SUPPORT)
						supports.push_back(u);
					else if (role == ROLE_ENGINE || IsSiegeName(u->blueprint->name))
						engines.push_back(u);
					else if (role != ROLE_SABOTEUR)
						fighters.push_back(u);
				}
				auto orderName = [&](ServerGameObject* u) -> std::string {
					Order* o = u->orderConfig.getCurrentOrder();
					return o ? gs->orders.getString(o->blueprint->bpid) : std::string();
				};
				if (!supports.empty() && !fighters.empty()) {
					ServerGameObject* palace = AIUtil::Palace(me);
					const Vector3 c = Centre(fighters);
					Vector3 back = palace ? palace->position - c : Vector3(0, 0, 0);
					back.y = 0.0f;
					const float bl = back.len2xz();
					const Vector3 dir = bl > 1.0f ? back * (1.0f / bl) : Vector3(0, 0, 0);
					for (ServerGameObject* s : supports) {
						placed.insert(s->id);
						const std::string on = orderName(s);
						const bool free = on.empty() || on.rfind("Attack", 0) == 0 || on == "Move";
						if (!free)
							continue; // (casting, or the scripts' own order)
						const bool threatened = !Seen::EnemiesNear(me, s->position, 12.0f, false).empty();
						const Vector3 spot = c + dir * (threatened ? 35.0f : 18.0f);
						if ((s->position - spot).sqlen2xz() > 12.0f * 12.0f && (on != "Move" || threatened))
							AIController::moveUnitsTo({ s }, me, Vector3(spot.x, 0, spot.z));
					}
				}
				for (ServerGameObject* e : engines) {
					placed.insert(e->id);
					Order* o = e->orderConfig.getCurrentOrder();
					Task* t = o ? o->getCurrentTask() : nullptr;
					ServerGameObject* cur = t ? t->target.get() : nullptr;
					auto defence = [](ServerGameObject* b) {
						const std::string& n = b->blueprint->name;
						return n.find("Tower") != std::string::npos || n.find("Gatehouse") != std::string::npos || n.find("Fort") != std::string::npos;
					};
					if (cur && !cur->deleted && cur->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && defence(cur))
						continue; // (on a tower already)
					ServerGameObject* pick = nullptr;
					for (ServerGameObject* b : Seen::EnemyBuildingsNear(me, e->position, 90.0f))
						if (defence(b) && AIUtil::CanReach(e, b)) { pick = b; break; }
					if (!pick && o && !(cur && AIUtil::IsSoldier(cur)))
						continue; // (busy with the target or a building)
					if (!pick)
						pick = target;
					AIUtil::Attack({ e }, pick);
					if (pick != target)
						g.board.report("war.engineAims", g.board.get("war.engineAims") + 1);
				}
			}
			// (the soldiers of an attack with engines: the peasants near before the walls, which they hardly scratch;
			// those hacking at a building already too)
			if (target && Tune("razePrey", 0.0f) > 0.0f) {
				const std::vector<ServerGameObject*> prey = Seen::EnemyPeasantsNear(me, at, 100.0f);
				if (!prey.empty())
					for (ServerGameObject* u : units) {
						if (placed.count(u->id) || CanRaze(srv.gameSet.get(), u))
							continue;
						Order* o = u->orderConfig.getCurrentOrder();
						Task* t = o ? o->getCurrentTask() : nullptr;
						ServerGameObject* cur = t ? t->target.get() : nullptr;
						if (o && !(cur && cur->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && (cur->position - u->position).sqlen2xz() < 60.0f * 60.0f))
							continue; // (on the way, or fighting someone)
						if (!Seen::EnemiesNear(me, u->position, 40.0f, false).empty())
							continue; // (soldiers first, below)
						ServerGameObject* p = AIUtil::NearestReachable(u, prey);
						if (p && (p->position - u->position).sqlen2xz() < 80.0f * 80.0f)
							AIUtil::Attack({ u }, p);
					}
			}
			// attacking a building: idle units fight what is near, else the target
			if (target)
				for (ServerGameObject* u : units)
					if (!placed.count(u->id) && !u->orderConfig.getCurrentOrder()) {
						std::vector<ServerGameObject*> near = Seen::EnemiesNear(me, u->position, 40.0f, false);
						ServerGameObject* n = AIUtil::NearestReachable(u, near);
						AIUtil::Attack({ u }, n ? n : target);
					}
			return nullptr;
		}
	};
}

namespace {
	// ---- The Admiralty (the navy; Naval.h) ----
	// Reads the naval layer's map (the sea between this player and its enemies), sets how many cogs
	// and war boats the layer keeps (by the General's aggression), and leaves the ferrying to the
	// Generals: the layer sends no army of its own for a ministry player (State::manual). Reports
	// naval.* for the others (and the tests).
	struct Admiralty : Department {
		uint8_t id() const override { return ADMIRALTY; }
		float period() const override { return 5.0f; }
		// A Kingmaker rush (Kingmaker Tactical Commissions.cpp) holds the peasants at their count ("War
		// Peasants Needed") and builds nothing more until the rush army spawns and marches (Attack
		// Scheduler.cpp, "Spawn The Attacking Army From The Defensive Army"). With every enemy across
		// the sea it never marches: on 3 Isles a ministry player sat at 4 peasants and 46 food for 45
		// minutes and died out. The Admiralty ends such a rush the way the scheduler does when the army
		// spawns (the items back to 0 and "Setup My Building Commission"); the soldiers stay home.
		void EndStrandedRush(Government& g, ServerGameObject* me) {
			const GameSet* gs = g.server.gameSet.get();
			const int rushing = gs->items.names.getIndex("I Am Rushing");
			const int warMode = gs->items.names.getIndex("War Mode");
			// The scheduler's War Mode (Attack Scheduler\Main Scheduler.cpp, "I Should Shift Into War
			// Mode") holds the peasants too: "War Peasants Needed" is set to the count at the switch, and
			// the economic commission wants that many ("Total Peasants Needed", Kingmaker Economics.cpp:
			// else 0.4 x the population limit) until the army spawns or it shifts back. With every enemy
			// across the sea the ministry's War sends the attacks and that army never marches: on 3 Isles
			// Belisar's ministry at position 0 sat at 40 peasants for the last 24 minutes with 400-500
			// food unspent (WKB_MINOFF 1048576 off). War Mode itself stays (its army, its farms).
			if (warMode >= 0 && me->getItem(warMode) > 0.0f && !(MinOff() & 1048576))
				if (const int held = gs->items.names.getIndex("War Peasants Needed"); held >= 0 && me->getItem(held) > 0.0f) {
					g.log(ADMIRALTY, "War Mode held the peasants at %.0f (every enemy is across the sea): released", me->getItem(held));
					me->setItem(held, 0.0f);
				}
			if (rushing < 0 || warMode < 0 || me->getItem(rushing) <= 0.0f || me->getItem(warMode) <= 0.0f)
				return;
			for (const char* name : { "War Mode", "War Peasants Needed", "War Farms Needed", "The Army Type I Was Trying To Spawn", "I Am Rushing", "War Override" })
				if (const int i = gs->items.names.getIndex(name); i >= 0)
					me->setItem(i, 0.0f);
			if (const int seq = gs->actionSequences.names.getIndex("Setup My Building Commission"); seq >= 0) {
				SrvScriptContext ctx(&g.server, me);
				auto _ = ctx.change(ctx.sequenceExecutor, me);
				gs->actionSequences[seq].run(&ctx);
			}
			g.log(ADMIRALTY, "the rush can't march (every enemy is across the sea): ended, the building commission set up again");
		}
		void think(Government& g) override {
			ServerGameObject* me = g.player();
			if (!me || !g.server.aiNaval)
				return;
			if (!g.personality.read)
				ReadPersonality(g);
			Naval::State& st = me->aiController.naval;
			st.manual = true;
			st.huntDocks = true;
			const float ag = g.personality.aggression;
			if (st.need == Naval::NEED_ONLY) {
				// (an attack of 15 % of the population limit or more is more than one cog's 40 weight:
				// two cogs, three for an aggressive General, so a mission crosses in one go)
				st.wantTransports = 2 + (ag > 0.6f ? 1 : 0);
				st.wantWarships = 2 + (int)std::lround(ag * 2.0f);
				// the wood the scripts don't spend into the fleet (on 3 Isles the ministries sat on 8,500
				// wood): a war boat more for every 800 over 1,000, up to 8; the sea is the way in, and the
				// war boats sink the enemy's cogs before they land and shoot what stands on its coast
				const double wood = g.board.get("economy.wood");
				if (wood > 1000.0)
					st.wantWarships = std::min(8, st.wantWarships + (int)((wood - 1000.0) / 800.0));
				EndStrandedRush(g, me);
			}
			else if (st.need == Naval::NEED_SHORTER) {
				st.wantTransports = 1;
				st.wantWarships = 1 + (ag > 0.6f ? 1 : 0);
			}
			else {
				st.wantTransports = st.wantWarships = 0;
			}
			if (st.need <= Naval::NEED_NONE && st.ferries.empty())
				return;
			int transports = 0, warships = 0;
			for (ServerGameObject* s : Naval::Ships(me))
				(Naval::IsTransport(s) ? transports : warships)++;
			g.board.report("naval.need", (double)st.need);
			g.board.report("naval.transports", transports);
			g.board.report("naval.warships", warships);
			g.board.report("naval.ferriesSent", st.ferriesSent);
			g.board.report("naval.unitsLanded", st.unitsLanded);
			g.board.report("naval.docksLaid", st.docksLaid);
		}
	};
}
std::unique_ptr<Department> MakeAdmiralty() { return std::make_unique<Admiralty>(); }

void SetWeightsFromCharacter(Government& g)
{
	if (!g.personality.read)
		ReadPersonality(g);
	const Personality& c = g.personality;
	Blackboard& b = g.board;
	b.weights[WAR] = 0.5f + c.aggression;
	b.weights[GENERALS] = b.weights[WAR];
	b.weights[ECONOMY] = 1.5f - c.aggression;
	b.budgets["war.income"] = 0.25f + 0.45f * c.aggression;
}

uint32_t GiveMission(Government& g, Mission& m, const char* why)
{
	m.id = g.nextMission++;
	m.since = m.stateSince = g.now();
	g.log(STRATEGIST, "mission %u: %s %u of player %u at (%.0f, %.0f), %d units, goal %d: %s", m.id, Mission::KindName(m.kind), m.target, m.enemy,
		m.tx, m.tz, m.want, m.goal, why);
	g.board.report("missions.given", g.board.get("missions.given") + 1);
	const std::string kg = std::string("missions.") + Mission::KindName(m.kind) + ".given";
	g.board.report(kg, g.board.get(kg) + 1);
	g.missions.push_back(m);
	return m.id;
}

std::unique_ptr<Department> MakeStrategist() { return std::make_unique<Strategist>(); }
std::unique_ptr<Department> MakeWar() { return std::make_unique<War>(); }
std::unique_ptr<Department> MakeGenerals() { return std::make_unique<Generals>(); }

}
