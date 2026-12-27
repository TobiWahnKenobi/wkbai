// wkbai - the ministry AI's posture (the RE repo's docs/engine/ministry-ai-posture.md): grow, hold,
// strike or siege, from our army's power against what is known of the enemy's
//
// - The estimate of an enemy's army (E): every fighter seen in the last 10 minutes and not known to be
//   dead (Picture::known, by id), and half an average fighter for each known training building and minute
//   since the last of them was seen. Only what Intelligence saw: nothing here reads the enemy's objects.
// - The posture: NextPosture, a state machine without the world, so that it can be tested alone.
// - Step 1 of the note: worked out, saved and traced; no department reads it yet.

#include "MinistryDepartments.h"
#include "AIUtil.h"
#include "server.h"
#include "gameset/gameset.h"
#include <algorithm>
#include <cmath>

namespace Ministry {

const char* PostureName(int p)
{
	static const char* const names[] = { "grow", "hold", "strike", "siege" };
	return p >= 0 && p < 4 ? names[p] : "?";
}

ArmyEstimate EstimateArmy(const Picture& pic, uint32_t player, float now, float populationLimit)
{
	ArmyEstimate e;
	float last = -1.0f, palace = -1.0f;
	for (const auto& [id, k] : pic.known) {
		if (k.player != player || k.peasant || now - k.seen > Tune("armyMemory", 600.0f))
			continue;
		e.fighters++;
		e.power += k.power;
		last = std::max(last, k.seen);
	}
	for (const auto& [id, s] : pic.sightings) {
		if (s.player != player)
			continue;
		e.age = e.age < 0.0f ? now - s.seen : std::min(e.age, now - s.seen);
		if (s.palace)
			palace = std::max(palace, s.seen);
		if (s.building && s.type.find("Foundation") == std::string::npos
			&& (s.type.find("Barracks") != std::string::npos || s.type.find("Stables") != std::string::npos))
			e.trainers++;
	}
	if (e.fighters == 0) {
		// (their palace seen in the last 10 minutes and no soldier: an army of next to none, not an unknown
		// one. In 72 games the enemy truly had no soldiers in 75 % of the minutes without a known army, and
		// in 297 minutes our army could have gone; one Militia's power, about 50, and as many again for each
		// it may have trained since that look. WKB_MINTUNE noArmy=0 off)
		const float soldier = Tune("noArmy", 50.0f);
		if (palace >= 0.0f && now - palace <= Tune("armyMemory", 600.0f) && soldier > 0.0f) {
			e.age = now - palace;
			e.power = soldier * (1.0f + std::min(Tune("armyGrowth", 0.5f) * (float)e.trainers * e.age / 60.0f, std::max(0.0f, populationLimit)));
		}
		return e;
	}
	// (at most 10 minutes of growth, and not past the population limit: an enemy never seen again
	// doesn't hold us down for ever)
	const float minutes = std::min(now - last, 600.0f) / 60.0f;
	const float grown = std::min(Tune("armyGrowth", 0.5f) * (float)e.trainers * minutes, std::max(0.0f, populationLimit - (float)e.fighters));
	e.power += grown * e.power / (float)e.fighters;
	return e;
}

// how long a condition has held: 0 when it begins, -1 while it doesn't hold
static float Held(bool on, float now, float& since)
{
	if (!on) {
		since = -1.0f;
		return -1.0f;
	}
	if (since < 0.0f)
		since = now;
	return now - since;
}

const char* NextPosture(PostureState& s, const PostureInput& in)
{
	const float enter = Tune("strikeEnter", 1.8f) - 0.5f * in.aggression;
	const bool out = s.posture == STRIKE || s.posture == SIEGE;
	auto to = [&](int p, const char* why) {
		s.posture = (uint8_t)p;
		s.since = in.now;
		s.changes++;
		s.clear = s.weak = s.strong = -1.0f;
		return why;
	};
	// (the time a strike would have been right goes on through every posture but the attacks')
	const bool ratio = in.known && in.ratio >= enter && in.fighters >= (int)Tune("strikeFighters", 10.0f);
	if (Held(ratio && !out, in.now, s.ready) == 0.0f)
		s.lost = in.lookoutsLost;
	const float ready = s.ready < 0.0f ? -1.0f : in.now - s.ready;

	const bool weaker = in.known && in.ratio < Tune("holdRatio", 0.7f);
	const bool danger = out ? in.homeLost : in.danger;
	if (danger || weaker) {
		s.clear = -1.0f;
		return s.posture == HOLD ? nullptr : to(HOLD, danger ? "a threat at home" : "the enemy's army is stronger");
	}
	switch (s.posture) {
	case HOLD:
		return Held(true, in.now, s.clear) >= 30.0f ? to(GROW, "the threat is over") : nullptr;
	case GROW:
		if (ready < 20.0f)
			return nullptr;
		if (in.age >= 0.0f && in.age <= Tune("strikeAge", 120.0f))
			return to(STRIKE, "our army is stronger");
		// (no look comes back: two lookouts lost, or 5 minutes; the force is its own reconnaissance)
		if (in.lookoutsLost - s.lost >= 2 || ready >= 300.0f)
			return to(STRIKE, "our army is stronger, by an old look");
		return nullptr;
	case STRIKE: {
		if (in.now - s.since >= 120.0f && Held(in.known && in.ratio < 1.0f, in.now, s.weak) >= 20.0f)
			return to(GROW, "no longer stronger");
		const bool triple = in.known && in.ratio >= Tune("siegeEnter", 3.0f) && in.fighters >= 20;
		if (Held(triple, in.now, s.strong) >= 60.0f)
			return to(SIEGE, "three times their army");
		return in.broken ? to(SIEGE, "their economy is broken") : nullptr;
	}
	default:
		return in.now - s.since >= 300.0f && Held(in.known && in.ratio < 1.5f, in.now, s.weak) >= 30.0f ? to(STRIKE, "the lead has shrunk") : nullptr;
	}
}

void ThinkPosture(Government& g)
{
	if (Tune("posture", 1.0f) <= 0.0f)
		return;
	ServerGameObject* me = g.player();
	if (!me)
		return;
	const Picture& pic = g.picture;
	Blackboard& b = g.board;
	PostureInput in;
	in.now = g.now();
	in.aggression = g.personality.aggression;

	// ours: every living fighter, and those that could defend the home soon (within "helpWithin" of the
	// palace, about 90 s of walking), with the towers there
	ServerGameObject* palace = AIUtil::Palace(me);
	const float within = Tune("helpWithin", 350.0f);
	float ours = 0.0f, soon = 0.0f;
	std::vector<ServerGameObject*> todo{ me };
	while (!todo.empty()) {
		ServerGameObject* o = todo.back();
		todo.pop_back();
		for (const auto& [type, children] : o->children)
			for (CommonGameObject* c : children) {
				auto* u = (ServerGameObject*)c;
				if (u->deleted || (u->flags & ServerGameObject::fTerminated))
					continue;
				todo.push_back(u);
				const bool building = u->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING;
				if (!building && !AIUtil::IsFighter(u))
					continue;
				const float p = AIUtil::UnitPower(u);
				if (p <= 0.0f)
					continue;
				if (!building) {
					in.fighters++;
					ours += p;
				}
				const float r = building ? 250.0f : within;
				if (palace && (u->position - palace->position).sqlen2xz() < r * r)
					soon += p;
			}
	}

	// theirs: the weakest known enemy is the one to strike; the others count half (they may join)
	const int limitItem = g.server.gameSet->items.names.getIndex("Total Population Count");
	const float limit = limitItem >= 0 ? me->getItem(limitItem) : 200.0f;
	std::map<uint32_t, ArmyEstimate> enemies;
	for (const auto& [id, k] : pic.known)
		if (!k.peasant && !enemies.count(k.player))
			enemies[k.player] = EstimateArmy(pic, k.player, in.now, limit);
	for (const auto& [id, s] : pic.sightings)
		if (s.palace && !enemies.count(s.player))
			enemies[s.player] = EstimateArmy(pic, s.player, in.now, limit);
	uint32_t target = 0;
	float all = 0.0f;
	for (const auto& [id, e] : enemies) {
		if (e.power <= 0.0f)
			continue;
		all += e.power;
		if (!target || e.power < enemies[target].power)
			target = id;
	}
	float theirs = 0.0f;
	if (target) {
		const ArmyEstimate& e = enemies[target];
		theirs = e.power + 0.5f * (all - e.power);
		in.known = theirs > 0.0f;
		in.ratio = in.known ? ours / theirs : 0.0f;
		in.age = e.age;
	}
	// the economy of the one to strike, by what was seen of it in the last 20 minutes (a day; at night
	// one look at any town finds nobody)
	if (target) {
		int peasants = 0, villages = 0, buildings = 0;
		for (const auto& [id, k] : pic.known)
			peasants += k.player == target && k.peasant;
		for (const auto& [id, s] : pic.sightings)
			if (s.player == target && s.building) {
				buildings++;
				villages += s.type.rfind("Village", 0) == 0 && s.type.find("Foundation") == std::string::npos;
			}
		in.broken = buildings >= 5 && villages == 0 && peasants <= 10 && in.age >= 0.0f && in.age <= 180.0f;
	}
	const double approach = b.get("intel.approach");
	in.danger = b.get("war.recall") > 0.0 || b.get("war.recallPart") > 0.0 || approach >= 5.0 || b.get("intel.landed") >= 3.0;
	const float threat = (float)std::max({ b.get("intel.threat.home"), b.get("intel.approachPower"), b.get("intel.landed") >= 3.0 ? b.get("intel.landedPower") : 0.0 });
	in.homeLost = threat > 0.8f * soon + 50.0f;
	in.lookoutsLost = (int)(b.get("missions.scout.why.lost") + b.get("missions.watch.why.lost"));

	const int before = g.posture.posture;
	const float held = in.now - g.posture.since;
	if (const char* why = NextPosture(g.posture, in))
		g.log(STRATEGIST, "posture: %s to %s after %.0f s, %s (ours %.0f, theirs %.0f by a look %.0f s old, threat at home %.0f against %.0f)", PostureName(before),
			PostureName(g.posture.posture), held, why, ours, theirs, in.age, threat, soon);
	// (for the census: test.cpp; not "intel....power", which War's guard adds up)
	b.report("posture.ours", ours);
	b.report("posture.theirs", theirs);
	b.report("posture.ratio", in.known ? in.ratio : -1.0);
	b.report("posture.age", in.age);
	b.report("posture.target", target);
	b.report("posture.enter", Tune("strikeEnter", 1.8f) - 0.5f * in.aggression);
}

}
