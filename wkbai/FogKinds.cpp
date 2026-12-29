// wkbai - the kinds of fog (see FogKinds.h)
// Licensed under the GNU General Public License 3

#include "FogKinds.h"
#include "Climate.h"
#include "Environment.h"
#include "terrain.h"
#include <algorithm>
#include <cmath>
#include <memory>

namespace {
	float Smooth(float a, float b, float x)
	{
		const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
		return t * t * (3.0f - 2.0f * t);
	}
	float Hash01(uint32_t n)
	{
		n ^= n >> 16; n *= 0x7feb352du; n ^= n >> 15; n *= 0x846ca68bu; n ^= n >> 16;
		return (n & 0xFFFFFFu) / 16777216.0f;
	}
	// smooth noise over the blocks, 0-1: a bank of fog is never even
	float BlockNoise(float x, float z)
	{
		const float fx = std::floor(x), fz = std::floor(z);
		const uint32_t ix = (uint32_t)(int)fx, iz = (uint32_t)(int)fz;
		float tx = x - fx, tz = z - fz;
		tx = tx * tx * (3.0f - 2.0f * tx);
		tz = tz * tz * (3.0f - 2.0f * tz);
		auto v = [](uint32_t a, uint32_t b) { return Hash01(a * 73856093u ^ b * 19349663u); };
		const float a = v(ix, iz) + (v(ix + 1, iz) - v(ix, iz)) * tx;
		const float b = v(ix, iz + 1) + (v(ix + 1, iz + 1) - v(ix, iz + 1)) * tx;
		return a + (b - a) * tz;
	}

	// the lowest value within r blocks each way
	std::vector<float> LowestAround(const std::vector<float>& in, int w, int h, int r)
	{
		std::vector<float> row(in.size()), out(in.size());
		for (int z = 0; z < h; z++)
			for (int x = 0; x < w; x++) {
				float v = in[(size_t)z * w + x];
				for (int k = std::max(0, x - r); k <= std::min(w - 1, x + r); k++)
					v = std::min(v, in[(size_t)z * w + k]);
				row[(size_t)z * w + x] = v;
			}
		for (int z = 0; z < h; z++)
			for (int x = 0; x < w; x++) {
				float v = row[(size_t)z * w + x];
				for (int k = std::max(0, z - r); k <= std::min(h - 1, z + r); k++)
					v = std::min(v, row[(size_t)k * w + x]);
				out[(size_t)z * w + x] = v;
			}
		return out;
	}
	// the mean within r blocks each way
	std::vector<float> MeanAround(const std::vector<float>& in, int w, int h, int r)
	{
		std::vector<float> row(in.size()), out(in.size());
		for (int z = 0; z < h; z++)
			for (int x = 0; x < w; x++) {
				float sum = 0.0f;
				int n = 0;
				for (int k = std::max(0, x - r); k <= std::min(w - 1, x + r); k++, n++)
					sum += in[(size_t)z * w + k];
				row[(size_t)z * w + x] = sum / n;
			}
		for (int z = 0; z < h; z++)
			for (int x = 0; x < w; x++) {
				float sum = 0.0f;
				int n = 0;
				for (int k = std::max(0, z - r); k <= std::min(h - 1, z + r); k++, n++)
					sum += row[(size_t)k * w + x];
				out[(size_t)z * w + x] = sum / n;
			}
		return out;
	}
	// metres from each block to the nearest marked one (two passes of a chamfer)
	std::vector<float> Away(const std::vector<uint8_t>& marked, int w, int h)
	{
		std::vector<float> d(marked.size());
		for (size_t i = 0; i < d.size(); i++)
			d[i] = marked[i] ? 0.0f : 1e9f;
		const float A = FogMap::BLOCK, D = FogMap::BLOCK * 1.41421356f;
		auto take = [&](int x, int z, int fx, int fz, float step) {
			if (fx >= 0 && fz >= 0 && fx < w && fz < h)
				d[(size_t)z * w + x] = std::min(d[(size_t)z * w + x], d[(size_t)fz * w + fx] + step);
		};
		for (int z = 0; z < h; z++)
			for (int x = 0; x < w; x++) {
				take(x, z, x - 1, z, A);
				take(x, z, x, z - 1, A);
				take(x, z, x - 1, z - 1, D);
				take(x, z, x + 1, z - 1, D);
			}
		for (int z = h - 1; z >= 0; z--)
			for (int x = w - 1; x >= 0; x--) {
				take(x, z, x + 1, z, A);
				take(x, z, x, z + 1, A);
				take(x, z, x + 1, z + 1, D);
				take(x, z, x - 1, z + 1, D);
			}
		return d;
	}

	// by climate class (Climate.h: classic, oceanic, continental, Mediterranean, steppe, hot desert,
	// river oasis, monsoon, rainforest, subarctic, auto, maritime subarctic) and season (spring,
	// summer, autumn, winter; the two-season climates' dry season is summer's, the wet autumn's)
	const float SPELL_STRENGTH[CLIMATE_COUNT][4] = {
		{ 0.55f, 0.42f, 0.70f, 0.60f }, { 0.60f, 0.48f, 0.80f, 0.72f }, { 0.52f, 0.40f, 0.72f, 0.62f }, { 0.48f, 0.35f, 0.58f, 0.62f },
		{ 0.45f, 0.35f, 0.55f, 0.55f }, { 0.35f, 0.30f, 0.38f, 0.45f }, { 0.42f, 0.35f, 0.48f, 0.55f }, { 0.45f, 0.45f, 0.50f, 0.45f },
		{ 0.38f, 0.38f, 0.40f, 0.38f }, { 0.52f, 0.48f, 0.62f, 0.55f }, { 0.55f, 0.42f, 0.70f, 0.60f }, { 0.62f, 0.62f, 0.70f, 0.58f },
	};
	const float MORNING[CLIMATE_COUNT][4] = {
		{ 0.70f, 0.50f, 1.00f, 0.60f }, { 0.75f, 0.60f, 1.00f, 0.65f }, { 0.65f, 0.55f, 1.00f, 0.50f }, { 0.50f, 0.20f, 0.75f, 0.70f },
		{ 0.40f, 0.15f, 0.55f, 0.45f }, { 0.00f, 0.00f, 0.05f, 0.15f }, { 0.35f, 0.20f, 0.45f, 0.55f }, { 0.50f, 0.55f, 0.80f, 0.60f },
		{ 0.90f, 0.85f, 1.00f, 0.90f }, { 0.60f, 0.70f, 0.90f, 0.30f }, { 0.70f, 0.50f, 1.00f, 0.60f }, { 0.55f, 0.65f, 0.75f, 0.40f },
	};
	const float SEA[CLIMATE_COUNT][4] = {
		{ 1.00f, 0.75f, 0.35f, 0.30f }, { 1.00f, 0.85f, 0.40f, 0.35f }, { 0.90f, 0.70f, 0.30f, 0.25f }, { 0.70f, 0.35f, 0.20f, 0.25f },
		{ 0.70f, 0.45f, 0.25f, 0.25f }, { 0.60f, 0.70f, 0.40f, 0.35f }, { 0.50f, 0.50f, 0.35f, 0.30f }, { 0.30f, 0.30f, 0.20f, 0.30f },
		{ 0.20f, 0.20f, 0.20f, 0.20f }, { 1.00f, 1.00f, 0.50f, 0.30f }, { 1.00f, 0.75f, 0.35f, 0.30f }, { 1.00f, 1.00f, 0.60f, 0.40f },
	};
	const float HILL[CLIMATE_COUNT][4] = {
		{ 0.80f, 0.60f, 0.90f, 0.85f }, { 0.95f, 0.85f, 1.00f, 1.00f }, { 0.75f, 0.60f, 0.85f, 0.75f }, { 0.60f, 0.30f, 0.75f, 0.85f },
		{ 0.45f, 0.25f, 0.50f, 0.55f }, { 0.10f, 0.05f, 0.15f, 0.30f }, { 0.15f, 0.05f, 0.20f, 0.35f }, { 0.70f, 0.55f, 1.00f, 0.60f },
		{ 1.00f, 0.95f, 1.00f, 1.00f }, { 0.80f, 0.75f, 0.90f, 0.70f }, { 0.80f, 0.60f, 0.90f, 0.85f }, { 1.00f, 0.95f, 1.00f, 0.95f },
	};
	float Of(const float table[CLIMATE_COUNT][4], int cls, int season)
	{
		return table[std::clamp(cls, 0, (int)CLIMATE_COUNT - 1)][std::clamp(season, 0, 3)];
	}
}

float FogSpellStrength(int cls, int season, float r1, float r2)
{
	// (two random numbers: most spells near the middle, few at the ends)
	return std::clamp(Of(SPELL_STRENGTH, cls, season) + (r1 + r2 - 1.0f) * 0.45f, 0.2f, 1.0f);
}
float FogSpellDepth(float r) { return 60.0f + 60.0f * r; }
float MorningFogShare(int cls, int season) { return Of(MORNING, cls, season); }
float SeaFogShare(int cls, int season) { return Of(SEA, cls, season); }
float HillFogShare(int cls, int season) { return Of(HILL, cls, season); }

FogMap BuildFogMap(const Terrain* t)
{
	FogMap m;
	const auto [tw, th] = t->getNumPlayableTiles();
	if (tw <= 0 || th <= 0)
		return m;
	const int W = m.width = (tw + 3) / 4, H = m.height = (th + 3) / 4; // (4 tiles of 5 m to a block)
	const size_t n = (size_t)W * H;
	m.ground.assign(n, 0.0f);
	std::vector<uint8_t> water(n, 0), sea(n, 0);
	const bool haveSea = t->seaTiles.size() == (size_t)t->width * t->height;
	double landX = 0.0, landZ = 0.0, seaX = 0.0, seaZ = 0.0, seaHeight = 0.0;
	int landTiles = 0, seaCount = 0;
	for (int bz = 0; bz < H; bz++)
		for (int bx = 0; bx < W; bx++) {
			float sum = 0.0f;
			int tiles = 0, wet = 0, salt = 0;
			for (int z = bz * 4; z < std::min(th, bz * 4 + 4); z++)
				for (int x = bx * 4; x < std::min(tw, bx * 4 + 4); x++) {
					const TerrainTile* tile = t->getPlayableTile(x, z);
					if (!tile)
						continue;
					const int fx = x + t->edge, fz = z + t->edge;
					float y = 0.25f * (t->getVertex(fx, fz) + t->getVertex(fx + 1, fz) + t->getVertex(fx, fz + 1) + t->getVertex(fx + 1, fz + 1));
					tiles++;
					const bool isSea = haveSea && tile->fullOfWater && t->seaTiles[(size_t)fz * t->width + fx];
					if (tile->fullOfWater) {
						y = std::max(y, tile->waterLevel);
						wet++;
					}
					if (isSea) {
						salt++;
						seaCount++;
						seaX += x;
						seaZ += z;
						seaHeight += tile->waterLevel;
					}
					else {
						landTiles++;
						landX += x;
						landZ += z;
					}
					sum += y;
				}
			const size_t i = (size_t)bz * W + bx;
			m.ground[i] = tiles ? sum / tiles : 0.0f;
			water[i] = wet * 4 >= tiles && wet > 0;
			sea[i] = salt * 2 >= tiles && salt > 0;
		}
	std::vector<float> sorted = m.ground;
	std::sort(sorted.begin(), sorted.end());
	m.low = sorted[(size_t)((n - 1) * 0.05)];
	m.high = sorted[(size_t)((n - 1) * 0.98)];
	m.sea = std::find(sea.begin(), sea.end(), (uint8_t)1) != sea.end();
	if (m.sea) {
		m.seaLevel = (float)(seaHeight / seaCount);
		if (landTiles > 0) {
			const float dx = (float)(seaX / seaCount - landX / landTiles), dz = (float)(seaZ / seaCount - landZ / landTiles);
			const float l = std::sqrt(dx * dx + dz * dz);
			if (l > 1e-3f) {
				m.seaDirX = dx / l;
				m.seaDirZ = dz / l;
			}
			// (a straight coast through the middle: the two middles half the map apart)
			m.seaOneWay = std::clamp(l / (0.3f * std::min(tw, th)), 0.0f, 1.0f);
		}
	}
	m.seaAway = m.sea ? Away(sea, W, H) : std::vector<float>(n, 1e9f);
	// the valleys: the floor around a block (200 m each way), the ground's height above it, how
	// much higher the land around rises, and how near water is
	const std::vector<float> around = MeanAround(m.ground, W, H, 5);
	m.floor = MeanAround(LowestAround(m.ground, W, H, 10), W, H, 4);
	const std::vector<float> waterAway = Away(water, W, H);
	m.valley.assign(n, 0.0f);
	for (int bz = 0; bz < H; bz++)
		for (int bx = 0; bx < W; bx++) {
			const size_t i = (size_t)bz * W + bx;
			const float above = m.ground[i] - m.floor[i];
			const float lying = 1.0f - Smooth(7.0f, 22.0f, above);
			const float hollow = Smooth(1.0f, 12.0f, around[i] - m.ground[i]);
			const float damp = 1.0f - Smooth(20.0f, 180.0f, waterAway[i]);
			const float patchy = 0.7f + 0.3f * BlockNoise(bx / 5.0f, bz / 5.0f) + 0.15f * BlockNoise(bx / 2.0f + 31.0f, bz / 2.0f + 17.0f);
			m.valley[i] = std::clamp(lying * (0.45f + 0.4f * hollow + 0.5f * damp) * patchy, 0.0f, 1.0f);
		}
	m.valley = MeanAround(m.valley, W, H, 1);
	return m;
}

const FogMap* PrepareFogMap(Terrain* t)
{
	if (!t)
		return nullptr;
	if (!t->fogMap) {
		const Terrain::AsRead asRead(t);
		PrepareSeaIce(t); // (the open sea's tiles)
		t->fogMap = std::make_shared<const FogMap>(BuildFogMap(t));
	}
	return t->fogMap.get();
}

LocalFog LocalFogAt(const FogMap& m, const EnvironmentState& s, int i)
{
	LocalFog f;
	if (i < 0 || i >= (int)m.ground.size())
		return f;
	f.morning = s.morningFog * m.valley[i];
	if (s.seaFog > 0.0f && m.sea) {
		// thinning over the last 80 m of its reach, and up the land's slopes
		const float inland = 1.0f - Smooth(s.seaReach - 40.0f, s.seaReach + 40.0f, m.seaAway[i]);
		const float up = 1.0f - Smooth(25.0f, 70.0f, m.ground[i] - m.seaLevel);
		f.sea = s.seaFog * inland * up;
	}
	if (s.hillFog > 0.0f)
		f.hill = s.hillFog * Smooth(s.cloudBase - 12.0f, s.cloudBase + 12.0f, m.ground[i]);
	return f;
}

FogGridView g_fogGrid;

void FillFogGrid(FogGridView& grid, const FogMap& m, const EnvironmentState& s)
{
	constexpr int N = FogGridView::SIZE;
	grid.on = false;
	grid.most = 0.0f;
	if (m.ground.empty())
		return;
	// extinction at full strength (1/m): 130 m of sight in morning fog, 360 m in sea
	// fog (a deep bank under the whole view: at 200 m the coast was gone from the game's camera), 160 m in cloud
	constexpr float MORNING_X = 0.030f, SEA_X = 0.011f, HILL_X = 0.025f;
	static std::vector<float> ext, top;
	static std::vector<uint8_t> cloud;
	std::vector<float> hillX, hillTop; // (the cloud on the hills by itself: extinction, and it times its top)
	if (s.hillFog > 0.0f) {
		hillX.assign((size_t)N * N, 0.0f);
		hillTop.assign((size_t)N * N, 0.0f);
	}
	ext.assign((size_t)N * N, 0.0f);
	top.assign((size_t)N * N, 0.0f);
	cloud.assign((size_t)N * N, 0);
	float mostX = 0.0f, topLow = 1e9f, topHigh = -1e9f;
	for (int cz = 0; cz < N; cz++)
		for (int cx = 0; cx < N; cx++) {
			const int x0 = cx * m.width / N, x1 = std::max(x0 + 1, ((cx + 1) * m.width + N - 1) / N);
			const int z0 = cz * m.height / N, z1 = std::max(z0 + 1, ((cz + 1) * m.height + N - 1) / N);
			float x = 0.0f, t = 0.0f, weight = 0.0f, hill = 0.0f, hillT = 0.0f;
			int n = 0;
			for (int z = z0; z < std::min(z1, m.height); z++)
				for (int bx = x0; bx < std::min(x1, m.width); bx++, n++) {
					const int i = z * m.width + bx;
					const LocalFog f = LocalFogAt(m, s, i);
					const float a = f.morning * MORNING_X, b = f.sea * SEA_X, c = f.hill * HILL_X;
					grid.most = std::max(grid.most, f.most());
					hill += c;
					hillT += c * (m.ground[i] + 45.0f);
					const float e = std::max(a, b);
					if (e <= 0.0f)
						continue;
					const float high = a >= b ? std::max(m.floor[i], m.ground[i] - 6.0f) + 12.0f + 16.0f * f.morning
						: std::max(m.seaLevel + 25.0f + 30.0f * f.sea, m.ground[i] + 14.0f);
					x += e;
					t += e * high;
					weight += e;
				}
			const size_t k = (size_t)cz * N + cx;
			if (n > 0 && hill > 0.0f) {
				hillX[k] = hill / n;
				hillTop[k] = hillT / n;
			}
			if (n == 0 || weight <= 0.0f)
				continue;
			ext[k] = x / n;
			top[k] = t / weight;
		}
	// the cloud lies around the hilltops, 60 m out from the slopes and with an even top: just over
	// the ground it was thick in the gullies and thin on the ribs, streaks down the slopes
	if (!hillX.empty()) {
		const float cell = FogMap::BLOCK * std::min(m.width, m.height) / N;
		const int r = std::clamp((int)(60.0f / cell + 0.5f), 1, 8);
		const std::vector<float> meanX = MeanAround(hillX, N, N, r), meanTop = MeanAround(hillTop, N, N, r);
		for (int k = 0; k < N * N; k++) {
			const float e = std::min(2.0f * meanX[k], s.hillFog * HILL_X);
			if (e > ext[k]) {
				ext[k] = e;
				top[k] = meanTop[k] / meanX[k];
				cloud[k] = 1;
			}
		}
	}
	for (int k = 0; k < N * N; k++)
		if (ext[k] > 0.0f) {
			mostX = std::max(mostX, ext[k]);
			topLow = std::min(topLow, top[k]);
			topHigh = std::max(topHigh, top[k]);
		}
	if (mostX < 2e-5f)
		return;
	const float range = std::max(topHigh - topLow, 1.0f);
	for (int k = 0; k < N * N; k += 2) {
		uint32_t two = 0;
		for (int j = 0; j < 2; j++) {
			const uint32_t e = (uint32_t)std::clamp((int)(ext[k + j] / mostX * 255.0f + 0.5f), 0, 255);
			const uint32_t h = e ? (uint32_t)std::clamp((int)((top[k + j] - topLow) / range * 127.0f + 0.5f), 0, 127) : 0u;
			two |= (e | h << 8 | (uint32_t)cloud[k + j] << 15) << (16 * j);
		}
		grid.cells[k / 2] = two;
	}
	const float info[8] = { 1.0f, 1.0f / (m.width * FogMap::BLOCK), 1.0f / (m.height * FogMap::BLOCK), topLow,
		range, mostX, s.cloudBase, topLow + range };
	std::copy(std::begin(info), std::end(info), grid.info);
	grid.on = true;
}

void FogToSight(NightSight& sight, const EnvironmentState& s, Terrain* t)
{
	sight.fog.clear();
	sight.fogWidth = sight.fogHeight = 0;
	if (!s.fogKinds || (s.morningFog <= 0.0f && s.seaFog <= 0.0f && s.hillFog <= 0.0f))
		return;
	const FogMap* m = PrepareFogMap(t);
	if (!m || m->ground.empty())
		return;
	// the strengths in twentieths, as the factor's own steps: a change smaller than one moves nothing
	for (int k = 0; k <= NightSight::FOG_STEPS; k++) {
		const float fog = std::max(s.fog, (float)k / NightSight::FOG_STEPS);
		const float f = s.sightClear * (1.0f - FOG_KINDS_SIGHT * fog);
		sight.fogFactor[k] = std::min(sight.factor, std::clamp(std::round(f / 0.05f) * 0.05f, LeastSight(true, fog), 1.0f));
	}
	std::vector<uint8_t> fog(m->ground.size());
	bool any = false;
	for (size_t i = 0; i < fog.size(); i++) {
		fog[i] = (uint8_t)std::clamp((int)std::floor(LocalFogAt(*m, s, (int)i).most() * NightSight::FOG_STEPS + 0.5f), 0, NightSight::FOG_STEPS);
		any |= fog[i] != 0;
	}
	if (!any)
		return;
	sight.fog = std::move(fog);
	sight.fogWidth = m->width;
	sight.fogHeight = m->height;
}
