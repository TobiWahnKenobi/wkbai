// wkbai - the ministry AI's economy (the RE repo's docs/engine/ministry-ai.md, step 8): what
// Economy asks for, what Labour & Population does with the peasants, the Builders' Guild's
// repairs and Research. The Kingmaker scripts keep their build orders, commissions and work
// orders; the departments correct what they leave undone:
// - Labour & Population caps the peasants (a share of the population limit, smaller for an
//   aggressive General: room for soldiers; the scripts' spawns pass AISpawnAllowed, which refuses
//   peasants at the cap), puts idle peasants to work, and gives Economy the gold miners it asks
//   for, taken from the wood (the scripts' woodcutters), held out of the work orders' hands for at
//   least 2 minutes and let go when the gold is plenty.
// - Economy asks for gold miners while gold doesn't come in (in the stage-1 baseline Belisar the
//   Hammer had 200 gold from start to end of 30 minutes).
// - The Builders' Guild sends a peasant to repair a damaged building (under 70 %) no enemy is at.
//   Two at a time; after a raid (3 damaged and more, the home clear) up to 5.
// - Research spends a surplus on the "Research ..." commands the idle buildings offer: military
//   first for an aggressive General, the economy first for a careful one.

#include "MinistryDepartments.h"
#include "AIUtil.h"
#include "server.h"
#include "gameset/gameset.h"
#include "gameset/command.h"
#include "gameset/ScriptContext.h"
#include "gameset/condition.h"
#include "NNSearch.h"
#include "PeasantLodging.h"
#include "Naval.h"
#include "StampdownPlan.h"
#include "gameset/Commission.h"
#include "gameset/finder.h"
#include "gameset/position.h"
#include "util/DetMath.h"
#include <algorithm>
#include <cmath>
#include <set>
#include <sstream>

namespace Ministry {

static bool Lodged(const ServerGameObject* p);
}
bool StampdownAllowedByCommand(Server* server, const GameObjBlueprint* blueprint, ServerGameObject* player);
namespace Ministry {

namespace {
	// a float as saved: exactly the same float read back (std::to_string kept 6 decimals)
	std::string Num(double v) { char b[40]; snprintf(b, sizeof(b), "%.9g", v); return b; }
	struct Items {
		const GameSet* of = nullptr;
		int popLimit = -1, popCount = -1, si = -1, siCap = -1;
		int mineGold = -1, chop = -1, repair = -1, warFarms = -1, farm = -1, farmingCat = -1;
		void update(const GameSet* gs) {
			if (of == gs)
				return;
			of = gs;
			popLimit = gs->items.names.getIndex("Total Population Count");
			popCount = gs->items.names.getIndex("Population Count");
			si = gs->items.names.getIndex("Structural Integrity");
			siCap = gs->items.names.getIndex("Structural Integrity Capacity");
			mineGold = gs->commands.names.getIndex("Mine Gold");
			chop = gs->commands.names.getIndex("Chop Tree");
			repair = gs->commands.names.getIndex("Repair");
			warFarms = gs->items.names.getIndex("War Farms Needed");
			farm = gs->commands.names.getIndex("Farm");
			farmingCat = gs->orderCategories.names.getIndex("Order Farming");
		}
	} g_items;

	const char* CurrentOrder(Server& srv, ServerGameObject* u)
	{
		Order* o = u->orderConfig.getCurrentOrder();
		return o ? srv.gameSet->orders.getString(o->blueprint->bpid).c_str() : "";
	}

	// the nearest object within the radius the command can be given at for the peasant, among those
	// whose type's name has the word (gold: "Gold", trees: "Tree"); null if none
	ServerGameObject* FindWork(Server& srv, ServerGameObject* peasant, int command, const char* word, const Vector3& around, float radius)
	{
		if (command < 0)
			return nullptr;
		const Command& cmd = srv.gameSet->commands[command];
		std::vector<ServerGameObject*> found;
		NNSearch search;
		search.start(&srv, around, radius);
		while (ServerGameObject* o = (ServerGameObject*)search.next())
			if (!o->deleted && o->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER && o->blueprint->name.find(word) != std::string::npos
				&& (o->position - around).sqlen2xz() <= radius * radius)
				found.push_back(o);
		std::sort(found.begin(), found.end(), [&](ServerGameObject* a, ServerGameObject* b) {
			const float da = (a->position - peasant->position).sqlen2xz(), db = (b->position - peasant->position).sqlen2xz();
			return da != db ? da < db : a->id < b->id; });
		for (size_t i = 0; i < found.size() && i < 8; i++)
			if (cmd.canBeExecuted(peasant, found[i]))
				return found[i];
		return nullptr;
	}

	// ---- Builders' Guild ----
	struct Builders : Department {
		uint8_t id() const override { return BUILDERS; }
		float period() const override { return 10.0f; }
		std::map<uint32_t, std::pair<uint32_t, float>> repairing; // building -> (peasant, since)

		// The General's plan ahead (WKB_MINOFF 524288 off): the Kingmaker's second building commission
		// ("Pure Celestial Building Commission" after "Pure Celestial Economic Building Commission",
		// and so on) holds the buildings that unlock the alignment's units (Cathedral, Michael Statue;
		// Henge, Hall Of Warriors, Black Mass, Wickerman; University, Observatory, Arcanum, ...). The
		// scripts start it only once the economic one is complete, which no game reached in 45
		// minutes, so no AI ever trained a spy, an Undead Legion, a Gunner or a Rocket Launcher. From
		// minute 10, with a surplus, one of its buildings at a time is laid where the scripts would
		// lay it (the requirement's own site rule) and three peasants build it.
		uint32_t planFoundation = 0;
		float planSince = 0.0f;
		std::vector<uint32_t> planBuilders;
		float millWaitSince = -1.0f, millRestUntil = 0.0f; // saving wood for a mill: since when; not again before
		float planWaitSince = -1.0f, planRestUntil = 0.0f; // saving for the plan's next building (improvement 3)
		float millNoSiteUntil = 0.0f; // (no site for the last mill: no search again before; up to 1000 stampdown plans a search)
		void planAhead(Government& g) {
			Server& srv = g.server;
			ServerGameObject* me = g.player();
			const GameSet* gs = srv.gameSet.get();
			const float now = g.now();
			AIController& ai = me->aiController;
			auto release = [&]() {
				for (uint32_t id : planBuilders)
					ai.ministryHeld.erase(id);
				planBuilders.clear();
			};
			if (planFoundation) {
				ServerGameObject* f = srv.findObject(planFoundation);
				// (a foundation becomes its building once building starts: done when that stands whole)
				const bool built = f && !f->deleted && f->blueprint->name.find("Foundation") == std::string::npos
					&& g_items.si >= 0 && g_items.siCap >= 0 && f->getItem(g_items.si) >= 0.98f * f->getItem(g_items.siCap);
				if (!f || f->deleted || built || now - planSince > 600.0f) {
					g.log(BUILDERS, "plan ahead: %u %s", planFoundation, built ? "built" : !f || f->deleted ? "lost" : "given up");
					release();
					planFoundation = 0;
				}
				else {
					// (the builders that left it: others in their place, three at most)
					const int build = gs->orders.names.getIndex("Build");
					planBuilders.erase(std::remove_if(planBuilders.begin(), planBuilders.end(), [&](uint32_t id) {
						ServerGameObject* p = srv.findObject(id);
						Order* o = p && !p->deleted ? p->orderConfig.getCurrentOrder() : nullptr;
						if (o && o->blueprint->bpid == build)
							return false;
						ai.ministryHeld.erase(id);
						return true; }), planBuilders.end());
					sendBuilders(g, f, 3 - (int)planBuilders.size());
					return;
				}
			}
			if (g.played() >= 300.0f && !(MinOff() & 4194304) && g.now() >= millNoSiteUntil && millAhead(g))
				return;
			// (before minute 10 only the Tavern, from "tavernFrom" (120 s; 0 off): its Mercenaries cost
			// 20 gold and no food, 120 hp and 25 hand-to-hand, while the opening's food all goes into
			// peasants and the start's 200 gold lay unspent. On Lakes Plus 2021's Gibbering Hordes, 2-7
			// at a time from minute 8, cut down the ministry's few soldiers and militia at home; the
			// scripts built a Tavern at minute 18-41 if at all. Lakes, 24 games each, nights off: Plus
			// 2021 14 won against 7 without. Only with the nearest enemy starting within "tavernNear"
			// (400) m: on Battleground (457 m) its 300 wood cost plain WKB games 14 against 19 and
			// Plus 2021 17 against 21)
			const float tavernFrom = Tune("tavernFrom", 120.0f);
			const double tavernEnemy = g.board.get("map.nearestEnemy", -1.0);
			const bool tavernMap = tavernEnemy >= 0.0 && tavernEnemy < Tune("tavernNear", 400.0f);
			const bool early = g.played() < 600.0f;
			if ((early && (tavernFrom <= 0.0f || !tavernMap || g.played() < tavernFrom)) || (MinOff() & 524288))
				return;
			// the General's plan: its building commission running, or the one after the economic
			// building commission running. (Running, it wants its alignment's buildings by equations
			// that stay 0: a traced game had "Pure Celestial Building Commission" from the start, and
			// Cathedral, Michael Statue, Tavern, Armoury and Church at 0 wanted all of 45 minutes.)
			const GSCommission* plan = nullptr;
			ServerGameObject* handler = nullptr;
			const CommissionInstance* running = nullptr;
			for (const CommissionInstance& ci : ai.commissionInstances) {
				const std::string& n = gs->commissions.getString(ci.blueprint);
				if (!ci.handlerObject)
					continue;
				const size_t eb = n.find("Economic Building Commission");
				if (n.find("Building Commission") != std::string::npos && eb == std::string::npos) {
					plan = ci.blueprint;
					handler = ci.handlerObject.get();
					running = &ci;
					break;
				}
				// (the economic one, "... Economic Building Commission" or "... Economic Commission": the
				// Pagan Kingmaker's is "Pure Pagan Economic Commission", which the first version didn't
				// take, so no Pagan General had the plan ahead: no Hall of Warriors, Arcanum, ... in 90
				// minutes; WKB_MINOFF 67108864 off)
				const size_t e = eb != std::string::npos ? eb : (MinOff() & 67108864) ? std::string::npos : n.find("Economic Commission");
				if (e == std::string::npos)
					continue;
				const int i = gs->commissions.names.getIndex(n.substr(0, e) + "Building Commission");
				if (i >= 0) {
					plan = &gs->commissions[i];
					handler = ci.handlerObject.get();
				}
			}
			if (!plan || !handler)
				return;
			// (the buildings that unlock units only, the rest stays the scripts': a filter by offered
			// commands took the Watch Tower, Guildhall and Fort, economy and walls, first)
			auto unlocks = [&](const GameObjBlueprint* bp) {
				static const char* const UNLOCKERS[] = { "Tavern Wood", "Armoury Stone", "Church Stone", "Monastery", "Holy Chapter", "Cathedral Stone", "Michael Statue",
					"Temple", "Henge", "Hall of Warriors", "Black Mass", "Wickerman", "Arcanum", "University", "Observatory", "Scriptorium" };
				// (case aside: "Hall Of Warriors" here never matched the game set's "Hall of Warriors", so no
				// plan ahead laid it and no Pagan General had its Undead Legion)
				for (const char* n : UNLOCKERS)
					if (_stricmp(bp->name.c_str(), n) == 0)
						return true;
				return false;
			};
			ServerGameObject* palace = AIUtil::Palace(me);
			const float wood = me->getItem(Tags::PDITEM_WOOD), gold = me->getItem(Tags::PDITEM_GOLD), food = me->getItem(Tags::PDITEM_FOOD);
			SrvScriptContext ctx{ &srv, handler };
			// (the castle work: the Armoury, where the engines are trained, first from minute "armouryFrom"
			// (15), ahead of a campaign at 25; in the plan's order it came at minute 60-100 and no
			// campaign had an engine; WKB_MINTUNE armouryFrom=100000 off)
			std::vector<const std::remove_reference_t<decltype(plan->buildingRequirements[0])>*> reqs;
			for (const auto& req : plan->buildingRequirements)
				reqs.push_back(&req);
			if (g.played() > Tune("armouryFrom", 900.0f))
				std::stable_partition(reqs.begin(), reqs.end(), [](const auto* r) { return r->bpBuilding && _stricmp(r->bpBuilding->name.c_str(), "Armoury Stone") == 0; });
			for (const auto* reqp : reqs) {
				const auto& req = *reqp;
				const GameObjBlueprint* bp = req.bpBuilding;
				const GameObjBlueprint* fbp = bp ? gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, bp->name + " Foundation") : nullptr;
				const int cmd = bp ? gs->commands.names.getIndex("Build " + bp->name) : -1;
				// (early, the Shop too: the Tavern's command is refused until one stands)
				const bool shop = early && _stricmp(bp ? bp->name.c_str() : "", "Shop Stone") == 0;
				if (!fbp || cmd < 0 || !(unlocks(bp) || shop) || req.fdAlreadyHaving->eval(&ctx).size() > 0 || HasFoundation(me, fbp))
					continue;
				if (early && !shop && _stricmp(bp->name.c_str(), "Tavern Wood") != 0)
					continue;
				// (wanted by the running plan already: the scripts lay it)
				if (running && req.vdCountNeeded->eval(&ctx) > 0.0f)
					continue;
				// (its cost and a little: the scripts spend every stock as it comes in, a surplus of 300 was
				// never there in a traced game)
				if (food < fbp->getStartingItemValue(Tags::PDITEM_FOOD_COST) || wood < fbp->getStartingItemValue(Tags::PDITEM_WOOD_COST) + 50.0f
					|| gold < fbp->getStartingItemValue(Tags::PDITEM_GOLD_COST) + 20.0f) {
					if (thinks % 6 == 0)
						g.log(BUILDERS, "plan ahead: %s waits for %.0f/%.0f/%.0f (have %.0f/%.0f/%.0f; allowed %d, saving since %.0f)", bp->name.c_str(), fbp->getStartingItemValue(Tags::PDITEM_FOOD_COST),
							fbp->getStartingItemValue(Tags::PDITEM_WOOD_COST), fbp->getStartingItemValue(Tags::PDITEM_GOLD_COST), food, wood, gold,
							(int)StampdownAllowedByCommand(&srv, gs->commands[cmd].stampdownObject ? gs->commands[cmd].stampdownObject : fbp, me), planWaitSince);
					// improvement 3 (WKB_MINOFF 67108864 off): its cost kept back, 5 minutes at most, then 3
					// free (the dear ones were never paid: in 24 games of 90 minutes no Michael Statue, 1000
					// food, and a Wickerman, 1000 wood, in 8)
					if (!(MinOff() & 67108864) && StampdownAllowedByCommand(&srv, gs->commands[cmd].stampdownObject ? gs->commands[cmd].stampdownObject : fbp, me)) {
						if (planWaitSince < 0.0f && now >= planRestUntil)
							planWaitSince = now;
						if (planWaitSince >= 0.0f && now - planWaitSince > 300.0f) {
							planWaitSince = -1.0f;
							planRestUntil = now + 180.0f;
							g.log(BUILDERS, "plan ahead: %s not saved for in 5 minutes", bp->name.c_str());
						}
						if (planWaitSince >= 0.0f) {
							ai.reserveBuild[0] = fbp->getStartingItemValue(Tags::PDITEM_FOOD_COST);
							ai.reserveBuild[1] = fbp->getStartingItemValue(Tags::PDITEM_WOOD_COST) + 50.0f;
							ai.reserveBuild[2] = fbp->getStartingItemValue(Tags::PDITEM_GOLD_COST) + 20.0f;
							return; // (saving for it: not the next one)
						}
					}
					continue; // (the next one that can be paid)
				}
				// (the game's own command must allow it: its tech level, no building of another alignment)
				ServerGameObject* peasant = nullptr;
				for (ServerGameObject* p : AIUtil::Peasants(me))
					if (p->isInteractable() && !ai.ministryHeld.count(p->id)) { peasant = p; break; }
				if (!peasant || !gs->commands[cmd].canBeExecuted(peasant))
					continue;
				OrientedPosition site = req.pdBuildPosition->eval(&ctx);
				if (site.position.x == 0.0f && site.position.z == 0.0f)
					continue;
				site.position = Naval::HomeSite(me, fbp, site.position);
				// (no site comes back as the map's corner too, (5, 5): within 400 m of the palace only)
				if (!palace || (site.position - palace->position).sqlen2xz() > 400.0f * 400.0f)
					continue;
				// (the scripts' site refused: one round the palace, 30 to 200 m out, four ways turned)
				Vector3 yaw(0, 0, 0);
				if (StampdownPlan::getStampdownPlan(&srv, me, fbp, site.position, yaw).status != StampdownPlan::Status::Valid) {
					bool found = false;
					for (float r = 30.0f; r <= 200.0f && !found; r += 10.0f)
						for (int k = 0; k < 24 && !found; k++) {
							const float a = k * 6.2831853f / 24.0f + r * 0.03f;
							const Vector3 q(palace->position.x + r * dm::sin(a), palace->position.y, palace->position.z + r * dm::cos(a));
							for (int t = 0; t < 4 && !found; t++)
								if (StampdownPlan::getStampdownPlan(&srv, me, fbp, q, Vector3(0, t * 1.5707963f, 0)).status == StampdownPlan::Status::Valid) {
									site.position = q;
									yaw = Vector3(0, t * 1.5707963f, 0);
									found = true;
								}
						}
					if (!found) {
						g.log(BUILDERS, "plan ahead: no site for %s", bp->name.c_str());
						continue;
					}
				}
				ServerGameObject* f = srv.stampdownObject(fbp, me, site.position, yaw, false, true);
				if (!f) {
					g.log(BUILDERS, "plan ahead: %s refused at (%.0f, %.0f)", bp->name.c_str(), site.position.x, site.position.z);
					continue;
				}
				handler->sendEvent(Tags::PDEVENT_ON_COMMISSIONED, f);
				planFoundation = f->id;
				planSince = now;
				planWaitSince = -1.0f;
				g.board.report("builders.planLaid", g.board.get("builders.planLaid") + 1);
				g.log(BUILDERS, "plan ahead: %s laid at (%.0f, %.0f) from \"%s\"", bp->name.c_str(), site.position.x, site.position.z, gs->commissions.getString(plan).c_str());
				sendBuilders(g, f, 3);
				return;
			}
			// The Pagan top tier past the plan (improvement 3, WKB_MINOFF 67108864 off): the Undead Legion
			// is researched at the Arcanum, which needs an Observatory, and neither is in the Pure Pagan
			// Building Commission (24 games of 90 minutes: a Hall of Warriors in most, an Arcanum in none).
			// Once a Black Mass or Hall of Warriors stands: the Observatory, then the Arcanum, as above
			// (their cost kept back while the game would allow them), round the palace.
			if (MinOff() & 67108864)
				return;
			const GameObjBlueprint* blackMass = gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, "Black Mass");
			const GameObjBlueprint* hall = gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, "Hall Of Warriors");
			if (!palace || !((blackMass && HasFoundation(me, blackMass)) || (hall && HasFoundation(me, hall))))
				return;
			for (const char* name : { "Observatory", "Arcanum" }) {
				const GameObjBlueprint* bp = gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, name);
				const GameObjBlueprint* fbp = gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, std::string(name) + " Foundation");
				const int cmd = gs->commands.names.getIndex(std::string("Build ") + name);
				if (!bp || !fbp || cmd < 0)
					return;
				if (HasFoundation(me, bp) || HasFoundation(me, fbp))
					continue; // (built or going up: the next)
				if (!StampdownAllowedByCommand(&srv, gs->commands[cmd].stampdownObject ? gs->commands[cmd].stampdownObject : fbp, me))
					return; // (not yet: the Arcanum waits for the Observatory)
				const float cf = fbp->getStartingItemValue(Tags::PDITEM_FOOD_COST), cw = fbp->getStartingItemValue(Tags::PDITEM_WOOD_COST), cg = fbp->getStartingItemValue(Tags::PDITEM_GOLD_COST);
				if (food < cf || wood < cw + 50.0f || gold < cg + 20.0f) {
					if (planWaitSince < 0.0f && now >= planRestUntil)
						planWaitSince = now;
					if (planWaitSince >= 0.0f && now - planWaitSince > 300.0f) {
						planWaitSince = -1.0f;
						planRestUntil = now + 180.0f;
					}
					if (planWaitSince >= 0.0f) {
						ai.reserveBuild[0] = cf;
						ai.reserveBuild[1] = cw + 50.0f;
						ai.reserveBuild[2] = cg + 20.0f;
					}
					if (thinks % 6 == 0)
						g.log(BUILDERS, "top tier: %s waits for %.0f/%.0f/%.0f (have %.0f/%.0f/%.0f)", name, cf, cw, cg, food, wood, gold);
					return;
				}
				bool found = false;
				Vector3 at, yaw(0, 0, 0);
				for (float r = 30.0f; r <= 200.0f && !found; r += 10.0f)
					for (int k = 0; k < 24 && !found; k++) {
						const float a = k * 6.2831853f / 24.0f + r * 0.03f;
						const Vector3 q(palace->position.x + r * dm::sin(a), palace->position.y, palace->position.z + r * dm::cos(a));
						for (int t = 0; t < 4 && !found; t++)
							if (StampdownPlan::getStampdownPlan(&srv, me, fbp, q, Vector3(0, t * 1.5707963f, 0)).status == StampdownPlan::Status::Valid) {
								at = q;
								yaw = Vector3(0, t * 1.5707963f, 0);
								found = true;
							}
					}
				if (!found) {
					g.log(BUILDERS, "top tier: no site for %s", name);
					return;
				}
				ServerGameObject* f = srv.stampdownObject(fbp, me, at, yaw, false, true);
				if (!f)
					return;
				planFoundation = f->id;
				planSince = now;
				planWaitSince = -1.0f;
				g.board.report("builders.topLaid", g.board.get("builders.topLaid") + 1);
				g.log(BUILDERS, "top tier: %s laid at (%.0f, %.0f)", name, at.x, at.z);
				sendBuilders(g, f, 3);
				return;
			}
		}
		// Mills (improvement 1, WKB_MINOFF 4194304 off): a farmer or woodcutter who passes a Windmill or
		// Sawmill within 40 m on his way to deliver doubles his load. The Kingmaker scripts almost never
		// want one, so from minute 5 the Builders lay one beside each store (Manor, Keep, Castle,
		// Palace, Village, Warehouse) that five farms or five woodcutters deliver to, on their side of
		// it: every way home passes there. The bigger crowd first; three peasants build it.
		bool millAhead(Government& g) {
			Server& srv = g.server;
			ServerGameObject* me = g.player();
			const GameSet* gs = srv.gameSet.get();
			const float wood = me->getItem(Tags::PDITEM_WOOD), gold = me->getItem(Tags::PDITEM_GOLD), food = me->getItem(Tags::PDITEM_FOOD);
			std::vector<ServerGameObject*> stores, mills[2], farms;
			std::vector<ServerGameObject*> todo{ me };
			auto isStore = [](const std::string& n) {
				return n == "Manor" || n.rfind("Keep", 0) == 0 || n.rfind("Castle", 0) == 0 || n.rfind("Palace", 0) == 0 || n == "Village Wood" || n == "Warehouse Stone";
			};
			while (!todo.empty()) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (const auto& [t, children] : o->children)
					for (CommonGameObject* c : children) {
						auto* b = (ServerGameObject*)c;
						if (b->deleted || b->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							continue;
						todo.push_back(b);
						if (b->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
							continue;
						const std::string& n = b->blueprint->name;
						if (isStore(n))
							stores.push_back(b);
						else if (n.rfind("Windmill", 0) == 0)
							mills[0].push_back(b); // (its foundation too)
						else if (n.rfind("Sawmill", 0) == 0)
							mills[1].push_back(b);
						else if (n.find("Farm") != std::string::npos && n.find("Foundation") == std::string::npos)
							farms.push_back(b);
					}
			}
			// Not while the Manor is a Manor: the first Windmill or Sawmill finished turns it into the
			// Renaissance Keep, Keep_Tech, whatever the General's alignment (mill3, the fair maps: Elinor's
			// Celestial and Belisar's Pagan plans ended in Keep_Tech, 12 of 24 won against 14, 52 characters
			// at minute 40 against 84). Once its own Keep stands (Monastery, Temple), a mill is only a mill.
			if (stores.empty() || std::any_of(stores.begin(), stores.end(), [](auto* s) { return s->blueprint->name == "Manor"; }))
				return false;
			std::sort(stores.begin(), stores.end(), [](auto* a, auto* b) { return a->id < b->id; });
			auto nearestStore = [&](const Vector3& p) {
				ServerGameObject* best = nullptr;
				for (ServerGameObject* s : stores)
					if ((s->position - p).sqlen2xz() < 200.0f * 200.0f && (!best || (s->position - p).sqlen2xz() < (best->position - p).sqlen2xz()))
						best = s;
				return best;
			};
			// the crowds: farms (one farmer each) and the trees being cut, by the store they deliver to
			struct Crowd { int n = 0; float x = 0.0f, z = 0.0f; };
			std::map<uint32_t, Crowd> crowd[2];
			for (ServerGameObject* f : farms)
				if (ServerGameObject* s = nearestStore(f->position)) { Crowd& c = crowd[0][s->id]; c.n++; c.x += f->position.x; c.z += f->position.z; }
			double tripSum = 0.0;
			int trips = 0;
			for (ServerGameObject* p : AIUtil::Peasants(me)) {
				Order* o = p->orderConfig.getCurrentOrder();
				if (!o || gs->orders.getString(o->blueprint->bpid).find("Chop") == std::string::npos)
					continue;
				Task* t = o->getCurrentTask();
				const Vector3 at = t && t->target ? t->target->position : p->position;
				{
					// (the way home: the tree to its nearest store, for the census)
					float d2 = 1e12f;
					for (ServerGameObject* s : stores)
						d2 = std::min(d2, (s->position - at).sqlen2xz());
					tripSum += std::sqrt(d2);
					trips++;
				}
				if (ServerGameObject* s = nearestStore(at)) { Crowd& c = crowd[1][s->id]; c.n++; c.x += at.x; c.z += at.z; }
			}
			if (trips) {
				g.board.report("economy.woodTrip", tripSum / trips);
				g.board.report("economy.woodcutters", trips);
			}
			// the biggest crowd without a mill within 60 m of its store
			int kind = -1;
			ServerGameObject* store = nullptr;
			int most = 4;
			for (int k = 0; k < 2; k++)
				for (ServerGameObject* s : stores) {
					auto it = crowd[k].find(s->id);
					if (it == crowd[k].end() || it->second.n <= most)
						continue;
					if (std::any_of(mills[k].begin(), mills[k].end(), [&](auto* m) { return (m->position - s->position).sqlen2xz() < 60.0f * 60.0f; }))
						continue;
					most = it->second.n; kind = k; store = s;
				}
			if (!store)
				return false;
			const char* name = kind == 0 ? "Windmill" : "Sawmill";
			const GameObjBlueprint* fbp = gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, std::string(name) + " Foundation");
			int cmd = gs->commands.names.getIndex(std::string("Build ") + name);
			if (!fbp || cmd < 0)
				return false;
			// (the game's own command must allow it, its cost aside: a Guildhall. Half the Generals had
			// none at 45 minutes (the fair maps, seed 1: 8 of 16), so then the Guildhall first: 200 wood,
			// and its farm researches too)
			AIController& ai = me->aiController;
			bool guild = false;
			if (!StampdownAllowedByCommand(&srv, gs->commands[cmd].stampdownObject ? gs->commands[cmd].stampdownObject : fbp, me)) {
				const GameObjBlueprint* gbp = gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, "Guildhall Stone Foundation");
				const int gcmd = gs->commands.names.getIndex("Build Guildhall Stone");
				if ((MinOff() & 16777216) || !gbp || gcmd < 0 || HasFoundation(me, gbp)
					|| HasFoundation(me, gs->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, "Guildhall Stone")) // (one going up)
					|| !StampdownAllowedByCommand(&srv, gs->commands[gcmd].stampdownObject ? gs->commands[gcmd].stampdownObject : gbp, me))
					return false;
				name = "Guildhall Stone";
				fbp = gbp;
				cmd = gcmd;
				guild = true;
			}
			if (food < fbp->getStartingItemValue(Tags::PDITEM_FOOD_COST) || wood < fbp->getStartingItemValue(Tags::PDITEM_WOOD_COST) + 50.0f
				|| gold < fbp->getStartingItemValue(Tags::PDITEM_GOLD_COST) + 20.0f) {
				// the wood kept back for it (the scripts spend every stock as it comes in: without, 4 mills
				// in 24 games), 4 minutes at most, then 2 minutes free
				const float now = g.now();
				if (millWaitSince < 0.0f && now >= millRestUntil)
					millWaitSince = now;
				if (millWaitSince >= 0.0f && now - millWaitSince > 240.0f) {
					millWaitSince = -1.0f;
					millRestUntil = now + 120.0f;
					g.log(BUILDERS, "mill: %s at %s %u not saved for in 4 minutes (wood %.0f)", name, store->blueprint->name.c_str(), store->id, wood);
				}
				ai.reserveBuild[1] = millWaitSince >= 0.0f && !(MinOff() & 8388608) ? fbp->getStartingItemValue(Tags::PDITEM_WOOD_COST) + 50.0f : 0.0f;
				if (thinks % 6 == 0)
					g.log(BUILDERS, "mill: %s for %d at %s %u waits for wood %.0f, gold %.0f", name, most, store->blueprint->name.c_str(), store->id, wood, gold);
				return millWaitSince >= 0.0f; // (saving: the plan ahead waits too)
			}
			ServerGameObject* peasant = nullptr;
			for (ServerGameObject* p : AIUtil::Peasants(me))
				if (p->isInteractable() && !ai.ministryHeld.count(p->id)) { peasant = p; break; }
			if (!peasant)
				return false;
			ai.reserveBuild[1] = 0.0f; // (spent now)
			millWaitSince = -1.0f;
			// the site: as near the store as there is room, on the crowd's side
			const Crowd& c = crowd[kind][store->id];
			float tx = c.x / c.n - store->position.x, tz = c.z / c.n - store->position.z;
			const float tl = std::sqrt(tx * tx + tz * tz);
			if (tl > 1.0f) { tx /= tl; tz /= tl; } else { tx = 0.0f; tz = 1.0f; }
			float bestScore = 1e9f;
			Vector3 site, yaw(0, 0, 0);
			for (float r = 16.0f; r <= (guild ? 80.0f : 46.0f); r += 3.0f)
				for (int k = 0; k < 24; k++) {
					const float a = k * 6.2831853f / 24.0f;
					const float dx = (float)dm::sin(a), dz = (float)dm::cos(a);
					const float score = r - 12.0f * (dx * tx + dz * tz);
					if (score >= bestScore)
						continue;
					const Vector3 q(store->position.x + r * dx, store->position.y, store->position.z + r * dz);
					for (int t = 0; t < 4; t++)
						if (StampdownPlan::getStampdownPlan(&srv, me, fbp, q, Vector3(0, t * 1.5707963f, 0)).status == StampdownPlan::Status::Valid) {
							bestScore = score; site = q; yaw = Vector3(0, t * 1.5707963f, 0);
							break;
						}
				}
			if (bestScore == 1e9f) {
				millNoSiteUntil = g.now() + 120.0f;
				if (thinks % 6 == 0)
					g.log(BUILDERS, "mill: no site for a %s at %s %u", name, store->blueprint->name.c_str(), store->id);
				return false;
			}
			ServerGameObject* f = srv.stampdownObject(fbp, me, site, yaw, false, true);
			if (!f)
				return false;
			planFoundation = f->id;
			planSince = g.now();
			const char* key = guild ? "builders.guildhalls" : kind == 0 ? "builders.windmills" : "builders.sawmills";
			g.board.report(key, g.board.get(key) + 1);
			g.log(BUILDERS, "mill: %s laid at (%.0f, %.0f) for %d %s at %s %u", name, site.x, site.z, most, kind == 0 ? "farms" : "woodcutters", store->blueprint->name.c_str(), store->id);
			sendBuilders(g, f, 3);
			return true;
		}
		static bool HasFoundation(ServerGameObject* me, const GameObjBlueprint* fbp) {
			std::vector<ServerGameObject*> todo{ me };
			while (!todo.empty()) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (const auto& [t, children] : o->children)
					for (CommonGameObject* c : children) {
						auto* b = (ServerGameObject*)c;
						if (b->deleted || b->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							continue;
						if (b->blueprint == fbp)
							return true;
						todo.push_back(b);
					}
			}
			return false;
		}
		// The first Barracks (2026-12-09, WKB_MINTUNE barracksRescue=0 off): the scripts lay it at the
		// start, and on some maps nobody builds it (Lakes, Elinor in slot 1: at (445, 245), 0 workers
		// for 27 minutes; no soldier trained, 140-180 food unspent at minute 9, the peasants cut down
		// at minute 12; Heavy Forest seed 5, 31 minutes). The site is a city building's under the
		// players' own rules, inside the ring and reachable: the scripts just never keep builders on it. From minute 2 with no Barracks standing, Builders takes the
		// foundation as its plan (three builders, the plan's own upkeep): it stood 50 s later.
		uint32_t rescueId = 0;
		float rescueSince = 0.0f;
		void barracksRescue(Government& g) {
			if (Tune("barracksRescue", 1.0f) <= 0.0f || g.played() < 120.0f)
				return;
			Server& srv = g.server;
			ServerGameObject* me = g.player();
			const float now = g.now();
			if (planFoundation && planFoundation != rescueId)
				return; // (the plan busy with its own)
			ServerGameObject* found = nullptr;
			bool standing = false;
			std::vector<ServerGameObject*> todo{ me };
			while (!todo.empty()) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (const auto& [t, children] : o->children)
					for (CommonGameObject* c : children) {
						auto* b = (ServerGameObject*)c;
						if (b->deleted || b->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							continue;
						todo.push_back(b);
						if (b->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || b->blueprint->name.rfind("Barracks", 0) != 0)
							continue;
						if (b->blueprint->name.find("Foundation") == std::string::npos)
							standing = true;
						else if (!found || b->id < found->id)
							found = b;
					}
			}
			if (standing || !found) {
				if (rescueId && planFoundation == rescueId && standing) {
					g.log(BUILDERS, "barracks rescue: %u stands", rescueId);
					board(g, "builders.barracksRescued");
				}
				if (!found || standing)
					rescueId = 0;
				return;
			}
			if (rescueId != found->id) {
				rescueId = found->id;
				rescueSince = now;
				planFoundation = found->id;
				planSince = now;
				g.log(BUILDERS, "barracks rescue: %u at (%.0f, %.0f) taken on", found->id, found->position.x, found->position.z);
				sendBuilders(g, found, 3 - (int)planBuilders.size());
			}
		}
		static void board(Government& g, const char* key) { g.board.report(key, g.board.get(key) + 1); }
		void sendBuilders(Government& g, ServerGameObject* f, int want) {
			if (want <= 0)
				return;
			Server& srv = g.server;
			ServerGameObject* me = g.player();
			AIController& ai = me->aiController;
			const int build = srv.gameSet->orders.names.getIndex("Build");
			if (build < 0)
				return;
			std::vector<ServerGameObject*> peasants = AIUtil::Peasants(me);
			std::sort(peasants.begin(), peasants.end(), [&](ServerGameObject* a, ServerGameObject* b) {
				const float da = (a->position - f->position).sqlen2xz(), db = (b->position - f->position).sqlen2xz();
				return da != db ? da < db : a->id < b->id; });
			for (ServerGameObject* p : peasants) {
				if (want <= 0)
					break;
				if (!p->isInteractable() || ai.ministryHeld.count(p->id) || ai.navalUnits.count(p->id) || Lodged(p))
					continue;
				if (p->orderConfig.addOrder(&srv.gameSet->orders[build], Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, f)) {
					ai.ministryHeld.insert(p->id);
					planBuilders.push_back(p->id);
					want--;
				}
			}
		}

		void think(Government& g) override {
			if (MinOff() & 4) return;
			Server& srv = g.server;
			ServerGameObject* me = g.player();
			if (!me)
				return;
			g_items.update(srv.gameSet.get());
			for (float& r : me->aiController.reserveBuild)
				r = 0.0f; // (millAhead and planAhead keep it while they save)
			// the gold a colony's Manor or its Castle waits on (Naval.cpp, improvement 8, WKB_MINOFF 536870912
			// off): kept back, and so mined for (EconomyNeeds' saving)
			if (!(MinOff() & 536870912))
				me->aiController.reserveBuild[2] = std::max({ me->aiController.reserveBuild[2], me->aiController.naval.castleGold, me->aiController.naval.manorGold });
			barracksRescue(g);
			planAhead(g);
			if (g_items.si < 0 || g_items.siCap < 0 || g_items.repair < 0)
				return;
			const float now = g.now();
			AIController& ai = me->aiController;
			// the repairs done (or given up after 2 minutes): their peasants back to the scripts
			for (auto it = repairing.begin(); it != repairing.end();) {
				ServerGameObject* b = srv.findObject(it->first);
				ServerGameObject* p = srv.findObject(it->second.first);
				const bool done = !b || b->deleted || b->getItem(g_items.si) >= b->getItem(g_items.siCap) * 0.98f;
				if (done || !p || p->deleted || now - it->second.second > 120.0f) {
					ai.ministryHeld.erase(it->second.first);
					if (done && b)
						g.board.report("builders.repaired", g.board.get("builders.repaired") + 1);
					it = repairing.erase(it);
				}
				else
					++it;
			}
			// two repairers at a time; after a raid (3 damaged buildings and more, no threat at home now)
			// up to "repairAfterRaid" (5; 2: as before), so the town stands again before the next one
			// (the threat at home is held as a fading peak: under 20 is gone)
			const int raidRepairs = (int)Tune("repairAfterRaid", 5.0f);
			if (repairing.size() >= (size_t)std::max(2, raidRepairs))
				return;
			std::vector<ServerGameObject*> damaged;
			std::vector<ServerGameObject*> todo{ me };
			while (!todo.empty()) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (const auto& [t, children] : o->children)
					for (CommonGameObject* c : children) {
						auto* b = (ServerGameObject*)c;
						if (b->deleted || b->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							continue;
						todo.push_back(b);
						const float cap = b->getItem(g_items.siCap);
						if (b->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && cap > 0.0f && b->getItem(g_items.si) < 0.7f * cap && !repairing.count(b->id)
							&& b->blueprint->name.find("Foundation") == std::string::npos)
							damaged.push_back(b);
					}
			}
			std::sort(damaged.begin(), damaged.end(), [](auto* a, auto* b) { return a->id < b->id; });
			const Command& cmd = srv.gameSet->commands[g_items.repair];
			std::vector<ServerGameObject*> peasants = AIUtil::Peasants(me);
			const size_t most = damaged.size() + repairing.size() >= 3 && g.board.get("intel.threat.home") < 20.0 ? (size_t)std::max(2, raidRepairs) : 2;
			for (ServerGameObject* b : damaged) {
				if (repairing.size() >= most)
					break;
				if (!Seen::EnemiesNear(me, b->position, 40.0f, false).empty())
					continue;
				ServerGameObject* best = nullptr;
				for (ServerGameObject* p : peasants)
					if (!ai.ministryHeld.count(p->id) && cmd.canBeExecuted(p, b) && (!best || (p->position - b->position).sqlen2xz() < (best->position - b->position).sqlen2xz()))
						best = p;
				if (!best)
					continue;
				cmd.execute(best, b, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
				ai.ministryHeld.insert(best->id);
				repairing[b->id] = { best->id, now };
				g.log(BUILDERS, "peasant %u repairs %s %u (%.0f of %.0f)", best->id, b->blueprint->name.c_str(), b->id, b->getItem(g_items.si), b->getItem(g_items.siCap));
			}
		}
		void save(const Government& g, std::vector<std::string>& lines) const override {
			for (const auto& [b, r] : repairing)
				lines.push_back("repair " + std::to_string(b) + " " + std::to_string(r.first) + " " + Num(r.second));
			if (millWaitSince >= 0.0f || millRestUntil > 0.0f)
				lines.push_back("mill " + Num(millWaitSince) + " " + Num(millRestUntil) + " "
					+ Num(g.player() ? g.player()->aiController.reserveBuild[1] : 0.0f));
			if (planWaitSince >= 0.0f || planRestUntil > 0.0f)
				lines.push_back("pwait " + Num(planWaitSince) + " " + Num(planRestUntil));
			if (millNoSiteUntil > 0.0f)
				lines.push_back("millnosite " + Num(millNoSiteUntil));
			if (const ServerGameObject* me = g.player(); me && (me->aiController.reserveBuild[0] > 0.0f || me->aiController.reserveBuild[2] > 0.0f))
				lines.push_back("reserve " + Num(me->aiController.reserveBuild[0]) + " " + Num(me->aiController.reserveBuild[1]) + " "
					+ Num(me->aiController.reserveBuild[2]));
			if (rescueId)
				lines.push_back("rescue " + std::to_string(rescueId) + " " + Num(rescueSince));
			if (planFoundation) {
				std::string l = "plan " + std::to_string(planFoundation) + " " + Num(planSince);
				for (uint32_t id : planBuilders)
					l += " " + std::to_string(id);
				lines.push_back(l);
			}
		}
		void load(Government& g, const std::string& line) override {
			unsigned b = 0, p = 0;
			float since = 0.0f;
			if (sscanf(line.c_str(), "pwait %f %f", &planWaitSince, &planRestUntil) == 2)
				return;
			if (sscanf(line.c_str(), "millnosite %f", &millNoSiteUntil) == 1)
				return;
			if (sscanf(line.c_str(), "rescue %u %f", &rescueId, &rescueSince) == 2)
				return;
			if (float r[3]; sscanf(line.c_str(), "reserve %f %f %f", &r[0], &r[1], &r[2]) == 3) {
				if (ServerGameObject* me = g.player())
					for (int i = 0; i < 3; i++)
						me->aiController.reserveBuild[i] = r[i];
				return;
			}
			if (float reserve = 0.0f; sscanf(line.c_str(), "mill %f %f %f", &millWaitSince, &millRestUntil, &reserve) == 3) {
				if (ServerGameObject* me = g.player())
					me->aiController.reserveBuild[1] = reserve;
				return;
			}
			if (line.rfind("plan ", 0) == 0) {
				std::istringstream in(line.substr(5));
				in >> planFoundation >> planSince;
				planBuilders.clear();
				for (uint32_t id; in >> id;) {
					planBuilders.push_back(id);
					if (ServerGameObject* me = g.player())
						me->aiController.ministryHeld.insert(id);
				}
				return;
			}
			if (sscanf(line.c_str(), "repair %u %u %f", &b, &p, &since) == 3) {
				repairing[b] = { p, since };
				if (ServerGameObject* me = g.player())
					me->aiController.ministryHeld.insert(p);
			}
		}
	};

	// ---- Research ----
	struct Research : Department {
		uint8_t id() const override { return RESEARCH; }
		float period() const override { return 15.0f; }

		// The top tier (improvement 3, WKB_MINOFF 67108864 off): the researches that bring it, in this
		// order, done as soon as one can be paid (not from a surplus: the scripts spend every stock as it
		// comes in), and while one could be done but for its cost, that cost kept back from the scripts'
		// purchases, 5 minutes at most, then 3 free. In 24 games of 90 minutes no AI had an Undead Legion,
		// a Gunner, a Rocket Launcher or Michael, and Abaddon once. (Their costs from the game set's
		// research commands, as the help gives them.)
		float topWaitSince = -1.0f, topRestUntil = 0.0f;
		// a top-tier research ordered: not again for 700 s (the sacrifices stay possible while their unit
		// lives, one at a time: with Abaddon on the field "Sacrifice for Abaddon" was ordered every 30 s for
		// half an hour, doing nothing, and no other research got a turn)
		std::map<int, float> topOrdered;
		bool topTier(Government& g, ServerGameObject* me) {
			struct Top { const char* command; float cost[3]; };
			static const Top TOP[] = {
				{ "Research Undead Legion", { 800.0f, 0.0f, 200.0f } }, { "Research Sacrifice for Abaddon", { 0.0f, 0.0f, 200.0f } },
				{ "Research Crusade", { 500.0f, 0.0f, 300.0f } }, // (the Statue of the Archangel needs it, or an Observatory)
				{ "Research Sacrifice for Michael", { 0.0f, 0.0f, 0.0f } }, { "Research Celestial Gunpowder", { 0.0f, 100.0f, 300.0f } },
				{ "Research Gunpowder", { 0.0f, 500.0f, 200.0f } }, { "Research Rocketry", { 0.0f, 700.0f, 200.0f } },
			};
			Server& srv = g.server;
			const GameSet* gs = srv.gameSet.get();
			std::vector<ServerGameObject*> idle, todo{ me };
			while (!todo.empty()) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (const auto& [t, children] : o->children)
					for (CommonGameObject* c : children) {
						auto* b = (ServerGameObject*)c;
						if (b->deleted || b->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							continue;
						todo.push_back(b);
						if (b->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && !b->orderConfig.getCurrentOrder())
							idle.push_back(b);
					}
			}
			std::sort(idle.begin(), idle.end(), [](auto* a, auto* b) { return a->id < b->id; });
			auto possible = [&](const Command& cmd, ServerGameObject* b) {
				SrvScriptContext ctx(&srv, b);
				auto _ = ctx.selectedObject.change(b);
				return std::all_of(cmd.iconConditions.begin(), cmd.iconConditions.end(), [&](int eq) { return eq < 0 || gs->equations[eq]->booleval(&ctx); })
					&& std::all_of(cmd.conditionsImpossible.begin(), cmd.conditionsImpossible.end(), [&](GSCondition* c) { return c->test->booleval(&ctx); });
			};
			const float now = g.now();
			for (const Top& top : TOP) {
				const int ci = gs->commands.names.getIndex(top.command);
				if (ci < 0)
					continue;
				const Command& cmd = gs->commands[ci];
				if (auto it = topOrdered.find(ci); it != topOrdered.end() && now - it->second < 700.0f)
					continue;
				for (ServerGameObject* b : idle) {
					if (std::find(b->blueprint->offeredCommands.begin(), b->blueprint->offeredCommands.end(), &cmd) == b->blueprint->offeredCommands.end())
						continue;
					if (cmd.canBeExecuted(b)) {
						cmd.execute(b, nullptr, Tags::ORDERASSIGNMODE_DO_FIRST);
						topOrdered[ci] = now;
						topWaitSince = -1.0f;
						g.board.report("research.top", g.board.get("research.top") + 1);
						g.log(RESEARCH, "top tier: %s at %s %u", top.command, b->blueprint->name.c_str(), b->id);
						return true;
					}
					if (!possible(cmd, b))
						continue;
					// (possible but for its cost: kept back)
					if (topWaitSince < 0.0f && now >= topRestUntil)
						topWaitSince = now;
					if (topWaitSince >= 0.0f && now - topWaitSince > 300.0f) {
						topWaitSince = -1.0f;
						topRestUntil = now + 180.0f;
						g.log(RESEARCH, "top tier: %s not saved for in 5 minutes", top.command);
					}
					if (topWaitSince < 0.0f)
						return false;
					for (int r = 0; r < 3; r++)
						me->aiController.reserveResearch[r] = top.cost[r];
					if (thinks % 4 == 0)
						g.log(RESEARCH, "top tier: saving for %s at %s %u", top.command, b->blueprint->name.c_str(), b->id);
					return true;
				}
			}
			return false;
		}
		void save(const Government& g, std::vector<std::string>& lines) const override {
			const ServerGameObject* me = g.player();
			if (topWaitSince >= 0.0f || topRestUntil > 0.0f || (me && (me->aiController.reserveResearch[0] > 0.0f || me->aiController.reserveResearch[1] > 0.0f || me->aiController.reserveResearch[2] > 0.0f)))
				lines.push_back("top " + Num(topWaitSince) + " " + Num(topRestUntil) + " " + Num(me ? me->aiController.reserveResearch[0] : 0.0f) + " "
					+ Num(me ? me->aiController.reserveResearch[1] : 0.0f) + " " + Num(me ? me->aiController.reserveResearch[2] : 0.0f));
			for (const auto& [ci, at] : topOrdered)
				lines.push_back("topordered " + std::to_string(ci) + " " + Num(at));
		}
		void load(Government& g, const std::string& line) override {
			float r[3] = {};
			int ci = 0;
			float at = 0.0f;
			if (sscanf(line.c_str(), "topordered %d %f", &ci, &at) == 2) {
				topOrdered[ci] = at;
				return;
			}
			if (sscanf(line.c_str(), "top %f %f %f %f %f", &topWaitSince, &topRestUntil, &r[0], &r[1], &r[2]) == 5)
				if (ServerGameObject* me = g.player())
					for (int i = 0; i < 3; i++)
						me->aiController.reserveResearch[i] = r[i];
		}

		void think(Government& g) override {
			if (MinOff() & 8) return;
			Server& srv = g.server;
			ServerGameObject* me = g.player();
			if (!me || g.played() < 360.0f)
				return;
			for (float& r : me->aiController.reserveResearch)
				r = 0.0f;
			if (!(MinOff() & 67108864) && !(MinOff() & 524288) && topTier(g, me))
				return;
			// a surplus over what War and the reserves need; near the population limit (90 %), when
			// fighters can't be trained any more, half that, military first (improvement 7: alone under
			// Plus v9.5 the ministries built half again as many buildings and ended at the same population)
			const bool full = !(MinOff() & 32768) && g.board.get("labour.full") >= 0.9;
			// (the researches that unlock units first, from half the surplus: WKB_MINOFF 524288 off.
			// They ranked last before, as neither military nor economy, and no AI had them)
			const bool unlocks = !(MinOff() & 524288);
			const float f = full || unlocks ? 0.5f : 1.0f;
			if (me->getItem(Tags::PDITEM_FOOD) < 800.0f * f || me->getItem(Tags::PDITEM_WOOD) < 400.0f * f || me->getItem(Tags::PDITEM_GOLD) < 300.0f * f)
				return;
			const bool surplus = !(me->getItem(Tags::PDITEM_FOOD) < 800.0f * (full ? 0.5f : 1.0f) || me->getItem(Tags::PDITEM_WOOD) < 400.0f * (full ? 0.5f : 1.0f)
				|| me->getItem(Tags::PDITEM_GOLD) < 300.0f * (full ? 0.5f : 1.0f));
			const GameSet* gs = srv.gameSet.get();
			const bool military = full || g.personality.aggression >= 0.5f;
			static const char* const UNLOCK[] = { "Gunpowder", "Rocketry", "Espionage", "Bayonet", "Trebuchet", "Undead Legion", "Infernal Engine", "Sacrifice for",
				"Ghost Army", "Charm of Madness", "Malleus", "Crusade", "Chivalry", "Upgrade Holy Chapter", "Greek Fire", "Grapeshot" };
			static const char* const MILITARY[] = { "Infantry", "Cavalry", "Crossbow", "Gunpowder", "Arrow", "Blade", "Armour", "Barding", "Chivalry", "Grapeshot", "Greek Fire" };
			static const char* const ECONOMY[] = { "Sawmill", "Windmill", "Plough", "Crop", "Banking", "Harness", "Alchemy" };
			auto kindOf = [&](const std::string& name) {
				if (unlocks)
					for (const char* w : UNLOCK) if (name.find(w) != std::string::npos) return 0;
				for (const char* w : MILITARY) if (name.find(w) != std::string::npos) return 1;
				for (const char* w : ECONOMY) if (name.find(w) != std::string::npos) return 2;
				return 3;
			};
			std::vector<ServerGameObject*> buildings, todo{ me };
			while (!todo.empty()) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (const auto& [t, children] : o->children)
					for (CommonGameObject* c : children) {
						auto* b = (ServerGameObject*)c;
						if (b->deleted || b->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							continue;
						todo.push_back(b);
						if (b->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && !b->orderConfig.getCurrentOrder())
							buildings.push_back(b);
					}
			}
			std::sort(buildings.begin(), buildings.end(), [](auto* a, auto* b) { return a->id < b->id; });
			const Command* best = nullptr;
			ServerGameObject* where = nullptr;
			int bestRank = 99;
			for (ServerGameObject* b : buildings)
				for (const Command* cmd : b->blueprint->offeredCommands) {
					const std::string& name = gs->commands.getString(cmd);
					if (name.rfind("Research ", 0) != 0 || !cmd->canBeExecuted(b))
						continue;
					const int kind = kindOf(name);
					if (kind != 0 && !surplus)
						continue; // (from half the surplus the unlocks only)
					const int rank = kind == 0 ? 0 : kind == 3 ? 3 : (kind == 1) == military ? 1 : 2;
					if (rank < bestRank) { bestRank = rank; best = cmd; where = b; }
				}
			if (!best)
				return;
			best->execute(where, nullptr, Tags::ORDERASSIGNMODE_DO_FIRST);
			const std::string& name = gs->commands.getString(best);
			g.board.report("research.ordered", g.board.get("research.ordered") + 1);
			g.log(RESEARCH, "%s at %s %u", name.c_str(), where->blueprint->name.c_str(), where->id);
		}
	};
}

// Economy's asks, from its reports (Economy::think): gold miners while gold doesn't come in
void EconomyNeeds(Government& g)
{
	ServerGameObject* me = g.player();
	if (!me)
		return;
	const float now = g.now();
	const double gold = g.board.get("economy.gold"), income = g.board.get("economy.gold.income");
	// Gold only when it is in the way: a fighter its buildings can train (possible now) costs more gold
	// than there is. (Asked for whenever gold didn't come in, the miners came from the wood and cost a
	// third of the soldiers one against one, while the gold stayed unspent: 400-500 at the end.)
	double goldNeeded = 0.0;
	if (g.played() > 180.0f && g.department(ECONOMY) && g.department(ECONOMY)->thinks % 15 == 0) {
		Server& srv = g.server;
		const GameSet* gs = srv.gameSet.get();
		std::vector<ServerGameObject*> todo{ me };
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [t, children] : o->children)
				for (CommonGameObject* c : children) {
					auto* b = (ServerGameObject*)c;
					if (b->deleted || b->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
						continue;
					todo.push_back(b);
					if (b->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
						continue;
					for (const Command* cmd : b->blueprint->offeredCommands) {
						const std::string& name = gs->commands.getString(cmd);
						if (name.rfind("Spawn ", 0) != 0)
							continue;
						const GameObjBlueprint* type = gs->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, name.substr(6));
						const float cost = type ? type->getStartingItemValue(Tags::PDITEM_GOLD_COST) : 0.0f;
						if (!type || cost <= gold || AIUtil::TypeClass(type) == 0)
							continue;
						SrvScriptContext cctx(&srv, b);
						auto _s = cctx.selectedObject.change(b);
						if (std::all_of(cmd->conditionsImpossible.begin(), cmd->conditionsImpossible.end(), [&](GSCondition* cond) { return cond->test->booleval(&cctx); }))
							goldNeeded = std::max(goldNeeded, (double)cost);
					}
				}
		}
		g.board.report("economy.goldForFighters", goldNeeded);
	}
	else
		goldNeeded = g.board.get("economy.goldForFighters");
	// and for Research (it spends a surplus from 300 gold), with wood to spare only: alone, the gold this
	// mined gave Belisar 212 characters at 30 minutes against 135
	if (goldNeeded < 300.0 && g.board.get("economy.wood") > 600.0)
		goldNeeded = 300.0;
	// and for the specialists (WKB_MINOFF 524288 off): from minute 8, 400. Every special unit and the
	// plan's buildings cost gold, and the scripts mine none: the gold stayed at the start's 200 and
	// below the whole game, so none of them was ever paid for
	if (!(MinOff() & 524288) && g.played() > Tune("goldFrom", 480.0f))
		goldNeeded = std::max(goldNeeded, 400.0);
	// and for the top tier being saved for (improvement 3, WKB_MINOFF 67108864 off): its gold and a little,
	// with more miners the dearer it is (saving 300 gold for Crusade, Belisar's gold stayed at 5-50 for
	// 20 minutes with 3-4 miners asked for only while the income was under 20)
	const float saving = (MinOff() & 67108864) ? 0.0f : std::max(me->aiController.reserveBuild[2], me->aiController.reserveResearch[2]);
	if (saving > 0.0f)
		goldNeeded = std::max(goldNeeded, (double)saving + 50.0);
	g.board.report("economy.goldNeeded", goldNeeded);
	int want = goldNeeded > gold && income < 20.0 ? 3 + (g.personality.aggression > 0.5f ? 1 : 0) : goldNeeded <= gold || gold > 1500.0 ? 0 : -1;
	if (saving > 0.0f && gold < saving + 50.0)
		want = std::min(8, 4 + (int)(saving / 100.0f));
	if (want > 0)
		g.board.ask(ECONOMY, "workers.gold", (float)want, 2.0f, gold < 200.0 ? 2.0f : 1.0f, false, now);
	else if (want == 0)
		g.board.withdraw(ECONOMY, "workers.gold");
}

// a peasant in the lodging's hands (PeasantLodging.h: going in, inside or waiting for room): it
// takes no orders, so Labour neither counts it idle nor picks it as a miner (at night it sent a
// lodger to the gold, refused, and held it for two minutes as a miner that never mined)
static bool Lodged(const ServerGameObject* p)
{
	return p->lodging != LODGE_NONE && p->lodging != LODGE_RETURNING;
}

// Labour & Population's acts (Labour::think): the cap, idle peasants, the gold miners asked for
void LabourActs(Government& g, std::map<uint32_t, float>& goldMiners)
{
	Server& srv = g.server;
	ServerGameObject* me = g.player();
	if (!me)
		return;
	g_items.update(srv.gameSet.get());
	const float now = g.now();
	AIController& ai = me->aiController;
	const std::vector<ServerGameObject*> peasants = AIUtil::Peasants(me);
	// the cap: a share of the population limit (40-60 %), at least 20
	const float limit = g_items.popLimit >= 0 ? me->getItem(g_items.popLimit) : 200.0f;
	// (improvement 9: the shares by WKB_MINTUNE peasantShare / peasantAggr; 0.8 changed nothing, the cap isn't reached)
	ai.ministryPeasantCap = std::max(20, (int)(limit * (Tune("peasantShare", 0.6f) - Tune("peasantAggr", 0.2f) * g.personality.aggression)));
	// how full the population is (improvement 7: near the limit the surplus goes into research and
	// better units, Research and Tactics)
	g.board.report("labour.full", g_items.popCount >= 0 && limit > 0.0f ? me->getItem(g_items.popCount) / limit : 0.0);
	// the warning (DangerShort): while enemy fighters near the palace outnumber the own, no more
	// peasants than there were when the hold began (at least 25), so the food goes into fighters.
	// (The cap following the count let them grow from 25 to 50 by minute 13 with food at 0 and 6
	// soldiers trained. Held for the opening's guard instead, four players under plain WKB stalled
	// at 27 peasants from minute 9 to 13 with no food to train: 43 characters at minute 15 against 52.)
	// Only while it turns food into fighters (WKB_MINTUNE dangerStall=0: always): no fighter more for
	// "dangerStall" (90) s, and the peasants may grow again until the warning ends. On Lakes 10
	// Gibbering Hordes stood at Belisar's doorstep all night: the hold kept 25 peasants from minute 9
	// to 17 with food at 50 and no soldier trained, the Elite grew from 29 to 46, and its 44 militia
	// at dawn outnumbered Belisar's 24.
	if (DangerShort(g) > 0) {
		const int fighters = ai.fighters();
		if (g.board.get("opening.hold") <= 0.0) {
			g.board.report("opening.hold", std::max(25, (int)peasants.size()));
			g.board.report("danger.since", now);
			g.board.report("danger.fighters", fighters);
		}
		else if (fighters > (int)g.board.get("danger.fighters")) {
			g.board.report("danger.since", now);
			g.board.report("danger.fighters", fighters);
		}
		const float stall = Tune("dangerStall", 90.0f);
		if (stall <= 0.0f || now - (float)g.board.get("danger.since") < stall)
			ai.ministryPeasantCap = std::min(ai.ministryPeasantCap, (int)g.board.get("opening.hold"));
	}
	else if (g.board.get("opening.hold") > 0.0)
		g.board.report("opening.hold", 0);
	// (A1: the army short of its share, ArmyShort: no more peasants for now, their food goes into soldiers)
	if (ArmyShort(g) > 0)
		ai.ministryPeasantCap = std::min(ai.ministryPeasantCap, std::max((int)Tune("armyPeasants", 40.0f), (int)peasants.size()));
	// the opening's guard short (OpeningShort): no more than "openingPeasants" peasants (60; 0: no hold),
	// so the food goes into the guard. (Belisar's ministry, Battleground seed 9: food at 0 from minute
	// 2 to 25 with 40 peasants, 1,400 wood unspent, 1 fighter at home for 12 minutes. Fair maps, 120 games: the ministries won 66 with
	// the hold, 54 without; slot 1 30 of 60 against 21.)
	// Not with several rivals (WKB_MINTUNE ffaHold=1: the hold there too). Three neighbours' armies
	// keep the guard short the whole opening, so the hold capped the economy at 30 peasants through
	// minutes 4-20: four players (Fields Of Blood, 15 seeds) Belisar's ministry had 49 characters at 30
	// minutes and 6 wipe-outs, against 81 and 3 without the hold (Elite: 75 and 0). A guard half the
	// size changed nothing (its floor of 12 decides), the guard off entirely 82: the hold was the cost.
	// The hold raised to 60 (2026-12-04): at 30, Lakes' dawn rush (Elite, 35 militia at minute 18) met
	// 30 peasants against 50 and Elinor's ministry fell in 3 of 3 seeds by minute 40; at 60 it stood
	// in 2 of 3 (45 and none stood too, seed 2). 72 games of 45 minutes: 30 46 wins, 60 44, 45 41,
	// none 43, all within noise (the rush answer 520645e in all of them).
	// By the map (2026-12-09): with the nearest enemy starting within "openingNearDist" (600) m the hold
	// is "openingNearPeasants" (25; 0: none): on Battleground the Elite had 10 Gibbering Hordes at
	// minute 12 while Belisar's ministry, its food all going into peasants (44, food 0), had 2 Spearmen,
	// and lost 25 peasants in 3 minutes. Held at 35 for everyone, Battleground won 9 of 12 against 6,
	// Heavy Forest (far apart, no early rush) 4 against 9: so only where the enemy is near.
	// Only with no nights (the day/night cycle off): Plus 2021, 72 games, nights off 44 won against 40,
	// nights on 42 against 52; with nights the first rush meets the night, and 60 tested best there.
	// (With the raid fixes and the first Barracks: nights off 45, nights on 51 against 52.)
	const double nearestEnemy = g.board.get("map.nearestEnemy", -1.0);
	const bool nights = srv.environment.enabled() && srv.environment.settings.dayNight;
	// Not the nearest maps, under "openingNearMin" (400) m: there the peasants' militia (the rush
	// answer) reach the palace in time and the economy counts more. Lakes (348 m), 24 games each with
	// nights off, the hold against none: plain WKB 3 won against 9, Plus 2021 5 against 7, Plus v9.5 14
	// against 14 (Battleground 457 m keeps the hold, Heavy Forest 642 m never had it).
	// The near hold 25, not 35 (2026-12-11): at 35 Belisar's ministry put every food into peasants
	// until minute 11 and had no soldier when plain WKB's rush came at minute 12 (Elinor trained one a
	// minute from the start). Battleground, 24 games each, nights off: plain WKB 19 against 17 (20: 18),
	// Plus 2021 21 against 20, Plus v9.5 16 against 15.
	const bool nearMap = !nights && nearestEnemy >= Tune("openingNearMin", 400.0f) && nearestEnemy < Tune("openingNearDist", 600.0f);
	if (getenv("WKB_TRACE_NEAR") && g.board.get("labour.nearLogged") == 0.0 && nearestEnemy >= 0.0) {
		g.board.report("labour.nearLogged", 1.0);
		printf("NEAR player %u: nearest enemy start %.0f m%s\n", me->id, nearestEnemy, nearMap ? " (near)" : "");
	}
	if (const int hold = (int)(nearMap ? Tune("openingNearPeasants", 25.0f) : Tune("openingPeasants", 60.0f)); hold > 0 && OpeningShort(g) > 0
		&& (g.board.get("intel.rivals") <= 1.0 || Tune("ffaHold", 0.0f) != 0.0f))
		ai.ministryPeasantCap = std::min(ai.ministryPeasantCap, std::max(hold, (int)peasants.size())); // (a hold, no peasant is lost: those over it stay, none comes)
	// More farms with wood to spare (WKB_MINOFF 262144 off). The Kingmaker scripts want max(10,
	// peasants / 2.5) farms ("How Many Farms I Want"), or "War Farms Needed" when that is set (their
	// tactical commissions freeze it at the farms there are); a farm costs 50 wood and the peasants
	// go to the unattended ones first. The farms gathered about 90 food a minute for 40 peasants on
	// either side while the ministries' wood rose to 1,400-2,400 unspent. So over "farmWood" (250;
	// was 600, which Belisar's food-starved ministries on Lakes seldom reached: 72 games each, 50
	// won vs 48, army 1636 vs 1595 at minute 30, 1462 vs 1372 at 40) wood with food under 500, a farm for every "farmRatio" (1.6) peasants, until the wood is under
	// 200; then the scripts' own number again (only if they haven't set one meanwhile).
	if (g_items.warFarms >= 0 && !(MinOff() & 262144)) {
		const float wood = me->getItem(Tags::PDITEM_WOOD), food = me->getItem(Tags::PDITEM_FOOD);
		const double set = g.board.get("labour.farmsSet");
		const float farmWood = Tune("farmWood", 250.0f);
		const bool on = set > 0.0 ? wood >= std::min(200.0f, farmWood * 0.6f) : wood > farmWood && food < 500.0f;
		if (on) {
			const int want = std::max(10, (int)std::ceil(peasants.size() / Tune("farmRatio", 1.6f)));
			if (me->getItem(g_items.warFarms) < (float)want) {
				if (set <= 0.0)
					g.log(LABOUR, "more farms: %d for %zu peasants (wood %.0f, food %.0f)", want, peasants.size(), wood, food);
				me->setItem(g_items.warFarms, (float)want);
				g.board.report("labour.farmsSet", want);
			}
		}
		else if (set > 0.0) {
			if (me->getItem(g_items.warFarms) == (float)set)
				me->setItem(g_items.warFarms, 0.0f);
			g.log(LABOUR, "the farms back to the scripts' number (wood %.0f)", wood);
			g.board.report("labour.farmsSet", 0);
		}
	}
	// Farms before walls ("wallsFarms" farms, 0 off; until minute "wallsUntil"; "wallsWood" wood lifts it).
	// The scripts keep a peasant at the walls the engine lays around every civic building: 30 wood a
	// piece, a farm 50. Belisar's ministry on Battleground had 3-5 pieces more begun than plain WKB at
	// minutes 5-20, 90-170 wood and 5-9 farms against 14.
	{
		bool noWalls = false;
		if (const int want = (int)Tune("wallsFarms", 0.0f); want > 0 && g.played() < 60.0f * Tune("wallsUntil", 25.0f)
			&& me->getItem(Tags::PDITEM_WOOD) < Tune("wallsWood", 300.0f)) {
			int farms = 0;
			std::vector<ServerGameObject*> todo { me };
			while (!todo.empty()) {
				ServerGameObject* o = todo.back();
				todo.pop_back();
				for (auto& [bp, children] : o->children)
					for (CommonGameObject* c : children) {
						auto* b = (ServerGameObject*)c;
						if (b->deleted || b->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
							continue;
						todo.push_back(b);
						const std::string& n = b->blueprint->name;
						farms += b->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && n.find("Farm") != std::string::npos
							&& n.find("Foundation") == std::string::npos;
					}
			}
			noWalls = farms < want;
		}
		if (noWalls != ai.ministryNoWalls)
			g.log(LABOUR, noWalls ? "farms before walls: nobody builds walls" : "the walls again");
		ai.ministryNoWalls = noWalls;
		g.board.report("labour.noWalls", noWalls ? 1.0 : 0.0);
	}
	// Farms before the Stables ("openingFarms" of them, WKB_MINTUNE openingFarms=0 off). The scripts draw
	// one of a dozen building programmes. With the Fire Archers', Huntress' and Succubus rushes 6 to 10
	// farms stood at minute 5; in the others the aggressive AI's order (fighter buildings first) put
	// the Stables before the farms, and the first wood went there. Heavy Forest, 96 games of 60 minutes:
	// with a programme without farms at minute 5 the ministries won 5 of 42, with farms 20 of 54;
	// against an enemy with farms 0 of 18 (Lakes 1 of 18).
	ai.ministryEarlyFarms = std::max(0, (int)Tune("openingFarms", 10.0f));
	g.board.report("labour.earlyFarms", ai.ministryEarlyFarms);
	ai.ministryPeasants = (int)peasants.size();
	g.board.report("labour.cap", ai.ministryPeasantCap);
	ServerGameObject* palace = AIUtil::Palace(me);
	const Vector3 home = palace ? palace->position : me->playerStartCameraPosition;
	// No militia but in an emergency: the scripts' "Cannot Use Militia", which the war layer sets only
	// while 5 soldiers are at home. With the missions out, a Kingmaker's defence raised every peasant
	// as militia at once (47 in a minute, one against one) and they all died: the economy gone. Only
	// a threat at home over twice what defends it with the palace under 60 % lets them fight.
	{
		static uint64_t of = 0;
		static int noMilitia = -1, si = -1, siCap = -1;
		if (of != srv.gameSet->serial) {
			of = srv.gameSet->serial;
			noMilitia = srv.gameSet->items.names.getIndex("Cannot Use Militia");
			si = srv.gameSet->items.names.getIndex("Structural Integrity");
			siCap = srv.gameSet->items.names.getIndex("Structural Integrity Capacity");
		}
		// (A3: with the war layer defending, its rule (militia while fewer than 5 soldiers are free) stays
		// the switch, but the keep and the calling back below apply too: in the long games the ministry's
		// War never took over the defence one against one, and the war layer's rule made every peasant
		// militia, 30 in 6 s on Lakes; no "emergency" was ever logged)
		const bool layer = !ai.ministryDefence;
		if (noMilitia >= 0 && !(MinOff() & 512) && (!layer || Tune("militiaKeep", 15.0f) > 0.0f)) { // (else the war layer's rule, with its defence: militia while fewer than 5 soldiers)
			// (what defends: the soldiers at home and War's defences; counting only those at home, "0"
			// while all of them defended)
			float defence = 0.0f;
			for (ServerGameObject* u : ai.freeFighters(home))
				defence += AIUtil::UnitPower(u);
			for (Mission& m : g.missions)
				if (m.kind == Mission::DEFEND)
					for (ServerGameObject* u : g.alive(m))
						defence += AIUtil::UnitPower(u);
			const float threat = (float)g.board.get("intel.threat.home");
			// The answer to a rush (WKB_MINTUNE rushAnswer=0 off): 6 enemies and more within "rushRadius"
			// (250) m of the palace and a threat over 1.5 times what defends it, and the peasants fight,
			// all but "rushKeep" (5), for a minute at least after the last such sighting. On Lakes the
			// Elite turned 35 peasants into militia at dawn (minute 18, a threat of 1564 against 10
			// soldiers); the war layer allowed militia only while fewer than 5 soldiers were free, the
			// count went 5-11 as they died, and the peasants were called back 22 at a time, walking
			// between their work and the militia while the enemy's cut them down: Elinor eliminated at
			// minute 20 in every Lakes game
			// (a small rush, WKB_MINTUNE rushNear = the fewest enemies answered, 6 by default: Heavy Forest,
			// Belisar's first 2-6 spearmen came at minute 7-8 onto a village with 0-2 soldiers, too few for
			// the answer; all 20 such games were lost, 6 of them over by minute 14. Then only "rushEach" (4)
			// peasants for each enemy fight, the others work on)
			bool answer = false;
			int few = 0; // (the most militia against a small rush, 0 = no such limit)
			if (Tune("rushAnswer", 1.0f) > 0.0f) {
				const float now = g.now();
				// (not those nearer their own palace, WKB_THEIR_HOME=1 counts them: on Lakes, 290 m
				// between the palaces, 10 Gibbering Hordes at the Elite's home called Belisar's peasants out)
				// (OFF by default, see AIAdvanced.cpp's threats; WKB_SKIP_HOME_RUSH=1 turns it on)
				static const bool theirHomeToo = getenv("WKB_SKIP_HOME_RUSH") == nullptr;
				size_t near = 0;
				for (ServerGameObject* e : Seen::EnemiesNear(me, home, Tune("rushRadius", 250.0f), false)) {
					ServerGameObject* theirs = !theirHomeToo && palace ? AIUtil::Palace(e->getPlayer()) : nullptr;
					if (!theirs || (e->position - theirs->position).sqlen2xz() >= (e->position - home).sqlen2xz())
						near++;
				}
				const size_t fewest = (size_t)std::max(1.0f, Tune("rushNear", 6.0f));
				if (near >= std::min<size_t>(fewest, 6) && threat > 1.5f * defence + 100.0f) {
					if (g.board.get("labour.answerUntil") <= now)
						g.log(LABOUR, "a rush at home: %zu enemies within %.0f m, a threat of %.0f against %.0f; the peasants fight", near, Tune("rushRadius", 250.0f), threat, defence);
					g.board.report("labour.answerUntil", now + 60.0f);
				}
				if (fewest < 6 && near < 6)
					few = (int)Tune("rushEach", 4.0f) * std::max<int>((int)near, 2);
				answer = g.board.get("labour.answerUntil") > now;
				if (answer && me->getItem(noMilitia) != 0.0f)
					me->setItem(noMilitia, 0.0f);
			}
			// The calm opening (WKB_MINTUNE calmOpening = its minutes, 0 off): no militia while fewer than 3
			// enemy fighters are within 250 m of the palace. The scripts make some for every enemy
			// peasant they see there: Battleground, slot 1, Belisar armed them one to four at a time
			// for woodcutters at the contested wood, and 3-6 of his 18 people stood idle in between.
			bool calm = false;
			if (const float minutes = Tune("calmOpening", 0.0f); minutes > 0.0f && !answer) {
				if (g.board.get("labour.openedAt", -1.0) < 0.0)
					g.board.report("labour.openedAt", now);
				calm = now - g.board.get("labour.openedAt") < 60.0f * minutes && Seen::EnemiesNear(me, home, 250.0f, false).size() < 3;
				if (calm)
					me->setItem(noMilitia, 1.0f);
			}
			g.board.report("labour.calm", calm ? 1.0 : 0.0); // (kept in saves: Ministries.cpp)
			ai.ministryMilitia = answer || calm;
			const bool palaceFalling = palace && si >= 0 && siCap >= 0 && palace->getItem(siCap) > 0.0f && palace->getItem(si) < 0.6f * palace->getItem(siCap);
			// (the palace falling, and the threat over twice the defence or War's defence unable to meet
			// the palace's attackers with every soldier there is: four players, a Kingmaker overrun lost
			// 32 peasants who weren't allowed to fight. Not "unable" alone: an army passing 240 m from the
			// palace made all 45 peasants militia, which never went back to work, and died)
			const bool falling = answer || (layer ? me->getItem(noMilitia) == 0.0f : palaceFalling && (threat > 2.0f * defence + 50.0f || g.board.get("war.palaceUnmet") > 0.0));
			const bool emergency = falling;
			if (!layer) {
				if (emergency != (me->getItem(noMilitia) == 0.0f))
					g.log(LABOUR, emergency ? "the peasants may fight (a threat of %.0f against %.0f, the palace falling)" : "no militia (a threat of %.0f against %.0f)", threat, defence);
				me->setItem(noMilitia, emergency ? 0.0f : 1.0f);
			}
			// (the scripts convert in one batch once allowed, 22 at once in a test, and those on their way
			// finish after it is forbidden again: unless the palace is falling, the conversions over 8
			// militia are called back, the newest first, and they go back to work)
			// (A3 of the castle proposal, 2026-12-02; WKB_MINTUNE militiaKeep=0 off: falling too, at least
			// "militiaKeep" (15) peasants stay at work unless the palace is under 25 %. In the long games
			// every peasant became militia when the palace fell under 60 %, all died, and with no peasants
			// left the economy never came back: Lakes twice, minutes 21-24 and 59-60)
			const int keep = answer ? (int)Tune("rushKeep", 5.0f) : (int)Tune("militiaKeep", 15.0f);
			const bool lastStand = palace && si >= 0 && siCap >= 0 && palace->getItem(siCap) > 0.0f && palace->getItem(si) < 0.25f * palace->getItem(siCap);
			if (!falling || (keep > 0 && !lastStand)) {
				std::vector<ServerGameObject*> converting;
				int armed = 0;
				for (ServerGameObject* p : peasants) {
					const char* o = CurrentOrder(srv, p);
					if (strstr(o, "Militia"))
						converting.push_back(p);
				}
				armed = (int)g.board.get("labour.militia") - (int)converting.size();
				std::sort(converting.begin(), converting.end(), [](auto* a, auto* b) { return a->id > b->id; });
				int most = falling ? std::max(8, armed + (int)peasants.size() - keep) : 8;
				if (answer && few > 0)
					most = std::min(most, few);
				int called = 0;
				for (ServerGameObject* p : converting)
					if (armed + (int)converting.size() - called > most) {
						p->orderConfig.cancelAllOrders();
						called++;
					}
				if (called) {
					g.log(LABOUR, "%d peasants called back from becoming militia (%d militia)", called, armed + (int)converting.size() - called);
					g.board.report("labour.militiaCalledBack", g.board.get("labour.militiaCalledBack") + called);
				}
			}
			// the emergency over: the militia with no enemy within 100 m go back to work (their own
			// "Disband Militia"; the scripts never send them back: in a four-player game 43 militia stayed
			// soldiers until they died, the economy gone)
			// (and not while the threat is more than the soldiers can meet)
			// The economy's floor (WKB_MINTUNE militiaFloor=0 off): with fewer than "militiaKeep" (15)
			// peasants left, no rush being answered and the palace not in its last stand, militia go back
			// to work too, as many as bring the peasants back to the keep. On Lakes (2026-12-19, plain
			// WKB, Belisar's ministry in slot 2: 1 won of 12) the rush answer's militia went into the
			// scripts' attacking army, the enemy stayed near the home all game (the threat over the
			// defence), and none ever went back: 14-19 militia and 4-8 peasants from minute 30, 11 farms
			// with no farmer, the food at 0, against the enemy's 84 peasants and 19 farms.
			const int floorKeep = Tune("militiaFloor", 0.0f) > 0.0f && !answer && !lastStand ? (int)Tune("militiaKeep", 15.0f) - (int)peasants.size() : 0;
			if ((!emergency && threat <= defence) || floorKeep > 0) {
				const bool toFloor = !(!emergency && threat <= defence); // (only up to the keep)
				int disbanded = 0;
				const GameSet* gs = srv.gameSet.get();
				std::vector<ServerGameObject*> militia;
				// (all of the player's, through its armies, cities and towns)
				std::vector<ServerGameObject*> todo{ me };
				while (!todo.empty()) {
					ServerGameObject* o = todo.back();
					todo.pop_back();
					for (const auto& [type, children] : o->children)
						for (CommonGameObject* c : children) {
							auto* u = (ServerGameObject*)c;
							if (u->deleted)
								continue;
							if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
								// (the floor takes those War's missions hold too: the Kingmaker armies are War's, and
								// on Lakes all 15-20 militia were in them, so none ever came back)
								if (u->blueprint->name.find("Militia") != std::string::npos && (toFloor || !ai.ministryUnits.count(u->id)) && !(u->flags & ServerGameObject::fTerminated))
									militia.push_back(u);
							}
							else if (u->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
								todo.push_back(u);
						}
				}
				std::sort(militia.begin(), militia.end(), [](auto* a, auto* b) { return a->id < b->id; });
				int nearEnemy = 0, refused = 0;
				for (ServerGameObject* u : militia) {
					if (toFloor && disbanded >= floorKeep)
						break;
					if (!Seen::EnemiesNear(me, u->position, 100.0f, false).empty()) {
						nearEnemy++;
						continue;
					}
					// (already walking back: the order once, not every think, which restarted the walk)
					if (strstr(CurrentOrder(srv, u), "Convert to Peasant") || strstr(CurrentOrder(srv, u), "Demob"))
						continue;
					const int before = disbanded;
					for (const Command* c : u->blueprint->offeredCommands) {
						const std::string& n = gs->commands.names.getString(c->id);
						// (the militia's own command is "Convert to Peasant": the name match before it,
						// "Militia" and not "Convert", never found one, so no militia ever went back to
						// work; the Demob task walks to the nearest manor or village itself)
						if (n != "Convert to Peasant" || !c->canBeExecuted(u, palace))
							continue;
						c->execute(u, palace, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, palace ? palace->position : u->position);
						ai.ministryUnits.erase(u->id);
						disbanded++;
						break;
					}
					if (disbanded == before)
						refused++;
				}
				if (toFloor && !disbanded && g.now() - (float)g.board.get("labour.floorLog", -1.0e9) > 60.0f) {
					g.board.report("labour.floorLog", g.now());
					g.log(LABOUR, "the economy's floor: %d peasants, %zu militia, none back (%d near enemies, %d refused)", (int)peasants.size(), militia.size(), nearEnemy, refused);
				}
				if (disbanded) {
					g.log(LABOUR, toFloor ? "%d militia back to work (the economy's floor)" : "%d militia back to work", disbanded);
					g.board.report("labour.disbanded", g.board.get("labour.disbanded") + disbanded);
				}
			}
		}
	}
	// The peasants away from the palace (WKB_MINTUNE; every think, 2 s).
	// (Peasants that ran from a stronger enemy were tried here and taken out: 24 of 48 games won on
	// Heavy Forest and Lakes with it, 35 of 48 without. Those who stay at work are worth more.)
	// The shy woodcutters ("shyWood" m, 0 = off, the default: with 265, 30 of 48 games won on Battleground
	// against 26, not settled yet): until minute "shyUntil" (20) no tree inside the square of
	// that half side round an enemy's palace, where the Kingmaker scripts make 1.75 militia for every
	// enemy unit they see. Battleground, Belisar in slot 2: the first Village Wood stands 258 m from
	// Elinor's palace, its woodcutters went north of it, and 8 militia killed 5 of 18 peasants by minute
	// 3 in 36 of 36 games. Only where the enemy starts "openingNearMin" (400) m away or further: on Lakes
	// (348 m) the square takes in most of the land between.
	if (palace) {
		const float shy = nearestEnemy >= Tune("openingNearMin", 400.0f) ? Tune("shyWood", 0.0f) : 0.0f;
		std::vector<Vector3> theirs; // the enemies' palaces
		if (shy > 0.0f && g_items.chop >= 0 && g.board.get("labour.since", -1.0) < 0.0)
			g.board.report("labour.since", now);
		if (shy > 0.0f && g_items.chop >= 0 && now - g.board.get("labour.since") < 60.0f * Tune("shyUntil", 20.0f))
			for (const auto& [type, children] : ((ServerGameObject*)srv.getLevel())->children)
				for (CommonGameObject* c : children)
					if (auto* o = (ServerGameObject*)c; o != me && !o->deleted && o->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && o->blueprint->name != "Neutral Player" && AIUtil::IsEnemy(me, o))
						if (ServerGameObject* h = AIUtil::Palace(o))
							theirs.push_back(h->position);
		auto inSquare = [&](const Vector3& at) {
			for (const Vector3& h : theirs)
				if (std::abs(at.x - h.x) < shy && std::abs(at.z - h.z) < shy)
					return true;
			return false;
		};
		int moved = 0;
		for (ServerGameObject* p : peasants) {
			if (!p->isInteractable() || Lodged(p) || ai.navalUnits.count(p->id) || (p->position - home).sqlen2xz() < 100.0f * 100.0f)
				continue;
			if (!theirs.empty() && !ai.ministryHeld.count(p->id)) {
				const Order* o = p->orderConfig.getCurrentOrder();
				if (!o || !o->blueprint || !strstr(CurrentOrder(srv, p), "Chop"))
					continue;
				bool inside = inSquare(p->position);
				for (const auto& t : o->tasks)
					if (ServerGameObject* tree = t->target.get())
						inside |= tree->blueprint->name.find("Tree") != std::string::npos && inSquare(tree->position);
				if (!inside)
					continue;
				// (a tree near the work first, some way towards home, then one at home)
				const Vector3 back = (home - p->position).normal2xz();
				ServerGameObject* tree = nullptr;
				for (float d = 70.0f; d <= 140.0f && !tree; d += 70.0f)
					if (ServerGameObject* f = FindWork(srv, p, g_items.chop, "Tree", p->position + back * d, 60.0f); f && !inSquare(f->position))
						tree = f;
				if (!tree)
					tree = FindWork(srv, p, g_items.chop, "Tree", home, 150.0f);
				if (tree && !inSquare(tree->position)) {
					srv.gameSet->commands[g_items.chop].execute(p, tree, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
					moved++;
				}
			}
		}
		if (moved) {
			g.board.report("labour.shyMoved", g.board.get("labour.shyMoved") + moved);
			g.log(LABOUR, "%d woodcutters called away from an enemy's palace", moved);
		}
	}
	// the gold miners: the dead and those whose gold ran out let go (another gold source first)
	for (auto it = goldMiners.begin(); it != goldMiners.end();) {
		ServerGameObject* p = srv.findObject(it->first);
		if (!p || p->deleted) {
			ai.ministryHeld.erase(it->first);
			it = goldMiners.erase(it);
			continue;
		}
		if (!p->orderConfig.getCurrentOrder()) {
			if (ServerGameObject* gold = FindWork(srv, p, g_items.mineGold, "Gold", p->position, 250.0f))
				srv.gameSet->commands[g_items.mineGold].execute(p, gold, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
			else {
				ai.ministryHeld.erase(it->first);
				it = goldMiners.erase(it);
				continue;
			}
		}
		++it;
	}
	const Request* ask = g.board.find(ECONOMY, "workers.gold");
	const int want = ask ? (int)ask->amount : 0;
	if (want > 0 && g.board.get("labour.goldAsked") == 0.0)
		g.log(LABOUR, "Economy asks for %d gold miners (%zu peasants, %zu held)", want, peasants.size(), ai.ministryHeld.size());
	if (want > 0)
		g.board.report("labour.goldAsked", g.board.get("labour.goldAsked") + 1);
	// enough gold: those held at least 2 minutes go back to the scripts
	if (!ask)
		for (auto it = goldMiners.begin(); it != goldMiners.end();)
			if (now - it->second > 120.0f) {
				ai.ministryHeld.erase(it->first);
				it = goldMiners.erase(it);
			}
			else
				++it;
	// more miners: the idle first, then woodcutters (with wood to spare), the nearest the gold
	if ((int)goldMiners.size() < want && !(MinOff() & 2)) {
		// (with wood to spare all of them; without, two at most: the scripts keep every peasant busy,
		// and in a stage-1 game wood stayed under 300 for 10 minutes, so no miner ever went)
		const bool woodToSpare = me->getItem(Tags::PDITEM_WOOD) > 500.0f;
		// (from the wood only with wood to spare: soldiers need it)
		// (with the specialists, two woodcutters under 500 wood too, and the Kingmaker's "AI Chop Tree"
		// ones count: the gold has a use now, see below)
		const bool specialists = !(MinOff() & 524288);
		const int fromWood = woodToSpare ? want : specialists ? std::min(want, 2) : 0;
		int woodTaken = 0;
		for (const auto& [id, since] : goldMiners)
			woodTaken++;
		std::vector<ServerGameObject*> candidates;
		for (ServerGameObject* p : peasants)
			if (!ai.ministryHeld.count(p->id) && p->isInteractable() && !Lodged(p)) {
				const std::string order = CurrentOrder(srv, p);
				// (the Kingmaker's woodcutters run "AI Chop Tree", which this doesn't match: the miners come
				// from the idle alone, minutes late. Left so on purpose: taking the "AI Chop Tree" woodcutters
				// too, plus two of them under 500 wood and miners for a fighter building short of gold, gave
				// 3-10 times the miners and lost: 37 of 72 games on the fair maps against 43, the army a
				// fifth smaller; the gold rose by 10-30 only. Wood is what is short, not gold. 2026-11-24.
				// That was before anything could spend it: with the specialists, they count)
				if (order.empty() || ((order == "Chop Tree" || (specialists && order == "AI Chop Tree")) && woodTaken < fromWood))
					candidates.push_back(p);
			}
		std::stable_sort(candidates.begin(), candidates.end(), [&](ServerGameObject* a, ServerGameObject* b) {
			const bool ia = !a->orderConfig.getCurrentOrder(), ib = !b->orderConfig.getCurrentOrder();
			if (ia != ib) return ia;
			return a->id < b->id; });
		for (ServerGameObject* p : candidates) {
			if ((int)goldMiners.size() >= want)
				break;
			ServerGameObject* gold = FindWork(srv, p, g_items.mineGold, "Gold", home, 300.0f);
			if (!gold) {
				if (g.board.get("labour.goldNone") == 0.0)
					g.log(LABOUR, "gold asked for, but no gold within 300 m of home the peasants can mine (%zu candidates)", candidates.size());
				g.board.report("labour.goldNone", g.board.get("labour.goldNone") + 1);
				break; // (no gold near home)
			}
			if (!g.board.assign(p->id, ECONOMY, now, 120.0f, false))
				continue;
			srv.gameSet->commands[g_items.mineGold].execute(p, gold, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
			ai.ministryHeld.insert(p->id);
			goldMiners[p->id] = now;
			g.board.report("labour.goldSent", g.board.get("labour.goldSent") + 1);
			// (sent while gold was in the way, for test 88: the need of the moment, not a 5-minute sample)
			if (g.board.get("economy.goldNeeded") > 0.0)
				g.board.report("labour.goldSentNeeded", g.board.get("labour.goldSentNeeded") + 1);
			g.log(LABOUR, "peasant %u to mine gold at %s %u (%zu of %d)", p->id, gold->blueprint->name.c_str(), gold->id, goldMiners.size(), want);
		}
	}
	g.board.report("labour.goldMiners", (double)goldMiners.size());
	// idle peasants (not held), more than a few: to the wood near home (the scripts give the rest work);
	// not where enemy soldiers are (four players, seed 3: the peasants that had fled an army stood idle
	// at home and were sent to the nearest trees, back to it: 45 peasants down to 22. With this rule
	// switched off he ended with 130 characters instead of 36)
	// Only once more than two have stood idle for 10 s: the scripts hand out work a moment after a
	// building is done (four players, seed 3: 20 of 33 peasants idle for a moment were all sent to the
	// trees, the scripts' next buildings went up late, and the game went its own way: 6 living
	// characters at 30 minutes against 132 for the same General without the ministries)
	int idle = 0;
	{
		int waiting = 0;
		for (ServerGameObject* p : peasants)
			waiting += !ai.ministryHeld.count(p->id) && !p->orderConfig.getCurrentOrder() && p->isInteractable() && !Lodged(p);
		// ("labour.idleFrom": when more than two became idle, plus 1; 0 while not)
		if (waiting <= 2)
			g.board.report("labour.idleFrom", 0.0);
		else if (g.board.get("labour.idleFrom") == 0.0)
			g.board.report("labour.idleFrom", now + 1.0);
	}
	const double idleFrom = g.board.get("labour.idleFrom");
	// The farms first (WKB_IDLE_TREES=1 the old way): the farms standing without a farmer, the nearest
	// first. Lakes M1 seed 3: 20 peasants called back from becoming militia at minute 7 were sent to
	// the trees, 1 of 8 farms was worked at dusk, and the night's "Number of Farmers" was 1: no food
	// came, so no peasant could be queued (the game pays a spawn when it is queued). Belisar stayed at
	// 25 people from minute 10 to 17 while the Elite's peasants queued by day came out all night (+2 a
	// minute).
	static const bool idleTrees = getenv("WKB_IDLE_TREES") != nullptr;
	std::set<uint32_t> farmed;
	if (!idleTrees && g_items.farm >= 0 && g_items.farmingCat >= 0)
		for (ServerGameObject* p : peasants)
			if (const Order* o = p->orderConfig.getCurrentOrder(); o && o->blueprint->category == g_items.farmingCat)
				for (const auto& t : o->tasks)
					if (ServerGameObject* f = t->target.get())
						farmed.insert(f->id);
	auto freeFarm = [&](ServerGameObject* p) -> ServerGameObject* {
		if (idleTrees || g_items.farm < 0 || g_items.farmingCat < 0)
			return nullptr;
		const Command& cmd = srv.gameSet->commands[g_items.farm];
		std::vector<ServerGameObject*> found;
		NNSearch search;
		search.start(&srv, p->position, 200.0f);
		while (ServerGameObject* o = (ServerGameObject*)search.next())
			if (!o->deleted && o->getPlayer() == me && o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING
				&& o->blueprint->name.find("Farm") != std::string::npos && o->blueprint->name.find("Foundation") == std::string::npos
				&& !farmed.count(o->id) && (o->position - p->position).sqlen2xz() <= 200.0f * 200.0f)
				found.push_back(o);
		std::sort(found.begin(), found.end(), [&](ServerGameObject* a, ServerGameObject* b) {
			const float da = (a->position - p->position).sqlen2xz(), db = (b->position - p->position).sqlen2xz();
			return da != db ? da < db : a->id < b->id; });
		for (ServerGameObject* f : found)
			if (cmd.canBeExecuted(p, f) && Seen::EnemiesNear(me, f->position, 150.0f, false).empty())
				return f;
		return nullptr;
	};
	if (!(MinOff() & 1) && idleFrom > 0.0 && now - (idleFrom - 1.0) >= 10.0)
	for (ServerGameObject* p : peasants)
		if (!ai.ministryHeld.count(p->id) && !p->orderConfig.getCurrentOrder() && p->isInteractable() && !Lodged(p)) {
			if (++idle <= 2)
				continue;
			if (!Seen::EnemiesNear(me, p->position, 200.0f, false).empty())
				continue;
			if (ServerGameObject* f = freeFarm(p)) {
				srv.gameSet->commands[g_items.farm].execute(p, f, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
				farmed.insert(f->id);
				g.board.report("labour.putToFarm", g.board.get("labour.putToFarm") + 1);
				g.log(LABOUR, "peasant %u to the unattended %s %u", p->id, f->blueprint->name.c_str(), f->id);
				continue;
			}
			if (ServerGameObject* tree = FindWork(srv, p, g_items.chop, "Tree", p->position, 120.0f); tree && Seen::EnemiesNear(me, tree->position, 150.0f, false).empty()) {
				srv.gameSet->commands[g_items.chop].execute(p, tree, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
				g.board.report("labour.putToWork", g.board.get("labour.putToWork") + 1);
			}
		}
}

// The winter's work (improvement 6, WKB_MINOFF 268435456 off). With the seasons and "farmersWinter"
// the farmers go in at winter's first dusk and stay until spring (PeasantLodging.h): the fields
// give nothing then, and a farmer indoors only gives the winter's share of its support (a quarter
// in a normal winter, none in a harsh one). The Kingmaker left every farmer on the farms, so a
// third or more of the peasants sat out the whole season. Now, from half a day before winter until
// spring, Labour keeps on the farms only as many farmers as the winter's support needs to feed the
// people (Food Consumption), and holds the rest as woodcutters (gold miners while Economy asks for
// gold); in spring they go back to the scripts. Without random numbers; the held ones are saved.
void WinterWork(Government& g, std::map<uint32_t, float>& workers)
{
	Server& srv = g.server;
	ServerGameObject* me = g.player();
	if (!me)
		return;
	AIController& ai = me->aiController;
	const EnvironmentSettings& es = srv.environment.settings;
	const float now = g.now();
	auto releaseAll = [&](const char* why) {
		if (!workers.empty())
			g.log(LABOUR, "the winter's %zu woodcutters back to the scripts (%s)", workers.size(), why);
		for (const auto& [id, since] : workers)
			ai.ministryHeld.erase(id);
		workers.clear();
	};
	if ((MinOff() & 268435456) || !es.seasons || !es.farmersWinter) {
		releaseAll("off");
		return;
	}
	// the season and how much of it is left (as ServerEnvironment::winterAhead)
	const float elapsed = es.seasonsElapsed(now);
	const float into = elapsed - std::floor(elapsed);
	const int season = ((int)std::floor(elapsed) + es.startSeason) % 4;
	const float left = (1.0f - into) * es.seasonLengthS();
	// (half a day before: a night falling into winter keeps its farmers in until spring)
	const float before = es.dayNight ? 0.5f * es.dayLengthS() : 30.0f;
	const bool winterSoon = season == 3 || (season == 2 && left < before);
	if (!winterSoon) {
		releaseAll("spring");
		return;
	}
	// the dead let go; those whose work ran out get another tree
	g_items.update(srv.gameSet.get());
	ServerGameObject* palace = AIUtil::Palace(me);
	const Vector3 home = palace ? palace->position : me->playerStartCameraPosition;
	for (auto it = workers.begin(); it != workers.end();) {
		ServerGameObject* p = srv.findObject(it->first);
		if (!p || p->deleted) {
			ai.ministryHeld.erase(it->first);
			it = workers.erase(it);
			continue;
		}
		if (!Lodged(p) && p->isInteractable() && !p->orderConfig.getCurrentOrder())
			if (ServerGameObject* tree = FindWork(srv, p, g_items.chop, "Tree", p->position, 150.0f))
				srv.gameSet->commands[g_items.chop].execute(p, tree, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
		++it;
	}
	// the farmers: on the farms now (not lodged) and indoors for the winter already
	static uint64_t of = 0; // (the serial: another game set can be made at the same address)
	static int farmingCat = -1, consumptionItem = -1, supportEq = -1;
	if (of != srv.gameSet->serial) {
		of = srv.gameSet->serial;
		farmingCat = srv.gameSet->orderCategories.names.getIndex("Order Farming");
		consumptionItem = srv.gameSet->items.names.getIndex("Food Consumption");
		supportEq = srv.gameSet->equations.names.getIndex("Support by Total Farmers by Player");
	}
	if (farmingCat < 0 || consumptionItem < 0 || supportEq < 0)
		return;
	std::vector<ServerGameObject*> farming;
	for (ServerGameObject* p : AIUtil::Peasants(me)) {
		const Order* o = p->orderConfig.getCurrentOrder();
		if (o && o->blueprint->category == farmingCat && !Lodged(p) && p->isInteractable() && !ai.ministryHeld.count(p->id))
			farming.push_back(p);
	}
	const int indoors = srv.environment.lodging.farmersOf(me->id);
	const int all = (int)farming.size() + indoors;
	if (farming.empty())
		return;
	// how many the winter's support needs: the support each gives (the equation over the farmers) at
	// the winter's share, against what the people eat
	int severity = 1;
	srv.environment.winterAhead(now, &severity);
	const float scale = ServerEnvironment::WinterSupport(severity);
	SrvScriptContext ctx(&srv, me);
	const float support = srv.gameSet->equations[supportEq]->eval(&ctx);
	const float each = support / (float)all * scale;
	const float eat = me->getItem(consumptionItem);
	const int keep = each > 0.0f ? std::min(all, (int)std::ceil(eat * Tune("winterKeep", 1.5f) / each)) : 0;
	const int take = std::max(0, (int)farming.size() - std::max(0, keep - indoors));
	if (take == 0)
		return;
	// the farthest from home first (the near ones keep the farms by the town)
	std::stable_sort(farming.begin(), farming.end(), [&](ServerGameObject* a, ServerGameObject* b) {
		const float da = (a->position - home).sqlen2xz(), db = (b->position - home).sqlen2xz();
		return da != db ? da > db : a->id < b->id; });
	const bool goldAsked = Tune("winterGold", 0.0f) > 0.0f && g.board.find(ECONOMY, "workers.gold") != nullptr;
	int sent = 0;
	for (ServerGameObject* p : farming) {
		if (sent >= take)
			break;
		ServerGameObject* work = goldAsked ? FindWork(srv, p, g_items.mineGold, "Gold", home, 300.0f) : nullptr;
		const int cmd = work ? g_items.mineGold : g_items.chop;
		if (!work)
			work = FindWork(srv, p, g_items.chop, "Tree", p->position, 150.0f);
		if (!work || !g.board.assign(p->id, ECONOMY, now, 600.0f, false))
			continue;
		srv.gameSet->commands[cmd].execute(p, work, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
		ai.ministryHeld.insert(p->id);
		workers[p->id] = now;
		sent++;
	}
	if (sent) {
		g.board.report("labour.winterWorkers", g.board.get("labour.winterWorkers") + sent);
		g.log(LABOUR, "winter: %d farmers to the %s (%d farmers, %d indoors, keeping %d for %.0f eaten, %.2f each)",
			sent, goldAsked ? "gold and wood" : "wood", all, indoors, keep, eat, each);
	}
}

std::unique_ptr<Department> MakeBuilders() { return std::make_unique<Builders>(); }
std::unique_ptr<Department> MakeResearch() { return std::make_unique<Research>(); }

}
