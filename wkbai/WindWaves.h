// wkbai - the sea's waves by the wind (wkbai's own; the look only, nothing in the game state)
// Licensed under the GNU General Public License 3
//
// The water shader's waves are sums of Gerstner waves at fixed lengths (WAVE_LENGTHS: a fixed
// set, so a change of the wind never slides their phases, which are hundreds of wavelengths out
// on a big map). What the wind changes is how much each of them carries: a sea state's spectrum.
//
//  - Its height and peak from the wind's speed U (the lobby's wind, g_wind) and the fetch F (the
//    open water upwind, worked out per sea region; where it runs off the map over the open sea,
//    the ocean beyond adds OFFSHORE_FETCH): a fetch-limited JONSWAP fit,
//      g Hs / U^2 = 0.0016 (g F / U^2)^(1/2),  g Tp / U = 0.286 (g F / U^2)^(1/3),
//    held to the fully developed Pierson-Moskowitz sea (Hs = 0.21 U^2 / g, Tp = 7.14 U / g),
//    spread over the fixed lengths by the Pierson-Moskowitz shape S(w) ~ w^-5 exp(-1.25 (wp / w)^4)
//    (deep water: w = sqrt(g k)), the heights drawn at half the real ones, at most SHOWN_MOST
//    (the user's choice, 2026-11-28: a gale must not swamp the units and the shore).
//  - The sea builds and calms over game seconds (GROW_SECONDS, CALM_SECONDS), not hours.
//  - Two wind seas (slots): the waves run with the wind; when it veers more than VEER_DEGREES
//    from the way the sea runs, a new sea grows along it in the other slot while the old one dies
//    down (a cross sea for a while), so no wave ever turns in place.
//  - Swell: when a sea dies down (the wind drops or turns), what it had goes on as a long, low
//    swell from that way (its own two slots), fading over SWELL_SECONDS.
//  - Calm: no wind, no waves, a glassy surface (the ripples fade under 3 m/s); whitecaps from
//    about 3 m/s (scattered at Beaufort 3), more and more up to a gale.
// Without the lobby's wind (off, the campaign, older games) it is the sea of the reference wind
// (WIND_REFERENCE_SPEED from the west-south-west), steady, as the look was before.

#pragma once

#include <cstdint>
#include <vector>

constexpr int WAVE_BANDS = 8;
constexpr float WAVE_LENGTHS[WAVE_BANDS] = { 96.0f, 64.0f, 43.0f, 29.0f, 19.5f, 13.0f, 8.7f, 5.8f };
constexpr float OFFSHORE_FETCH = 60000.0f; // m: the ocean beyond the map's open edge
constexpr float LAKE_EDGE_FETCH = 1500.0f;  // m: a lake's water running off the map
constexpr float GROW_SECONDS = 25.0f, CALM_SECONDS = 40.0f, SWELL_SECONDS = 180.0f;
constexpr float VEER_DEGREES = 20.0f;
constexpr float SHOWN_MOST = 3.0f;          // m: the most significant height shown

// the significant height (m) and peak period (s) of a wind sea
void WindSeaState(float windSpeed, float fetch, float& hs, float& tp);
// its spectrum's amplitude at each fixed length (m), for a shown height
void WindSeaBands(float hs, float tp, float* amps);
// a significant height as shown (SHOWN_MOST)
float ShownHeight(float hs);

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

// The sea state the renderer draws (per frame)
struct WaveField {
	struct Sea { float dirX = 0.948683f, dirZ = 0.316228f; float hs[9] = {}; float tp[9] = {}; float target[9] = {}; float targetTp[9] = {}; float fetch[9] = {}; bool fetchKnown = false; };
	Sea sea[2];        // the wind seas (each region's, the lakes' last)
	int current = 0;   // the slot the wind blows along now
	struct Swell { float dirX = 1.0f, dirZ = 0.0f, hs = 0.0f; };
	Swell swell[2];
	float ripples = 1.0f;   // the fine ripples (0 glassy .. 1)
	float whitecaps = 1.0f; // 0 none .. 1.3 a gale's
	float crestShift = 0.0f; // the crests foam lower in a strong wind (0 .. 0.12)
	float speed = 5.0f;      // the wind's speed it was worked out for (m/s)
	bool started = false;
	// a step of dt seconds (the client's game time; 0 while paused) with the wind (x, z unit
	// way it blows, m/s), the waters (for the fetch, worked out again as the wind turns)
	void update(const WaveWaters& w, bool windOn, float dirX, float dirZ, float speed, float dt);
	// what the shader takes: per region and slot the amplitudes of the fixed lengths (m)
	void bands(int slot, int region, float* amps) const;
};
