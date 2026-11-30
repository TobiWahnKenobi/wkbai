// wkbai - the diagonal cliffs' headless test (Terrain::adaptiveDiagonals): a map folder with a
// diamond-shaped plateau, its cliffs running along both of the grid's diagonals, loaded as wkbai's
// own map ("auto"), with the original's cuts ("fixed") and as an imported original ("source").
// Per cliff, how far the line at half the cliff's height wanders from a straight line, on the
// drawn surface (the tiles' triangles) and the tessellated one (getSmoothHeight); the game's own
// heights (getHeight) the drawn triangles' on wkbai's map, the old ones elsewhere; a cliff top's
// cut corners walkable (Terrain::tileRise) and the cliffs still barriers; the cliff tiles' flat
// halves with the level ground's picture (FindTileDonors); originals untouched. Test "Diagonal cliffs".
// Licensed under the GNU General Public License 3

#include "terrain.h"
#include "MapFolder.h"
#include "file.h"
#include "gfx/EnhancedTerrainData.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

void Test_DiagonalCliffs()
{
	LoadBCP("data.bcp");
	using oj = nlohmann::ordered_json;
	bool all = true;
	auto check = [&](const std::string& what, bool ok, const std::string& detail) {
		printf("DIAGCLIFF %s %d %s\n", what.c_str(), (int)ok, detail.c_str());
		fflush(stdout);
		all = all && ok;
	};
	Terrain ref;
	ref.readBCM("Maps\\128_4Peaks\\128_4Peaks.bcm");
	std::string db, sky;
	for (wchar_t c : ref.texDbPath) if (c) db += (char)c;
	for (wchar_t c : ref.skyTextureDirectory) if (c) sky += (char)c;
	// 128 playable tiles, a 16-tile edge; at 30 m, the land at 10 m: the diamond |x - 160| + |z - 160|
	// <= 100 m (cliffs along both diagonals) and, east of x = 340, the land north of the 2:1 line
	// z = 300 + (x - 340) / 2 (a cliff at 26.6 degrees to the grid)
	const int playable = 128, edge = 16, W = playable + 2 * edge;
	const float cx = 160, cz = 160, R = 100, top = 30, low = 10;
	auto make = [&](const std::string& name, const char* split, bool imported) {
		const std::filesystem::path folder = g_userPath / "saved" / "Maps" / PathFromUtf8(name + ".wkbai");
		std::error_code ec;
		std::filesystem::remove_all(folder, ec);
		std::filesystem::create_directories(folder, ec);
		std::vector<uint16_t> px((size_t)(W + 1) * (W + 1));
		for (int r = 0; r <= W; r++)
			for (int x = 0; x <= W; x++) {
				const float pxm = (x - edge) * 5.0f, pzm = (W - r - edge) * 5.0f;
				const bool high = std::abs(pxm - cx) + std::abs(pzm - cz) <= R + 0.01f || (pxm >= 340 && pzm >= 300 + (pxm - 340) * 0.5f - 0.01f);
				float h = high ? top : low;
				// and, as a generator should make one: an anti-aliased 2:1 cliff, its height
				// ramping over 8 m by the distance to the line z = 60 + (x - 340) / 2 (up to z = 250)
				if (pxm >= 340 && pzm < 250) {
					const float d = (pzm - (60 + (pxm - 340) * 0.5f)) / std::sqrt(1.25f);
					h = low + (top - low) * std::clamp(0.5f + d / 8.0f, 0.0f, 1.0f);
				}
				px[(size_t)r * (W + 1) + x] = (uint16_t)std::lround(h * 256);
			}
		MapFolder::WritePng16(folder / "heights.png", W + 1, W + 1, px);
		oj mj;
		mj["format"] = "wkbai map";
		mj["version"] = 1;
		mj["name"] = name;
		mj["size"] = { { "tiles", { W, W } }, { "edge", edge } };
		mj["heights"] = { { "scale", 1.0 } };
		if (split)
			mj["heights"]["split"] = split;
		mj["textures"] = { { "database", db }, { "translation", "Maps\\Map_Textures\\128_4Peaks.lttt" } };
		mj["sky"] = sky;
		mj["seed"] = 3;
		mj["ground"] = { { "fill", "GRASS1" } };
		mj["players"] = oj::array();
		if (imported)
			mj["source"] = { { "level", "made by the test" } };
		std::ofstream(folder / "map.json", std::ios::binary) << mj.dump(1) << "\n";
		return "Maps\\" + name + ".wkbai";
	};
	const std::string autoMap = make("Diagonal Cliffs", nullptr, false);
	const std::string fixedMap = make("Diagonal Cliffs Fixed", "fixed", false);
	const std::string importedMap = make("Diagonal Cliffs Imported", nullptr, true);
	Terrain ta, tf, ti, to;
	ta.readFromFile(autoMap.c_str());
	tf.readFromFile(fixedMap.c_str());
	ti.readFromFile(importedMap.c_str());
	to.readFromFile("Maps\\128_4Peaks\\128_4Peaks.bcm");
	check("switch", ta.adaptiveDiagonals && !tf.adaptiveDiagonals && !ti.adaptiveDiagonals && !to.adaptiveDiagonals,
		std::string("own map ") + (ta.adaptiveDiagonals ? "on" : "off") + ", fixed " + (tf.adaptiveDiagonals ? "on" : "off") + ", imported "
		+ (ti.adaptiveDiagonals ? "on" : "off") + ", 4 Peaks " + (to.adaptiveDiagonals ? "on" : "off"));

	// the drawn triangles' height at a point (playable metres), the tile cut as the renderer cuts it
	auto drawn = [](const Terrain& t, float x, float z) {
		const float gx = t.edge + x / 5.0f, gz = t.edge + z / 5.0f;
		const int tx = std::clamp((int)gx, 0, (int)t.width - 1), tz = std::clamp((int)gz, 0, (int)t.height - 1);
		const float u = gx - tx, v = gz - tz;
		const float a = t.getVertex(tx, tz), b = t.getVertex(tx + 1, tz), c = t.getVertex(tx + 1, tz + 1), d = t.getVertex(tx, tz + 1);
		if (t.tileCut02(tx, tz))
			return u >= v ? a + (b - a) * u + (c - b) * v : a + (d - a) * v + (c - d) * u;
		return u + v <= 1 ? a + (b - a) * u + (d - a) * v : c + (d - c) * (1 - u) + (b - c) * (1 - v);
	};
	// along a cliff (a point of it, its outward normal, half its length used): per point every
	// 0.5 m, how far out the surface crosses the middle height; the wander is that distance's range
	auto wanderAlong = [&](const Terrain& t, bool smooth, float ex, float ez, float nx, float nz, float half) {
		const float l = std::sqrt(nx * nx + nz * nz);
		nx /= l; nz /= l;
		const float tx = -nz, tz = nx;
		float lo = 1e9f, hi = -1e9f;
		for (float s = -half; s <= half; s += 0.5f) {
			float cross = 0;
			for (float o = -10; o <= 14; o += 0.05f) {
				const float x = ex + tx * s + nx * o, z = ez + tz * s + nz * o;
				const float h = smooth ? t.getSmoothHeight(x, z) : drawn(t, x, z);
				if (h < (top + low) / 2) { cross = o; break; }
			}
			lo = std::min(lo, cross);
			hi = std::max(hi, cross);
		}
		return hi - lo;
	};
	// the diamond's four cliffs (45 degrees), the worst
	auto wander = [&](const Terrain& t, bool smooth) {
		float worst = 0;
		const float dirs[4][2] = { { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 } };
		for (const auto& n : dirs) {
			const float nx = n[0] / std::sqrt(2.0f), nz = n[1] / std::sqrt(2.0f);
			worst = std::max(worst, wanderAlong(t, smooth, cx + nx * R / std::sqrt(2.0f), cz + nz * R / std::sqrt(2.0f), nx, nz, 35));
		}
		return worst;
	};
	// the 2:1 cliff's middle, seen from its low side (south)
	auto wander21 = [&](const Terrain& t, bool smooth) { return wanderAlong(t, smooth, 480, 370, 0.5f, -1, 70); };
	const float aDrawn = wander(ta, false), fDrawn = wander(tf, false), aSmooth = wander(ta, true), fSmooth = wander(tf, true);
	char b[400];
	snprintf(b, sizeof(b), "45 degrees: the cliffs' middle line wanders %.2f m (triangles) and %.2f m (tessellated) on wkbai's map, %.2f and %.2f m with the original's cuts",
		aDrawn, aSmooth, fDrawn, fSmooth);
	check("straight 45-degree cliffs", aDrawn < 0.3f && aSmooth < 0.3f && fDrawn > 2.0f && fSmooth > 0.5f, b);
	const float a21 = wander21(ta, false), f21 = wander21(tf, false), a21s = wander21(ta, true), f21s = wander21(tf, true);
	snprintf(b, sizeof(b), "26.6 degrees (2:1): %.2f m (triangles) and %.2f m (tessellated) on wkbai's map, %.2f and %.2f m with the original's cuts",
		a21, a21s, f21, f21s);
	check("smoother 2:1 cliffs", a21 < f21 && a21s < f21s, b);
	// the anti-aliased one: straight at any angle (the line in the heights themselves)
	auto wanderAA = [&](const Terrain& t, bool smooth) { return wanderAlong(t, smooth, 480, 130, 0.5f, -1, 60); };
	const float aa = wanderAA(ta, false), aas = wanderAA(ta, true), fa = wanderAA(tf, false), fas = wanderAA(tf, true);
	snprintf(b, sizeof(b), "an anti-aliased 2:1 cliff (an 8 m ramp): %.2f m (triangles) and %.2f m (tessellated) on wkbai's map, %.2f and %.2f m with the original's cuts",
		aa, aas, fa, fas);
	check("anti-aliased cliffs straight", aa < 0.5f && aas < 0.5f, b);
	// the game's heights: on wkbai's map the drawn triangles', with the original's cuts and on
	// imported maps the old bilinear ones
	float offDrawn = 0, offOld = 0;
	for (float z = -50; z < playable * 5 + 50; z += 2.7f)
		for (float x = -50; x < playable * 5 + 50; x += 2.3f) {
			offDrawn = std::max(offDrawn, std::abs(ta.getHeight(x, z) - drawn(ta, x, z)));
			offOld = std::max(offOld, std::abs(tf.getHeight(x, z) - ti.getHeight(x, z)));
		}
	snprintf(b, sizeof(b), "getHeight %.4f m off the drawn triangles on wkbai's map; the fixed and the imported map's %.4f m apart", offDrawn, offOld);
	check("game heights as drawn", offDrawn < 0.001f && offOld == 0, b);

	// walking: the diamond's cut corners on its top walkable (the slope test's rise, as
	// MovementController: over 5 m blocks a 45-degree unit), its foot's not; and the plateau a
	// region of its own (4 neighbours, diagonal steps with both side tiles free, as the paths)
	const int gx0 = edge + 10, gx1 = edge + 54, gz0 = edge + 10, gz1 = edge + 54; // the diamond's tiles
	auto lowest = [](const Terrain& t, int x, int z) {
		return std::min(std::min(t.getVertex(x, z), t.getVertex(x + 1, z)), std::min(t.getVertex(x + 1, z + 1), t.getVertex(x, z + 1)));
	};
	auto highest = [](const Terrain& t, int x, int z) {
		return std::max(std::max(t.getVertex(x, z), t.getVertex(x + 1, z)), std::max(t.getVertex(x + 1, z + 1), t.getVertex(x, z + 1)));
	};
	auto walkCount = [&](const Terrain& t, int& topCut, int& footCut) {
		topCut = footCut = 0;
		for (int z = gz0; z < gz1; z++)
			for (int x = gx0; x < gx1; x++) {
				if (highest(t, x, z) - lowest(t, x, z) <= 5 || t.tileRise(x, z) > 5)
					continue;
				// a top corner tile has one corner low, a foot's three
				int lows = 0;
				for (const float h : { t.getVertex(x, z), t.getVertex(x + 1, z), t.getVertex(x + 1, z + 1), t.getVertex(x, z + 1) })
					lows += h < (top + low) / 2;
				(lows == 1 ? topCut : footCut)++;
			}
	};
	int aTop, aFoot, fTop, fFoot;
	walkCount(ta, aTop, aFoot);
	walkCount(tf, fTop, fFoot);
	bool escaped = false;
	{
		auto free = [&](int x, int z) { return x >= gx0 - 6 && z >= gz0 - 6 && x < gx1 + 6 && z < gz1 + 6 && ta.tileRise(x, z) <= 5; };
		std::vector<uint8_t> seen((size_t)ta.width * ta.height, 0);
		std::vector<std::pair<int, int>> st{ { edge + 32, edge + 32 } };
		seen[(size_t)(edge + 32) * ta.width + edge + 32] = 1;
		while (!st.empty()) {
			const auto [x, z] = st.back();
			st.pop_back();
			if (highest(ta, x, z) < (top + low) / 2)
				escaped = true; // down at the foot
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int nx = x + dx, nz = z + dz;
					if ((!dx && !dz) || !free(nx, nz) || seen[(size_t)nz * ta.width + nx])
						continue;
					if (dx && dz && (!free(x + dx, z) || !free(x, z + dz)))
						continue;
					seen[(size_t)nz * ta.width + nx] = 1;
					st.push_back({ nx, nz });
				}
		}
	}
	snprintf(b, sizeof(b), "cut corner tiles walkable: %d at the top, %d at the foot on wkbai's map (%d and %d with the original's cuts); the plateau %s",
		aTop, aFoot, fTop, fFoot, escaped ? "reaches the foot" : "a region of its own");
	check("cliff tops walkable, cliffs barriers", aTop > 40 && aFoot == 0 && fTop == 0 && fFoot == 0 && !escaped, b);

	// the pictures: the cliff tiles given a cliff picture of their own, every cut corner tile's flat
	// half takes the level ground's
	TerrainTexture cliffPicture{};
	int flatHalves = 0;
	for (int z = 0; z < (int)ta.height; z++)
		for (int x = 0; x < (int)ta.width; x++)
			if (highest(ta, x, z) - lowest(ta, x, z) > 5) {
				ta.tiles[(size_t)z * ta.width + x].texture = &cliffPicture;
				tf.tiles[(size_t)z * tf.width + x].texture = &cliffPicture;
				if (x >= gx0 && x < gx1 && z >= gz0 && z < gz1)
					flatHalves += ta.flatHalf(x, z) >= 0;
			}
	const std::vector<TileDonor> donors = FindTileDonors(&ta);
	int diamondDonors = 0, wrong = 0;
	for (const TileDonor& d : donors) {
		const int x = d.tile % ta.width, z = d.tile / ta.width;
		const TerrainTile* from = ta.getTile(d.donor % ta.width, d.donor / ta.width);
		if (!from || from->texture == &cliffPicture || std::abs(d.donor % (int)ta.width - x) + std::abs(d.donor / (int)ta.width - z) != 1
			|| d.half != ta.flatHalf(x, z))
			wrong++;
		diamondDonors += x >= gx0 && x < gx1 && z >= gz0 && z < gz1;
	}
	snprintf(b, sizeof(b), "%d of the diamond's %d flat halves take the level ground's picture (%zu tiles in all, %d wrong); %zu with the original's cuts",
		diamondDonors, flatHalves, donors.size(), wrong, FindTileDonors(&tf).size());
	check("flat halves' pictures", flatHalves > 80 && diamondDonors == flatHalves && wrong == 0 && FindTileDonors(&tf).empty(), b);
	// originals and imported maps: the original's cut everywhere, the spline unchanged
	int cut02 = 0;
	for (int z = 0; z < (int)to.height; z++)
		for (int x = 0; x < (int)to.width; x++)
			cut02 += to.tileCut02(x, z);
	for (int z = 0; z < (int)ti.height; z++)
		for (int x = 0; x < (int)ti.width; x++)
			cut02 += ti.tileCut02(x, z);
	float diff = 0;
	for (float z = 0; z < playable * 5; z += 2.3f)
		for (float x = 0; x < playable * 5; x += 2.1f)
			diff = std::max(diff, std::abs(ti.getSmoothHeight(x, z) - tf.getSmoothHeight(x, z)));
	check("originals untouched", cut02 == 0 && diff == 0, std::to_string(cut02) + " tiles cut the other way, smooth surface difference " + std::to_string(diff));
	printf("DIAGCLIFF all %d\n", (int)all);
	fflush(stdout);
}
