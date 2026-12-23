// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

// Automatic waterfalls (see DiligentWaterfalls.h). Each waterfall is a run of tile edges; per
// corner of the run its profile is traced outwards from the edge: a short stretch on the upper
// water up to the rim, then a parabola (the water leaving the rim at 2.5 units a second) that
// keeps 0.25 units above the ground, down to the lower water. Three things are drawn after the
// water, half transparent, depth tested but not written:
//  1. the sheet: the runs' profiles joined into strips, streaked by noise that scrolls down
//     (slowly over the rim, fast lower down), foamy as it falls and white at its foot;
//  2. the foam on the lower water around the foot, churned by noise drifting away from the
//     fall, ringed by ripples spreading out (Ultra);
//  3. mist and spray: billboards animated entirely on the GPU from a seed per particle (no
//     simulation on the CPU), cut at the lower water's surface and softened against the ground.
// The cascades of painted rivers are drawn first, as a film over the ground (PS_Cascade), with
// the same foam and particles at their foot.

#include "AirFog.h"
#include "DiligentWaterfalls.h"
#include "ShaderCache.h"
#include "../util/LoadingProgress.h"
#include "renderer_diligent.h"
#include "DiligentClouds.h"
#include "RenderSettings.h"
#include "../terrain.h"
#include "../Camera.h"
#include "../util/util.h"
#include "../TrnTextureDb.h"
#include "../Environment.h"
#include "../Tide.h"
#include "../SoundPlayer.h"
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <map>
#include <random>
#include <string>
#include <tuple>

using namespace Diligent;

namespace {
	// the rim may stand this much above the upper water, and the ground beyond it rise to a ridge
	// this much above it, and the water still pours over (where it is lowest: within SPILLWAY of
	// the water's lowest such ridge). Map makers put mountain tarns behind a low ridge on a cliff's
	// edge (6 Player Tribes Unite: 4 units above the tarn, 35 above the lake below).
	constexpr float MAX_LIP = 4.0f;
	constexpr float MAX_RIDGE = 6.0f;
	constexpr float SPILLWAY = 0.6f;
	// the lower water within this many tiles beyond the edge (a lake's or a river's end over a
	// cliff: as far as MAX_REACH_SPILL, as steep as MIN_STEEPNESS over the whole of it: a coast's
	// cliff stands back from the sea)
	constexpr int MAX_REACH = 5;
	constexpr int MAX_REACH_SPILL = 8;
	// at least this much drop per unit of horizontal distance (else it is a slope, not a fall)
	constexpr float MIN_STEEPNESS = 0.8f;
	constexpr float TILE = 5.0f;
	// the water leaves the rim at 2.5 units a second: y = top - g / (2 v^2) t^2
	constexpr float FALL_CURVE = 9.8f / (2.0f * 2.5f * 2.5f);
	constexpr float CLEARANCE = 0.25f; // above the ground it runs down
	constexpr float APPROACH = 5.0f;   // the stretch on the upper water before the rim (a tile: fading in over the stream)
	constexpr int FALL_SEGMENTS = 18;  // the sheet's pieces from the rim down
	// a painted river tile dropping this much (from its highest to its lowest corner) cascades
	constexpr float CASCADE_DROP = 2.5f;
	// sloped rivers (Terrain::slopedSurface): rapids from this slope of the surface, white all over
	// RAPIDS_FULL steeper; a fall where its surface is at least as steep as SLOPED_FALL_SLOPE (as
	// the lakes' falls, MIN_STEEPNESS: some 40 degrees), on down while steeper than half of it
	constexpr float RAPIDS_SLOPE = 0.06f;
	constexpr float RAPIDS_FULL = 0.30f;
	constexpr float SLOPED_FALL_SLOPE = 0.8f;
	// the water above a sloped river's fall runs at most this steeply (a lip), and both tiles are
	// at least this deep (the channel, not its banks)
	constexpr float SLOPED_FALL_GENTLE = 0.5f;
	constexpr float SLOPED_FALL_DEPTH = 0.12f;
}

// A sloped river tile's surface: its slope's gradient (up, per unit) from its corners
static bool SlopedGradient(const Terrain* terrain, int x, int z, float& gx, float& gz)
{
	const TerrainTile* t = terrain->getTile(x, z);
	if (!t || !t->slopedWater)
		return false;
	const float a = terrain->slopedSurfaceAt(x, z), b = terrain->slopedSurfaceAt(x + 1, z);
	const float c = terrain->slopedSurfaceAt(x, z + 1), d = terrain->slopedSurfaceAt(x + 1, z + 1);
	if (a == Terrain::NO_SLOPED_SURFACE || b == Terrain::NO_SLOPED_SURFACE || c == Terrain::NO_SLOPED_SURFACE || d == Terrain::NO_SLOPED_SURFACE)
		return false;
	gx = ((b - a) + (d - c)) * 0.5f / 5.0f;
	gz = ((c - a) + (d - b)) * 0.5f / 5.0f;
	return true;
}

// (MapDataCache.h: any rebuild of this file counts as a change of the maps it works out)
const char* WaterfallsBuildTime() { return __DATE__ " " __TIME__; }

void WhiteWaterLight(float out[3])
{
	out[0] = out[1] = out[2] = 1.0f;
	if (!g_environment.active)
		return;
	const SunState& sun = g_environment.sun;
	// the sky's light and the direct light (the sun's, warm low down, or the moon's, cool and by its
	// phase), as the ground takes them; white water scatters it all round, so not by its facing
	float c[3];
	for (int i = 0; i < 3; i++)
		c[i] = 0.45f * sun.ambient[i] + 0.55f * sun.colour[i];
	// at night by the moon alone, the night's grade darkening the frame already: under a full moon
	// as white as the foam had been unlit, a faint blue (the user's pick of 2026-12-14, "almost
	// good"), under a new moon half that. (By the ground's light, the night's sky light, the foam
	// had drawn a dark line round the lakes in the moonlight, "much too dark"; unlit, a pale neon
	// line in a moonless night, "Shore waves at new moon are overly bright", play test 18 of 17.9)
	const float night = std::clamp(sun.moon, 0.0f, 1.0f), toNight = night * night * (3.0f - 2.0f * night);
	const float moonLevel = 0.5f + 0.5f * std::clamp(sun.moonLight, 0.0f, 1.0f);
	const float moonTint[3] = { 0.85f, 0.92f, 1.0f };
	float top = 0.0f;
	for (int i = 0; i < 3; i++)
		top = std::max(top, c[i] = c[i] + (moonLevel * moonTint[i] - c[i]) * toNight);
	const float scale = top > 1.05f ? 1.05f / top : 1.0f;
	for (int i = 0; i < 3; i++)
		out[i] = c[i] * scale;
}

float SlopedRapids(const Terrain* terrain, int x, int z)
{
	float gx, gz;
	if (!SlopedGradient(terrain, x, z, gx, gz))
		return 0.0f;
	return std::clamp((std::sqrt(gx * gx + gz * gz) - RAPIDS_SLOPE) / (RAPIDS_FULL - RAPIDS_SLOPE), 0.0f, 1.0f);
}

// A sloped river over a cliff: the drop within one tile from which it is a fall, not rapids (the
// user's play test 8 of 17.9, 2026-11-30: "Why is there a waterfall texture AND a running
// stream? I just wanted a big waterfall": the stream's surface had been drawn as a ramp down
// the cliff, two narrow sheets beside it from halfway down)
constexpr float SLOPED_STEP_DROP = 6.0f;
static bool SlopedStepTileAt(const Terrain* terrain, int x, int z, int depth);
// a sloped river's tile its surface drops over SLOPED_STEP_DROP across
static bool BigSlopedDrop(const Terrain* terrain, int x, int z)
{
	const TerrainTile* t = terrain->getTile(x, z);
	if (!t || !t->slopedWater)
		return false;
	float lo = 1e30f, hi = -1e30f;
	for (int k = 0; k < 4; k++) {
		const float v = terrain->slopedSurfaceAt(x + (k & 1), z + (k >> 1));
		if (v == Terrain::NO_SLOPED_SURFACE)
			return false;
		lo = std::min(lo, v);
		hi = std::max(hi, v);
	}
	return hi - lo > SLOPED_STEP_DROP;
}
bool SlopedStepTile(const Terrain* terrain, int x, int z)
{
	return SlopedStepTileAt(terrain, x, z, 0);
}
static bool SlopedStepTileAt(const Terrain* terrain, int x, int z, int depth)
{
	const TerrainTile* t = terrain->getTile(x, z);
	if (!t || !t->slopedWater)
		return false;
	float lo = 1e30f, hi = -1e30f;
	for (int k = 0; k < 4; k++) {
		const float v = terrain->slopedSurfaceAt(x + (k & 1), z + (k >> 1));
		if (v == Terrain::NO_SLOPED_SURFACE)
			return false;
		lo = std::min(lo, v);
		hi = std::max(hi, v);
	}
	if (hi - lo <= SLOPED_STEP_DROP)
		return false;
	// (and only where the water goes on straight down that way: on a stream turning down a
	// mountainside the fall's way pointed off its course, the sheet poured over dry ground beside
	// the stream running on, the user's complaint of play test 8 again)
	const float gx = ((terrain->slopedSurfaceAt(x + 1, z) - terrain->slopedSurfaceAt(x, z)) + (terrain->slopedSurfaceAt(x + 1, z + 1) - terrain->slopedSurfaceAt(x, z + 1))) * 0.5f;
	const float gz = ((terrain->slopedSurfaceAt(x, z + 1) - terrain->slopedSurfaceAt(x, z)) + (terrain->slopedSurfaceAt(x + 1, z + 1) - terrain->slopedSurfaceAt(x + 1, z))) * 0.5f;
	const int dx = std::abs(gx) >= std::abs(gz) ? (gx > 0 ? -1 : 1) : 0, dz = dx == 0 ? (gz > 0 ? -1 : 1) : 0;
	const TerrainTile* down = terrain->getTile(x + dx, z + dz);
	if (std::getenv("WKB_FALLS_STEPS"))
		printf("Step tile %d %d: %.1f..%.1f, down %d %d %s%s\n", x, z, lo, hi, dx, dz, down && down->fullOfWater ? "water" : "dry", down && down->slopedWater ? " sloped" : "");
	// (into level water, a pool, lake or the sea, as at the west coast's cliff: down a mountain
	// stream's sloped stretches, the steps had drawn several sheets side by side)
	if (!down || !down->fullOfWater)
		return false;
	// (and only with water over its lip: the tile above it the river's, its surface over the ground
	// on their shared edge; beside the stream, a tile over the cliff with dry rock above had drawn no
	// sheet and no surface, a hole in the rapids, the user's play test 15 of 17.9, 2026-12-06: "Hole
	// in rapids"; it is the river's slope there instead)
	// (a tile further down the same cliff, below another over it, keeps the fall)
	// (nor where the cliff goes on down into the tile below: down a sea cliff such a tile's surface
	// had hung down the cliff beside the fall's sheets as dark plates, the sea fall of 3 Player
	// Fallen City)
	if ((depth > 0 || !SlopedStepTileAt(terrain, x - dx, z - dz, depth + 1)) && !BigSlopedDrop(terrain, x + dx, z + dz)) {
		const TerrainTile* up = terrain->getTile(x - dx, z - dz);
		if (!up || !up->fullOfWater)
			return false;
		int c1x, c1z, c2x, c2z;
		if (dx != 0) {
			c1x = c2x = x + (dx > 0 ? 0 : 1);
			c1z = z;
			c2z = z + 1;
		}
		else {
			c1z = c2z = z + (dz > 0 ? 0 : 1);
			c1x = x;
			c2x = x + 1;
		}
		const float over = std::max(terrain->slopedSurfaceAt(c1x, c1z) - terrain->getVertex(c1x, c1z), terrain->slopedSurfaceAt(c2x, c2z) - terrain->getVertex(c2x, c2z));
		if (over < 0.05f)
			return false;
	}
	if (!down->slopedWater)
		return true;
	// (a sloped river's own course below, all water, reaching flat water no higher than the drop's
	// foot within three tiles: the cliff across two tiles there; down a mountain stream's
	// stretches it runs on sloped, or over dry ground, and stays rapids)
	(void)depth;
	for (int k = 1; k <= 3; k++) {
		const TerrainTile* m = terrain->getTile(x + dx * k, z + dz * k);
		if (!m || !m->fullOfWater)
			return false;
		if (!m->slopedWater)
			return m->waterLevel <= lo + 1.5f;
		float dlo = 1e30f, dhi = -1e30f;
		for (int c = 0; c < 4; c++) {
			const float v = terrain->slopedSurfaceAt(x + dx * k + (c & 1), z + dz * k + (c >> 1));
			if (v == Terrain::NO_SLOPED_SURFACE)
				return false;
			dlo = std::min(dlo, v);
			dhi = std::max(dhi, v);
		}
		if (dhi - dlo < 1.5f)
			return dhi <= lo + 1.5f;
	}
	return false;
}

// the way a sloped river tile flows along one axis (downhill on its surface; false: flat)
static bool SlopedAxis(const Terrain* terrain, int x, int z, int& dx, int& dz)
{
	float gx, gz;
	if (!SlopedGradient(terrain, x, z, gx, gz) || std::max(std::abs(gx), std::abs(gz)) < 1e-4f)
		return false;
	dx = dz = 0;
	if (std::abs(gx) >= std::abs(gz))
		dx = gx > 0 ? -1 : 1;
	else
		dz = gz > 0 ? -1 : 1;
	return true;
}

float WaterLevelAtCorner(const Terrain* terrain, int x, int z, float level)
{
	// a sloped river's surface at the corner (the lake it runs into meets it there without a seam)
	if (const float s = terrain->slopedSurfaceAt(x, z); s != Terrain::NO_SLOPED_SURFACE && std::abs(s - level) < WATERFALL_MIN_DROP) {
		for (int dz = -1; dz <= 0; dz++)
			for (int dx = -1; dx <= 0; dx++)
				if (const auto* t = terrain->getTile(x + dx, z + dz); t && t->slopedWater)
					return s;
	}
	float sum = 0;
	int n = 0;
	for (int dz = -1; dz <= 0; dz++)
		for (int dx = -1; dx <= 0; dx++) {
			const auto* t = terrain->getTile(x + dx, z + dz);
			if (t && t->fullOfWater && std::abs(t->waterLevel - level) < WATERFALL_MIN_DROP) {
				sum += t->waterLevel;
				n++;
			}
		}
	return n ? sum / n : level;
}

// a sloped river's surface at a corner as drawn: inside it, water all round the corner, never under
// its bed (where the bed rises to the surface across a steep stream, its water had faded out there
// in a straight line, the stream cut in two, the user's play test 15 of 17.9, 2026-12-07: "Lots of
// problems")
static float SlopedCornerLevel(const Terrain* terrain, int cx, int cz, float s)
{
	for (int k = 0; k < 4; k++) {
		const int ax = cx - 1 + (k & 1), az = cz - 1 + (k >> 1);
		const TerrainTile* a = terrain->getTile(ax, az);
		if (!a || !a->fullOfWater || SlopedStepTile(terrain, ax, az))
			return s;
	}
	return std::max(s, terrain->getVertex(cx, cz) + 0.2f);
}

float TileWaterCorner(const Terrain* terrain, int tx, int tz, int cx, int cz)
{
	const TerrainTile* t = terrain->getTile(tx, tz);
	if (t && t->slopedWater)
		if (const float s = terrain->slopedSurfaceAt(cx, cz); s != Terrain::NO_SLOPED_SURFACE)
			return SlopedCornerLevel(terrain, cx, cz, s);
	return WaterLevelAtCorner(terrain, cx, cz, t ? t->waterLevel : 0.0f);
}

// (play test 5 of 17.9, 2026-11-29: "rectangular or triangle shapes": the head of a pool below a
// stream had ended in a bare straight step where no fall poured)
DrawnWaterCorners::DrawnWaterCorners(const Terrain* t, const std::vector<Waterfall>& falls) : terrain(t)
{
	if (t->slopedSurface.empty())
		return;
	for (const Waterfall& w : falls) {
		const int vx = (int)std::lround(w.x0 / TILE) + (int)t->edge, vz = (int)std::lround(w.z0 / TILE) + (int)t->edge;
		for (int e = 0; e <= w.edges; e++)
			fallCorners.push_back(w.dx != 0 ? std::make_pair(vx, vz + e) : std::make_pair(vx + e, vz));
	}
	std::sort(fallCorners.begin(), fallCorners.end());
}

float DrawnWaterCorners::corner(int tx, int tz, int cx, int cz) const
{
	const float own = TileWaterCorner(terrain, tx, tz, cx, cz);
	if (terrain->slopedSurface.empty() || std::binary_search(fallCorners.begin(), fallCorners.end(), std::make_pair(cx, cz)))
		return own;
	float sum = 0, lo = 1e30f, hi = -1e30f;
	int n = 0;
	bool sloped = false;
	for (int dz = -1; dz <= 0; dz++)
		for (int dx = -1; dx <= 0; dx++) {
			const TerrainTile* t = terrain->getTile(cx + dx, cz + dz);
			if (!t || !t->fullOfWater)
				continue;
			const float l = TileWaterCorner(terrain, cx + dx, cz + dz, cx, cz);
			sloped = sloped || t->slopedWater;
			sum += l;
			lo = std::min(lo, l);
			hi = std::max(hi, l);
			n++;
		}
	if (n < 2 || hi - lo < 0.01f)
		return own;
	if (sloped)
		if (const float s = terrain->slopedSurfaceAt(cx, cz); s != Terrain::NO_SLOPED_SURFACE)
			return SlopedCornerLevel(terrain, cx, cz, s);
	return sum / n;
}

// The ground's top at a point: the highest of the flat tile's two triangles (either diagonal),
// its bilinear surface and the tessellated terrain's smooth surface, so that what is drawn just
// above it stays above the ground however the terrain is drawn
static float GroundTop(const Terrain* terrain, float wx, float wz)
{
	const int W = terrain->width, H = terrain->height;
	const float fx = wx / TILE + terrain->edge, fz = wz / TILE + terrain->edge;
	const int x = std::clamp((int)std::floor(fx), 0, W - 1), z = std::clamp((int)std::floor(fz), 0, H - 1);
	const float u = std::clamp(fx - x, 0.0f, 1.0f), v = std::clamp(fz - z, 0.0f, 1.0f);
	const float a = terrain->getVertex(x, z), b = terrain->getVertex(x + 1, z), c = terrain->getVertex(x, z + 1), d = terrain->getVertex(x + 1, z + 1);
	const float diag1 = u > v ? a + (b - a) * u + (d - b) * v : a + (c - a) * v + (d - c) * u;
	const float diag2 = u + v < 1 ? a + (b - a) * u + (c - a) * v : d + (c - d) * (1 - u) + (b - d) * (1 - v);
	return std::max({ diag1, diag2, terrain->getHeight(wx, wz), terrain->getSmoothHeight(wx, wz) });
}

// The water a fall lands in, when the tile at its foot is a sloped course's: its level part way down
// to level water a tile or two further out (the sea's or a lake's, or a course's tile lying flat as it
// runs on out over the sea at its level; not further down rapids), the lower. Held at the course
// tile's mean level, the sea fall's sheet had ended 2.8 m over the sea, its foot a plate in the air,
// the user's play test 17 of 17.9, 2026-12-08: "the waterfall's foot still ends above the sea"
static float LevelWaterBeyond(const Terrain* terrain, int fx, int fz, int dx, int dz, const TerrainTile* foot, float bottom)
{
	if (!foot->slopedWater)
		return bottom;
	for (int j = 1; j <= 2; j++) {
		const int mx = fx + dx * j, mz = fz + dz * j;
		const TerrainTile* m = terrain->getTile(mx, mz);
		if (!m || !m->fullOfWater)
			break;
		if (m->slopedWater) {
			float lo = 1e30f, hi = -1e30f;
			for (int c = 0; c < 4; c++) {
				const float v = terrain->slopedSurfaceAt(mx + (c & 1), mz + (c >> 1));
				if (v != Terrain::NO_SLOPED_SURFACE)
					lo = std::min(lo, v), hi = std::max(hi, v);
			}
			if (hi - lo > 0.3f)
				continue;
		}
		return m->waterLevel < bottom - 0.3f ? m->waterLevel : bottom;
	}
	return bottom;
}

std::vector<Waterfall> FindWaterfalls(const Terrain* terrain)
{
	// every tile edge that the water falls over: its direction, the line it lies on (the
	// vertex column or row), its place along the line, the two levels and the reach
	struct EdgeFall { int dir, line, along; float top, bottom, reach, lip; bool placed = false, intoWater = true, cliff = false; };
	static const int DIRS[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	std::vector<EdgeFall> falls;
	const WaterDesign* design = terrain->waterDesign.get();
	const bool findThem = !design || design->autoWaterfalls;
	for (int tz = 0; findThem && tz < terrain->height; tz++)
		for (int tx = 0; tx < terrain->width; tx++) {
			const TerrainTile* t = terrain->getTile(tx, tz);
			if (!t->fullOfWater || SlopedStepTile(terrain, tx, tz))
				continue;
			const float level = t->waterLevel;
			for (int dir = 0; dir < 4; dir++) {
				const int dx = DIRS[dir][0], dz = DIRS[dir][1];
				const TerrainTile* n = terrain->getTile(tx + dx, tz + dz);
				// the same water (or a higher one) across the edge
				if (!n || (n->fullOfWater && n->waterLevel > level - WATERFALL_MIN_DROP))
					continue;
				// a sloped river runs on down as its own surface (its falls below)
				if (t->slopedWater && n->slopedWater)
					continue;
				// (beside a cliff's fall, none of its own: the cliff's sheet pours from the lip, and
				// one from halfway down had stood in front of it, a third narrow sheet)
				bool besideCliff = false;
				for (int oz = -1; oz <= 1 && !besideCliff; oz++)
					for (int ox = -1; ox <= 1 && !besideCliff; ox++)
						besideCliff = (ox || oz) && SlopedStepTile(terrain, tx + ox, tz + oz);
				if (besideCliff)
					continue;
				// a sloped river running out over a dry edge: only where its course ends there,
				// running towards it (down its surface that way, or its last, level stretch with
				// the river behind it), not along its banks (the user's play test of 3 Player
				// Fallen City, 2026-11-28: a stream to the west coast's cliff ended in a pool at
				// its top, and no fall showed)
				// (over lower water beside it too, not only dry ground: a stream's ramp down to the sea
				// had poured sheets sideways into the sea beside its course, the user's play test 8 of
				// 17.9, 2026-11-30: "Why does the river run down besides the waterfall?")
				if (t->slopedWater) {
					float gx, gz;
					bool runsOut = false;
					if (SlopedGradient(terrain, tx, tz, gx, gz) && std::sqrt(gx * gx + gz * gz) > 0.01f)
						runsOut = -(gx * dx + gz * dz) > 0.7f * std::sqrt(gx * gx + gz * gz);
					else {
						const TerrainTile* back = terrain->getTile(tx - dx, tz - dz);
						runsOut = back && back->slopedWater;
					}
					if (!runsOut)
						continue;
					// (from the channel, not its banks' thin water: a bank tile of a stream running
					// down a hillside had poured a second sheet beside the stream, onto the same
					// stream lower down, the user's play test 4 of 17.9, 2026-11-29: "Waterfall
					// besides the waterfall")
					if (terrain->waterDepthAt(tx, tz) < SLOPED_FALL_DEPTH)
						continue;
				}
				// Over a dry edge, only where the water ends: where it runs on through a lower tile
				// round this one, its water goes that way, and a sheet over the dry edge would pour
				// beside it (the user, 2026-11-29: a cascade following the stream is fine, "the
				// waterfall spawns BESIDES the water stream, not under it/following its flow"). For
				// level water too: a stream's last level tile at a cliff's top had poured a sheet
				// sideways to the sea beside the stream running on down (the user's play test 8 of
				// 17.9, 2026-11-30: "Why does the river run down besides the waterfall?")
				if (!n->fullOfWater) {
					bool runsOn = false;
					for (int oz = -1; oz <= 1 && !runsOn; oz++)
						for (int ox = -1; ox <= 1 && !runsOn; ox++) {
							const TerrainTile* o = (ox || oz) ? terrain->getTile(tx + ox, tz + oz) : nullptr;
							// (the stream itself running on down, or water a little lower: not the sea far
							// below a cliff's top beside the lip, which had kept the sea fall's sheet off the
							// river's last tile at the edge, the user's play test 18 of 17.9, 2026-12-13)
							runsOn = o && o->fullOfWater && o->waterLevel < level - 0.05f
								&& (o->slopedWater || o->waterLevel > level - WATERFALL_MIN_DROP);
						}
					if (runsOn)
						continue;
				}
				// the edge's corners, at vertex column/row 'line'
				auto edgeCorners = [&](int k, float& h1, float& h2) {
					// the far edge of the k-th tile beyond this one (k = 0: this tile's edge)
					const int ex = tx + dx * k, ez = tz + dz * k;
					if (dx != 0) {
						const int cx = ex + (dx > 0 ? 1 : 0);
						h1 = terrain->getVertex(cx, ez);
						h2 = terrain->getVertex(cx, ez + 1);
						return cx;
					}
					const int cz = ez + (dz > 0 ? 1 : 0);
					h1 = terrain->getVertex(ex, cz);
					h2 = terrain->getVertex(ex + 1, cz);
					return cz;
				};
				float h1, h2;
				const int line = edgeCorners(0, h1, h2);
				const float lip = (h1 + h2) * 0.5f - level;
				if (lip > MAX_LIP)
					continue; // a bank, not a rim
				// beyond the edge: dry ground no higher than the rim, then the lower water
				bool found = false;
				float bottom = 0, ridge = lip;
				int k = 0;
				for (; k < MAX_REACH_SPILL; k++) {
					const TerrainTile* m = terrain->getTile(tx + dx * (k + 1), tz + dz * (k + 1));
					if (!m)
						break;
					if (m->fullOfWater) {
						// (a sloped river ending over a dry edge may fall into sloped water too: a
						// cascade, in line with its flow, as it falls only where it ends)
						found = m->waterLevel <= level - WATERFALL_MIN_DROP;
						bottom = LevelWaterBeyond(terrain, tx + dx * (k + 1), tz + dz * (k + 1), dx, dz, m, m->waterLevel);
						break;
					}
					float f1, f2;
					edgeCorners(k + 1, f1, f2);
					ridge = std::max(ridge, (f1 + f2) * 0.5f - level);
					if (ridge > MAX_RIDGE)
						break;
				}
				if (!found)
					continue;
				const float reach = k * TILE;
				if ((level - bottom) / std::max(reach, TILE * 0.5f) < MIN_STEEPNESS)
					continue;
				falls.push_back({ dir, line, dx != 0 ? tz : tx, level, bottom, reach, ridge });
			}
		}
	// only the spillways: the edges about as low as each water's lowest ridge (else a lake by a
	// cliff would pour over all of its shore)
	std::map<float, float> lowestLip; // by the upper water's level
	for (const EdgeFall& f : falls) {
		auto [it, isNew] = lowestLip.try_emplace(f.top, f.lip);
		it->second = std::min(it->second, f.lip);
	}
	falls.erase(std::remove_if(falls.begin(), falls.end(), [&](const EdgeFall& f) { return f.lip > lowestLip[f.top] + SPILLWAY; }), falls.end());
	// The cliffs' falls: from the upper edge of each sloped tile over a cliff (SlopedStepTile),
	// the surface at its lip, down to the first water below that is not over the cliff
	for (int tz = 0; tz < terrain->height; tz++)
		for (int tx = 0; tx < terrain->width; tx++) {
			int dx, dz;
			if (!SlopedStepTile(terrain, tx, tz) || !SlopedAxis(terrain, tx, tz, dx, dz))
				continue;
			// (one sheet per cliff: from the tile whose upstream neighbour is not over it too)
			if (SlopedStepTile(terrain, tx - dx, tz - dz))
				continue;
			int line, c1x, c1z, c2x, c2z;
			if (dx != 0) {
				line = tx + (dx > 0 ? 0 : 1);
				c1x = c2x = line;
				c1z = tz;
				c2z = tz + 1;
			}
			else {
				line = tz + (dz > 0 ? 0 : 1);
				c1z = c2z = line;
				c1x = tx;
				c2x = tx + 1;
			}
			// (only where water stands over the lip: a tile over the cliff beside the stream, the
			// river's tiles there a tile wider than its water above, had poured a sheet from dry
			// rock beside the pool, its top standing over the water, the user's play test 14 of
			// 17.9, 2026-12-06: "Hard edges all around")
			{
				const TerrainTile* up = terrain->getTile(tx - dx, tz - dz);
				const float s1 = terrain->slopedSurfaceAt(c1x, c1z), s2 = terrain->slopedSurfaceAt(c2x, c2z);
				const float over = std::max(s1 == Terrain::NO_SLOPED_SURFACE ? -1e30f : s1 - terrain->getVertex(c1x, c1z),
					s2 == Terrain::NO_SLOPED_SURFACE ? -1e30f : s2 - terrain->getVertex(c2x, c2z));
				if (!up || !up->fullOfWater || over < 0.05f)
					continue;
			}
			// (all of one cliff's sheets from its lip, the highest surface over its tiles: where the
			// drop ran across the tiles, one tile's upper edge lay part way down, and its sheet had
			// started there, a short one between the others)
			float top = (terrain->slopedSurfaceAt(c1x, c1z) + terrain->slopedSurfaceAt(c2x, c2z)) * 0.5f;
			{
				std::vector<std::pair<int, int>> todo{ { tx, tz } }, seen{ { tx, tz } };
				while (!todo.empty() && seen.size() < 64) {
					const auto [cx, cz] = todo.back();
					todo.pop_back();
					for (int k = 0; k < 4; k++) {
						const float v = terrain->slopedSurfaceAt(cx + (k & 1), cz + (k >> 1));
						if (v != Terrain::NO_SLOPED_SURFACE)
							top = std::max(top, v);
					}
					for (int oz = -1; oz <= 1; oz++)
						for (int ox = -1; ox <= 1; ox++) {
							const std::pair<int, int> q{ cx + ox, cz + oz };
							if ((ox || oz) && SlopedStepTile(terrain, q.first, q.second) && std::find(seen.begin(), seen.end(), q) == seen.end()) {
								seen.push_back(q);
								todo.push_back(q);
							}
						}
				}
			}
			int k = 1;
			const TerrainTile* below = nullptr;
			for (; k <= MAX_REACH_SPILL; k++) {
				const TerrainTile* m = terrain->getTile(tx + dx * k, tz + dz * k);
				if (!m)
					break;
				if (m->fullOfWater && !SlopedStepTile(terrain, tx + dx * k, tz + dz * k)) {
					below = m;
					break;
				}
			}
			if (!below || top - below->waterLevel < WATERFALL_MIN_DROP)
				continue;
			// (a sloped course's tile at the foot, its level part way down to level water a tile or two
			// further out, the sea's or a lake's: down to that. Held at the course tile's mean level, the
			// sea fall's sheet had ended 2.8 m over the sea, its foot a plate in the air, the user's play
			// test 17 of 17.9, 2026-12-08: "the waterfall's foot still ends above the sea")
			float bottom = below->waterLevel;
			bottom = LevelWaterBeyond(terrain, tx + dx * k, tz + dz * k, dx, dz, below, bottom);
			int dir = 0;
			for (int d = 0; d < 4; d++)
				if (DIRS[d][0] == dx && DIRS[d][1] == dz)
					dir = d;
			EdgeFall f{ dir, line, dx != 0 ? tz : tx, top, bottom, (k - 1) * TILE, 0.0f };
			f.cliff = true;
			falls.push_back(f);
		}
	// (one cliff's sheets side by side from one line, the most upstream of them, where the water
	// stands over the tiles between: where the cliff's edge ran across the stream on a slant, the
	// sheet of the tile whose upstream neighbour was not over it started a tile lower than its
	// neighbour's, two narrow sheets staggered, a dry strip of ground between the stream's end and
	// the lower one, the user's play test 17 of 17.9, 2026-12-09: "gaps in the streams")
	for (bool moved = true; moved;) {
		moved = false;
		for (EdgeFall& a : falls) {
			if (!a.cliff)
				continue;
			const int dx = DIRS[a.dir][0], dz = DIRS[a.dir][1], sign = dx + dz;
			for (const EdgeFall& b : falls) {
				if (!b.cliff || &a == &b || b.dir != a.dir || std::abs(b.along - a.along) != 1)
					continue;
				const int shift = (a.line - b.line) * sign; // > 0: b's line lies upstream of a's
				if (shift <= 0 || shift > 2)
					continue;
				const int above = sign > 0 ? b.line - 1 : b.line; // the tile over b's line in a's column
				const TerrainTile* up = dx != 0 ? terrain->getTile(above, a.along) : terrain->getTile(a.along, above);
				if (!up || !up->fullOfWater)
					continue;
				a.line = b.line;
				a.reach += shift * TILE;
				a.top = std::max(a.top, b.top);
				moved = true;
			}
		}
	}
	if (std::getenv("WKB_FALLS")) // (shots: where each water's fall lies, in tiles)
		for (const EdgeFall& f : falls)
			printf("Waterfall edge: dir %d line %d along %d, %.2f -> %.2f over %.0f\n", f.dir, f.line, f.along, f.top, f.bottom, f.reach);

	// Sloped rivers' falls: at the top of a stretch whose surface is as steep as SLOPED_FALL_SLOPE
	// or more along its flow (the tile above it gentler), the water pours over the edge between
	// them, from the surface there down to where the stretch is no longer half as steep (as a
	// lake's fall: the sheet follows the ground, the river's thin water under it)
	int slopedFalls = 0;
	auto slopeAlong = [&](int x, int z, int dx, int dz) {
		float gx, gz;
		if (!SlopedGradient(terrain, x, z, gx, gz))
			return 0.0f;
		return -(gx * dx + gz * dz);
	};
	for (int tz = 0; tz < terrain->height; tz++)
		for (int tx = 0; tx < terrain->width; tx++) {
			int dx, dz;
			if (SlopedStepTile(terrain, tx, tz) || !SlopedAxis(terrain, tx, tz, dx, dz) || slopeAlong(tx, tz, dx, dz) < SLOPED_FALL_SLOPE)
				continue;
			const TerrainTile* u = terrain->getTile(tx - dx, tz - dz);
			// (a lip: the water above runs gently, not a stretch whose steepness only wobbles
			// round SLOPED_FALL_SLOPE: that had drawn a fall at every wobble, a ladder of sheets
			// down a steep stream, the user's play test of 3 Player Fallen City, 2026-11-28)
			if (!u || !u->fullOfWater || slopeAlong(tx - dx, tz - dz, dx, dz) >= SLOPED_FALL_GENTLE)
				continue; // within the stretch (its top has the fall), or no water above it
			// (none within two tiles of a cliff's fall: down the steep tiles below a cliff's ledge
			// its sheet had stood beside the cliff's, a white wedge rising up the cliff, the user's
			// play test 13 of 17.9, 2026-12-05: "Waterfall going up???"; rapids there instead)
			{
				bool besideCliff = false;
				for (int oz = -2; oz <= 2 && !besideCliff; oz++)
					for (int ox = -2; ox <= 2 && !besideCliff; ox++)
						besideCliff = SlopedStepTile(terrain, tx + ox, tz + oz);
				if (besideCliff)
					continue;
			}
			// (in the channel: its banks' thin water, a few centimetres over the ground, had drawn
			// the sheets out over the banks as dark bars)
			if (terrain->waterDepthAt(tx, tz) < SLOPED_FALL_DEPTH || terrain->waterDepthAt(tx - dx, tz - dz) < SLOPED_FALL_DEPTH)
				continue;
			// down the stretch to where it runs gentler again: a fall only where it does so within
			// MAX_REACH tiles (a longer steep stretch is rapids, white water on its surface)
			int k = 1;
			while (k < MAX_REACH && slopeAlong(tx + dx * k, tz + dz * k, dx, dz) >= SLOPED_FALL_SLOPE * 0.5f)
				k++;
			if (slopeAlong(tx + dx * k, tz + dz * k, dx, dz) >= SLOPED_FALL_SLOPE * 0.5f)
				continue;
			const TerrainTile* foot = terrain->getTile(tx + dx * k, tz + dz * k);
			if (!foot || !foot->fullOfWater)
				continue;
			// the edge above the stretch: its vertex line and the surface over it
			int line, c1x, c1z, c2x, c2z;
			if (dx != 0) {
				line = tx + (dx > 0 ? 0 : 1);
				c1x = c2x = line;
				c1z = tz;
				c2z = tz + 1;
			}
			else {
				line = tz + (dz > 0 ? 0 : 1);
				c1z = c2z = line;
				c1x = tx;
				c2x = tx + 1;
			}
			const float s1 = terrain->slopedSurfaceAt(c1x, c1z), s2 = terrain->slopedSurfaceAt(c2x, c2z);
			const float top = (s1 != Terrain::NO_SLOPED_SURFACE && s2 != Terrain::NO_SLOPED_SURFACE) ? (s1 + s2) * 0.5f : u->waterLevel;
			// the foot: the surface at the stretch's lower edge
			const int fx = tx + dx * k, fz = tz + dz * k;
			const float bottom = terrain->waterSurfaceAt((fx - terrain->edge + 0.5f - dx * 0.5f) * TILE, (fz - terrain->edge + 0.5f - dz * 0.5f) * TILE, foot);
			if (top - bottom < WATERFALL_MIN_DROP)
				continue;
			int dir = 0;
			for (int d = 0; d < 4; d++)
				if (DIRS[d][0] == dx && DIRS[d][1] == dz)
					dir = d;
			falls.push_back({ dir, line, dx != 0 ? tz : tx, top, bottom, k * TILE, 0.0f });
			slopedFalls++;
		}
	if (slopedFalls)
		printf("Waterfalls: %d tile edges where sloped rivers fall\n", slopedFalls);

	// the design's falls: each a lip along the tile edges (x or z, as the line runs more), the
	// tiles' edges it covers, falling to the side whose ground is lower
	for (const WaterDesign::PlacedFall& pf : design ? design->waterfalls : std::vector<WaterDesign::PlacedFall>()) {
		const float ax = pf.from.x / TILE + terrain->edge, az = pf.from.z / TILE + terrain->edge;
		const float bx = pf.to.x / TILE + terrain->edge, bz = pf.to.z / TILE + terrain->edge;
		const bool alongX = std::abs(bx - ax) >= std::abs(bz - az);
		// the vertex row (or column) the lip lies on, and the tiles along it
		const int line = (int)std::lround(alongX ? (az + bz) * 0.5f : (ax + bx) * 0.5f);
		const int first = (int)std::floor(std::min(alongX ? ax : az, alongX ? bx : bz));
		const int last = std::max(first, (int)std::ceil(std::max(alongX ? ax : az, alongX ? bx : bz)) - 1);
		// the tile on either side of an edge: before (the -z or -x side) or after the line
		auto tileAt = [&](int along, int side) { return alongX ? terrain->getTile(along, line + side) : terrain->getTile(line + side, along); };
		auto groundAt = [&](int along, int side) {
			const int tx = alongX ? along : line + side, tz = alongX ? line + side : along;
			return (terrain->getVertex(tx, tz) + terrain->getVertex(tx + 1, tz) + terrain->getVertex(tx, tz + 1) + terrain->getVertex(tx + 1, tz + 1)) * 0.25f;
		};
		float before = 0, after = 0;
		for (int a = first; a <= last; a++) {
			before += groundAt(a, -1);
			after += groundAt(a, 0);
		}
		const int fallSide = after < before ? 1 : -1; // towards +z (+x) or -z (-x)
		const int dir = alongX ? (fallSide > 0 ? 2 : 3) : (fallSide > 0 ? 0 : 1);
		const int dx = DIRS[dir][0], dz = DIRS[dir][1];
		for (int a = first; a <= last; a++) {
			const int upSide = fallSide > 0 ? -1 : 0; // the tile above the lip
			const TerrainTile* up = tileAt(a, upSide);
			const int ux = alongX ? a : line + upSide, uz = alongX ? line + upSide : a;
			if (!up)
				continue;
			const float lipH = alongX ? (terrain->getVertex(a, line) + terrain->getVertex(a + 1, line)) * 0.5f
				: (terrain->getVertex(line, a) + terrain->getVertex(line, a + 1)) * 0.5f;
			const float top = up->fullOfWater ? std::max(up->waterLevel, lipH) : lipH + 0.3f; // a spring where no water is
			// down beyond the lip: the water below, else the ground where it stops dropping
			float bottom = lipH, reach = 0;
			bool water = false;
			float prev = lipH;
			for (int k = 0; k < 10; k++) {
				const int mx = ux + dx * (k + 1), mz = uz + dz * (k + 1);
				const TerrainTile* m = terrain->getTile(mx, mz);
				if (!m)
					break;
				if (m->fullOfWater) {
					water = m->waterLevel < top - WATERFALL_MIN_DROP;
					if (water) {
						bottom = m->waterLevel;
						reach = k * TILE;
					}
					break;
				}
				const float g = (terrain->getVertex(mx, mz) + terrain->getVertex(mx + 1, mz) + terrain->getVertex(mx, mz + 1) + terrain->getVertex(mx + 1, mz + 1)) * 0.25f;
				if (k > 0 && prev - g < 0.3f * TILE)
					break; // no longer steep: the foot
				bottom = g;
				reach = (k + 0.5f) * TILE;
				prev = g;
			}
			if (top - bottom < WATERFALL_MIN_DROP)
				continue;
			EdgeFall f{ dir, line, a, top, bottom, reach, 0.0f };
			f.placed = true;
			f.intoWater = water;
			falls.push_back(f);
		}
	}

	// edges next to each other on a line, falling the same way at about the same levels, are one
	// (the feet within a sixth of the drop, at least a metre: a sea fall's two edges, one landing on
	// its stream's last tile 1.1 m over the sea, had been two sheets a tile wide, each fading out at
	// its sides, the cliff showing between them, the user's play test 16 of 17.9, 2026-12-07: "So
	// much problem!!"; the sheet reaches the lower foot)
	std::sort(falls.begin(), falls.end(), [](const EdgeFall& a, const EdgeFall& b) {
		return std::tie(a.dir, a.line, a.along) < std::tie(b.dir, b.line, b.along);
	});
	std::vector<Waterfall> result;
	for (size_t i = 0; i < falls.size();) {
		size_t j = i + 1;
		while (j < falls.size() && falls[j].dir == falls[i].dir && falls[j].line == falls[i].line
			&& falls[j].along == falls[j - 1].along + 1 && std::abs(falls[j].top - falls[j - 1].top) < 0.5f
			&& std::abs(falls[j].bottom - falls[j - 1].bottom) < std::max(1.0f, 0.15f * (falls[j - 1].top - falls[j - 1].bottom)))
			j++;
		Waterfall w;
		w.dx = DIRS[falls[i].dir][0];
		w.dz = DIRS[falls[i].dir][1];
		w.edges = (int)(j - i);
		const int first = falls[i].along, line = falls[i].line;
		float bottom = 0, reach = 0;
		for (size_t e = i; e < j; e++) {
			bottom += falls[e].bottom;
			reach += falls[e].reach;
		}
		w.bottom = bottom / w.edges;
		for (size_t e = i; e < j; e++)
			w.bottom = std::min(w.bottom, falls[e].bottom);
		w.reach = reach / w.edges;
		w.intoWater = falls[i].intoWater;
		for (int c = 0; c <= w.edges; c++) {
			const int vx = w.dx != 0 ? line : first + c, vz = w.dx != 0 ? first + c : line;
			const float top = falls[i + std::min(c, w.edges - 1)].top;
			w.top.push_back(WaterLevelAtCorner(terrain, vx, vz, top));
			w.lip.push_back(terrain->getVertex(vx, vz));
		}
		const int vx0 = w.dx != 0 ? line : first, vz0 = w.dx != 0 ? first : line;
		w.x0 = (vx0 - terrain->edge) * TILE;
		w.z0 = (vz0 - terrain->edge) * TILE;
		result.push_back(std::move(w));
		i = j;
	}
	return result;
}

static const char fallShaderCode[] = R"---(
cbuffer TransformBuffer
{
	matrix Transform;
};

cbuffer FogBuffer
{
	float4 FogColor;
	float FogStartDist;
	float FogEndDist;
	float HdrLook;    // RenderSettings::hdrLook: 1 on (LookColour), 0 off
	float HdrContrast; // the HDR look's filmic contrast (LookCurve): 0 none (night) to 1 (day)
	float4 FogCamera;
	float4 Grade;
	float4 EdgeFog;
	float4 LightMasks;
	float4 FogSun;        // the haze's tint (DiligentSkyRenderer): towards the true sun (unit), its weight (0 off)
	float4 FogSunColour;  // the sun's disc through the air (rgb, the sky's tone), its glow's strength
	float4 FogHorizon[32]; // the sky's colour 2 degrees up, by the bearing (atan2(z, x), 32 steps from 0)
	float4 FogSky[50];     // the live sky for reflections (SkyReflect): 16 bearings at 4, 22, 50 degrees up, the zenith (w: 1 on), the ground below
	float4 FarGround;
	float4 FarLand;
	float4 FarArea;
	float4 FarSun;
)---" WKB_AIR_FOG_FIELDS R"---(
};

// The haze's colour along a direction (the distance and edge fog's, the sky's horizon band): at
// dawn and dusk the physical sky's own horizon there, warm and bright towards the low sun,
// dimmer away from it, instead of the haze's one grey all round, dimmed with the night's ambient
// (the sun set in smog, the play test of 2026-11-09); FogColor by day
float3 FogTintDir(float3 d)
{
	if (FogSun.w == 0 || dot(d, d) < 1e-10)
		return FogColor.rgb;
	d = normalize(d);
	// the sky's own horizon along the bearing (its band and the fogged land meet it without a seam)
	float b = frac(atan2(d.z, d.x) / 6.2831853 + 1) * 32;
	uint i0 = (uint)b & 31, i1 = (i0 + 1) & 31; // (unsigned: no sign fix-up, X3556)
	float3 horizon = lerp(FogHorizon[i0].rgb, FogHorizon[i1].rgb, frac(b));
	float3 c = lerp(FogColor.rgb, horizon, FogSun.w);
	// the sun over the haze, cut by the true horizon: it rises out of the fogged sea and land as
	// out of the sky (the band hid it high above the horizon, the play test of 2026-11-09)
	float mu = dot(d, FogSun.xyz);
	if (mu > 0.99 && d.y > -0.004) {
		// (the moon illusion: the disc up to half as wide again near the horizon, as the eye sees it)
		const float ill = lerp(2.25, 1, smoothstep(0, 0.3, FogSun.y));
		float disc = smoothstep(1 - 1.5e-4 * ill, 1 - 4e-5 * ill, mu);
		float glow = pow(saturate(mu), 2500) * 0.38 + pow(saturate(mu), 300) * 0.03; // (a quarter less, the disc half again: the user, play test 18 of 17.9)
		c += FogSunColour.rgb * (disc * 1.5 + glow * FogSunColour.w) * FogSun.w * saturate((d.y + 0.004) / 0.002);
	}
	return c;
}
float3 FogRatioDir(float3 d)
{
	return min(FogTintDir(d) / max(FogColor.rgb, 1e-3), 2.5);
}
float3 FogTint(float3 worldPos)
{
	return FogTintDir(worldPos - FogCamera.xyz);
}

// The live sky along a reflected ray (FogSky, DiligentSkyRenderer): the physical sky as drawn
// (by the clock, the clouds' grey, the night's air), between its rings by the bearing and the
// height; below the horizon into the ground's colour. Only with FogSky[48].w (else the callers
// keep the sky box's light).
float3 SkyRing(int ring, float b)
{
	uint i0 = (uint)b & 15, i1 = (i0 + 1) & 15;
	return lerp(FogSky[ring * 16 + i0].rgb, FogSky[ring * 16 + i1].rgb, frac(b));
}
float3 SkyReflect(float3 d)
{
	d = normalize(d);
	float b = frac(atan2(d.z, d.x) / 6.2831853 + 1) * 16;
	float3 low = SkyRing(0, b);
	if (d.y <= 0.0698) // (4 degrees)
		return lerp(low, FogSky[49].rgb, saturate(-d.y * 3));
	float e = asin(d.y) * 57.29578;
	if (e < 22)
		return lerp(low, SkyRing(1, b), (e - 4) / 18);
	if (e < 50)
		return lerp(SkyRing(1, b), SkyRing(2, b), (e - 22) / 28);
	return lerp(SkyRing(2, b), FogSky[48].rgb, (e - 50) / 40);
}

cbuffer FallBuffer
{
	float4 Params;   // a steady clock in seconds, the water quality (2-5), refraction on, depth on
	float4 Sun;      // towards the sun
	float4 CamRight; // the camera's right and up in the world, for the billboards
	float4 CamUp;
	float4 Screen;   // 1 / target width, 1 / height, the projection's P33 and P43
	float4 Tint;     // the falling water's own colour; w: how much water (WaterfallFlow, 1 normal)
	float4 Weather;  // wkbai's weather: x frozen 0..1 (an icefall), y a flood's mud 0..1; z the tide now (m, 0 .. -range), w the sea's level
	                 // (the falls into the sea go down with it: TideFoot)
	// the scene's light on the white water (WhiteWaterLight: the sky's and the sun's or the moon's,
	// about 1 by day, 1 without the weather): at night the foam had glowed white in the dark (the
	// user's play test of 3 Player Fallen City, 2026-11-28)
	float4 Light;
	// the shadows on the white water, as the rivers' rapids take them (the terrain renderer's
	// water): the static shadow map's (ShadowMatrix, world -> its clip space; Shade.x on), the
	// terrain's own (traced along the light through the height grid, Shade.z on, Shade.w the map's
	// edge in tiles, Grid its last vertex indices), the clouds' (CloudShadow), weighed by how much
	// direct light there is (Shade.y: the glints' light, the sun's or the moon's)
	matrix ShadowMatrix;
	float4 Shade;
	float4 Grid;
};

// A point at the sea's level (a fall's foot into the sea) lowered with the tide: the falls had
// stood on the high water's level over the fallen sea, the user's play test 9 of 17.9,
// 2026-12-01: "Waterfalls do not adjust for tides"
float3 TideFoot(float3 p) { return p + float3(0, Weather.z * (1 - saturate(abs(p.y - Weather.w) / 0.5)), 0); }

Texture2D<float> heightTexture; // the terrain's vertex heights (DiligentEnhancedTerrainRenderer's)
Texture2D shadowTexture;        // the static shadow map
SamplerComparisonState shadowSampler;
Texture2D sceneTexture;        // the frame behind the water (refraction, from High)
Texture2D<float> depthTexture; // its depth (soft particles)
SamplerState sLinear;

)---" WKB_FOG_AMOUNT_HLSL R"---(

// The HDR look (RenderSettings::hdrLook): a filmic curve on the graded colour instead of clipping
// each channel at 1 (a channel over 1 cut off alone lost the colour's hue and saturation). The
// curve runs on the brightest channel and the others are scaled with it (the hue kept), in the
// display's own values (the scene is shaded and authored in them): a power toe under 0.2, a
// straight middle through mid-grey (0.46) with the contrast HdrContrast gives (slope 1.4 in
// bright daylight at the default; 1 at night and under heavy cloud, where the grade stays as it
// was), and from 0.75 an exponential shoulder that reaches white smoothly (1.0 -> 0.96 in full sun).
// (Slope 1.12 was hardly different from the composite's old S-curve, 1.5 began to clip the sand.) Near white the colour
// goes on towards white (the highlights' desaturation, as on film and in the eye). Off: the
// clipping as before. (wkbai's own curve, no outside code.)
float LookCurve(float m, float s)
{
	const float P = 0.46, X0 = 0.2, X1 = 0.75;
	if (m < X0) {
		const float y0 = P + s * (X0 - P);
		return y0 * pow(m / X0, s * X0 / y0);
	}
	if (m < X1)
		return P + s * (m - P);
	const float y1 = P + s * (X1 - P);
	return 1 - (1 - y1) * exp(-(m - X1) * s / (1 - y1));
}
float3 LookColour(float3 c)
{
	if (HdrLook <= 0)
		return saturate(c);
	c = max(c, 0);
	// (the HDR pipeline, HdrLook 2: into the float target as it is, the curve in the composite)
	if (HdrLook > 1.5)
		return c;
	const float m = max(c.r, max(c.g, c.b));
	if (m < 1e-5)
		return 0;
	const float y = LookCurve(m, 1 + 0.4 * HdrContrast);
	const float3 r = c * (y / m);
	const float t = saturate((y - 0.88) / 0.12);
	return lerp(r, y.xxx, t * t * 0.7);
}

float3 GradeColour(float3 c)
{
	c *= Grade.x;
	c = lerp(dot(c, float3(0.299, 0.587, 0.114)).xxx, c, Grade.w);
	return LookColour((c - 0.5) * Grade.z + 0.5 + Grade.y);
}

// Linear lighting (RenderSettings::linearLighting, HdrLook 3), as the models'
// (DiligentEnhancedSceneRenderer): Lin a display value to linear light, Unlin back; both nothing
// without it
bool LinearLight()
{
	return HdrLook > 2.5;
}
float3 Lin(float3 c)
{
	return LinearLight() ? sign(c) * pow(abs(c), 2.2) : c;
}
float3 Unlin(float3 c)
{
	return LinearLight() ? sign(c) * pow(abs(c), 1 / 2.2) : c;
}

float Hash(float2 p)
{
	p = frac(p * float2(123.34, 456.21));
	p += dot(p, p + 45.32);
	return frac(p.x * p.y);
}

float Noise(float2 p)
{
	float2 i = floor(p), f = frac(p);
	float2 u = f * f * (3 - 2 * f);
	return lerp(lerp(Hash(i), Hash(i + float2(1, 0)), u.x), lerp(Hash(i + float2(0, 1)), Hash(i + float2(1, 1)), u.x), u.y);
}

float Fbm(float2 p, int octaves)
{
	float sum = 0, amp = 0.5, norm = 0;
	[loop] for (int i = 0; i < octaves; i++) {
		sum += Noise(p) * amp;
		norm += amp;
		p = p * 2.03 + float2(17.1, 5.7);
		amp *= 0.5;
	}
	return sum / norm;
}

struct FALL_OUTPUT
{
	float4 Pos : SV_POSITION;
	float3 World : TEXCOORD0;
	float3 Normal : NORMAL;
	float4 A : TEXCOORD1; // sheet: along the edge, along the fall (units), fall 0-1, distance to the run's ends
	                      // foam: along the run from its middle, out from the foot, half length, radius
	float4 B : TEXCOORD2; // the drop's height, the sheet's fade at the run's ends (foam: a seed), the fall's direction (x, z)
	float Fog : FOG;
};

FALL_OUTPUT VS_Fall(float3 Pos : ATTRIB0, float3 Normal : ATTRIB1, float4 A : ATTRIB2, float4 B : ATTRIB3)
{
	FALL_OUTPUT o;
	// Ultra: the sheet sways a little, more lower down
	if (Params.y >= 5)
		Pos += Normal * (Noise(float2(A.x * 0.45, A.y * 0.25 - Params.x * 1.8)) - 0.5) * 0.3 * A.z;
	Pos = TideFoot(Pos);
	// (drawn 0.3 units nearer the eye than it lies: where the sheet lies flat over the rim, the drawn
	// ground's small bumps between its vertices had stood through it, sand-coloured spots in the
	// falling water, the user's play test 18 of 17.9, 2026-12-15: "Waterfall artifacts")
	o.Pos = mul(float4(Pos + normalize(FogCamera.xyz - Pos) * 0.3, 1), Transform);
	o.World = Pos;
	o.Normal = Normal;
	o.A = A;
	o.B = B;
	o.Fog = FogAmount(Pos, distance(Pos, FogCamera.xyz));
	return o;
}

FALL_OUTPUT VS_Foam(float3 Pos : ATTRIB0, float3 Normal : ATTRIB1, float4 A : ATTRIB2, float4 B : ATTRIB3)
{
	FALL_OUTPUT o;
	Pos = TideFoot(Pos);
	o.Pos = mul(float4(Pos, 1), Transform);
	o.World = Pos;
	o.Normal = Normal;
	o.A = A;
	o.B = B;
	o.Fog = FogAmount(Pos, distance(Pos, FogCamera.xyz));
	return o;
}

float GridH(int2 g)
{
	return heightTexture.Load(int3(clamp(g, int2(0, 0), (int2)Grid.xy), 0));
}

float GroundAt(float2 xz)
{
	float2 g = xz / 5 + Shade.w;
	int2 i = (int2)floor(g);
	float2 f = g - i;
	return lerp(lerp(GridH(i), GridH(i + int2(1, 0)), f.x), lerp(GridH(i + int2(0, 1)), GridH(i + int2(1, 1)), f.x), f.y);
}

// the light reaching p past the terrain: a ray towards the light through the height grid, in
// steps growing from 4 m out (to the far hills), soft by the distance. (From a metre out, the
// grid's straight tiles, metres off the drawn ground down a cliff the sheet hugs, had shadowed
// every sheet all day: its own cliff in the way)
float TerrainSun(float3 p)
{
	if (Shade.z == 0)
		return 1;
	const float3 l = normalize(Sun.xyz);
	float lit = 1, t = 4.0;
	[loop] for (int i = 0; i < 28; i++) {
		const float3 q = p + l * t;
		lit = min(lit, saturate((q.y - GroundAt(q.xz) + 0.5 + 0.02 * t) / (0.06 * t) + 0.5));
		t += 0.8 + t * 0.12;
	}
	return lit;
}

// the static shadow map (the buildings' and the trees'), four samples a unit apart as the water's
float MapSun(float3 p)
{
	if (Shade.x == 0)
		return 1;
	float lit = 0;
	const float2 o[4] = { float2(0.7, 0.3), float2(-0.7, -0.3), float2(-0.3, 0.7), float2(0.3, -0.7) };
	[unroll] for (int k = 0; k < 4; k++) {
		float4 sp = mul(float4(p.x + o[k].x, p.y, p.z + o[k].y, 1), ShadowMatrix);
		float2 uv = sp.xy * float2(0.5, -0.5) + 0.5;
		lit += (all(uv >= 0) && all(uv <= 1) && sp.z <= 1) ? shadowTexture.SampleCmpLevelZero(shadowSampler, uv, sp.z) : 1;
	}
	return lit * 0.25;
}

// The shadows on white water: the same as the rivers' rapids take on the terrain renderer's water
// (the clouds' times a third of the light left in the scene's shadows, by as much direct light as
// there is, half of it on the white): the sheet had stayed all white where the stream above it lay
// in the hill's shadow, the user's play test 18 of 17.9, 2026-12-13: "Rapids take much better
// influence from shadows while waterfall takes none". x: on the white, y: the direct light seen
float2 WhiteWaterShade(float3 p)
{
	const float sunSeen = TerrainSun(p) * MapSun(p);
	float cloud = (CloudSun.w > 0 ? CloudShadow(p) : 1) * lerp(0.35, 1, sunSeen);
	cloud = lerp(1, cloud, lerp(0.3, 1, saturate(Shade.y)));
	return float2(lerp(1, cloud, 0.5), sunSeen);
}

// White water's own colour, lit only by Light (WhiteWaterLight: the sky's and the sun's or the
// moon's light, the same for the sheet, the cascades, the foam at the foot and the rapids on the
// rivers). Not by the side it faces: a sheet facing the low sun had glowed pink at dusk, black at
// night, beside the rapids' grey, the user's play test 18 of 17.9, 2026-12-13: "The waterfall
// white should always match the rapids color"
float3 FoamColour()
{
	return float3(0.92, 0.95, 0.97);
}

// the falling water's strands at (along the edge, the fall's own time): broad curtains, strands and
// a fine fizz, 0 to 1
float Strands(float u, float T, int octaves)
{
	const float warp = (Noise(float2(u * 0.35 + 2.1, T * 0.7)) - 0.5) * 1.2;
	float n = Fbm(float2(u * 0.6 + warp, T * 2.2), octaves) * 0.52 + Fbm(float2(u * 1.9 + warp * 2 + 7.1, T * 5.5), octaves) * 0.33 + Noise(float2(u * 5.0 + 3.3, T * 16.0)) * 0.15;
	return saturate((n - 0.5) * 1.6 + 0.5);
}

float4 PS_Fall(FALL_OUTPUT input) : SV_Target
{
	const float q = Params.y, t = Params.x;
	const float u = input.A.x, v = input.A.y, fall = input.A.z, side = input.A.w;
	const int octaves = q >= 5 ? 4 : q >= 4 ? 3 : 2;
	// The strands laid out by the time the water has been falling at each point, from 3 units a second
	// over the rim (so v = 3 T + g T^2 / 2), and carried down by the clock: everything in the sheet
	// speeds up and draws out as it falls, as falling water does, and nothing in it shears. Two
	// layers scrolled at a fixed speed each had slid over each other as a flat pale sheet (the user,
	// 2026-12-22: "Waterfalls still need some love").
	const float T = (sqrt(9.0 + 19.6 * max(v, 0)) - 3.0) / 9.8 - t;
	const float strands = Strands(u, T, octaves);
	const float slow = strands, fast = strands;
	// (their relief: how the sheet's thickness changes across it, lit from the sun's side, the
	// hollows between the strands darker)
	const float uSide = dot(abs(input.B.wz), Sun.xz) >= 0 ? 0.22 : -0.22;
	const float relief = q >= 4 ? Strands(u + uSide, T, octaves) - strands : 0;
	// how far it has fallen: the water turns white within about 4 units of falling, whatever the
	// fall's height, and whitest at the foot
	// (white within about 2.5 units: a fall in the sun had stayed a grey-blue glassy sheet, the
	// user's play test 7 of 17.9, 2026-11-29: "Why is this waterfall blue/grey in direct sunlight??")
	const float aerated = saturate(max(fall * input.B.x / 2.5, (fall - 0.6) * 3.0));
	const float n = strands;
	// foam: little on the glassy rim, more as it falls, white at the foot
	// (white strands with clearer, darker water between them all the way down: from a third of the
	// way it had been one even white)
	float foam = saturate((n - lerp(0.58, 0.12, aerated)) * lerp(3.0, 1.8, aerated)) + saturate((fall - 0.85) * 5.0) * 0.35;
	foam = saturate(foam * saturate(v - 5.0));
	// thinning raggedly at the run's ends, fading in on the upper water
	float alpha = lerp(0.45, 0.85, aerated) + foam * 0.3;
	alpha *= saturate(side / input.B.y + (n - 0.5) * 1.4 - 0.1);
	// (where the sheet still lies about flat over the cliff's top tile, the water on to the rim:
	// glassy and faded in over 2 units there, the pool above had seemed to end a tile short of the
	// fall's edge, bare ground between, the user's play test 13 of 17.9, 2026-12-05: "The
	// waterfall shader needs to close this gap somehow")
	const float lying = saturate((abs(normalize(input.Normal).y) - 0.55) * 3.0);
	// (in streaks, white where they rise, the water between them clearer: all glassy and at 0.9 there,
	// the sheet over the rim had read as a dark slab jutting out over the cliff, the user's play test 17
	// of 17.9, 2026-12-08: "the sheet at its top")
	const float rimStreak = Fbm(float2(u * 2.1 + 1.3, (v - t * 3.0) * 0.35), octaves);
	alpha = max(alpha, lerp(0.45, 0.85, saturate((rimStreak - 0.35) * 2.5)) * lying * saturate(side / input.B.y * 2));
	foam = max(foam, saturate((rimStreak - 0.48) * 3.0) * 0.75 * lying * saturate(v - 0.6));
	// (the stream's rapids carried on over the rim: white streaks running down with the water from
	// the sheet's top, thinning out as it whitens further down, and its top edge ragged along them;
	// a glassy band with a straight bright top between the stream's white water and the white fall
	// had changed at one hard line, the user's play test 18 of 17.9, 2026-12-13: "make the river
	// blend into the rapids texture right before a waterfall and then into the waterfall texture")
	const float overRim = Fbm(float2(u * 1.6 + 4.2, (v - t * 6.0) * 0.3), octaves);
	const float rimBand = 1 - smoothstep(6.5, 11.5, v);
	foam = max(foam, smoothstep(0.36, 0.6, overRim) * 0.9 * rimBand);
	alpha = max(alpha, lerp(0.55, 0.9, saturate((overRim - 0.4) * 2.5)) * rimBand * saturate(side / input.B.y * 2));
	alpha *= saturate((v - 0.3 + (overRim - 0.5) * 3.0) / lerp(2.5, 4.0, lying));
	// from High the falling water tears into strands lower down
	if (q >= 4)
		alpha *= lerp(1, saturate(strands * 2.6 - 0.15), saturate(aerated * 1.4 - 0.25) * (q >= 5 ? 0.75 : 0.5));
	// the weather's flow: little water left falls as a few thin strands; a flood falls white
	const float flow = Tint.w;
	if (flow < 1)
		alpha *= saturate((Fbm(float2(u * 2.7 + 9.1, (v - t * 4.0) * 0.05), 2) - 0.62 + flow * 0.62) * 4.0) * saturate(flow * 2.5);
	// (and none in a hard drought, the river's own trickle running down the rock alone: the strands
	// had stood as white lines on the wall beside it, the user's play test 18 of 17.9, 2026-12-13)
	alpha *= smoothstep(0.36, 0.6, flow);
	foam = saturate(foam * (0.6 + 0.4 * flow) + saturate(flow - 1) * 0.5 * n);
	alpha = alpha * (0.85 + 0.15 * flow) + foam * saturate(flow - 1) * 0.3;
	float3 nn = normalize(input.Normal);
	float3 view = normalize(FogCamera.xyz - input.World);
	if (dot(nn, view) < 0)
		nn = -nn;
	// the water's own colour, lit by the scene's light (Light); what is seen through it is lit
	// already (multiplied by the light again, the sheet had gone grey-blue in the sun)
	float3 water = Tint.rgb * (0.6 + 0.45 * saturate(dot(nn, Sun.xyz))) * Light.rgb;
	if (Params.z != 0) {
		// what is behind, bent by the streaks and tinted, through the clear water
		float2 suv = input.Pos.xy * Screen.xy + (float2(slow, fast) - 0.5) * 0.035;
		water = lerp(sceneTexture.Sample(sLinear, suv).rgb * Tint.rgb * 1.8, water, 0.65);
	}
	// the sky (the fog's colour) mirrored in the glassy water, more at grazing angles
	float fresnel = 0.25 + 0.6 * pow(1 - saturate(dot(nn, view)), 3);
	// (the live sky along the reflected view with the physical sky, else the fog's colour)
	float3 skySeen = FogSky[48].w != 0 ? SkyReflect(reflect(-view, nn)) : FogColor.rgb;
	// (the sky mirrored no darker than the lit water's own 0.7: falling water scatters the light it
	// gets; mirroring the night's black sky, a flood's fall had stood as a black slab beside the
	// moonlit cliff, 3 Player Fallen City at night, 2026-12-12; by day the sky is the brighter)
	// (linear lighting: the water's light and the sky's it mirrors summed in linear light)
	water = Unlin(lerp(Lin(water), Lin(max(skySeen, water * 0.7)), fresnel * (1 - aerated * 0.7)));
	water = lerp(water, float3(0.42, 0.38, 0.24) * (0.6 + 0.45 * saturate(dot(nn, Sun.xyz))) * Light.rgb, Weather.y * 0.85);
	// the foam: white in the white water's light, as the rapids'
	float3 foamLit = FoamColour() * lerp(1, float3(0.9, 0.85, 0.72), Weather.y) * Light.rgb;
	const float2 shade = WhiteWaterShade(input.World);
	// (the strands' relief and thickness in the white: its mean stays the rapids' white)
	foamLit *= lerp(1, clamp(0.8 + 0.34 * strands - relief * 1.5, 0.6, 1.1), saturate(aerated * 1.5));
	float3 c = lerp(water, foamLit, foam) * shade.x;
	if (Grid.w > 0) // (tests: WKB_FALLS_SHADE: the light seen past the terrain in red, the shade in green, the shadow map's light in blue)
		return float4(TerrainSun(input.World), shade.x, MapSun(input.World), 1);
	// the sun's glint on the glassy water near the rim
	float3 h = normalize(view + Sun.xyz);
	// (not along the rim's bend in its first units: a bright straight line across the sheet's top)
	c += pow(saturate(dot(nn, h)), 48) * 0.45 * (1 - foam) * saturate(1 - fall * 2) * saturate((v - 4.5) / 2.0) * Light.rgb * shade.y;
	// an icefall: the frozen sheet pale blue-white, streaked (icicles), solid, a hard glint
	if (Weather.x > 0) {
		float icicle = Fbm(float2(u * 2.2, v * 0.12), 2);
		float3 ice = float3(0.78, 0.88, 0.95) * (0.7 + 0.4 * saturate(dot(nn, Sun.xyz))) * (0.8 + 0.35 * icicle);
		ice += pow(saturate(dot(nn, h)), 24) * 0.4;
		c = lerp(c, ice * Light.rgb, Weather.x);
		alpha = lerp(alpha, saturate(0.75 + icicle * 0.25) * saturate(side / input.B.y + 0.3) * saturate((v - 2.7) / 2.0), Weather.x);
	}
	c = lerp(c, FogTint(input.World), input.Fog);
	return float4(GradeColour(c), saturate(alpha));
}

// A cascade over the ground (painted rivers): white water carried downhill. The noise moves along
// the flow in two phases blended in turn (so it never stretches), each smeared a little along the
// flow into streaks; the water is clear where it runs slowly and foams where it is steep.
float CascadeNoise(float2 p, float2 dir, float shift, int octaves)
{
	float2 q = p - dir * shift;
	return (Fbm(q, octaves) + Fbm(q - dir * 0.45, octaves) + Fbm(q - dir * 0.9, octaves)) / 3;
}

float4 PS_Cascade(FALL_OUTPUT input) : SV_Target
{
	const float q = Params.y, t = Params.x;
	const float fall = input.A.z, side = input.A.w;
	const int octaves = q >= 5 ? 4 : q >= 4 ? 3 : 2;
	float2 dir = input.B.zw;
	dir = dot(dir, dir) > 1e-4 ? normalize(dir) : float2(1, 0);
	// The noise in the flow's own frame (across, down), drawn out three times along it into
	// streaks and scrolled down at one speed (the technique of the usual waterfall shaders, the
	// user's pick, 2026-11-29; written here, no code taken). It had moved at a speed by the slope
	// in two phases: speeds that change from place to place shear the noise in every cycle, and
	// the rapids had shown circles, "not some indication of flow" (play test 6 of 17.9). A second,
	// finer layer runs faster, as the chop on the streaks.
	const float speed = 6.0; // units per second
	float2 across = float2(-dir.y, dir.x);
	float2 p = input.World.xz * 0.9;
	float2 fq = float2(dot(p, across), dot(p, dir));
	float n = Fbm(float2(fq.x, (fq.y - t * speed * 0.9) * 0.33), octaves) * 0.7
		+ Fbm(float2(fq.x * 1.7 + 5.3, (fq.y - t * speed * 1.3) * 0.6), octaves) * 0.3;
	n = saturate((n - 0.5) * 1.5 + 0.5);
	const float flow = Tint.w;
	float foam = saturate((n - lerp(0.62, 0.28, fall) + (flow - 1) * 0.15) * 3.0);
	float alpha = (0.3 + 0.25 * fall + foam * 0.55) * saturate(side / input.B.y + (n - 0.5) * 1.2 - 0.1);
	// little water: a thin trickle down the middle of the channel; a flood: fuller
	alpha *= flow < 1 ? saturate((n - 0.7 + flow * 0.7) * 3.0) * saturate(flow * 2.5) : 1 + (flow - 1) * 0.3;
	float3 nn = normalize(input.Normal);
	float3 view = normalize(FogCamera.xyz - input.World);
	float3 water = Tint.rgb * (0.6 + 0.45 * saturate(dot(nn, Sun.xyz)));
	if (Params.z != 0) {
		float2 suv = input.Pos.xy * Screen.xy + (n - 0.5) * 0.008;
		water = lerp(sceneTexture.Sample(sLinear, suv).rgb * Tint.rgb * 1.8, water, 0.5);
	}
	water = lerp(water, float3(0.42, 0.38, 0.24) * (0.6 + 0.45 * saturate(dot(nn, Sun.xyz))), Weather.y * 0.85);
	float3 c = lerp(water, FoamColour() * lerp(1, float3(0.9, 0.85, 0.72), Weather.y), foam);
	float3 h = normalize(view + Sun.xyz);
	c += pow(saturate(dot(nn, h)), 48) * 0.3 * (1 - foam);
	if (Weather.x > 0) { // frozen over: ice on the rocks
		float3 ice = float3(0.8, 0.88, 0.94) * (0.72 + 0.35 * saturate(dot(nn, Sun.xyz)) + 0.2 * n);
		c = lerp(c, ice, Weather.x);
		alpha = lerp(alpha, saturate(0.55 + n * 0.4) * saturate(side / input.B.y + 0.2), Weather.x);
	}
	c *= Light.rgb * WhiteWaterShade(input.World).x;
	c = lerp(c, FogTint(input.World), input.Fog);
	return float4(GradeColour(c), saturate(alpha));
}

float4 PS_Foam(FALL_OUTPUT input) : SV_Target
{
	const float q = Params.y, t = Params.x;
	const float s = input.A.x, w = input.A.y, halfLength = input.A.z, radius = input.A.w;
	// the distance from the foot (behind it, against the cliff, the foam ends sooner)
	float2 d = float2(max(abs(s) - halfLength, 0), w > 0 ? w : -w * 2.5);
	float dist = length(d);
	float r = dist / radius;
	if (r >= 1)
		discard;
	const int octaves = q >= 5 ? 4 : 3;
	float2 away = input.B.zw;
	float churn = Fbm(input.World.xz * 1.1 - away * t * 1.2, octaves);
	float fine = Noise(input.World.xz * 3.3 + float2(t * 0.9, -t * 0.6));
	float foam = saturate(churn * 1.9 - r * 1.3 - 0.05) * (0.55 + 0.6 * fine);
	// ripples spreading out from the foot
	if (q >= 4) {
		float ring = pow(saturate(sin(dist * 2.2 - t * 3.0) * 0.5 + 0.5), 6) * (1 - r) * (0.4 + churn);
		foam = max(foam, ring * (q >= 5 ? 0.85 : 0.5));
	}
	foam *= saturate((1 - r) * 3);
	// the weather's flow: hardly any foam from a trickle, more from a flood
	foam *= saturate(Tint.w * 1.2) * (1 + saturate(Tint.w - 1) * 0.5) * (1 - Weather.x);
	float3 c = lerp(FoamColour() * Light.rgb * WhiteWaterShade(input.World).x, FogTint(input.World), input.Fog);
	return float4(GradeColour(c), saturate(foam * 0.8));
}

struct PART_OUTPUT
{
	float4 Pos : SV_POSITION;
	float3 World : TEXCOORD0;
	float2 Corner : TEXCOORD1;
	float4 Look : TEXCOORD2; // alpha, kind (0 mist, 1 spray), the lower water's level, size
	float ViewZ : TEXCOORD3;
	float Fog : FOG;
};

PART_OUTPUT VS_Particle(float4 Base : ATTRIB0, float4 Dir : ATTRIB1, uint id : SV_VertexID)
{
	const float seed = Base.w, kind = Dir.w, drop = Dir.z;
	const float2 d = Dir.xy, across = float2(-d.y, d.x);
	const float r1 = frac(seed * 13.17), r2 = frac(seed * 71.31), r3 = frac(seed * 191.7), r4 = frac(seed * 317.3);
	const float life = kind == 0 ? 3.0 + r1 * 2.5 : 0.7 + r1 * 0.6;
	const float age = frac(Params.x / life + seed * 7.31);
	const float tt = age * life;
	const float scale = clamp(sqrt(drop / 4), 0.6, 2.0);
	float3 pos = TideFoot(Base.xyz);
	float size, alpha;
	if (kind == 0) {
		// mist: rising and spreading slowly, growing, fading in and out
		float3 vel = float3(d.x, 0, d.y) * (0.4 + r3) * scale + float3(across.x, 0, across.y) * (r4 - 0.5) * 0.8
			+ float3(0, (0.35 + r2 * 0.8) * scale, 0);
		pos += vel * tt;
		size = (1.0 + age * 3.5) * scale;
		alpha = sin(age * 3.14159) * 0.2;
	}
	else {
		// spray: thrown up and out from the foot, falling back
		float3 vel = float3(d.x, 0, d.y) * (0.8 + r3 * 2.6) * scale + float3(across.x, 0, across.y) * (r4 - 0.5) * 2.5
			+ float3(0, (1.6 + r2 * 3.2) * scale, 0);
		pos += vel * tt + float3(0, -4.9, 0) * tt * tt;
		size = (0.16 + r2 * 0.22) * (1 + age) * scale;
		alpha = (1 - age) * 0.75;
	}
	// the weather's flow: less mist and spray from a trickle, more (and larger) from a flood
	alpha *= clamp(Tint.w, 0.05, 1.8);
	size *= 0.75 + 0.25 * clamp(Tint.w, 0.1, 2.0);
	float2 c = float2((id & 1) ? 1 : -1, (id & 2) ? 1 : -1);
	float3 world = pos + (CamRight.xyz * c.x + CamUp.xyz * c.y) * size;
	PART_OUTPUT o;
	o.Pos = mul(float4(world, 1), Transform);
	o.World = world;
	o.Corner = c;
	o.Look = float4(alpha, kind, Base.y, size);
	o.ViewZ = o.Pos.w;
	o.Fog = FogAmount(world, distance(world, FogCamera.xyz));
	return o;
}

float4 PS_Particle(PART_OUTPUT input) : SV_Target
{
	float r2 = dot(input.Corner, input.Corner);
	if (r2 >= 1)
		discard;
	float a = input.Look.x * (1 - r2) * (1 - r2);
	if (input.Look.y == 0) // mist: wispy
		a *= 0.4 + 1.2 * Noise(input.Corner * 1.7 + input.World.xz * 0.15 + Params.x * 0.2);
	// cut at the lower water's surface, softly
	a *= saturate((input.World.y - input.Look.z) / max(input.Look.w * 0.35, 0.15));
	// softened where it meets the ground and the models
	if (Params.w != 0) {
		float depth = depthTexture.Load(int3(input.Pos.xy, 0));
		float sceneZ = Screen.w / (depth - Screen.z);
		a *= saturate((sceneZ - input.ViewZ) / max(input.Look.w * 0.6, 0.3));
	}
	float light = 0.75 + 0.3 * saturate(Sun.y);
	float3 c = (input.Look.y == 0 ? float3(0.86, 0.9, 0.93) : float3(0.95, 0.97, 1.0)) * light;
	c *= Light.rgb;
	c = lerp(c, FogTint(input.World), input.Fog);
	return float4(GradeColour(c), saturate(a));
}
)---";

namespace {
	struct FallVertex {
		Vector3 pos, normal;
		float a[4], b[4];
	};
	struct Particle {
		float base[4]; // position (at the lower water), seed
		float dir[4];  // fall direction x, z, drop, kind
	};
}

float RenderTideAt(int tx, int tz); // DiligentEnhancedTerrainRenderer.cpp

struct DiligentWaterfalls::Impl {
	DiligentGfx* gfx;
	const Terrain* terrain;
	std::vector<Waterfall> falls;
	float seaLevel = -1e30f; // the sea's level (the lowest water on the map's border; TideFoot)
	std::vector<std::pair<int, int>> seaFeet; // the tiles where falls into the sea land (TideFoot by the tide there)
	RefCntAutoPtr<IPipelineResourceSignature> signature;
	RefCntAutoPtr<IShaderResourceBinding> binding;
	RefCntAutoPtr<IPipelineState> fallPipeline, foamPipeline, cascadePipeline, particlePipeline;
	RefCntAutoPtr<IBuffer> buffer, vertices, indices, particles;
	// the index buffer: the sheets, the foam, the cascades
	uint32_t fallIndexCount = 0, foamIndexFirst = 0, foamIndexCount = 0, cascadeIndexFirst = 0, cascadeIndexCount = 0;
	uint32_t mistCount = 0, sprayCount = 0; // the particles: mist first, then spray
	ITextureView* boundScene = nullptr;
	ITextureView* boundDepth = nullptr;
	ITextureView* boundHeights = nullptr; // (WhiteWaterShade's)
	ITextureView* boundShadow = nullptr;
	bool heightsSet = false, shadowSet = false;

	void build();
};

std::vector<WaterfallSoundSpot> g_waterfallSoundSpots;

void DiligentWaterfalls::Impl::build()
{
	seaFeet.clear();
	falls = FindWaterfalls(terrain);
	g_waterfallSoundSpots.clear();
	// a spot per foot, merged with one within 25 units (a river's cascades run over many tiles):
	// the strengths added, the spot at the strongest foot (an average of feet round a bend could
	// lie inside the cliff)
	auto addSound = [](const Vector3& at, float strength, bool cascade, float dirX, float dirZ) {
		for (WaterfallSoundSpot& s : g_waterfallSoundSpots)
			if (s.cascade == cascade && (s.pos - at).sqlen3() < 25.0f * 25.0f) {
				s.strength += strength;
				if (strength > s.peak) {
					s.pos = at;
					s.dirX = dirX;
					s.dirZ = dirZ;
					s.peak = strength;
				}
				return;
			}
		g_waterfallSoundSpots.push_back({ at, strength, cascade, dirX, dirZ, strength });
	};
	std::vector<FallVertex> verts;
	std::vector<uint32_t> fallIndices, foamIndices, cascadeIndices;
	std::vector<Particle> mist, spray;
	std::mt19937 rng(12345);
	std::uniform_real_distribution<float> uni(0.0f, 1.0f);
	float totalLength = 0;
	// at the foot of a fall: the foam on the lower water (a patch around the line from start along
	// 'along' for 'length' units, 'impact' units out in the direction of the fall) and the mist and
	// spray, more for higher falls
	auto emitFoot = [&](Vector3 start, Vector3 along, float ddx, float ddz, float length, float impact, float bottom, float drop, bool foam, float maxRadius = 9.0f) {
		if (foam) {
			const float radius = std::min(std::clamp(2.5f + 0.3f * drop, 3.0f, 9.0f), maxRadius);
			if (const char* fa = std::getenv("WKB_FOAM_AT")) { // (tests: "x0 z0 x1 z1", the foam patches there)
				float a0, b0, a1, b1;
				if (sscanf(fa, "%f %f %f %f", &a0, &b0, &a1, &b1) == 4 && start.x >= a0 && start.x <= a1 && start.z >= b0 && start.z <= b1)
					printf("FOAM at %.1f %.1f along (%.0f %.0f) out (%.0f %.0f) length %.1f impact %.1f radius %.1f y %.2f drop %.1f\n", start.x, start.z, along.x, along.z, ddx, ddz, length, impact, radius, bottom, drop);
			}
			const uint32_t f0 = (uint32_t)verts.size();
			for (int k = 0; k < 4; k++) {
				const float s = (k & 1) ? length + radius : -radius, out = (k & 2) ? radius : -1.5f;
				FallVertex v;
				v.pos = Vector3(start.x + along.x * s + ddx * (impact + out), bottom + 0.05f, start.z + along.z * s + ddz * (impact + out));
				v.normal = Vector3(0, 1, 0);
				const float a[4] = { s - length * 0.5f, out, length * 0.5f, radius }, b[4] = { drop, uni(rng), ddx, ddz };
				std::copy_n(a, 4, v.a);
				std::copy_n(b, 4, v.b);
				verts.push_back(v);
			}
			foamIndices.insert(foamIndices.end(), { f0, f0 + 1, f0 + 2, f0 + 2, f0 + 1, f0 + 3 });
		}
		const float amount = length * std::clamp(drop / 5.0f, 0.5f, 2.0f);
		auto emit = [&](std::vector<Particle>& list, int count, float kind) {
			for (int i = 0; i < count; i++) {
				const float s = uni(rng) * length, out = impact + uni(rng) * 1.0f - 0.3f;
				Particle p = { { start.x + along.x * s + ddx * out, bottom, start.z + along.z * s + ddz * out, uni(rng) },
					{ ddx, ddz, drop, kind } };
				list.push_back(p);
			}
		};
		emit(mist, std::max(2, (int)(amount * 0.6f)), 0.0f);
		emit(spray, std::max(4, (int)(amount * 1.6f)), 1.0f);
	};
	for (const Waterfall& w : falls) {
		const float ddx = (float)w.dx, ddz = (float)w.dz;
		const Vector3 along = w.dx != 0 ? Vector3(0, 0, 1) : Vector3(1, 0, 0);
		const float length = w.edges * TILE;
		const float drop = std::max(w.top[0], w.lip[0]) - w.bottom;
		float impactSum = 0;
		// the sheet: per corner its profile, resampled to the same number of points
		const uint32_t firstVertex = (uint32_t)verts.size();
		// in columns half a tile apart (a fall one tile wide still has a middle where it is opaque)
		const int perCorner = FALL_SEGMENTS + 2, columns = 2 * w.edges;
		const float fadeWidth = std::min(2.5f, length * 0.4f);
		for (int c = 0; c <= columns; c++) {
			const Vector3 corner(w.x0 + along.x * c * TILE * 0.5f, 0, w.z0 + along.z * c * TILE * 0.5f);
			const int c0 = c / 2, c1 = (c + 1) / 2;
			const float level = (w.top[c0] + w.top[c1]) * 0.5f, lip = (w.lip[c0] + w.lip[c1]) * 0.5f;
			const float top = std::max(level, lip) + 0.08f;
			// the ground under the column and a quarter tile to either side of it, out to the
			// columns beside it (a bulge of the cliff between two columns had poked through the
			// sheet, the user's play test 4 of 17.9, 2026-11-29: "Waterfall not covering cliff")
			auto groundAcross = [&](float t) {
				const float px = corner.x + ddx * t, pz = corner.z + ddz * t;
				return std::max({ GroundTop(terrain, px, pz), GroundTop(terrain, px - along.x * 1.25f, pz - along.z * 1.25f),
					GroundTop(terrain, px + along.x * 1.25f, pz + along.z * 1.25f) });
			};
			// over a ridge beyond the rim: the water runs up to its crest and falls from there
			float crestT = 0.0f, crestY = top;
			for (float t = 0.1f; t < w.reach + TILE * 0.5f; t += 0.1f) {
				const float y = groundAcross(t) + CLEARANCE;
				if (y > crestY) {
					crestY = y;
					crestT = t;
				}
			}
			// the fall from the rim: (distance out, height) every 0.1 units, down under its foot's level
			// (the tide takes the foot down with the sea, TideFoot)
			const float end = w.bottom - 0.3f;
			std::vector<std::pair<float, float>> path = { { 0.0f, top } };
			for (float t = 0.1f;; t += 0.1f) {
				const float ground = groundAcross(t);
				const float free = t < crestT ? top + (crestY - top) * t / crestT : crestY - FALL_CURVE * (t - crestT) * (t - crestT);
				float y = std::max(free, ground + CLEARANCE);
				if (y <= end || t > w.reach + 15.0f) {
					path.push_back({ t, end });
					break;
				}
				// (it ends where it lands on ground that no longer falls away, near the foot: run on
				// along a ledge at the sea's level under the cliff, it had lain on it as a slab out to
				// 15 units, the user's play test 16 of 17.9, 2026-12-07: "ledges at the foot, a shadow
				// slab")
				// (but not on a dry shelf at the cliff's foot, over the lower water: there it runs on
				// over the ground as white water until it reaches the pool, else the shelf, 0.6 to 0.9 m
				// over the pool below the stream's fall in 3 Player Fallen City, had lain bare between
				// the sheet's foot and the water, the user's play test 18 of 17.9, 2026-12-13: "Why is
				// there still a gap below the waterfall?")
				if (free < ground + CLEARANCE && t > crestT + 0.5f && y < w.bottom + 2.0f && ground - groundAcross(t + 0.5f) < 0.25f
					&& (ground < w.bottom + 0.3f || t > w.reach + 10.0f)) {
					path.push_back({ t, std::min(y - 0.3f, ground) });
					break;
				}
				path.push_back({ t, y });
			}
			impactSum += path.back().first;
			if (std::getenv("WKB_FALLS")) { // (shots: where each column of a sheet ends)
				const float te = path.back().first;
				printf("Waterfall column %.1f %.1f: crest %.1f at %.1f, ends %.1f out at %.2f (ground %.2f, bottom %.2f, reach %.0f)\n",
					corner.x, corner.z, crestY, crestT, te, path.back().second, groundAcross(te), w.bottom, w.reach);
			}
			std::vector<float> arc(path.size(), 0.0f);
			for (size_t i = 1; i < path.size(); i++)
				arc[i] = arc[i - 1] + std::hypot(path[i].first - path[i - 1].first, path[i].second - path[i - 1].second);
			auto pointAt = [&](float s, float& out, float& y, float& tdh, float& ty) {
				size_t i = 1;
				while (i + 1 < path.size() && arc[i] < s)
					i++;
				const float seg = std::max(arc[i] - arc[i - 1], 1e-5f);
				const float f = std::clamp((s - arc[i - 1]) / seg, 0.0f, 1.0f);
				out = path[i - 1].first + (path[i].first - path[i - 1].first) * f;
				y = path[i - 1].second + (path[i].second - path[i - 1].second) * f;
				tdh = (path[i].first - path[i - 1].first) / seg;
				ty = (path[i].second - path[i - 1].second) / seg;
			};
			const float u = w.dx != 0 ? corner.z : corner.x;
			const float side = std::min(c, columns - c) * TILE * 0.5f;
			// on the upper water, then the fall
			FallVertex start;
			// (level with the rim, over the stream's surface: rising from the water's level to it, the
			// stream's surface, rapids-rough and over the level near the lip, had cut the sheet's start
			// at one hard V-shaped line, the user's play test 18 of 17.9, 2026-12-13)
			// (and over a sloped stream rising away from the lip: at its surface a tile up)
			float startY = top + 0.05f;
			{
				const int lx = (int)std::lround(corner.x / TILE) + (int)terrain->edge, lz = (int)std::lround(corner.z / TILE) + (int)terrain->edge;
				const float upA = terrain->slopedSurfaceAt(lx - w.dx, lz - w.dz);
				if (upA != Terrain::NO_SLOPED_SURFACE && upA > top)
					startY = std::max(startY, upA + 0.15f);
			}
			start.pos = Vector3(corner.x - ddx * APPROACH, startY, corner.z - ddz * APPROACH);
			start.normal = Vector3(0, 1, 0);
			const float startA[4] = { u, 0.0f, 0.0f, side }, startB[4] = { drop, fadeWidth, ddx, ddz };
			std::copy_n(startA, 4, start.a);
			std::copy_n(startB, 4, start.b);
			verts.push_back(start);
			const float approachLength = APPROACH;
			for (int i = 0; i <= FALL_SEGMENTS; i++) {
				const float s = arc.back() * i / FALL_SEGMENTS;
				float out, y, tdh, ty;
				pointAt(s, out, y, tdh, ty);
				if (i == 0) { // leaving the rim level
					tdh = 1.0f;
					ty = 0.0f;
				}
				FallVertex v;
				v.pos = Vector3(corner.x + ddx * out, y, corner.z + ddz * out);
				v.normal = Vector3(ddx * -ty, tdh, ddz * -ty);
				const float a[4] = { u, approachLength + s, std::clamp((crestY - y) / std::max(crestY - w.bottom, 0.1f), 0.0f, 1.0f), side };
				std::copy_n(a, 4, v.a);
				std::copy_n(startB, 4, v.b);
				verts.push_back(v);
			}
		}
		for (int c = 0; c < columns; c++)
			for (int i = 0; i + 1 < perCorner; i++) {
				const uint32_t a = firstVertex + c * perCorner + i, b = a + perCorner;
				fallIndices.insert(fallIndices.end(), { a, b, a + 1, a + 1, b, b + 1 });
			}

		emitFoot(Vector3(w.x0, 0, w.z0), along, ddx, ddz, length, impactSum / (columns + 1), w.bottom, drop, w.intoWater);
		if (std::abs(w.bottom - seaLevel) < 0.5f) {
			const float impact = impactSum / (columns + 1);
			const float fx = w.x0 + along.x * length * 0.5f + ddx * impact, fz = w.z0 + along.z * length * 0.5f + ddz * impact;
			seaFeet.push_back({ (int)std::floor(fx / TILE) + (int)terrain->edge, (int)std::floor(fz / TILE) + (int)terrain->edge });
		}
		{
			const float impact = impactSum / (columns + 1);
			addSound(Vector3(w.x0 + along.x * length * 0.5f + ddx * impact, w.bottom, w.z0 + along.z * length * 0.5f + ddz * impact),
				drop * length / 25.0f, false, ddx, ddz);
		}
		totalLength += length;
	}

	// Painted rivers (the map's river textures; most of the original's rivers are only these)
	// running down steep ground: cascades over the ground. The tiles drawn are the steep river
	// tiles and the river tiles around them, in 4 x 4 pieces each, a little above both the flat and
	// the tessellated (smooth) ground; opaque at the corners of steep tiles inside the river,
	// fading out towards its banks and where it runs gently again.
	size_t cascadeTiles = 0;
	{
		const int W = terrain->width, H = terrain->height;
		std::vector<int8_t> kind(W * H, 0); // 0 none, 1 river bank (a transition texture), 2 river
		std::vector<float> tileDrop(W * H, 0.0f);
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				const TerrainTile* t = terrain->getTile(x, z);
				const float hs[4] = { terrain->getVertex(x, z), terrain->getVertex(x + 1, z), terrain->getVertex(x, z + 1), terrain->getVertex(x + 1, z + 1) };
				const float hi = *std::max_element(hs, hs + 4), lo = *std::min_element(hs, hs + 4);
				tileDrop[z * W + x] = hi - lo;
				if (!t->texture || !t->texture->grp || (t->fullOfWater && t->waterLevel >= hi - 0.1f))
					continue; // under a lake
				std::string name = t->texture->grp->name;
				std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return (char)std::toupper(c); });
				if (name.find("RIVER") == std::string::npos && name.find("STREAM") == std::string::npos && name.find("WATERFALL") == std::string::npos)
					continue;
				kind[z * W + x] = name.find('-') == std::string::npos ? 2 : 1;
			}
		// None on a map with sloped rivers (Terrain::slopedSurface: a map folder's waterways): its
		// rivers' water is their own surface, with its own rapids, and its painted river ground is
		// their bed and banks (the river-bed rule, its band as wide as the author makes it). The
		// painted tiles beside them had cascaded white water over the dry banks, and with a wide
		// bed band in flat stepped sheets 20-40 m out over them (the user's play tests of 3 Player
		// Fallen City, 2026-11-28: "What is this?", "ragged edges everywhere"). The painted
		// cascades are the original maps' rivers, which are only painted.
		if (!terrain->slopedSurface.empty()) {
			size_t cleared = 0;
			for (int i = 0; i < W * H; i++)
				if (kind[i]) {
					kind[i] = 0;
					cleared++;
				}
			if (cleared)
				printf("Waterfalls: %zu painted river tiles left to the sloped rivers (no painted cascades)\n", cleared);
		}
		auto at = [&](const std::vector<int8_t>& v, int x, int z) { return (x < 0 || z < 0 || x >= W || z >= H) ? (int8_t)0 : v[z * W + x]; };
		std::vector<int8_t> steep(W * H, 0);
		for (int i = 0; i < W * H; i++) // (not where it is in the water itself: a lake's sloping bed)
			steep[i] = kind[i] && tileDrop[i] >= CASCADE_DROP && !terrain->getTile(i % W, i / W)->fullOfWater;
		// Only where water comes from: a painted river is wet from a lake or river as high as it
		// (its water spilling in) down along the painted channel, each tile no higher than the
		// wet one before it (+0.5). Painted river texture without water above it (on hillsides,
		// a river's steep banks falling from dry land into it) stays dry.
		{
			static const int EDGES[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
			auto top = [&](int x, int z) {
				return std::max({ terrain->getVertex(x, z), terrain->getVertex(x + 1, z), terrain->getVertex(x, z + 1), terrain->getVertex(x + 1, z + 1) });
			};
			std::vector<int8_t> wet(W * H, 0);
			std::vector<int> queue;
			for (int i = 0; i < W * H; i++) {
				if (!kind[i])
					continue;
				const int x = i % W, z = i / W;
				for (int d = 0; d < 4 && !wet[i]; d++) {
					const TerrainTile* u = terrain->getTile(x + EDGES[d][0], z + EDGES[d][1]);
					if (u && u->fullOfWater && !u->slopedWater && u->waterLevel >= top(x, z) - 0.5f) {
						wet[i] = 1;
						queue.push_back(i);
					}
				}
			}
			for (size_t qi = 0; qi < queue.size(); qi++) {
				const int x = queue[qi] % W, z = queue[qi] / W;
				const float from = top(x, z);
				for (int d = 0; d < 4; d++) {
					const int ax = x + EDGES[d][0], az = z + EDGES[d][1];
					if (at(kind, ax, az) && !wet[az * W + ax] && top(ax, az) <= from + 0.5f) {
						wet[az * W + ax] = 1;
						queue.push_back(az * W + ax);
					}
				}
			}
			size_t dry = 0;
			for (int i = 0; i < W * H; i++) {
				dry += steep[i] && !wet[i];
				steep[i] = steep[i] && wet[i];
			}
			printf("Waterfalls: %zu steep river tiles without water above them left dry\n", dry);
			// none found where the map's water design turns that off
			if (terrain->waterDesign && !terrain->waterDesign->autoWaterfalls)
				std::fill(steep.begin(), steep.end(), (int8_t)0);
		}
		// a corner is opaque where all four tiles around it are river and one of them is steep
		auto cornerOpacity = [&](int cx, int cz) {
			bool anySteep = false;
			for (int dz = -1; dz <= 0; dz++)
				for (int dx = -1; dx <= 0; dx++) {
					if (!at(kind, cx + dx, cz + dz))
						return 0.0f;
					anySteep = anySteep || at(steep, cx + dx, cz + dz);
				}
			return anySteep ? 1.0f : 0.0f;
		};
		// the surface: a little above the ground, however it is drawn
		auto surface = [&](float wx, float wz) { return GroundTop(terrain, wx, wz) + 0.2f; };
		constexpr int PIECES = 4;
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				if (!kind[z * W + x])
					continue;
				bool near = false;
				for (int dz = -1; dz <= 1 && !near; dz++)
					for (int dx = -1; dx <= 1 && !near; dx++)
						near = at(steep, x + dx, z + dz) != 0;
				if (!near)
					continue;
				cascadeTiles++;
				const float o[4] = { cornerOpacity(x, z), cornerOpacity(x + 1, z), cornerOpacity(x, z + 1), cornerOpacity(x + 1, z + 1) };
				const float lx = (x - terrain->edge) * TILE, lz = (z - terrain->edge) * TILE;
				const uint32_t first = (uint32_t)verts.size();
				for (int j = 0; j <= PIECES; j++)
					for (int i = 0; i <= PIECES; i++) {
						const float fu = (float)i / PIECES, fv = (float)j / PIECES;
						const float wx = lx + fu * TILE, wz = lz + fv * TILE;
						const float y = surface(wx, wz);
						// downhill, and how steep
						const float gx = (terrain->getHeight(wx + 0.75f, wz) - terrain->getHeight(wx - 0.75f, wz)) / 1.5f;
						const float gz = (terrain->getHeight(wx, wz + 0.75f) - terrain->getHeight(wx, wz - 0.75f)) / 1.5f;
						const float slope = std::sqrt(gx * gx + gz * gz);
						const float dx = slope > 1e-4f ? -gx / slope : 1.0f, dz = slope > 1e-4f ? -gz / slope : 0.0f;
						const float opacity = (o[0] * (1 - fu) + o[1] * fu) * (1 - fv) + (o[2] * (1 - fu) + o[3] * fu) * fv;
						FallVertex v;
						v.pos = Vector3(wx, y, wz);
						v.normal = Vector3(-gx, 1.0f, -gz).normal();
						// across the flow, down the flow (by the height lost), how steep, opacity
						const float a[4] = { wx * -dz + wz * dx, (300.0f - y) * 1.2f + 3.0f, std::clamp((slope - 0.35f) / 0.8f, 0.0f, 1.0f), opacity * 2.5f };
						const float b[4] = { slope * TILE, 2.5f, dx, dz };
						std::copy_n(a, 4, v.a);
						std::copy_n(b, 4, v.b);
						verts.push_back(v);
					}
				for (int j = 0; j < PIECES; j++)
					for (int i = 0; i < PIECES; i++) {
						const uint32_t a = first + j * (PIECES + 1) + i, c = a + PIECES + 1;
						cascadeIndices.insert(cascadeIndices.end(), { a, c, a + 1, a + 1, c, c + 1 });
					}
			}
		// the foot of each steep tile whose downhill neighbour is gentle river or water: mist and
		// spray there, foam where it is water
		int feet = 0;
		static const int DIRS4[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				if (!steep[z * W + x])
					continue;
				// the lowest of the four neighbours across the tile's edges
				int best = -1;
				float bestH = 1e9f;
				for (int d = 0; d < 4; d++) {
					const int dx = DIRS4[d][0], dz = DIRS4[d][1];
					const float h = (dx != 0) ? (terrain->getVertex(x + (dx > 0), z) + terrain->getVertex(x + (dx > 0), z + 1))
						: (terrain->getVertex(x, z + (dz > 0)) + terrain->getVertex(x + 1, z + (dz > 0)));
					if (h < bestH) {
						bestH = h;
						best = d;
					}
				}
				const int dx = DIRS4[best][0], dz = DIRS4[best][1];
				const TerrainTile* n = terrain->getTile(x + dx, z + dz);
				if (!n || at(steep, x + dx, z + dz))
					continue;
				const bool water = n->fullOfWater && n->waterLevel > bestH * 0.5f - 0.5f;
				if (!water && !at(kind, x + dx, z + dz))
					continue;
				const float edgeX = (x - terrain->edge + (dx > 0 ? 1 : 0)) * TILE, edgeZ = (z - terrain->edge + (dz > 0 ? 1 : 0)) * TILE;
				const Vector3 start = dx != 0 ? Vector3(edgeX, 0, (z - terrain->edge) * TILE) : Vector3((x - terrain->edge) * TILE, 0, edgeZ);
				const Vector3 along = dx != 0 ? Vector3(0, 0, 1) : Vector3(1, 0, 0);
				const float footY = water ? n->waterLevel : bestH * 0.5f + 0.2f;
				emitFoot(start, along, (float)dx, (float)dz, TILE, 0.5f, footY, tileDrop[z * W + x], water);
				addSound(Vector3(start.x + along.x * TILE * 0.5f, footY, start.z + along.z * TILE * 0.5f), tileDrop[z * W + x] * TILE / 25.0f, true, (float)dx, (float)dz);
				if (feet++ < 16)
					printf("  cascade foot at %.0f, %.0f (%.1f high), falling (%d, %d) into %s\n", start.x, start.z, footY, dx, dz, water ? "water" : "river");
			}
	}
	// Sloped rivers' rapids and cascades: white water over their surface where it runs steeply
	// (PS_Cascade, as the painted rivers'), on the rapid tiles and the river tiles around them,
	// fading towards the banks and where it runs gently again; at the foot of a rapid stretch,
	// where it runs into gentle water, foam, mist, spray and the cascades' sound
	size_t rapidTiles = 0;
	const DrawnWaterCorners drawnCorners(terrain, falls); // as the water quads (DiligentEnhancedTerrainRenderer)
	{
		const int W = terrain->width, H = terrain->height;
		std::vector<float> rapids((size_t)W * H, 0.0f);
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++)
				rapids[(size_t)z * W + x] = SlopedRapids(terrain, x, z);
		auto rapidAt = [&](int x, int z) { return (x < 0 || z < 0 || x >= W || z >= H) ? 0.0f : rapids[(size_t)z * W + x]; };
		auto sloped = [&](int x, int z) { const TerrainTile* t = terrain->getTile(x, z); return t && t->slopedWater; };
		// the white water's share per tile, softened over the water (two passes of a 3 x 3 box:
		// the share of the most rapid tile round each corner, cut to nothing wherever one of them
		// was not a sloped tile, had left a gentle or level tile in a rapid stream as a sharp-edged
		// octagon without white water, the user's play test 5 of 17.9, 2026-11-29: "triangle shapes")
		std::vector<float> share = rapids;
		for (int pass = 0; pass < 2; pass++) {
			const std::vector<float> prev = share;
			for (int z = 0; z < H; z++)
				for (int x = 0; x < W; x++) {
					if (!terrain->getTile(x, z)->fullOfWater)
						continue;
					float sum = 0;
					int n = 0;
					for (int dz = -1; dz <= 1; dz++)
						for (int dx = -1; dx <= 1; dx++) {
							const TerrainTile* t = terrain->getTile(x + dx, z + dz);
							if (!t || !t->fullOfWater)
								continue;
							sum += prev[(size_t)(z + dz) * W + x + dx];
							n++;
						}
					share[(size_t)z * W + x] = sum / n;
				}
		}
		// a corner: the mean share of the water tiles round it (none beside dry ground: the white
		// water fades out towards the banks)
		auto cornerOpacity = [&](int cx, int cz) {
			float r = 0;
			for (int dz = -1; dz <= 0; dz++)
				for (int dx = -1; dx <= 0; dx++) {
					const TerrainTile* t = terrain->getTile(cx + dx, cz + dz);
					if (!t || !t->fullOfWater)
						return 0.0f;
					r += share[(size_t)(cz + dz) * W + cx + dx];
				}
			return r * 0.25f;
		};
		auto surfaceAt = [&](float wx, float wz) {
			const float fx = wx / TILE + terrain->edge, fz = wz / TILE + terrain->edge;
			const int ix = std::clamp((int)std::floor(fx), 0, W - 1), iz = std::clamp((int)std::floor(fz), 0, H - 1);
			return terrain->waterSurfaceAt(wx, wz, terrain->getTile(ix, iz));
		};
		constexpr int PIECES = 4;
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				// (the water tiles round the rapids too, gentle or level ones among them: the film
				// fades over them instead of ending at their edges)
				if (!terrain->getTile(x, z)->fullOfWater || (!sloped(x, z) && share[(size_t)z * W + x] < 0.02f))
					continue;
				bool near = false;
				for (int dz = -1; dz <= 1 && !near; dz++)
					for (int dx = -1; dx <= 1 && !near; dx++)
						near = rapidAt(x + dx, z + dz) > 0.0f;
				if (!near)
					continue;
				rapidTiles++;
				// No film over the sloped rivers any more: their water draws its own rapids (streaks
				// in the flow's frame, white where it is steep: PS_LakeHigh), and the film over it,
				// its edges cut by its opacity's contours, had drawn thin bright outlines across the
				// stream (play test 6 of 17.9, 2026-11-29). Their feet keep the foam, mist and spray.
				constexpr bool SLOPED_FILM = false;
				if (!SLOPED_FILM)
					continue;
				const float o[4] = { cornerOpacity(x, z), cornerOpacity(x + 1, z), cornerOpacity(x, z + 1), cornerOpacity(x + 1, z + 1) };
				const float lx = (x - terrain->edge) * TILE, lz = (z - terrain->edge) * TILE;
				const uint32_t first = (uint32_t)verts.size();
				// the water quad's corners as drawn (DrawnWaterCorners; its triangles 0-3-1 and 1-3-2):
				// on the river's own surface function the film had dipped under the drawn water round
				// a corner set higher, an octagon without white water (play test 5 of 17.9)
				const float wc[4] = { drawnCorners.corner(x, z, x, z), drawnCorners.corner(x, z, x + 1, z),
					drawnCorners.corner(x, z, x + 1, z + 1), drawnCorners.corner(x, z, x, z + 1) };
				for (int j = 0; j <= PIECES; j++)
					for (int i = 0; i <= PIECES; i++) {
						const float fu = (float)i / PIECES, fv = (float)j / PIECES;
						// (a hair inside the tile: its own surface, not the next one's)
						const float wx = lx + std::clamp(fu, 0.001f, 0.999f) * TILE, wz = lz + std::clamp(fv, 0.001f, 0.999f) * TILE;
						const float drawn = fu + fv <= 1.0f ? wc[0] + (wc[1] - wc[0]) * fu + (wc[3] - wc[0]) * fv
							: wc[2] + (wc[3] - wc[2]) * (1 - fu) + (wc[1] - wc[2]) * (1 - fv);
						// (on the drawn water alone: each tile's own surface steps at its edges, and the
						// film had cracked along every tile row, light bands across the stream, play
						// test 6 of 17.9)
						const float y = drawn + 0.04f;
						const float gx = (surfaceAt(wx + 0.75f, wz) - surfaceAt(wx - 0.75f, wz)) / 1.5f;
						const float gz = (surfaceAt(wx, wz + 0.75f) - surfaceAt(wx, wz - 0.75f)) / 1.5f;
						const float slope = std::sqrt(gx * gx + gz * gz);
						const float dx = slope > 1e-4f ? -gx / slope : 1.0f, dz = slope > 1e-4f ? -gz / slope : 0.0f;
						const float opacity = (o[0] * (1 - fu) + o[1] * fu) * (1 - fv) + (o[2] * (1 - fu) + o[3] * fu) * fv;
						FallVertex v;
						v.pos = Vector3(lx + fu * TILE, y, lz + fv * TILE);
						v.normal = Vector3(-gx, 1.0f, -gz).normal();
						// (opacity below 0 towards the river's edge: the noise never shows the tiles' outline)
						const float a[4] = { wx * -dz + wz * dx, (300.0f - y) * 1.2f + 3.0f, std::clamp((slope - 0.12f) / 0.6f, 0.0f, 1.0f), (opacity * 1.6f - 0.6f) * 2.5f };
						const float b[4] = { slope * TILE, 2.5f, dx, dz };
						std::copy_n(a, 4, v.a);
						std::copy_n(b, 4, v.b);
						verts.push_back(v);
					}
				for (int j = 0; j < PIECES; j++)
					for (int i = 0; i < PIECES; i++) {
						const uint32_t a = first + j * (PIECES + 1) + i, c = a + PIECES + 1;
						cascadeIndices.insert(cascadeIndices.end(), { a, c, a + 1, a + 1, c, c + 1 });
					}
			}
		// the feet: a rapid tile whose downstream neighbour runs gently (or is a lake)
		int feet = 0;
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				int dx, dz;
				if (rapidAt(x, z) < 0.5f || !SlopedAxis(terrain, x, z, dx, dz))
					continue;
				const TerrainTile* t = terrain->getTile(x, z);
				const TerrainTile* n = terrain->getTile(x + dx, z + dz);
				if (!n || !n->fullOfWater || (n->slopedWater && rapidAt(x + dx, z + dz) >= 0.35f))
					continue;
				// the drop of the stretch above (up to 6 tiles of it)
				float topLevel = t->waterLevel;
				for (int k = 1; k <= 6; k++) {
					const TerrainTile* u = terrain->getTile(x - dx * k, z - dz * k);
					if (!u || !u->slopedWater || rapidAt(x - dx * k, z - dz * k) < 0.35f)
						break;
					topLevel = u->waterLevel;
				}
				const float drop = std::max(topLevel - n->waterLevel, 0.5f);
				const float edgeX = (x - terrain->edge + (dx > 0 ? 1 : 0)) * TILE, edgeZ = (z - terrain->edge + (dz > 0 ? 1 : 0)) * TILE;
				const Vector3 start = dx != 0 ? Vector3(edgeX, 0, (z - terrain->edge) * TILE) : Vector3((x - terrain->edge) * TILE, 0, edgeZ);
				const Vector3 along = dx != 0 ? Vector3(0, 0, 1) : Vector3(1, 0, 0);
				const float footY = terrain->waterSurfaceAt(start.x + along.x * TILE * 0.5f + dx * 2.5f, start.z + along.z * TILE * 0.5f + dz * 2.5f, n);
				// (its foam within the stream: 3 units and more out past the tile's sides, it had lain over
				// the banks beside, cut off by them in straight lines, a white slab across a stream's mouth,
				// the user's play test 16 of 17.9, 2026-12-07; and from 0.5 units past the foot's edge: on
				// it, the rapids' surface above, higher, had cut it off along a straight line)
				// (half a tile in from an end beside no water across the stream: there it lay over the bank)
				Vector3 footStart = start;
				float footLength = TILE;
				{
					const int ax = dz != 0 ? 1 : 0, az = dx != 0 ? 1 : 0;
					const TerrainTile* lo = terrain->getTile(x - ax, z - az);
					const TerrainTile* hi = terrain->getTile(x + ax, z + az);
					if (!lo || !lo->fullOfWater) {
						footStart = Vector3(footStart.x + along.x * TILE * 0.5f, 0, footStart.z + along.z * TILE * 0.5f);
						footLength -= TILE * 0.5f;
					}
					if (!hi || !hi->fullOfWater)
						footLength -= TILE * 0.5f;
				}
				if (footLength > 0.1f)
					emitFoot(footStart, along, (float)dx, (float)dz, footLength, 2.0f, footY, std::min(drop, 6.0f), true, 1.5f);
				addSound(Vector3(start.x + along.x * TILE * 0.5f, footY, start.z + along.z * TILE * 0.5f), std::min(drop, 6.0f) * TILE / 25.0f, true, (float)dx, (float)dz);
				if (feet++ < 8)
					printf("  rapids foot at %.0f, %.0f (%.1f high, %.1f below the stretch above)\n", start.x, start.z, footY, drop);
			}
		if (rapidTiles)
			printf("Waterfalls: rapids on %zu sloped river tiles, %d feet\n", rapidTiles, feet);
	}
	cascadeTiles += rapidTiles;
	// the sound spots out in the open: stepped out from the cliff along the fall until the ground
	// there is no higher than the foot's water (the cliff's tiles reach out under the foot), then
	// 1.5 m above the ground or the water, whichever is higher
	for (WaterfallSoundSpot& s : g_waterfallSoundSpots) {
		const float footY = s.pos.y;
		Vector3 at = s.pos;
		for (float out = 0.0f; out <= 3.0f * TILE; out += 1.0f) {
			const Vector3 p(s.pos.x + s.dirX * out, footY, s.pos.z + s.dirZ * out);
			if (GroundTop(terrain, p.x, p.z) <= footY + 0.5f) {
				at = p;
				break;
			}
		}
		at.y = std::max(footY, GroundTop(terrain, at.x, at.z)) + 1.5f;
		if (&s - g_waterfallSoundSpots.data() < 12)
			printf("  fall sound at %.0f, %.0f: foot %.1f, ground %.1f, heard at %.1f, %.1f out (%s, strength %.2f)\n", at.x, at.z, footY,
				GroundTop(terrain, at.x, at.z), at.y, std::hypot(at.x - s.pos.x, at.z - s.pos.z), s.cascade ? "cascade" : "fall", s.strength);
		s.pos = at;
	}
	// at most so many: a random part of each (any first part of them is spread evenly, so the
	// lower qualities draw the first few)
	std::shuffle(mist.begin(), mist.end(), rng);
	std::shuffle(spray.begin(), spray.end(), rng);
	mist.resize(std::min(mist.size(), (size_t)4000));
	spray.resize(std::min(spray.size(), (size_t)12000));
	mistCount = (uint32_t)mist.size();
	sprayCount = (uint32_t)spray.size();
	std::vector<Particle> allParticles = std::move(mist);
	allParticles.insert(allParticles.end(), spray.begin(), spray.end());

	fallIndexCount = (uint32_t)fallIndices.size();
	foamIndexFirst = fallIndexCount;
	foamIndexCount = (uint32_t)foamIndices.size();
	fallIndices.insert(fallIndices.end(), foamIndices.begin(), foamIndices.end());
	cascadeIndexFirst = (uint32_t)fallIndices.size();
	cascadeIndexCount = (uint32_t)cascadeIndices.size();
	fallIndices.insert(fallIndices.end(), cascadeIndices.begin(), cascadeIndices.end());
	vertices.Release();
	indices.Release();
	particles.Release();
	if (verts.empty()) {
		printf("Waterfalls: none\n");
		return;
	}
	auto makeBuffer = [&](const char* name, const void* data, size_t size, BIND_FLAGS bind, RefCntAutoPtr<IBuffer>& out) {
		BufferDesc desc;
		desc.Name = name;
		desc.Size = size;
		desc.BindFlags = bind;
		desc.Usage = USAGE_IMMUTABLE;
		BufferData init{ data, desc.Size };
		gfx->device->CreateBuffer(desc, &init, &out);
	};
	makeBuffer("Waterfall vertices", verts.data(), verts.size() * sizeof(FallVertex), BIND_VERTEX_BUFFER, vertices);
	makeBuffer("Waterfall indices", fallIndices.data(), fallIndices.size() * sizeof(uint32_t), BIND_INDEX_BUFFER, indices);
	if (!allParticles.empty())
		makeBuffer("Waterfall particles", allParticles.data(), allParticles.size() * sizeof(Particle), BIND_VERTEX_BUFFER, particles);
	printf("Waterfalls: %zu, %.0f units long; cascades on %zu river tiles; %u mist and %u spray particles\n", falls.size(), totalLength,
		cascadeTiles, mistCount, sprayCount);
	for (size_t i = 0; i < std::min(falls.size(), (size_t)16); i++) {
		const Waterfall& w = falls[i];
		printf("  at %.0f, %.0f falling (%d, %d): %d tiles wide, %.1f down to %.1f\n", w.x0, w.z0, w.dx, w.dz, w.edges,
			std::max(w.top[0], w.lip[0]) - w.bottom, w.bottom);
	}
}

DiligentWaterfalls::DiligentWaterfalls(DiligentGfx* gfx, const Terrain* terrain)
{
	_impl = new Impl;
	_impl->gfx = gfx;
	_impl->terrain = terrain;
	IRenderDevice* device = gfx->device;

	BufferDesc cb;
	cb.Name = "Waterfalls";
	cb.Size = 224;
	cb.BindFlags = BIND_UNIFORM_BUFFER;
	cb.Usage = USAGE_DYNAMIC;
	cb.CPUAccessFlags = CPU_ACCESS_WRITE;
	device->CreateBuffer(cb, nullptr, &_impl->buffer);

	const SHADER_TYPE vsps = SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL;
	const PipelineResourceDesc resources[] = {
		{ vsps, "TransformBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ vsps, "FogBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ vsps, "FallBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "sceneTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "depthTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "heightTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "shadowTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "CloudBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "cloudNoise", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "cloudCoverMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "skyOccTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
	};
	SamplerDesc linear;
	linear.AddressU = linear.AddressV = linear.AddressW = TEXTURE_ADDRESS_CLAMP;
	SamplerDesc wrap;
	wrap.AddressU = wrap.AddressV = wrap.AddressW = TEXTURE_ADDRESS_WRAP;
	SamplerDesc shadowCmp;
	shadowCmp.MinFilter = shadowCmp.MagFilter = shadowCmp.MipFilter = FILTER_TYPE_COMPARISON_POINT;
	shadowCmp.ComparisonFunc = COMPARISON_FUNC_LESS_EQUAL;
	shadowCmp.AddressU = shadowCmp.AddressV = shadowCmp.AddressW = TEXTURE_ADDRESS_CLAMP;
	const ImmutableSamplerDesc samplers[] = { { SHADER_TYPE_PIXEL, "sLinear", linear }, { SHADER_TYPE_PIXEL, "shadowSampler", shadowCmp },
		{ SHADER_TYPE_PIXEL, "cloudNoiseSampler", wrap }, { SHADER_TYPE_PIXEL, "skyOccSampler", linear } };
	PipelineResourceSignatureDesc sigDesc;
	sigDesc.Name = "Waterfall resources";
	sigDesc.Resources = resources;
	sigDesc.NumResources = (Uint32)std::size(resources);
	sigDesc.ImmutableSamplers = samplers;
	sigDesc.NumImmutableSamplers = (Uint32)std::size(samplers);
	device->CreatePipelineResourceSignature(sigDesc, &_impl->signature);
	if (!_impl->signature)
		ferr("Diligent: could not create the waterfall signature.");
	for (SHADER_TYPE st : { SHADER_TYPE_VERTEX, SHADER_TYPE_PIXEL }) {
		_impl->signature->GetStaticVariableByName(st, "TransformBuffer")->Set(gfx->transformBuffer);
		_impl->signature->GetStaticVariableByName(st, "FogBuffer")->Set(gfx->fogBuffer);
		_impl->signature->GetStaticVariableByName(st, "FallBuffer")->Set(_impl->buffer);
	}
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "CloudBuffer")->Set(gfx->shadows.cloudBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudNoise")->Set(gfx->shadows.cloudNoise->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudCoverMap")->Set(gfx->shadows.cloudCoverMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "skyOccTexture")->Set(gfx->shadows.skyOcc->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->CreateShaderResourceBinding(&_impl->binding, true);

	// (the clouds' code first: CloudShadow, WhiteWaterShade)
	const std::string source = std::string(g_cloudShaderCode) + fallShaderCode;
	auto shader = [&](SHADER_TYPE type, const char* entry) {
		ShaderCreateInfo sci;
		sci.SourceLanguage = SHADER_SOURCE_LANGUAGE_HLSL;
		sci.Source = source.c_str();
		sci.SourceLength = source.size();
		sci.EntryPoint = entry;
		sci.Desc.ShaderType = type;
		sci.Desc.Name = entry;
		RefCntAutoPtr<IShader> s;
		LoadingCompilingShader(entry); // (the loading screen)
		ShaderCache::CreateShader(device, sci, &s);
		if (!s)
			ferr("Diligent: failed to compile waterfall shader %s", entry);
		return s;
	};
	GraphicsPipelineStateCreateInfo ci;
	ci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
	auto& gp = ci.GraphicsPipeline;
	gp.NumRenderTargets = 1;
	gp.RTVFormats[0] = gfx->sceneFormat; // (the scene's: RGBA16F with the HDR pipeline)
	gp.DSVFormat = gfx->swapChain->GetDesc().DepthBufferFormat;
	gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
	gp.DepthStencilDesc.DepthEnable = True;
	gp.DepthStencilDesc.DepthWriteEnable = False;
	auto& blend = gp.BlendDesc.RenderTargets[0];
	blend.BlendEnable = True;
	blend.SrcBlend = BLEND_FACTOR_SRC_ALPHA;
	blend.DestBlend = BLEND_FACTOR_INV_SRC_ALPHA;
	blend.SrcBlendAlpha = BLEND_FACTOR_ONE;
	blend.DestBlendAlpha = BLEND_FACTOR_INV_SRC_ALPHA;
	IPipelineResourceSignature* signatures[] = { _impl->signature };
	ci.ppResourceSignatures = signatures;
	ci.ResourceSignaturesCount = 1;

	const Uint32 stride = sizeof(FallVertex);
	const LayoutElement meshLayout[] = {
		LayoutElement{ 0, 0, 3, VT_FLOAT32, False, 0, stride },
		LayoutElement{ 1, 0, 3, VT_FLOAT32, False, 12, stride },
		LayoutElement{ 2, 0, 4, VT_FLOAT32, False, 24, stride },
		LayoutElement{ 3, 0, 4, VT_FLOAT32, False, 40, stride } };
	gp.InputLayout.LayoutElements = meshLayout;
	gp.InputLayout.NumElements = (Uint32)std::size(meshLayout);
	RefCntAutoPtr<IShader> fallVs = shader(SHADER_TYPE_VERTEX, "VS_Fall"), fallPs = shader(SHADER_TYPE_PIXEL, "PS_Fall");
	ci.PSODesc.Name = "Waterfall sheet";
	ci.pVS = fallVs;
	ci.pPS = fallPs;
	ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->fallPipeline);
	RefCntAutoPtr<IShader> foamVs = shader(SHADER_TYPE_VERTEX, "VS_Foam"), foamPs = shader(SHADER_TYPE_PIXEL, "PS_Foam");
	ci.PSODesc.Name = "Waterfall foam";
	ci.pVS = foamVs;
	ci.pPS = foamPs;
	ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->foamPipeline);
	RefCntAutoPtr<IShader> cascadePs = shader(SHADER_TYPE_PIXEL, "PS_Cascade");
	ci.PSODesc.Name = "Waterfall cascades";
	ci.pPS = cascadePs;
	ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->cascadePipeline);

	const Uint32 pstride = sizeof(Particle);
	const LayoutElement particleLayout[] = {
		LayoutElement{ 0, 0, 4, VT_FLOAT32, False, 0, pstride, INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
		LayoutElement{ 1, 0, 4, VT_FLOAT32, False, 16, pstride, INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 } };
	gp.InputLayout.LayoutElements = particleLayout;
	gp.InputLayout.NumElements = (Uint32)std::size(particleLayout);
	gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
	RefCntAutoPtr<IShader> partVs = shader(SHADER_TYPE_VERTEX, "VS_Particle"), partPs = shader(SHADER_TYPE_PIXEL, "PS_Particle");
	ci.PSODesc.Name = "Waterfall mist and spray";
	ci.pVS = partVs;
	ci.pPS = partPs;
	ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->particlePipeline);
	if (!_impl->fallPipeline || !_impl->foamPipeline || !_impl->cascadePipeline || !_impl->particlePipeline)
		ferr("Diligent: could not create the waterfall pipelines.");

	rebuild();
}

DiligentWaterfalls::~DiligentWaterfalls()
{
	g_waterfallSoundSpots.clear();
	// the waterfalls' sounds stop with them (the map left), and the rest of the ambience
	// (interface/AmbientAudio.cpp: it starts again with the next frame of a map)
	if (SoundPlayer::s_soundPlayer)
		SoundPlayer::s_soundPlayer->stopAmbience();
	delete _impl;
}

void DiligentWaterfalls::rebuild()
{
	// the sea's level: the lowest water on the map's border (none: no fall follows the tide)
	const Terrain* t = _impl->terrain;
	_impl->seaLevel = -1e30f;
	float low = 1e30f;
	for (int z = 0; z < (int)t->height; z++)
		for (int x = 0; x < (int)t->width; x++)
			if ((x == 0 || z == 0 || x == (int)t->width - 1 || z == (int)t->height - 1) && t->getTile(x, z)->fullOfWater)
				low = std::min(low, t->getTile(x, z)->waterLevel);
	if (low < 1e29f)
		_impl->seaLevel = low;
	_impl->build();
}

size_t DiligentWaterfalls::count() const
{
	return _impl->falls.size();
}

void DiligentWaterfalls::render(const Camera* camera, ITextureView* scene, ITextureView* depth, float glintLight)
{
	// RenderSettings::waterfalls (Off, Low to Ultra) as the water levels the shaders count in
	// (2 Low to 5 Ultra)
	const int quality = g_renderSettings.waterfalls > 0 ? g_renderSettings.waterfalls + 1 : 0;
	if (quality < 2 || !_impl->vertices)
		return;
	DiligentGfx* gfx = _impl->gfx;
	IDeviceContext* ctx = gfx->ctx;

	// what is behind the sheet only from High; the depth for the soft particles from Medium
	ITextureView* sceneView = quality >= 4 ? scene : nullptr;
	ITextureView* depthView = quality >= 3 ? depth : nullptr;
	ITextureView* white = gfx->GetTextureView(nullptr);
	if (_impl->boundScene != sceneView) {
		_impl->binding->GetVariableByName(SHADER_TYPE_PIXEL, "sceneTexture")->Set(sceneView ? sceneView : white, SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
		_impl->boundScene = sceneView;
	}
	if (_impl->boundDepth != depthView) {
		_impl->binding->GetVariableByName(SHADER_TYPE_PIXEL, "depthTexture")->Set(depthView ? depthView : white, SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
		_impl->boundDepth = depthView;
	}
	// the shadows on the white water (WhiteWaterShade): the terrain's heights from Medium, the
	// static shadow map when it was drawn in this frame
	const auto& env = gfx->shadows;
	ITextureView* heights = quality >= 3 && env.terrainHeights ? env.terrainHeights : nullptr;
	ITextureView* shadowMap = env.staticShadowValid && env.staticShadowSRV ? env.staticShadowSRV.RawPtr() : nullptr;
	if (_impl->boundHeights != heights || !_impl->heightsSet) {
		_impl->binding->GetVariableByName(SHADER_TYPE_PIXEL, "heightTexture")->Set(heights ? heights : white, SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
		_impl->boundHeights = heights;
		_impl->heightsSet = true;
	}
	if (_impl->boundShadow != (env.staticShadowSRV ? env.staticShadowSRV.RawPtr() : nullptr) || !_impl->shadowSet) {
		// (always the depth map itself when there is one: a colour texture under a comparison sampler is no valid view)
		ITextureView* sv = env.staticShadowSRV ? env.staticShadowSRV.RawPtr() : white;
		_impl->binding->GetVariableByName(SHADER_TYPE_PIXEL, "shadowTexture")->Set(sv, SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
		_impl->boundShadow = env.staticShadowSRV ? env.staticShadowSRV.RawPtr() : nullptr;
		_impl->shadowSet = true;
	}

	const Matrix& view = camera->viewMatrix;
	const Matrix& proj = camera->projMatrix;
	const Vector3 sun = _impl->terrain->sunVector.normal();
	ITexture* target = gfx->CurrentColorTarget()->GetTexture();
	const float tint[3] = { 0.42f, 0.55f, 0.58f };
	// wkbai's weather: floods swell the waterfalls, droughts nearly dry them up
	const float flow = WaterfallFlow(g_environment);
	void* mapped = nullptr;
	ctx->MapBuffer(_impl->buffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
	// the clock: the waterfalls' own with the weather on (it stops when they freeze)
	const float clock = g_environment.active ? g_environment.fallClock : (float)std::fmod(SDL_GetTicks() / 1000.0, 3600.0);
	// the scene's light on the white water, the rivers' rapids' too (WhiteWaterLight)
	float light[3];
	WhiteWaterLight(light);
	// the tide where the falls into the sea land: the lowest within two tiles of their feet (the
	// sea's level there is its region's tide times the tile's share, up to 1.6 times it on a shelf
	// or in a bay; by the region's alone, the foot had ended over the sea at low water, the user's
	// play test 17 of 17.9, 2026-12-08: "At ebb tide, the waterfall's foot still ends above the sea")
	float footTide = g_tide.on ? g_tide.level[0] : 0.0f;
	if (g_tide.on)
		for (const auto& f : _impl->seaFeet)
			for (int dz = -2; dz <= 2; dz++)
				for (int dx = -2; dx <= 2; dx++)
					footTide = std::min(footTide, RenderTideAt(f.first + dx, f.second + dz));
	const float data[32] = {
		clock, (float)quality, sceneView ? 1.0f : 0.0f, (depthView && !camera->orthoMode) ? 1.0f : 0.0f,
		sun.x, sun.y, sun.z, 0,
		view._11, view._21, view._31, 0,
		view._12, view._22, view._32, 0,
		1.0f / target->GetDesc().Width, 1.0f / target->GetDesc().Height, proj._33, proj._43,
		tint[0], tint[1], tint[2], std::max(flow, 0.05f),
		g_environment.active ? g_environment.fallsFrozen : 0.0f, g_environment.active ? g_environment.mud : 0.0f, footTide, _impl->seaLevel,
		light[0], light[1], light[2], 0,
	};
	const Matrix shadowMatrix = env.staticShadowMatrix.getTranspose();
	if (std::getenv("WKB_FALLS_SHADE")) { // (tests: the light's way and the grid, once a second)
		static Uint64 last = 0;
		if (SDL_GetTicks() - last > 1000) {
			last = SDL_GetTicks();
			printf("FALLS SHADE sun %.3f %.3f %.3f grid %d x %d edge %d heights %d map %d glint %.2f\n", sun.x, sun.y, sun.z, env.terrainGrid[0], env.terrainGrid[1], env.terrainGrid[2], heights ? 1 : 0, shadowMap ? 1 : 0, glintLight);
		}
	}
	const float shade[8] = {
		shadowMap ? 1.0f : 0.0f, glintLight, heights ? 1.0f : 0.0f, (float)env.terrainGrid[2], // (the grid's own edge: Extend map's terrain is wider than the map's)
		(float)std::max(env.terrainGrid[0] - 1, 1), (float)std::max(env.terrainGrid[1] - 1, 1), 0, std::getenv("WKB_FALLS_SHADE") ? 1.0f : 0.0f,
	};
	memcpy(mapped, data, sizeof(data));
	memcpy((char*)mapped + sizeof(data), &shadowMatrix, sizeof(Matrix));
	memcpy((char*)mapped + sizeof(data) + sizeof(Matrix), shade, sizeof(shade));
	ctx->UnmapBuffer(_impl->buffer, MAP_WRITE);

	IBuffer* vb = _impl->vertices;
	const Uint64 offset = 0;
	ctx->SetVertexBuffers(0, 1, &vb, &offset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
	ctx->SetIndexBuffer(_impl->indices, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	// the cascades over the ground, then the foam on the lower water (from Medium), under the sheet
	// (tests: WKB_FALLS_SKIP with c, f, s leaves out the cascades, the foam, the sheets)
	static const std::string skip = std::getenv("WKB_FALLS_SKIP") ? std::getenv("WKB_FALLS_SKIP") : "";
	if (_impl->cascadeIndexCount && skip.find('c') == std::string::npos) {
		ctx->SetPipelineState(_impl->cascadePipeline);
		ctx->CommitShaderResources(_impl->binding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		DrawIndexedAttribs draw{ _impl->cascadeIndexCount, VT_UINT32, DRAW_FLAG_VERIFY_ALL };
		draw.FirstIndexLocation = _impl->cascadeIndexFirst;
		ctx->DrawIndexed(draw);
	}
	if (quality >= 3 && _impl->foamIndexCount && skip.find('f') == std::string::npos) {
		ctx->SetPipelineState(_impl->foamPipeline);
		ctx->CommitShaderResources(_impl->binding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		DrawIndexedAttribs draw{ _impl->foamIndexCount, VT_UINT32, DRAW_FLAG_VERIFY_ALL };
		draw.FirstIndexLocation = _impl->foamIndexFirst;
		ctx->DrawIndexed(draw);
	}
	if (_impl->fallIndexCount && skip.find('s') == std::string::npos) {
		ctx->SetPipelineState(_impl->fallPipeline);
		ctx->CommitShaderResources(_impl->binding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->DrawIndexed(DrawIndexedAttribs{ _impl->fallIndexCount, VT_UINT32, DRAW_FLAG_VERIFY_ALL });
	}

	// mist from Medium, spray from High: a part of them by the quality
	const float mistShare = quality >= 5 ? 1.0f : quality == 4 ? 0.6f : quality == 3 ? 0.3f : 0.0f;
	const float sprayShare = quality >= 5 ? 1.0f : quality == 4 ? 0.35f : 0.0f;
	const uint32_t mist = (uint32_t)(_impl->mistCount * mistShare), spray = (uint32_t)(_impl->sprayCount * sprayShare);
	if (_impl->particles && (mist || spray) && flow > 0.12f) {
		ctx->SetPipelineState(_impl->particlePipeline);
		IBuffer* pb = _impl->particles;
		ctx->SetVertexBuffers(0, 1, &pb, &offset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
		ctx->CommitShaderResources(_impl->binding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		auto drawRange = [&](uint32_t first, uint32_t count) {
			if (!count)
				return;
			DrawAttribs draw;
			draw.NumVertices = 4;
			draw.NumInstances = count;
			draw.FirstInstanceLocation = first;
			draw.Flags = DRAW_FLAG_VERIFY_ALL;
			ctx->Draw(draw);
		};
		drawRange(0, mist);
		drawRange(_impl->mistCount, spray);
	}
}
