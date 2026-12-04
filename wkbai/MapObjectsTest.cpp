// wkbai - headless test of step 17.7 (MapObjects.h): a generated map with four bases (two starts
// given, two chosen), their buildings laid out by intent, every building passing the server's
// own placement rules, fair gold and stone near every base, forests by habitat, the checks in
// the compiler's report and in describe_map, a building placed by hand where the rules refuse it
// reported with its place, the same objects from the same map twice, the city working in the
// game (a house fits by the Manor) and the map played a minute.
// Test "Map objects" in test.cpp.
// Licensed under the GNU General Public License 3

#include "MapObjects.h"
#include "MapTerrain.h"
#include "MapFolder.h"
#include "MapAuthoring.h"
#include "StampdownPlan.h"
#include "server.h"
#include "terrain.h"
#include "file.h"
#include "settings.h"
#include "gameset/gameset.h"
#include "gameset/GameObjBlueprint.h"
#include "tags.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <regex>
#include <string>
#include <vector>

namespace {
	using oj = nlohmann::ordered_json;
	namespace fs = std::filesystem;
	std::string Text(const fs::path& p)
	{
		std::ifstream f(p, std::ios::binary);
		return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
	}
	void Step(Server& server, int steps)
	{
		server.timeManager.stepMs = 20;
		for (int i = 0; i < steps; i++) {
			server.timeManager.pendingMs = server.timeManager.stepMs;
			if (server.timeManager.step())
				server.simulate();
		}
	}
	std::string F(double v)
	{
		char b[32];
		snprintf(b, sizeof(b), "%.2f", v);
		return b;
	}
}

void Test_MapObjects()
{
	LoadBCP("data.bcp");
	bool all = true;
	auto check = [&](const char* what, bool ok, const std::string& detail) {
		printf("MAPOBJ %s %d %s\n", what, (int)ok, detail.c_str());
		fflush(stdout);
		all = all && ok;
	};
	const fs::path folder = g_userPath / "saved" / "Maps" / "4 Player Map Objects Test.wkbai";
	std::error_code ec;
	fs::remove_all(folder, ec);
	fs::create_directories(folder, ec);
	Terrain ref;
	ref.readBCM("Maps\\128_4Peaks\\128_4Peaks.bcm");
	std::string db, sky;
	for (wchar_t c : ref.texDbPath) if (c) db += (char)c;
	for (wchar_t c : ref.skyTextureDirectory) if (c) sky += (char)c;
	const int playable = 256, edge = 30, w = playable + 2 * edge;
	oj mj;
	mj["format"] = "wkbai map";
	mj["version"] = 1;
	mj["name"] = "Map Objects Test";
	mj["size"] = { { "tiles", { w, w } }, { "edge", edge } };
	mj["heights"] = { { "scale", 1.0 } };
	mj["textures"] = { { "database", db }, { "translation", "Maps\\Map_Textures\\128_4Peaks.lttt" } };
	mj["sky"] = sky;
	mj["seed"] = 1707;
	// two starts given (west and east), two chosen by the compiler
	mj["players"] = oj::array({
		{ { "name", "West" }, { "colour", 1 }, { "start", { 220, 640 } }, { "base", "Manor" }, { "peasants", 4 } },
		{ { "name", "East" }, { "colour", 2 }, { "start", { 1060, 640 } }, { "base", "Manor" }, { "peasants", 4 } },
		{ { "name", "North" }, { "colour", 3 }, { "start", "auto" }, { "base", "Manor" }, { "peasants", 4 } },
		{ { "name", "South" }, { "colour", 4 }, { "start", "auto" }, { "base", "Manor" }, { "peasants", 4 } } });
	mj["bases"] = { { "edgeM", 120 }, { "waterM", 50 }, { "minApartM", 400 },
		{ "buildings", oj::array({
			{ { "blueprint", "City Houses" }, { "count", 3 }, { "distance", { 12, 40 } } },
			{ { "blueprint", "Barracks Stone" }, { "count", 1 }, { "distance", { 15, 45 } }, { "toward", "centre" } },
			{ { "blueprint", "Standard Farm" }, { "count", 2 }, { "distance", { 30, 70 } }, { "toward", "away" } } }) } };
	// a river north to south through the middle (water), a lake basin in the north-east, hills
	mj["terrain"] = { { "base", 30 }, { "noise", { { "amplitude", 5 }, { "scale", 280 } } } };
	mj["features"] = oj::array({
		{ { "kind", "river" }, { "id", "midriver" }, { "line", { { 650, 1290 }, { 620, 640 }, { 660, -10 } } }, { "width", 14 }, { "depth", 2.0 }, { "meander", 0.35 },
			{ "water", true } },
		{ { "kind", "basin" }, { "id", "mere" }, { "at", { 1000, 1030 } }, { "radius", 110 }, { "depth", 9 }, { "water", 28.3 } },
		{ { "kind", "hill" }, { "id", "sw hill" }, { "at", { 300, 250 } }, { "radius", 160 }, { "height", 60 } },
		{ { "kind", "hill" }, { "id", "ne hill" }, { "at", { 1050, 300 } }, { "radius", 130 }, { "height", 55 } } });
	mj["ground"] = { { "preset", "temperate" } };
	const oj oak = oj::array({ "Deciduous Tree", oj::array({ "Oak01", "Oak02", "Oak03" }) }), pine = oj::array({ "Coniferous Tree", oj::array({ "Pine01", "Pine02" }) });
	mj["scatter"] = oj::array({
		// forests by habitat: patches of good soil, a little likelier near water, none on the
		// banks, few up the hills, within the budget (700 trees a km2)
		{ { "id", "forest" }, { "objects", oj::array({ oak }) }, { "objectsHigh", oj::array({ pine }) }, { "highFrom", 40 }, { "highTo", 60 }, { "highMin", 0.1 },
			{ "highMax", 0.9 }, { "habitat", { { "cover", 0.2 } } }, { "density", 90 }, { "spacing", 6 }, { "clump", 0.3 }, { "awayFromBases", 70 } },
		// a woodlot, gold and stone by every base, the same for each
		{ { "id", "woodlot" }, { "near", "bases" }, { "objects", oj::array({ oak }) }, { "groups", 1 }, { "size", 20 }, { "spread", 16 }, { "distance", { 75, 110 } } },
		{ { "id", "gold" }, { "near", "bases" }, { "objects", oj::array({ "Gold Deposit Medium" }) }, { "groups", 2 }, { "size", 3 }, { "distance", { 70, 150 } } },
		{ { "id", "stone" }, { "near", "bases" }, { "objects", oj::array({ "Rock Outcrop Medium" }) }, { "groups", 2 }, { "size", 3 }, { "distance", { 70, 150 } } },
		// lone trees on the open grass, few
		{ { "id", "lone" }, { "objects", oj::array({ oak }) }, { "on", oj::array({ "grass", "meadow" }) }, { "density", 1.5 }, { "spacing", 10 } },
		// kept to an area (step 17.9): groups over the map only within a circle, a density rule
		// only within a rectangle and not on the south-west hill
		{ { "id", "area groups" }, { "objects", oj::array({ "Gold Deposit Big" }) }, { "count", 4 }, { "size", 2 }, { "spread", 8 },
			{ "areaJitter", 0 }, { "area", { { "circle", { { "at", { 850, 950 } }, { "radius", 100 } } } } } },
		{ { "id", "area density" }, { "objects", oj::array({ "Stone1" }) }, { "on", oj::array({ "GRASS1", "GRASS3", "GRASS4", "MIDHILL1", "LOWHILL1" }) }, { "density", 2 }, { "spacing", 12 },
			{ "areaJitter", 0 }, { "area", oj::array({ { { "rect", { 100, 100, 600, 600 } } } }) }, { "notArea", { { "circle", { { "at", { 300, 250 } }, { "radius", 160 } } } } } },
		// props: a fallen town's ruined buildings, written as PROP objects
		{ { "id", "ruins" }, { "objects", oj::array({ "Ruined Manor", "Ruined Church" }) }, { "count", 3 }, { "size", 1 }, { "spread", 1 },
			{ "areaJitter", 0 }, { "area", { { "circle", { { "at", { 400, 1000 } }, { "radius", 110 } } } } } } });
	std::vector<uint16_t> flat((size_t)(w + 1) * (w + 1), 30 * 256);
	MapFolder::WritePng16(folder / "heights.png", w + 1, w + 1, flat);
	std::ofstream(folder / "map.json", std::ios::binary) << mj.dump(1) << "\n";
	oj st;
	std::string err;
	if (!MapTerrain::Generate(folder, st, err)) { check("terrain", false, err); printf("MAPOBJ all 0\n"); return; }
	const MapFolder::Result r = MapFolder::Compile(folder, true);
	if (!r.ok) { check("compiled", false, r.error); printf("MAPOBJ all 0\n"); return; }
	const oj rep = oj::parse(Text(folder / "build" / "report.json"));

	// 1. the bases: four civic centres, all on sites the server's rules accept, their buildings
	const oj bases = rep.value("bases", oj::object());
	int centres = 0, centresPassed = 0, asked = 0, placed = 0, peasants = 0;
	std::string bd;
	for (const oj& b : bases.value("players", oj::array())) {
		centres++;
		centresPassed += b["centre"].value("passed", false);
		asked += b.value("asked", 0);
		placed += b.value("placed", 0);
		peasants += b.value("peasants", 0);
		bd += "(" + F(b["centre"]["at"][0].get<double>()) + ", " + F(b["centre"]["at"][1].get<double>()) + ") moved " + F(b["centre"]["movedM"].get<double>()) + " m; ";
	}
	check("bases", centres == 4 && centresPassed == 4 && asked == 24 && placed == 24 && peasants == 16,
		std::to_string(centres) + " centres (" + std::to_string(centresPassed) + " on accepted sites), " + std::to_string(placed) + " of " + std::to_string(asked)
			+ " buildings, " + std::to_string(peasants) + " peasants: " + bd);
	// 2. the chosen starts: on land, away from the water, apart from the others
	const oj fair = rep.value("fairness", oj::object());
	double nearest = 1e9;
	for (const oj& b : fair.value("bases", oj::array()))
		if (b["nearestBaseM"].is_number()) nearest = std::min(nearest, b["nearestBaseM"].get<double>());
	const oj autoS = bases.value("autoStarts", oj::object());
	check("starts chosen", autoS.value("chosen", oj::array()).size() == 2 && nearest >= 400,
		autoS.value("chosen", oj::array()).dump() + ", " + std::to_string(autoS.value("candidates", 0)) + " candidates, the closest two bases " + F(nearest) + " m apart");
	// 3. every building passes the server's rules, no peasant in a building or the water, no tree
	// or deposit on a building
	// 2b. each base's Manor in its built ring (the original maps' starts; play test 10, "The first
	// manor should ALWAYS have stockades"): wall pieces and one gatehouse at every base; the
	// buildings below count the rings' pieces on top of the 28 the bases ask for
	int wallTotal = 0, ringed = 0;
	std::string ringsDetail;
	for (const oj& b : bases.value("players", oj::array())) {
		const oj w = b.value("walls", oj::object());
		const int pieces = w.value("pieces", 0), gates = w.value("gatehouses", 0);
		wallTotal += pieces + gates;
		ringed += pieces >= 8 && gates == 1;
		ringsDetail += (ringsDetail.empty() ? "" : ", ") + std::to_string(pieces) + "+" + std::to_string(gates);
	}
	check("bases in their stockades", ringed == 4, std::to_string(ringed) + " of 4 bases ringed (pieces + gatehouses: " + ringsDetail + ")");
	const int buildingsAll = 28 + wallTotal;
	const oj pl = rep.value("placement", oj::object());
	check("placement", pl.value("ok", false) && pl.value("buildings", 0) == buildingsAll && pl.value("passed", 0) == buildingsAll,
		std::to_string(pl.value("passed", 0)) + " of " + std::to_string(pl.value("buildings", 0)) + " buildings pass, " + std::to_string(pl.value("charactersBlocked", -1))
			+ " characters blocked, " + std::to_string(pl.value("containersOnBuildings", -1)) + " containers on buildings; " + pl.value("byBlueprint", oj::object()).dump());
	// 4. fair: the same gold and stone at every base (and the woodlot's trees)
	const oj ratios = fair.value("ratios", oj::object());
	const oj nb = rep.value("scatterNearBases", oj::object());
	auto even = [&](const char* k, int each) {
		const oj a = nb.value(k, oj::array());
		if (a.size() != 4) return false;
		for (const oj& v : a) if (v.get<int>() != each) return false;
		return true;
	};
	const double goldR = ratios.contains("Gold") ? ratios["Gold"].value("ratio", 0.0) : 0, stoneR = ratios.contains("Stone") ? ratios["Stone"].value("ratio", 0.0) : 0;
	check("fair resources", even("gold", 6) && even("stone", 6) && even("woodlot", 20) && goldR > 0.99 && stoneR > 0.99,
		"near the bases " + nb.dump() + "; within 200 m gold " + (ratios.contains("Gold") ? ratios["Gold"].dump() : "-") + ", stone "
			+ (ratios.contains("Stone") ? ratios["Stone"].dump() : "-") + ", wood " + (ratios.contains("Wood") ? ratios["Wood"].dump() : "-"));
	// 5. forests by habitat, none on water, none in a town (a city rectangle and two tiles round it)
	const oj sm = rep.value("scatterHabitat", oj::object()).value("forest", oj::object());
	const int forest = rep.value("scatter", oj::object()).value("forest", 0);
	Terrain t;
	t.readFromFile(MapFolder::TerrainFileOf(MapFolder::GamePathOf(folder)).c_str());
	const std::string level = Text(folder / "build" / "level.txt");
	struct Rect { int x0, z0, x1, z1; };
	std::vector<Rect> rects;
	{
		const std::regex re("RECTANGLE (-?\\d+) (-?\\d+) (-?\\d+) (-?\\d+)");
		for (auto it = std::sregex_iterator(level.begin(), level.end(), re); it != std::sregex_iterator(); ++it)
			rects.push_back({ std::stoi((*it)[1]), std::stoi((*it)[2]), std::stoi((*it)[3]), std::stoi((*it)[4]) });
	}
	int onWater = 0, inTown = 0, trees = 0;
	{
		const std::regex re("CONTAINER \\d+ \"([^\"]+)\" \\n\\t+POSITION ([-\\d.]+) [-\\d.]+ ([-\\d.]+)");
		for (auto it = std::sregex_iterator(level.begin(), level.end(), re); it != std::sregex_iterator(); ++it) {
			const float x = std::stof((*it)[2]), z = std::stof((*it)[3]);
			trees += (*it)[1].str().find("Tree") != std::string::npos;
			const TerrainTile* tile = t.getTile((int)(x / 5) + t.edge, (int)(z / 5) + t.edge);
			onWater += tile && tile->fullOfWater;
			const int tx = (int)(x / 5), tz = (int)(z / 5);
			for (const Rect& rc : rects)
				if (tx >= rc.x0 - 2 && tx <= rc.x1 + 2 && tz >= rc.z0 - 2 && tz <= rc.z1 + 2) { inTown++; break; }
		}
	}
	// the forest: within its budget, in several patches, not a line along the water (its share
	// within 25 m of water at most twice the land's), and away from the water at least half as often as the land is
	const double nearT = sm.value("treesWithin25mOfWater", 1.0), nearL = sm.value("landWithin25mOfWater", 0.0), far = sm.value("treesBeyond150mOfWater", 0.0), farL = sm.value("landBeyond150mOfWater", 1.0);
	check("forests by habitat", forest > 300 && forest <= sm.value("budget", 0) && sm.value("patches", 0) >= 4 && nearT <= 2 * nearL + 0.02 && far >= 0.5 * farL
			&& onWater == 0 && inTown == 0 && !rects.empty(),
		std::to_string(forest) + " forest trees (budget " + std::to_string(sm.value("budget", 0)) + "; " + std::to_string(trees) + " trees in all), cover asked "
			+ F(sm.value("coverAsked", 0.0)) + ", for the budget " + F(sm.value("coverForBudget", 0.0)) + ", made " + F(sm.value("coverMade", 0.0)) + ", "
			+ std::to_string(sm.value("patches", 0)) + " patches (largest " + F(sm.value("largestPatchHa", 0.0)) + " ha); within 25 m of water " + F(nearT) + " of the trees against "
			+ F(nearL) + " of the land, beyond 150 m " + F(far) + " against " + F(farL) + "; " + std::to_string(onWater) + " objects on water, " + std::to_string(inTown) + " in a town ("
			+ std::to_string(rects.size()) + " city rectangles)");
	// 5b. the scatter rules' areas (step 17.9): every object of the area rules inside its area
	{
		int groupsIn = 0, groupsOut = 0, densIn = 0, densOut = 0;
		const std::regex re("CONTAINER \\d+ \"([^\"]+)\" \\n\\t+POSITION ([-\\d.]+) [-\\d.]+ ([-\\d.]+)");
		for (auto it = std::sregex_iterator(level.begin(), level.end(), re); it != std::sregex_iterator(); ++it) {
			const float x = std::stof((*it)[2]), z = std::stof((*it)[3]);
			if ((*it)[1] == "Gold Deposit Big") (std::hypot(x - 850, z - 950) <= 100 + 0.01f ? groupsIn : groupsOut)++;
			if ((*it)[1] == "Stone1")
				(x >= 100 && x <= 600 && z >= 100 && z <= 600 && std::hypot(x - 300, z - 250) > 160 ? densIn : densOut)++;
		}
		const oj sc = rep.value("scatter", oj::object());
		int props = 0;
		for (size_t at = level.find("\t\tPROP "); at != std::string::npos; at = level.find("\t\tPROP ", at + 1)) props++;
		const bool propsEnd = level.find("END_PROP") != std::string::npos;
		check("scatter areas", groupsIn >= 4 && groupsOut == 0 && densIn > 0 && densOut == 0 && sc.value("area groups", 0) == groupsIn && sc.value("area density", 0) == densIn
				&& props == 3 && propsEnd && sc.value("ruins", 0) == 3,
			"groups in the circle " + std::to_string(groupsIn) + " (outside " + std::to_string(groupsOut) + "), density in the rectangle off the hill " + std::to_string(densIn)
				+ " (outside " + std::to_string(densOut) + "), " + std::to_string(props) + " ruined buildings as props");
	}
	// 6. describe_map: the same checks on the map as the server loads it
	{
		oj d;
		std::string derr;
		const bool ok = MapAuthoring::Describe(MapFolder::GamePathOf(folder), "", d, derr);
		const oj dp = ok ? d.value("placement", oj::object()) : oj::object();
		const oj df = ok ? d.value("fairness", oj::object()) : oj::object();
		check("describe_map", ok && dp.value("ok", false) && dp.value("buildings", 0) == buildingsAll && df.value("bases", oj::array()).size() == 4,
			ok ? std::to_string(dp.value("passed", 0)) + " of " + std::to_string(dp.value("buildings", 0)) + " pass on the loaded server; " + std::to_string(df.value("bases", oj::array()).size())
				+ " bases" : derr);
	}
	// 7. the same map twice: the same objects
	{
		const std::string before = level;
		const MapFolder::Result r2 = MapFolder::Compile(folder, true);
		const std::string after = Text(folder / "build" / "level.txt");
		check("deterministic", r2.ok && before == after, std::to_string(before.size()) + " and " + std::to_string(after.size()) + " bytes");
	}
	// 8. in the game: the Manors stand in their cities and a house fits beside each, as a peasant
	// would place it (the city's rectangles connect it); a minute played
	{
		Server server;
		server.loadSaveGame(MapFolder::GamePathOf(folder).c_str());
		const GameObjBlueprint* house = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, "City Houses");
		int manorsInCity = 0, houseFits = 0;
		std::vector<CommonGameObject*> manors;
		auto walk = [&](CommonGameObject* obj, auto& self) -> void {
			for (const auto& [type, children] : obj->children)
				for (CommonGameObject* child : children) {
					if (child->blueprint->name == "Manor") {
						manors.push_back(child);
						manorsInCity += child->getParent() && child->getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_CITY;
					}
					self(child, self);
				}
		};
		walk(server.getLevel(), walk);
		// the players numbered as the original maps', which the game set's scripts name
		// (FINDER_SPECIFIC_ID 1026, 1027, 1030 ...; the Flag Positioner's 1037)
		{
			auto bpOf = [&](uint32_t id) { const CommonGameObject* o = server.findObject(id); return o ? o->blueprint->name : std::string("none"); };
			const std::string n = bpOf(1026), p1 = bpOf(1027), p2 = bpOf(1030), p4 = bpOf(1036), b = bpOf(1037);
			const CommonGameObject* lvl = server.getLevel();
			// the eight players' ids hold a Human Player or nothing (no tree or deposit a script
			// naming 1039 ... 1048 would find on a map with fewer players)
			std::string others;
			for (uint32_t id = 1027; id <= 1048; id += 3)
				if (const std::string s = bpOf(id); s != "none" && s != "Human Player") others += " " + std::to_string(id) + " " + s;
			check("player ids as the originals'", n == "Neutral Player" && p1 == "Human Player" && p2 == "Human Player" && p4 == "Human Player" && b == "Baresark Player"
					&& lvl && lvl->id == 1050 && others.empty(),
				"1026 " + n + ", 1027 " + p1 + ", 1030 " + p2 + ", 1036 " + p4 + ", 1037 " + b + ", level " + std::to_string(lvl ? lvl->id : 0) + "; on the players' ids"
					+ (others.empty() ? std::string(" nothing else") : others));
		}
		for (CommonGameObject* mo : manors) {
			bool fits = false;
			for (int r = 3; r <= 9 && !fits; r++)
				for (int a = 0; a < 16 && !fits; a++) {
					const float x = mo->position.x + std::cos(a * 0.3927f) * r * 5, z = mo->position.z + std::sin(a * 0.3927f) * r * 5;
					const Vector3 p(x, server.terrain->getHeight(x, z), z);
					fits = house && StampdownPlan::getStampdownPlan(&server, mo->getPlayer(), house, p, Vector3(0, 0, 0)).status == StampdownPlan::Status::Valid;
				}
			houseFits += fits;
		}
		g_settings["simSeed"] = 7u;
		server.startLevel();
		server.timeManager.unpause();
		Step(server, 3000);
		int standing = 0;
		auto count = [&](CommonGameObject* obj, auto& self) -> void {
			for (const auto& [type, children] : obj->children)
				for (CommonGameObject* child : children) {
					if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && !child->dyncast<ServerGameObject>()->deleted) standing++;
					self(child, self);
				}
		};
		count(server.getLevel(), count);
		check("in the game", manors.size() == 4 && manorsInCity == 4 && houseFits == 4 && standing == buildingsAll,
			std::to_string(manors.size()) + " Manors, " + std::to_string(manorsInCity) + " in a city, a house fits by " + std::to_string(houseFits) + "; "
				+ std::to_string(standing) + " buildings standing after " + F(server.timeManager.currentTime) + " s");
		// the game set's scripts that name player 1026 run on a generated map: a cart beaten by
		// three spearmen of another player loses its rider, and a "Cart sans Rider" stands there for
		// player 1026 (Mechanics\Cart Death.cpp, as test CARTDRIVER on 4 Peaks)
		{
			const GameSet& gs = *server.gameSet;
			const GameObjBlueprint* cartBp = gs.findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, "Cart");
			const GameObjBlueprint* riderlessBp = gs.findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, "Cart sans Rider");
			const GameObjBlueprint* spear = gs.findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, "Spearman");
			const int attackCmd = gs.commands.names.getIndex("Attack");
			ServerGameObject* nameless = server.findObject(1026);
			ServerGameObject* owner = server.findObject(1027);
			ServerGameObject* foe = server.findObject(1030);
			// the cart where one of the owner's peasants stands (free, walkable ground)
			Vector3 at(-1, 0, 0);
			if (owner)
				for (const auto& [type, list] : owner->children)
					for (CommonGameObject* o : list)
						if (o->blueprint->name == "Peasant" && at.x < 0) at = o->position + Vector3(3.0f, 0, 0);
			bool riderless = false;
			std::string detail = "not set up";
			if (cartBp && riderlessBp && spear && attackCmd >= 0 && nameless && owner && foe && at.x >= 0) {
				at.y = server.terrain->getHeight(at.x, at.z);
				SrvGORef cart = server.spawnObject(cartBp, owner, at, Vector3(0, 0, 0));
				std::vector<SrvGORef> spearmen;
				for (int i = 0; i < 3; i++)
					spearmen.push_back(server.spawnObject(spear, foe, at + Vector3(3.0f + i, 0, 2.0f - i * 2.0f), Vector3(0, 0, 0)));
				for (SrvGORef& s : spearmen)
					if (s && cart)
						server.issueCommand(attackCmd, s->id, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, cart->id, Vector3());
				int steps = 0;
				for (; steps < 60 * 50 && !riderless; steps += 25) {
					Step(server, 25);
					if (auto it = nameless->children.find(GameObjBlueprintIndex(riderlessBp)); it != nameless->children.end())
						for (CommonGameObject* o : it->second)
							riderless |= (o->position - at).sqlen2xz() < 20.0f * 20.0f;
				}
				detail = std::string("a riderless cart for player 1026 ") + (riderless ? "after " + F(steps / 50.0) + " s" : "none in 60 s");
			}
			check("a riderless cart for 1026", riderless, detail);
		}
	}
	// 9. a building placed by hand where the rules refuse it (a house in the river): reported with
	// its place; the bases are laid out round it again
	{
		float wx = -1, wz = -1;
		for (int z = 100; z < 160 && wx < 0; z++)
			for (int x = 100; x < 160; x++)
				if (const TerrainTile* tile = t.getTile(x + t.edge, z + t.edge); tile && tile->fullOfWater) { wx = x * 5 + 2.5f, wz = z * 5 + 2.5f; break; }
		std::string lv = Text(folder / "build" / "level.txt");
		// the West player's block gets the house (hand-made: not in the authoring section)
		const size_t pp = lv.find("PLAYER 1027 ");
		const size_t endp = pp == std::string::npos ? pp : lv.find("\tEND_PLAYER", pp);
		bool reported = false;
		std::string detail = "no water tile found";
		if (wx >= 0 && endp != std::string::npos) {
			const std::string house = "\t\tBUILDING 900000 \"City Houses\" \n\t\t\tPOSITION " + F(wx) + " 30.00 " + F(wz) + " \n\t\t\tORIENTATION 0.00 0.00 0.00 \n\t\tEND_BUILDING \n\n";
			lv.insert(endp, house);
			std::ofstream(folder / "level.txt", std::ios::binary) << lv;
			const MapFolder::Result r3 = MapFolder::Compile(folder, true);
			const oj rep3 = oj::parse(Text(folder / "build" / "report.json"));
			const oj p3 = rep3.value("placement", oj::object());
			std::string status;
			for (const oj& f : p3.value("failed", oj::array()))
				if (f.value("id", 0) == 900000) { reported = true; status = f.value("status", "") + " at " + f["at"].dump(); }
			bool warned = false;
			for (const oj& wn : rep3.value("warnings", oj::array()))
				warned |= wn.get<std::string>().find("900000") != std::string::npos;
			detail = "a house in the river at (" + F(wx) + ", " + F(wz) + "): " + (reported ? status : "not reported") + (warned ? ", in the warnings" : "") + "; "
				+ std::to_string(p3.value("failedCount", -1)) + " failed of " + std::to_string(p3.value("buildings", 0));
			reported = reported && warned && r3.ok && p3.value("failedCount", -1) == 1 && p3.value("buildings", 0) == buildingsAll + 1;
			fs::remove(folder / "level.txt", ec);
			MapFolder::Compile(folder, true);
		}
		check("hand building reported", reported, detail);
	}
	printf("MAPOBJ all %d\n", (int)all);
	fflush(stdout);
}
