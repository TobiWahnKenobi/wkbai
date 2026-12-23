// wkbai - headless test of the tool fixes step 17.9 needed (a whole map from a reference by the
// authoring tools alone, map-authoring.md section 19): a basin lake with a river flowing out of it
// (the lake keeps its rim and the river's water spills over it and falls; before, the lake drained
// down the river's channel and the river's water stood at the lake's level all the way), a stream
// flowing into it (its channel left open: no bar at its mouth), a coast with cliffs that stand
// after the erosion (cliffHeight), a coast drawn as a bending line with the sea on its left (seaHand:
// right round its bend, nothing cut beyond its end), and a ground rule kept to an area. The scatter rules' areas and
// props are checked in test "Map objects" (MapObjectsTest.cpp).
// Test "Map tools for 17.9" in test.cpp.
// Licensed under the GNU General Public License 3

#include "MapTerrain.h"
#include "MapFolder.h"
#include "terrain.h"
#include "file.h"
#include "settings.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <set>
#include <string>
#include <vector>

namespace {
	using oj = nlohmann::ordered_json;
	using json = nlohmann::json;
	namespace fs = std::filesystem;
	std::string ReadText(const fs::path& p)
	{
		std::ifstream f(p, std::ios::binary);
		return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
	}
	std::string Fmt(double v)
	{
		char b[32];
		snprintf(b, sizeof(b), "%.2f", v);
		return b;
	}
}

void Test_MapReference()
{
	LoadBCP("data.bcp");
	bool all = true;
	auto check = [&](const char* what, bool ok, const std::string& detail) {
		printf("MAPREF %s %d %s\n", what, (int)ok, detail.c_str());
		fflush(stdout);
		all = all && ok;
	};
	const fs::path folder = g_userPath / "saved" / "Maps" / "2 Player Map Reference Test.wkbai";
	std::error_code ec;
	fs::remove_all(folder, ec);
	fs::create_directories(folder, ec);
	// the texture database with the materials' data file (Maps\Materials\All_Textures.json), as new_map makes it
	const std::string db = "Maps\\Map_Textures\\All_Textures.dat", sky = "Maps\\Sky Textures\\Bright Cloudy Blue Sky\\";
	const int playable = 256, edge = 30, w = playable + 2 * edge;
	oj mj;
	mj["format"] = "wkbai map";
	mj["version"] = 1;
	mj["name"] = "Map Reference Test";
	mj["size"] = { { "tiles", { w, w } }, { "edge", edge } };
	mj["heights"] = { { "scale", 1.0 } };
	mj["textures"] = { { "database", db }, { "translation", "" } };
	mj["sky"] = sky;
	mj["seed"] = 1709;
	mj["players"] = oj::array({ { { "name", "South" }, { "colour", 1 }, { "start", { 1000, 250 } }, { "base", "Manor" }, { "peasants", 2 } } });
	mj["terrain"] = { { "base", 30 }, { "seaLevel", 15 }, { "noise", { { "amplitude", 4 }, { "scale", 300 } } } };
	mj["features"] = oj::array({
		// a west coast with cliffs standing 25 m over the sea
		// (with a cove, a beach between the cliffs, and sea stacks off them: the user's review, 2026-11-28)
		{ { "kind", "coast" }, { "id", "west" }, { "side", "west" }, { "sea", 200 }, { "seaDepth", 12 }, { "shelf", 20 }, { "beach", 0 }, { "cliffs", 1.0 },
			{ "cliffHeight", 25 }, { "cliffVary", 0 }, { "irregularity", 0.3 }, { "detail", 0.6 },
			{ "coves", oj::array({ { { "at", { 230, 560 } }, { "radius", 80 }, { "depth", 70 } } }) },
			{ "stacks", { { "count", 4 }, { "radius", { 12, 15 } }, { "offshore", { 25, 60 } }, { "height", { 15, 20 } } } } },
		// a north coast drawn as a bending line, the sea on its left (seaHand), ending inside the map
		{ { "kind", "coast" }, { "id", "north" }, { "line", { { 300, 1150 }, { 600, 1240 }, { 800, 1190 }, { 1000, 1260 }, { 1150, 1215 } } }, { "seaHand", "left" },
			{ "seaDepth", 8 }, { "shelf", 60 }, { "beach", 40 }, { "cliffs", 0 }, { "irregularity", 0 } },
		// a basin lake, a river flowing out of it to the north, a stream flowing into it from the south-east
		{ { "kind", "basin" }, { "id", "lake" }, { "at", { 800, 700 } }, { "radius", 120 }, { "depth", 8 }, { "water", 28 } },
		{ { "kind", "river" }, { "id", "out" }, { "line", { { 800, 805 }, { 820, 1000 }, { 800, 1270 } } }, { "width", 10 }, { "depth", 2 }, { "meander", 0.3 },
			{ "water", true }, { "trough", false } },
		{ { "kind", "hill" }, { "id", "hill" }, { "at", { 1100, 260 } }, { "radius", 160 }, { "height", 80 } },
		{ { "kind", "river" }, { "id", "in" }, { "line", { { 1080, 330 }, { 960, 500 }, { 860, 625 } } }, { "width", 5 }, { "depth", 1 }, { "meander", 0.4 },
			{ "water", true }, { "trough", false }, { "headwaters", { { "count", 2 }, { "lengthM", 120 } } } },
		// a winding river with sand banks, into the drawn coast's sea
		{ { "kind", "river" }, { "id", "bend" }, { "line", { { 1180, 560 }, { 1110, 700 }, { 1200, 840 }, { 1110, 980 }, { 1190, 1120 }, { 1160, 1290 } } },
			{ "width", 14 }, { "depth", 1.5 }, { "meander", 0.6 }, { "water", true }, { "trough", false }, { "bars", 1.0 } },
		// a stream that stops on dry land (the water check's mouth)
		{ { "kind", "river" }, { "id", "short" }, { "line", { { 560, 260 }, { 560, 420 } } }, { "width", 4 }, { "depth", 0.8 }, { "meander", 0 },
			{ "water", true }, { "trough", false } },
		// a stream drawn along a hill's flank, keeping to the low ground beside it (followLand)
		{ { "kind", "hill" }, { "id", "flank hill" }, { "at", { 540, 800 } }, { "radius", 120 }, { "height", 60 } },
		{ { "kind", "river" }, { "id", "side" }, { "line", { { 440, 660 }, { 620, 700 }, { 660, 860 }, { 580, 980 } } }, { "width", 6 }, { "depth", 1 },
			{ "meander", 0.8 }, { "water", true }, { "trough", false }, { "followLand", 40 } } });
	// a fallen city's broken walls, laid along a square ring with towers at its corners
	mj["scatter"] = oj::array({ { { "id", "walls" }, { "class", "prop" }, { "objects", { "Ruined Unaligned Wall" } }, { "corners", { "Ruined Unaligned Tower" } },
		{ "along", { { "line", { { 760, 1000 }, { 900, 1000 }, { 900, 1140 }, { 760, 1140 } } }, { "closed", true } } }, { "spacing", 10 }, { "gaps", 0 },
		{ "areaJitter", 0 } } });
	// a ground rule kept to a rectangle (no other condition): its hits are that rectangle's vertices
	mj["ground"] = { { "preset", "temperate" }, { "rules", oj::array({
		{ { "material", "farmland" }, { "area", { { "rect", { 900, 900, 1200, 1200 } } } }, { "areaJitter", 0 } } }) } };
	std::vector<uint16_t> flat((size_t)(w + 1) * (w + 1), 30 * 256);
	MapFolder::WritePng16(folder / "heights.png", w + 1, w + 1, flat);
	std::ofstream(folder / "map.json", std::ios::binary) << mj.dump(1) << "\n";
	MapTerrain::json stats;
	std::string err;
	if (!MapTerrain::Generate(folder, stats, err)) { check("terrain", false, err); printf("MAPREF all 0\n"); return; }
	const json st = json::parse(stats.dump());
	const MapFolder::Result r = MapFolder::Compile(folder, true);
	if (!r.ok) { check("compiled", false, r.error); printf("MAPREF all 0\n"); return; }
	const json rep = json::parse(ReadText(folder / "build" / "report.json"));
	const json water = rep.value("water", json::object());
	auto feature = [&](const char* id) {
		for (const json& f : st.value("features", json::array()))
			if (f.value("id", "") == id) return f;
		return json::object();
	};
	auto waterway = [&](const char* by) {
		for (const json& ww : water.value("waterways", json::array()))
			if (ww.value("by", "") == by) return ww;
		return json::object();
	};
	// 1. the lake holds (no leak), its outlet's rim kept
	{
		const json s = water.value("summary", json::object());
		int lakeTiles = 0;
		for (const json& l : water.value("lakes", json::array()))
			if (l.value("kind", "") == "lake") lakeTiles = std::max(lakeTiles, l.value("tiles", 0));
		check("the lake holds", s.value("leakingLakes", 1) == 0 && lakeTiles > 500 && st.value("terrain", json::object()).is_object(),
			std::to_string(lakeTiles) + " lake tiles, " + std::to_string(s.value("leakingLakes", -1)) + " leaking");
	}
	// 2. the river out of it falls from the lake's level (before: at the lake's level all the way)
	{
		const json f = feature("out"), ww = waterway("terrain:out");
		const float from = f.value("waterFromM", 0.0f), to = f.value("waterToM", 0.0f);
		check("the river out falls", from >= 27.9f && from <= 28.2f && to < from - 2.0f && ww.value("wetShare", 0.0) >= 0.9 && !ww.contains("rises"),
			"water from " + Fmt(from) + " to " + Fmt(to) + " m, wet " + Fmt(ww.value("wetShare", 0.0)));
	}
	// 3. the stream into it: no bar at its mouth (its water never rises)
	{
		const json ww = waterway("terrain:in");
		check("the stream in open", !ww.empty() && !ww.contains("rises") && ww.value("wetShare", 0.0) >= 0.9,
			"wet " + Fmt(ww.value("wetShare", 0.0)) + (ww.contains("rises") ? ", rises " + ww["rises"].dump() : ""));
	}
	// 4. the coast's cliffs stand after the erosion: in most rows a drop of 15 m or more over 10 m
	// (two tiles) near the coast. (Over one tile before: the cliffs' edges are a ramp of 8 m now, so a
	// cliff at any angle is drawn as one straight face, the user's play test 7)
	{
		int pw = 0, ph = 0;
		std::vector<uint16_t> hp;
		MapFolder::ReadPng16(folder / "heights.png", pw, ph, hp);
		const float hs = st.value("heightScale", 1.0f);
		int rows = 0, cliffRows = 0;
		float sum = 0;
		for (int z = edge + 20; z < edge + playable - 20; z += 8) {
			float drop = 0;
			for (int x = edge + 20; x < edge + 70 && x + 2 < pw; x++) {
				const float a = hp[(size_t)(ph - 1 - z) * pw + x] / 256.0f * hs, b = hp[(size_t)(ph - 1 - z) * pw + x + 2] / 256.0f * hs;
				drop = std::max(drop, b - a);
			}
			rows++;
			cliffRows += drop >= 15;
			sum += drop;
		}
		check("coast cliffs", rows && cliffRows >= rows * 0.7 && st.value("coastCliffVertices", 0) > 0,
			std::to_string(cliffRows) + " of " + std::to_string(rows) + " rows with a drop of 15 m or more (mean " + Fmt(rows ? sum / rows : 0) + " m), "
				+ std::to_string(st.value("coastCliffVertices", 0)) + " vertices cut after the erosion");
	}
	// 4b. the drawn coast: sea on its left all along (also just outside its bend at (800, 1190)),
	// land on its right, and no beach cut along its straight extension beyond its end
	{
		int pw = 0, ph = 0;
		std::vector<uint16_t> hp;
		MapFolder::ReadPng16(folder / "heights.png", pw, ph, hp);
		const float hs = st.value("heightScale", 1.0f), sea = 15 + st.value("raisedByM", 0.0f);
		auto hAt = [&](float x, float z) {
			const int vx = std::clamp((int)std::lround(x / 5) + edge, 0, pw - 1), vz = std::clamp((int)std::lround(z / 5) + edge, 0, ph - 1);
			return hp[(size_t)(ph - 1 - vz) * pw + vx] / 256.0f * hs;
		};
		const float seaA = hAt(700, 1255), seaBend = hAt(800, 1225), land = hAt(700, 1080), beyond = hAt(1240, 1188);
		check("drawn coast", seaA < sea && seaBend < sea && land > sea + 8 && beyond > sea + 8,
			"sea north of it " + Fmt(seaA) + " and outside the bend " + Fmt(seaBend) + " m, land south " + Fmt(land) + " m, beyond its end " + Fmt(beyond) + " m (sea " + Fmt(sea) + ")");
	}
	// 5. the ground rule kept to its rectangle: 61 x 61 vertices
	{
		int hits = -1;
		std::string first;
		for (const json& h : rep.value("materials", json::object()).value("ruleHits", json::array())) {
			if (h.value("material", "") == "farmland") hits = h.value("vertices", 0);
			if (h.value("rule", -1) == 0) first = h.value("material", "");
		}
		check("ground area", hits > 3000 && hits <= 61 * 61, std::to_string(hits) + " vertices of farmland (the rectangle has " + std::to_string(61 * 61) + ")");
		// (the preset's river bed before the map's own rules: a river through the rectangle keeps its bed)
		check("river bed first", first == "river bed", "the first rule paints " + first);
	}
	// 6-10: the user's review of 3 Player Fallen City (2026-11-28): a cove, sea stacks, sand bars,
	// streams gathering from springs, and streams that really reach their water
	{
		int pw = 0, ph = 0;
		std::vector<uint16_t> hp;
		MapFolder::ReadPng16(folder / "heights.png", pw, ph, hp);
		const float hs = st.value("heightScale", 1.0f), sea = 15 + st.value("raisedByM", 0.0f);
		auto hAt = [&](float x, float z) {
			const int vx = std::clamp((int)std::lround(x / 5) + edge, 0, pw - 1), vz = std::clamp((int)std::lround(z / 5) + edge, 0, ph - 1);
			return hp[(size_t)(ph - 1 - vz) * pw + vx] / 256.0f * hs;
		};
		// 6. the cove: sea where the cliffed shore stood, cliffs on both sides, the land behind its
		// beach low (no cliff wall behind it)
		const float inCove = hAt(215, 560), sideN = hAt(250, 700), sideS = hAt(250, 420), behind = hAt(330, 560);
		check("cove", inCove < sea && sideN > sea + 15 && sideS > sea + 15 && behind < sea + 12,
			"in it " + Fmt(inCove) + " m, its sides " + Fmt(sideS) + " and " + Fmt(sideN) + " m, behind its beach " + Fmt(behind) + " m (sea " + Fmt(sea) + ")");
		// 7. the stacks: standing out of open water
		int stacks = 0, standing = 0;
		for (const json& s : feature("west").value("stacks", json::array())) {
			stacks++;
			const float x = s["at"][0].get<float>(), z = s["at"][1].get<float>(), r = s.value("radiusM", 10.0f);
			bool open = true;
			for (int a = 0; a < 8; a++) open = open && hAt(x + std::cos(a * 0.785f) * (r + 15), z + std::sin(a * 0.785f) * (r + 15)) < sea;
			standing += hAt(x, z) > sea + 8 && open;
		}
		check("sea stacks", stacks >= 3 && standing == stacks && st.value("coastStacks", 0) == stacks,
			std::to_string(standing) + " of " + std::to_string(stacks) + " stacks stand 8 m and more over the sea in open water");
		// 8. sand bars in the winding river, its water still never rising
		const json bars = feature("bend").value("sandBars", json::object()), bend = waterway("terrain:bend");
		const int nb = bars.value("point", 0) + bars.value("midStream", 0);
		check("sand bars", nb >= 2 && !bend.empty() && !bend.contains("rises") && bend.value("wetShare", 0.0) >= 0.9,
			std::to_string(nb) + " bars (" + bars.dump() + "), wet " + Fmt(bend.value("wetShare", 0.0)) + (bend.contains("rises") ? ", rises " + bend["rises"].dump() : ""));
		// 9. the stream into the lake gathers from springs: two rills above its source, wet, never
		// rising, each running into it
		int rills = 0, good = 0;
		for (const char* id : { "terrain:in-spring-1", "terrain:in-spring-2" }) {
			const json ww = waterway(id);
			if (ww.empty()) continue;
			rills++;
			good += !ww.contains("rises") && !ww.contains("mouthOnLand") && ww.value("wetShare", 0.0) >= 0.8;
		}
		// (and no two on top of each other: two rills climbing the steepest way had met on one line, two
		// waterways on one course; their tops 30 m apart at least)
		float topsApart = 1e9f;
		{
			std::ifstream wf(folder / "water.json", std::ios::binary);
			const json wj = json::parse(wf, nullptr, false);
			std::vector<std::pair<float, float>> tops;
			for (const json& ww : wj.value("waterways", json::array()))
				if (ww.value("by", "").rfind("terrain:in-spring-", 0) == 0 && !ww["points"].empty())
					tops.push_back({ ww["points"][0][0].get<float>(), ww["points"][0][1].get<float>() });
			for (size_t a = 0; a < tops.size(); a++)
				for (size_t b = a + 1; b < tops.size(); b++)
					topsApart = std::min(topsApart, std::hypot(tops[a].first - tops[b].first, tops[a].second - tops[b].second));
		}
		check("headwaters", rills >= 1 && good == rills && topsApart >= 30, std::to_string(good) + " of " + std::to_string(rills)
			+ " spring rills wet, falling and joining the stream" + (rills > 1 ? ", their tops " + Fmt(topsApart) + " m apart" : std::string()));
		// 10. the mouths: the stream into the lake reaches it; the one stopping on dry land is reported
		const json in = waterway("terrain:in"), shortW = waterway("terrain:short");
		check("mouths", !in.empty() && !in.contains("mouthOnLand") && shortW.contains("mouthOnLand") && !waterway("terrain:bend").contains("mouthOnLand"),
			std::string("into the lake ") + (in.contains("mouthOnLand") ? "short" : "joined") + ", the short stream " + (shortW.contains("mouthOnLand") ? "reported" : "NOT reported"));
	}
	// 11-13: the user's first play test (2026-11-28): no teeth on the cliffs' tops, a stream keeping to
	// its valley (followLand), a city's walls laid along a ring
	{
		int pw = 0, ph = 0;
		std::vector<uint16_t> hp;
		MapFolder::ReadPng16(folder / "heights.png", pw, ph, hp);
		const float hs = st.value("heightScale", 1.0f), sea = 15 + st.value("raisedByM", 0.0f);
		auto vAt = [&](int vx, int vz) { return hp[(size_t)(ph - 1 - std::clamp(vz, 0, ph - 1)) * pw + std::clamp(vx, 0, pw - 1)] / 256.0f * hs; };
		auto hAt = [&](float x, float z) { return vAt((int)std::lround(x / 5) + edge, (int)std::lround(z / 5) + edge); };
		// 11. a tooth: a land vertex by the cliffed west coast with five of its eight neighbours 6 m and
		// more below it (sea stacks aside)
		std::vector<std::pair<float, float>> stacks;
		for (const json& s : feature("west").value("stacks", json::array())) stacks.push_back({ s["at"][0].get<float>(), s["at"][1].get<float>() });
		int teeth = 0;
		for (int vz = edge + 2; vz < edge + playable - 2; vz++)
			for (int vx = edge + 2; vx < edge + 90; vx++) {
				const float x = (vx - edge) * 5.0f, z = (vz - edge) * 5.0f, h = vAt(vx, vz);
				if (h < sea + 5) continue;
				bool nearStack = false;
				for (auto [sx, sz] : stacks) nearStack = nearStack || std::hypot(x - sx, z - sz) < 30;
				if (nearStack) continue;
				int lower = 0;
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++)
						if ((dx || dz) && vAt(vx + dx, vz + dz) < h - 6) lower++;
				teeth += lower >= 5;
			}
		check("cliff teeth", teeth == 0, std::to_string(teeth) + " teeth on the cliffs' tops (" + std::to_string(st.value("coastCliffTeeth", 0)) + " taken down)");
		// 12. the stream along the hill's flank: its two banks (6 m out) differ by little
		json mapNow;
		{
			std::ifstream f(folder / "map.json", std::ios::binary);
			mapNow = json::parse(f, nullptr, false);
		}
		int n = 0;
		float sum = 0, worst = 0;
		for (const json& rv : mapNow.value("terrain", json::object()).value("generated", json::object()).value("rivers", json::array())) {
			if (rv.value("id", "") != "side") continue;
			const json& c = rv["course"];
			for (size_t i = 2; i + 2 < c.size(); i++) {
				const float dx = c[i + 1][0].get<float>() - c[i - 1][0].get<float>(), dz = c[i + 1][1].get<float>() - c[i - 1][1].get<float>(), L = std::max(std::hypot(dx, dz), 0.01f);
				const float nx = -dz / L, nz = dx / L, x = c[i][0].get<float>(), z = c[i][1].get<float>();
				const float d = std::abs(hAt(x + nx * 8, z + nz * 8) - hAt(x - nx * 8, z - nz * 8));
				sum += d;
				worst = std::max(worst, d);
				n++;
			}
		}
		check("follows the land", n > 20 && sum / n < 2.0f, std::to_string(n) + " points, the banks " + Fmt(n ? sum / n : 0) + " m apart on the mean, " + Fmt(worst) + " m at most");
		// 13. the walls: pieces along each side, turned to it (one turn per side), towers at the corners
		const std::string level = ReadText(folder / "build" / "level.txt");
		int walls = 0, towers = 0;
		std::set<long> turns;
		for (size_t at = level.find("\"Ruined Unaligned "); at != std::string::npos; at = level.find("\"Ruined Unaligned ", at + 1)) {
			// (an object's line, "PROP <id> "<name>"", not the declarations' "PROP "<name>" <count> <ids>")
			if (at < 2 || !std::isdigit((unsigned char)level[at - 2])) continue;
			static const std::string W = "\"Ruined Unaligned Wall\"", T = "\"Ruined Unaligned Tower\"";
			const bool wall = level.compare(at, W.size(), W) == 0, tower = level.compare(at, T.size(), T) == 0;
			walls += wall;
			towers += tower;
			const size_t o = level.find("ORIENTATION", at);
			if (wall && o != std::string::npos) turns.insert(std::lround(std::atof(level.c_str() + level.find(' ', o + 12) + 1) * 100));
		}
		check("walls along", walls >= 40 && towers == 4 && turns.size() <= 4,
			std::to_string(walls) + " wall pieces in " + std::to_string(turns.size()) + " turns, " + std::to_string(towers) + " towers");
	}
	printf("MAPREF all %d\n", (int)all);
}
