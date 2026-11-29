// wkbai - the sea's waves by the wind (wkbai's own; the look only)
// Licensed under the GNU General Public License 3

#include "WindWaves.h"
#include <algorithm>
#include <cmath>

namespace {
	constexpr float G = 9.81f;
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

float WaveGain(float hs, float hsReference)
{
	if (hsReference <= 0.0f)
		return 0.0f;
	const float x = hs / hsReference;
	// (as the sea up to the reference, softly towards GAIN_MOST above it)
	return x <= 1.0f ? x : 1.0f + (GAIN_MOST - 1.0f) * (1.0f - std::exp(-(x - 1.0f) / (GAIN_MOST - 1.0f)));
}

float WaveLength(float tp, float tpReference)
{
	if (tp <= 0.0f || tpReference <= 0.0f)
		return 1.0f;
	return std::clamp(tp / tpReference, LENGTH_LEAST, LENGTH_MOST);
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

namespace {
	// the reference seas (the original's waves): the open ocean's and the lakes'
	struct Reference { float hs, tp; };
	Reference ReferenceSea(bool lake)
	{
		Reference r;
		WindSeaState(5.0f, lake ? LAKE_EDGE_FETCH : OFFSHORE_FETCH, r.hs, r.tp);
		return r;
	}
}

void WaveField::update(const WaveWaters& w, bool windOn, float dirX, float dirZ, float u, float dt)
{
	const int R = std::clamp(w.regions, 1, 8);
	if (!windOn) {
		// the reference wind from the west-south-west, steady
		dirX = 0.948683f;
		dirZ = 0.316228f;
		u = 5.0f;
	}
	speed = u;
	const Reference sea0 = ReferenceSea(false), lake0 = ReferenceSea(true);
	auto targets = [&](Sea& s) {
		if (!s.fetchKnown) {
			WaveFetch(w, s.dirX, s.dirZ, s.fetch);
			s.fetchKnown = true;
		}
		// (the wind across the sea's way a little off it still blows it up)
		const float along = std::max(0.0f, s.dirX * dirX + s.dirZ * dirZ);
		for (int r = 0; r <= R; r++) {
			const int at = r < R ? r : 8;
			float hs = 0.0f, tp = 0.0f;
			WindSeaState(u * along, s.fetch[r], hs, tp);
			s.target[at] = hs;
			s.targetTp[at] = tp;
		}
	};
	auto lengthOf = [&](const Sea& s, int at) { return WaveLength(s.targetTp[at], at == 8 ? lake0.tp : sea0.tp); };
	Sea& now = sea[current];
	if (!started) {
		now.dirX = dirX;
		now.dirZ = dirZ;
		now.fetchKnown = false;
	}
	targets(now);
	// a new sea along the wind when it veers or its strength asks for waves of another length
	// (in the other slot: the old one dies down); while the other slot still shows (the sea before
	// last) it fades fast first, so the waves follow the wind within seconds
	const float cosVeer = std::cos(VEER_DEGREES * 3.14159265f / 180.0f);
	const bool veer = now.dirX * dirX + now.dirZ * dirZ < cosVeer;
	bool otherLength = false;
	if (now.target[0] > 0.02f * sea0.hs && now.hs[0] > 0.05f * sea0.hs) {
		const float ratio = lengthOf(now, 0) / std::max(now.len[0], 1e-3f);
		otherLength = ratio > LENGTH_STEP || ratio < 1.0f / LENGTH_STEP;
	}
	pending = started && (veer || otherLength);
	Sea& other = sea[1 - current];
	if (pending && other.hs[0] < 0.25f * std::max(now.hs[0], 0.05f * sea0.hs)) {
		pending = false;
		// (after a veer the old sea makes way quickly, the waves turn with the wind; after a change
		// of strength it goes on as a swell)
		oldVeered = veer;
		current = 1 - current;
		Sea& s = sea[current];
		s.dirX = veer ? dirX : now.dirX;
		s.dirZ = veer ? dirZ : now.dirZ;
		s.fetchKnown = false;
		// (it grows from nothing while the old one dies down: a cross-fade, no wave turns in place)
		std::fill(s.hs, s.hs + 9, 0.0f);
		targets(s);
		for (int at = 0; at < 9; at++)
			s.len[at] = lengthOf(s, at);
	}
	for (int k = 0; k < 2; k++) {
		Sea& s = sea[k];
		for (int r = 0; r <= R; r++) {
			const int at = r < R ? r : 8;
			const float ref = at == 8 ? lake0.hs : sea0.hs;
			// (a sea too low to see takes the length the wind asks for now: no slide shows)
			if (k == current && (s.hs[at] < 0.02f * ref || !started))
				s.len[at] = lengthOf(s, at);
			const float target = k == current ? s.target[at] : 0.0f;
			if (!started) {
				s.hs[at] = target;
				continue;
			}
			float tau;
			if (target > s.hs[at])
				tau = GROW_SECONDS;
			else if (k != current)
				tau = pending ? MAKE_WAY_SECONDS : oldVeered ? VEER_FADE_SECONDS : SWELL_SECONDS; // (the old sea)
			else
				tau = CALM_SECONDS * (1.0f + 2.0f * std::clamp(s.hs[at] / 2.0f, 0.0f, 1.0f)); // (a storm's sea dies down slower)
			s.hs[at] = Ease(s.hs[at], target, dt, tau);
		}
	}
	started = true;
}

void WaveField::look(int slot, int region, float& gain, float& len) const
{
	const Sea& s = sea[slot & 1];
	const int at = std::clamp(region, 0, 8);
	const Reference ref = ReferenceSea(at == 8);
	gain = WaveGain(s.hs[at], ref.hs);
	len = s.len[at] > 0.0f ? s.len[at] : 1.0f;
}
