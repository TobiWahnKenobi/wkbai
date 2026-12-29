// wkbai - the test of what missiles hit (MissileTask, Order.cpp)
// Licensed under the GNU General Public License 3

#include "Order.h"
#include "file.h"
#include "gameset/command.h"
#include "gameset/gameset.h"
#include "server.h"
#include "settings.h"
#include "terrain.h"
#include "util/vecmat.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <vector>

void LoadBCP(const char* fn);

namespace {
	struct Tally { int hits = 0, others = 0, ground = 0; int shots() const { return hits + others + ground; } };
	std::function<void(ServerGameObject*, ServerGameObject*)> g_onEnd;
	void OnEnd(ServerGameObject* missile, ServerGameObject* hit) { if (g_onEnd) g_onEnd(missile, hit); }
}

// WKB_RANGED_STAGE=<name>: instead of the test, a scene for the same duel in the original game, saved in
// the original's format (load it there, let it run, save; the same with test 36's "diffRun"): five lanes
// on 2 Player 4 Peaks, new shooters (Experience 0: it grows with every shot, so it counts them) and
// Sappers, who don't answer missiles and stand by themselves. Prints "STAGE <lane> <role> <ids>".
static void StageDuel(const char* name)
{
	Server server;
	server.loadSaveGame("Save_Games\\2 Player 4 Peaks.lvl");
	const GameSet& gs = *server.gameSet;
	ServerGameObject* own = server.findObject(1027);
	ServerGameObject* enemy = server.findObject(1030);
	if (!own || !enemy) return;
	struct Lane { const char* name; const char* shooter; int targets; const char* building; float distance; int rank; float rankAt = 8.0f; const char* rankOf = "Sapper"; }; // (rank: 1 own men, 2 enemies, 3 an own block)
	const std::vector<Lane> first = {
		{ "gunners_own_rank", "Gunner", 1, nullptr, 40, 1 }, { "archers_own_rank", "Archer", 1, nullptr, 50, 1 },
		{ "archers_man", "Archer", 1, nullptr, 50, 0 }, { "archers_block", "Archer", 25, nullptr, 50, 0 }, { "archers_building", "Archer", 0, "Barracks Stone", 50, 0 },
	};
	const std::vector<Lane> ranks = {
		{ "gunners_enemy_8", "Gunner", 1, nullptr, 40, 2, 8 }, { "gunners_own_25", "Gunner", 1, nullptr, 40, 1, 25 }, { "gunners_enemy_25", "Gunner", 1, nullptr, 40, 2, 25 },
		{ "archers_enemy_8", "Archer", 1, nullptr, 50, 2, 8 }, { "gunners_man", "Gunner", 1, nullptr, 40, 0 }, { "mangonels_building", "Mangonel", 0, "Barracks Stone", 60, 0 },
	};
	const std::vector<Lane> tall = {
		{ "gunners_own_tower", "Gunner", 1, nullptr, 40, 1, 15, "Siege Tower" }, { "gunners_own_ram", "Gunner", 1, nullptr, 40, 1, 15, "Battering Ram" },
		{ "gunners_own_block", "Gunner", 1, nullptr, 40, 3, 32 }, { "archers_own_block", "Archer", 1, nullptr, 50, 3, 46 },
		{ "archers_building", "Archer", 0, "Barracks Stone", 45, 0 }, { "archers_manor", "Archer", 0, "Manor", 50, 0 },
	};
	const std::vector<Lane>& lanes = strstr(name, "2") ? ranks : strstr(name, "3") ? tall : first; // (by the digit in the name)
	int nx, nz;
	std::tie(nx, nz) = server.terrain->getNumPlayableTiles();
	std::vector<Vector3> bases, busy;
	auto walk = [&](CommonGameObject* obj, auto& self) -> void {
		for (const auto& [type, children] : obj->children)
			for (CommonGameObject* child : children) {
				if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) busy.push_back(child->position);
				self(child, self);
			}
	};
	walk(server.getLevel(), walk);
	if (strstr(name, "4")) { // the enemy's own Manor of the map, mangonels and archers
		ServerGameObject* manor = nullptr;
		auto find = [&](CommonGameObject* obj, auto& self) -> void {
			for (const auto& [type, children] : obj->children)
				for (CommonGameObject* child : children) {
					if (child->blueprint->name == "Manor" && ((ServerGameObject*)child)->getPlayer() == enemy) manor = (ServerGameObject*)child;
					self(child, self);
				}
		};
		find(server.getLevel(), find);
		if (!manor) return;
		manor->setItem(gs.items.names.getIndex("Structural Integrity"), 100000.0f);
		for (int lane = 0; lane < 2; lane++) {
			printf("STAGE %s target %u\n", lane ? "archers_manor" : "mangonels_manor", manor->id);
			for (int i = 0; i < 5; i++) {
				Vector3 p = manor->position + (lane ? Vector3(-45.0f, 0, (i - 2) * 3.0f) : Vector3((i - 2) * 3.0f, 0, 60.0f));
				p.y = server.terrain->getHeight(p.x, p.z);
				ServerGameObject* o = server.spawnObject(gs.findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, lane ? "Archer" : "Mangonel"), own, p, Vector3(0, 0, 0));
				o->setItem(gs.items.names.getIndex("Hit Points"), 100000.0f);
				o->setItem(gs.items.names.getIndex("Charge Bar"), 100000.0f);
				printf("STAGE %s shooter %u\n", lane ? "archers_manor" : "mangonels_manor", o->id);
				gs.commands.getPointer(o->blueprint->defaultAttackCommand)->execute(o, manor, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
			}
		}
	}
	for (const Lane& lane : lanes) {
		if (strstr(name, "4")) break;
		// the flattest open 30 x 90 m, 80 m from the buildings and the other lanes
		int bx = -1, bz = -1;
		float flattest = 1e30f;
		for (int z = 4; z + 18 < nz - 4; z++)
			for (int x = 4; x + 6 < nx - 4; x++) {
				const Vector3 mid((x + 3) * 5.0f, 0, (z + 9) * 5.0f);
				bool ok = std::all_of(busy.begin(), busy.end(), [&](const Vector3& b) { return (b - mid).len2xz() > 80.0f; })
					&& std::all_of(bases.begin(), bases.end(), [&](const Vector3& b) { return (b - mid).len2xz() > 80.0f; });
				float lo = 1e30f, hi = -1e30f;
				for (int j = 0; j < 18 && ok; j++)
					for (int i = 0; i < 6 && ok; i++) {
						const auto* t = server.terrain->getPlayableTile(x + i, z + j);
						const auto& tile = server.tiles[(size_t)(z + j) * nx + x + i];
						ok = t && !t->fullOfWater && tile.objList.empty() && !tile.building.getFrom<Server>();
						const float y = server.terrain->getHeight((x + i) * 5.0f + 2.5f, (z + j) * 5.0f + 2.5f);
						lo = std::min(lo, y); hi = std::max(hi, y);
					}
				if (ok && hi - lo < flattest) { flattest = hi - lo; bx = x; bz = z; }
			}
		if (bx < 0) { printf("STAGE %s: no room\n", lane.name); continue; }
		bases.push_back(Vector3((bx + 3) * 5.0f, 0, (bz + 9) * 5.0f));
		auto at = [&](float x, float z) { Vector3 p((bx + 3) * 5.0f + x, 0, bz * 5.0f + 12.5f + z); p.y = server.terrain->getHeight(p.x, p.z); return p; };
		auto spawn = [&](int cls, const char* type, ServerGameObject* who, const Vector3& p, const char* role) {
			ServerGameObject* o = server.spawnObject(gs.findBlueprint(cls, type), who, p, Vector3(0, 0, 0));
			o->setItem(gs.items.names.getIndex(cls == Tags::GAMEOBJCLASS_BUILDING ? "Structural Integrity" : "Hit Points"), 100000.0f);
			printf("STAGE %s %s %u\n", lane.name, role, o->id);
			return o;
		};
		printf("STAGE %s at (%.0f, %.0f), heights within %.1f m\n", lane.name, at(0, 0).x, at(0, 0).z, flattest);
		ServerGameObject* target = nullptr;
		if (lane.building) target = spawn(Tags::GAMEOBJCLASS_BUILDING, lane.building, enemy, at(0, lane.distance), "target");
		const int side = lane.targets > 1 ? 5 : 1;
		for (int i = 0; i < lane.targets; i++) {
			ServerGameObject* o = spawn(Tags::GAMEOBJCLASS_CHARACTER, "Sapper", enemy, at((i % side - (side - 1) * 0.5f) * 2.0f, lane.distance + (i / side) * 2.0f), "target");
			if (!target) target = o;
		}
		for (int i = 0; lane.rank == 3 && i < 45; i++) // (nine files of five, 1 m apart, 0.6 m deep)
			spawn(Tags::GAMEOBJCLASS_CHARACTER, lane.rankOf, own, at((i % 9 - 4) * 1.0f, lane.rankAt + (i / 9) * 0.6f), "rank");
		for (int i = 0; lane.rank && lane.rank != 3 && i < 5; i++) // (a man each 3 m)
			spawn(Tags::GAMEOBJCLASS_CHARACTER, lane.rankOf, lane.rank == 2 ? enemy : own, at((i - 2) * 3.0f, lane.rankAt), "rank");
		for (int i = 0; i < 5; i++) {
			ServerGameObject* o = spawn(Tags::GAMEOBJCLASS_CHARACTER, lane.shooter, own, at((i - 2) * 3.0f, 0.0f), "shooter");
			o->setItem(gs.items.names.getIndex("Charge Bar"), 100000.0f);
			gs.commands.getPointer(o->blueprint->defaultAttackCommand)->execute(o, target, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
		}
	}
	server.saveOriginalFormat = true;
	const std::string path = PathToUtf8(g_userPath / "saved" / "Save_Games" / PathFromUtf8(std::string(name) + ".sav"));
	printf("STAGE saved %d to %s\n", (int)server.saveGame(path.c_str()), path.c_str());
}

// What ranged units hit, on 2 Player 4 Peaks' flattest open ground (boats on Forking River's water):
//  - the inverse of a scaled object's matrix takes points back to where they were (nearly every
//    character has SCALE_APPEARANCE 1.5; without the determinant their hit boxes were 1.5^3 too small);
//  - five shooters of a kind and a target that never dies, 40 s a case: how many shots hit it. With
//    the experience that takes the scatter away ("Arrow Inaccuracy" is max(0, 3 - Experience)) a
//    standing target is hit by nearly every shot, a walking one by most;
//  - recruits against one man and against a block of 25, a building, a hilltop, steps of 100 ms.
// Prints "RANGED <case>: ..." and "UNITTEST ok/FAILED ...". WKB_RANGED=<part of a case's name>: those only.
void Test_RangedHits()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok) failures++;
		printf("UNITTEST %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
		fflush(stdout);
	};
	for (const Vector3& s : { Vector3(1, 1, 1), Vector3(1.5f, 1.5f, 1.5f), Vector3(3.0f, 2.0f, 3.0f), Vector3(0.2f, 0.2f, 0.2f) }) {
		const Matrix m = Matrix::getScaleMatrix(s) * Matrix::getRotationYMatrix(0.7f) * Matrix::getTranslationMatrix(Vector3(300, 20, 400));
		const Vector3 p(0.3f, 1.2f, -0.4f);
		const Vector3 back = p.transform(m).transform(m.getInverse4x3());
		check((back - p).len3() < 0.01f, "the inverse of a matrix of scale " + std::to_string(s.x) + "/" + std::to_string(s.y) + " takes a point back");
	}

	LoadBCP("data.bcp");
	g_settings["simSeed"] = 7;
	if (const char* stage = getenv("WKB_RANGED_STAGE"); stage && *stage) { StageDuel(stage); return; }
	const char* only = getenv("WKB_RANGED");
	struct Case {
		std::string name; const char* shooter; int shooters; const char* target; int targets; bool building;
		float distance; bool moving; float experience; int stepMs; bool hill; float atLeast; // (the share that must hit; 0: only printed)
		const char* garrison = nullptr; // the shooters go into this building of ours first
		const char* front = nullptr; // a rank of five of these stands this far in front of the shooters,
		float frontAt = 0.0f; bool frontOwn = true; // ours or the enemy's
	};
	const Case land[] = {
		{ "archers, veteran, standing man 40 m",   "Archer", 5, "Spearman", 1, false, 40, false, 9, 20, false, 0.95f },
		{ "archers, veteran, standing man 65 m",   "Archer", 5, "Spearman", 1, false, 65, false, 9, 20, false, 0.95f },
		{ "archers, veteran, walking man 40 m",    "Archer", 5, "Spearman", 1, false, 40, true, 9, 20, false, 0.6f },
		{ "archers, veteran, walking man 60 m",    "Archer", 5, "Spearman", 1, false, 60, true, 9, 20, false, 0.5f },
		{ "archers, veteran, riding scout 40 m",   "Archer", 5, "Scout", 1, false, 40, true, 9, 20, false, 0.5f },
		{ "archers, veteran, standing, 100 ms steps", "Archer", 5, "Spearman", 1, false, 40, false, 9, 100, false, 0.95f },
		{ "archers, veteran, man on a hill",       "Archer", 5, "Spearman", 1, false, 40, false, 9, 20, true, 0.9f },
		{ "archers, recruits, standing man 20 m",  "Archer", 5, "Spearman", 1, false, 20, false, 0, 20, false, 0.15f },
		{ "archers, recruits, standing man 40 m",  "Archer", 5, "Spearman", 1, false, 40, false, 0, 20, false, 0.05f },
		{ "archers, recruits, block of 25, 40 m",  "Archer", 5, "Spearman", 25, false, 40, false, 0, 20, false, 0.3f },
		{ "archers, recruits, building 40 m",      "Archer", 5, "Barracks Stone", 1, true, 40, false, 0, 20, false, 0.95f },
		{ "gunners, veteran, standing man 40 m",   "Gunner", 5, "Spearman", 1, false, 40, false, 9, 20, false, 0.95f },
		{ "gunners, recruits, block of 25, 40 m",  "Gunner", 5, "Spearman", 25, false, 40, false, 0, 20, false, 0.3f },
		{ "javelineers, veteran, standing man 30 m", "Javelineer", 5, "Spearman", 1, false, 30, false, 9, 20, false, 0.95f },
		{ "celestial archers, veteran, knight 40 m", "Celestial Archer", 5, "Knight", 1, false, 40, false, 9, 20, false, 0.95f },
		{ "bowwomen, veteran, standing man 40 m",  "Pagan Mounted Bowoman", 5, "Spearman", 1, false, 40, false, 9, 20, false, 0.95f },
		{ "mangonels, block of 25, 60 m",          "Mangonel", 5, "Spearman", 25, false, 60, false, 9, 20, false, 0.3f },
		{ "bombards, block of 25, 60 m",           "Bombard", 5, "Spearman", 25, false, 60, false, 9, 20, false, 0.3f },
		{ "mangonels, building 60 m",              "Mangonel", 5, "Barracks Stone", 1, true, 60, false, 0, 20, false, 0.95f },
		{ "trebuchets, building 100 m",            "Trebuchet", 3, "Barracks Stone", 1, true, 100, false, 0, 20, false, 0.9f },
		{ "watch tower, 5 archers inside, spearman 40 m", "Archer", 5, "Spearman", 1, false, 40, false, 0, 20, false, 0.1f, "Watch Tower" },
		{ "gunners behind an own rank 8 m ahead, man 40 m", "Gunner", 5, "Spearman", 1, false, 40, false, 9, 20, false, 0.9f, nullptr, "Spearman", 8.0f, true },
		{ "gunners behind own siege towers 15 m ahead, man 40 m", "Gunner", 5, "Spearman", 1, false, 40, false, 9, 20, false, 0.9f, nullptr, "Siege Tower", 15.0f, true },
		{ "archers behind own siege towers 25 m ahead, man 50 m", "Archer", 5, "Spearman", 1, false, 50, false, 9, 20, false, 0.9f, nullptr, "Siege Tower", 25.0f, true },
		{ "gunners behind an enemy rank 8 m ahead, man 40 m", "Gunner", 5, "Spearman", 1, false, 40, false, 9, 20, false, 0.0f, nullptr, "Spearman", 8.0f, false },
	};
	// WKB_RANGED_SURVEY=1, printed only: every ranged type at the experience it has in play (new: 0;
	// 0.4: about 25 arrows or 50 bullets shot) at one man, at a block of 25 and at a building; every
	// garrison building; own and enemy ranks in the line of fire
	std::vector<Case> survey;
	for (const auto& [who, far] : std::vector<std::pair<const char*, float>>{ { "Archer", 50.f }, { "Pagan Archer", 50.f }, { "Celestial Archer", 50.f },
			{ "Pagan Mounted Bowoman", 50.f }, { "Javelineer", 40.f }, { "Gunner", 50.f }, { "Mounted Hand Gunner", 50.f }, { "Mangonel", 60.f }, { "Bombard", 60.f },
			{ "Trebuchet", 80.f }, { "Rocket Launcher", 80.f }, { "Infernal Engine", 60.f }, { "Rock Thrower", 40.f } }) {
		for (const float xpNow : { 0.0f, 0.4f })
			for (const int men : { 1, 25 })
				survey.push_back({ std::string("survey ") + who + ", XP " + (xpNow > 0.0f ? "0.4" : "0") + (men > 1 ? ", block of 25, " : ", one man, ") + std::to_string((int)far) + " m",
					who, 5, "Spearman", men, false, far, false, xpNow, 20, false, 0.0f });
		survey.push_back({ std::string("survey ") + who + ", XP 0, building, " + std::to_string((int)far) + " m", who, 5, "Barracks Stone", 1, true, far, false, 0.0f, 20, false, 0.0f });
	}
	for (const char* b : { "Watch Tower", "Fort Wood", "Fort Stone", "Unaligned Tower Stone", "Celestial Tower", "Technological Tower Stone", "Manor", "Keep", "Castle", "Palace" })
		for (const char* who : { "Archer", "Gunner" })
			survey.push_back({ std::string("survey garrison ") + b + ", 5 " + who + "s, block of 25, 50 m", who, 5, "Spearman", 25, false, 50, false, 0, 20, false, 0.0f, b });
	for (const char* who : { "Archer", "Gunner", "Mangonel" })
		for (const bool ours : { true, false })
			for (const float ahead : { 8.0f, 25.0f })
				survey.push_back({ std::string("survey line of fire ") + who + ", " + (ours ? "own" : "enemy") + " rank " + std::to_string((int)ahead) + " m ahead, man 50 m",
					who, 5, "Spearman", 1, false, 50, false, 0.4f, 20, false, 0.0f, nullptr, "Spearman", ahead, ours });
	const bool surveying = getenv("WKB_RANGED_SURVEY") != nullptr, tracing = getenv("WKB_RANGED_TRACE") != nullptr;
	const Case sea[] = {
		{ "arrow boats, veteran, cog 40 m",        "Arrow Boat", 3, "Cog", 1, false, 40, false, 9, 20, false, 0.9f },
	};
	for (int map = 0; map < (surveying ? 1 : 2); map++) {
		Server server;
		server.loadSaveGame(map ? "Save_Games\\2 Player Forking River.lvl" : "Save_Games\\2 Player 4 Peaks.lvl");
		const GameSet& gs = *server.gameSet;
		ServerGameObject* own = server.findObject(1027);
		ServerGameObject* enemy = server.findObject(1030);
		if (!own || !enemy) { check(false, "the players are there"); continue; }
		const int hp = gs.items.names.getIndex("Hit Points"), xp = gs.items.names.getIndex("Experience");
		const int charge = gs.items.names.getIndex("Charge Bar"), si = gs.items.names.getIndex("Structural Integrity");
		const int move = gs.commands.names.getIndex("Move");
		// the flattest 120 x 60 m without buildings, trees or water (or: all deep water); and the
		// steepest rise over 40 m between two open tiles
		int nx, nz;
		std::tie(nx, nz) = server.terrain->getNumPlayableTiles();
		auto open = [&](int tx, int tz) {
			const auto* t = server.terrain->getPlayableTile(tx, tz);
			const auto& s = server.tiles[(size_t)tz * nx + tx];
			return t && (bool)t->fullOfWater == (map == 1) && s.objList.empty() && !s.building.getFrom<Server>();
		};
		auto height = [&](int tx, int tz) { return server.terrain->getHeight(tx * 5.0f + 2.5f, tz * 5.0f + 2.5f); };
		int bx = -1, bz = -1;
		float flattest = 1e30f;
		const int w = map ? 6 : 12, h = map ? 12 : 26;
		for (int z = 4; z + h < nz - 4; z += 2)
			for (int x = 4; x + w < nx - 4; x += 2) {
				float lo = 1e30f, hi = -1e30f;
				bool ok = true;
				for (int j = 0; j < h && ok; j++)
					for (int i = 0; i < w && ok; i++) {
						ok = open(x + i, z + j);
						lo = std::min(lo, height(x + i, z + j)); hi = std::max(hi, height(x + i, z + j));
					}
				if (map) hi = lo;
				if (ok && hi - lo < flattest) { flattest = hi - lo; bx = x; bz = z; }
			}
		int hx = -1, hz = -1;
		float steepest = 0.0f;
		for (int z = 4; map == 0 && z + 14 < nz; z += 2)
			for (int x = 4; x < nx - 4; x += 2) {
				bool ok = true;
				for (int j = 0; j < 9 && ok; j++) ok = open(x, z + j);
				const float rise = ok ? height(x, z + 8) - height(x, z) : 0.0f;
				if (rise > steepest && rise < 25.0f) { steepest = rise; hx = x; hz = z; }
			}
		printf("RANGED ground: %s, flattest at (%d, %d), %.1f m between its lowest and highest; the hill rises %.1f m over 40 m\n", map ? "Forking River" : "4 Peaks", bx * 5, bz * 5, flattest, steepest);
		if (bx < 0) { check(false, "open ground found"); continue; }
		server.timeManager.unpause();
		const std::vector<Case> cases = map ? std::vector<Case>(std::begin(sea), std::end(sea)) : surveying ? survey : std::vector<Case>(std::begin(land), std::end(land));
		for (const Case& c : cases) {
			if (only && *only && c.name.find(only) == std::string::npos)
				continue;
			const GameObjBlueprint* sbp = gs.findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, c.shooter);
			const GameObjBlueprint* tbp = gs.findBlueprint(c.building ? Tags::GAMEOBJCLASS_BUILDING : Tags::GAMEOBJCLASS_CHARACTER, c.target);
			if (!sbp || !tbp || (c.hill && hx < 0)) { check(false, c.name + ": can be set up"); continue; }
			const Command* attack = gs.commands.getPointer(sbp->defaultAttackCommand);
			if (!attack) { check(false, c.name + ": has an attack command"); continue; }
			const Vector3 base = c.hill ? Vector3(hx * 5.0f + 2.5f, 0, hz * 5.0f + 2.5f) : Vector3((bx + w / 2) * 5.0f + 2.5f, 0, bz * 5.0f + 12.5f);
			auto at = [&](float x, float z) { Vector3 p = base + Vector3(x, 0, z); p.y = server.terrain->getHeightEx(p.x, p.z, map == 1); return p; };
			std::vector<SrvGORef> shooters, targets;
			std::vector<uint32_t> shooterIds, targetIds;
			const float gap = map ? 8.0f : 3.0f;
			for (int i = 0; i < c.shooters; i++) {
				ServerGameObject* o = server.spawnObject(sbp, own, at((i - (c.shooters - 1) * 0.5f) * gap, 0), Vector3(0, 3.14159f, 0));
				o->setItem(xp, c.experience);
				shooters.emplace_back(o); shooterIds.push_back(o->id);
			}
			auto run = [&](int steps) {
				for (int step = 0; step < steps; step++) {
					server.timeManager.pendingMs = server.timeManager.stepMs;
					if (server.timeManager.step()) server.simulate();
				}
			};
			ServerGameObject* fort = nullptr;
			if (c.garrison) {
				const GameObjBlueprint* fbp = gs.findBlueprint(Tags::GAMEOBJCLASS_BUILDING, c.garrison);
				if (!fbp) { check(false, c.name + ": has its building"); continue; }
				fort = server.spawnObject(fbp, own, at(0, 0), Vector3(0, 0, 0));
				server.timeManager.stepMs = c.stepMs;
				for (size_t i = 0; i < shooters.size(); i++) {
					shooters[i]->updatePosition(at(-10.0f + i * 5.0f, 25.0f));
					gs.commands[gs.commands.names.getIndex("Garrison")].execute(shooters[i].get(), fort, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
				}
				run(1000);
				const auto in = fort->associates.find(gs.associations.names.getIndex("Garrison"));
				printf("RANGED %s: %d inside\n", c.name.c_str(), in == fort->associates.end() ? 0 : (int)in->second.size());
			}
			const int side = c.targets > 1 ? 5 : 1;
			std::vector<Vector3> places;
			for (int i = 0; i < c.targets; i++) {
				const Vector3 p = at((i % side - (side - 1) * 0.5f) * 2.0f + (c.moving ? -15.0f : 0.0f), c.distance + (i / side) * 2.0f);
				ServerGameObject* o = server.spawnObject(tbp, enemy, p, Vector3(0, 0, 0));
				targets.emplace_back(o); targetIds.push_back(o->id); places.push_back(p);
			}
			if (c.front) // (stands like the targets, but isn't one)
				for (int i = 0; i < 5; i++) {
					const Vector3 p = at((i - 2) * 3.0f, c.frontAt);
					ServerGameObject* o = server.spawnObject(gs.findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, c.front), c.frontOwn ? own : enemy, p, Vector3(0, 0, 0));
					targets.emplace_back(o); places.push_back(p);
				}
			std::vector<uint32_t> frontIds;
			for (size_t i = targetIds.size(); i < targets.size(); i++) frontIds.push_back(targets[i]->id);
			int frontHits = 0;
			std::vector<Vector3> ends; // where the shots at a building came down
			Tally t;
			std::map<std::string, int> kinds;
			g_onEnd = [&](ServerGameObject* missile, ServerGameObject* hit) {
				if (fort ? missile->getPlayer() != own : std::find(shooterIds.begin(), shooterIds.end(), missile->creatorId) == shooterIds.end())
					return;
				kinds[missile->blueprint->name]++;
				if (c.building) ends.push_back(missile->position);
				if (hit && std::find(frontIds.begin(), frontIds.end(), hit->id) != frontIds.end()) frontHits++;
				if (!hit) t.ground++;
				else if (std::find(targetIds.begin(), targetIds.end(), hit->id) != targetIds.end()) t.hits++;
				else t.others++;
			};
			g_missileEnded = OnEnd;
			server.timeManager.stepMs = c.stepMs;
			const int steps = 40000 / c.stepMs, every = 1000 / c.stepMs;
			bool right = true;
			for (int step = 0; step < steps; step++) {
				for (auto& r : shooters)
					if (ServerGameObject* o = r.get()) {
						o->setItem(hp, 1000.0f); o->setItem(charge, 200.0f); o->setItem(xp, c.experience);
						if (!fort && step % every == 0 && !o->orderConfig.getCurrentOrder() && targets[0].get())
							attack->execute(o, targets[0].get(), Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
					}
				if (tracing && step % every == 0)
					for (auto& r : shooters)
						if (ServerGameObject* o = r.get()) {
							Order* order = o->orderConfig.getCurrentOrder();
							printf("TRACE %s t=%d %u at (%.1f, %.1f), %.1f m from the target, moving %d, order %s\n", c.name.c_str(), step / every, o->id, o->position.x, o->position.z,
								targets[0].get() ? (targets[0]->position - o->position).len2xz() : -1.0f, (int)o->movementController.isMoving(),
								order ? gs.orders.names.getString(order->blueprint->bpid).c_str() : "none");
						}
				for (size_t i = 0; i < targets.size(); i++)
					if (ServerGameObject* o = targets[i].get()) {
						o->setItem(hp, 100000.0f); o->setItem(si, 100000.0f);
						if (c.building)
							continue;
						if (!c.moving) { // stands whatever its scripts want
							o->orderConfig.cancelAllOrders();
							if (o->movementController.isMoving()) o->movementController.stopMovement();
							if ((o->position - places[i]).sqlen2xz() > 0.01f) o->updatePosition(places[i]);
						}
						else if (step % (every * 6) == 0) { // to and fro across the line of fire
							gs.commands[move].execute(o, nullptr, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, at(right ? 22.0f : -22.0f, c.distance));
							right = !right;
						}
					}
				server.timeManager.pendingMs = server.timeManager.stepMs;
				if (server.timeManager.step())
					server.simulate();
			}
			g_missileEnded = nullptr;
			g_onEnd = nullptr;
			std::string which;
			for (const auto& [n, k] : kinds) which += (which.empty() ? "" : ", ") + std::to_string(k) + " " + n;
			const float share = t.shots() ? (float)t.hits / t.shots() : 0.0f;
			printf("RANGED %s: %d of %d shots hit (%.0f %%), %d another object, %d the ground [%s]\n", c.name.c_str(), t.hits, t.shots(), 100.0f * share, t.others, t.ground, which.c_str());
			char need[96];
			snprintf(need, sizeof(need), ": at least %.0f %% hit (%.0f %% of %d)", c.atLeast * 100.0f, share * 100.0f, t.shots());
			check(t.shots() > 0 && share >= c.atLeast, c.name + need);
			// shots pass through the own side's men and engines, not through the enemy's (the original's
			// duel of 2026-12-29: own ranks, towers, rams and a block of 45, no hit in 1000 shots)
			if (c.front) check(c.frontOwn ? frontHits == 0 : frontHits > 0, c.name + ": " + std::to_string(frontHits) + " shots hit the rank in front");
			// every shot at a building goes for the same point of it
			float apart = 0.0f;
			for (const Vector3& a : ends)
				for (const Vector3& b : ends) apart = std::max(apart, (a - b).len2xz());
			if (c.building && std::string(c.shooter) == "Mangonel") {
				char said[64];
				snprintf(said, sizeof(said), ": the shots come down within %.1f m", apart);
				check(apart < 4.0f, c.name + said);
			}
			for (auto* list : { &shooters, &targets })
				for (auto& r : *list)
					if (r.get()) server.deleteObject(r.get());
			if (fort) server.deleteObject(fort);
			// what is still in the air comes down before the next case
			run(500);
		}
	}
	printf("UNITTEST ranged hits: %s\n", failures ? "FAILED" : "PASSED");
}
