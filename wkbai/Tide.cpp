// wkbai - ebb and tide (wkbai's own; off by default)
// Licensed under the GNU General Public License 3

#include "Tide.h"
#include "Environment.h"
#include "WaterDesign.h"
#include "terrain.h"
#include "util/DetMath.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <SDL3/SDL_timer.h>

TideView g_tide;

namespace {
	constexpr double TWO_PI = 6.283185307179586;
	float Smooth(float a, float b, float x)
	{
		const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
		return t * t * (3.0f - 2.0f * t);
	}
}

double TideDays(const EnvironmentSettings& s, float time)
{
	return s.startHour / 24.0 + s.dayShift + (double)time / std::max((double)s.dayLengthS(), 1.0);
}

float TideShape(const EnvironmentSettings& s, float time, float lag)
{
	const double d = TideDays(s, time);
	const double m = s.moonAge(time);
	const double moon = dm::cos(2.0 * TWO_PI * (d - m - lag));
	const double sun = dm::cos(2.0 * TWO_PI * (d - lag));
	return (float)(((moon + TIDE_S2 * sun) / (1.0 + TIDE_S2) - 1.0) * 0.5);
}

float TideShapeRate(const EnvironmentSettings& s, float time, float lag)
{
	return (TideShape(s, time + 1.0f, lag) - TideShape(s, time - 1.0f, lag)) * 0.5f;
}

float TideSpringFactor(const EnvironmentSettings& s, float time)
{
	const double m = s.moonAge(time);
	return (float)(std::sqrt(1.0 + TIDE_S2 * TIDE_S2 + 2.0 * TIDE_S2 * dm::cos(2.0 * TWO_PI * m)) / (1.0 + TIDE_S2));
}

float TideNextTurn(const EnvironmentSettings& s, float time, float lag, bool high)
{
	// steps of a quarter hour of the game's day, up to a day ahead
	const float step = s.dayLengthS() / 96.0f;
	float prev = TideShapeRate(s, time, lag);
	for (int i = 1; i <= 96; i++) {
		const float r = TideShapeRate(s, time + step * i, lag);
		if (high ? (prev > 0.0f && r <= 0.0f) : (prev < 0.0f && r >= 0.0f))
			return i * 0.25f;
		prev = r;
	}
	return 24.0f;
}

void TideShapes(const TideMap& map, const EnvironmentSettings& s, float time, float* shapes)
{
	for (int r = 0; r < TIDE_REGIONS; r++)
		shapes[r] = r < map.regions ? TideShape(s, time, map.lag[r]) : 0.0f;
}

TideMap BuildTideMap(Terrain* t, const EnvironmentSettings& s, const TideMap* ranges, std::vector<uint8_t>* seaCache)
{
	TideMap m;
	if (!t || t->width <= 0 || t->height <= 0)
		return m;
	const int W = (int)t->width, H = (int)t->height;
	const size_t N = (size_t)W * H;
	m.width = W;
	m.height = H;
	m.region.assign(N, 255);
	m.factor.assign(N, 0.0f);
	m.high.assign(N, -1e30f);
	m.sea.assign(N, 0);
	const uint64_t started = SDL_GetPerformanceCounter();
	std::vector<uint8_t> seaOwn;
	if (!seaCache || seaCache->size() != N) {
		seaOwn = OpenSeaTiles(t);
		if (seaCache)
			*seaCache = seaOwn;
	}
	const std::vector<uint8_t>& seaIn = seaCache ? *seaCache : seaOwn;
	if (seaIn.size() != N || std::none_of(seaIn.begin(), seaIn.end(), [](uint8_t v) { return v != 0; }))
		return m;
	// The tide's sea: the open sea's own water, TIDE_SEA_CORE tiles from any land, and the sea
	// within TIDE_SEA_BAND tiles of it (through the sea); the rest of the open sea, its narrow
	// channels, only up an estuary (below). The open sea takes in the channels near its wide water
	// (the flow map's bays): on Tribes Unite a river network 40 m up its valleys, all at the
	// sea's level, had fallen with the tide to a willow-island pool under a waterfall far inland,
	// its channels dry, the user's play test 14 of 17.9, 2026-12-06: "When I lowered the tide it
	// went with it!". (A sea with no such water keeps all of its tiles.)
	std::vector<uint8_t> sea(seaIn);
	{
		const std::vector<uint8_t> coast = BuildCoastDistance(t);
		std::vector<int> band(N, -1);
		std::deque<int> front;
		for (size_t i = 0; i < N; i++)
			if (seaIn[i] && coast.size() == N && coast[i] >= TIDE_SEA_CORE * 4) {
				band[i] = 0;
				front.push_back((int)i);
			}
		if (!front.empty()) {
			while (!front.empty()) {
				const int i = front.front();
				front.pop_front();
				if (band[i] >= TIDE_SEA_BAND)
					continue;
				const int x = i % W, z = i / W;
				const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
				for (const auto& q : nb) {
					if (q[0] < 0 || q[1] < 0 || q[0] >= W || q[1] >= H)
						continue;
					const int j = q[1] * W + q[0];
					if (seaIn[j] && band[j] < 0) {
						band[j] = band[i] + 1;
						front.push_back(j);
					}
				}
			}
			for (size_t i = 0; i < N; i++)
				sea[i] = seaIn[i] && band[i] >= 0 ? 1 : 0;
		}
	}
	const WaterDesign* design = t->waterDesign.get();
	const int designed = design ? std::min((int)design->seas.size(), TIDE_REGIONS) : 1;
	auto bed = [&](int x, int z) {
		return std::min({ t->getVertex(x, z), t->getVertex(x + 1, z), t->getVertex(x, z + 1), t->getVertex(x + 1, z + 1) });
	};
	// each sea tile's region (the design's, else the first)
	int used = 0;
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			const size_t i = (size_t)z * W + x;
			if (!sea[i])
				continue;
			int r = design ? WaterDesign::seaRegionOf(design->at(x, z)) : 0;
			if (r < 0 || r >= designed)
				r = 0;
			m.region[i] = (uint8_t)r;
			m.sea[i] = 1;
			used = std::max(used, r + 1);
		}
	m.regions = used;
	// each region's openness: its tiles on the map's edge against its shore (tiles beside land)
	int edgeTiles[TIDE_REGIONS] = {}, shoreTiles[TIDE_REGIONS] = {};
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			const size_t i = (size_t)z * W + x;
			if (!m.sea[i])
				continue;
			const int r = m.region[i];
			if (x == 0 || z == 0 || x == W - 1 || z == H - 1)
				edgeTiles[r]++;
			else {
				const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
				for (const auto& q : nb)
					if (!t->getTile(q[0], q[1])->fullOfWater) {
						shoreTiles[r]++;
						break;
					}
			}
		}
	for (int r = 0; r < TIDE_REGIONS; r++) {
		const float open = edgeTiles[r] + shoreTiles[r] > 0 ? (float)edgeTiles[r] / (float)(edgeTiles[r] + shoreTiles[r]) : 1.0f;
		const float openRange = s.tideRange >= 0.0f ? s.tideRange : TIDE_OPEN_RANGE;
		m.enclosed[r] = open < 0.1f;
		m.range[r] = TIDE_ENCLOSED_RANGE + (openRange - TIDE_ENCLOSED_RANGE) * Smooth(0.03f, 0.2f, open);
		if (s.tideRange >= 0.0f && openRange < TIDE_ENCLOSED_RANGE)
			m.range[r] = openRange;
		if (s.tideRegionRange[r] >= 0.0f)
			m.range[r] = s.tideRegionRange[r];
		m.range[r] = std::clamp(m.range[r], 0.0f, TIDE_MOST_RANGE);
		m.lag[r] = s.tideRegionLag[r] >= 0.0f ? s.tideRegionLag[r] : s.tideLag;
		if (ranges && r < ranges->regions) {
			m.range[r] = ranges->range[r];
			m.lag[r] = ranges->lag[r];
			m.enclosed[r] = ranges->enclosed[r];
		}
		if (r < used)
			printf("Tides: region %d: %d tiles on the map's edge, %d on its shore: spring range %.2f m, lag %.2f%s\n", r, edgeTiles[r], shoreTiles[r], m.range[r], m.lag[r], m.enclosed[r] ? " (enclosed)" : "");
	}
	// the shelf: the share of the sea within 8 tiles shallower than 3 m (summed areas)
	std::vector<int> shallowSum((size_t)(W + 1) * (H + 1), 0), seaSum((size_t)(W + 1) * (H + 1), 0);
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			const size_t i = (size_t)z * W + x;
			const int a = m.sea[i] && t->getTile(x, z)->waterLevel - bed(x, z) < 3.0f ? 1 : 0;
			const size_t o = (size_t)(z + 1) * (W + 1) + x + 1;
			shallowSum[o] = a + shallowSum[o - 1] + shallowSum[o - (W + 1)] - shallowSum[o - (W + 1) - 1];
			seaSum[o] = m.sea[i] + seaSum[o - 1] + seaSum[o - (W + 1)] - seaSum[o - (W + 1) - 1];
		}
	auto box = [&](const std::vector<int>& sum, int x, int z, int r) {
		const int x0 = std::max(0, x - r), x1 = std::min(W, x + r + 1), z0 = std::max(0, z - r), z1 = std::min(H, z + r + 1);
		return sum[(size_t)z1 * (W + 1) + x1] - sum[(size_t)z0 * (W + 1) + x1] - sum[(size_t)z1 * (W + 1) + x0] + sum[(size_t)z0 * (W + 1) + x0];
	};
	// the bay: how far each sea tile is from the open edge through the sea (4 neighbours)
	std::vector<int> fromEdge(N, -1);
	std::deque<int> queue;
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++)
			if ((x == 0 || z == 0 || x == W - 1 || z == H - 1) && m.sea[(size_t)z * W + x]) {
				fromEdge[(size_t)z * W + x] = 0;
				queue.push_back(z * W + x);
			}
	while (!queue.empty()) {
		const int i = queue.front();
		queue.pop_front();
		const int x = i % W, z = i / W;
		const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
		for (const auto& q : nb) {
			if (q[0] < 0 || q[1] < 0 || q[0] >= W || q[1] >= H)
				continue;
			const int j = q[1] * W + q[0];
			if (m.sea[j] && fromEdge[j] < 0) {
				fromEdge[j] = fromEdge[i] + 1;
				queue.push_back(j);
			}
		}
	}
	std::vector<float> raw(N, 0.0f);
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			const size_t i = (size_t)z * W + x;
			if (!m.sea[i])
				continue;
			const int seaNear = box(seaSum, x, z, 8);
			const float shelf = 1.0f + 0.6f * (seaNear > 0 ? (float)box(shallowSum, x, z, 8) / seaNear : 0.0f);
			const float bay = 1.0f + 0.4f * Smooth(20.0f, 120.0f, (float)std::max(fromEdge[i], 0));
			raw[i] = shelf * bay;
		}
	// smoothed over 4 tiles (the water's surface has no steps), at most the most range
	std::vector<float> rawSum((size_t)(W + 1) * (H + 1), 0.0f);
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			const size_t o = (size_t)(z + 1) * (W + 1) + x + 1;
			rawSum[o] = raw[(size_t)z * W + x] + rawSum[o - 1] + rawSum[o - (W + 1)] - rawSum[o - (W + 1) - 1];
		}
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			const size_t i = (size_t)z * W + x;
			if (!m.sea[i])
				continue;
			const int x0 = std::max(0, x - 4), x1 = std::min(W, x + 5), z0 = std::max(0, z - 4), z1 = std::min(H, z + 5);
			const float total = rawSum[(size_t)z1 * (W + 1) + x1] - rawSum[(size_t)z0 * (W + 1) + x1] - rawSum[(size_t)z1 * (W + 1) + x0] + rawSum[(size_t)z0 * (W + 1) + x0];
			const int count = box(seaSum, x, z, 4);
			float f = count > 0 ? total / count : raw[i];
			const float range = m.range[m.region[i]];
			if (range * f > TIDE_MOST_RANGE)
				f = range > 0.0f ? TIDE_MOST_RANGE / range : 0.0f;
			m.factor[i] = range > 0.0f ? f : 0.0f;
			m.high[i] = t->getTile(x, z)->waterLevel;
		}
	// the estuaries: the river and lake water at the sea's level joined to it, the tide fading out
	// over TIDE_ESTUARY_TILES (not up a sloped river: its surface runs down to the sea)
	std::vector<int> steps(N, -1);
	std::vector<float> source(N, 0.0f);
	for (size_t i = 0; i < N; i++)
		if (m.sea[i]) {
			steps[i] = 0;
			queue.push_back((int)i);
		}
	while (!queue.empty()) {
		const int i = queue.front();
		queue.pop_front();
		if (steps[i] >= (int)TIDE_ESTUARY_TILES)
			continue;
		const int x = i % W, z = i / W;
		const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
		for (const auto& q : nb) {
			if (q[0] < 0 || q[1] < 0 || q[0] >= W || q[1] >= H)
				continue;
			const int j = q[1] * W + q[0];
			const Terrain::Tile* tile = t->getTile(q[0], q[1]);
			if (steps[j] >= 0 || !tile->fullOfWater || tile->slopedWater || std::abs(tile->waterLevel - m.high[i]) > 0.05f)
				continue;
			// (no lower than TIDE_ESTUARY_KEEP over its bed, nor more than the tile it is reached
			// from: up the channel the fall only lessens; where the bed allows none, the tide stops)
			const float range = m.range[m.region[i]];
			const float room = std::max(m.high[i] - bed(q[0], q[1]) - TIDE_ESTUARY_KEEP, 0.0f);
			const float fade = (steps[i] == 0 ? m.factor[i] : source[i]) * (1.0f - (steps[i] + 1) / (TIDE_ESTUARY_TILES + 1.0f));
			const float f = std::min({ fade, m.factor[i], range > 0.0f ? room / range : 0.0f });
			if (f <= 0.0f)
				continue;
			steps[j] = steps[i] + 1;
			m.region[j] = m.region[i];
			m.high[j] = m.high[i];
			// (the factor of the sea tile it was reached from, fading by the steps)
			source[j] = steps[i] == 0 ? m.factor[i] : source[i];
			m.factor[j] = f;
			queue.push_back(j);
		}
	}
	// the high water's level also on the land beside the tidal water (3 tiles: the wet band and
	// the swash drawn over it)
	for (size_t i = 0; i < N; i++)
		steps[i] = m.factor[i] > 0.0f ? 0 : -1;
	for (size_t i = 0; i < N; i++)
		if (steps[i] == 0)
			queue.push_back((int)i);
	while (!queue.empty()) {
		const int i = queue.front();
		queue.pop_front();
		if (steps[i] >= 3)
			continue;
		const int x = i % W, z = i / W;
		const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
		for (const auto& q : nb) {
			if (q[0] < 0 || q[1] < 0 || q[0] >= W || q[1] >= H)
				continue;
			const int j = q[1] * W + q[0];
			if (steps[j] >= 0)
				continue;
			steps[j] = steps[i] + 1;
			m.high[j] = m.high[i];
			if (m.region[j] == 255)
				m.region[j] = m.region[i];
			queue.push_back(j);
		}
	}
	size_t tidal = 0;
	float most = 0.0f;
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++)
			if (m.tidal(x, z)) {
				tidal++;
				most = std::max(most, m.springRange(x, z));
			}
	printf("Tides: %zu tidal tiles, spring range up to %.2f m (%.0f ms%s)\n", tidal, most,
		(SDL_GetPerformanceCounter() - started) * 1000.0 / SDL_GetPerformanceFrequency(), seaOwn.empty() ? ", the open sea kept" : "");
	if (!tidal)
		m.regions = 0;
	return m;
}
