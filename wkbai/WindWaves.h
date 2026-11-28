// wkbai - the sea's waves by the wind (wkbai's own; the look only, nothing in the game state)
// Licensed under the GNU General Public License 3
//
// The water shader's waves stay the original's (its five long, smooth Gerstner waves per sea
// region); the wind changes only their parameters: how high they are, how long, which way.
//
//  - A sea state from the wind's speed U (the lobby's wind, g_wind) and the fetch F (the open
//    water upwind, worked out per sea region; where it runs off the map over the open sea, the
//    ocean beyond adds OFFSHORE_FETCH): a fetch-limited JONSWAP fit,
//      g Hs / U^2 = 0.0016 (g F / U^2)^(1/2),  g Tp / U = 0.286 (g F / U^2)^(1/3),
//    held to the fully developed Pierson-Moskowitz sea (Hs = 0.21 U^2 / g, Tp = 7.14 U / g).
//  - Shown against the reference wind's sea (WIND_REFERENCE_SPEED over the open ocean, the
//    lakes' over LAKE_EDGE_FETCH): the original's waves at that sea, higher (WaveGain: up to
//    GAIN_MOST, softly) and longer (WaveLength: Tp against the reference's, LENGTH_LEAST ..
//    LENGTH_MOST) in a stronger wind, lower and shorter in a light one, none in a calm.
//  - The sea builds and calms over seconds (GROW_SECONDS; CALM_SECONDS, up to three times that
//    for a big sea: a storm's waves die down slower), on top of the server's own easing.
//  - Two wind seas (slots): the waves run with the wind. When it veers more than VEER_DEGREES
//    from the way the sea runs, or the length its strength makes differs by more than
//    LENGTH_STEP from the sea's, a new sea grows in the other slot while the old one dies down
//    (after a veer within seconds, VEER_FADE_SECONDS; else as a swell, SWELL_SECONDS); if the other slot still shows, it fades fast first
//    (MAKE_WAY_SECONDS), so the waves always follow the wind within seconds. A sea's way and
//    length are fixed while it shows (a phase is way . position / length, hundreds of
//    wavelengths out, so changing either would slide the waves); only its height changes.
// Without the lobby's wind (off, the campaign, older games) the renderer draws the original's
// waves as they were.

#pragma once

#include <cstdint>
#include <vector>

constexpr float OFFSHORE_FETCH = 60000.0f; // m: the ocean beyond the map's open edge
constexpr float LAKE_EDGE_FETCH = 1500.0f;  // m: a lake's water running off the map
// (time constants, real seconds: on top of the server's own easing of the wind's speed, 15-40 s)
constexpr float GROW_SECONDS = 6.0f, CALM_SECONDS = 10.0f, SWELL_SECONDS = 45.0f, VEER_FADE_SECONDS = 5.0f, MAKE_WAY_SECONDS = 2.0f;
constexpr float VEER_DEGREES = 20.0f;
constexpr float GAIN_MOST = 2.5f;           // the original's height at most this many times
constexpr float LENGTH_LEAST = 0.5f, LENGTH_MOST = 2.5f, LENGTH_STEP = 1.3f;

// the significant height (m) and peak period (s) of a wind sea
void WindSeaState(float windSpeed, float fetch, float& hs, float& tp);
// the original waves' height for a sea of hs against the reference's (0 .. GAIN_MOST; 1 at it)
float WaveGain(float hs, float hsReference);
// their lengths' scale for a peak period against the reference's
float WaveLength(float tp, float tpReference);

// What the terrain's water gives the waves: per tile (full tiles, row order) 0 land, 1 lake or
// river, 2 + r the open sea of region r
struct WaveWaters {
	int width = 0, height = 0;
	std::vector<uint8_t> kind;
	int regions = 1;
};
// the fetch (m) for the wind blowing that way (x, z unit), each region's (regions) and the
// lakes' (last), from up to 300 tiles of each, marched upwind
void WaveFetch(const WaveWaters& w, float dirX, float dirZ, float* fetch);

// The sea state the renderer draws (per frame); [9]: the regions', the lakes' at 8
struct WaveField {
	struct Sea {
		float dirX = 0.948683f, dirZ = 0.316228f;
		float hs[9] = {};     // its height now (m)
		float target[9] = {}; // what the wind builds it to
		float targetTp[9] = {};
		float len[9] = {};    // its lengths' scale (WaveLength), fixed while it shows
		float fetch[9] = {};
		bool fetchKnown = false;
	};
	Sea sea[2];      // the wind seas
	int current = 0; // the slot the wind blows along now
	bool pending = false; // a new sea waits for the other slot to fade
	bool oldVeered = false; // the other slot's sea was left by a veer (it fades fast; else a swell)
	float speed = 5.0f;
	bool started = false;
	// a step of dt seconds with the wind (x, z unit way it blows, m/s), the waters (for the
	// fetch, worked out again as the wind turns)
	void update(const WaveWaters& w, bool windOn, float dirX, float dirZ, float speed, float dt);
	// what the shader takes per region (8: the lakes) and slot: the original's height times gain,
	// its lengths times len
	void look(int slot, int region, float& gain, float& len) const;
};
