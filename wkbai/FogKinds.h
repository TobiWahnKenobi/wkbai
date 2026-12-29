// wkbai - the kinds of fog (wkbai's own; the lobby's "Kinds of fog", off by default)
// Licensed under the GNU General Public License 3
//
// Without the setting there is one fog, the fog weather's: EnvironmentState::fog, the same all
// over the map (docs/engine/fog-kinds.md in the RE repository). With it (EnvironmentSettings::
// fogKinds, with the seasons):
//  - the fog weather has a strength of its own each spell, from mist to dense fog, by the season
//    and the climate, and a depth;
//  - morning fog in the valleys and over damp ground after a clear, calm night;
//  - sea fog that a light wind off the sea brings in over the coast;
//  - cloud on the hilltops of a map with high ones, in rain and damp air.
// The server decides the strengths once a second (ServerEnvironment::updateFogKinds) and sends
// them; where a fog lies follows from them and the map's blocks (FogMap), which the server and
// every client work out alike from the map as it was read, so the blocks are in no message and
// no save. Simulation code: dm:: math, no fused multiply-adds, no unordered iteration.

#pragma once

#include <cstdint>
#include <vector>
#include "util/vecmat.h"

struct Terrain;
struct NightSight;
struct EnvironmentState;
struct EnvironmentSettings;

// what the map gives each fog, per 20 m block of the playable area (NightSight's blocks)
struct FogMap {
	static constexpr float BLOCK = 20.0f;
	int width = 0, height = 0;
	std::vector<float> ground;   // the ground's mean height (the water's surface over water)
	std::vector<float> floor;    // the valley floor around it (the lowest within 200 m, smoothed)
	std::vector<float> valley;   // 0-1: how well morning fog lies there
	std::vector<float> seaAway;  // metres to the open sea (0 on it, 1e9 none on this map)
	float low = 0.0f, high = 0.0f; // the ground's 5th and 98th percentile
	bool sea = false;            // an open sea at all
	float seaLevel = 0.0f;
	// the way from the middle of the land to the middle of the sea (unit), and how clearly it is
	// one way (0: sea all round, any wind brings its fog; 1: a straight coast)
	float seaDirX = 0.0f, seaDirZ = 0.0f, seaOneWay = 0.0f;

	float relief() const { return high - low; }
	int blockAt(float x, float z) const {
		if (x < 0.0f || z < 0.0f)
			return -1;
		const int bx = (int)(x / BLOCK), bz = (int)(z / BLOCK);
		return bx < width && bz < height ? bz * width + bx : -1;
	}
};

// the terrain's (Terrain::fogMap), worked out at the first call from the map as it was read
// (Terrain::AsRead: not from the ground levelled under buildings); null without a terrain
const FogMap* PrepareFogMap(Terrain* t);
FogMap BuildFogMap(const Terrain* t);

// each fog's strength at a block (0-1); the local fog there is the strongest of them
struct LocalFog {
	float morning = 0.0f, sea = 0.0f, hill = 0.0f;
	float most() const { return morning > sea ? (morning > hill ? morning : hill) : (sea > hill ? sea : hill); }
};
LocalFog LocalFogAt(const FogMap& m, const EnvironmentState& s, int block);

// the local fog in the sight ranges (NightSight::fog and its table) by the state; without local
// fog: none, the sight as before
void FogToSight(NightSight& sight, const EnvironmentState& s, Terrain* t);

// The local fog drawn (RenderSettings::fogMap): a grid over the playable area with each cell's
// extinction and the fog's top, in the renderers' FogBuffer (AirFog.h, LocalFogDepth). The look only.
struct FogGridView {
	static constexpr int SIZE = 64;       // cells each way
	bool on = false;
	float most = 0.0f;       // the strongest fog of all (0-1)
	float info[8] = {};      // AirFog.h's FogGrid and FogGrid2
	uint32_t cells[SIZE * SIZE / 2] = {}; // two to a uint, 16 bits each: extinction (8), the top (7), cloud on the hills (1)
};
extern FogGridView g_fogGrid;
void FillFogGrid(FogGridView& grid, const FogMap& m, const EnvironmentState& s);

// The strengths by climate class and season (0-1):
// the fog weather's middle strength; a spell's own around it by a random number (0-1 each)
float FogSpellStrength(int climateClass, int season, float random1, float random2);
// the fog layer's depth of a spell (its scale height, metres)
float FogSpellDepth(float random);
// how much morning fog, sea fog and cloud on the hills the climate's season has
float MorningFogShare(int climateClass, int season);
float SeaFogShare(int climateClass, int season);
float HillFogShare(int climateClass, int season);
// the fog weather comes this much less often with the kinds on (its weight), the others besides
constexpr float FOG_KINDS_WEATHER_WEIGHT = 0.6f;
// what the thickest fog takes off the sight ranges with the kinds on: 25 % of them left (the user,
// 2026-12-29: "100% fog should shorten visibility more", 25 %). With the kinds off the fog weather
// keeps its 0.5.
constexpr float FOG_KINDS_SIGHT = 0.75f;
// the least the sight ranges are cut to by everything together: 30 %, in a fog of the kinds 25 %
constexpr float LeastSight(bool fogKinds, float fog) { return fogKinds && fog > 0.0f ? 0.25f : 0.3f; }
// a local fog counts as there (its name in the top bar, the chronicle's words) from this strength
constexpr float FOG_NAMED = 0.35f;
