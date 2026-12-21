// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <vector>
#include <utility>
#include "../util/vecmat.h"

struct Terrain;
struct Camera;
struct DiligentGfx;
namespace Diligent { struct ITextureView; }

// Waterfalls found in the map, with no map editing (the original has none). Two kinds:
//  - falls: where a lake or tarn ends at a low rim (at most a few units above it, at its lowest
//    point) and beyond it the ground drops steeply, within 5 tiles, to water at least
//    WATERFALL_MIN_DROP lower, the water pours over, arcs out from the crest and runs down into
//    the lower water (6 Player Tribes Unite's tarn over its cliff);
//  - cascades: where a painted river (the map's river textures, which most of the original's
//    rivers only are) runs down steep ground, white water over it, with mist and spray at its
//    foot and foam where it runs into a lake (2 Player 4 Peaks).

// a drop of at least this much between two waters is a waterfall (smaller steps are smoothed)
constexpr float WATERFALL_MIN_DROP = 1.5f;

// The water surface's height at a tile corner for a tile at this level: the mean level of the
// water tiles around the corner at about the same level (within WATERFALL_MIN_DROP), so that
// waters at different heights keep a clean step where they meet (the waterfall's)
// waters at different heights keep a clean step where they meet (the waterfall's). Where a sloped
// river (Terrain::slopedSurface) touches the corner within that, its surface there.
float WaterLevelAtCorner(const Terrain* terrain, int x, int z, float level);
// A water tile's corner (tx, tz: the tile, cx, cz: one of its corners): a sloped river's surface
// there, else WaterLevelAtCorner at the tile's level
float TileWaterCorner(const Terrain* terrain, int tx, int tz, int cx, int cz);

struct Waterfall;
// A water tile's corner as the water is drawn (and the sloped rivers' white-water film on it):
// TileWaterCorner, but on maps with sloped rivers joined across a step where no fall pours over
// it: all the water round the corner at one level (the sloped river's surface where one touches
// it, else their mean), a ramp instead of a bare straight edge. One function for both, so the
// film never dips under the water (bands across a stream, play test 6 of 17.9).
struct DrawnWaterCorners {
	const Terrain* terrain;
	std::vector<std::pair<int, int>> fallCorners; // the vertices on the edges a fall pours over (sorted)
	DrawnWaterCorners(const Terrain* t, const std::vector<Waterfall>& falls);
	float corner(int tx, int tz, int cx, int cz) const;
};

// A sloped river tile's rapids (Terrain::slopedSurface): 0 where its surface runs gently, up to 1
// where it is steep (white water; the water's shaders by it, through the renderer's rapids map)
float SlopedRapids(const Terrain* terrain, int x, int z);
// when DiligentWaterfalls.cpp was built (MapDataCache.h: the cached water maps' code)
const char* WaterfallsBuildTime();

// The light on white water (the falls, their foam, the cascades and the rivers' rapids: one light
// for all, so their whites match at every hour): the sky's and the sun's or the moon's, tinted by
// them, a little more at night; about 1 by day, 1 without the weather. Multiplies white.
void WhiteWaterLight(float out[3]);

// A sloped river tile over a cliff: its surface falls more than SLOPED_STEP_DROP (6 m) within the
// tile. No water surface is drawn on it (nor on the banks beside it); a fall pours from its upper
// edge instead, from the lip to the water below (FindWaterfalls).
bool SlopedStepTile(const Terrain* terrain, int x, int z);

// One fall: a run of tile edges along a line, falling the same way
struct Waterfall {
	int dx = 0, dz = 0;          // the direction the water falls towards (one axis)
	float x0 = 0, z0 = 0;        // the run's first corner (world x, z, on the tile edges)
	int edges = 0;               // its length in tile edges (5 units each), along +x or +z
	std::vector<float> top;      // the upper water's level at each of the edges + 1 corners
	std::vector<float> lip;      // the ground at each corner (the rim the water pours over)
	float bottom = 0;            // the lower water's level (or the ground's at its foot)
	float reach = 0;             // how far from the edge the lower water starts (world units)
	bool intoWater = true;       // false: a placed fall onto dry ground (no foam ring there)
};

// The falls found (unless the map's water design turns that off) and those its design places
// (WaterDesign::waterfalls: a lip along the tile edges, falling to its lower side, from the
// water above it or, where there is none, a spring at the lip; into the water below within 10
// tiles, else onto the ground where it stops dropping steeply)
std::vector<Waterfall> FindWaterfalls(const Terrain* terrain);

// Where the waterfalls are heard: at their feet (the pool below, never the lip), out from the
// cliff in the open air above the ground (near ones merged, at the strongest one's foot): built
// with the waterfalls drawn (DiligentWaterfalls), for the client's sounds (AmbientAudio); how
// loud by their size (1: a fall 5 m high and 5 m wide); cascade: a painted river's;
// dir: the way the water falls (x, z), to step out from the cliff; peak: the strongest foot's
struct WaterfallSoundSpot { Vector3 pos; float strength; bool cascade; float dirX = 0, dirZ = 0, peak = 0; };
extern std::vector<WaterfallSoundSpot> g_waterfallSoundSpots;

// The waterfalls drawn after the water (DiligentEnhancedTerrainRenderer), by
// RenderSettings::waterfalls (its own setting; the refraction needs the water's scene copy, from
// the water's Low): none when off; Low a falling sheet of streaked water
// with foam at its foot, and the cascades; Medium also a foam patch on the lower water and a
// little mist; High the sheet refracting what is behind it, tearing into strands, finer
// streaks, more mist and some spray; Ultra the finest noise, the sheet swaying, the foam ringed
// by spreading ripples, full mist and spray.
struct DiligentWaterfalls {
	DiligentWaterfalls(DiligentGfx* gfx, const Terrain* terrain);
	~DiligentWaterfalls();
	// the waterfalls found again (the water or the heights changed)
	void rebuild();
	size_t count() const;
	// scene, depth: the frame behind the water and its depth (null where there are none)
	// glintLight: how much direct light there is (the terrain's water's GlintLight: the shadows' weight)
	void render(const Camera* camera, Diligent::ITextureView* scene, Diligent::ITextureView* depth, float glintLight);

private:
	struct Impl;
	Impl* _impl;
};
