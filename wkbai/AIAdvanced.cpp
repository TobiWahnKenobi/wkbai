// wkbai - the advanced AI: what units are worth in a fight, defence of every settlement from the
// start, and attacks chosen by strength (the aggressive AI's operations; not in WKB.exe)
//
// The Kingmaker scripts plan the economy and the armies' types; the aggressive AI (AIController)
// sends attack waves of a fixed size at the nearest palace. The advanced AI ("aiAdvanced") adds:
// - Unit power from each unit's own items (its damage, hit points, armour, range: what the game
//   set's equations made of it), and a force's strength by Lanchester's square law (the sum of
//   the units' power, squared), weighed by how each unit's class fares against the other side's
//   (spears against horse, archers against foot, horse against archers).
// - Defence of every settlement and of the peasants out working, from the start: enemy soldiers
//   near one are met by enough of the defensive army's soldiers to outmatch them (1.5 times their
//   strength), the nearest first; peasants with no help coming walk home. The scripts' own
//   defence of the palace (250 m) is left to them.
// - Attacks chosen by strength: a wave goes when it outmatches what guards its target (1.4
//   times); the target is the enemy settlement worth most for what guards it (a village with few
//   soldiers before a walled palace), nearer ones first; a wave that is losing (under half the
//   strength around it) comes home instead of dying, and one whose target fell goes on to the
//   next building there.
#include "AIController.h"
#include "util/ScriptProfile.h"
#include "AIUtil.h"
#include "MinistryDepartments.h"
#include "server.h"
#include "gameset/ScriptContext.h"
#include "gameset/gameset.h"
#include "gameset/finder.h"
#include "Order.h"
#include "NNSearch.h"
#include "tags.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <set>
#include <sol/sol.hpp>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <fstream>
#include "file.h"
#include "util/SimRandom.h"
#include "util/DetMath.h"
#include "util/StriCompare.h"
#include "util/NetJson.h"

namespace {
	struct Items {
		const GameSet* of = nullptr;
		int hp = -1, hpCap = -1, h2h = -1, missile = -1, range = -1, armour = -1, military = -1, peasant = -1, village = -1, defensiveMode = -1, boat = -1;
		int enemyStatus = -1, attackOrder = -1, moveHome = -1;
		void update(const GameSet* gs) {
			if (of == gs)
				return;
			of = gs;
			hp = gs->items.names.getIndex("Hit Points");
			hpCap = gs->items.names.getIndex("Hit Point Capacity");
			h2h = gs->items.names.getIndex("H2H Damage");
			missile = gs->items.names.getIndex("Missile Damage");
			range = gs->items.names.getIndex("Maximum Missile Range");
			armour = gs->items.names.getIndex("Front Armour");
			military = gs->items.names.getIndex("I'm A Military Unit");
			peasant = gs->items.names.getIndex("I Am A Peasant");
			village = gs->items.names.getIndex("I Am A Village");
			defensiveMode = gs->items.names.getIndex("Defensive Mode");
			boat = gs->items.names.getIndex("I am a boat");
			enemyStatus = gs->diplomaticStatuses.names.getIndex("Enemy");
			attackOrder = gs->orders.names.getIndex("Attack");
			moveHome = gs->orderAssignments.names.getIndex("Move to Manor");
		}
	} g_items;

	float Item(const ServerGameObject* o, int item) { return item >= 0 ? o->getItem(item) : 0.0f; }

	// how a class (1 heavy infantry, 2 light infantry: archers, 3 heavy cavalry, 4 light cavalry)
	// fares against another, as a factor on its power
	const float CLASS_FACTOR[5][5] = {
		{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.1f, 1.3f, 1.2f }, // heavy infantry: spears and pikes hold horse
		{ 1.0f, 1.2f, 1.0f, 0.7f, 0.8f }, // archers: good against foot, ridden down by horse
		{ 1.0f, 1.0f, 1.4f, 1.0f, 1.1f }, // heavy cavalry: rides down archers
		{ 1.0f, 0.7f, 1.3f, 0.8f, 1.0f }, // light cavalry: harasses archers, loses to spears
	};

	int ClassOf(const ServerGameObject* o)
	{
		const int c = (int)Item(o, g_items.military);
		return c >= 1 && c <= 4 ? c : 0;
	}

	bool IsSoldier(const ServerGameObject* o)
	{
		return o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && ClassOf(o) > 0;
	}

	bool IsPeasant(const ServerGameObject* o)
	{
		return o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && Item(o, g_items.peasant) > 0.0f;
	}

	// a character that fights: a soldier, or an armed one without a class (Monks: a Celestial AI
	// held 72 of them at home, idle, that no wave took), not a peasant, cart, merchant, scout,
	// wagon or priest
	bool IsFighter(const ServerGameObject* o)
	{
		// (not a boat: the navy is the naval layer's, Naval.cpp; no wave takes a ship to fight on land)
		if (Item(o, g_items.boat) > 0.0f)
			return false;
		if (IsSoldier(o))
			return true;
		if (o->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER || IsPeasant(o))
			return false;
		static const char* civilians[] = { "Peasant", "Cart", "Merchant", "Scout", "Wagon", "Priest", "Bishop", "Inquisitor", "Spy" };
		const std::string& n = o->blueprint->name;
		if (std::any_of(std::begin(civilians), std::end(civilians), [&](const char* c) { return n.find(c) != std::string::npos; }))
			return false;
		return Item(o, g_items.h2h) > 0.0f || Item(o, g_items.missile) > 0.0f;
	}

	bool IsEnemy(ServerGameObject* me, ServerGameObject* other)
	{
		ServerGameObject* owner = other->getPlayer();
		if (!owner || owner == me || owner->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER)
			return false;
		return g_items.enemyStatus >= 0 && Server::instance->getDiplomaticStatus(owner, me) == g_items.enemyStatus;
	}

	// a unit's (or a tower's) power: the square root of what it deals and what it takes, its
	// damage per hit (melee, or missiles with their range counting) times its hit points now,
	// armour adding a tenth per point
	float UnitPower(const ServerGameObject* o)
	{
		const float hit = std::max(Item(o, g_items.h2h), Item(o, g_items.missile) * (1.0f + std::min(Item(o, g_items.range), 80.0f) / 80.0f));
		const float hp = std::max(Item(o, g_items.hp), 0.0f);
		if (hit <= 0.0f || hp <= 0.0f)
			return 0.0f;
		return std::sqrt(hit * hp * (1.0f + 0.1f * std::max(Item(o, g_items.armour), 0.0f)));
	}

	// a force's strength against another's, by Lanchester's square law: the units' power (each
	// weighed by how its class fares against the other side's classes), summed, squared
	float Strength(const std::vector<ServerGameObject*>& units, const std::vector<ServerGameObject*>& against)
	{
		float classes[5] = {};
		float total = 0.0f;
		for (ServerGameObject* e : against) {
			const float p = UnitPower(e);
			classes[ClassOf(e)] += p;
			total += p;
		}
		float sum = 0.0f;
		for (ServerGameObject* u : units) {
			const int c = ClassOf(u);
			float factor = 1.0f;
			if (total > 0.0f) {
				factor = 0.0f;
				for (int k = 0; k < 5; k++)
					factor += classes[k] / total * CLASS_FACTOR[c][k];
			}
			sum += UnitPower(u) * factor;
		}
		return sum * sum;
	}

	// the enemy soldiers and towers (buildings that shoot) near a place
	std::vector<ServerGameObject*> EnemiesNear(ServerGameObject* me, const Vector3& centre, float radius, bool towers)
	{
		std::vector<ServerGameObject*> found;
		NNSearch search;
		search.start(Server::instance, centre, radius);
		while (ServerGameObject* o = (ServerGameObject*)search.next()) {
			if (o->deleted || (o->position - centre).sqlen2xz() > radius * radius)
				continue;
			const bool soldier = IsSoldier(o);
			const bool tower = towers && o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && Item(o, g_items.missile) > 0.0f;
			if ((soldier || tower) && IsEnemy(me, o))
				found.push_back(o);
		}
		return found;
	}

	// the characters under an object (through formations), and the armies under the player
	void CollectUnits(ServerGameObject* o, std::vector<ServerGameObject*>& units)
	{
		for (const auto& [type, children] : o->children)
			for (CommonGameObject* c : children) {
				auto* u = (ServerGameObject*)c;
				if (u->deleted)
					continue;
				if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
					units.push_back(u);
				else if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
					CollectUnits(u, units);
			}
	}

	void CollectArmies(ServerGameObject* player, std::vector<ServerGameObject*>& armies)
	{
		std::vector<ServerGameObject*> todo{ player };
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [type, children] : o->children)
				for (CommonGameObject* c : children) {
					auto* a = (ServerGameObject*)c;
					if (a->deleted || a->blueprint->bpClass != Tags::GAMEOBJCLASS_ARMY)
						continue;
					armies.push_back(a);
					todo.push_back(a);
				}
		}
	}

	// a player's settlements: its towns (each the centre of its buildings), with their buildings
	void CollectTowns(ServerGameObject* o, std::vector<ServerGameObject*>& towns)
	{
		for (const auto& [type, children] : o->children)
			for (CommonGameObject* c : children) {
				auto* t = (ServerGameObject*)c;
				if (t->deleted)
					continue;
				if (t->blueprint->bpClass == Tags::GAMEOBJCLASS_TOWN)
					towns.push_back(t);
				else if (t->blueprint->bpClass == Tags::GAMEOBJCLASS_CITY)
					CollectTowns(t, towns);
			}
	}

	std::vector<ServerGameObject*> BuildingsOf(ServerGameObject* town)
	{
		std::vector<ServerGameObject*> list;
		for (const auto& [type, children] : town->children)
			for (CommonGameObject* c : children)
				if (!((ServerGameObject*)c)->deleted && c->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING)
					list.push_back((ServerGameObject*)c);
		return list;
	}

	// Where a player's soldiers wait at home: its Kingmaker Defensive Army, or (AI Generals whose
	// scripts make none: the Duke of the Dead's soldiers stood straight under it) its Kingmaker
	// Co-ordinator
	ServerGameObject* HomeArmy(ServerGameObject* player)
	{
		std::vector<ServerGameObject*> armies;
		CollectArmies(player, armies);
		ServerGameObject* coordinator = nullptr;
		for (ServerGameObject* a : armies) {
			if (a->blueprint->name == "Kingmaker Defensive Army")
				return a;
			if (a->blueprint->name == "Kingmaker Co-ordinator")
				coordinator = a;
		}
		return coordinator;
	}

	// the soldiers at home: those in the defensive army, and those straight under the co-ordinator
	std::vector<ServerGameObject*> HomeSoldiers(ServerGameObject* player)
	{
		std::vector<ServerGameObject*> list, armies;
		CollectArmies(player, armies);
		for (ServerGameObject* a : armies) {
			if (a->blueprint->name == "Kingmaker Defensive Army") {
				std::vector<ServerGameObject*> units;
				CollectUnits(a, units);
				for (ServerGameObject* u : units)
					if (IsSoldier(u))
						list.push_back(u);
			}
			else if (a->blueprint->name == "Kingmaker Co-ordinator")
				for (const auto& [type, children] : a->children)
					for (CommonGameObject* c : children)
						if (!((ServerGameObject*)c)->deleted && IsSoldier((ServerGameObject*)c))
							list.push_back((ServerGameObject*)c);
		}
		return list;
	}

	ServerGameObject* NearestEnemy(const std::vector<ServerGameObject*>& enemies, const Vector3& from)
	{
		ServerGameObject* best = nullptr;
		float bestD = 0.0f;
		for (ServerGameObject* e : enemies) {
			const float d = (e->position - from).sqlen2xz();
			if (!best || d < bestD) {
				best = e;
				bestD = d;
			}
		}
		return best;
	}

	// a human player: one no AI runs
	bool IsHuman(const ServerGameObject* player)
	{
		return player->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && player->blueprint->name == "Human Player" && !player->aiController.isAI();
	}

	// the palace ("Candidate is a Global Delivery Point", as the focused attacks') of a human enemy
	// nearest to a place, or null
	ServerGameObject* NearestHumanPalace(ServerGameObject* me, const Vector3& from)
	{
		const GameSet* gs = Server::instance->gameSet.get();
		const int isPalace = gs->equations.names.getIndex("Candidate is a Global Delivery Point");
		ServerGameObject* level = Server::instance->getLevel();
		if (isPalace < 0 || !level)
			return nullptr;
		SrvScriptContext ctx{ Server::instance, me };
		ServerGameObject* best = nullptr;
		float bestD = 0.0f;
		for (const auto& [type, children] : level->children)
			for (CommonGameObject* c : children) {
				auto* p = (ServerGameObject*)c;
				if (p == me || p->deleted || !IsHuman(p) || g_items.enemyStatus < 0 || Server::instance->getDiplomaticStatus(p, me) != g_items.enemyStatus)
					continue;
				std::vector<ServerGameObject*> todo{ p };
				while (!todo.empty()) {
					ServerGameObject* o = todo.back();
					todo.pop_back();
					for (const auto& [t, objs] : o->children)
						for (CommonGameObject* b : objs) {
							auto* bo = (ServerGameObject*)b;
							if (bo->deleted)
								continue;
							if (bo->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
								auto _ = ctx.change(ctx.candidate, bo);
								const float d = (bo->position - from).sqlen2xz();
								if (gs->equations[isPalace]->eval(&ctx) > 0.0f && (!best || d < bestD)) {
									best = bo;
									bestD = d;
								}
							}
							else if (bo->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER)
								todo.push_back(bo);
						}
				}
			}
		return best;
	}
}

// ---- AIUtil (AIUtil.h): the helpers above, and the orders the Lua AIs and the ministry AI give ----

bool OutOfReach(ServerGameObject* unit, const Vector3& point, float reach); // Order.cpp
bool RecentlyGaveUp(const ServerGameObject* holder, const ServerGameObject* target); // Order.cpp (kiting)

namespace AIUtil {
	int ClassOf(const ServerGameObject* o) { g_items.update(Server::instance->gameSet.get()); return ::ClassOf(o); }
	int TypeClass(const GameObjBlueprint* type)
	{
		g_items.update(Server::instance->gameSet.get());
		if (!type || g_items.military < 0 || !type->startItemValues.count(g_items.military))
			return 0;
		const int c = (int)type->startItemValues.at(g_items.military);
		return c >= 1 && c <= 4 ? c : 0;
	}
	float TypeCost(const GameObjBlueprint* type)
	{
		return type ? type->getStartingItemValue(Tags::PDITEM_FOOD_COST) + type->getStartingItemValue(Tags::PDITEM_WOOD_COST)
			+ type->getStartingItemValue(Tags::PDITEM_GOLD_COST) : 0.0f;
	}
	bool IsSoldier(const ServerGameObject* o) { g_items.update(Server::instance->gameSet.get()); return ::IsSoldier(o); }
	bool IsPeasant(const ServerGameObject* o) { g_items.update(Server::instance->gameSet.get()); return ::IsPeasant(o); }
	bool IsFighter(const ServerGameObject* o) { g_items.update(Server::instance->gameSet.get()); return ::IsFighter(o); }
	bool IsEnemy(ServerGameObject* me, ServerGameObject* other) { g_items.update(Server::instance->gameSet.get()); return ::IsEnemy(me, other); }
	bool IsHuman(const ServerGameObject* player) { return ::IsHuman(player); }
	float UnitPower(const ServerGameObject* o) { g_items.update(Server::instance->gameSet.get()); return ::UnitPower(o); }
	float Strength(const std::vector<ServerGameObject*>& units, const std::vector<ServerGameObject*>& against)
	{
		g_items.update(Server::instance->gameSet.get());
		return ::Strength(units, against);
	}
	float ClassFactor(int cls, int against) { return cls >= 0 && cls < 5 && against >= 0 && against < 5 ? CLASS_FACTOR[cls][against] : 1.0f; }
	std::vector<ServerGameObject*> EnemiesNear(ServerGameObject* me, const Vector3& centre, float radius, bool towers)
	{
		g_items.update(Server::instance->gameSet.get());
		return ::EnemiesNear(me, centre, radius, towers);
	}
	std::vector<ServerGameObject*> EnemyBuildingsNear(ServerGameObject* me, const Vector3& centre, float radius)
	{
		g_items.update(Server::instance->gameSet.get());
		std::vector<ServerGameObject*> list;
		NNSearch search;
		search.start(Server::instance, centre, radius);
		while (ServerGameObject* b = (ServerGameObject*)search.next())
			if (me && !b->deleted && b->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && ::IsEnemy(me, b)
				&& (b->position - centre).sqlen2xz() <= radius * radius)
				list.push_back(b);
		std::sort(list.begin(), list.end(), [&](ServerGameObject* a, ServerGameObject* b) {
			const float da = (a->position - centre).sqlen2xz(), db = (b->position - centre).sqlen2xz();
			return da != db ? da < db : a->id < b->id; });
		return list;
	}
	std::vector<ServerGameObject*> EnemyPeasantsNear(ServerGameObject* me, const Vector3& centre, float radius)
	{
		g_items.update(Server::instance->gameSet.get());
		std::vector<ServerGameObject*> list;
		NNSearch search;
		search.start(Server::instance, centre, radius);
		while (ServerGameObject* o = (ServerGameObject*)search.next())
			if (me && !o->deleted && ::IsPeasant(o) && ::IsEnemy(me, o) && o->isInteractable() && (o->position - centre).sqlen2xz() <= radius * radius)
				list.push_back(o);
		std::sort(list.begin(), list.end(), [&](ServerGameObject* a, ServerGameObject* b) {
			const float da = (a->position - centre).sqlen2xz(), db = (b->position - centre).sqlen2xz();
			return da != db ? da < db : a->id < b->id; });
		return list;
	}
	void CollectUnits(ServerGameObject* o, std::vector<ServerGameObject*>& units) { ::CollectUnits(o, units); }
	void CollectArmies(ServerGameObject* player, std::vector<ServerGameObject*>& armies) { ::CollectArmies(player, armies); }
	void CollectTowns(ServerGameObject* player, std::vector<ServerGameObject*>& towns) { ::CollectTowns(player, towns); }
	std::vector<ServerGameObject*> BuildingsOf(ServerGameObject* town) { return ::BuildingsOf(town); }
	ServerGameObject* HomeArmy(ServerGameObject* player) { return ::HomeArmy(player); }
	std::vector<ServerGameObject*> HomeSoldiers(ServerGameObject* player) { g_items.update(Server::instance->gameSet.get()); return ::HomeSoldiers(player); }
	ServerGameObject* Palace(ServerGameObject* player)
	{
		const GameSet* gs = Server::instance->gameSet.get();
		const int finder = gs->objectFinderDefinitions.names.getIndex("Palace Building Of Player");
		if (finder < 0 || !player)
			return nullptr;
		SrvScriptContext ctx{ Server::instance, player };
		auto* p = (ServerGameObject*)gs->objectFinderDefinitions[finder]->getFirst(&ctx);
		return p && !p->deleted ? p : nullptr;
	}
	std::vector<ServerGameObject*> Peasants(ServerGameObject* player)
	{
		g_items.update(Server::instance->gameSet.get());
		// (all of the player's, through its armies, cities and towns: straight under the player only,
		// as the Lua AI's ai.peasants had it, found none in an AI test game, so no gold miner went)
		std::vector<ServerGameObject*> list, todo;
		if (player)
			todo.push_back(player);
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [type, children] : o->children)
				for (CommonGameObject* c : children) {
					auto* u = (ServerGameObject*)c;
					if (u->deleted)
						continue;
					if (::IsPeasant(u))
						list.push_back(u);
					else if (u->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER && u->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
						todo.push_back(u);
				}
		}
		std::sort(list.begin(), list.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
		return list;
	}
	void Attack(const std::vector<ServerGameObject*>& units, ServerGameObject* target)
	{
		const GameSet* gs = Server::instance->gameSet.get();
		g_items.update(gs);
		if (!target || target->deleted || g_items.attackOrder < 0)
			return;
		// each with its own attack (DEFAULT_ATTACK_COMMAND: an archer's Fire Arrow), as a right-click
		// gives it; the melee "Attack" order for all sent the ministries' archers into the enemy's
		// village to fight in melee, where they stood and killed no one (the AI play test,
		// 2026-11-16). Not a unit that can't reach the target at all (CanReach).
		for (ServerGameObject* u : units)
			if (CanReach(u, target))
				AIAttack(u, target);
	}
	// whether the unit can come within its attack's reach of the target (Order.cpp's OutOfReach:
	// a tile that near in the ground its class can stand on); an archer's reach 30 m, else 3 m
	bool CanReach(ServerGameObject* unit, ServerGameObject* target)
	{
		// (and not an enemy it gave up chasing in the last 30 s, Order.cpp ChaseGivesUp)
		return !target || (!OutOfReach(unit, target->position, ClassOf(unit) == 2 ? 30.0f : 3.0f) && !RecentlyGaveUp(unit, target));
	}
	ServerGameObject* NearestReachable(ServerGameObject* unit, const std::vector<ServerGameObject*>& candidates)
	{
		ServerGameObject* best = nullptr;
		float bd = 0.0f;
		for (ServerGameObject* c : candidates) {
			if (!c || c->deleted)
				continue;
			const float d = (c->position - unit->position).sqlen2xz();
			if ((!best || d < bd) && CanReach(unit, c)) {
				best = c;
				bd = d;
			}
		}
		return best;
	}
	void SendHome(ServerGameObject* p, const std::vector<ServerGameObject*>& units)
	{
		const GameSet* gs = Server::instance->gameSet.get();
		g_items.update(gs);
		if (!p)
			return;
		ServerGameObject* defensive = ::HomeArmy(p);
		SrvScriptContext ctx{ Server::instance, p };
		for (ServerGameObject* u : units) {
			if (defensive && ::IsSoldier(u))
				u->setParent(defensive);
			if (g_items.moveHome >= 0)
				gs->orderAssignments[g_items.moveHome].assignTo(u, &ctx, p);
		}
	}
	ServerGameObject* Hold(ServerGameObject* p, const std::vector<ServerGameObject*>& held, const Vector3& at, ServerGameObject* army)
	{
		const GameSet* gs = Server::instance->gameSet.get();
		const GameObjBlueprint* armyBp = gs->findBlueprint(Tags::GAMEOBJCLASS_ARMY, "Kingmaker Attacking Army");
		if (!p || !armyBp)
			return nullptr;
		if (!army || army->deleted || army->getPlayer() != p || army->blueprint->bpClass != Tags::GAMEOBJCLASS_ARMY)
			army = Server::instance->spawnObject(armyBp, p, Vector3(at.x, 0, at.z), Vector3(0, 0, 0));
		if (!army)
			return nullptr;
		for (ServerGameObject* u : held)
			if (u->getParent() != army)
				u->setParent(army);
		AIController::moveUnitsTo(held, p, Vector3(at.x, 0, at.z));
		return army;
	}
	ServerGameObject* Launch(ServerGameObject* p, const std::vector<ServerGameObject*>& units, ServerGameObject* target)
	{
		if (!p || !target || target->deleted || units.empty())
			return nullptr;
		ServerGameObject* defensive = ::HomeArmy(p);
		ServerGameObject* army = p->aiController.launchWave(units, target, defensive ? defensive : p);
		if (army) {
			p->aiController.waves++;
			p->aiController.waveUnits += (int)units.size();
		}
		return army;
	}
	std::vector<std::pair<ServerGameObject*, std::vector<std::string>>> Trainers(ServerGameObject* p, bool fightersOnly)
	{
		std::vector<std::pair<ServerGameObject*, std::vector<std::string>>> list;
		if (!p)
			return list;
		const GameSet* gs = Server::instance->gameSet.get();
		g_items.update(gs);
		std::vector<ServerGameObject*> buildings, todo{ p };
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [type, children] : o->children)
				for (CommonGameObject* c : children) {
					auto* b = (ServerGameObject*)c;
					if (b->deleted)
						continue;
					if (b->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING)
						buildings.push_back(b);
					// (through cities and towns too, where the barracks stand: the Lua AI's ai.trainers
					// looked under the player and its armies only, and saw none of them)
					else if (b->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER)
						todo.push_back(b);
				}
		}
		std::sort(buildings.begin(), buildings.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
		for (ServerGameObject* b : buildings) {
			if (b->orderConfig.getCurrentOrder())
				continue;
			std::vector<std::string> types;
			for (const Command* cmd : b->blueprint->offeredCommands) {
				const std::string& name = gs->commands.getString(cmd);
				if (name.rfind("Spawn ", 0) != 0)
					continue;
				const GameObjBlueprint* type = gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, name.substr(6));
				if (!type || gs->orders.names.getIndex(name) < 0)
					continue;
				SrvScriptContext cctx(Server::instance, b);
				auto _s = cctx.selectedObject.change(b);
				auto holds = [&](GSCondition* cond) { ScriptMark mark(ScriptMarks::VALUE, cond->test); return cond->test->booleval(&cctx); };
				if (!std::all_of(cmd->conditionsImpossible.begin(), cmd->conditionsImpossible.end(), holds)
					|| !std::all_of(cmd->conditionsWait.begin(), cmd->conditionsWait.end(), holds)
					|| !cmd->canBeExecuted(b) || !p->canAffordObject(type))
					continue;
				// fighters only: the soldier's item (not peasants, carts, priests, ...)
				const bool fighter = g_items.military >= 0 && type->startItemValues.count(g_items.military) && type->startItemValues.at(g_items.military) > 0.0f;
				if (fightersOnly && !fighter)
					continue;
				types.push_back(type->name);
			}
			if (!types.empty())
				list.emplace_back(b, std::move(types));
		}
		return list;
	}
	bool Train(ServerGameObject* p, ServerGameObject* b, const std::string& typeName)
	{
		const GameSet* gs = Server::instance->gameSet.get();
		if (!p || !b || b->deleted || b->getPlayer() != p || b->orderConfig.getCurrentOrder())
			return false;
		const std::string spawnName = "Spawn " + typeName;
		const int ordid = gs->orders.names.getIndex(spawnName);
		const GameObjBlueprint* type = gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, typeName);
		if (ordid < 0 || !type || !p->canAffordObject(type))
			return false;
		Order* order = b->orderConfig.addOrder(&gs->orders[ordid], Tags::ORDERASSIGNMODE_DO_FIRST, nullptr, { -1, -1, -1 }, false);
		if (!order || order->tasks.empty())
			return false;
		auto* task = (SpawnTask*)(order->tasks[0].get());
		task->setSpawnBlueprint(type);
		if (ServerGameObject* home = ::HomeArmy(p))
			task->aiCommissioner = home;
		return true;
	}
}

bool AIController::advanced()
{
	Server* srv = Server::instance;
	if (!srv->aggressiveAI || srv->aiAdvanced == 0)
		return false;
	if (advancedState < 0) {
		// 1: all AIs; 2 and 3: every other one (by player id), for AI-against-AI comparisons
		int rank = 0;
		if (srv->getLevel())
			for (const auto& [type, children] : srv->getLevel()->children)
				if (type.bpClass() == Tags::GAMEOBJCLASS_PLAYER)
					for (CommonGameObject* p : children)
						if (p->id < gameObj->id)
							rank++;
		advancedState = srv->aiAdvanced == 1 || (srv->aiAdvanced == 2 && rank % 2 == 1) || (srv->aiAdvanced == 3 && rank % 2 == 0) ? 1 : 0;
	}
	return advancedState == 1;
}

// The aggressive AI's home guard (not in WKB.exe). The scripts spend every bit of food on peasants
// (up to the floor of 80) and commission soldiers only for their armies' plans: on Tribes Unite
// (6 AIs) five had no soldier at 10 minutes, and 5 barbarians raided a village unopposed (the
// user). From minute 2 the guard grows by one soldier each 45 s up to 10; while it is short, an
// idle building that can train a fighter now trains the cheapest one it can pay for, commissioned
// by the defensive army as the scripts' own are. Returns the soldiers ordered.
// With the war layer (aiWar) the surplus goes into soldiers too: above 500 food every idle
// building that can train a fighter trains one, the types in turn (the Lua AI's "surplus into
// soldiers", which beat the scripts alone in 4 of 6 games on 4 Peaks). The scripts commission a
// few soldiers at a time and let food pile up: one AI held 23 soldiers at 30 minutes.
int AIController::homeGuard(float now)
{
	ServerGameObject* p = gameObj;
	const GameSet* gs = Server::instance->gameSet.get();
	g_items.update(gs);
	const int target = std::clamp((int)((now - 120.0f) / 45.0f), 0, 10);
	const float SURPLUS_FOOD = 500.0f;
	// (with the ministry AI its War department trains the surplus, by counters: ministryTraining)
	auto surplus = [&]() { return Server::instance->aiWar && !ministryTraining && now > 120.0f && p->getItem(Tags::PDITEM_FOOD) > SURPLUS_FOOD; };
	if (target == 0 && !surplus())
		return 0;
	int soldiers = 0;
	std::vector<ServerGameObject*> buildings, todo{ p };
	while (!todo.empty()) {
		ServerGameObject* o = todo.back();
		todo.pop_back();
		for (const auto& [type, children] : o->children)
			for (CommonGameObject* c : children) {
				auto* b = (ServerGameObject*)c;
				if (b->deleted)
					continue;
				if (b->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING)
					buildings.push_back(b);
				else if (IsSoldier(b))
					soldiers++;
				if (b->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER)
					todo.push_back(b);
			}
	}
	// fighters being trained count too
	auto isFighter = [&](const GameObjBlueprint* type) {
		return type && g_items.military >= 0 && type->startItemValues.count(g_items.military) && type->startItemValues.at(g_items.military) > 0.0f;
	};
	for (ServerGameObject* b : buildings)
		if (Order* order = b->orderConfig.getCurrentOrder()) {
			const std::string& name = gs->orders.getString(order->blueprint->bpid);
			if (name.rfind("Spawn ", 0) == 0 && isFighter(gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, name.substr(6))))
				soldiers++;
		}
	if (soldiers >= target && !surplus())
		return 0;
	std::sort(buildings.begin(), buildings.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
	int ordered = 0;
	for (ServerGameObject* b : buildings) {
		const bool spending = soldiers + ordered >= target;
		if (spending && !surplus())
			break;
		if (b->orderConfig.getCurrentOrder())
			continue;
		const GameObjBlueprint* cheapest = nullptr;
		float cheapestCost = 0;
		std::vector<const GameObjBlueprint*> affordable;
		for (const Command* cmd : b->blueprint->offeredCommands) {
			const std::string& name = gs->commands.getString(cmd);
			if (name.rfind("Spawn ", 0) != 0 || gs->orders.names.getIndex(name) < 0)
				continue;
			const GameObjBlueprint* type = gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, name.substr(6));
			if (!isFighter(type))
				continue;
			SrvScriptContext cctx(Server::instance, b);
			auto _s = cctx.selectedObject.change(b);
			auto holds = [&](GSCondition* cond) { ScriptMark mark(ScriptMarks::VALUE, cond->test); return cond->test->booleval(&cctx); };
			if (!std::all_of(cmd->conditionsImpossible.begin(), cmd->conditionsImpossible.end(), holds)
				|| !std::all_of(cmd->conditionsWait.begin(), cmd->conditionsWait.end(), holds)
				|| !cmd->canBeExecuted(b) || !p->canAffordObject(type))
				continue;
			const float cost = type->getStartingItemValue(Tags::PDITEM_FOOD_COST) + type->getStartingItemValue(Tags::PDITEM_WOOD_COST)
				+ type->getStartingItemValue(Tags::PDITEM_GOLD_COST);
			affordable.push_back(type);
			if (!cheapest || cost < cheapestCost) {
				cheapest = type;
				cheapestCost = cost;
			}
		}
		if (!cheapest)
			continue;
		// the surplus: the types in turn
		if (spending)
			cheapest = affordable[(size_t)surplusTrained++ % affordable.size()];
		Order* order = b->orderConfig.addOrder(&gs->orders[gs->orders.names.getIndex("Spawn " + cheapest->name)], Tags::ORDERASSIGNMODE_DO_FIRST, nullptr, { -1, -1, -1 }, false);
		if (!order || order->tasks.empty())
			continue;
		auto* task = (SpawnTask*)(order->tasks[0].get());
		task->setSpawnBlueprint(cheapest);
		if (ServerGameObject* home = HomeArmy(p))
			task->aiCommissioner = home;
		ordered++;
	}
	guardTrained += ordered;
	return ordered;
}

float AIController::forceStrength(const std::vector<ServerGameObject*>& units, const std::vector<ServerGameObject*>& against)
{
	g_items.update(Server::instance->gameSet.get());
	return Strength(units, against);
}

void AIController::advancedUpdate()
{
	Server* srv = Server::instance;
	const GameSet* gs = srv->gameSet.get();
	g_items.update(gs);
	const float now = srv->timeManager.currentTime;
	if (now < nextAdvancedCheck)
		return;
	nextAdvancedCheck = now + 3.0f;
	if (g_items.attackOrder < 0)
		return;

	// test runs: WKB_TRACE_UNITS prints each unit type's items once
	if (getenv("WKB_TRACE_UNITS")) {
		static std::set<const GameObjBlueprint*> shown;
		std::vector<ServerGameObject*> all;
		CollectUnits(gameObj, all);
		std::vector<ServerGameObject*> armies;
		CollectArmies(gameObj, armies);
		for (ServerGameObject* a : armies)
			CollectUnits(a, all);
		for (ServerGameObject* u : all)
			if (IsSoldier(u) && shown.insert(u->blueprint).second)
				printf("UNIT %s: class %d, hit points %.0f/%.0f, h2h %.1f, missile %.1f, range %.0f, armour %.1f, power %.1f\n", u->blueprint->name.c_str(), ClassOf(u),
					Item(u, g_items.hp), Item(u, g_items.hpCap), Item(u, g_items.h2h), Item(u, g_items.missile), Item(u, g_items.range), Item(u, g_items.armour), UnitPower(u));
	}

	SrvScriptContext ctx{ srv, gameObj };
	const int palaceFinder = gs->objectFinderDefinitions.names.getIndex("Palace Building Of Player");
	ServerGameObject* palace = palaceFinder >= 0 ? (ServerGameObject*)gs->objectFinderDefinitions[palaceFinder]->getFirst(&ctx) : nullptr;
	std::vector<ServerGameObject*> armies;
	CollectArmies(gameObj, armies);
	ServerGameObject* defensive = HomeArmy(gameObj);

	// ---- Defence of every settlement and of the peasants out working ----
	// the threats: enemy soldiers near a town (other than the palace's, which the scripts defend)
	// or near a peasant, grouped by place
	std::vector<ServerGameObject*> towns;
	CollectTowns(gameObj, towns);
	std::vector<ServerGameObject*> peasants;
	for (const auto& [type, children] : gameObj->children)
		for (CommonGameObject* c : children)
			if (!((ServerGameObject*)c)->deleted && IsPeasant((ServerGameObject*)c))
				peasants.push_back((ServerGameObject*)c);
	std::set<ServerGameObject*> seen;
	struct Threat { Vector3 at; std::vector<ServerGameObject*> enemies; };
	std::vector<Threat> threats;
	auto addThreat = [&](const Vector3& at, float radius) {
		if (palace && (at - palace->position).sqlen2xz() < 250.0f * 250.0f)
			return;
		std::vector<ServerGameObject*> enemies;
		for (ServerGameObject* e : EnemiesNear(gameObj, at, radius, false))
			if (seen.insert(e).second)
				enemies.push_back(e);
		if (!enemies.empty())
			threats.push_back({ at, std::move(enemies) });
	};
	for (ServerGameObject* t : towns)
		addThreat(t->position, 100.0f);
	for (size_t i = 0; i < peasants.size(); i += std::max<size_t>(1, peasants.size() / 40))
		addThreat(peasants[i]->position, 30.0f);

	// the defenders already out: released when their threat is gone (nobody within 60 m) or after
	// 90 s, and sent home
	for (auto it = defenders.begin(); it != defenders.end();) {
		ServerGameObject* u = srv->findObject(it->first);
		if (!u || u->deleted) {
			it = defenders.erase(it);
			continue;
		}
		const bool cleared = EnemiesNear(gameObj, it->second.at, 60.0f, false).empty();
		if (cleared || now - it->second.since > 90.0f) {
			if (g_items.moveHome >= 0)
				gs->orderAssignments[g_items.moveHome].assignTo(u, &ctx, gameObj);
			it = defenders.erase(it);
			continue;
		}
		++it;
	}

	std::vector<ServerGameObject*> available;
	for (ServerGameObject* u : HomeSoldiers(gameObj))
		if (!defenders.count(u->id))
			available.push_back(u);
	for (Threat& t : threats) {
		// already being met?
		std::vector<ServerGameObject*> meeting;
		for (const auto& [id, d] : defenders)
			if ((d.at - t.at).sqlen2xz() < 80.0f * 80.0f)
				if (ServerGameObject* u = srv->findObject(id))
					meeting.push_back(u);
		const float enemy = Strength(t.enemies, meeting);
		if (Strength(meeting, t.enemies) >= 1.5f * enemy)
			continue;
		std::stable_sort(available.begin(), available.end(), [&](ServerGameObject* a, ServerGameObject* b) {
			return (a->position - t.at).sqlen2xz() < (b->position - t.at).sqlen2xz(); });
		std::vector<ServerGameObject*> sent = meeting;
		size_t used = 0;
		while (used < available.size() && Strength(sent, t.enemies) < 1.5f * Strength(t.enemies, sent))
			sent.push_back(available[used++]);
		if (Strength(sent, t.enemies) < 0.8f * Strength(t.enemies, sent)) {
			// no help that would win: the peasants there walk home
			for (ServerGameObject* p : peasants)
				if ((p->position - t.at).sqlen2xz() < 40.0f * 40.0f && g_items.moveHome >= 0) {
					gs->orderAssignments[g_items.moveHome].assignTo(p, &ctx, gameObj);
					peasantsFled++;
				}
			continue;
		}
		for (size_t i = 0; i < used; i++) {
			ServerGameObject* u = available[i];
			if (ServerGameObject* e = NearestEnemy(t.enemies, u->position))
				AIAttack(u, e);
			defenders[u->id] = { t.at, now };
			defendersSent++;
		}
		available.erase(available.begin(), available.begin() + used);
		threatsMet++;
		if (getenv("WKB_TRACE_ADVANCED"))
			printf("ADVANCED player %u t=%.0f: %zu enemies at (%.0f,%.0f), %zu defenders sent\n", gameObj->id, now, t.enemies.size(), t.at.x, t.at.z, used);
	}

	// ---- Waves: home when losing, on to the next building when the target fell ----
	if (now >= nextAdvancedWaveCheck) {
		nextAdvancedWaveCheck = now + 6.0f;
		for (auto it = advancedWaves.begin(); it != advancedWaves.end();) {
			ServerGameObject* army = srv->findObject(it->army);
			std::vector<ServerGameObject*> units;
			if (army && !army->deleted)
				CollectUnits(army, units);
			if (units.empty()) {
				it = advancedWaves.erase(it);
				continue;
			}
			Vector3 centre;
			for (ServerGameObject* u : units)
				centre += u->position;
			centre = centre / (float)units.size();
			const std::vector<ServerGameObject*> around = EnemiesNear(gameObj, centre, 70.0f, true);
			// losing: under half the strength around it, having lost a fifth of its units
			if (!around.empty() && units.size() < it->size * 0.8f && Strength(units, around) < 0.5f * Strength(around, units)) {
				for (ServerGameObject* u : units) {
					if (defensive)
						u->setParent(defensive);
					if (g_items.moveHome >= 0)
						gs->orderAssignments[g_items.moveHome].assignTo(u, &ctx, gameObj);
				}
				wavesRecalled++;
				if (getenv("WKB_TRACE_ADVANCED"))
					printf("ADVANCED player %u t=%.0f: wave %u recalled, %zu of %zu units left against %zu\n", gameObj->id, now, army->id, units.size(), it->size, around.size());
				it = advancedWaves.erase(it);
				continue;
			}
			// the target fell: the nearest enemy building within 150 m of it, else home
			ServerGameObject* target = srv->findObject(it->target);
			if (!target || target->deleted) {
				ServerGameObject* next = nullptr;
				float nextD = 150.0f * 150.0f;
				NNSearch search;
				search.start(srv, it->targetAt, 150.0f);
				while (ServerGameObject* b = (ServerGameObject*)search.next()) {
					if (b->deleted || b->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || !IsEnemy(gameObj, b))
						continue;
					const float d = (b->position - it->targetAt).sqlen2xz();
					if (d < nextD) {
						next = b;
						nextD = d;
					}
				}
				if (next) {
					for (ServerGameObject* u : units)
						AIAttack(u, next);
					it->target = next->id;
					it->targetAt = next->position;
					wavesRetargeted++;
				}
				else {
					for (ServerGameObject* u : units) {
						if (defensive)
							u->setParent(defensive);
						if (g_items.moveHome >= 0)
							gs->orderAssignments[g_items.moveHome].assignTo(u, &ctx, gameObj);
					}
					it = advancedWaves.erase(it);
					continue;
				}
			}
			++it;
		}
	}
}

ServerGameObject* AIController::advancedWaveTarget(const std::vector<ServerGameObject*>& wave, const Vector3& home, bool anyway)
{
	Server* srv = Server::instance;
	g_items.update(srv->gameSet.get());
	// every enemy settlement: worth (a palace 3, a village 2, others 1.5, the grudge's twice) for
	// what guards it (soldiers and towers within 150 m), nearer ones first
	ServerGameObject* best = nullptr;
	float bestScore = 0.0f;
	if (!srv->getLevel())
		return nullptr;
	for (const auto& [type, children] : srv->getLevel()->children) {
		if (type.bpClass() != Tags::GAMEOBJCLASS_PLAYER)
			continue;
		for (CommonGameObject* pc : children) {
			auto* player = (ServerGameObject*)pc;
			if (player == gameObj || player->deleted || g_items.enemyStatus < 0 || srv->getDiplomaticStatus(player, gameObj) != g_items.enemyStatus)
				continue;
			std::vector<ServerGameObject*> towns;
			CollectTowns(player, towns);
			for (ServerGameObject* town : towns) {
				std::vector<ServerGameObject*> buildings = BuildingsOf(town);
				if (buildings.empty())
					continue;
				bool isPalace = false, isVillage = false;
				for (ServerGameObject* b : buildings) {
					isPalace |= b->blueprint->name.find("Manor") != std::string::npos || b->blueprint->name.find("Palace") != std::string::npos;
					isVillage |= Item(b, g_items.village) > 0.0f;
				}
				float worth = isPalace ? 3.0f : isVillage ? 2.0f : 1.5f;
				if (player->id == grudgePlayer)
					worth *= 2.0f;
				const std::vector<ServerGameObject*> guards = EnemiesNear(gameObj, town->position, 150.0f, true);
				const float defence = Strength(guards, wave);
				if (!anyway && Strength(wave, guards) < 1.4f * defence)
					continue;
				const float distance = (town->position - home).len2xz();
				const float score = worth / ((defence + 1.0f) * (1.0f + distance / 600.0f));
				if (!best || score > bestScore) {
					// the building to attack: the town's nearest to home
					ServerGameObject* nearest = nullptr;
					for (ServerGameObject* b : buildings)
						if (!nearest || (b->position - home).sqlen2xz() < (nearest->position - home).sqlen2xz())
							nearest = b;
					best = nearest;
					bestScore = score;
				}
			}
		}
	}
	return best;
}

int AIController::fighters() const
{
	g_items.update(Server::instance->gameSet.get());
	int n = 0;
	std::vector<ServerGameObject*> todo{ gameObj };
	while (!todo.empty()) {
		ServerGameObject* o = todo.back();
		todo.pop_back();
		for (const auto& [type, children] : o->children)
			for (CommonGameObject* c : children) {
				auto* u = (ServerGameObject*)c;
				if (u->deleted)
					continue;
				if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
					n += IsFighter(u) ? 1 : 0;
				else if (u->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
					todo.push_back(u);
			}
	}
	return n;
}

// ---- The war layer (the aggressive AI's operations, "aiWar"; not in WKB.exe) ----
// Play test 5 (Tribes Unite, a human and 5 AIs, 30 minutes) and the same game headless: no AI
// sent a wave (a defensive army of 50 was never reached under a population limit of 100-150),
// no enemy soldier came near the human, Defensive Mode held the waves for 15 minutes on end, the
// scripts' 1-unit attacking armies stood idle by the dozen, and an attacked AI sent peasants
// (militia) instead of soldiers. Every 3 s:
// - Defence: enemy soldiers at the palace (250 m), a town (150 m) or peasants (40 m) are met by
//   soldiers from home and idle attackers, enough for 1.5 times their strength, the nearest first;
//   at the palace by everyone. The defenders are an army of the AI's own, out of the scripts'
//   hands (whose defensive army calls everyone back to its muster point every 4.2 s), and go home
//   6 s after the last enemy left. With soldiers to defend, peasants aren't made militia.
// - Striking back: an enemy that came with 5 or more soldiers is the next wave's target.
// - Waves: home soldiers and idle attackers near home, but a fifth (at least 6), go when there
//   are 15% of the population limit of them (12 to aiAttackWave), or half that 4 minutes after
//   the last wave, or to strike back; not while enemies at the palace outnumber its defenders. Every other wave
//   goes for the nearest human enemy's palace, the rest at the focused attacks' target (humans
//   counting as nearer there too: aiHumanFocus).
// - A wave fights the soldiers it meets (within 30 m of a unit) before buildings; one standing out of
//   reach of its building (walled in) attacks the nearest enemy building within 60 m, a wall or
//   gate; the wave goes on to the nearest enemy building within 250 m when its target falls (else
//   the next palace), and comes home when it has lost 60% and is outmatched two to one.
// The war layer's pool (and the ministry AI War department's): the fighters at home and the
// scripts' idle or not-fighting attackers near the base (see warUpdate); not those in `mine`'s
// armies nor in `inWaves`
std::vector<ServerGameObject*> AIController::warPool(const Vector3& base, const std::set<uint32_t>& mine, const std::set<uint32_t>& inWaves)
{
	Server* srv = Server::instance;
	const GameSet* gs = srv->gameSet.get();
	g_items.update(gs);
	const GameObjBlueprint* armyBp = gs->findBlueprint(Tags::GAMEOBJCLASS_ARMY, "Kingmaker Attacking Army");
	auto targetOf = [](ServerGameObject* u) -> ServerGameObject* {
		Order* o = u->orderConfig.getCurrentOrder();
		Task* t = o ? o->getCurrentTask() : nullptr;
		ServerGameObject* tg = t ? t->target.get() : nullptr;
		return tg && !tg->deleted ? tg : nullptr;
	};
	std::vector<ServerGameObject*> pool;
	{
		std::vector<ServerGameObject*> armies;
		CollectArmies(gameObj, armies);
		for (ServerGameObject* a : armies) {
			std::vector<ServerGameObject*> units;
			if (a->blueprint->name == "Kingmaker Defensive Army")
				CollectUnits(a, units);
			else if (a->blueprint->name == "Kingmaker Co-ordinator")
				for (const auto& [type, children] : a->children)
					for (CommonGameObject* c : children)
						if (!((ServerGameObject*)c)->deleted && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							units.push_back((ServerGameObject*)c);
			for (ServerGameObject* u : units)
				if (IsFighter(u) && u->isInteractable() && weatherPoolable(u->id) && !inWaves.count(u->id) && !navalUnits.count(u->id))
					pool.push_back(u);
		}
	}
	{
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static int myFort = -1;
		if (of != gs->serial) {
			of = gs->serial;
			myFort = gs->associations.names.getIndex("My Fort");
		}
		std::vector<ServerGameObject*> armies;
		CollectArmies(gameObj, armies);
		std::vector<ServerGameObject*> loose;
		for (ServerGameObject* a : armies) {
			if (a->blueprint == armyBp && !mine.count(a->id) && !(myFort >= 0 && a->associates.count(myFort) && !a->associates.at(myFort).empty()))
				CollectUnits(a, loose);
			// the game's default "Human Army" too (the soldiers trained with no Kingmaker Defensive Army
			// to commission them join it: on 3 Isles a player without one had 52 of its 62 soldiers
			// there, and the war layer, the ministries and the naval layer saw none of them)
			else if (a->blueprint->name == "Human Army" && !mine.count(a->id))
				CollectUnits(a, loose);
		}
		for (const auto& [type, children] : gameObj->children)
			for (CommonGameObject* c : children)
				if (!((ServerGameObject*)c)->deleted && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
					loose.push_back((ServerGameObject*)c);
		for (ServerGameObject* u : loose) {
			if (!IsFighter(u) || !u->isInteractable() || !weatherPoolable(u->id) || navalUnits.count(u->id))
				continue;
			const float d2 = (u->position - base).sqlen2xz();
			const bool idle = !u->orderConfig.getCurrentOrder();
			ServerGameObject* tg = idle ? nullptr : targetOf(u);
			// (an enemy soldier: an archer kiting, "Skirmish Fire Arrow", has itself as its target; on 3
			// Isles seed 7 the ministry's 53 archers kited at their palace for five minutes, none in the
			// pool, while the aggressive AI's landings killed about 120 peasants)
			// (a fighter, not only a soldier with a class: militia at Gibbering Hordes, which have none,
			// counted as idle and were ordered again every 3 s in the middle of the fight, WKB_FIGHTING_SOLDIERS=1
			// the old way)
			static const bool soldiersOnly = getenv("WKB_FIGHTING_SOLDIERS") != nullptr;
			const bool fighting = tg && (soldiersOnly ? IsSoldier(tg) : IsFighter(tg)) && ::IsEnemy(gameObj, tg) && (tg->position - u->position).sqlen2xz() < 60.0f * 60.0f;
			if (((idle && d2 < 1000.0f * 1000.0f) || (!fighting && d2 < 300.0f * 300.0f)) && !inWaves.count(u->id))
				pool.push_back(u);
		}
	}
	// (militia walking back to work, "Convert to Peasant", are no one's soldiers: War's defence and
	// lookouts took them and cancelled the walk, and the economy ordered them back again every think)
	pool.erase(std::remove_if(pool.begin(), pool.end(), [&](ServerGameObject* u) {
		Order* o = u->orderConfig.getCurrentOrder();
		if (!o || !o->blueprint)
			return false;
		const std::string& n = gs->orders.getString(o->blueprint->bpid);
		return n.find("Convert to Peasant") != std::string::npos || n.find("Demob") != std::string::npos;
	}), pool.end());
	return pool;
}

std::vector<ServerGameObject*> AIController::freeFighters(const Vector3& base)
{
	std::set<uint32_t> mine, inWaves(ministryUnits.begin(), ministryUnits.end());
	for (const WarDefence& d : warDefences)
		mine.insert(d.army);
	for (const WarWave& w : warWaves) {
		mine.insert(w.army);
		inWaves.insert(w.members.begin(), w.members.end());
	}
	mine.insert(ministryArmies.begin(), ministryArmies.end());
	return warPool(base, mine, inWaves);
}

void AIController::warUpdate()
{
	Server* srv = Server::instance;
	const GameSet* gs = srv->gameSet.get();
	g_items.update(gs);
	const float now = srv->timeManager.currentTime;
	if (now < nextWarCheck || g_items.attackOrder < 0)
		return;
	nextWarCheck = now + 3.0f;
	const GameObjBlueprint* armyBp = gs->findBlueprint(Tags::GAMEOBJCLASS_ARMY, "Kingmaker Attacking Army");
	ServerGameObject* home = HomeArmy(gameObj);
	if (!armyBp || !home)
		return;
	SrvScriptContext ctx{ srv, gameObj };
	const int palaceFinder = gs->objectFinderDefinitions.names.getIndex("Palace Building Of Player");
	ServerGameObject* palace = palaceFinder >= 0 ? (ServerGameObject*)gs->objectFinderDefinitions[palaceFinder]->getFirst(&ctx) : nullptr;
	const Vector3 base = palace ? palace->position : home->position;

	auto unitsOf = [](ServerGameObject* army) {
		std::vector<ServerGameObject*> units;
		if (army && !army->deleted)
			CollectUnits(army, units);
		return units;
	};
	auto targetOf = [](ServerGameObject* u) -> ServerGameObject* {
		Order* o = u->orderConfig.getCurrentOrder();
		Task* t = o ? o->getCurrentTask() : nullptr;
		ServerGameObject* tg = t ? t->target.get() : nullptr;
		return tg && !tg->deleted ? tg : nullptr;
	};
	auto sendHome = [&](ServerGameObject* u) {
		u->setParent(home);
		if (g_items.moveHome >= 0)
			gs->orderAssignments[g_items.moveHome].assignTo(u, &ctx, gameObj);
	};
	// the armies of this layer, so the pool leaves them alone
	std::set<uint32_t> mine, inWaves;
	for (const WarDefence& d : warDefences)
		mine.insert(d.army);
	for (const WarWave& w : warWaves) {
		mine.insert(w.army);
		inWaves.insert(w.members.begin(), w.members.end());
	}
	// and the ministry AI's missions (their armies and units are the Generals')
	mine.insert(ministryArmies.begin(), ministryArmies.end());
	inWaves.insert(ministryUnits.begin(), ministryUnits.end());

	// the pool: soldiers at home; the scripts' attackers still within 300 m of the palace and not
	// fighting (the scripts sent each soldier out alone: at 20 minutes the AIs' homes were empty
	// and the pool held 0-6), and their idle ones within 1 km; soldiers the scripts handed to the
	// player likewise. Not the archers garrisoned in towers and forts (handed to the player too),
	// nor those walking to a fort to garrison it (an army with a "My Fort").
	std::vector<ServerGameObject*> pool = warPool(base, mine, inWaves);

	// ---- Defence ----
	std::vector<ServerGameObject*> towns;
	CollectTowns(gameObj, towns);
	struct Place { Vector3 at; float radius; bool palace; };
	std::vector<Place> places;
	if (palace)
		places.push_back({ palace->position, 250.0f, true });
	for (ServerGameObject* t : towns)
		if (!palace || (t->position - palace->position).sqlen2xz() > 200.0f * 200.0f)
			places.push_back({ t->position, 150.0f, false });
	{
		std::vector<ServerGameObject*> peasants;
		for (const auto& [type, children] : gameObj->children)
			for (CommonGameObject* c : children)
				if (!((ServerGameObject*)c)->deleted && IsPeasant((ServerGameObject*)c))
					peasants.push_back((ServerGameObject*)c);
		for (size_t i = 0; i < peasants.size(); i += std::max<size_t>(1, peasants.size() / 30))
			places.push_back({ peasants[i]->position, 40.0f, false });
	}
	std::set<ServerGameObject*> seen;
	struct Threat { Place place; std::vector<ServerGameObject*> enemies; };
	std::vector<Threat> threats;
	// (the ministry AI's players: not at the palace an enemy nearer its own palace than this one,
	// WKB_THEIR_HOME=1 the old way. On Lakes the palaces stand 290 m apart: 10 Gibbering Hordes 120 m
	// from the Elite's palace were "at" Belisar's, 238 m away; its 30 soldiers went for them into the
	// Elite's home, where 36 militia were made at once)
	// OFF by default: on Lakes it cost the ministries 5 of 24 games (WKB_SKIP_HOME_WAR=1 turns it on)
	static const bool theirHomeToo = getenv("WKB_SKIP_HOME_WAR") == nullptr;
	std::map<ServerGameObject*, ServerGameObject*> palaces;
	auto atTheirHome = [&](ServerGameObject* e) {
		ServerGameObject* owner = e->getPlayer();
		if (!owner || !palace)
			return false;
		auto it = palaces.find(owner);
		if (it == palaces.end())
			it = palaces.emplace(owner, AIUtil::Palace(owner)).first;
		return it->second && (e->position - it->second->position).sqlen2xz() < (e->position - palace->position).sqlen2xz();
	};
	for (const Place& p : places) {
		std::vector<ServerGameObject*> enemies;
		for (ServerGameObject* e : EnemiesNear(gameObj, p.at, p.radius, false)) {
			if (p.palace && ministryWaves && !theirHomeToo && atTheirHome(e))
				continue;
			if (seen.insert(e).second)
				enemies.push_back(e);
		}
		if (!enemies.empty())
			threats.push_back({ p, std::move(enemies) });
	}
	int atPalace = 0;
	for (const Threat& t : threats)
		if (t.place.palace)
			atPalace += (int)t.enemies.size();
	// with the ministry AI its War defends (defence missions): the war layer's forces go home, and it
	// meets no threat itself (it held every soldier near home while an enemy was about, and the
	// ministries' missions got none: one against one, no attack in 25 minutes)
	if (ministryDefence) {
		for (const WarDefence& d : warDefences) {
			ServerGameObject* army = srv->findObject(d.army);
			for (ServerGameObject* u : unitsOf(army))
				sendHome(u);
		}
		warDefences.clear();
		threats.clear();
	}

	// the forces out: fight the nearest enemy there; home 6 s after the place was cleared
	std::set<ServerGameObject*> busy;
	for (auto it = warDefences.begin(); it != warDefences.end();) {
		ServerGameObject* army = srv->findObject(it->army);
		std::vector<ServerGameObject*> units = unitsOf(army);
		const std::vector<ServerGameObject*> enemies = EnemiesNear(gameObj, it->at, it->radius + 50.0f, false);
		if (!enemies.empty())
			it->clearSince = -1.0f;
		else if (it->clearSince < 0.0f)
			it->clearSince = now;
		if (units.empty() || (it->clearSince >= 0.0f && now - it->clearSince > 6.0f)) {
			for (ServerGameObject* u : units)
				sendHome(u);
			if (army && !army->deleted && units.empty())
				srv->deleteObject(army);
			it = warDefences.erase(it);
			continue;
		}
		for (ServerGameObject* u : units) {
			busy.insert(u);
			if (weatherHolds(u->id))
				continue;
			ServerGameObject* tg = targetOf(u);
			static const bool soldiersOnly = getenv("WKB_FIGHTING_SOLDIERS") != nullptr;
			if (!enemies.empty() && (!tg || !(soldiersOnly ? IsSoldier(tg) : IsFighter(tg)) || !::IsEnemy(gameObj, tg)))
				if (ServerGameObject* e = NearestEnemy(enemies, u->position))
					AIAttack(u, e);
		}
		++it;
	}
	std::vector<ServerGameObject*> available;
	for (ServerGameObject* u : pool)
		if (!busy.count(u) && std::find(available.begin(), available.end(), u) == available.end())
			available.push_back(u);
	// the palace first, then the biggest threats
	// (stable: equal ones in their order, the same with every standard library)
	std::stable_sort(threats.begin(), threats.end(), [](const Threat& a, const Threat& b) {
		return a.place.palace != b.place.palace ? a.place.palace : a.enemies.size() > b.enemies.size(); });
	for (Threat& t : threats) {
		std::vector<ServerGameObject*> meeting;
		WarDefence* force = nullptr;
		for (WarDefence& d : warDefences)
			if ((d.at - t.place.at).sqlen2xz() < 100.0f * 100.0f) {
				force = &d;
				for (ServerGameObject* u : unitsOf(srv->findObject(d.army)))
					meeting.push_back(u);
			}
		// who came: an enemy with 5 or more soldiers is struck back at
		std::map<uint32_t, int> byOwner;
		for (ServerGameObject* e : t.enemies)
			if (ServerGameObject* o = e->getPlayer())
				byOwner[o->id]++;
		for (const auto& [owner, n] : byOwner)
			if (n >= 5 && (owner != counterPlayer || now > counterUntil)) {
				counterPlayer = owner;
				counterUntil = now + 300.0f;
			}
		const float enemy = Strength(t.enemies, meeting);
		if (Strength(meeting, t.enemies) >= 1.5f * enemy)
			continue;
		// The muster (the ministry AI's players; WKB_MUSTER=<ratio>, 0 off, default 1): at the palace,
		// while all that could meet the enemy is weaker than it and no enemy is within 60 m of the
		// palace, nobody is sent and those out come home; they go together once strong enough. On
		// Lakes 10 Gibbering Hordes waited at Belisar's doorstep through the night; at dawn each
		// militia went at them alone as it was made, 30 died for 2 Hordes (10 militia beat 10 Hordes
		// on open ground with 5 left).
		// Only those gathered at the palace (80 m) count and go, together; the others come there first:
		// sent from where they were (militia made at a Village 110 m off), they came one by one, each
		// killed by three Hordes in a second.
		bool onlyGathered = false;
		auto gatheredAt = [&](ServerGameObject* u) { return (u->position - t.place.at).sqlen2xz() < 80.0f * 80.0f; };
		if (t.place.palace && ministryWaves) {
			static const float muster = getenv("WKB_MUSTER") ? (float)atof(getenv("WKB_MUSTER")) : 1.0f;
			if (muster > 0.0f) {
				std::vector<ServerGameObject*> all = meeting;
				for (ServerGameObject* u : available)
					if (gatheredAt(u))
						all.push_back(u);
				// (or the enemy already at any of them, 20 m: then all fight at once; sent home every 3 s
				// they never struck back and the Hordes killed them at home)
				bool atDoor = false;
				for (ServerGameObject* e : t.enemies) {
					if ((e->position - t.place.at).sqlen2xz() < 60.0f * 60.0f)
						atDoor = true;
					for (ServerGameObject* u : meeting)
						if (!atDoor && (e->position - u->position).sqlen2xz() < 20.0f * 20.0f)
							atDoor = true;
					for (ServerGameObject* u : available)
						if (!atDoor && (e->position - u->position).sqlen2xz() < 20.0f * 20.0f)
							atDoor = true;
				}
				if (!atDoor) {
					onlyGathered = true;
					// those away that the scripts send at an enemy (not yet fighting, or they would not
					// be free) come to the palace: each militia was sent alone as it was made, walked
					// 240 m to the Hordes for 45 s and died in 2
					for (ServerGameObject* u : available)
						if (!gatheredAt(u) && !weatherHolds(u->id))
							if (ServerGameObject* tg = targetOf(u); tg && ::IsEnemy(gameObj, tg))
								sendHome(u);
					if (Strength(all, t.enemies) < muster * Strength(t.enemies, all)) {
						for (ServerGameObject* u : meeting)
							if (!weatherHolds(u->id))
								sendHome(u);
						for (ServerGameObject* u : available)
							if (gatheredAt(u) && !weatherHolds(u->id))
								if (ServerGameObject* tg = targetOf(u); tg && ::IsEnemy(gameObj, tg))
									sendHome(u);
						// the peasants near the enemy run to the palace meanwhile (WKB_MUSTER_FLEE=0 off): the
						// muster had no word for them. On Lakes without nights 7 Spearmen within 250 m of
						// Elinor's palace killed 60 of 68 at their work in 4 minutes (minutes 13-17) while 5
						// soldiers mustered; at the palace the enemy follows them into everyone at once.
						// (Those who fled go back to their work, and repair and put out the fires the
						// raid left, with the scripts, the Builders' Guild and the weather layer.)
						static const bool flee = !getenv("WKB_MUSTER_FLEE") || atoi(getenv("WKB_MUSTER_FLEE")) != 0;
						size_t fled = 0;
						if (flee && g_items.moveHome >= 0)
							for (const auto& [type, children] : gameObj->children)
								for (CommonGameObject* c : children) {
									auto* p = (ServerGameObject*)c;
									if (p->deleted || !IsPeasant(p) || !p->isInteractable() || (p->position - t.place.at).sqlen2xz() < 60.0f * 60.0f)
										continue;
									bool near = false;
									for (ServerGameObject* e : t.enemies)
										if ((e->position - p->position).sqlen2xz() < 50.0f * 50.0f) {
											near = true;
											break;
										}
									if (!near)
										continue;
									gs->orderAssignments[g_items.moveHome].assignTo(p, &ctx, gameObj);
									peasantsFled++;
									fled++;
								}
						if (getenv("WKB_TRACE_WAR"))
							printf("WAR player %u t=%.0f: %zu enemies at the palace, %zu gathered to meet them: too weak, they muster; %zu peasants fled\n", gameObj->id, now, t.enemies.size(), all.size(), fled);
						continue;
					}
				}
				// The enemy at the door and stronger than every soldier there is (WKB_MINTUNE doorFlee=0
				// off): the peasants at their work within 50 m of an enemy run 60 m straight away from it
				// (not those turning militia). The muster's flight above had no word for this case: on
				// Lakes Plus 2021's 52 militia stood 40 m from Belisar's palace at minute 19, 48 peasants
				// became militia and stood, and the other 30, building and repairing among the enemy,
				// died in 40 s; the economy never came back. Once away they idle, and get work again.
				else if (Ministry::Tune("doorFlee", 1.0f) > 0.0f) {
					std::vector<ServerGameObject*> every = meeting;
					every.insert(every.end(), available.begin(), available.end());
					static int moveCommand = -2;
					static uint64_t of = 0;
					if (of != gs->serial) {
						of = gs->serial;
						moveCommand = gs->commands.names.getIndex("Move");
					}
					size_t ran = 0;
					if (moveCommand >= 0 && Strength(every, t.enemies) < Strength(t.enemies, every))
						for (const auto& [type, children] : gameObj->children)
							for (CommonGameObject* c : children) {
								auto* p = (ServerGameObject*)c;
								if (p->deleted || !IsPeasant(p) || !p->isInteractable())
									continue;
								if (Order* o = p->orderConfig.getCurrentOrder(); o && o->blueprint && strstr(gs->orders.getString(o->blueprint->bpid).c_str(), "Militia"))
									continue;
								ServerGameObject* e = NearestEnemy(t.enemies, p->position);
								if (!e || (e->position - p->position).sqlen2xz() >= 50.0f * 50.0f)
									continue;
								Vector3 away = (p->position - e->position).normal2xz();
								if (away.x == 0.0f && away.z == 0.0f)
									away = Vector3(1, 0, 0);
								const Vector3 to = p->position + away * 60.0f;
								gs->commands[moveCommand].execute(p, nullptr, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, to);
								peasantsFled++;
								ran++;
							}
					if (ran && getenv("WKB_TRACE_WAR"))
						printf("WAR player %u t=%.0f: %zu enemies at the palace door, stronger: %zu peasants ran\n", gameObj->id, now, t.enemies.size(), ran);
				}
			}
		}
		std::stable_sort(available.begin(), available.end(), [&](ServerGameObject* a, ServerGameObject* b) {
			return (a->position - t.place.at).sqlen2xz() < (b->position - t.place.at).sqlen2xz(); });
		std::vector<ServerGameObject*> sent = meeting;
		size_t used = 0;
		while (used < available.size() && (t.place.palace ? !onlyGathered || gatheredAt(available[used]) : Strength(sent, t.enemies) < 1.5f * Strength(t.enemies, sent))) {
			// away from the palace, only soldiers that can get there soon (500 m)
			if (!t.place.palace && (available[used]->position - t.place.at).sqlen2xz() > 500.0f * 500.0f)
				break;
			sent.push_back(available[used++]);
		}
		if (!t.place.palace && Strength(sent, t.enemies) < 0.8f * Strength(t.enemies, sent)) {
			// no help that would win: the peasants there walk home
			for (const auto& [type, children] : gameObj->children)
				for (CommonGameObject* c : children)
					if (IsPeasant((ServerGameObject*)c) && (c->position - t.place.at).sqlen2xz() < 50.0f * 50.0f && g_items.moveHome >= 0) {
						gs->orderAssignments[g_items.moveHome].assignTo((ServerGameObject*)c, &ctx, gameObj);
						peasantsFled++;
					}
			continue;
		}
		if (!used)
			continue;
		ServerGameObject* army = force ? srv->findObject(force->army) : nullptr;
		if (!army || army->deleted) {
			army = srv->spawnObject(armyBp, gameObj, t.place.at, Vector3(0, 0, 0));
			if (!army)
				continue;
			warDefences.push_back({ army->id, t.place.at, t.place.radius, -1.0f });
		}
		for (size_t i = 0; i < used; i++) {
			ServerGameObject* u = available[i];
			weatherRelease(u->id);
			u->setParent(army);
			if (ServerGameObject* e = NearestEnemy(t.enemies, u->position))
				AIAttack(u, e);
			busy.insert(u);
		}
		available.erase(available.begin(), available.begin() + used);
		warThreats++;
		warDefenders += (int)used;
		if (getenv("WKB_TRACE_WAR"))
			printf("WAR player %u t=%.0f: %zu enemies at (%.0f,%.0f)%s, %zu defenders sent\n", gameObj->id, now, t.enemies.size(), t.place.at.x, t.place.at.z,
				t.place.palace ? " (palace)" : "", used);
	}
	// soldiers defend, not the peasants: no militia while there are soldiers to send (with the
	// ministry AI's War defending, its Labour & Population decides: it allows militia only in an
	// emergency, and this switched it back on every 3 s while the missions were out; with this layer
	// defending, against several rivals, this rule again)
	if (const int noMilitia = gs->items.names.getIndex("Cannot Use Militia"); noMilitia >= 0 && (!ministryWaves || !ministryDefence || (Ministry::MinOff() & 512)) && !ministryMilitia)
		gameObj->setItem(noMilitia, (available.size() + busy.size() >= 5) ? 1.0f : 0.0f);

	// ---- The waves out ----
	// (by its members: the scripts' "Remove if no Subordinates" removes a wave's army once its
	// units are in formations, and the units end up straight under the player)
	for (auto it = warWaves.begin(); it != warWaves.end();) {
		ServerGameObject* army = srv->findObject(it->army);
		if (army && army->deleted)
			army = nullptr;
		std::vector<ServerGameObject*> units;
		for (uint32_t id : it->members)
			if (ServerGameObject* u = srv->findObject(id); u && !u->deleted && u->getParent() != home && !busy.count(u))
				units.push_back(u);
		if (units.empty()) {
			if (army && !army->deleted)
				srv->deleteObject(army);
			it = warWaves.erase(it);
			continue;
		}
		Vector3 centre;
		for (ServerGameObject* u : units)
			centre += u->position;
		centre = centre / (float)units.size();
		const std::vector<ServerGameObject*> around = EnemiesNear(gameObj, centre, 70.0f, true);
		if (getenv("WKB_TRACE_WAR") && (int)now % 30 < 3) {
			size_t direct = 0, idle = 0;
			for (ServerGameObject* u : units) {
				direct += u->getParent() == army;
				idle += !u->orderConfig.getCurrentOrder();
			}
			printf("WAR player %u t=%.0f: wave %u: %zu of %zu units (%zu direct, %zu idle), %zu enemies around, at (%.0f,%.0f)\n", gameObj->id, now, it->army, units.size(), it->size,
				direct, idle, around.size(), centre.x, centre.z);
		}
		// losing: home
		if (!around.empty() && units.size() < it->size * 0.4f && Strength(units, around) < 0.5f * Strength(around, units)) {
			for (ServerGameObject* u : units)
				sendHome(u);
			warRetreats++;
			it = warWaves.erase(it);
			continue;
		}
		ServerGameObject* target = srv->findObject(it->target);
		if (!target || target->deleted) {
			// on to the nearest enemy building within 250 m, else the next palace
			target = nullptr;
			float best = 250.0f * 250.0f;
			NNSearch search;
			search.start(srv, centre, 250.0f);
			while (ServerGameObject* o = (ServerGameObject*)search.next())
				if (!o->deleted && o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && IsEnemy(gameObj, o)) {
					const float d = (o->position - centre).sqlen2xz();
					if (d < best) {
						best = d;
						target = o;
					}
				}
			if (!target && palaceFinder >= 0) {
				const int focus = gs->objectFinderDefinitions.names.getIndex("All Random Enemy Palaces");
				SrvScriptContext hctx{ srv, home };
				target = focus >= 0 ? (ServerGameObject*)gs->objectFinderDefinitions[focus]->getFirst(&hctx) : nullptr;
			}
			if (!target) {
				for (ServerGameObject* u : units)
					sendHome(u);
				it = warWaves.erase(it);
				continue;
			}
			it->target = target->id;
			warRetargets++;
		}
		// the soldiers met first, within 30 m of each unit (formations march on by themselves; the
		// wave's centre, with stragglers, was seldom near the enemies: no unit ever engaged)
		for (ServerGameObject* u : units) {
			if ((u->getParent() && u->getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) || weatherHolds(u->id))
				continue;
			const std::vector<ServerGameObject*> soldiers = EnemiesNear(gameObj, u->position, 30.0f, false);
			ServerGameObject* tg = targetOf(u);
			static const bool soldiersOnly = getenv("WKB_FIGHTING_SOLDIERS") != nullptr;
			if (!soldiers.empty() && (!tg || !(soldiersOnly ? IsSoldier(tg) : IsFighter(tg)) || !::IsEnemy(gameObj, tg))) {
				if (ServerGameObject* e = NearestEnemy(soldiers, u->position)) {
					AIAttack(u, e);
					warEngaged++;
				}
			}
			else if (soldiers.empty() && !tg)
				AIAttack(u, target);
			else if (soldiers.empty() && tg && tg->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && !u->movement.isMoving()) {
				// standing out of reach of its building (a palace walled in: waves stood at the
				// human's palisade for minutes and did no damage): the nearest enemy building
				// within 60 m instead, a wall or gate in the way
				const float reach = 25.0f + std::min(Item(u, g_items.range), 60.0f);
				if ((tg->position - u->position).sqlen2xz() > reach * reach) {
					ServerGameObject* nearest = nullptr;
					float best = 60.0f * 60.0f;
					NNSearch search;
					search.start(srv, u->position, 60.0f);
					while (ServerGameObject* o = (ServerGameObject*)search.next())
						if (o != tg && !o->deleted && o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && IsEnemy(gameObj, o)) {
							const float d = (o->position - u->position).sqlen2xz();
							if (d < best) {
								best = d;
								nearest = o;
							}
						}
					if (nearest) {
						AIAttack(u, nearest);
						warBreaches++;
					}
				}
			}
		}
		++it;
	}

	// ---- A new wave ----
	// (not with the ministry AI: its strategist and Generals send the attacks, as missions)
	if (ministryWaves)
		return;
	const int popItem = gs->items.names.getIndex("Total Population Count");
	const float popLimit = popItem >= 0 ? gameObj->getItem(popItem) : 200.0f;
	const int cap = srv->aiAttackWave > 0 ? srv->aiAttackWave : 50;
	const int size = std::clamp((int)(popLimit * 0.15f), 12, std::max(12, cap));
	const bool striking = counterPlayer && now <= counterUntil;
	const bool overdue = lastWarWave >= 0.0f ? now - lastWarWave > 240.0f : now > 600.0f;
	const size_t keep = weatherKeep(available.size(), std::max<size_t>(6, available.size() / 5));
	if (getenv("WKB_TRACE_WAR") && (int)now % 60 < 3)
		printf("WAR player %u t=%.0f: pool %zu, available %zu, busy %zu, keep %zu, wave size %d, at the palace %d%s%s\n", gameObj->id, now, pool.size(), available.size(), busy.size(),
			keep, size, atPalace, overdue ? ", overdue" : "", striking ? ", striking back" : "");
	// enemies at the palace: no wave while they outnumber its defenders (a neighbour's soldiers were
	// at Saint Jane's palace for 15 minutes on end, 18 defenders on them and 71 more idle at home)
	size_t defendingPalace = 0;
	if (palace)
		for (const WarDefence& d : warDefences)
			if ((d.at - palace->position).sqlen2xz() < 100.0f * 100.0f)
				defendingPalace += unitsOf(srv->findObject(d.army)).size();
	if (atPalace >= 3 && (size_t)atPalace > defendingPalace)
		return;
	if (available.size() <= keep)
		return;
	const size_t going = available.size() - keep;
	if (!((int)going >= size || ((overdue || striking) && (int)going >= std::max(8, size / 2))))
		return;
	// the target: the enemy who attacked (the grudge the focused attacks go for), or the focused one
	if (striking) {
		grudgePlayer = counterPlayer;
		grudgeTime = now;
	}
	const int focus = gs->objectFinderDefinitions.names.getIndex("All Random Enemy Palaces");
	SrvScriptContext hctx{ srv, home };
	ServerGameObject* target = nullptr;
	// every other wave goes for a human enemy's palace, the nearest (3 seeds on Tribes Unite: the
	// nearest-enemy rule sent most waves at a neighbouring AI, and in 2 of 3 games a single wave
	// reached the idle human in 30 minutes)
	if (!striking && !lastWaveAtHuman)
		target = NearestHumanPalace(gameObj, base);
	if (!target)
		target = focus >= 0 ? (ServerGameObject*)gs->objectFinderDefinitions[focus]->getFirst(&hctx) : nullptr;
	if (!target)
		return;
	// the weather may say wait: harmful cold or heat, the thaw, the coming night (AIWeather.cpp)
	if (weatherHoldsWave(base, target, striking))
		return;
	// the nearest to home stay
	std::stable_sort(available.begin(), available.end(), [&](ServerGameObject* a, ServerGameObject* b) {
		return (a->position - base).sqlen2xz() < (b->position - base).sqlen2xz(); });
	std::vector<ServerGameObject*> members(available.begin() + keep, available.end());
	for (ServerGameObject* u : members)
		weatherRelease(u->id);
	if (ServerGameObject* army = launchWave(members, target, home)) {
		weatherWaveSent();
		ServerGameObject* owner = target->getPlayer();
		std::vector<uint32_t> ids;
		for (ServerGameObject* u : members)
			ids.push_back(u->id);
		warWaves.push_back({ army->id, target->id, owner ? owner->id : 0u, members.size(), std::move(ids) });
		lastWarWave = now;
		lastWaveAtHuman = owner && IsHuman(owner);
		warWavesSent++;
		warWaveUnits += (int)members.size();
		if (striking) {
			warCounters++;
			counterPlayer = 0;
		}
		if (getenv("WKB_TRACE_WAR"))
			printf("WAR player %u t=%.0f: wave of %zu at %s#%u of player %u%s\n", gameObj->id, now, members.size(), target->blueprint->name.c_str(), target->id,
				owner ? owner->id : 0u, striking ? " (striking back)" : "");
	}
}

// A Lua AI's allocator: Lua's own (lauxlib's l_alloc) with a cap. A state made with it by
// lua_newstate has the string hash seed 0: luaL_newstate's (luaL_makeseed) comes from the time and
// memory addresses, so the order next gives a table's string keys in (and the saved state's)
// differed from run to run and between peers. ud: the state's bytes in use (a size_t), or null.
// Over LUA_AI_MEMORY a growth fails ("not enough memory", an error in the script): the same on
// every peer, where a computer's own memory running out was not.
static constexpr size_t LUA_AI_MEMORY = 256u << 20;
void* LuaAIAlloc(void* ud, void* ptr, size_t osize, size_t nsize)
{
	size_t* used = (size_t*)ud;
	const size_t old = ptr ? osize : 0; // (without ptr, osize is the new object's type)
	if (nsize == 0) {
		free(ptr);
		if (used)
			*used -= old;
		return nullptr;
	}
	if (used && nsize > old && *used - old + nsize > LUA_AI_MEMORY)
		return nullptr;
	void* p = realloc(ptr, nsize);
	if (p && used)
		*used = *used - old + nsize;
	return p;
}

void LuaAIBudget(lua_State* L); // (below)

// While a Lua AI's saveState, loadState or census runs: on one computer only (a save, a late guest's
// snapshot made by the host, the guest's load), so they may only read. math.random and the ai
// functions that change the game stop them with an error (a draw or an order there split the peers).
static bool g_luaAIReadOnly = false;
struct LuaAIReadOnly {
	const bool was = g_luaAIReadOnly;
	LuaAIReadOnly() { g_luaAIReadOnly = true; }
	~LuaAIReadOnly() { g_luaAIReadOnly = was; }
};

// ---- Lua AIs ----
// An AI player can be steered by a Lua script, LuaAI\<name>.lua (redata's, or a mod's: a mod's copy
// replaces redata's, and mods add their own), chosen per AI position in the lobby
// (Server::aiScripts). The Kingmaker scripts still plan its economy, buildings and armies' types;
// the Lua AI decides what the aggressive and advanced AI do in C++: when and where to attack, how
// to defend, when to come home. Each AI player has its own Lua state; its "think(ai)" runs every
// AI_INTERVAL seconds of game time (3 if the script doesn't set it). The state has Lua's base,
// math, string and table libraries without file access; math.random is the game's random
// numbers, pairs goes through the keys in order (numbers, then strings, then false and true; a
// table as a key is refused) and table.sort is stable, so that a game plays the same again from
// its recording and on every peer. math.sin, cos, exp, log... and math.pow are DetMath.h's (x ^ y is the C library's pow);
// the string hash's seed is fixed and tostring gives no addresses; each call may run 20 million
// instructions (LuaAIStepHook), the state may hold 256 MB (LuaAIAlloc). The "ai" table (LuaAIApi below):
// objects are their ids; a list of them is an array.
struct LuaAIState {
	size_t memory = 0; // (LuaAIAlloc's count, before the state it counts)
	sol::state lua{ sol::default_at_panic, LuaAIAlloc, &memory };
	bool ok = false;
	std::string name;
};

namespace {
	// a place or radius from a script: finite, within a million metres (NaN or a huge number cast to a
	// tile or cell index differs between x86 and ARM, and indexed outside the grids)
	bool LuaPlace(float x, float z)
	{
		return std::isfinite(x) && std::isfinite(z) && std::fabs(x) < 1e6f && std::fabs(z) < 1e6f;
	}
	bool LuaRadius(float& r)
	{
		if (!(r >= 0.0f)) // (NaN, negative)
			return false;
		r = std::min(r, 4000.0f); // (infinity too)
		return true;
	}

	sol::table IdList(sol::state_view lua, const std::vector<ServerGameObject*>& objects)
	{
		sol::table t = lua.create_table((int)objects.size(), 0);
		int i = 1;
		for (ServerGameObject* o : objects)
			t[i++] = o->id;
		return t;
	}

	std::vector<ServerGameObject*> Objects(sol::optional<sol::table> ids)
	{
		std::vector<ServerGameObject*> list;
		if (!ids)
			return list;
		for (size_t i = 1; i <= ids->size(); i++) {
			const sol::optional<uint32_t> id = (*ids)[i];
			if (id)
				if (ServerGameObject* o = Server::instance->findObject(*id); o && !o->deleted)
					list.push_back(o);
		}
		return list;
	}

	// table.sort as a stable merge sort: Lua's own is a quicksort that picks its pivot for arrays
	// over 100 from clock() and time(), so the order of equal elements (a comparator's ties) differed
	// between a game and its replay, and between lockstep peers. Equal elements keep their order.
	// pairs in key order: numbers ascending, then strings, then false and true; a table or function as a key an error
// tostring and string.format: no addresses
	const char* g_sortedPairs = R"lua(
local function stableSort(t, lt)
	local n = #t
	if n < 2 then return end
	lt = lt or function(a, b) return a < b end
	local a, b = {}, {}
	for i = 1, n do a[i] = t[i] end
	local width = 1
	while width < n do
		local i = 1
		while i <= n do
			local mid, hi = i + width, i + 2 * width
			if mid > n + 1 then mid = n + 1 end
			if hi > n + 1 then hi = n + 1 end
			local l, r, k = i, mid, i
			while l < mid and r < hi do
				if lt(a[r], a[l]) then b[k] = a[r]; r = r + 1 else b[k] = a[l]; l = l + 1 end
				k = k + 1
			end
			while l < mid do b[k] = a[l]; l = l + 1; k = k + 1 end
			while r < hi do b[k] = a[r]; r = r + 1; k = k + 1 end
			i = hi
		end
		a, b = b, a
		width = width * 2
	end
	for i = 1, n do t[i] = a[i] end
end
table.sort = stableSort
-- tostring of a table, function... is its address: "table: #3" instead, numbered as first seen
-- (with a __tostring or __name, Lua's own). string.format's %s the same; its %p refused
local rawtostring, getmetatable, rawget, setmetatable, error = tostring, getmetatable, rawget, setmetatable, error
local ids, idCount = setmetatable({}, { __mode = "k" }), 0
function tostring(v)
	local t = type(v)
	if t == "table" or t == "function" or t == "userdata" or t == "thread" then
		local mt = getmetatable(v)
		if not (type(mt) == "table" and (rawget(mt, "__tostring") or rawget(mt, "__name"))) then
			local id = ids[v]
			if not id then
				idCount = idCount + 1
				id = idCount
				ids[v] = id
			end
			return t .. ": #" .. id
		end
	end
	return rawtostring(v)
end
local format, find, gsub, select, pack, unpack = string.format, string.find, string.gsub, select, table.pack, table.unpack
function string.format(f, ...)
	if find(gsub(f, "%%%%", ""), "%%[-+ #0]*%d*%.?%d*p") then
		error("string.format: %p (an address) is not the same on every computer", 2)
	end
	local args = pack(...)
	for i = 1, args.n do
		local t = type(args[i])
		if t == "table" or t == "function" or t == "userdata" or t == "thread" then args[i] = tostring(args[i]) end
	end
	return format(f, unpack(args, 1, args.n))
end
local next, sort = next, stableSort
function pairs(t)
	local keys, hasFalse, hasTrue = {}, false, false
	for k in next, t do
		local kt = type(k)
		if kt == "number" or kt == "string" then keys[#keys + 1] = k
		elseif k == false then hasFalse = true
		elseif k == true then hasTrue = true
		else
			-- (next gives a table's or a function's keys in the order of their addresses: another
			-- on every computer and in a replay)
			error("pairs over a table with a " .. kt .. " as a key: its order isn't the same on every computer (use numbers or strings as keys)", 2)
		end
	end
	sort(keys, function(a, b)
		local ta, tb = type(a), type(b)
		if ta ~= tb then return ta == "number" end
		return a < b
	end)
	if hasFalse then keys[#keys + 1] = false end
	if hasTrue then keys[#keys + 1] = true end
	local i = 0
	return function()
		i = i + 1
		local k = keys[i]
		if k ~= nil then return k, t[k] end
	end, t, nil
end
)lua";
}

std::vector<std::string> ListLuaAIs()
{
	std::vector<std::string> names;
	std::unique_ptr<std::vector<std::string>> files(ListFiles("LuaAI"));
	// and redata's (ListFiles has the archives, mods and saved folders, not redata: the bundled
	// Advanced was missing from the lobby, whose Lua AI button then did nothing)
	std::error_code ec;
	for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path("redata") / "LuaAI", ec))
		if (entry.is_regular_file(ec))
			files->push_back(PathToUtf8(entry.path().filename()));
	if (files)
		for (const std::string& f : *files)
			if (f.size() > 4 && StrCICompare(f.substr(f.size() - 4), ".lua") == 0)
				names.push_back(f.substr(0, f.size() - 4));
	std::sort(names.begin(), names.end(), [](const std::string& a, const std::string& b) { return StrCICompare(a, b) < 0; });
	names.erase(std::unique(names.begin(), names.end(), [](const std::string& a, const std::string& b) { return StrCICompare(a, b) == 0; }), names.end());
	return names;
}

std::string LuaAIPath(const std::string& name)
{
	return "LuaAI\\" + name + ".lua";
}

namespace {
	// a Lua value as JSON: booleans, integers and floats (apart; an infinity or NaN {"n": "inf"}), strings; a table as
	// {"t": [[key, value]...]} (its keys of any of those kinds). Anything else: false
	bool LuaToJson(lua_State* L, int index, nlohmann::json& out, int depth)
	{
		index = lua_absindex(L, index);
		switch (lua_type(L, index)) {
		case LUA_TBOOLEAN: out = lua_toboolean(L, index) != 0; return true;
		case LUA_TNUMBER:
			if (lua_isinteger(L, index))
				out = (int64_t)lua_tointeger(L, index);
			else if (const double d = (double)lua_tonumber(L, index); std::isfinite(d))
				out = d;
			else // (JSON has no infinity or NaN: dump wrote null, and math.huge came back nil)
				out = { { "n", std::isnan(d) ? "nan" : d > 0.0 ? "inf" : "-inf" } };
			return true;
		case LUA_TSTRING: { size_t n = 0; const char* s = lua_tolstring(L, index, &n); out = std::string(s, n); return true; }
		case LUA_TTABLE: {
			if (depth > 32)
				return false;
			nlohmann::json list = nlohmann::json::array();
			lua_pushnil(L);
			while (lua_next(L, index)) {
				nlohmann::json k, v;
				const bool ok = LuaToJson(L, -2, k, depth + 1) && LuaToJson(L, -1, v, depth + 1);
				lua_pop(L, 1);
				if (!ok) {
					lua_pop(L, 1);
					return false;
				}
				list.push_back({ k, v });
			}
			// in key order (next's depends on the table's history: a loaded game's state saved again
			// had its keys in another order): numbers, strings, booleans, then tables as next gave them
			auto nonFinite = [](const nlohmann::json& k) { return k.is_object() && k.contains("n"); };
			auto number = [&](const nlohmann::json& k) { return nonFinite(k) ? (k["n"] == "-inf" ? -HUGE_VAL : HUGE_VAL) : k.get<double>(); };
			auto rank = [&](const nlohmann::json& k) { return k.is_number() || nonFinite(k) ? 0 : k.is_string() ? 1 : k.is_boolean() ? 2 : 3; };
			std::stable_sort(list.begin(), list.end(), [&](const nlohmann::json& a, const nlohmann::json& b) {
				const nlohmann::json &ka = a[0], &kb = b[0];
				if (rank(ka) != rank(kb))
					return rank(ka) < rank(kb);
				if (rank(ka) == 0)
					return number(ka) < number(kb);
				if (ka.is_string())
					return ka.get_ref<const std::string&>() < kb.get_ref<const std::string&>();
				if (ka.is_boolean())
					return !ka.get<bool>() && kb.get<bool>();
				return false;
			});
			out = { { "t", list } };
			return true;
		}
		default: return false;
		}
	}
	void JsonToLua(lua_State* L, const nlohmann::json& j)
	{
		if (j.is_boolean()) lua_pushboolean(L, j.get<bool>());
		else if (j.is_number_integer()) lua_pushinteger(L, (lua_Integer)j.get<int64_t>());
		else if (j.is_number()) lua_pushnumber(L, j.get<double>());
		else if (j.is_string()) { const std::string s = j.get<std::string>(); lua_pushlstring(L, s.data(), s.size()); }
		else if (j.is_object() && j.contains("n") && j["n"].is_string()) {
			const std::string& n = j["n"].get_ref<const std::string&>();
			lua_pushnumber(L, n == "inf" ? HUGE_VAL : n == "-inf" ? -HUGE_VAL : std::numeric_limits<double>::quiet_NaN());
		}
		else if (j.is_object() && j.contains("t") && j["t"].is_array()) {
			lua_createtable(L, 0, (int)j["t"].size());
			for (const auto& kv : j["t"]) {
				if (!kv.is_array() || kv.size() != 2)
					continue;
				JsonToLua(L, kv[0]);
				JsonToLua(L, kv[1]);
				lua_rawset(L, -3);
			}
		}
		else lua_pushnil(L);
	}
}

// the value at the top of L as a save writes it and back (a load's), in its place; the JSON text (test 142's)
std::string LuaAISaveRoundTrip(lua_State* L)
{
	nlohmann::json j;
	if (!LuaToJson(L, -1, j, 0))
		return std::string();
	const std::string text = j.dump();
	lua_pop(L, 1);
	JsonToLua(L, nlohmann::json::parse(text));
	return text;
}

std::string AIController::luaStateText(bool* saveable)
{
	if (saveable)
		*saveable = true;
	// a loaded game's state not taken up yet (luaActive, at its first think): as loaded (a game
	// saved again before its first step had lost its Lua AIs' waves and counts)
	if (!luaPendingState.empty())
		return luaPendingState;
	if (!luaAI || !luaAI->ok)
		return std::string();
	sol::state& lua = luaAI->lua;
	sol::protected_function save = lua["saveState"];
	const bool both = save.valid() && sol::protected_function(lua["loadState"]).valid();
	if (saveable)
		*saveable = both;
	if (!both)
		return std::string();
	lua_State* L = lua.lua_state();
	const int top = lua_gettop(L);
	std::string text;
	LuaAIBudget(L);
	const LuaAIReadOnly readOnly;
	sol::protected_function_result r = save();
	if (r.valid() && r.return_count() >= 1) {
		r.get<sol::object>(0).push(L);
		nlohmann::json j;
		if (LuaToJson(L, -1, j, 0))
			text = j.dump();
		else {
			printf("Lua AI %s for player %u: saveState gave a value a save can't keep (numbers, strings, booleans and tables only)\n",
				luaAI->name.c_str(), gameObj->id);
			if (saveable)
				*saveable = false;
		}
	}
	else {
		if (!r.valid()) {
			sol::error err = r;
			printf("Lua AI %s for player %u: saveState: %s\n", luaAI->name.c_str(), gameObj->id, err.what());
		}
		if (saveable)
			*saveable = false;
	}
	lua_settop(L, top);
	return text;
}

bool AIController::luaActive()
{
	Server* srv = Server::instance;
	if (!srv->aggressiveAI)
		return false;
	auto it = srv->aiScripts.find(gameObj->id);
	if (it == srv->aiScripts.end() || it->second.empty())
		return false;
	if (!luaAI || luaAI->name != it->second) {
		// a loaded game's: the script started again, then its next think as saved (also without
		// saveState: a loaded game thought at once and its thinks came at other times), stopped if it
		// had stopped after 10 errors (it came back after a load) and its state as saved
		const float thinkAt = nextLuaThink;
		startLuaAI(it->second);
		nextLuaThink = thinkAt;
		if (luaAI && luaErrors >= 10)
			luaAI->ok = false;
		if (!luaPendingState.empty() && luaAI && luaAI->ok) {
			const nlohmann::json j = NetJson::Parse(luaPendingState, NetJson::MAX_FILE_DEPTH);
			sol::state& lua = luaAI->lua;
			sol::protected_function load = lua["loadState"];
			if (!j.is_discarded() && load.valid()) {
				lua_State* L = lua.lua_state();
				JsonToLua(L, j);
				sol::object state(L, -1);
				lua_pop(L, 1);
				LuaAIBudget(L);
				const LuaAIReadOnly readOnly;
				sol::protected_function_result r = load(state);
				if (!r.valid()) {
					sol::error err = r;
					printf("Lua AI %s for player %u: its state not loaded: %s\n", luaAI->name.c_str(), gameObj->id, err.what());
				}
			}
		}
		luaPendingState.clear();
	}
	return luaAI && luaAI->ok;
}

// A Lua AI's call into its script (loading it, think, saveState, loadState, census) may run
// LUA_AI_STEPS VM instructions; then it stops with an error (a script stuck in a loop froze the
// game). Counted in thousands in the state's extra space by a count hook: the same count on every
// system, so every peer stops it at the same instruction.
static constexpr uintptr_t LUA_AI_STEPS = 20000000;
static void LuaAIStepHook(lua_State* L, lua_Debug*)
{
	uintptr_t& thousands = *(uintptr_t*)lua_getextraspace(L);
	if (++thousands > LUA_AI_STEPS / 1000) {
		thousands = 0;
		luaL_error(L, "ran %d million instructions without returning (stopped)", (int)(LUA_AI_STEPS / 1000000));
	}
}

// before each call into a Lua AI's script: its whole budget again. The hook set again too: that
// starts Lua's count to the next hook over (it went on from the last call, which a host's extra
// saveState had moved: a script over its budget stopped a few instructions apart on the peers)
void LuaAIBudget(lua_State* L)
{
	*(uintptr_t*)lua_getextraspace(L) = 0;
	lua_sethook(L, LuaAIStepHook, LUA_MASKCOUNT, 1000);
}

// a Lua AI's libraries, made the same on every system and in a replay (test.cpp's Test_LuaAISandbox too)
void LuaAISandbox(sol::state& lua)
{
	LuaAIBudget(lua.lua_state());
	lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::table);
	for (const char* unsafe : { "dofile", "loadfile", "load", "require", "collectgarbage" })
		lua[unsafe] = sol::lua_nil;
	lua["math"]["random"] = [](sol::optional<int> a, sol::optional<int> b) -> double {
		if (g_luaAIReadOnly)
			throw sol::error("math.random in saveState, loadState or census (they run on one computer only: they may only read)");
		if (!a)
			return (double)SimRand() / (double)SIM_RAND_MAX;
		const int lo = b ? *a : 1, hi = b ? *b : *a;
		return hi < lo ? lo : lo + (int)(SimRand() % (uint32_t)(hi - lo + 1));
	};
	lua["math"]["randomseed"] = []() {};
	// the C library's sin, exp, log... differ by platform (a lockstep game's peers must get the
	// same bits): the deterministic ones (DetMath.h). (The ^ operator still has the C library's pow.)
	lua["math"]["sin"] = [](double x) { return dm::sin(x); };
	lua["math"]["cos"] = [](double x) { return dm::cos(x); };
	lua["math"]["tan"] = [](double x) { return dm::tan(x); };
	lua["math"]["asin"] = [](double x) { return dm::asin(x); };
	lua["math"]["acos"] = [](double x) { return dm::acos(x); };
	lua["math"]["atan"] = [](double y, sol::optional<double> x) { return dm::atan2(y, x.value_or(1.0)); };
	lua["math"]["exp"] = [](double x) { return dm::exp(x); };
	lua["math"]["log"] = [](double x, sol::optional<double> base) { return base ? dm::log(x) / dm::log(*base) : dm::log(x); };
	// (x ^ y can't be changed without Lua's own source: math.pow(x, y) is the same on every system)
	// (whole powers by squaring and a half by sqrt: exact where they can be, 2 ^ 10 is 1024; the IEEE
	// operations alone, so the same everywhere. The rest DetMath.h's exp(y log x).)
	lua["math"]["pow"] = [](double x, double y) {
		if (y == 0.5 && x >= 0.0)
			return std::sqrt(x);
		if (std::floor(y) == y && std::fabs(y) <= 1024.0) {
			double r = 1.0, b = x;
			for (unsigned n = (unsigned)std::fabs(y); n; n >>= 1, b *= b)
				if (n & 1)
					r *= b;
			return y < 0.0 ? 1.0 / r : r;
		}
		return dm::pow(x, y);
	};
	lua.safe_script(g_sortedPairs);
}

void AIController::startLuaAI(const std::string& name)
{
	luaAI = std::make_shared<LuaAIState>();
	luaAI->name = name;
	sol::state& lua = luaAI->lua;
	LuaAISandbox(lua);

	const uint32_t me = gameObj->id;
	auto player = [me]() { return Server::instance->findObject(me); };
	sol::table ai = lua.create_named_table("ai");
	ai["id"] = me;
	ai.set_function("time", []() { return Server::instance->timeManager.currentTime; });
	ai.set_function("log", [me](const std::string& text) {
		if (getenv("WKB_TRACE_LUAAI"))
			printf("LUAAI player %u t=%.0f: %s\n", me, Server::instance->timeManager.currentTime, text.c_str());
	});
	ai.set_function("alive", [](uint32_t id) { ServerGameObject* o = Server::instance->findObject(id); return o && !o->deleted; });
	ai.set_function("position", [](uint32_t id) -> std::tuple<float, float> {
		ServerGameObject* o = Server::instance->findObject(id);
		return o ? std::make_tuple(o->position.x, o->position.z) : std::make_tuple(0.0f, 0.0f);
	});
	ai.set_function("unit", [](sol::this_state ts, uint32_t id) -> sol::object {
		ServerGameObject* o = Server::instance->findObject(id);
		sol::state_view lua(ts);
		if (!o || o->deleted)
			return sol::lua_nil;
		g_items.update(Server::instance->gameSet.get());
		sol::table t = lua.create_table();
		t["id"] = o->id;
		t["type"] = o->blueprint->name;
		t["class"] = ClassOf(o);
		t["soldier"] = IsSoldier(o);
		t["peasant"] = IsPeasant(o);
		t["building"] = o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING;
		t["hp"] = Item(o, g_items.hp);
		t["hpMax"] = Item(o, g_items.hpCap);
		t["melee"] = Item(o, g_items.h2h);
		t["missile"] = Item(o, g_items.missile);
		t["range"] = Item(o, g_items.range);
		t["armour"] = Item(o, g_items.armour);
		t["power"] = UnitPower(o);
		t["x"] = o->position.x;
		t["z"] = o->position.z;
		ServerGameObject* owner = o->getPlayer();
		t["owner"] = owner ? owner->id : 0;
		return t;
	});
	ai.set_function("item", [](uint32_t id, const std::string& name) {
		ServerGameObject* o = Server::instance->findObject(id);
		const int item = Server::instance->gameSet->items.names.getIndex(name);
		return o && item >= 0 ? o->getItem(item) : 0.0f;
	});
	// an item of this AI's player or one of its objects set (the scripts read many: "Cannot Use
	// Militia", "Defensive Mode", ...)
	ai.set_function("setItem", [player](uint32_t id, const std::string& name, float value) {
		ServerGameObject* p = player();
		ServerGameObject* o = Server::instance->findObject(id);
		const int item = Server::instance->gameSet->items.names.getIndex(name);
		if (p && o && !o->deleted && item >= 0 && (o == p || o->getPlayer() == p) && std::isfinite(value))
			o->setItem(item, value);
	});
	ai.set_function("enemies", [player](sol::this_state ts) {
		std::vector<ServerGameObject*> list;
		g_items.update(Server::instance->gameSet.get());
		if (ServerGameObject* p = player(); p && Server::instance->getLevel())
			for (const auto& [type, children] : Server::instance->getLevel()->children)
				if (type.bpClass() == Tags::GAMEOBJCLASS_PLAYER)
					for (CommonGameObject* c : children)
						if (c != p && !((ServerGameObject*)c)->deleted && g_items.enemyStatus >= 0 && Server::instance->getDiplomaticStatus(c, p) == g_items.enemyStatus)
							list.push_back((ServerGameObject*)c);
		return IdList(ts, list);
	});
	ai.set_function("palace", [player]() -> sol::optional<uint32_t> {
		ServerGameObject* p = player();
		const GameSet* gs = Server::instance->gameSet.get();
		const int finder = gs->objectFinderDefinitions.names.getIndex("Palace Building Of Player");
		if (!p || finder < 0)
			return sol::nullopt;
		SrvScriptContext ctx{ Server::instance, p };
		ServerGameObject* palace = (ServerGameObject*)gs->objectFinderDefinitions[finder]->getFirst(&ctx);
		return palace ? sol::optional<uint32_t>(palace->id) : sol::nullopt;
	});
	ai.set_function("towns", [player](sol::this_state ts, sol::optional<uint32_t> of) {
		sol::state_view lua(ts);
		g_items.update(Server::instance->gameSet.get());
		ServerGameObject* p = of ? Server::instance->findObject(*of) : player();
		sol::table list = lua.create_table();
		if (!p)
			return list;
		std::vector<ServerGameObject*> towns;
		CollectTowns(p, towns);
		int i = 1;
		for (ServerGameObject* town : towns) {
			const std::vector<ServerGameObject*> buildings = BuildingsOf(town);
			if (buildings.empty())
				continue;
			bool palace = false, village = false;
			for (ServerGameObject* b : buildings) {
				palace |= b->blueprint->name.find("Manor") != std::string::npos || b->blueprint->name.find("Palace") != std::string::npos;
				village |= Item(b, g_items.village) > 0.0f;
			}
			sol::table t = lua.create_table();
			t["id"] = town->id;
			t["x"] = town->position.x;
			t["z"] = town->position.z;
			t["palace"] = palace;
			t["village"] = village;
			t["buildings"] = IdList(ts, buildings);
			list[i++] = t;
		}
		return list;
	});
	ai.set_function("enemiesNear", [player](sol::this_state ts, float x, float z, float radius, sol::optional<bool> towers) {
		g_items.update(Server::instance->gameSet.get());
		ServerGameObject* p = LuaPlace(x, z) && LuaRadius(radius) ? player() : nullptr;
		return IdList(ts, p ? EnemiesNear(p, Vector3(x, 0, z), radius, towers.value_or(false)) : std::vector<ServerGameObject*>());
	});
	ai.set_function("buildingsNear", [player](sol::this_state ts, float x, float z, float radius) {
		std::vector<ServerGameObject*> list;
		ServerGameObject* p = player();
		if (!LuaPlace(x, z) || !LuaRadius(radius))
			return IdList(ts, list);
		g_items.update(Server::instance->gameSet.get());
		NNSearch search;
		search.start(Server::instance, Vector3(x, 0, z), radius);
		while (ServerGameObject* b = (ServerGameObject*)search.next())
			if (p && !b->deleted && b->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && IsEnemy(p, b)
				&& (b->position - Vector3(x, 0, z)).sqlen2xz() <= radius * radius)
				list.push_back(b);
		std::stable_sort(list.begin(), list.end(), [x, z](ServerGameObject* a, ServerGameObject* b) {
			return (a->position - Vector3(x, 0, z)).sqlen2xz() < (b->position - Vector3(x, 0, z)).sqlen2xz(); });
		return IdList(ts, list);
	});
	ai.set_function("peasants", [player](sol::this_state ts) {
		return IdList(ts, AIUtil::Peasants(player()));
	});
	// the soldiers at home (the defensive army), and the attacking armies with their units
	ai.set_function("home", [player](sol::this_state ts) {
		g_items.update(Server::instance->gameSet.get());
		ServerGameObject* p = player();
		return IdList(ts, p ? HomeSoldiers(p) : std::vector<ServerGameObject*>());
	});
	ai.set_function("armies", [player](sol::this_state ts) {
		sol::state_view lua(ts);
		std::vector<ServerGameObject*> armies;
		if (ServerGameObject* p = player())
			CollectArmies(p, armies);
		sol::table list = lua.create_table();
		int i = 1;
		for (ServerGameObject* a : armies)
			if (a->blueprint->name == "Kingmaker Attacking Army") {
				std::vector<ServerGameObject*> units;
				CollectUnits(a, units);
				sol::table t = lua.create_table();
				t["id"] = a->id;
				t["units"] = IdList(ts, units);
				list[i++] = t;
			}
		return list;
	});
	ai.set_function("strength", [](sol::table units, sol::table against) {
		g_items.update(Server::instance->gameSet.get());
		return Strength(Objects(units), Objects(against));
	});
	ai.set_function("defensiveMode", [player]() {
		g_items.update(Server::instance->gameSet.get());
		ServerGameObject* p = player();
		return p && g_items.defensiveMode >= 0 && p->getItem(g_items.defensiveMode) > 0.0f;
	});
	// orders: each unit attacks the target; home (into the defensive army, walking to the manor);
	// a wave (a new attacking army in formations, see AIController::launchWave): its army's id
	ai.set_function("attack", [](sol::table units, uint32_t target) {
		AIUtil::Attack(Objects(units), Server::instance->findObject(target));
	});
	ai.set_function("sendHome", [player](sol::table units) {
		AIUtil::SendHome(player(), Objects(units));
	});
	// units held at a place: moved into an army of the AI's own (the given one if it still
	// exists, else a new Kingmaker Attacking Army), out of the scripts' hands, walking there;
	// returns the army's id
	ai.set_function("hold", [player](sol::table units, float x, float z, sol::optional<uint32_t> armyId) -> sol::optional<uint32_t> {
		ServerGameObject* p = player();
		const GameSet* gs = Server::instance->gameSet.get();
		const GameObjBlueprint* armyBp = gs->findBlueprint(Tags::GAMEOBJCLASS_ARMY, "Kingmaker Attacking Army");
		if (!p || !armyBp || !LuaPlace(x, z))
			return sol::nullopt;
		ServerGameObject* army = armyId ? Server::instance->findObject(*armyId) : nullptr;
		if (!army || army->deleted || army->getPlayer() != p || army->blueprint->bpClass != Tags::GAMEOBJCLASS_ARMY)
			army = Server::instance->spawnObject(armyBp, p, Vector3(x, 0, z), Vector3(0, 0, 0));
		if (!army)
			return sol::nullopt;
		const std::vector<ServerGameObject*> held = Objects(units);
		if (getenv("WKB_TRACE_GATHER")) {
			size_t in = 0, near = 0;
			for (const auto& [type, children] : army->children)
				for (CommonGameObject* c : children)
					if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
						in++;
						near += (c->position - Vector3(x, 0, z)).sqlen2xz() < 40.0f * 40.0f;
					}
			printf("HOLD player %u army %u at (%.0f, %.0f): %zu of %zu held within 40 m, %zu more\n", p->id, army->id, x, z, near, in, held.size());
		}
		for (ServerGameObject* u : held)
			if (u->getParent() != army)
				u->setParent(army);
		AIController::moveUnitsTo(held, p, Vector3(x, 0, z));
		return army->id;
	});
	// the war layer (AIController::warUpdate): defence by soldiers everywhere, waves, striking
	// back; at most every 3 s whatever the calls
	ai.set_function("war", [player]() {
		if (ServerGameObject* p = player())
			p->aiController.warUpdate();
	});
	ai.set_function("launch", [player](sol::table units, uint32_t target) -> sol::optional<uint32_t> {
		ServerGameObject* army = AIUtil::Launch(player(), Objects(units), Server::instance->findObject(target));
		if (!army)
			return sol::nullopt;
		return army->id;
	});
	// training: this AI's idle buildings and the fighters each can train now (its "Spawn <type>"
	// command possible and waited for, and paid for), and an order to train one there; the soldier
	// is commissioned by the defensive army, as the scripts' own are
	ai.set_function("trainers", [player](sol::this_state ts) {
		sol::state_view lua(ts);
		sol::table list = lua.create_table();
		int i = 1;
		for (const auto& [b, names] : AIUtil::Trainers(player())) {
			sol::table types = lua.create_table();
			int n = 1;
			for (const std::string& name : names)
				types[n++] = name;
			sol::table t = lua.create_table();
			t["id"] = b->id;
			t["type"] = b->blueprint->name;
			t["types"] = types;
			list[i++] = t;
		}
		return list;
	});
	ai.set_function("train", [player](uint32_t building, const std::string& typeName) {
		ServerGameObject* p = player();
		const bool ok = AIUtil::Train(p, Server::instance->findObject(building), typeName);
		if (ok)
			p->aiController.trained++;
		return ok;
	});

	// The navy (Naval.h, "aiNaval"): what the map asks ("none", "shorter", "only", "unknown"), the
	// enemy across the sea, the shores, the dock, the ships and the ferries under way. The naval
	// layer builds the dock and ships on its own; it ferries armies of its own too unless the Lua
	// AI takes the helm (ai.navalHelm(true)) and sends its own (ai.ferry).
	ai.set_function("naval", [player](sol::this_state ts) -> sol::object {
		sol::state_view lua(ts);
		ServerGameObject* p = player();
		if (!p)
			return sol::make_object(lua, sol::lua_nil);
		const Naval::State& st = p->aiController.naval;
		static const char* needs[] = { "unknown", "none", "shorter", "only" };
		sol::table t = lua.create_table();
		t["need"] = needs[std::clamp((int)st.need + 1, 0, 3)];
		t["enemy"] = st.enemy;
		t["homeShore"] = lua.create_table_with("x", st.homeShore.x, "z", st.homeShore.z);
		t["enemyShore"] = lua.create_table_with("x", st.enemyShore.x, "z", st.enemyShore.z);
		t["dock"] = st.dock;
		t["helm"] = st.manual;
		sol::table transports = lua.create_table(), warships = lua.create_table(), ferries = lua.create_table();
		int nt = 1, nw = 1, nf = 1;
		for (ServerGameObject* s : Naval::Ships(p)) {
			if (Naval::IsTransport(s))
				transports[nt++] = s->id;
			else
				warships[nw++] = s->id;
		}
		static const char* states[] = { "boarding", "sailing", "landing", "ashore", "returning", "done" };
		for (const Naval::Ferry& f : st.ferries) {
			sol::table ft = lua.create_table();
			ft["id"] = f.id;
			ft["ship"] = f.ship;
			ft["state"] = states[f.state];
			ft["landed"] = f.landed;
			ft["target"] = f.target;
			ferries[nf++] = ft;
		}
		t["transports"] = transports;
		t["warships"] = warships;
		t["ferries"] = ferries;
		return sol::make_object(lua, t);
	});
	// the fighters free at home (the war layer's pool, as the naval layer takes its ferries' from):
	// those in the defensive army and the Co-ordinator, and the scripts' idle attackers near home
	ai.set_function("freeFighters", [player](sol::this_state ts) {
		ServerGameObject* p = player();
		ServerGameObject* palace = p ? AIUtil::Palace(p) : nullptr;
		std::vector<ServerGameObject*> list;
		if (p && palace)
			for (ServerGameObject* u : p->aiController.freeFighters(palace->position))
				if (!p->aiController.navalUnits.count(u->id))
					list.push_back(u);
		std::sort(list.begin(), list.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
		return IdList(ts, list);
	});
	ai.set_function("navalHelm", [player](bool helm) {
		if (ServerGameObject* p = player())
			p->aiController.naval.manual = helm;
	});
	// how many cogs and war boats the layer keeps (negative: its own numbers)
	ai.set_function("navalShips", [player](int transports, int warships) {
		if (ServerGameObject* p = player()) {
			// (negative: the layer's own numbers; at most 50, a count near INT_MAX overflowed the sums)
			p->aiController.naval.wantTransports = std::clamp(transports, -1, 50);
			p->aiController.naval.wantWarships = std::clamp(warships, -1, 50);
		}
	});
	// whether the unit can't walk to (x, z) but a ship could take it there
	ai.set_function("overseas", [player](uint32_t unit, float x, float z) {
		ServerGameObject* u = Server::instance->findObject(unit);
		return u && !u->deleted && LuaPlace(x, z) && Naval::Overseas(player(), u, Vector3(x, 0, z));
	});
	// the units ferried to the target (0: the place x, z): the ferry's id, nil when no ship is free;
	// once ashore they are the Lua AI's again (ai.ferryState(id) "ashore", "returning" or "done")
	ai.set_function("ferry", [player](sol::table units, uint32_t target, sol::optional<float> x, sol::optional<float> z) -> sol::optional<uint32_t> {
		ServerGameObject* t = target ? Server::instance->findObject(target) : nullptr;
		const Vector3 place = t ? t->position : Vector3(x.value_or(0.0f), 0, z.value_or(0.0f));
		if (!LuaPlace(place.x, place.z))
			return sol::nullopt;
		const uint32_t id = Naval::SendFerry(player(), Objects(units), t, place, Naval::Ferry::LUA);
		if (!id)
			return sol::nullopt;
		return id;
	});
	ai.set_function("ferryState", [player](uint32_t ferry) {
		static const char* states[] = { "boarding", "sailing", "landing", "ashore", "returning", "done" };
		const Naval::Ferry* f = Naval::FindFerry(player(), ferry);
		return std::string(f ? states[f->state] : "done");
	});

	// The ministry AI (Ministries.h), with "aiMinistries" on: this player's government, read and
	// steered from Lua. Nil or false without one.
	auto gov = [player]() -> Ministry::Government* {
		ServerGameObject* p = player();
		if (!p)
			return nullptr;
		auto& govs = Server::instance->ministries.governments;
		auto it = govs.find(p->id);
		return it == govs.end() ? nullptr : it->second.get();
	};
	// a report ("economy.gold", "intel.1030.power", "trust.1027", ...), and all of them
	ai.set_function("report", [gov](const std::string& key) -> sol::optional<double> {
		Ministry::Government* g = gov();
		if (!g || !g->board.reports.count(key))
			return sol::nullopt;
		return g->board.get(key);
	});
	ai.set_function("reports", [gov](sol::this_state ts) {
		sol::state_view lua(ts);
		sol::table t = lua.create_table();
		if (Ministry::Government* g = gov())
			for (const auto& [key, v] : g->board.reports)
				t[key] = v;
		return t;
	});
	// the missions: id, kind, state ("assembling", "out", "returning"), enemy, target, x, z, want, alive
	ai.set_function("missions", [gov](sol::this_state ts) {
		sol::state_view lua(ts);
		sol::table list = lua.create_table();
		if (Ministry::Government* g = gov()) {
			int i = 1;
			static const char* const states[] = { "assembling", "out", "returning" };
			for (Ministry::Mission& m : g->missions) {
				sol::table t = lua.create_table();
				t["id"] = m.id;
				t["kind"] = Ministry::Mission::KindName(m.kind);
				t["state"] = states[std::min<int>(m.state, 2)];
				t["enemy"] = m.enemy;
				t["target"] = m.target;
				t["x"] = m.tx;
				t["z"] = m.tz;
				t["want"] = m.want;
				t["alive"] = (int)g->alive(m).size();
				list[i++] = t;
			}
		}
		return list;
	});
	// a mission of the script's own: kind ("raze", "palace", "raid", "kill", "decoy", "scout"), the
	// target object, how many units; its id, nil if refused (no government, no target, no such kind)
	ai.set_function("giveMission", [gov](const std::string& kind, uint32_t target, int units) -> sol::optional<uint32_t> {
		Ministry::Government* g = gov();
		ServerGameObject* t = Server::instance->findObject(target);
		if (!g || !t || t->deleted || units <= 0)
			return sol::nullopt;
		Ministry::Mission m;
		int k = -1;
		for (int i = 0; i < Ministry::Mission::KIND_COUNT; i++)
			if (kind == Ministry::Mission::KindName(i))
				k = i;
		if (k < 0)
			return sol::nullopt;
		m.kind = (uint8_t)k;
		m.target = t->id;
		ServerGameObject* owner = t->getPlayer();
		m.enemy = owner ? owner->id : 0;
		m.tx = t->position.x;
		m.tz = t->position.z;
		m.want = units;
		m.goal = m.kind == Ministry::Mission::RAID ? 8 : m.kind == Ministry::Mission::RAZE ? 3 : m.kind == Ministry::Mission::KILL ? 10 : 1;
		m.maxLoss = m.kind == Ministry::Mission::DECOY ? 1.0f : 0.6f;
		m.duration = 60.0f;
		return Ministry::GiveMission(*g, m, "given by the Lua AI");
	});
	// a department's weight ("war", "economy", ...), and the trust in a player (below 0: a grudge)
	ai.set_function("setWeight", [gov](const std::string& dept, float w) {
		Ministry::Government* g = gov();
		const int d = Ministry::DeptFromName(dept);
		if (!g || d < 0 || !std::isfinite(w))
			return false;
		g->board.weights[d] = std::clamp(w, 0.0f, 10.0f);
		return true;
	});
	ai.set_function("trust", [gov](uint32_t of) -> sol::optional<float> {
		Ministry::Government* g = gov();
		if (!g)
			return sol::nullopt;
		return g->trust(of);
	});

	// the ai functions that change the game refused in saveState, loadState and census (g_luaAIReadOnly)
	lua["__wkbReadOnly"] = []() { return g_luaAIReadOnly; };
	lua.safe_script(R"lua(
local readOnly, error, ai = __wkbReadOnly, error, ai
__wkbReadOnly = nil
for _, name in ipairs({ "setItem", "attack", "sendHome", "hold", "war", "launch", "train", "navalHelm",
		"navalShips", "ferry", "giveMission", "setWeight" }) do
	local f = ai[name]
	if f then
		ai[name] = function(...)
			if readOnly() then
				error("ai." .. name .. " in saveState, loadState or census (they run on one computer only: they may only read)", 2)
			end
			return f(...)
		end
	end
end
)lua");

	// a replay: the copy its recording kept; a lockstep game's guest: the host's (lockstepGuestStart)
	// (the path in its error messages the same on every computer)
	std::string code;
	const std::string path = LuaAIPath(name);
	if (!Server::instance->luaAICode(name, code)) {
		printf("Lua AI %s for player %u: %s not found\n", name.c_str(), me, path.c_str());
		return;
	}
	LuaAIBudget(lua.lua_state());
	sol::protected_function_result r = lua.safe_script(code, sol::script_pass_on_error, "@" + path);
	if (!r.valid()) {
		sol::error err = r;
		printf("Lua AI %s for player %u: %s\n", name.c_str(), me, err.what());
		return;
	}
	luaAI->ok = true;
	nextLuaThink = 0.0f;
	printf("Lua AI %s for player %u\n", name.c_str(), me);
}

void AIController::luaThink()
{
	const float now = Server::instance->timeManager.currentTime;
	if (!luaAI || !luaAI->ok || now < nextLuaThink)
		return;
	sol::state& lua = luaAI->lua;
	const float interval = lua["AI_INTERVAL"].get_or(3.0f);
	nextLuaThink = now + (std::isfinite(interval) ? std::clamp(interval, 0.5f, 60.0f) : 3.0f); // (NaN: every step)
	sol::protected_function think = lua["think"];
	if (!think.valid())
		return;
	LuaAIBudget(lua.lua_state());
	sol::protected_function_result r = think(lua["ai"]);
	if (getenv("WKB_TRACE_LUAAI"))
		printf("LUAAI player %u t=%.0f: think ran %zu thousand instructions\n", gameObj->id, now, (size_t)*(uintptr_t*)lua_getextraspace(lua.lua_state()));
	if (!r.valid()) {
		sol::error err = r;
		printf("Lua AI %s for player %u: %s\n", luaAI->name.c_str(), gameObj->id, err.what());
		luaErrors++;
		if (luaErrors >= 10) {
			printf("Lua AI %s for player %u: stopped after 10 errors\n", luaAI->name.c_str(), gameObj->id);
			luaAI->ok = false;
		}
	}
}

std::string AIController::luaCensus()
{
	if (!luaAI || !luaAI->ok)
		return std::string();
	sol::protected_function census = luaAI->lua["census"];
	std::string text;
	if (census.valid()) {
		LuaAIBudget(luaAI->lua.lua_state());
		const LuaAIReadOnly readOnly;
		sol::protected_function_result r = census();
		if (r.valid() && r.get_type() == sol::type::string)
			text = r.get<std::string>();
	}
	return luaAI->name + ": " + text;
}
