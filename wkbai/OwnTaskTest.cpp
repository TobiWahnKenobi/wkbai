// wkbai - the test of which task TERMINATE_THIS_TASK ends (ThisTask, Order.cpp)
// Licensed under the GNU General Public License 3

#include "Order.h"
#include "file.h"
#include "gameset/command.h"
#include "gameset/gameset.h"
#include "server.h"
#include "settings.h"
#include "terrain.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <map>
#include <string>
#include <vector>

void LoadBCP(const char* fn);

namespace {
	std::function<void(ServerGameObject*)> g_onShot;
	void OnEnd(ServerGameObject* missile, ServerGameObject*) { if (g_onShot) g_onShot(missile); }
}

// A script that gives its own unit an order in front and then ends "this task" ends the task it
// belongs to, not the order just given (WKB.exe 0x49f2c0, the list of running tasks 0x8da178):
//  - archers shooting at a knight in their skirmish range (TASK "Set Skirmish Marker") retreat and
//    shoot on; a save made during a retreat plays on the same as the game it was made in;
//  - a sapper repairing a wall with no wood left (TASK "Repair Wall") waits for wood, then repairs on;
//  - a soldier sent into a full watch tower (TASK "Garrison") walks off to wait outside;
//  - a soldier done training (TASK "Give Training slot to Nearby Unit") makes room at the dummy;
//  - a trooper up a siege tower (TASK "Scale Siege Tower") walks off to a valid place.
// Prints "OWNTASK ..." and "UNITTEST ok/FAILED ...".
void Test_OwnTask()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok) failures++;
		printf("UNITTEST %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
		fflush(stdout);
	};
	LoadBCP("data.bcp");
	g_settings["simSeed"] = 7;
	const std::string file = PathToUtf8(g_userPath / "saved" / "Save_Games" / "own task test.sav");
	struct Seen { std::map<uint32_t, Vector3> at; std::map<uint32_t, std::string> doing; int shots = 0; };

	// the order in front and its task, "none" without one
	auto doing = [](Server& server, ServerGameObject* o) -> std::string {
		Order* order = o->orderConfig.getCurrentOrder();
		if (!order || !order->getCurrentTask()) return "none";
		return server.gameSet->orders.getString(order->blueprint) + " / " + server.gameSet->tasks.getString(order->getCurrentTask()->blueprint);
	};
	auto step = [](Server& server) {
		server.timeManager.pendingMs = server.timeManager.stepMs;
		if (server.timeManager.step()) server.simulate();
	};

	// the archers and their knight, for so many steps: the knight stands, nobody dies, no order given
	auto fight = [&](Server& server, const std::vector<uint32_t>& archers, uint32_t knight, Vector3 place, int steps, const std::function<bool(int)>& stop) {
		const GameSet& gs = *server.gameSet;
		const int hp = gs.items.names.getIndex("Hit Points"), xp = gs.items.names.getIndex("Experience"), charge = gs.items.names.getIndex("Charge Bar");
		Seen seen;
		g_onShot = [&](ServerGameObject* missile) { if (std::find(archers.begin(), archers.end(), missile->creatorId) != archers.end()) seen.shots++; };
		g_missileEnded = OnEnd;
		for (int i = 0; i < steps; i++) {
			for (uint32_t id : archers)
				if (ServerGameObject* o = server.findObject(id)) { o->setItem(hp, 1000.0f); o->setItem(charge, 200.0f); o->setItem(xp, 9.0f); }
			if (ServerGameObject* k = server.findObject(knight)) {
				k->setItem(hp, 100000.0f);
				k->orderConfig.cancelAllOrders();
				if (k->movementController.isMoving()) k->movementController.stopMovement();
				if ((k->position - place).sqlen2xz() > 0.01f) k->updatePosition(place);
			}
			step(server);
			if (stop && stop(i)) break;
		}
		g_missileEnded = nullptr;
		g_onShot = nullptr;
		for (uint32_t id : archers)
			if (ServerGameObject* o = server.findObject(id)) { seen.at[id] = o->position; seen.doing[id] = doing(server, o); }
		return seen;
	};

	std::vector<uint32_t> archers;
	uint32_t knightId = 0;
	Vector3 place;
	Seen straight;
	{
		Server server;
		server.loadSaveGame("Save_Games\\2 Player 4 Peaks.lvl");
		const GameSet& gs = *server.gameSet;
		ServerGameObject* own = server.findObject(1027);
		ServerGameObject* enemy = server.findObject(1030);
		if (!own || !enemy) { check(false, "the players are there"); return; }
		// the flattest open 60 x 130 m
		int nx, nz;
		std::tie(nx, nz) = server.terrain->getNumPlayableTiles();
		int bx = -1, bz = -1;
		float flattest = 1e30f;
		for (int z = 4; z + 26 < nz - 4; z += 2)
			for (int x = 4; x + 12 < nx - 4; x += 2) {
				float lo = 1e30f, hi = -1e30f;
				bool ok = true;
				for (int j = 0; j < 26 && ok; j++)
					for (int i = 0; i < 12 && ok; i++) {
						const auto* t = server.terrain->getPlayableTile(x + i, z + j);
						const auto& s = server.tiles[(size_t)(z + j) * nx + x + i];
						ok = t && !t->fullOfWater && s.objList.empty() && !s.building.getFrom<Server>();
						const float y = server.terrain->getHeight((x + i) * 5.0f + 2.5f, (z + j) * 5.0f + 2.5f);
						lo = std::min(lo, y); hi = std::max(hi, y);
					}
				if (ok && hi - lo < flattest) { flattest = hi - lo; bx = x; bz = z; }
			}
		if (bx < 0) { check(false, "open ground found"); return; }
		const Vector3 base((bx + 6) * 5.0f + 2.5f, 0, bz * 5.0f + 12.5f);
		auto at = [&](float x, float z) { Vector3 p = base + Vector3(x, 0, z); p.y = server.terrain->getHeight(p.x, p.z); return p; };
		auto spawn = [&](int cls, const char* name, ServerGameObject* who, Vector3 p) -> ServerGameObject* {
			const GameObjBlueprint* bp = gs.findBlueprint(cls, name);
			return bp ? server.spawnObject(bp, who, p, Vector3(0, 0, 0)) : nullptr;
		};
		auto give = [&](ServerGameObject* o, const char* order, ServerGameObject* target) {
			const int n = gs.orders.names.getIndex(order);
			return n >= 0 && o->orderConfig.addOrder(&gs.orders[n], Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, target) != nullptr;
		};
		auto run = [&](int ms) { for (int i = 0; i < ms / 20; i++) step(server); };
		const int si = gs.items.names.getIndex("Structural Integrity"), cap = gs.items.names.getIndex("Structural Integrity Capacity");
		const int wood = gs.items.names.getIndex("Wood"), food = gs.items.names.getIndex("Food"), hp = gs.items.names.getIndex("Hit Points");
		server.timeManager.unpause();
		server.timeManager.stepMs = 20;

		// a wall to repair, no wood
		{
			ServerGameObject* wall = spawn(Tags::GAMEOBJCLASS_BUILDING, "Technological Wall", own, at(0, 60));
			ServerGameObject* sapper = spawn(Tags::GAMEOBJCLASS_CHARACTER, "Sapper", own, at(0, 52));
			if (wall && sapper) {
				const float full = wall->getItem(cap), needs = wall->getItem(gs.items.names.getIndex("Wood Repair Cost"));
				wall->setItem(si, full - 1.0f);
				own->setItem(wood, 0.0f); own->setItem(food, 1000.0f);
				const bool given = give(sapper, "Repair Wall", wall);
				run(15000);
				const std::string waits = doing(server, sapper);
				printf("OWNTASK wall: capacity %.0f, wood repair cost %.0f, order given %d; repaired to %.0f without wood; the sapper: %s\n", full, needs, (int)given, wall->getItem(si), waits.c_str());
				check(waits.rfind("Wait For Wood", 0) == 0, "a sapper out of wood waits for it (" + waits + ")");
				own->setItem(wood, 5000.0f);
				wall->setItem(si, full * 0.5f);
				run(25000);
				printf("OWNTASK wall: with wood again, from %.0f to %.0f of %.0f\n", full * 0.5f, wall->getItem(si), full);
				check(wall->getItem(si) > full * 0.5f, "with wood again it repairs on");
			}
			else check(false, "a wall and a sapper");
			if (wall) server.deleteObject(wall);
			if (sapper) server.deleteObject(sapper);
			run(100);
		}
		// a full watch tower
		{
			ServerGameObject* tower = spawn(Tags::GAMEOBJCLASS_BUILDING, "Watch Tower", own, at(0, 60));
			ServerGameObject* man = spawn(Tags::GAMEOBJCLASS_CHARACTER, "Man At Arms", own, at(0, 85));
			const int inside = gs.items.names.getIndex("Garrison Head Count"), room = gs.items.names.getIndex("Garrison Capacity");
			if (tower && man) {
				tower->setItem(inside, tower->getItem(room));
				gs.commands[gs.commands.names.getIndex("Garrison")].execute(man, tower, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
				// (a full tower isn't offered to the command: the order itself, as given while there was room)
				if (doing(server, man) == "none") give(man, "Garrison", tower);
				float nearest = 1e30f;
				std::string last, all;
				for (int i = 0; i < 1500; i++) {
					step(server);
					nearest = std::min(nearest, (man->position - tower->position).len2xz());
					if (const std::string now = doing(server, man); now != last) {
						last = now;
						all += now + "; ";
						printf("OWNTASK tower t=%.2f: %s, %.1f m from the tower\n", i * 0.02f, now.c_str(), (man->position - tower->position).len2xz());
					}
				}
				printf("OWNTASK tower: %.0f of %.0f inside; the soldier came to %.1f m, stands %.1f m off, in the tower %d, %s\n", tower->getItem(inside), tower->getItem(room), nearest,
					(man->position - tower->position).len2xz(), (int)!man->isInteractable(), last.c_str());
				check(last == "none" && man->isInteractable(), "a soldier with no room in the tower stays outside with nothing left to do (" + all + ")");
				check(all.find("Move To, Then Enable") != std::string::npos, "after walking to a place beside its door");
			}
			else check(false, "a watch tower and a soldier");
			if (man) server.deleteObject(man);
			if (tower) server.deleteObject(tower);
			run(100);
		}
		// a siege tower
		{
			ServerGameObject* tower = spawn(Tags::GAMEOBJCLASS_CHARACTER, "Siege Tower Open", own, at(0, 60));
			ServerGameObject* man = spawn(Tags::GAMEOBJCLASS_CHARACTER, "Spearman", own, at(0, 75));
			if (tower && man) {
				const bool given = give(man, "Scale Siege Tower", tower);
				std::string last, all;
				for (int i = 0; i < 1500; i++) {
					step(server);
					if (const std::string now = doing(server, man); now != last) {
						last = now;
						all += now + "; ";
						printf("OWNTASK siege tower t=%.2f: %s, %.1f m from the tower\n", i * 0.02f, now.c_str(), (man->position - tower->position).len2xz());
					}
				}
				check(given && last == "none", "a trooper over the siege tower is done (" + all + ")");
			}
			else check(false, "a siege tower and a spearman");
			if (man) server.deleteObject(man);
			if (tower) server.deleteObject(tower);
			run(100);
		}

		// a soldier done with its training at a dummy
		{
			ServerGameObject* dummy = spawn(Tags::GAMEOBJCLASS_BUILDING, "Training Dummy", own, at(0, 60));
			ServerGameObject* man = spawn(Tags::GAMEOBJCLASS_CHARACTER, "Man At Arms", own, at(0, 70));
			if (dummy && man) {
				man->setItem(gs.items.names.getIndex("Experience"), 5.0f);
				give(man, "Train", dummy);
				std::string last, all;
				float before = 0.0f;
				for (int i = 0; i < 2000; i++) {
					step(server);
					if (const std::string now = doing(server, man); now != last) {
						if (last == "Train / Train") before = (man->position - dummy->position).len2xz();
						last = now;
						all += now + "; ";
						printf("OWNTASK training t=%.2f: %s, %.1f m from the dummy\n", i * 0.02f, now.c_str(), (man->position - dummy->position).len2xz());
					}
				}
				const float end = (man->position - dummy->position).len2xz();
				check(last == "none" && all.find("Train / Train") != std::string::npos, "a trained soldier is done (" + all + ")");
				check(end > 20.0f, "and has made room at the dummy: " + std::to_string((int)before) + " m from it at the end of the training, " + std::to_string((int)end) + " m later (the script: 30 m)");
			}
			else check(false, "a training dummy and a soldier");
			if (man) server.deleteObject(man);
			if (dummy) server.deleteObject(dummy);
			run(100);
		}

		// archers and a knight 40 m off
		place = at(0, 100);
		ServerGameObject* knight = spawn(Tags::GAMEOBJCLASS_CHARACTER, "Knight", enemy, place);
		for (int i = 0; i < 5; i++)
			if (ServerGameObject* a = spawn(Tags::GAMEOBJCLASS_CHARACTER, "Archer", own, at((i - 2) * 3.0f, 60)))
				archers.push_back(a->id);
		if (!knight || archers.size() != 5) { check(false, "five archers and a knight"); return; }
		knightId = knight->id;
		knight->setItem(hp, 100000.0f);
		const Command* attack = gs.commands.getPointer(server.findObject(archers[0])->blueprint->defaultAttackCommand);
		for (uint32_t id : archers) attack->execute(server.findObject(id), knight, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
		// up to the first retreat: saved there
		bool retreat = false;
		const Seen first = fight(server, archers, knightId, place, 1500, [&](int) {
			for (uint32_t id : archers)
				if (ServerGameObject* o = server.findObject(id); o && doing(server, o).rfind("Skirmish Move", 0) == 0) retreat = true;
			return retreat;
		});
		check(retreat, "an archer retreats from the knight (within 30 s)");
		check(server.saveGame(file.c_str()), "saved during the retreat");
		straight = fight(server, archers, knightId, place, 2000, nullptr);
		printf("OWNTASK archers: %d shots up to the retreat, %d in the 40 s after\n", first.shots, straight.shots);
		float farthest = 0.0f;
		for (const auto& [id, p] : straight.at) {
			farthest = std::max(farthest, (p - place).len2xz());
			printf("OWNTASK archer %u: %.1f m from the knight, %s\n", id, (p - place).len2xz(), straight.doing[id].c_str());
		}
		check(straight.shots >= 20, "five archers near a knight shoot on (" + std::to_string(straight.shots) + " shots in 40 s, at least 20)");
		check(farthest > 41.0f, "and have moved away from it");
		check(std::none_of(straight.doing.begin(), straight.doing.end(), [](const auto& d) { return d.second.find("Set Skirmish Marker") != std::string::npos; }), "none is left in \"Set Skirmish Marker\"");
	}
	// the save, played on
	{
		Server server;
		server.loadSaveGame("Save_Games\\own task test.sav");
		server.timeManager.unpause();
		server.timeManager.stepMs = 20;
		const Seen loaded = fight(server, archers, knightId, place, 2000, nullptr);
		float apart = 0.0f;
		bool same = loaded.at.size() == straight.at.size() && loaded.doing == straight.doing;
		for (const auto& [id, p] : straight.at)
			if (auto it = loaded.at.find(id); it != loaded.at.end()) apart = std::max(apart, (it->second - p).len3());
		printf("OWNTASK the save played on: %d shots (straight on %d), the archers at most %.4f m apart, their orders %s\n", loaded.shots, straight.shots, apart, same ? "the same" : "different");
		check(same && apart == 0.0f && loaded.shots == straight.shots, "a save made during the retreat plays on the same");
	}
	printf("UNITTEST own task: %s\n", failures ? "FAILED" : "PASSED");
}
