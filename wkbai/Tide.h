// wkbai - ebb and tide (wkbai's own; off by default)
// Licensed under the GNU General Public License 3
//
// The open sea rises and falls twice a game day, by the moon (docs/engine/tides.md in the RE
// repository). Its level is one function of the game time and the settings, without random
// numbers: the server and every client work it out alike, so it is in no message and no save
// (the settings are). The map's own sea level (the BCM's water) is spring high water: the tide
// only lowers the sea, by up to its range, and never floods the land.
//
//   shape(t) = (cos(4 pi (d - moon - lag)) + S2 cos(4 pi (d - lag))) / (1 + S2) / 2 - 0.5
//
// d the game's days so far (the clock's, whether or not day and night are shown), moon the moon's
// phase (EnvironmentSettings::moonAge: the moon the sky draws), lag the region's time of high
// water (0-1 of a half day), S2 the sun's tide against the moon's (0.46, the real ratio). At new
// and full moon the two are in step: springs, from 0 (high water) down to -1; at the quarters
// they work against each other: neaps, from -0.315 to -0.685 (37 % of the range). The level at a
// tile: its region's spring range times its factor times the shape (metres, 0 down to -range).
//
// The ranges by sea region (BuildTideMap): the water design's sea regions (WaterDesign::seas),
// the open sea only (OpenSeaTiles: no lakes, no rivers). Each region's spring range is 1.5 m on
// an open coast, less in an enclosed sea (little of it along the map's edge, down to 0.25 m);
// each tile's factor more on a shallow shelf (up to x1.6) and in a bay (far from the open edge,
// up to x1.4), smoothed, at most 3 m in all; up an estuary (river and lake water at the sea's
// level joined to it) it fades out over TIDE_ESTUARY_TILES, and only so far as the
// channel's bed lets the water fall: never below TIDE_ESTUARY_KEEP over the bed, and no further
// up than where the bed lies too high for any fall. Fading over 12 tiles alone, the tide had
// drained rivers to their beds and lowered a lake, the user's play test 14 of 17.9, 2026-12-06:
// "Why is the tide effecting lake/river water??? Stop that!"; over 2 tiles, the rivers had
// ended in pools short of the sea at low water, the last tiles dry. The settings' tideRange (map.json's
// environment.tides.range) sets the open coast's range for every region, tideRange0-7 one
// region's; tideLag, tideLag0-7 the time of high water.

#pragma once

#include <cstdint>
#include <memory>
#include <vector>

struct Terrain;
struct EnvironmentSettings;

constexpr int TIDE_REGIONS = 8;
constexpr float TIDE_S2 = 0.46f;              // the sun's half-day tide against the moon's
constexpr float TIDE_OPEN_RANGE = 1.5f;       // an open coast's spring range (m)
constexpr float TIDE_ENCLOSED_RANGE = 0.25f;  // an enclosed sea's
constexpr float TIDE_MOST_RANGE = 3.0f;
constexpr float TIDE_ESTUARY_TILES = 12.0f;
constexpr float TIDE_ESTUARY_KEEP = 0.4f;    // the least water an estuary keeps over its bed at low water (m)
// the tide's own sea (BuildTideMap): open sea at least TIDE_SEA_CORE tiles from land, and the
// sea within TIDE_SEA_BAND tiles of it; the open sea's narrow channels beyond only as estuaries
constexpr int TIDE_SEA_CORE = 8;
constexpr int TIDE_SEA_BAND = 8;
// the depths that count (m): units wade through 1.5 m (as fords, MovementController), take the
// flood's harm from 1 m (the undead from 0.5), boats are aground in less than 0.8 m
constexpr float TIDE_WADE_DEPTH = 1.5f, TIDE_DROWN_DEPTH = 1.0f, TIDE_UNDEAD_DEPTH = 0.5f, TIDE_BOAT_DRAFT = 0.8f;

// the clock the tide runs by: the game's days so far, with the start hour and the debug
// panel's moves of the clock (as EnvironmentSettings::moonAge counts them)
double TideDays(const EnvironmentSettings& s, float time);
// the shape at a game time for a lag (0 spring high water .. -1 spring low water)
float TideShape(const EnvironmentSettings& s, float time, float lag);
// its rate (per game second; above 0 rising: the flood, below falling: the ebb)
float TideShapeRate(const EnvironmentSettings& s, float time, float lag);
// the spring/neap factor now (1 springs .. 0.37 neaps) and the hours to the next high and low
// water (game hours of a 24-hour day), for the HUD and the AI
float TideSpringFactor(const EnvironmentSettings& s, float time);
float TideNextTurn(const EnvironmentSettings& s, float time, float lag, bool high);

// The tide's map of a terrain (full tiles, row order)
struct TideMap {
	int width = 0, height = 0;
	int regions = 0;                    // 0: no tidal water on this map
	float range[TIDE_REGIONS] = {};     // each region's spring range at an open coast (m)
	float lag[TIDE_REGIONS] = {};       // its time of high water (0-1 of a half day)
	bool enclosed[TIDE_REGIONS] = {};
	std::vector<uint8_t> region;        // per tile: its region (255: no tide)
	std::vector<float> factor;          // per tile: the share of the region's range (0: none)
	std::vector<float> high;            // per tile: the high water's level (the sea's), also on the land next to it (-1e30: none)
	std::vector<uint8_t> sea;           // per tile: 1 the open sea itself (not the estuaries)
	bool any() const { return regions > 0; }
	bool tidal(int tx, int tz) const { return tx >= 0 && tz >= 0 && tx < width && tz < height && factor[(size_t)tz * width + tx] > 0.0f; }
	// a tile's level below the high water now (metres, 0 .. -3), by the regions' shapes now
	float offset(int tx, int tz, const float* shapes) const
	{
		if (!tidal(tx, tz))
			return 0.0f;
		const size_t i = (size_t)tz * width + tx;
		return range[region[i]] * factor[i] * shapes[region[i]];
	}
	// the most a tile's level can fall (metres): its spring range
	float springRange(int tx, int tz) const
	{
		return tidal(tx, tz) ? range[region[(size_t)tz * width + tx]] * factor[(size_t)tz * width + tx] : 0.0f;
	}
};

// worked out once per terrain and settings (deterministic: the server's and the clients' alike);
// ranges: another map's regions' ranges and lags taken instead (the renderer's terrain, larger
// with Extend map, drawn with the game's); seaCache: the terrain's open sea (OpenSeaTiles: a flow
// solve over the whole terrain, most of the time) kept by the caller for the next map of the same
// terrain (empty: worked out and stored; the caller clears it for another terrain)
TideMap BuildTideMap(Terrain* t, const EnvironmentSettings& s, const TideMap* ranges = nullptr, std::vector<uint8_t>* seaCache = nullptr);
// the regions' shapes at a game time (shapes[TIDE_REGIONS])
void TideShapes(const TideMap& map, const EnvironmentSettings& s, float time, float* shapes);

// The client's view of the tide, worked out every frame (interface/EnvironmentView.cpp,
// UpdateTideView) from the server's settings (NETCLIMSG_TIDE) and the client's own game time:
// for the renderers (the water's level, the wet sand, the tidal current) and the client's terrain
// (its boats float on the tide)
struct TideView {
	bool on = false;
	std::shared_ptr<const TideMap> map; // the client's terrain's
	uint32_t terrainInstance = 0;
	int serial = -1;
	float shape[TIDE_REGIONS] = {};
	float level[TIDE_REGIONS] = {};     // metres below the map's water now (0 .. -range)
	float rate[TIDE_REGIONS] = {};      // metres a game second (above 0: the flood)
	float range[TIDE_REGIONS] = {};     // the spring ranges (the server's map's)
	float spring = 1.0f;                // TideSpringFactor
	float nextHigh = 0.0f, nextLow = 0.0f; // game hours to the next high and low water (region 0)
};
extern TideView g_tide;
