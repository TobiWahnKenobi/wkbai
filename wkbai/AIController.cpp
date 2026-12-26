#include "AIController.h"
#include "util/ScriptProfile.h"
#include "util/DetMath.h"
#include "server.h"
#include "gameset/ScriptContext.h"
#include "gameset/Plan.h"
#include "gameset/gameset.h"
#include "util/GSFileParser.h"
#include "gameset/finder.h"
#include "Order.h"
#include "gameset/command.h"
#include "NNSearch.h"
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <numeric>
#include <set>

// "Move To" (Mechanics\Movement.cpp) is an OBJECT_REFERENCE task with
// TERMINATE_ENTIRE_ORDER_IF_NO_TARGET: it follows an object to within 1 m, and without one it
// ends at once. The original's scripts move armies to a point by a marker there (the
// Kingmaker's "Muster Marker", "Commission Marker"). This one is Army Support's "Individual
// Advance Marker": no script looks for it, and REMOVE_WHEN_NOT_REFERENCED removes it once no
// unit's task targets it. Without either, the player's "Move" command.
bool AIController::moveUnitsTo(const std::vector<ServerGameObject*>& units, ServerGameObject* player, const Vector3& point)
{
	if (units.empty() || !player)
		return false;
	const GameSet* gs = Server::instance->gameSet.get();
	const int moveTo = gs->orders.names.getIndex("Move To");
	const GameObjBlueprint* markerBp = gs->findBlueprint(Tags::GAMEOBJCLASS_MARKER, "Individual Advance Marker");
	if (moveTo >= 0 && markerBp) {
		ServerGameObject* marker = Server::instance->spawnObject(markerBp, player, point, Vector3(0, 0, 0));
		if (marker) {
			bool sent = false;
			for (ServerGameObject* u : units)
				sent |= u->orderConfig.addOrder(&gs->orders[moveTo], Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, marker) != nullptr;
			if (getenv("WKB_TRACE_GATHER"))
				printf("GATHER marker %u at (%.0f, %.0f) for %zu units\n", marker->id, point.x, point.z, units.size());
			return sent;
		}
	}
	const int moveCommand = gs->commands.names.getIndex("Move");
	if (moveCommand < 0)
		return false;
	for (ServerGameObject* u : units)
		gs->commands[moveCommand].execute(u, nullptr, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, point);
	return true;
}

// An attack by the AI: the unit's DEFAULT_ATTACK_COMMAND, as a right-click gives it ("Fire Arrow",
// "Fire Bullet", "Fire Trebuchet", ...; "Attack" for melee), not the melee "Attack" order for everyone
void AIAttack(ServerGameObject* unit, ServerGameObject* target)
{
	const GameSet* gs = Server::instance->gameSet.get();
	// Already attacking that target with that order: left alone (WKB_REATTACK=1 gives it again).
	// A new order starts the blow over: 19 militia ordered at 10 Gibbering Hordes every 0.5 s never
	// struck one and all died (every 3 s: the Hordes all dead, 15 militia left)
	{
		static const bool again = getenv("WKB_REATTACK") != nullptr;
		static const bool trace = getenv("WKB_TRACE_AIATTACK") != nullptr;
		const Command* cmd = gs->commands.getPointer(unit->blueprint->defaultAttackCommand);
		const int attackOrder = gs->orders.names.getIndex("Attack");
		const OrderBlueprint* want = cmd ? cmd->order : attackOrder >= 0 ? &gs->orders[attackOrder] : nullptr;
		Order* o = unit->orderConfig.getCurrentOrder();
		Task* t = o ? o->getCurrentTask() : nullptr;
		const bool same = want && o && o->blueprint == want && t && t->target.get() == target;
		if (trace)
			printf("AIATTACK t=%.2f %u %s -> %u%s\n", (float)Server::instance->timeManager.currentTime, unit->id, unit->blueprint->name.c_str(), target ? target->id : 0, same ? " (same)" : "");
		if (same && !again)
			return;
	}
	if (const Command* cmd = gs->commands.getPointer(unit->blueprint->defaultAttackCommand)) {
		cmd->execute(unit, target, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
		return;
	}
	const int attackOrder = gs->orders.names.getIndex("Attack");
	if (attackOrder >= 0)
		unit->orderConfig.addOrder(&gs->orders[attackOrder], Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, target);
}

// A wave sent from home at a target: a new Kingmaker Attacking Army under the player; each unit
// type of 4 or more in a formation marching to 50 m short of the target (aiWaveFormations), or
// all first to a rally point 120 m short (aiWaveGather), else each unit attacking. Returns the army.
ServerGameObject* AIController::launchWave(const std::vector<ServerGameObject*>& members, ServerGameObject* target, ServerGameObject* home)
{
	const GameSet* gs = Server::instance->gameSet.get();
	const int attackOrder = gs->orders.names.getIndex("Attack");
	const GameObjBlueprint* armyBp = gs->findBlueprint(Tags::GAMEOBJCLASS_ARMY, "Kingmaker Attacking Army");
	if (!armyBp || attackOrder < 0 || !target || !home)
		return nullptr;
	static const char* engines[] = { "Battering Ram", "Trebuchet", "Mangonel", "Siege Tower" };
	auto isEngine = [](const ServerGameObject* o) {
		return Server::instance->aiWaveSiege && std::any_of(std::begin(engines), std::end(engines), [&](const char* e) { return o->blueprint->name.find(e) != std::string::npos; });
	};
	const auto& defensive = home;
	ServerGameObject* army = Server::instance->spawnObject(armyBp, gameObj, home->position, Vector3(0, 0, 0));
	if (!army)
		return nullptr;
	// gathering: first to a point 120 m short of the target on the home side, where
	// they meet; streaming in one by one, the waves died at the walls
	const Vector3 away = (defensive->position - target->position).normal2xz();
	const Vector3 rally = target->position + away * 120.0f;
	const bool gather = Server::instance->aiWaveGather && (away.x != 0.0f || away.z != 0.0f);
	// formations, as the original's Siege Armies: each unit type of 4 or more marches
	// in Column to 50 m short of the target ("Formation Range"), forms a Line (heavy
	// cavalry: a Wedge) facing it, then charges. The waves had walked there one by one.
	const GameObjBlueprint* columnBp = gs->findBlueprint(Tags::GAMEOBJCLASS_FORMATION, "Column");
	const int moveCommand = gs->commands.names.getIndex("Move");
	if (Server::instance->aiWaveFormations && !gather && columnBp && moveCommand >= 0 && (away.x != 0.0f || away.z != 0.0f)) {
		// (by the type's id: an order by address would differ from machine to machine)
		std::map<uint32_t, std::vector<ServerGameObject*>> byType;
		for (ServerGameObject* unit : members)
			if (!isEngine(unit))
				byType[unit->blueprint->getFullId()].push_back(unit);
		for (auto& [type, units] : byType) {
			if (units.size() < 4)
				continue;
			ServerGameObject* formation = Server::instance->spawnObject(columnBp, army, {}, {});
			if (!formation)
				continue;
			Vector3 sum;
			for (ServerGameObject* unit : units) {
				sum += unit->position;
				unit->orderConfig.cancelAllOrders();
				unit->setParent(formation);
			}
			formation->setPosition(sum / (float)units.size());
			formation->sendEvent(Tags::PDEVENT_ON_SPAWN);
			const Vector3 point = target->position + (formation->position - target->position).normal2xz() * 50.0f;
			gs->commands[moveCommand].execute(formation, nullptr, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, point, target->position);
			marchingFormations.push_back({ formation->id, target->id, point, Server::instance->timeManager.currentTime, -1.0f });
			formationsSent++;
		}
	}
	std::vector<ServerGameObject*> gathering;
	for (ServerGameObject* unit : members) {
		if (unit->getParent() && unit->getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
			continue;
		unit->setParent(army);
		if (gather)
			gathering.push_back(unit);
		else
			AIAttack(unit, target);
	}
	if (gather && moveUnitsTo(gathering, gameObj, rally)) {
		float farthest = 0.0f;
		for (ServerGameObject* unit : gathering)
			farthest = std::max(farthest, (unit->position - rally).len2xz());
		gatheringWaves.push_back({ army->id, target->id, rally, Server::instance->timeManager.currentTime, farthest / 2.0f + 30.0f });
	}
	else
		for (ServerGameObject* unit : gathering)
			AIAttack(unit, target);
	waves++;
	waveUnits += (int)members.size();
	return army;
}

// Whether an AI runs this player, as WKB.exe's AI_CONTROLLED tests it (the player has an AI
// controller: a plan, commissions or work orders), and no client controls it
bool AIController::isAI() const
{
	if (!gameObj || gameObj->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER)
		return false;
	const auto& clients = Server::instance->clientPlayerObjects;
	if (std::any_of(clients.begin(), clients.end(), [this](const SrvGORef& ref) { return ref.get() == gameObj; }))
		return false;
	return planBlueprint || !commissionInstances.empty() || !workOrderInstances.empty();
}

// Whether the building offers "Spawn <type>" for a fighter (not a peasant, cart, merchant,
// priest, scout or wagon): the Barracks and Stables, not the Manor or a Church
static bool TrainsFighters(const GameObjBlueprint* building)
{
	static std::map<const GameObjBlueprint*, bool> known;
	const GameSet* gs = Server::instance->gameSet.get();
	// (kept for this game set only: the next game's blueprints can be at the old ones' addresses,
	// and a building then got another's answer; a second game in one process played differently)
	static uint64_t of = 0;
	if (of != gs->serial) {
		of = gs->serial;
		known.clear();
	}
	if (auto it = known.find(building); it != known.end())
		return it->second;
	static const char* civilians[] = { "Peasant", "Cart", "Merchant", "Priest", "Bishop", "Inquisitor", "Scout", "Wagon" };
	bool fighters = false;
	for (const Command* cmd : building->offeredCommands) {
		const std::string& name = gs->commands.getString(cmd);
		if (name.rfind("Spawn ", 0) == 0 && std::none_of(std::begin(civilians), std::end(civilians), [&](const char* c) { return name.find(c) != std::string::npos; }))
			fighters = true;
	}
	return known[building] = fighters;
}

// a building peasants farm (the Kingmaker's "Farm Wood", the desert farm): food comes from it
static bool ProducesFood(const GameObjBlueprint* building)
{
	return building->name.rfind("Farm", 0) == 0 || building->name.find(" Farm") != std::string::npos;
}

void AIController::parse(GSFileParser& gsf, const GameSet& gs)
{
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string strtag = gsf.nextTag();
		if (strtag == "END_AI_CONTROLLER")
			break;
		else if (strtag == "MASTER_PLAN") {
			activatePlan(gs.plans.readIndex(gsf));
		}
		else if (strtag == "COMMISSION") {
			// COMMISSION "<name>" <handler id>, then its state and requirements up to
			// END_COMMISSION. wkbre2 works the requirements out again each update, so only
			// FORCE_BALANCE and the building requirements' FOUNDATIONs under construction are kept
			// (building requirements in the blueprint's order). The original's saves have the AI's
			// running commissions here: without them a loaded AI spawned no soldiers until its
			// scripts commissioned new ones.
			const GSCommission* commission = gs.commissions.readPtr(gsf);
			ServerGameObject* handler = Server::instance->findObject(gsf.nextInt());
			CommissionInstance* ci = nullptr;
			if (commission && handler) {
				activateCommission(commission, handler);
				ci = &commissionInstances.back();
			}
			int buildingReq = -1;
			gsf.advanceLine();
			while (!gsf.eof) {
				const std::string tag = gsf.nextTag();
				if (tag == "END_COMMISSION")
					break;
				if (ci && tag == "FORCE_BALANCE")
					ci->forceBalance = true;
				else if (tag == "REQUIREMENT") {
					if (gsf.nextString() == "BUILDING_REQUIREMENT")
						buildingReq++;
				}
				else if (ci && tag == "FOUNDATION" && buildingReq >= 0 && buildingReq < (int)ci->buildingReqInsts.size()) {
					if (ServerGameObject* foundation = Server::instance->findObject(gsf.nextInt()))
						ci->buildingReqInsts[buildingReq].foundations.emplace_back(foundation);
				}
				gsf.advanceLine();
			}
		}
		else if (strtag == "WORK_ORDER") {
			// WKBattles work orders
			// the city is loaded after the player: registered once all are (Server::loadSaveGame)
			const uint32_t cityId = (uint32_t)gsf.nextInt();
			ObjectFinder* const* finder = gs.objectFinderDefinitions.readPtr(gsf);
			ObjectFinder* unitFinder = finder ? *finder : nullptr;
			const WorkOrder* workOrder = gs.workOrders.readPtr(gsf);
			Server::instance->postWorkOrders.emplace_back(gameObj, cityId, unitFinder, workOrder);
			// normally a block ending with END_WORK_ORDER comes afterwards, but apparently it is empty, no need to parse
		}
		// TODO: SETTLEMENT_CONTROLLER for WK1 work orders
		gsf.advanceLine();
	}
}

// the simulation profile ("profileSim"): time in the scripts' plans and the Lua AIs, in ms, and
// the longest Lua think
double g_aiPlanMs = 0.0, g_aiLuaMs = 0.0, g_aiLuaMaxMs = 0.0, g_aiWorkMs = 0.0, g_aiCommissionMs = 0.0;
static double ProfileNow() { return (double)SDL_GetPerformanceCounter() * 1000.0 / (double)SDL_GetPerformanceFrequency(); }

void AIController::update()
{
	// (the work orders' and commissions' time, for the profile)
	struct SectionTimes {
		double work = 0.0, commissions = 0.0;
		~SectionTimes() {
			if (commissions > 0.0) {
				g_aiCommissionMs += ProfileNow() - commissions;
				g_aiWorkMs += commissions - work;
			}
		}
	} sections;
	// ---- Plan ----
	if (planBlueprint) {
		SrvScriptContext ctx{ Server::instance, gameObj };
		const double planStart = ProfileNow();
		bool done = planBlueprint->execute(&planState, &ctx);
		g_aiPlanMs += ProfileNow() - planStart;
		if (done) {
			planBlueprint = nullptr;
			planState.nodeStates.clear();
		}
	}

	// wkbai's layers below are for AI players only. They had run for the human player too: the
	// home guard trained Barbarians at the human's Trading Post (the cheapest fighter it offers
	// once a Maypole is laid), and the lifeline topped up the human's food (play test 5).
	if (!isAI())
		return;

	// ---- Wounded attackers home (the aggressive AI's tactics, not in WKB.exe) ----
	// The Kingmaker's attacking armies fight until each unit dies; only its defensive army sends
	// the wounded to heal ("Go Heal Or Train"). A unit of an attacking army below aiRetreatHealth of
	// its hit points and over 150 m from its palace is handed to the player's defensive army, which
	// heals it and keeps it home, and set walking to the palace ("Move to Manor").
	if (Server::instance->aggressiveAI && Server::instance->aiRetreatHealth > 0.0f && gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER
		&& Server::instance->timeManager.currentTime >= nextRetreatCheck) {
		nextRetreatCheck = Server::instance->timeManager.currentTime + 3.0f;
		const GameSet* gs = Server::instance->gameSet.get();
		const int hp = gs->items.names.getIndex("Hit Points"), hpCap = gs->items.names.getIndex("Hit Point Capacity");
		const int palaceFinder = gs->objectFinderDefinitions.names.getIndex("Palace Building Of Player");
		const int moveHome = gs->orderAssignments.names.getIndex("Move to Manor");
		// the armies anywhere below the player (the defensive army is under the Co-ordinator)
		ServerGameObject* defensive = nullptr;
		std::vector<ServerGameObject*> attackers;
		std::vector<ServerGameObject*> todo{ gameObj };
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [type, children] : o->children)
				for (CommonGameObject* child : children) {
					auto* army = (ServerGameObject*)child;
					if (army->deleted || army->blueprint->bpClass != Tags::GAMEOBJCLASS_ARMY)
						continue;
					if (army->blueprint->name == "Kingmaker Defensive Army")
						defensive = army;
					else if (army->blueprint->name == "Kingmaker Attacking Army")
						attackers.push_back(army);
					todo.push_back(army);
				}
		}
		SrvScriptContext ctx{ Server::instance, gameObj };
		ServerGameObject* palace = palaceFinder >= 0 ? (ServerGameObject*)gs->objectFinderDefinitions[palaceFinder]->getFirst(&ctx) : nullptr;
		if (defensive && palace && hp >= 0 && hpCap >= 0 && moveHome >= 0) {
			std::vector<ServerGameObject*> wounded;
			for (ServerGameObject* army : attackers)
				for (const auto& [type, members] : army->children)
					for (CommonGameObject* m : members) {
						auto* unit = (ServerGameObject*)m;
						if (unit->deleted || unit->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER)
							continue;
						const float cap = unit->getItem(hpCap);
						if (cap > 0.0f && unit->getItem(hp) < Server::instance->aiRetreatHealth * cap
							&& (unit->position - palace->position).sqlen2xz() > 150.0f * 150.0f)
							wounded.push_back(unit);
					}
			for (ServerGameObject* unit : wounded) {
				unit->setParent(defensive);
				gs->orderAssignments[moveHome].assignTo(unit, &ctx, gameObj);
				retreated++;
			}
		}
	}

	// ---- The opening's free peasants (the aggressive AI, not in WKB.exe) ----
	// Every AI is given a peasant's 50 food every 30 s of the first 20 minutes, 40 times, whatever
	// it has: "aiFreePeasants", the lobby's "Free peasants for the AI". (The lifeline below had
	// counted wrongly and given nearly every AI about as much, but some of them nothing, which were
	// half the size at minute 20.) At the full half minutes since
	// the game began (not the clock's: Battleground's starts at 5916 s), so that each gets the same number.
	if (Server::instance->aggressiveAI && Server::instance->aiFreePeasants && gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER
		&& Server::instance->played() >= nextFreePeasant) {
		const float now = Server::instance->played();
		nextFreePeasant = (std::floor(now / 30.0f) + 1.0f) * 30.0f;
		if (now < 20.0f * 60.0f && gameObj->blueprint->name != "Baresark Player") { // (not the barbarians)
			gameObj->setItem(Tags::PDITEM_FOOD, gameObj->getItem(Tags::PDITEM_FOOD) + 50.0f);
			freePeasants++;
		}
	}

	// ---- The lifeline (the aggressive AI, not in WKB.exe) ----
	// On 4 Peaks (seeds 2 and 3) both AIs lost every peasant 17-23 minutes in (militia sent at
	// raiders) and were left with 28-34 food: a peasant costs 50, so they could never train one
	// again and stood with 5-7 characters to the end. An AI with fewer than 4 peasants and less
	// than a peasant's 50 food is given what is short of 50, at most every 30 s: "aiLifeline".
	if (Server::instance->aggressiveAI && Server::instance->aiLifeline && gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER
		&& Server::instance->timeManager.currentTime >= nextLifelineCheck) {
		nextLifelineCheck = Server::instance->timeManager.currentTime + 30.0f;
		static uint64_t itemsOf = 0; // (the serial: another game set can be made at the same address)
		static int peasantItem = -1;
		if (itemsOf != Server::instance->gameSet->serial) {
			itemsOf = Server::instance->gameSet->serial;
			peasantItem = Server::instance->gameSet->items.names.getIndex("I Am A Peasant");
		}
		// (every living one, wherever it belongs: only those directly under the player had counted, and
		// most belong to a city or a town, so nearly every AI got a free peasant every 30 s, about 35
		// by minute 20, and one with 4 of them directly under it got none: half the size at minute 20)
		int peasants = 0;
		std::vector<const CommonGameObject*> todo{ gameObj };
		while (!todo.empty() && peasants < 4) {
			const CommonGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [type, children] : o->children)
				for (const CommonGameObject* c : children) {
					if (((const ServerGameObject*)c)->deleted || (c->flags & CommonGameObject::fTerminated))
						continue;
					if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && peasantItem >= 0 && c->getItem(peasantItem) > 0.0f)
						peasants++;
					todo.push_back(c);
				}
		}
		const float food = gameObj->getItem(Tags::PDITEM_FOOD);
		if (peasants < 4 && food < 50.0f) {
			gameObj->setItem(Tags::PDITEM_FOOD, 50.0f);
			lifelines++;
		}
	}

	// ---- The winter store (wkbai's seasons) ----
	// In winter the fields give nothing and the farmers' support is cut (ServerEnvironment::
	// supportScale): what the people eat beyond it comes out of the store, a tenth of the shortfall
	// every 3.1 s (Economic Manager.cpp), and with the store empty the soldiers starve. From the
	// middle of autumn the AI works out that shortfall for the winter still to come and keeps that
	// much food (and a fifth more) back: nothing that costs food is bought below it.
	if (gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && Server::instance->environment.settings.seasons
		&& Server::instance->timeManager.currentTime >= nextWinterCheck) {
		const float now = Server::instance->timeManager.currentTime;
		nextWinterCheck = now + 5.0f;
		int severity = 1;
		const float ahead = Server::instance->environment.winterAhead(now, &severity);
		winterReserve = 0.0f;
		if (ahead > 0.0f) {
			const GameSet* gs = Server::instance->gameSet.get();
			const int consumptionItem = gs->items.names.getIndex("Food Consumption");
			const int supportEq = gs->equations.names.getIndex("Support by Total Farmers by Player");
			if (consumptionItem >= 0 && supportEq >= 0) {
				SrvScriptContext ctx(Server::instance, gameObj);
				// the support as it is (the equation itself, not scaled), then as winter leaves it
				const float support = gs->equations[supportEq]->eval(&ctx) * ServerEnvironment::WinterSupport(severity);
				const float shortfall = std::max(0.0f, gameObj->getItem(consumptionItem) - support);
				winterReserve = shortfall * 0.1f / 3.1f * ahead * 1.2f;
			}
		}
	}

	// ---- The weather (wkbai's seasons and weather, AIWeather.cpp) ----
	if (weatherActive())
		weatherUpdate();

	// ---- The home guard (the aggressive AI, not in WKB.exe; AIController::homeGuard) ----
	if (Server::instance->aggressiveAI && Server::instance->aiHomeGuard && gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER
		&& Server::instance->timeManager.currentTime >= nextGuardCheck) {
		nextGuardCheck = Server::instance->timeManager.currentTime + 10.0f;
		homeGuard(Server::instance->timeManager.currentTime);
	}

	// ---- The first barracks (the aggressive AI, not in WKB.exe) ----
	// The Kingmaker's opening commissions ("Succubus Rush", "Pure Celestial Economic Building", ...)
	// hold farms, shops, a maypole, temples, but no building that trains fighters: the barracks
	// come with the building commission that follows once the opening is complete, after 12-13
	// minutes on 8 Player Continent. Until then no army could be commissioned at all, not even
	// Spearmen (food only), and 3 of 8 AIs had no soldier at 15 minutes. So an AI with no building
	// that trains fighters (nor its foundation) aiFirstBarracks seconds in lays one down where the
	// scripts' "Archer Rush Commission" would, through its Co-ordinator, whose reaction to a
	// commissioned foundation sends builders.
	if (Server::instance->aggressiveAI && Server::instance->aiFirstBarracks > 0 && !firstBarracksDone
		&& gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER
		&& Server::instance->timeManager.currentTime >= std::max(nextBarracksCheck, (float)Server::instance->aiFirstBarracks)) {
		nextBarracksCheck = Server::instance->timeManager.currentTime + 10.0f;
		const GameSet* gs = Server::instance->gameSet.get();
		bool have = firstBarracks && !firstBarracks->deleted;
		if (!have) {
			std::vector<ServerGameObject*> todo{ gameObj };
			while (!todo.empty() && !have) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (const auto& [type, children] : o->children)
					for (CommonGameObject* child : children) {
						auto* c = (ServerGameObject*)child;
						if (c->deleted)
							continue;
						if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
							const GameObjBlueprint* bp = c->blueprint;
							// a foundation counts as the building it becomes
							static const std::string suffix = " Foundation";
							if (bp->name.size() > suffix.size() && bp->name.compare(bp->name.size() - suffix.size(), suffix.size(), suffix) == 0)
								bp = gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, bp->name.substr(0, bp->name.size() - suffix.size()));
							if (bp && TrainsFighters(bp))
								have = true;
						}
						todo.push_back(c);
					}
			}
		}
		if (have)
			firstBarracksDone = true;
		else {
			// the scripts' own barracks requirement, for its position
			const int rushIndex = gs->commissions.names.getIndex("Archer Rush Commission");
			const GSCommission* rush = rushIndex >= 0 ? &gs->commissions[rushIndex] : nullptr;
			const GSCommission::BuildingRequirement* req = nullptr;
			if (rush)
				for (const auto& r : rush->buildingRequirements)
					if (TrainsFighters(r.bpBuilding))
						req = &r;
			// the Co-ordinator: the handler of the player's commissions that place buildings
			ServerGameObject* coordinator = nullptr;
			for (const CommissionInstance& ci : commissionInstances)
				if (ci.handlerObject && !ci.blueprint->buildingRequirements.empty())
					coordinator = ci.handlerObject.get();
			if (req && coordinator) {
				const GameObjBlueprint* bpFoundation = gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, req->bpBuilding->name + " Foundation");
				SrvScriptContext ctx{ Server::instance, coordinator };
				const auto posori = req->pdBuildPosition->eval(&ctx);
				if (bpFoundation && !(posori.position.x == 0.0f && posori.position.z == 0.0f) && gameObj->canAffordObject(bpFoundation)) {
					if (ServerGameObject* foundation = Server::instance->stampdownObject(bpFoundation, gameObj, posori.position, Vector3(0, 0, 0), false, true)) {
						coordinator->sendEvent(Tags::PDEVENT_ON_COMMISSIONED, foundation);
						firstBarracks = foundation;
						printf("AI %u: first barracks laid down at t=%.0f (%s)\n", gameObj->id, Server::instance->timeManager.currentTime, bpFoundation->name.c_str());
					}
				}
			}
		}
	}

	// ---- The opponent model (the aggressive AI, not in WKB.exe) ----
	// The Kingmaker reacts to enemies at its palace (Kingmaker Defensive Counter Attacks.cpp) and
	// weighs enemy towers and forts when it picks an army type, but its armies' make-up is fixed
	// by its personality at the start. Every 10 s the enemy soldiers within 300 m of its palace
	// and 60 m of its attackers are counted by type (the counts fade by a tenth each time); every
	// 60 s, once 5 or more are counted, the personality's percentages of heavy and light infantry
	// and cavalry (for its defensive and combined arms armies) move halfway to the mix that
	// counters what was met: spears against cavalry, archers and heavy horse against heavy
	// infantry, horsemen against archers. The enemy with the most soldiers at the palace is the
	// grudge: for 10 minutes the attacks go for it (FinderFocusedEnemyPalaces).
	if (Server::instance->aggressiveAI && Server::instance->aiAdapt && gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER
		&& Server::instance->timeManager.currentTime >= nextAdaptScan) {
		const float now = Server::instance->timeManager.currentTime;
		nextAdaptScan = now + 10.0f;
		const GameSet* gs = Server::instance->gameSet.get();
		static uint64_t itemsOf = 0; // (the serial: another game set can be made at the same address)
		static int military = -1, enemyEq = -1, palaceFinder = -1;
		if (itemsOf != gs->serial) {
			itemsOf = gs->serial;
			military = gs->items.names.getIndex("I'm A Military Unit");
			enemyEq = gs->equations.names.getIndex("Candidate Is Enemy To Me");
			palaceFinder = gs->objectFinderDefinitions.names.getIndex("Palace Building Of Player");
		}
		SrvScriptContext ctx{ Server::instance, gameObj };
		ServerGameObject* palace = palaceFinder >= 0 ? (ServerGameObject*)gs->objectFinderDefinitions[palaceFinder]->getFirst(&ctx) : nullptr;
		for (float& n : enemySeen)
			n *= 0.9f;
		if (military >= 0 && enemyEq >= 0) {
			std::set<ServerGameObject*> counted;
			std::map<uint32_t, int> atBase;
			auto look = [&](const Vector3& centre, float radius, bool base) {
				NNSearch search;
				search.start(Server::instance, centre, radius);
				while (ServerGameObject* o = (ServerGameObject*)search.next()) {
					if (o->deleted || o->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER || counted.count(o))
						continue;
					const int type = dm::toInt(o->getItem(military));
					if (type < 1 || type > 4)
						continue;
					ServerGameObject* owner = o->getPlayer();
					if (!owner || owner == gameObj)
						continue;
					auto _ = ctx.change(ctx.candidate, owner);
					if (gs->equations[enemyEq]->eval(&ctx) <= 0.0f)
						continue;
					counted.insert(o);
					enemySeen[type] += 1.0f;
					if (base)
						atBase[owner->id]++;
				}
			};
			if (palace)
				look(palace->position, 300.0f, true);
			// around a few of the attackers
			int samples = 0;
			std::vector<ServerGameObject*> todo{ gameObj };
			while (!todo.empty() && samples < 8) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (const auto& [type, children] : o->children)
					for (CommonGameObject* child : children) {
						auto* c = (ServerGameObject*)child;
						if (c->deleted)
							continue;
						if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_ARMY && c->blueprint->name == "Kingmaker Attacking Army") {
							for (const auto& [t, members] : c->children)
								if (!members.empty() && samples < 8) {
									look(members.front()->position, 60.0f, false);
									samples++;
								}
						}
						else if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_ARMY)
							todo.push_back(c);
					}
			}
			// the grudge: who brought the most soldiers (5 or more) to the palace
			uint32_t worst = 0;
			int worstCount = 4;
			for (const auto& [id, n] : atBase)
				if (n > worstCount) {
					worst = id;
					worstCount = n;
				}
			if (worst) {
				grudgePlayer = worst;
				grudgeTime = now;
			}
		}
		if (now >= nextAdaptMix) {
			nextAdaptMix = now + 60.0f;
			static const char* armies[2] = { "Defensive", "Combined Arms" };
			static const char* kinds[4] = { "Heavy Infantry", "Light Infantry", "Heavy Cavalry", "Light Cavalry" };
			int items[2][4];
			for (int a = 0; a < 2; a++)
				for (int k = 0; k < 4; k++)
					items[a][k] = gs->items.names.getIndex(std::string(armies[a]) + " " + kinds[k] + " Percentage");
			if (baseMix[0] < 0.0f && items[0][0] >= 0)
				for (int k = 0; k < 4; k++)
					baseMix[k] = items[0][k] >= 0 ? gameObj->getItem(items[0][k]) : 0.0f;
			const float total = enemySeen[1] + enemySeen[2] + enemySeen[3] + enemySeen[4];
			if (total >= 5.0f && baseMix[0] >= 0.0f) {
				// what counters each type met, as shares of heavy infantry, light infantry, heavy
				// cavalry, light cavalry
				static const float counters[4][4] = {
					{ 0.0f, 0.6f, 0.4f, 0.0f }, // heavy infantry: archers, heavy horse
					{ 0.0f, 0.0f, 0.4f, 0.6f }, // light infantry (archers): horsemen
					{ 0.7f, 0.3f, 0.0f, 0.0f }, // heavy cavalry: spears, archers
					{ 0.6f, 0.4f, 0.0f, 0.0f }, // light cavalry: spears, archers
				};
				float want[4] = {};
				for (int t = 0; t < 4; t++)
					for (int k = 0; k < 4; k++)
						want[k] += enemySeen[t + 1] / total * counters[t][k];
				const float baseSum = baseMix[0] + baseMix[1] + baseMix[2] + baseMix[3];
				const float scale = baseSum > 0.0f ? baseSum : 100.0f;
				for (int k = 0; k < 4; k++) {
					const float mix = 0.5f * baseMix[k] + 0.5f * want[k] * scale;
					for (int a = 0; a < 2; a++)
						if (items[a][k] >= 0)
							gameObj->setItem(items[a][k], mix);
				}
				mixChanges++;
			}
		}
	}
	if (grudgePlayer && Server::instance->timeManager.currentTime - grudgeTime > 600.0f)
		grudgePlayer = 0;

	// ---- A Lua AI, or the advanced AI (AIAdvanced.cpp) ----
	const bool lua = gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && luaActive();
	if (lua) {
		const double luaStart = ProfileNow();
		luaThink();
		const double took = ProfileNow() - luaStart;
		g_aiLuaMs += took;
		g_aiLuaMaxMs = std::max(g_aiLuaMaxMs, took);
	}
	else if (gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && advanced())
		advancedUpdate();
	// the war layer (AIAdvanced.cpp) in place of the fixed waves below
	const bool war = Server::instance->aggressiveAI && Server::instance->aiWar && !lua && !advanced();
	if (war)
		warUpdate();
	// the AI at sea (Naval.cpp): for every AI (the Kingmaker, the aggressive one, a Lua AI, the
	// ministries); nothing on a map without a sea between the players
	if (Server::instance->aiNaval && gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER)
		Naval::Update(gameObj);

	// ---- Attack waves (the aggressive AI's operations, not in WKB.exe) ----
	// At 25 minutes the Kingmaker's soldiers stayed home: the Co-ordinator's armies held 13-96 units
	// while its attacking armies held 1-7, and no AI was destroyed. Every 30 s, unless enemies are
	// at its door (Defensive Mode), a defensive army of more than aiAttackWave units sends all but
	// 10 of them out as a new Kingmaker Attacking Army, each unit ordered to attack the palace the
	// focused attacks go for (the nearest enemy's).
	if (Server::instance->aggressiveAI && Server::instance->aiAttackWave > 0 && gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER
		&& !lua && !war && Server::instance->timeManager.currentTime >= nextWaveCheck) {
		nextWaveCheck = Server::instance->timeManager.currentTime + 30.0f;
		const GameSet* gs = Server::instance->gameSet.get();
		const int defensiveMode = gs->items.names.getIndex("Defensive Mode");
		const int palacesFinder = gs->objectFinderDefinitions.names.getIndex("All Random Enemy Palaces");
		const int attackOrder = gs->orders.names.getIndex("Attack");
		const GameObjBlueprint* armyBp = gs->findBlueprint(Tags::GAMEOBJCLASS_ARMY, "Kingmaker Attacking Army");
		ServerGameObject* defensive = nullptr;
		std::vector<ServerGameObject*> todo{ gameObj };
		while (!todo.empty() && !defensive) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [type, children] : o->children)
				for (CommonGameObject* child : children) {
					auto* army = (ServerGameObject*)child;
					if (army->deleted || army->blueprint->bpClass != Tags::GAMEOBJCLASS_ARMY)
						continue;
					if (army->blueprint->name == "Kingmaker Defensive Army")
						defensive = army;
					todo.push_back(army);
				}
		}
		if (defensive && armyBp && attackOrder >= 0 && palacesFinder >= 0 && !(defensiveMode >= 0 && gameObj->getItem(defensiveMode) > 0.0f)) {
			std::vector<ServerGameObject*> members;
			for (const auto& [type, children] : defensive->children)
				for (CommonGameObject* c : children)
					if (!((ServerGameObject*)c)->deleted && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
						members.push_back((ServerGameObject*)c);
			// siege engines: at 25 minutes each AI had 1-6 (mostly Mangonels), in the defensive army or
			// straight under the player (battering rams), and none went with the waves. They always go,
			// never among the 10 who stay home.
			static const char* engines[] = { "Battering Ram", "Trebuchet", "Mangonel", "Siege Tower" };
			auto isEngine = [](const ServerGameObject* o) {
				return Server::instance->aiWaveSiege && std::any_of(std::begin(engines), std::end(engines), [&](const char* e) { return o->blueprint->name.find(e) != std::string::npos; });
			};
			for (const auto& [type, children] : gameObj->children)
				for (CommonGameObject* c : children)
					if (!((ServerGameObject*)c)->deleted && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && isEngine((ServerGameObject*)c))
						members.push_back((ServerGameObject*)c);
			SrvScriptContext ctx{ Server::instance, defensive };
			ServerGameObject* target = (ServerGameObject*)gs->objectFinderDefinitions[palacesFinder]->getFirst(&ctx);
			// the advanced AI: a home guard of 10 and a fifth stays; the rest (12 or more) goes when
			// there is an enemy settlement it outmatches, the one worth most for its guard (with
			// more than 150, to the best one anyway)
			const bool adv = advanced();
			if (adv) {
				std::sort(members.begin(), members.end(), [&](ServerGameObject* a, ServerGameObject* b) {
					return isEngine(a) != isEngine(b) ? !isEngine(a) : a->id < b->id; });
				const size_t keep = 10 + members.size() / 5;
				target = nullptr;
				if (members.size() >= keep + 12) {
					std::vector<ServerGameObject*> wave(members.begin() + keep, members.end());
					target = advancedWaveTarget(wave, defensive->position, members.size() > 150);
					if (target)
						members = std::move(wave);
					else
						wavesHeld++;
				}
			}
			if (target && (adv || (int)members.size() > Server::instance->aiAttackWave)) {
				if (!adv) {
					std::sort(members.begin(), members.end(), [&](ServerGameObject* a, ServerGameObject* b) {
						return isEngine(a) != isEngine(b) ? !isEngine(a) : a->id < b->id; });
					members.erase(members.begin(), members.begin() + 10); // the 10 oldest soldiers stay home
				}
				if (ServerGameObject* army = launchWave(members, target, defensive)) {
					if (adv)
						advancedWaves.push_back({ army->id, target->id, target->position, members.size() });
				}
			}
		}
	}

	// gathered waves attack together: when 70% of the units are within 30 m of the rally point, or
	// once the farthest's walk is over (at 2 m/s, and 30 s more)
	if (!gatheringWaves.empty()) {
		const GameSet* gs = Server::instance->gameSet.get();
		const int attackOrder = gs->orders.names.getIndex("Attack");
		const float now = Server::instance->timeManager.currentTime;
		for (auto it = gatheringWaves.begin(); it != gatheringWaves.end();) {
			ServerGameObject* army = Server::instance->findObject(it->army);
			ServerGameObject* target = Server::instance->findObject(it->target);
			std::vector<ServerGameObject*> units;
			if (army && !army->deleted)
				for (const auto& [type, children] : army->children)
					for (CommonGameObject* c : children)
						if (!((ServerGameObject*)c)->deleted && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							units.push_back((ServerGameObject*)c);
			size_t there = 0;
			for (ServerGameObject* u : units)
				there += (u->position - it->rally).sqlen2xz() < 30.0f * 30.0f;
			if (units.empty() || !target || target->deleted || attackOrder < 0) {
				it = gatheringWaves.erase(it);
				continue;
			}
			if (there >= units.size() * 0.7f || now - it->since > it->wait) {
				if (getenv("WKB_TRACE_GATHER"))
					printf("GATHER player %u army %u: %zu of %zu at the rally after %.0f s (waits up to %.0f s)\n", gameObj->id, it->army, there, units.size(), now - it->since, it->wait);
				for (ServerGameObject* u : units)
					if (!weatherHolds(u->id))
						AIAttack(u, target);
				it = gatheringWaves.erase(it);
				continue;
			}
			++it;
		}
	}

	// marching formations: at their point (or standing still, or after 300 s: at 150 s many were still marching, up to 96 m short) into Line or Wedge
	// facing the target; 6 s later the members leave the formation and charge
	if (!marchingFormations.empty()) {
		const GameSet* gs = Server::instance->gameSet.get();
		const int attackOrder = gs->orders.names.getIndex("Attack");
		const int moveCommand = gs->commands.names.getIndex("Move");
		const int militaryUnit = gs->items.names.getIndex("I'm a Military Unit");
		const GameObjBlueprint* lineBp = gs->findBlueprint(Tags::GAMEOBJCLASS_FORMATION, "Line");
		const GameObjBlueprint* wedgeBp = gs->findBlueprint(Tags::GAMEOBJCLASS_FORMATION, "Wedge");
		const float now = Server::instance->timeManager.currentTime;
		for (auto it = marchingFormations.begin(); it != marchingFormations.end();) {
			ServerGameObject* formation = Server::instance->findObject(it->formation);
			ServerGameObject* target = Server::instance->findObject(it->target);
			if (!formation || formation->deleted) {
				it = marchingFormations.erase(it);
				continue;
			}
			std::vector<ServerGameObject*> units;
			for (const auto& [type, children] : formation->children)
				for (CommonGameObject* c : children)
					if (!((ServerGameObject*)c)->deleted && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
						units.push_back((ServerGameObject*)c);
			const bool targetGone = !target || target->deleted;
			if (it->lined < 0.0f && !targetGone && !units.empty()) {
				const bool there = (formation->position - it->point).sqlen2xz() < 15.0f * 15.0f;
				if (there || (!formation->movement.isMoving() && now - it->since > 5.0f) || now - it->since > 300.0f) {
					const bool heavyCavalry = militaryUnit >= 0 && units[0]->getItem(militaryUnit) == 3.0f;
					if (const GameObjBlueprint* bp = heavyCavalry && wedgeBp ? wedgeBp : lineBp)
						formation->convertTo(bp);
					if (moveCommand >= 0) // stand, facing the target
						gs->commands[moveCommand].execute(formation, nullptr, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, formation->position, target->position);
					it->lined = now;
					if (getenv("WKB_TRACE_WAVES"))
						printf("WAVE formation %u (%zu %s) in %s at t=%.0f after %.0f s, %.0f m from its point\n", formation->id, units.size(), units[0]->blueprint->name.c_str(),
							formation->blueprint->name.c_str(), now, now - it->since, (formation->position - it->point).len2xz());
				}
				++it;
				continue;
			}
			if (targetGone || units.empty() || now - it->lined > 6.0f) {
				ServerGameObject* army = formation->getParent();
				if (getenv("WKB_TRACE_WAVES"))
					printf("WAVE formation %u charges at t=%.0f with %zu units%s\n", formation->id, now, units.size(), targetGone ? " (target gone)" : "");
				for (ServerGameObject* u : units) {
					u->setParent(army);
					if (!targetGone && attackOrder >= 0)
						AIAttack(u, target);
				}
				it = marchingFormations.erase(it);
				continue;
			}
			++it;
		}
	}

	// ---- Focus fire (the aggressive AI's tactics, not in WKB.exe) ----
	// Every 2 s, the ranged units of each attacking army shoot together at the weakest enemy
	// character within 35 m of the army's centre, rather than each at its own: an enemy falls
	// sooner. Units already attacking it are left alone (a new order restarts the attack).
	if (Server::instance->aggressiveAI && Server::instance->aiFocusFire && gameObj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER
		&& Server::instance->timeManager.currentTime >= nextFocusFireCheck) {
		nextFocusFireCheck = Server::instance->timeManager.currentTime + 2.0f;
		const GameSet* gs = Server::instance->gameSet.get();
		const int attackOrder = gs->orders.names.getIndex("Attack");
		const int hp = gs->items.names.getIndex("Hit Points"), missile = gs->items.names.getIndex("Missile Damage");
		std::vector<ServerGameObject*> armies, todo{ gameObj };
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [type, children] : o->children)
				for (CommonGameObject* c : children) {
					auto* a = (ServerGameObject*)c;
					if (a->deleted || a->blueprint->bpClass != Tags::GAMEOBJCLASS_ARMY)
						continue;
					if (a->blueprint->name == "Kingmaker Attacking Army")
						armies.push_back(a);
					todo.push_back(a);
				}
		}
		for (ServerGameObject* army : armies) {
			if (attackOrder < 0 || hp < 0 || missile < 0)
				break;
			std::vector<ServerGameObject*> shooters;
			Vector3 centre;
			int members = 0;
			auto collect = [&](ServerGameObject* o, auto& self) -> void {
				for (const auto& [type, children] : o->children)
					for (CommonGameObject* c : children) {
						auto* u = (ServerGameObject*)c;
						if (u->deleted)
							continue;
						if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
							centre += u->position;
							members++;
							if (u->getItem(missile) > 0.0f && !weatherHolds(u->id))
								shooters.push_back(u);
						}
						else if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
							self(u, self);
					}
			};
			collect(army, collect);
			if (shooters.size() < 2)
				continue;
			centre = centre / (float)members;
			ServerGameObject* weakest = nullptr;
			float weakestHp = 0.0f;
			NNSearch search;
			search.start(Server::instance, centre, 35.0f);
			while (ServerGameObject* e = (ServerGameObject*)search.next()) {
				if (e->deleted || e->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER || (e->position - centre).sqlen2xz() > 35.0f * 35.0f)
					continue;
				CommonGameObject* owner = e->getPlayer();
				if (!owner || owner == gameObj || Server::instance->getDiplomaticStatus(owner, gameObj) == 0)
					continue;
				const float h = e->getItem(hp);
				if (h > 0.0f && (!weakest || h < weakestHp)) {
					weakest = e;
					weakestHp = h;
				}
			}
			if (!weakest)
				continue;
			for (ServerGameObject* u : shooters) {
				Order* order = u->orderConfig.getCurrentOrder();
				Task* task = order ? order->getCurrentTask() : nullptr;
				if (order && task && task->target.get() == weakest)
					continue;
				AIAttack(u, weakest);
				focusOrders++;
			}
		}
	}

	sections.work = ProfileNow();
	// ---- Work Orders ----
	// A unit can be listed by several work orders (a town's and a city's workforce, while peasants
	// move between settlements): each unit works for one, the one that had it before if that still
	// lists it, else the first, so that two work orders don't take turns restarting its order.
	std::vector<SrvFinderResult> unitLists(workOrderInstances.size());
	std::map<uint32_t, std::pair<size_t, bool>> owner; // unit id -> (work order index, kept from before)
	for (size_t wi = 0; wi < workOrderInstances.size(); wi++) {
		auto& woi = workOrderInstances[wi];
		if (!woi.city)
			continue;
		SrvScriptContext ctx{ Server::instance, woi.city };
		unitLists[wi] = woi.unitFinder->eval(&ctx);
		// the units the weather moved (AIWeather.cpp) work again once released
		if (!weatherHeld.empty())
			unitLists[wi].resize(std::remove_if(unitLists[wi].begin(), unitLists[wi].end(), [&](ServerGameObject* u) { return weatherHolds(u->id); }) - unitLists[wi].begin());
		// and those the ministry AI's Labour gave work of its own (gold, repairs), until it lets them go
		if (!ministryHeld.empty())
			unitLists[wi].resize(std::remove_if(unitLists[wi].begin(), unitLists[wi].end(), [&](ServerGameObject* u) { return ministryHeld.count(u->id) != 0; }) - unitLists[wi].begin());
		for (ServerGameObject* unit : unitLists[wi]) {
			auto prev = unitWorkOrder.find(unit->id);
			const bool kept = prev != unitWorkOrder.end() && prev->second == std::make_pair(woi.city->id, woi.workOrder);
			auto [it, added] = owner.try_emplace(unit->id, wi, kept);
			if (!added && kept && !it->second.second)
				it->second = { wi, true };
		}
	}
	for (size_t wi = 0; wi < workOrderInstances.size(); wi++) {
		auto& list = unitLists[wi];
		list.resize(std::remove_if(list.begin(), list.end(), [&](ServerGameObject* unit) { return owner[unit->id].first != wi; }) - list.begin());
	}
	// The aggressive AI lends farmers (not in WKB.exe): a settlement whose farms have no peasants
	// gets one per farm from the settlement with the most, which keeps at least half. The farms
	// mostly belong to towns whose workforce is empty, and the scripts' peasant transfers didn't
	// fill them: at 25 minutes Ragnar had 18 farms and 4 farmers, his city 37 peasants on wood, 17
	// food and 2,254 wood.
	if (Server::instance->aggressiveAI && Server::instance->aiLendFarmers) {
		auto farmJobs = [&](size_t wi) -> size_t {
			auto& woi = workOrderInstances[wi];
			SrvScriptContext ctx{ Server::instance, woi.city };
			size_t n = 0;
			for (const auto& asg : woi.workOrder->assignments)
				if (asg.order && Server::instance->gameSet->orders.getString(asg.order) == "Farm" && asg.distFinder)
					n += asg.distFinder->eval(&ctx).size();
			return n;
		};
		for (size_t wi = 0; wi < workOrderInstances.size(); wi++) {
			if (!workOrderInstances[wi].city || !unitLists[wi].empty())
				continue;
			const size_t farms = farmJobs(wi);
			if (!farms)
				continue;
			size_t donor = SIZE_MAX;
			for (size_t di = 0; di < workOrderInstances.size(); di++)
				if (di != wi && workOrderInstances[di].workOrder == workOrderInstances[wi].workOrder
					&& (donor == SIZE_MAX || unitLists[di].size() > unitLists[donor].size()))
					donor = di;
			if (donor == SIZE_MAX)
				continue;
			auto& from = unitLists[donor];
			// peasants by id, the highest lent, so the same ones go each update
			std::sort(from.begin(), from.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
			const size_t lend = std::min(farms, from.size() / 2);
			for (size_t k = 0; k < lend; k++) {
				unitLists[wi].push_back(from.back());
				from.pop_back();
			}
		}
	}
	unitWorkOrder.clear();
	for (size_t wi = 0; wi < workOrderInstances.size(); wi++) {
		auto& list = unitLists[wi];
		for (ServerGameObject* unit : list)
			unitWorkOrder[unit->id] = { workOrderInstances[wi].city->id, workOrderInstances[wi].workOrder };
	}
	for (size_t wi = 0; wi < workOrderInstances.size(); wi++) {
		auto& woi = workOrderInstances[wi];
		if (!woi.city)
			continue;
		SrvScriptContext ctx{ Server::instance, woi.city };
		auto& units = unitLists[wi];

		//// count current orders
		//DynArray<int> unitsPerAssignment;
		//unitsPerAssignment.resize(woi.workOrder->assignments.size());
		//for (auto& val : unitsPerAssignment)
		//	val = 0;
		//for (auto& unit : units) {
		//	if (unit->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
		//		for (size_t i = 0; i < woi.workOrder->assignments.size(); ++i) {
		//			auto& asg = woi.workOrder->assignments[i];
		//			Order* order = unit->orderConfig.getCurrentOrder();
		//			if (order && order->blueprint == asg.order) {
		//				unitsPerAssignment[i] += 1;
		//			}
		//		}
		//	}
		//}

		// The assignments, in the work order's priority order, become one job (order, target) per
		// unit. A job goes first to a unit already doing it, then to one with the same order, then
		// to the next unit by id. Handing out the units again by id alone moved them between jobs
		// whenever the job list changed (a farm or foundation more or less), and each move restarted
		// their order (FORGET_EVERYTHING_ELSE). In the 6-minute AI test this took the Duke from 37
		// to 61 characters and from 0 to 1750 wood.

		auto idComparator = [](ServerGameObject* a, ServerGameObject* b) -> bool {return a->id < b->id; };
		std::sort(units.begin(), units.end(), idComparator);
		struct Job { ServerGameObject* target; const OrderBlueprint* order; };
		std::vector<Job> jobs;
		size_t unitsLeft = units.size();
		auto popUnitAndAssignTo = [&](ServerGameObject* target, const OrderBlueprint* order) {
			if (unitsLeft == 0) return;
			jobs.push_back({ target, order });
			unitsLeft--;
		};
		// (farms before walls: MinistryEconomy.cpp)
		const GameSet* wallSet = Server::instance->gameSet.get();
		const int wallOrder = ministryNoWalls ? wallSet->orders.names.getIndex("Build Wall") : -1;
		for (size_t i = 0; i < woi.workOrder->assignments.size(); ++i) {
			auto& asg = woi.workOrder->assignments[i];
			if (wallOrder >= 0 && asg.order == &wallSet->orders[wallOrder])
				continue;
			int quantity = 0;
			switch (asg.quantityType) {
			case WorkOrder::Assignment::INDIVIDUALS:
				quantity = dm::toInt(asg.quantityValue->eval(&ctx)); // round down or up?
				break;
			case WorkOrder::Assignment::FRACTION_DOWN:
				quantity = dm::toInt((float)unitsLeft * asg.quantityValue->eval(&ctx)); // round down or up?
				break;
			case WorkOrder::Assignment::REMAINING_WORKERS:
				quantity = (int)unitsLeft;
				break;
			}
			switch (asg.distType) {
			case WorkOrder::Assignment::DIST_PER: {
				// for every target we assign "quantity" units
				auto targets = asg.distFinder->eval(&ctx);
				std::sort(targets.begin(), targets.end(), idComparator);
				for (auto& target : targets) {
					for (int i = 0; i < quantity; i++) {
						popUnitAndAssignTo(target, asg.order);
					}
				}
				break;
			}
			case WorkOrder::Assignment::DIST_BETWEEN: {
				// assign "quantity" units across the targets
				auto targets = asg.distFinder->eval(&ctx);
				std::sort(targets.begin(), targets.end(), idComparator);
				if (!targets.empty()) {
					for (int i = 0; i < quantity; i++) {
						int t = i % targets.size();
						popUnitAndAssignTo(targets[t], asg.order);
					}
				}
				break;
			}
			case WorkOrder::Assignment::DIST_AUTO_IDENTIFY:
				// assign "quantity" units to random objects
				for (int i = 0; i < quantity; i++) {
					popUnitAndAssignTo(nullptr, asg.order);
				}
				break;
			}
		}

		// whether the unit's current order is this one (on this target, if the job has one)
		auto doing = [](CommonGameObject* obj, const OrderBlueprint* order, ServerGameObject* target) {
			Order* current = ((ServerGameObject*)obj)->orderConfig.getCurrentOrder();
			if (!current || current->blueprint != order)
				return false;
			if (!target)
				return true;
			for (const auto& task : current->tasks)
				if (task->target.get() == target)
					return true;
			return false;
		};
		std::vector<bool> taken(units.size(), false);
		std::vector<int> unitOfJob(jobs.size(), -1);
		auto pick = [&](size_t j, auto&& accept) {
			for (int u = (int)units.size() - 1; u >= 0; u--)
				if (!taken[u] && accept(units[u])) {
					taken[u] = true;
					unitOfJob[j] = u;
					return;
				}
		};
		for (size_t j = 0; j < jobs.size(); j++)
			pick(j, [&](CommonGameObject* u) { return doing(u, jobs[j].order, jobs[j].target); });
		for (size_t j = 0; j < jobs.size(); j++)
			if (unitOfJob[j] < 0)
				pick(j, [&](CommonGameObject* u) { return doing(u, jobs[j].order, nullptr); });
		for (size_t j = 0; j < jobs.size(); j++)
			if (unitOfJob[j] < 0)
				pick(j, [](CommonGameObject*) { return true; });
		// a unit with the job's order keeps its own target (a builder stays at its foundation)
		for (size_t j = 0; j < jobs.size(); j++) {
			ServerGameObject* unit = (ServerGameObject*)units[unitOfJob[j]];
			if (!doing(unit, jobs[j].order, nullptr))
				unit->orderConfig.addOrder((OrderBlueprint*)jobs[j].order, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, jobs[j].target);
		}
	}
	auto wit = std::remove_if(workOrderInstances.begin(), workOrderInstances.end(),
		[](auto& woi) -> bool {return !woi.city; }
	);
	workOrderInstances.erase(wit, workOrderInstances.end());

	static std::vector<std::pair<const GSCommission*, SrvGORef>> completedComInsts;
	completedComInsts.clear();

	sections.commissions = ProfileNow();
	// ---- Commissions ----
	// Highest PRIORITY first, with the resources reserved by type below (the original's saves show
	// a priority-0 "Monk Spawning Army" UNPROCESSED while the army above it is CANT_AFFORD, and its
	// other rungs RESOURCE_REQUIRED_RESERVED).
	std::vector<std::pair<float, size_t>> byPriority;
	for (size_t i = 0; i < commissionInstances.size(); i++) {
		ServerGameObject* handler = commissionInstances[i].handlerObject.get();
		float priority = 0.0f;
		if (handler && commissionInstances[i].blueprint->priority) {
			SrvScriptContext pctx{ Server::instance, handler };
			priority = commissionInstances[i].blueprint->priority->eval(&pctx);
		}
		byPriority.push_back({ priority, i });
	}
	std::stable_sort(byPriority.begin(), byPriority.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
	// The resources reserved in this update, by type (WKB.exe: one set passed through every
	// commission, highest priority first, and through every requirement of each). A rung, building
	// or upgrade that costs more of a resource than the player has is CANT_AFFORD and reserves that
	// resource (0x4d3760, 0x4d57c0); one that costs any of a reserved resource is
	// RESOURCE_REQUIRED_RESERVED and isn't tried (0x4d36e0, 0x4d5730). A building busy with another
	// spawn, or a wait condition that fails, reserves nothing. Not for the aggressive AI, which
	// spends what it has.
	static const int RES_ITEMS[3] = { Tags::PDITEM_FOOD, Tags::PDITEM_WOOD, Tags::PDITEM_GOLD };
	static const int COST_ITEMS[3] = { Tags::PDITEM_FOOD_COST, Tags::PDITEM_WOOD_COST, Tags::PDITEM_GOLD_COST };
	bool reservedRes[3] = { false, false, false };
	const bool reserving = !Server::instance->aggressiveAI;
	auto usesReserved = [&](const float* cost) {
		for (int r = 0; r < 3; r++)
			if (reservedRes[r] && cost[r] > 0.0f)
				return true;
		return false;
	};
	auto affordOrReserve = [&](const float* cost) {
		ServerGameObject* player = this->gameObj;
		bool ok = true;
		for (int r = 0; r < 3; r++) {
			// as canAffordObject: an AI's food kept back for the winter (wkbai's seasons) counts as spent
			const float reserve = (RES_ITEMS[r] == Tags::PDITEM_FOOD ? player->aiController.winterReserve : 0.0f) + player->aiController.ministryReserve(r);
			if (cost[r] > 0.0f && player->getItem(RES_ITEMS[r]) < cost[r] + reserve) {
				ok = false;
				if (reserving)
					reservedRes[r] = true;
			}
		}
		return ok;
	};
	// the spawns this AI has ordered for a requirement and not yet got: queued or in progress at
	// the buildings of the ladder's rungs, found from the commission's handler as the spawns are
	// (the Monks' rung is "My Monastery" of the Monk army: found from the player it gave nothing,
	// no queued Monk counted, and a Monk queued every 0.2 s while one was on its way; Belisar had
	// 38-58 Monks where the scripts want 2-3 a Monastery. WKB_PENDING_FROM_PLAYER: as before)
	static const bool pendingFromPlayer = getenv("WKB_PENDING_FROM_PLAYER") != nullptr;
	auto pendingSpawns = [&](const GSCommission::CharacterRequirement& req, ServerGameObject* handler) {
		std::set<ServerGameObject*> seen;
		size_t count = 0;
		SrvScriptContext lctx{ Server::instance, pendingFromPlayer ? this->gameObj : handler };
		for (auto& rung : req.ladder->entries)
			for (ServerGameObject* building : rung.finder->eval(&lctx)) {
				if (!seen.insert(building).second)
					continue;
				for (Order& order : building->orderConfig.orders)
					for (auto& t : order.tasks)
						if (auto* st = dynamic_cast<SpawnTask*>(t.get()); st && !st->isSpawned && st->aiCommissioner.get()
							&& std::any_of(req.ladder->entries.begin(), req.ladder->entries.end(), [&](const auto& e) { return e.type == st->toSpawn; }))
							count++;
			}
		return count;
	};
	auto typeCost = [&](const GameObjBlueprint* type, float* cost) {
		for (int r = 0; r < 3; r++)
			cost[r] = type ? type->getStartingItemValue(COST_ITEMS[r]) : 0.0f;
	};
	extern std::string PlanWhere(const PlanNodeSequence&, const PlanNodeSequence::State&); // Plan.cpp
	if (const char* e = getenv("WKB_TRACE_SITES"); e && (uint32_t)atoi(e) == gameObj->id) {
		static float next = 0.0f;
		if (Server::instance->timeManager.currentTime >= next) {
			next = Server::instance->timeManager.currentTime + 60.0f;
			std::string list;
			for (const auto& [prio, cid] : byPriority) {
				const CommissionInstance& ci = commissionInstances[cid];
				list += " \"" + Server::instance->gameSet->commissions.getString(ci.blueprint) + "\"(" + std::to_string((int)prio) + (ci.handlerObject ? "" : ", no handler")
					+ (ci.suspendedSince >= 0.0f ? ", suspended" : "") + ", " + std::to_string(ci.blueprint->buildingRequirements.size()) + " buildings)";
			}
			printf("SITES t=%.0f player %u: %zu commissions:%s; plan %s\n", Server::instance->timeManager.currentTime, gameObj->id, byPriority.size(), list.c_str(),
				planBlueprint ? ("running at " + PlanWhere(*planBlueprint, planState)).c_str() : "none");
		}
	}
	for (const auto& [commissionPriority, cid] : byPriority) {
		auto& cominst = commissionInstances[cid];
		const GSCommission* gscomm = cominst.blueprint;
		ServerGameObject* obj = cominst.handlerObject.get();
		if (!obj) continue;
		SrvScriptContext ctx{ Server::instance, obj };
		// A suspended building commission resumes after 90 s, for 90 s at a time. The Kingmaker
		// AI pauses its buildings to save 300 food and wood for Flaming Arrows ("Kingmaker Do I Need
		// Flaming Arrow Upgrade Pause Buildings"), but with no food income (no farms yet, its start food spent
		// on peasants) the research never came and nor did the village and farms
		// that would pay for it: the AI stood still for the whole game. Not in WKB.exe; my deadlock
		// breaker, for the user's "vastly more aggressive" AI.
		if (gscomm->suspensionCondition && gscomm->suspensionCondition->booleval(&ctx)) {
			const float now = Server::instance->timeManager.currentTime;
			if (cominst.suspendedSince < 0.0f)
				cominst.suspendedSince = now;
			const float suspended = now - cominst.suspendedSince;
			if (gscomm->buildingRequirements.empty() || std::fmod(suspended, 180.0f) < 90.0f)
				continue;
		}
		else
			cominst.suspendedSince = -1.0f;

		size_t completeCount = 0;

		// Character Requirements
		const std::vector<int> charNeeds = AICharacterNeeds(gscomm, &ctx, cominst.forceBalance);
		// FORCE_BALANCE: the requirement furthest below its count first (the least filled share;
		// ties in the commission's order). The original's test 36: the defensive army at heavy
		// infantry 5 of 6 and light infantry 4 of 6 got an Archer, then the Spearman, then an
		// Archer (ids 14244, 14255, 14263); in the commission's order the Spearman came first
		// and its barracks then had no time for the archers.
		std::vector<size_t> reqOrder(cominst.characterReqInsts.size());
		std::iota(reqOrder.begin(), reqOrder.end(), 0);
		if (cominst.forceBalance) {
			std::vector<float> filled(reqOrder.size(), 1.0f);
			for (size_t ri : reqOrder)
				if (charNeeds[ri] > 0)
					filled[ri] = (float)gscomm->characterRequirements[ri].fdAlreadyHaving->eval(&ctx).size() / charNeeds[ri];
			std::stable_sort(reqOrder.begin(), reqOrder.end(), [&](size_t a, size_t b) { return filled[a] < filled[b]; });
		}
		for (size_t ri : reqOrder) {
			auto& gsreq = gscomm->characterRequirements[ri];
			auto& reqinst = cominst.characterReqInsts[ri];
			size_t requiredCount = (size_t)std::max(0, charNeeds[ri]);
			// what it has and what it has queued (WKB.exe's count, 0x4c7d10: have + spawning)
			size_t existingCount = gsreq.fdAlreadyHaving->eval(&ctx).size() + pendingSpawns(gsreq, obj);
			if (existingCount >= requiredCount)
				completeCount += 1;
			else {
				// The ladder's rungs best first, as WKB.exe (AI_Character_Requirement 0x4c7da0, which
				// tries each rung in order and stops at the first that spawns), one spawn per update.
				// A rung takes the first building of its finder (0x4ca520, which doesn't ask whether
				// it is idle): a busy one gets the spawn queued after its orders, paid now. wkbai had
				// waited for an idle barracks, and the lower commissions spent the food meanwhile
				// (test 36: Peasants and an armour research where the original queued 2 Archers and
				// a Spearman).
				const GameSet* gs = Server::instance->gameSet.get();
				for (auto& rung : gsreq.ladder->entries) {
					// (the ministry AI's peasant cap: the commissions' peasants too, which went past it)
					if (AIPeasantCapped(rung.type, this->gameObj->getPlayer()))
						continue;
					const std::string spawnName = "Spawn " + rung.type->name;
					const int ordid = gs->orders.names.getIndex(spawnName);
					if (ordid < 0)
						continue;
					const OrderBlueprint* orderBp = &gs->orders[ordid];
					const int cmdid = gs->commands.names.getIndex(spawnName);
					const Command* command = cmdid >= 0 ? &gs->commands[cmdid] : nullptr;
					bool served = false, unaffordable = false, busy = false, held = false;
					float cost[3];
					typeCost(rung.type, cost);
					for (ServerGameObject* building : rung.finder->eval(&ctx)) {
						if (building->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
							continue;
						busy = building->orderConfig.getCurrentOrder() != nullptr;
						// impossible here (tech level, alignment): try another building. Then as WKB.exe's
						// rung (0x4c9970): a resource reserved above (RESOURCE_REQUIRED_RESERVED), the
						// type's cost (CANT_AFFORD, which reserves what is short), the wait conditions
						SrvScriptContext cctx(Server::instance, building);
						auto _s = cctx.selectedObject.change(building);
						auto holds = [&](GSCondition* cond) { ScriptMark mark(ScriptMarks::VALUE, cond->test); return cond->test->booleval(&cctx); };
						if (command && !std::all_of(command->conditionsImpossible.begin(), command->conditionsImpossible.end(), holds))
							continue;
						if (usesReserved(cost)) {
							held = true;
							break;
						}
						if (!affordOrReserve(cost)) {
							unaffordable = true;
							if (getenv("WKB_TRACE_COMMISSION_RUNGS"))
								printf("RUNGWAIT %s at %u: cost (handler %u)\n", rung.type->name.c_str(), building->id, this->gameObj->id);
							break;
						}
						if (command) {
							if (!std::all_of(command->conditionsWait.begin(), command->conditionsWait.end(), holds)) {
								if (getenv("WKB_TRACE_COMMISSION_RUNGS"))
									for (GSCondition* cond : command->conditionsWait)
										if (!holds(cond))
											printf("RUNGWAIT t=%.0f %s at %u player %u food %.0f handler %u: \"%s\"\n", Server::instance->timeManager.currentTime, rung.type->name.c_str(), building->id,
												building->getPlayer() ? building->getPlayer()->id : 0, building->getPlayer() ? building->getPlayer()->getItem(gs->items.names.getIndex("Food")) : -1.0f,
												this->gameObj->id, gs->conditions.getString(cond).c_str());
								break;
							}
							if (!command->canBeExecuted(building))
								continue;
						}
						if (getenv("WKB_TRACE_COMMISSION"))
							printf("COMMISSION t=%.2f \"%s\" (priority %.1f, handler %u): spawn %s at %u, required %zu, existing %zu\n", Server::instance->timeManager.currentTime,
								Server::instance->gameSet->commissions.getString(gscomm).c_str(), commissionPriority, obj->id, rung.type->name.c_str(), building->id, requiredCount, existingCount);
						Order* order = building->orderConfig.addOrder(orderBp, busy ? Tags::ORDERASSIGNMODE_DO_LAST : Tags::ORDERASSIGNMODE_DO_FIRST, nullptr, {-1,-1,-1}, false);
						auto* task = (SpawnTask*)(order->tasks[0].get());
						task->setSpawnBlueprint(rung.type);
						task->aiCommissioner = obj;
						served = true;
						break;
					}
					if (getenv("WKB_TRACE_COMMISSION_RUNGS"))
						printf("RUNG t=%.2f \"%s\" req %zu: %s served %d unaffordable %d busy %d reserved %d (required %zu, existing %zu)\n", Server::instance->timeManager.currentTime,
							Server::instance->gameSet->commissions.getString(gscomm).c_str(), ri, rung.type->name.c_str(), (int)served, (int)unaffordable, (int)busy, (int)held, requiredCount, existingCount);
					if (served)
						break;
					// a rung it can't pay for: down to the next, cheaper one (the original's save:
					// Pikeman CANT_AFFORD, then Spearman spawned)
				}
			}
		}
		// Building Requirements
		int isFoundationItem = Server::instance->gameSet->items.names.getIndex("Is a Foundation");
		// The aggressive AI places the buildings that train fighters (Barracks, Stables) first and
		// saves for them: while one is short of its cost, the others wait. The requirements' own
		// order put farms first, which took the wood as fast as it came; the first barracks came
		// after 9 to 12 minutes.
		// Fighters first starved the food instead: with every bit of wood on the barracks and walls,
		// the AIs had no farm at 3 minutes, no food, trained no peasant, and stayed at their 15
		// starting characters for 6-9 minutes. So the first few farms come before them (a pass of
		// their own, at most AI_EARLY_FARMS), then the fighter buildings, then the rest.
		std::vector<size_t> buildOrder(cominst.buildingReqInsts.size());
		std::iota(buildOrder.begin(), buildOrder.end(), 0);
		const bool aggressive = Server::instance->aggressiveAI;
		std::vector<std::pair<size_t, size_t>> passes; // requirement, at most this many (SIZE_MAX: all)
		if (aggressive) {
			std::stable_partition(buildOrder.begin(), buildOrder.end(), [&](size_t ri) { return TrainsFighters(gscomm->buildingRequirements[ri].bpBuilding); });
			// (the ministries' farms, "openingFarms": after the first Barracks, before the rest)
			const int ministryFarms = obj->getPlayer()->aiController.ministryEarlyFarms;
			if (ministryFarms > 0)
				for (size_t ri : buildOrder)
					if (gscomm->buildingRequirements[ri].bpBuilding->name.rfind("Barracks", 0) == 0)
						passes.emplace_back(ri, 1);
			for (size_t ri : buildOrder)
				if (ProducesFood(gscomm->buildingRequirements[ri].bpBuilding))
					passes.emplace_back(ri, (size_t)std::max(ministryFarms, Server::instance->aiEarlyFarms));
		}
		for (size_t ri : buildOrder)
			passes.emplace_back(ri, SIZE_MAX);
		bool saving = false;
		// What the saving holds back: the resources the fighter building saved for is short of (none
		// of them for anything after it) and the rest of its cost (kept). Before, saving stopped every
		// requirement after it: Elinor's Black Mass and Stables, short of gold with 100 gold and no
		// miners, held her farms at 20 for the whole game on Heavy Forest (7,379 waits, wood at 1,400
		// unspent, 15 farmers against Elite's 39). A farm costs wood only, so it goes on now.
		// WKB_SAVING_ALL=1: the old rule.
		bool savingShort[3] = { false, false, false };
		float savingKept[3] = { 0.0f, 0.0f, 0.0f };
		static const bool savingAll = getenv("WKB_SAVING_ALL") && atoi(getenv("WKB_SAVING_ALL"));
		// (the rest of its cost kept only once nothing is short: the Black Mass, 800 wood and 200 gold,
		// waiting for gold at 150 kept 800 wood, and a farm needed 850 wood, which Elinor rarely had)
		auto saveFor = [&](const float* cost) {
			saving = true;
			ServerGameObject* player = this->gameObj;
			bool shortOf = false;
			for (int r = 0; r < 3; r++)
				if (cost[r] > 0.0f && player->getItem(RES_ITEMS[r]) < cost[r]) {
					savingShort[r] = true;
					shortOf = true;
				}
			if (!shortOf)
				for (int r = 0; r < 3; r++)
					savingKept[r] += std::max(0.0f, cost[r]);
		};
		auto savingBlocks = [&](const float* cost) {
			if (!saving)
				return false;
			if (savingAll)
				return true;
			ServerGameObject* player = this->gameObj;
			for (int r = 0; r < 3; r++)
				if (cost[r] > 0.0f && (savingShort[r] || player->getItem(RES_ITEMS[r]) < savingKept[r] + cost[r]))
					return true;
			return false;
		};
		std::set<size_t> counted; // requirements counted towards completeCount
		for (const auto& [ri, cap] : passes) {
			auto& gsreq = gscomm->buildingRequirements[ri];
			auto& reqinst = cominst.buildingReqInsts[ri];
			auto it = std::remove_if(reqinst.foundations.begin(), reqinst.foundations.end(),
				[isFoundationItem](SrvGORef& ref) { return !(ref && ref->getItem(isFoundationItem) > 0.0f); }
			);
			reqinst.foundations.erase(it, reqinst.foundations.end());
			// rounded up, as the character requirements: the original's Kingmaker wants max(10,
			// peasants / 2.5) farms, 34.8 for its 87 peasants, and placed a 35th foundation for its
			// 34 farms (test 36, wood 1027 -> 972 by 1805.42); cut to 34, wkbai placed none
			const float wanted = gsreq.vdCountNeeded->eval(&ctx);
			size_t fullCount = wanted > 0.0f ? (size_t)dm::toSize(std::ceil(wanted - 1e-4f)) : 0;
			// The aggressive AI's surplus (not in WKB.exe): at 25 minutes the AIs had 1,100-2,300 food
			// and 1,000-1,400 wood unspent while their one barracks trained one unit at a time. A
			// fighter building already wanted is wanted once more per aiSurplusPerBuilding of food and
			// wood together, up to aiSurplusBuildings more.
			if (aggressive && fullCount > 0 && Server::instance->aiSurplusBuildings > 0 && TrainsFighters(gsreq.bpBuilding)) {
				static int foodItem = -1, woodItem = -1;
				static uint64_t itemsOf = 0; // (the serial: another game set can be made at the same address)
				if (itemsOf != Server::instance->gameSet->serial) {
					itemsOf = Server::instance->gameSet->serial;
					foodItem = Server::instance->gameSet->items.names.getIndex("Food");
					woodItem = Server::instance->gameSet->items.names.getIndex("Wood");
				}
				ServerGameObject* player = obj->getPlayer();
				// (none below 0: a script may take an item under it, and a negative float made size_t
				// is undefined: MSVC wraps it around, ARM makes it 0)
				const float stock = std::max(0.0f, (foodItem >= 0 ? player->getItem(foodItem) : 0.0f) + (woodItem >= 0 ? player->getItem(woodItem) : 0.0f));
				fullCount += std::min((size_t)Server::instance->aiSurplusBuildings, (size_t)(stock / std::max(1.0f, Server::instance->aiSurplusPerBuilding)));
			}
			size_t requiredCount = std::min(fullCount, cap);
			size_t existingCount = gsreq.fdAlreadyHaving->eval(&ctx).size();
			size_t inCtrCount = reqinst.foundations.size();
			while ((!saving || !savingAll) && existingCount + inCtrCount < requiredCount) {
				auto posori = gsreq.pdBuildPosition->eval(&ctx);
				// no site (the position's finder found nothing): no foundation this time
				if (posori.position.x == 0.0f && posori.position.z == 0.0f) {
					if (const char* e = getenv("WKB_TRACE_SITES"); e && (uint32_t)atoi(e) == obj->getPlayer()->id)
						printf("SITES t=%.0f player %u: \"%s\" no site for %s (%zu of %zu)\n", Server::instance->timeManager.currentTime, obj->getPlayer()->id,
							Server::instance->gameSet->commissions.getString(gscomm).c_str(), gsreq.bpBuilding->name.c_str(), existingCount + inCtrCount, requiredCount);
					break;
				}
				// nor on land a flood could cover (wkbai's weather, AIWeather.cpp)
				if (weatherAvoidsSite(posori.position))
					break;
				const GameObjBlueprint* bpFoundation = Server::instance->gameSet->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, gsreq.bpBuilding->name + " Foundation");
				// not across the water from home (Naval::HomeSite: on the island maps the scripts' sites
				// went to other players' islands, and the first village never came)
				if (bpFoundation) {
					posori.position = Naval::HomeSite(obj->getPlayer(), bpFoundation, posori.position);
					if (posori.position.x == 0.0f && posori.position.z == 0.0f)
						break;
				}
				// a resource reserved above, or the foundation's cost short (which reserves it):
				// WKB.exe's building requirement (0x4c4da0 -> 0x4c6b30, 0x4c6b60)
				float cost[3];
				typeCost(bpFoundation, cost);
				const char* traceSites = getenv("WKB_TRACE_SITES");
				const bool tracing = traceSites && (uint32_t)atoi(traceSites) == obj->getPlayer()->id;
				if (usesReserved(cost)) {
					if (tracing)
						printf("SITES t=%.0f player %u: \"%s\" %s waits: a resource reserved\n", Server::instance->timeManager.currentTime, obj->getPlayer()->id,
							Server::instance->gameSet->commissions.getString(gscomm).c_str(), gsreq.bpBuilding->name.c_str());
					break;
				}
				if (savingBlocks(cost)) {
					if (tracing)
						printf("SITES t=%.0f player %u: \"%s\" %s waits: saving for a fighter building\n", Server::instance->timeManager.currentTime, obj->getPlayer()->id,
							Server::instance->gameSet->commissions.getString(gscomm).c_str(), gsreq.bpBuilding->name.c_str());
					break;
				}
				if (!affordOrReserve(cost)) {
					if (tracing)
						printf("SITES t=%.0f player %u: \"%s\" %s waits: can't afford it\n", Server::instance->timeManager.currentTime, obj->getPlayer()->id,
							Server::instance->gameSet->commissions.getString(gscomm).c_str(), gsreq.bpBuilding->name.c_str());
					if (aggressive && bpFoundation && TrainsFighters(gsreq.bpBuilding))
						saveFor(cost);
					break;
				}
				ServerGameObject* foundation = Server::instance->stampdownObject(bpFoundation, obj->getPlayer(), posori.position, Vector3(0,0,0), false, true);
				if (tracing)
					printf("SITES t=%.0f player %u: \"%s\" %s at (%.0f, %.0f): %s\n", Server::instance->timeManager.currentTime, obj->getPlayer()->id,
						Server::instance->gameSet->commissions.getString(gscomm).c_str(), gsreq.bpBuilding->name.c_str(), posori.position.x, posori.position.z,
						foundation ? "laid" : "REFUSED");
				if (!foundation) {
					if (aggressive && bpFoundation && TrainsFighters(gsreq.bpBuilding) && !obj->getPlayer()->canAffordObject(bpFoundation))
						saveFor(cost);
					break;
				}
				obj->sendEvent(Tags::PDEVENT_ON_COMMISSIONED, foundation);
				reqinst.foundations.emplace_back(foundation);
				inCtrCount = reqinst.foundations.size();
			}
			if (cap == SIZE_MAX && existingCount >= requiredCount && counted.insert(ri).second) {
				completeCount += 1;
			}
		}

		// Upgrade Requirements
		for (size_t ri = 0; ri < cominst.upgradeReqInsts.size(); ++ri) {
			auto& gsreq = gscomm->upgradeRequirements[ri];
			auto& reqinst = cominst.upgradeReqInsts[ri];
			// complete once nothing is needed any more (the needed value, such as "Kingmaker Do I Need
			// Flaming Arrow Upgrade", drops to 0 when the research is done); until then, while no
			// supporting building is researching it, the upgrade's command is run on an idle one, which
			// tests its conditions and takes its cost. The research was started once and taken as
			// done for good: when it didn't happen, the commissions waiting for it ("... Pause
			// Buildings") stayed suspended for the whole game, and a requirement needing nothing
			// never counted as complete.
			const float requiredCount = gsreq.vdCountNeeded->eval(&ctx);
			if (requiredCount <= 0.0f) {
				completeCount += 1;
			}
			else if (gsreq.order) {
				SrvFinderResult buildingList = gsreq.fdSupportedBuildings->eval(&ctx);
				const bool researching = std::any_of(buildingList.begin(), buildingList.end(), [&](ServerGameObject* b) {
					Order* current = b->orderConfig.getCurrentOrder();
					return current && current->blueprint == gsreq.order; });
				const GameSet* gs = Server::instance->gameSet.get();
				const int cmdid = gs->commands.names.getIndex(gs->orders.getString(gsreq.order));
				const Command* command = cmdid >= 0 ? &gs->commands[cmdid] : nullptr;
				if (!researching)
					for (ServerGameObject* building : buildingList) {
						if (building->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || building->orderConfig.getCurrentOrder())
							continue;
						// as WKB.exe's upgrade requirement (0x4d4450): the command's impossible conditions,
						// a resource reserved above (RESOURCE_REQUIRED_RESERVED, 0x4d5730), the cost
						// (CANT_AFFORD, which reserves what is short, 0x4d57c0), then the wait conditions.
						// The cost is what the research's start sequences take from the player.
						SrvScriptContext uctx(Server::instance, building);
						auto _s = uctx.selectedObject.change(building);
						auto holds = [&](GSCondition* cond) { ScriptMark mark(ScriptMarks::VALUE, cond->test); return cond->test->booleval(&uctx); };
						if (command && !std::all_of(command->conditionsImpossible.begin(), command->conditionsImpossible.end(), holds))
							continue;
						float cost[3] = { 0.0f, 0.0f, 0.0f };
						SequencePlayerCosts(gsreq.order->startSequence, &uctx, RES_ITEMS, cost, 3);
						for (const TaskBlueprint* tb : gsreq.order->tasks)
							if (tb)
								SequencePlayerCosts(tb->startSequence, &uctx, RES_ITEMS, cost, 3);
						if (usesReserved(cost) || !affordOrReserve(cost))
							break;
						if (command) {
							if (!command->canBeExecuted(building))
								continue;
							if (getenv("WKB_TRACE_COMMISSION"))
								printf("COMMISSION t=%.2f \"%s\" (priority %.1f): upgrade %s at %u\n", Server::instance->timeManager.currentTime,
									Server::instance->gameSet->commissions.getString(gscomm).c_str(), commissionPriority, gs->orders.getString(gsreq.order).c_str(), building->id);
							command->execute(building, nullptr, Tags::ORDERASSIGNMODE_DO_FIRST);
						}
						else
							building->orderConfig.addOrder(gsreq.order, Tags::ORDERASSIGNMODE_DO_FIRST);
						reqinst.done = true;
						break;
					}
			}
		}

		if (completeCount == cominst.characterReqInsts.size() + cominst.buildingReqInsts.size() + cominst.upgradeReqInsts.size()) {
			completedComInsts.push_back({ cominst.blueprint, cominst.handlerObject });
		}
	}

	for (auto& [com, hand] : completedComInsts) {
		hand->sendEvent(com->onCompleteEvent);
	}

	auto cit = std::remove_if(commissionInstances.begin(), commissionInstances.end(),
		[](auto& ci) -> bool {return !ci.handlerObject.get(); }
	);
	commissionInstances.erase(cit, commissionInstances.end());
}

void AIController::activatePlan(int planTag)
{
	if (planTag < 0) // (a name the game set doesn't have)
		return;
	auto& plan = Server::instance->gameSet->plans[planTag];
	this->planBlueprint = &plan;
	this->planState = plan.createState();
}

void AIController::abandonPlan()
{
	planBlueprint = nullptr;
	planState = {};
	// TODO: Free the state pointers
}

void AIController::registerWorkOrder(ServerGameObject* city, ObjectFinder* unitFinder, const WorkOrder* workOrder)
{
	// a name the game set doesn't have (a damaged save, a mod's script): no work order. Kept, it
	// ended the game at the next update.
	if (!city || !unitFinder || !workOrder) {
		printf("A work order without its city, workers or work, left out\n");
		return;
	}
	// the same work order registered again for a city replaces the earlier one (the scripts do
	// it again and again; kept twice, the same workers got their orders from both)
	for (auto& woi : workOrderInstances)
		if (woi.city.get() == city && woi.workOrder == workOrder) {
			woi.unitFinder = unitFinder;
			return;
		}
	WorkOrderInstance woi{ city, unitFinder, workOrder };
	workOrderInstances.push_back(std::move(woi));
}

void AIController::deregisterWorkOrder(ServerGameObject* city, ObjectFinder* unitFinder)
{
	workOrderInstances.erase(std::remove_if(workOrderInstances.begin(), workOrderInstances.end(),
		[&](const WorkOrderInstance& woi) { return woi.city.get() == city && woi.unitFinder == unitFinder; }), workOrderInstances.end());
}

void AIController::activateCommission(const GSCommission* commission, ServerGameObject* handler, bool forceBalance)
{
	deactivateCommission(commission, handler);
	CommissionInstance& ci = commissionInstances.emplace_back();
	ci.blueprint = commission;
	ci.forceBalance = forceBalance;
	ci.handlerObject = handler;
	ci.characterReqInsts.resize(commission->characterRequirements.size());
	ci.buildingReqInsts.resize(commission->buildingRequirements.size());
	ci.upgradeReqInsts.resize(commission->upgradeRequirements.size());
	printf("COMMISSION \"%s\" ACTIVATED\n", Server::instance->gameSet->commissions.getString(commission).c_str());
}

void AIController::deactivateCommission(const GSCommission* commission, ServerGameObject* handler)
{
	for (auto it = commissionInstances.begin(); it != commissionInstances.end(); ++it) {
		auto& ci = *it;
		if (ci.blueprint == commission && ci.handlerObject.get() == handler) {
			commissionInstances.erase(it);
			return;
		}
	}
}
