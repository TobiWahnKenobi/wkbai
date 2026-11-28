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
#include <fstream>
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
		{ { "kind", "coast" }, { "id", "west" }, { "side", "west" }, { "sea", 200 }, { "seaDepth", 12 }, { "shelf", 20 }, { "beach", 0 }, { "cliffs", 1.0 },
			{ "cliffHeight", 25 }, { "cliffVary", 0 }, { "irregularity", 0.3 } },
		// a north coast drawn as a bending line, the sea on its left (seaHand), ending inside the map
		{ { "kind", "coast" }, { "id", "north" }, { "line", { { 300, 1150 }, { 600, 1240 }, { 800, 1190 }, { 1000, 1260 }, { 1150, 1215 } } }, { "seaHand", "left" },
			{ "seaDepth", 8 }, { "shelf", 60 }, { "beach", 40 }, { "cliffs", 0 }, { "irregularity", 0 } },
		// a basin lake, a river flowing out of it to the north, a stream flowing into it from the south-east
		{ { "kind", "basin" }, { "id", "lake" }, { "at", { 800, 700 } }, { "radius", 120 }, { "depth", 8 }, { "water", 28 } },
		{ { "kind", "river" }, { "id", "out" }, { "line", { { 800, 805 }, { 820, 1000 }, { 800, 1270 } } }, { "width", 10 }, { "depth", 2 }, { "meander", 0.3 },
			{ "water", true }, { "trough", false } },
		{ { "kind", "hill" }, { "id", "hill" }, { "at", { 1100, 260 } }, { "radius", 160 }, { "height", 80 } },
		{ { "kind", "river" }, { "id", "in" }, { "line", { { 1080, 330 }, { 960, 500 }, { 860, 625 } } }, { "width", 5 }, { "depth", 1 }, { "meander", 0.4 },
			{ "water", true }, { "trough", false } } });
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
	// 4. the coast's cliffs stand after the erosion: in most rows a drop of 15 m or more between
	// two vertices near the coast
	{
		int pw = 0, ph = 0;
		std::vector<uint16_t> hp;
		MapFolder::ReadPng16(folder / "heights.png", pw, ph, hp);
		const float hs = st.value("heightScale", 1.0f);
		int rows = 0, cliffRows = 0;
		float sum = 0;
		for (int z = edge + 20; z < edge + playable - 20; z += 8) {
			float drop = 0;
			for (int x = edge + 20; x < edge + 70 && x + 1 < pw; x++) {
				const float a = hp[(size_t)(ph - 1 - z) * pw + x] / 256.0f * hs, b = hp[(size_t)(ph - 1 - z) * pw + x + 1] / 256.0f * hs;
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
		for (const json& h : rep.value("materials", json::object()).value("ruleHits", json::array()))
			if (h.value("rule", -1) == 0) hits = h.value("vertices", 0);
		check("ground area", hits > 3000 && hits <= 61 * 61, std::to_string(hits) + " vertices of farmland (the rectangle has " + std::to_string(61 * 61) + ")");
	}
	printf("MAPREF all %d\n", (int)all);
}
