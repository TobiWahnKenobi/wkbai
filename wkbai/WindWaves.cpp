// wkbai - the sea's waves by the wind (wkbai's own; the look only)
// Licensed under the GNU General Public License 3

#include "WindWaves.h"
#include <algorithm>
#include <cmath>

namespace {
	constexpr float G = 9.81f;
	constexpr float LOOK_SCALE = 0.5f; // the heights drawn at half the real ones (the user's, 2026-11-28)
	float Smooth(float a, float b, float x)
	{
		const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
		return t * t * (3.0f - 2.0f * t);
	}
	float Ease(float v, float target, float dt, float tau)
	{
		return v + (target - v) * (1.0f - std::exp(-dt / tau));
	}
}

void WindSeaState(float u, float fetch, float& hs, float& tp)
{
	if (u < 0.3f || fetch <= 0.0f) {
		hs = tp = 0.0f;
		return;
	}
	const float x = G * fetch / (u * u);
	hs = std::min(0.0016f * std::sqrt(x) * u * u / G, 0.21f * u * u / G);
	tp = std::min(0.286f * std::cbrt(x) * u / G, 7.14f * u / G);
}

float ShownHeight(float hs)
{
	return std::min(hs * LOOK_SCALE, SHOWN_MOST);
}

void WindSeaBands(float hs, float tp, float* amps)
{
	if (hs <= 1e-4f || tp <= 1e-3f) {
		std::fill(amps, amps + WAVE_BANDS, 0.0f);
		return;
	}
	const float wp = 6.2831853f / tp;
	float s[WAVE_BANDS], total = 0.0f;
	for (int i = 0; i < WAVE_BANDS; i++) {
		const float w = std::sqrt(G * 6.2831853f / WAVE_LENGTHS[i]);
		const float r = wp / w;
		// (the band's width: the lengths 1.5 apart, so the frequencies sqrt(1.5): about 0.4 w)
		s[i] = std::pow(w, -5.0f) * std::exp(-1.25f * r * r * r * r) * 0.4f * w;
		total += s[i];
	}
	const float m0 = (hs / 4.0f) * (hs / 4.0f);
	for (int i = 0; i < WAVE_BANDS; i++)
		amps[i] = total > 0.0f ? std::sqrt(2.0f * m0 * s[i] / total) : 0.0f;
}

void WaveFetch(const WaveWaters& w, float dirX, float dirZ, float* fetch)
{
	const int R = std::clamp(w.regions, 1, 8);
	for (int r = 0; r <= R; r++)
		fetch[r] = 0.0f;
	if (w.width <= 0 || w.height <= 0)
		return;
	// the tiles of each region (and the lakes), up to 300 spread evenly over them
	std::vector<int> counts(R + 1, 0);
	for (uint8_t k : w.kind)
		if (k == 1)
			counts[R]++;
		else if (k >= 2)
			counts[std::min(k - 2, R - 1)]++;
	std::vector<int> seen(R + 1, 0), used(R + 1, 0);
	std::vector<double> sum(R + 1, 0.0);
	for (int i = 0; i < w.width * w.height; i++) {
		const uint8_t k = w.kind[i];
		if (!k)
			continue;
		const int slot = k == 1 ? R : std::min(k - 2, R - 1);
		const int every = std::max(1, counts[slot] / 300);
		if (seen[slot]++ % every)
			continue;
		// marched upwind, a tile a step, up to 600
		float x = i % w.width + 0.5f, z = i / w.width + 0.5f;
		float d = 0.0f;
		for (int step = 0; step < 600; step++) {
			x -= dirX;
			z -= dirZ;
			const int tx = (int)std::floor(x), tz = (int)std::floor(z);
			if (tx < 0 || tz < 0 || tx >= w.width || tz >= w.height) {
				d += k >= 2 ? OFFSHORE_FETCH : LAKE_EDGE_FETCH;
				break;
			}
			if (!w.kind[(size_t)tz * w.width + tx])
				break;
			d += 5.0f;
		}
		sum[slot] += d;
		used[slot]++;
	}
	for (int r = 0; r <= R; r++)
		fetch[r] = used[r] ? (float)(sum[r] / used[r]) : (r < R ? OFFSHORE_FETCH : LAKE_EDGE_FETCH);
}

void WaveField::update(const WaveWaters& w, bool windOn, float dirX, float dirZ, float u, float dt)
{
	const int R = std::clamp(w.regions, 1, 8);
	if (!windOn) {
		// the reference wind from the west-south-west, steady (the look from before)
		dirX = 0.948683f;
		dirZ = 0.316228f;
		u = 5.0f;
	}
	speed = u;
	Sea& now = sea[current];
	const float cosVeer = std::cos(VEER_DEGREES * 3.14159265f / 180.0f);
	if (!started || (now.dirX * dirX + now.dirZ * dirZ < cosVeer && sea[1 - current].hs[0] < 0.25f * std::max(now.hs[0], 0.05f))) {
		// a new sea along the wind (in the other slot: the old one dies down)
		if (started)
			current = 1 - current;
		Sea& s = sea[current];
		s.dirX = dirX;
		s.dirZ = dirZ;
		s.fetchKnown = false;
	}
	for (int k = 0; k < 2; k++) {
		Sea& s = sea[k];
		if (k == current && !s.fetchKnown) {
			WaveFetch(w, s.dirX, s.dirZ, s.fetch);
			s.fetchKnown = true;
		}
		for (int r = 0; r <= R; r++) {
			const int at = r < R ? r : 8; // (the lakes' at 8)
			float hs = 0.0f, tp = 0.0f;
			if (k == current) {
				// (the wind across the sea's way a little off it still blows it up)
				const float along = std::max(0.0f, s.dirX * dirX + s.dirZ * dirZ);
				WindSeaState(u * along, s.fetch[r], hs, tp);
			}
			s.target[at] = hs;
			s.targetTp[at] = tp > 0.0f ? tp : s.tp[at];
			if (!started) {
				s.hs[at] = hs;
				s.tp[at] = s.targetTp[at];
				continue;
			}
			const float before = s.hs[at];
			s.hs[at] = Ease(s.hs[at], hs, dt, hs > s.hs[at] ? GROW_SECONDS : CALM_SECONDS);
			s.tp[at] = Ease(s.tp[at], s.targetTp[at], dt, GROW_SECONDS);
			// what the sea loses goes on as swell (the open sea's, region 0 for all)
			if (r == 0 && s.hs[at] < before && before > 0.05f) {
				const float lost = 0.7f * (before * before - s.hs[at] * s.hs[at]);
				int slot = -1;
				for (int q = 0; q < 2; q++)
					if (swell[q].hs > 0.02f && swell[q].dirX * s.dirX + swell[q].dirZ * s.dirZ > 0.87f)
						slot = q;
				if (slot < 0) {
					slot = swell[0].hs <= swell[1].hs ? 0 : 1;
					if (swell[slot].hs > 0.02f)
						slot = -1; // (both carry a swell from elsewhere: this one is lost)
					else {
						swell[slot].dirX = s.dirX;
						swell[slot].dirZ = s.dirZ;
					}
				}
				if (slot >= 0)
					swell[slot].hs = std::sqrt(swell[slot].hs * swell[slot].hs + lost);
			}
		}
	}
	for (Swell& s : swell)
		s.hs = s.hs * std::exp(-dt / SWELL_SECONDS);
	ripples = Smooth(0.4f, 3.0f, u);
	whitecaps = 1.3f * Smooth(2.5f, 15.0f, u);
	crestShift = 0.12f * Smooth(8.0f, 20.0f, u);
	started = true;
}

void WaveField::bands(int slot, int region, float* amps) const
{
	const Sea& s = sea[slot & 1];
	const int at = std::clamp(region, 0, 8);
	WindSeaBands(ShownHeight(s.hs[at]), s.tp[at], amps);
}
