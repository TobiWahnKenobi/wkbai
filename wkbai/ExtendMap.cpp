// wkbai - Extend map: the land continued beyond a map's edge (a graphics setting)
// Licensed under the GNU General Public License 3

#include "ExtendMap.h"
#include "terrain.h"
#include "WaterDesign.h"
#include "Environment.h"
#include "FarLandCache.h"
#include "file.h"
#include "gfx/bitmap.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <chrono>
#include <deque>
#include <iterator>
#include <map>
#include <queue>
#include <string>
#include <vector>
#include <thread>
#include <atomic>

namespace {

// bumped whenever the generator's output changes (the cache's key, phase 5)
constexpr uint64_t GENERATOR_VERSION = 2;

// the near ring's reach at "Near"
constexpr int NEAR_TILES = 64;

// ---------------------------------------------------------------------------------------------
// Hashing and noise: every random choice from the map's seed and a place, never a std::
// distribution, so the same map gives the same land on every load

// f(i) for i in 0..n-1 on all the processor's cores (the far rings' heights and normals: every
// call independent, the land's functions only read)
template <class F> void ParallelFor(int n, F&& f)
{
	const int T = std::max(1, std::min((int)std::thread::hardware_concurrency(), n));
	std::atomic<int> next{ 0 };
	std::vector<std::thread> threads;
	for (int t = 0; t < T; t++)
		threads.emplace_back([&]() {
			for (int i; (i = next++) < n;)
				f(i);
		});
	for (std::thread& t : threads)
		t.join();
}

uint64_t Fnv1a(uint64_t h, const void* data, size_t size)
{
	const uint8_t* p = (const uint8_t*)data;
	for (size_t i = 0; i < size; i++) {
		h ^= p[i];
		h *= 0x100000001B3ull;
	}
	return h;
}
uint64_t Mix(uint64_t x)
{
	x += 0x9E3779B97F4A7C15ull;
	x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
	x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
	return x ^ (x >> 31);
}
// The generator's version: raised with every change to what BuildExtendedTerrain's far part makes
// (FarLandCache: entries of another version are misses)
// (7: the far vertices' forest share in their colour's alpha, the far land's trees; 5 and 6 are
// claude/farland-fixes' and map-from-reference's; 8: dry land, a desert map's far land sand, few trees)
constexpr uint32_t EXTEND_MAP_ALGORITHM = 8;

// A river's valley: its sides rising from the water, steeper farther out, until they meet the
// land. Out to RIVER_VALLEY_REACH tiles, fading out over the last 10 (cut off at 20 tiles, a river
// low in high land had stood in a trench with walls of up to 90 units at its edge, The Bad Place
// in the play test of 2026-11-15; at 60 the side stands some 270 units over the water)
constexpr float RIVER_VALLEY_REACH = 60.0f;
inline float RiverValleySide(float level, float u) { return level + 0.35f + 1.1f * u * (0.4f + 0.06f * u); }
inline float RiverValley(float v, float level, float u)
{
	const float fade = std::clamp((RIVER_VALLEY_REACH - u) / 10.0f, 0.0f, 1.0f);
	return v + (std::min(v, RiverValleySide(level, u)) - v) * fade;
}

uint64_t HashAt(uint64_t seed, int x, int z, int salt)
{
	return Mix(seed ^ Mix(((uint64_t)(uint32_t)x << 32) ^ (uint32_t)z ^ ((uint64_t)salt << 56)));
}
float Unit(uint64_t h) { return (float)(h >> 40) * (1.0f / 16777216.0f); } // 0 to 1

// gradient noise with its derivatives (quintic fade), about -1 to 1, a cell per unit of (x, z):
// a random direction at each lattice point, so unlike value noise it shows no squares
struct Noise { float v, dx, dz; };
Noise ValueNoiseD(uint64_t seed, float x, float z, int salt)
{
	const int ix = (int)std::floor(x), iz = (int)std::floor(z);
	const float fx = x - ix, fz = z - iz;
	const float ux = fx * fx * fx * (fx * (fx * 6 - 15) + 10), uz = fz * fz * fz * (fz * (fz * 6 - 15) + 10);
	const float dux = 30 * fx * fx * (fx * (fx - 2) + 1), duz = 30 * fz * fz * (fz * (fz - 2) + 1);
	auto grad = [&](int a, int b, float& gx, float& gz) {
		const float ang = Unit(HashAt(seed, ix + a, iz + b, salt)) * 6.2831853f;
		gx = std::cos(ang);
		gz = std::sin(ang);
	};
	float gax, gaz, gbx, gbz, gcx, gcz, gdx, gdz;
	grad(0, 0, gax, gaz);
	grad(1, 0, gbx, gbz);
	grad(0, 1, gcx, gcz);
	grad(1, 1, gdx, gdz);
	const float va = gax * fx + gaz * fz, vb = gbx * (fx - 1) + gbz * fz;
	const float vc = gcx * fx + gcz * (fz - 1), vd = gdx * (fx - 1) + gdz * (fz - 1);
	const float k = va - vb - vc + vd;
	const float v = va + ux * (vb - va) + uz * (vc - va) + ux * uz * k;
	const float dx = gax + ux * (gbx - gax) + uz * (gcx - gax) + ux * uz * (gax - gbx - gcx + gdx) + dux * (uz * k + vb - va);
	const float dz = gaz + ux * (gbz - gaz) + uz * (gcz - gaz) + ux * uz * (gaz - gbz - gcz + gdz) + duz * (ux * k + vc - va);
	constexpr float S = 1.4f;
	return { v * S, dx * S, dz * S };
}
float ValueNoise(uint64_t seed, float x, float z, int salt) { return ValueNoiseD(seed, x, z, salt).v; }

// each octave turned against the one before, so no direction lines up
constexpr float OCT_C = 0.8525f, OCT_S = 0.5227f; // cos, sin of 0.55 rad
inline void Turn(float& x, float& z) { const float t = OCT_C * x - OCT_S * z; z = OCT_S * x + OCT_C * z; x = t; }

// An octave's share at a sample spacing `foot` (tiles): all of it while its cells are at least
// twice the spacing, none at the spacing (the far rings' coarse grids: their octaves finer than the
// grid aliased into spikes, the play test of 2026-11-10); 0 keeps every octave
inline float OctaveShare(float wavelength, float foot)
{
	return foot <= 0 ? 1.0f : std::clamp(wavelength / foot - 1.0f, 0.0f, 1.0f);
}

// fBm, -1 to 1 (about), the first octave's cells `cell` tiles wide
float Fbm(uint64_t seed, float x, float z, float cell, int octaves, int salt, float foot = 0)
{
	float s = 0, a = 1, t = 0, qx = x / cell, qz = z / cell, l = cell;
	for (int o = 0; o < octaves; o++) {
		const float k = OctaveShare(l, foot);
		if (k > 0)
			s += k * a * ValueNoise(seed, qx + o * 17.3f, qz - o * 9.1f, salt + o);
		t += a;
		a *= 0.5f;
		qx *= 2.03f;
		qz *= 2.03f;
		l /= 2.03f;
		Turn(qx, qz);
	}
	return s / t;
}

// Hills that look worn: each octave damped where the octaves before it are steep, so slopes
// stay smooth and the detail gathers in the valleys and on the tops (as erosion leaves them)
float ErodedFbm(uint64_t seed, float x, float z, float cell, int octaves, int salt, float foot = 0)
{
	float s = 0, a = 1, t = 0, qx = x / cell, qz = z / cell, gx = 0, gz = 0, l = cell;
	float rc = 1, rs = 0; // the octave's turn so far, to bring its slope back to the first's frame
	for (int o = 0; o < octaves; o++) {
		const Noise n = ValueNoiseD(seed, qx + o * 31.7f, qz + o * 11.9f, salt + o);
		const float k = OctaveShare(l, foot);
		gx += k * (rc * n.dx + rs * n.dz);
		gz += k * (-rs * n.dx + rc * n.dz);
		s += k * a * n.v / (1.0f + 0.6f * (gx * gx + gz * gz));
		t += a;
		a *= 0.5f;
		qx *= 2.0f;
		qz *= 2.0f;
		l *= 0.5f;
		Turn(qx, qz);
		const float nc = rc * OCT_C - rs * OCT_S;
		rs = rs * OCT_C + rc * OCT_S;
		rc = nc;
	}
	return s / t;
}

// Mountain ranges: ridged multifractal, 0 (valleys) to about 1 (crests); each octave weighted
// by the one before, so the ridges branch and sharpen at the top
float Ridged(uint64_t seed, float x, float z, float cell, int octaves, int salt, float foot = 0)
{
	float s = 0, a = 1, t = 0, qx = x / cell, qz = z / cell, w = 1, l = cell;
	for (int o = 0; o < octaves; o++) {
		const float k = OctaveShare(l, foot);
		// (an octave left out counts at its mean, a third of its weight: the ranges keep their height)
		// (a soft crest, the softer the coarser the samples: |v| as sqrt(v² + e); the sharp
		// crest drew spiky mountains far out, the play test of 2026-11-10)
		// (rounder still: rows of thin spikes, the play test of 2026-11-11)
		const float e = 0.05f + 0.06f * std::min(foot / 16.0f, 1.0f);
		const float nv = k > 0 ? ValueNoise(seed, qx + o * 5.3f, qz + o * 23.1f, salt + o) : 0.0f;
		float n = k > 0 ? 1.0f - std::sqrt(nv * nv + e) + std::sqrt(e) : 0.0f;
		n = (n * n * k + (1.0f - k) / 3.0f) * w;
		w = std::clamp(n * 1.8f, 0.0f, 1.0f);
		s += a * n;
		t += a;
		a *= 0.5f;
		qx *= 2.1f;
		qz *= 2.1f;
		l /= 2.1f;
		Turn(qx, qz);
	}
	return s / t;
}

uint64_t MapSeed(const Terrain& map)
{
	uint64_t h = Fnv1a(0xCBF29CE484222325ull, &GENERATOR_VERSION, sizeof(GENERATOR_VERSION));
	if (!map.bcmData.empty())
		h = Fnv1a(h, map.bcmData.data(), map.bcmData.size());
	else
		h = Fnv1a(h, map.mapFile.data(), map.mapFile.size());
	h = Fnv1a(h, map.vertices.data(), map.vertices.size());
	if (!map.heightFraction.empty())
		h = Fnv1a(h, map.heightFraction.data(), map.heightFraction.size());
	return h;
}

// the map's sloped rivers' surface (Terrain::slopedSurface) into the bigger copy, n tiles in
static void CopySlopedSurface(const Terrain& map, Terrain& ext, int n)
{
	ext.slopedSurface.clear();
	ext.slopedCut.clear();
	if (map.slopedSurface.empty())
		return;
	ext.slopedSurface.assign((size_t)(ext.width + 1) * (ext.height + 1), Terrain::NO_SLOPED_SURFACE);
	// (and how far it was lowered to the ground at each, for drawing: Terrain::slopedCut)
	if (map.slopedCut.size() == map.slopedSurface.size())
		ext.slopedCut.assign(ext.slopedSurface.size(), 0.0f);
	for (int z = 0; z <= map.height; z++)
		for (int x = 0; x <= map.width; x++) {
			ext.slopedSurface[(size_t)(z + n) * (ext.width + 1) + (x + n)] = map.slopedSurface[(size_t)z * (map.width + 1) + x];
			if (!ext.slopedCut.empty())
				ext.slopedCut[(size_t)(z + n) * (ext.width + 1) + (x + n)] = map.slopedCut[(size_t)z * (map.width + 1) + x];
		}
}

std::shared_ptr<WaterDesign> ShiftedDesign(const std::shared_ptr<WaterDesign>& design, int W, int H, int n)
{
	if (!design)
		return nullptr;
	auto d = std::make_shared<WaterDesign>(*design); // the waterways and placed falls are in world units
	d->width = W;
	d->height = H;
	d->surface.assign((size_t)W * H, (char)WaterDesign::AUTO);
	for (int z = 0; z < design->height; z++)
		for (int x = 0; x < design->width; x++)
			d->surface[(size_t)(z + n) * W + (x + n)] = design->at(x, z);
	return d;
}

void SetSteps(Terrain& ext, size_t i, float height)
{
	const float steps = std::clamp(height / ext.scale, 0.0f, 255.0f);
	const int whole = std::min((int)steps, 255);
	ext.vertices[i] = (uint8_t)whole;
	ext.heightFraction[i] = (uint8_t)std::clamp((int)((steps - whole) * 256.0f), 0, 255);
}

// ---------------------------------------------------------------------------------------------
// The map's materials and its transition tiles

enum Kind { K_GRASS, K_ROCK, K_SNOW, K_SAND, K_FOREST, K_DIRT, K_OTHER };
Kind KindOf(const std::string& name)
{
	std::string n = name;
	for (char& c : n)
		c = (char)toupper((unsigned char)c);
	auto has = [&](const char* s) { return n.find(s) != std::string::npos; };
	if (has("SNOW") || has("ICE")) return K_SNOW;
	if (has("ROCK") && !has("GRASS")) return K_ROCK;
	if (has("MOUNTAIN") || has("CLIFF") || has("SCREE")) return K_ROCK;
	if (has("SAND") || has("BEACH") || has("SHALLOW")) return K_SAND;
	if (has("FOREST")) return K_FOREST;
	if (has("EARTH") || has("DIRT") || has("MUD") || has("FIELD")) return K_DIRT;
	if (has("GRASS") || has("HILL") || has("SHRUB")) return K_GRASS;
	return K_OTHER;
}

// A tile's corners in the order the renderer gives its vertices: 0 (x, z), 1 (x + 1, z),
// 2 (x + 1, z + 1), 3 (x, z + 1). localCorner[i]: which corner of the texture's own picture lies
// at corner i, for the tile's turn and flips (as TileCornerUVs in EnhancedTerrainData.cpp:
// picture corners 0 (u0, v0), 1 (u1, v0), 2 (u1, v1), 3 (u0, v1))
std::array<int, 4> LocalCorners(int rotBits, bool xf, bool zf)
{
	std::array<int, 4> c = { 0, 1, 2, 3 };
	const bool xflip = xf != (bool)(rotBits & 2);
	const bool zflip = zf != (bool)(rotBits & 2);
	if (!xflip) {
		std::swap(c[0], c[3]);
		std::swap(c[1], c[2]);
	}
	if (zflip) {
		std::swap(c[0], c[1]);
		std::swap(c[2], c[3]);
	}
	if (rotBits & 1) {
		const int t = c[0];
		c[0] = c[1];
		c[1] = c[2];
		c[2] = c[3];
		c[3] = t;
	}
	return c;
}

struct Oriented { TerrainTexture* tex; uint8_t rot, xf, zf; };

struct Materials {
	std::vector<TerrainTextureGroup*> groups; // the materials (groups without a '-')
	std::vector<Kind> kinds;
	std::map<const TerrainTextureGroup*, int> index;
	// per transition texture: its picture's corners' materials (indices)
	std::map<const TerrainTexture*, std::array<int, 4>> transitionCorners;
	// per pair of materials (a < b) and pattern (bit i: corner i is b): the tiles that fit
	std::map<std::pair<int, int>, std::array<std::vector<Oriented>, 16>> fits;
	std::vector<std::array<float, 3>> colour; // each material's mean colour (0-255)
	bool hasPair(int a, int b) const { return fits.count({ std::min(a, b), std::max(a, b) }) != 0; }
	int find(Kind k, const std::vector<int>& counts) const
	{
		int best = -1;
		for (size_t i = 0; i < groups.size(); i++)
			if (kinds[i] == k && (best < 0 || counts[i] > counts[best]))
				best = (int)i;
		return best;
	}
};

struct Rgb { double r = 0, g = 0, b = 0, n = 0; };

Materials AnalyseMaterials(const Terrain& map)
{
	Materials m;
	const TerrainTextureDatabase& db = map.textures();
	for (const auto& [name, grp] : db.groups)
		if (name.find('-') == std::string::npos && !grp->textures.empty()) {
			m.index[grp.get()] = (int)m.groups.size();
			m.groups.push_back(grp.get());
			m.kinds.push_back(KindOf(name));
		}
	// the pictures' pixels (the atlases, at whatever size they are)
	std::map<std::string, Bitmap> atlases;
	auto atlas = [&](const std::string& file) -> const Bitmap& {
		auto it = atlases.find(file);
		if (it == atlases.end())
			it = atlases.emplace(file, Bitmap::loadBitmap(("Maps\\Map_Textures\\" + file).c_str()).convertToR8G8B8A8()).first;
		return it->second;
	};
	// a picture's mean colour over a part of it (fractions of the piece, u0..u1 x v0..v1)
	auto mean = [&](const TerrainTexture* t, float u0, float v0, float u1, float v1) {
		Rgb c;
		const Bitmap& a = atlas(t->file);
		if (a.width <= 0 || a.height <= 0)
			return c;
		const float sx = a.width / 256.0f, sy = a.height / 256.0f;
		const int x0 = (int)((t->startx + u0 * t->width) * sx), x1 = std::max(x0 + 1, (int)((t->startx + u1 * t->width) * sx));
		const int y0 = (int)((t->starty + v0 * t->height) * sy), y1 = std::max(y0 + 1, (int)((t->starty + v1 * t->height) * sy));
		for (int y = std::max(y0, 0); y < std::min(y1, a.height); y++)
			for (int x = std::max(x0, 0); x < std::min(x1, a.width); x++) {
				const uint8_t* p = &a.pixels[((size_t)y * a.width + x) * 4];
				c.r += p[0]; c.g += p[1]; c.b += p[2]; c.n += 1;
			}
		if (c.n > 0) { c.r /= c.n; c.g /= c.n; c.b /= c.n; }
		return c;
	};
	std::vector<Rgb> matColour(m.groups.size());
	std::vector<bool> matDone(m.groups.size(), false);
	auto materialColour = [&](int i) -> const Rgb& {
		if (!matDone[i]) {
			Rgb s;
			for (const auto& [id, t] : m.groups[i]->textures) {
				const Rgb c = mean(t.get(), 0, 0, 1, 1);
				s.r += c.r; s.g += c.g; s.b += c.b; s.n += 1;
			}
			if (s.n > 0) { s.r /= s.n; s.g /= s.n; s.b /= s.n; }
			matColour[i] = s;
			matDone[i] = true;
		}
		return matColour[i];
	};
	auto dist = [](const Rgb& a, const Rgb& b) { return (a.r - b.r) * (a.r - b.r) + (a.g - b.g) * (a.g - b.g) + (a.b - b.b) * (a.b - b.b); };
	// The transitions: "A-B" between two materials. Each corner of each picture is the material
	// its colour is closer to (a fifth of the piece at the corner, as the splat terrain did)
	for (const auto& [name, grp] : db.groups) {
		const size_t dash = name.find('-');
		if (dash == std::string::npos)
			continue;
		auto ga = db.groups.find(name.substr(0, dash)), gb = db.groups.find(name.substr(dash + 1));
		if (ga == db.groups.end() || gb == db.groups.end() || !m.index.count(ga->second.get()) || !m.index.count(gb->second.get()))
			continue;
		const int a = m.index[ga->second.get()], b = m.index[gb->second.get()];
		if (a == b)
			continue;
		const Rgb& ca = materialColour(a);
		const Rgb& cb = materialColour(b);
		if (dist(ca, cb) < 25.0)
			continue; // too alike to tell the corners apart
		const std::pair<int, int> key{ std::min(a, b), std::max(a, b) };
		for (const auto& [id, t] : grp->textures) {
			constexpr float K = 0.2f;
			const float box[4][4] = { { 0, 0, K, K }, { 1 - K, 0, 1, K }, { 1 - K, 1 - K, 1, 1 }, { 0, 1 - K, K, 1 } };
			std::array<int, 4> corners;
			int bs = 0;
			for (int k = 0; k < 4; k++) {
				const Rgb c = mean(t.get(), box[k][0], box[k][1], box[k][2], box[k][3]);
				corners[k] = dist(c, ca) <= dist(c, cb) ? a : b;
				bs += corners[k] == b;
			}
			if (bs == 0 || bs == 4)
				continue; // a picture all of one: no use as a transition
			m.transitionCorners[t.get()] = corners;
			auto& table = m.fits[key];
			for (int rot = 0; rot < 4; rot++)
				for (int xf = 0; xf < 2; xf++)
					for (int zf = 0; zf < 2; zf++) {
						const std::array<int, 4> lc = LocalCorners(rot, xf != 0, zf != 0);
						int bits = 0;
						for (int i = 0; i < 4; i++)
							if (corners[lc[i]] == key.second)
								bits |= 1 << i;
						table[bits].push_back({ t.get(), (uint8_t)rot, (uint8_t)xf, (uint8_t)zf });
					}
		}
	}
	m.colour.resize(m.groups.size());
	for (size_t i = 0; i < m.groups.size(); i++) {
		const Rgb& c = materialColour((int)i);
		m.colour[i] = { (float)c.r, (float)c.g, (float)c.b };
		// a rock material whose picture is near white and grey is the mountains' snow, whatever its
		// name (MOUNTAIN1, the snowy peaks': the far land had found no snow on the map and left
		// its mountains bare beside the map's white one, the play test of 2026-11-29)
		const double lum = 0.299 * c.r + 0.587 * c.g + 0.114 * c.b;
		const double spread = std::max({ c.r, c.g, c.b }) - std::min({ c.r, c.g, c.b });
		if (m.kinds[i] == K_ROCK && c.n > 0 && lum >= 165 && spread <= 40) {
			m.kinds[i] = K_SNOW;
			printf("Extend map: %s is snowy by its colour (%.0f %.0f %.0f)\n", m.groups[i]->name.c_str(), c.r, c.g, c.b);
		}
	}
	// a pair with none that fits is no pair
	for (auto it = m.fits.begin(); it != m.fits.end();) {
		bool any = false;
		for (int p = 1; p < 15; p++)
			any = any || !it->second[p].empty();
		it = any ? std::next(it) : m.fits.erase(it);
	}
	return m;
}

// A map tile's corners' materials (-1: unknown)
std::array<int, 4> TileCornerMaterials(const Materials& m, const Terrain::Tile* t)
{
	std::array<int, 4> out = { -1, -1, -1, -1 };
	if (!t || !t->texture)
		return out;
	auto mi = m.index.find(t->texture->grp);
	if (mi != m.index.end()) {
		out.fill(mi->second);
		return out;
	}
	auto tc = m.transitionCorners.find(t->texture);
	if (tc == m.transitionCorners.end())
		return out;
	const std::array<int, 4> lc = LocalCorners(t->rot, t->xflip, t->zflip);
	for (int i = 0; i < 4; i++)
		out[i] = tc->second[lc[i]];
	return out;
}

// ---------------------------------------------------------------------------------------------
// The smooth surface between fixed values: Laplace's equation, by Gauss-Seidel from coarse to
// fine (each level starts from the one below, so a wide grid settles in a few sweeps)
void SolveMembrane(std::vector<float>& v, const std::vector<uint8_t>& fixed, int W, int H)
{
	if (W <= 48 || H <= 48) {
		for (int it = 0; it < 400; it++)
			for (int z = 0; z < H; z++)
				for (int x = 0; x < W; x++) {
					const size_t i = (size_t)z * W + x;
					if (fixed[i])
						continue;
					float s = 0;
					int n = 0;
					if (x > 0) { s += v[i - 1]; n++; }
					if (x < W - 1) { s += v[i + 1]; n++; }
					if (z > 0) { s += v[i - W]; n++; }
					if (z < H - 1) { s += v[i + W]; n++; }
					v[i] = s / n;
				}
		return;
	}
	const int cw = (W + 1) / 2, ch = (H + 1) / 2;
	std::vector<float> cv((size_t)cw * ch, 0.0f);
	std::vector<uint8_t> cf((size_t)cw * ch, 0);
	for (int z = 0; z < ch; z++)
		for (int x = 0; x < cw; x++) {
			float s = 0, sa = 0;
			int nf = 0, na = 0;
			for (int dz = 0; dz < 2; dz++)
				for (int dx = 0; dx < 2; dx++) {
					const int fx = std::min(2 * x + dx, W - 1), fz = std::min(2 * z + dz, H - 1);
					const size_t i = (size_t)fz * W + fx;
					sa += v[i];
					na++;
					if (fixed[i]) { s += v[i]; nf++; }
				}
			cv[(size_t)z * cw + x] = nf ? s / nf : sa / na;
			cf[(size_t)z * cw + x] = nf > 0;
		}
	SolveMembrane(cv, cf, cw, ch);
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			const size_t i = (size_t)z * W + x;
			if (!fixed[i])
				v[i] = cv[(size_t)std::min(z / 2, ch - 1) * cw + std::min(x / 2, cw - 1)];
		}
	for (int it = 0; it < 24; it++)
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				const size_t i = (size_t)z * W + x;
				if (fixed[i])
					continue;
				float s = 0;
				int n = 0;
				if (x > 0) { s += v[i - 1]; n++; }
				if (x < W - 1) { s += v[i + 1]; n++; }
				if (z > 0) { s += v[i - W]; n++; }
				if (z < H - 1) { s += v[i + W]; n++; }
				v[i] = s / n;
			}
}

// the point of the rectangle [0, w] x [0, h]'s border nearest to (x, z)
void NearestOnBorder(float x, float z, float w, float h, float& bx, float& bz)
{
	bx = std::clamp(x, 0.0f, w);
	bz = std::clamp(z, 0.0f, h);
	if (bx > 0 && bx < w && bz > 0 && bz < h) {
		const float d[4] = { bx, w - bx, bz, h - bz };
		const int k = (int)(std::min_element(d, d + 4) - d);
		if (k == 0) bx = 0; else if (k == 1) bx = w; else if (k == 2) bz = 0; else bz = h;
	}
}

} // namespace

int ExtendMapTiles(int setting, int detail)
{
	// with the far rings, wider at a higher detail: the textures fade over the near ring, so the
	// fade lasts longer the higher the quality (the play test of 2026-11-11)
	if (setting >= 2)
		return std::array<int, 4>{ 48, NEAR_TILES, 96, 112 }[std::clamp(detail, 0, 3)];
	return setting >= 1 ? NEAR_TILES : 0;
}

int ExtendMapFarRings(int setting)
{
	return setting >= 3 ? 7 : setting == 2 ? 4 : 0;
}

void ExtendedTerrainDeleter::operator()(Terrain* t) const
{
	if (!t)
		return;
	if (t->tiles)
		delete[] t->tiles;
	t->tiles = nullptr;
	delete t;
}

ExtendedTerrain BuildExtendedTerrain(const Terrain& map, int n, std::vector<ExtendedTree>* trees, int farRings, FarTerrain* far, int detail, bool shadows)
{
	// (the build's phases timed, for the log)
	auto lapT = std::chrono::steady_clock::now();
	auto lap = [&](const char* phase) {
		const auto now = std::chrono::steady_clock::now();
		printf("Extend map: %s took %lld ms\n", phase, (long long)std::chrono::duration_cast<std::chrono::milliseconds>(now - lapT).count());
		lapT = now;
	};
	const int w = map.width, h = map.height, W = w + 2 * n, H = h + 2 * n;
	ExtendedTerrain ext(new Terrain());
	Terrain& e = *ext;
	e.tiles = nullptr;
	e.width = W;
	e.height = H;
	e.edge = map.edge + n;
	e.scale = map.scale;
	e.fogColor = map.fogColor;
	e.sunColor = map.sunColor;
	e.sunVector = map.sunVector;
	e.texDbPath = map.texDbPath;
	e.skyTextureDirectory = map.skyTextureDirectory;
	e.filePath = map.filePath;
	e.mapFile = map.mapFile;
	e.sharedTexDb = &map.textures();
	e.extendedTiles = n;
	e.waterFrozen = map.waterFrozen;
	e.adaptiveDiagonals = map.adaptiveDiagonals;
	for (Vector3 lake : map.lakes) {
		lake.x += 5.0f * n;
		lake.z += 5.0f * n;
		e.lakes.push_back(lake);
	}
	e.waterDesign = ShiftedDesign(map.waterDesign, W, H, n);
	const uint64_t seed = MapSeed(map);
	const Materials mats = AnalyseMaterials(map);
	const int M = (int)mats.groups.size();

	const int VW = w + 1, VH = h + 1, EW = W + 1, EH = H + 1;
	auto mapV = [&](int x, int z) { return map.getVertex(std::clamp(x, 0, w), std::clamp(z, 0, h)); };
	auto inMapV = [&](int X, int Z) { return X >= n && Z >= n && X <= n + w && Z <= n + h; };
	auto inMapT = [&](int X, int Z) { return X >= n && Z >= n && X < n + w && Z < n + h; };

	// ---- Analysis of the map's edge
	float lo = 1e30f, hi = -1e30f;
	for (int z = 0; z < VH; z++)
		for (int x = 0; x < VW; x++) {
			lo = std::min(lo, mapV(x, z));
			hi = std::max(hi, mapV(x, z));
		}
	const float relief = std::max(hi - lo, 4.0f);
	// per map vertex, fractions of its tiles around (blurred later): rocky or snowy, wet
	std::vector<int> matCount(M, 0);
	std::vector<float> rocky((size_t)VW * VH, 0), wetV((size_t)VW * VH, 0), seaV((size_t)VW * VH, 0);
	// the map's water as the sea or not (a river's, a lake's: KeepOpenSea), for the far water it
	// carries on as
	const std::vector<uint8_t> mapSea = OpenSeaTiles(const_cast<Terrain*>(&map));
	std::vector<int> seamMat((size_t)VW * VH, -1); // the outer tiles' corner materials, on the border
	float snowLine = 1e30f, bedSum = 0, levelSum = 0;
	int bedN = 0;
	std::vector<float> snowHeights;
	std::vector<int> waterMatCount(M, 0);
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++) {
			const Terrain::Tile* t = map.getTile(x, z);
			const std::array<int, 4> cm = TileCornerMaterials(mats, t);
			const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
			for (int k = 0; k < 4; k++) {
				if (cm[k] < 0)
					continue;
				matCount[cm[k]]++;
				const size_t vi = (size_t)cz[k] * VW + cx[k];
				const Kind kd = mats.kinds[cm[k]];
				if (kd == K_ROCK || kd == K_SNOW)
					rocky[vi] += 0.25f;
				if (kd == K_SNOW)
					snowHeights.push_back(mapV(cx[k], cz[k]));
				if (t->fullOfWater)
					waterMatCount[cm[k]]++;
				const bool border = cx[k] == 0 || cz[k] == 0 || cx[k] == w || cz[k] == h;
				if (border && seamMat[vi] < 0)
					seamMat[vi] = cm[k];
			}
			if (t->fullOfWater) {
				const bool seaTile = mapSea.size() == (size_t)w * h && mapSea[(size_t)z * w + x];
				for (int k = 0; k < 4; k++) {
					wetV[(size_t)cz[k] * VW + cx[k]] += 0.25f;
					if (seaTile)
						seaV[(size_t)cz[k] * VW + cx[k]] += 0.25f;
				}
				if (x < 4 || z < 4 || x >= w - 4 || z >= h - 4) {
					bedSum += map.getVertex(x, z);
					levelSum += t->waterLevel;
					bedN++;
				}
			}
		}
	if (!snowHeights.empty()) {
		std::sort(snowHeights.begin(), snowHeights.end());
		snowLine = snowHeights[snowHeights.size() / 5];
	}
	// border vertices with no known material: their neighbour's along the border
	for (int pass = 0; pass < 4; pass++)
		for (int z = 0; z < VH; z++)
			for (int x = 0; x < VW; x++) {
				const size_t i = (size_t)z * VW + x;
				if (seamMat[i] >= 0 || !(x == 0 || z == 0 || x == w || z == h))
					continue;
				for (const auto& [dx, dz] : { std::pair{ 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } }) {
					const int ax = x + dx, az = z + dz;
					if (ax >= 0 && az >= 0 && ax < VW && az < VH && seamMat[(size_t)az * VW + ax] >= 0) {
						seamMat[i] = seamMat[(size_t)az * VW + ax];
						break;
					}
				}
			}
	// (the log: the map's most used materials, with their kinds and colours)
	{
		std::vector<int> order(M);
		for (int i = 0; i < M; i++)
			order[i] = i;
		std::sort(order.begin(), order.end(), [&](int a, int b) { return matCount[a] > matCount[b]; });
		static const char* const KN[] = { "grass", "rock", "snow", "sand", "forest", "dirt", "other" };
		printf("Extend map: the map's materials:");
		for (int q = 0; q < std::min(M, 10) && matCount[order[q]] > 0; q++)
			printf(" %s %d (%s %.0f %.0f %.0f)", mats.groups[order[q]]->name.c_str(), matCount[order[q]], KN[mats.kinds[order[q]]],
				mats.colour[order[q]][0], mats.colour[order[q]][1], mats.colour[order[q]][2]);
		printf("\n");
	}
	const int matGrass = std::max(mats.find(K_GRASS, matCount), 0);
	const int matRock = mats.find(K_ROCK, matCount), matSnow = mats.find(K_SNOW, matCount);
	const int matSand = mats.find(K_SAND, matCount);
	// the map's own ground materials, most used first (at least 1% of its corners)
	std::vector<int> landMats;
	{
		int total = 0;
		for (int c : matCount)
			total += c;
		for (int i = 0; i < M; i++)
			if ((mats.kinds[i] == K_GRASS || mats.kinds[i] == K_DIRT || mats.kinds[i] == K_FOREST) && matCount[i] * 200 >= total)
				landMats.push_back(i);
		std::sort(landMats.begin(), landMats.end(), [&](int a, int b) { return matCount[a] > matCount[b]; });
		// the main ground first
		if (!landMats.empty() && landMats[0] != matGrass) {
			landMats.erase(std::remove(landMats.begin(), landMats.end(), matGrass), landMats.end());
			landMats.insert(landMats.begin(), matGrass);
		}
	}
	// How dry the land is (0 to 1): the map's share of sand among its land grounds, over 30% to
	// 60% (beaches stay under it). A desert map's far land is sand with its grass in patches and
	// few trees: the far land had always been grass with woods, so a Nile valley's desert turned
	// green past its edge (the map-authoring harness's example, 2026-12-20).
	float dry = 0.0f;
	{
		double land = 0, sand = 0;
		for (int i = 0; i < M; i++) {
			const Kind kd = mats.kinds[i];
			if (kd == K_GRASS || kd == K_DIRT || kd == K_FOREST || kd == K_SAND)
				land += matCount[i];
			if (kd == K_SAND)
				sand += matCount[i];
		}
		const float share = land > 0 ? (float)(sand / land) : 0.0f;
		dry = matSand >= 0 ? std::clamp((share - 0.3f) / 0.3f, 0.0f, 1.0f) : 0.0f;
		printf("Extend map: sand %.0f%% of the land's ground: dry %.2f\n", 100.0f * share, dry);
	}
	// a place's dry ground (0 to 1): sand in big patches that grow with the dryness
	auto aridAt = [&](float px, float pz) {
		if (dry <= 0.0f)
			return 0.0f;
		const float d = Fbm(seed, px, pz, 46.0f, 4, 77);
		return std::clamp((d - (0.3f - 0.75f * dry)) * 5.0f, 0.0f, 1.0f);
	};
	// Where the map puts its rock (its rock and snow corners): by height and by slope. Over its dry
	// vertices, the lowest height above which much of the land is rock (the rock line: its high
	// hills brown, the play test of 2026-11-10 found the extension's green to the top), and the
	// lowest slope above which much is. Without a clear one, the extension's own defaults.
	float rockLine = 1e30f, rockSlope = 0.34f;
	{
		struct S { float h, s, r; };
		std::vector<S> pts;
		for (int z = 0; z < VH; z++)
			for (int x = 0; x < VW; x++) {
				const size_t i = (size_t)z * VW + x;
				if (wetV[i] > 0)
					continue;
				const float v = mapV(x, z);
				const float s = std::max({ std::abs(mapV(x + 1, z) - v), std::abs(mapV(x - 1, z) - v), std::abs(mapV(x, z + 1) - v), std::abs(mapV(x, z - 1) - v) }) / 5.0f;
				pts.push_back({ v, s, std::min(rocky[i], 1.0f) });
			}
		// the lowest threshold with at least 40% rock above it, over at least 1% of the land
		auto threshold = [&](auto key, float fallback) {
			std::sort(pts.begin(), pts.end(), [&](const S& a, const S& b) { return key(a) > key(b); });
			double sum = 0;
			float best = fallback;
			for (size_t k = 0; k < pts.size(); k++) {
				sum += pts[k].r;
				if ((k + 1) * 100 >= pts.size() && sum >= 0.4 * (k + 1))
					best = key(pts[k]);
			}
			return best;
		};
		double total = 0;
		for (const S& p : pts)
			total += p.r;
		if (!pts.empty() && total >= 0.01 * pts.size()) {
			rockLine = threshold([](const S& p) { return p.h; }, 1e30f);
			rockSlope = std::clamp(threshold([](const S& p) { return p.s; }, rockSlope), 0.12f, 0.32f);
		}
		printf("Extend map: rock above %.1f (heights %.1f to %.1f), or steeper than %.2f; snow above %.1f; %.0f%% of the dry land rocky\n",
			rockLine < 1e29f ? rockLine : -1.0f, lo, hi, rockSlope, snowLine < 1e29f ? snowLine : -1.0f, pts.empty() ? 0.0 : 100.0 * total / pts.size());
	}
	// a place's rock (0 to 1): steeper than the map's rock slope, or above its rock line
	auto rockAt = [&](float v, float rise, float jitter) {
		const float bySlope = std::clamp((rise - rockSlope - 0.1f * jitter) / 0.25f, 0.0f, 1.0f);
		// (high ground only where it slopes too: the high flats along a river had turned white
		// with the transition towards rock, 4 Peaks in the play test of 2026-11-10)
		const float sloped = std::clamp((rise - 0.25f * rockSlope) / (0.35f * rockSlope), 0.0f, 1.0f);
		const float byHeight = rockLine < 1e29f ? std::clamp((v - rockLine - 0.06f * relief * jitter) / (0.05f * relief + 1.0f), 0.0f, 1.0f) * sloped : 0.0f;
		return std::max(bySlope, byHeight);
	};
	// a place's snow (0 to 1): above the map's snow line, higher still where the ground is flat
	// (flat uplands far out had turned to sheets of snow, the play test of 2026-11-11)
	// (raise: higher still, the far land's own ranges only their tops)
	auto snowAt = [&](float v, float rise, float jitter, float raise = 0.0f) {
		if (snowLine >= 1e29f)
			return 0.0f;
		const float flatness = 1.0f - std::clamp(rise / (0.6f * rockSlope), 0.0f, 1.0f);
		const float line = snowLine + raise + flatness * (0.2f * relief + 6.0f);
		return std::clamp((v - line - 0.06f * relief * jitter) / (0.05f * relief + 1.0f), 0.0f, 1.0f);
	};
	int matBed = -1;
	// the ground under the map's water (its sand, its river bed), never its grass
	for (int i = 0; i < M; i++)
		if (waterMatCount[i] > 0 && mats.kinds[i] != K_GRASS && mats.kinds[i] != K_FOREST && (matBed < 0 || waterMatCount[i] > waterMatCount[matBed]))
			matBed = i;
	if (matBed < 0)
		matBed = mats.find(K_SAND, matCount);
	float seaBed = bedN ? bedSum / bedN : lo;
	// (the map's own far land: its sea level when the map's edge has no sea of its own)
	float seaLevel = bedN ? levelSum / bedN : (map.farLand && map.farLand->seaLevel > -1e29f ? map.farLand->seaLevel : -1e30f);
	// The map's far-land hints (WaterDesign::farland, its author's: the sea continuing, a range
	// rising, a river leaving the map a way), weights over what the edge band alone says
	const std::vector<WaterDesign::FarHint> hints = map.waterDesign ? map.waterDesign->farland : std::vector<WaterDesign::FarHint>();
	bool seaHinted = false;
	for (const WaterDesign::FarHint& hint : hints)
		if (hint.kind == WaterDesign::FarHint::SEA && hint.weight > 0) {
			seaHinted = true;
			// a sea where the map's edge has none: at the hint's level, else just under the
			// lowest of the map's border, its floor below that
			if (seaLevel < -1e29f) {
				float low = 1e30f;
				for (int x = 0; x <= w; x++)
					low = std::min({ low, mapV(x, 0), mapV(x, h) });
				for (int z = 0; z <= h; z++)
					low = std::min({ low, mapV(0, z), mapV(w, z) });
				seaLevel = hint.level > -1e29f ? hint.level : low - 0.5f;
				seaBed = std::min(seaBed, seaLevel - 3.0f - 0.05f * relief);
			}
		}
	if (!hints.empty())
		printf("Extend map: %zu far-land hints%s, sea level %.1f\n", hints.size(), seaHinted ? " (a sea among them)" : "", seaLevel > -1e29f ? seaLevel : -1.0f);
	const StoredFarLand* store = map.farLand.get();
	// a place of the copy (copy tiles) in the whole map's world units
	auto storeAt = [&](float px, float pz, float& weight) { return store ? store->sample((px - n) * 5.0f, (pz - n) * 5.0f, weight) : (weight = 0, 0.0f); };

	// blurred fields over the map's vertices, read at the border
	auto blur2D = [&](const std::vector<float>& in, int R) {
		std::vector<float> tmp(in.size()), out(in.size());
		for (int z = 0; z < VH; z++)
			for (int x = 0; x < VW; x++) {
				float s = 0;
				for (int k = -R; k <= R; k++)
					s += in[(size_t)z * VW + std::clamp(x + k, 0, VW - 1)];
				tmp[(size_t)z * VW + x] = s / (2 * R + 1);
			}
		for (int z = 0; z < VH; z++)
			for (int x = 0; x < VW; x++) {
				float s = 0;
				for (int k = -R; k <= R; k++)
					s += tmp[(size_t)std::clamp(z + k, 0, VH - 1) * VW + x];
				out[(size_t)z * VW + x] = s / (2 * R + 1);
			}
		return out;
	};
	std::vector<float> heights0((size_t)VW * VH);
	for (int z = 0; z < VH; z++)
		for (int x = 0; x < VW; x++)
			heights0[(size_t)z * VW + x] = mapV(x, z);
	const std::vector<float> wide = blur2D(blur2D(heights0, 10), 10);
	const std::vector<float> near5 = blur2D(heights0, 3);
	std::vector<float> roughIn((size_t)VW * VH);
	for (size_t i = 0; i < roughIn.size(); i++)
		roughIn[i] = std::abs(heights0[i] - near5[i]);
	const std::vector<float> rough = blur2D(roughIn, 8);
	// The map's own small relief, by scale: how far its vertices stand from the mean of their
	// neighbours (about 1, 3 and 8 tiles), over its dry land. The extension gets the same, or its
	// ground looks smoothed out next to the map's.
	const std::vector<float> b1 = blur2D(heights0, 1), b8 = blur2D(heights0, 8);
	// (medians, not means of squares: the ordinary ground's, not its cliffs')
	std::vector<float> d1, d3, d8;
	for (int z = 0; z < VH; z++)
		for (int x = 0; x < VW; x++) {
			const size_t i = (size_t)z * VW + x;
			if (wetV[i] > 0)
				continue;
			d1.push_back(std::abs(heights0[i] - b1[i]));
			d3.push_back(std::abs(b1[i] - near5[i]));
			d8.push_back(std::abs(near5[i] - b8[i]));
		}
	auto median = [](std::vector<float>& v, float fallback) {
		if (v.empty())
			return fallback;
		std::nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
		return v[v.size() / 2] * 1.48f; // as a standard deviation
	};
	const float sigma1 = median(d1, 0.3f), sigma3 = median(d3, 0.5f), sigma8 = median(d8, 1.0f);
	std::vector<float> fineIn((size_t)VW * VH);
	for (size_t i = 0; i < fineIn.size(); i++)
		fineIn[i] = std::abs(heights0[i] - b1[i]) + std::abs(b1[i] - near5[i]);
	// near the seam the edge's own roughness right there; farther out each side's broader one
	// (so a rough side stays rough and a smooth one smooth, blending where they meet)
	const std::vector<float> fineLocal = blur2D(fineIn, 6);
	const std::vector<float> fineSide = blur2D(blur2D(fineIn, 12), 12);
	const float fineGlobal = std::max(0.05f, (sigma1 + sigma3) * 0.8f);
	const std::vector<float> rockyB = blur2D(rocky, 8), wetB = blur2D(wetV, 6), seaB = blur2D(seaV, 6);
	auto at = [&](const std::vector<float>& f, float x, float z) {
		const int ix = std::clamp((int)std::lround(x), 0, w), iz = std::clamp((int)std::lround(z), 0, h);
		return f[(size_t)iz * VW + ix];
	};

	// The far field's height at a place (copy tile coordinates): the edge's wide mean height at its
	// nearest point on the map's border (a rim rising to the mesh edge keeps its own), the sea
	// floor off the sea, slow undulations; farther out than the near ring, broad rises and lows
	// of the land itself. The membrane ends on it, and the far rings stand on it.
	// The sea's share at a place from its border point's, with a noise where it goes over from
	// land to sea (the coasts had run straight along the map's edge, the play test of
	// 2026-11-10): bays and headlands; none on the open sea or inland
	auto coastal = [&](float wet, float px, float pz, float foot) {
		const float band = std::min(wet * 3.0f, 1.0f) * std::min((1.0f - wet) * 3.0f, 1.0f);
		return std::clamp(wet + 0.35f * band * Fbm(seed, px, pz, 26.0f, 3, 150, foot), 0.0f, 1.0f);
	};
	// A kind of hint's weight at a place (copy tiles): the strongest of its hints, by the way the
	// place lies from the map's middle (within the hint's spread) and its distance beyond the
	// map's edge (full from the hint's "from", coming in from the edge over that, at least 8
	// tiles); the way warped a little, so a hinted coast or range doesn't run along a ray
	const float midX = n + 0.5f * w, midZ = n + 0.5f * h;
	auto hintAt = [&](WaterDesign::FarHint::Kind kind, float px, float pz, float d, float foot) {
		float best = 0.0f;
		for (const WaterDesign::FarHint& hint : hints) {
			if (hint.kind != kind || hint.weight <= 0)
				continue;
			const float ang = std::atan2(pz - midZ, px - midX) * 57.2957795f + 14.0f * Fbm(seed, px, pz, 140.0f, 2, 340, foot);
			const float r = std::clamp(d / std::max(hint.from, 8.0f), 0.0f, 1.0f);
			best = std::max(best, hint.weight * hint.across(ang) * r * r * (3 - 2 * r));
		}
		return best;
	};
	// a place's sea and land hints over its wet share (the coast's noise on the hinted sea too)
	auto hintedWet = [&](float wet, float px, float pz, float d, float foot) {
		if (hints.empty())
			return wet;
		const float sea = hintAt(WaterDesign::FarHint::SEA, px, pz, d, foot);
		if (sea > 0)
			wet = std::max(wet, coastal(sea, px, pz, foot));
		return wet * (1.0f - hintAt(WaterDesign::FarHint::LAND, px, pz, d, foot));
	};
	// A broad warp of where a place takes the map's edge from, growing with its distance from the
	// map (none at the edge): the coasts and the ranges carried out from the map curve and wander
	// instead of running straight out from it (the play test of 2026-11-11)
	auto bigWarp = [&](float px, float pz, float d, float foot, float& wx, float& wz) {
		const float amp = 0.8f * std::min(d, 400.0f);
		wx += amp * Fbm(seed, px, pz, 180.0f, 2, 200, foot);
		wz += amp * Fbm(seed, px, pz, 180.0f, 2, 201, foot);
	};
	// Far from the map its edge says less and less: the land goes its own way there (more ranges,
	// uplands and lowlands, a relief of its own however flat the map), from half the near ring out
	// over 200 tiles and half the map's size (round a small map its edge, carried out over
	// kilometres, had drawn flat land to the horizon and long straight bands of hills, 4 Peaks in
	// the play test of 2026-11-11)
	const float wildSpan = 150.0f + 0.35f * std::max(w, h);
	auto wildAt = [&](float d) {
		const float k = std::clamp((d - 0.25f * n) / wildSpan, 0.0f, 1.0f);
		return k * k * (3 - 2 * k);
	};
	// (70, not 110: the far land's own hills and ranges had stood too high and spiky, the play
	// test of 2026-11-11)
	const float wildRelief = std::max(0.0f, 70.0f - relief);
	const float massifHeight = std::max(220.0f, 3.0f * relief); // the great massifs far out (landAt)
	// the mean of the map's border (where the land far out settles round, instead of each place
	// keeping its nearest border point's height)
	float borderMean = 0;
	{
		double sum = 0;
		int cnt = 0;
		for (int x = 0; x <= w; x++)
			for (int z : { 0, h }) {
				sum += at(wide, (float)x, (float)z);
				cnt++;
			}
		for (int z = 1; z < h; z++)
			for (int x : { 0, w }) {
				sum += at(wide, (float)x, (float)z);
				cnt++;
			}
		borderMean = cnt ? (float)(sum / cnt) : 0.0f;
	}
	auto farBase = [&](float px, float pz, float foot = 0.0f) {
		const float sx = px - n, sz = pz - n;
		const float dx = std::max({ -sx, sx - w, 0.0f }), dz = std::max({ -sz, sz - h, 0.0f });
		const float d = std::sqrt(dx * dx + dz * dz);
		const float wild = wildAt(d);
		float wx = sx, wz = sz;
		bigWarp(px, pz, d, foot, wx, wz);
		float bx, bz;
		NearestOnBorder(wx, wz, (float)w, (float)h, bx, bz);
		const float wet = hintedWet(coastal(std::clamp(at(wetB, bx, bz) * 1.6f, 0.0f, 1.0f), px, pz, foot), px, pz, d, foot);
		const float far = std::clamp((d - n) / 300.0f, 0.0f, 1.0f);
		// (a hinted range: the land itself rises there; a hinted lowland: no wild relief)
		const float mtnHint = hints.empty() ? 0.0f : hintAt(WaterDesign::FarHint::MOUNTAINS, px, pz, d, foot);
		const float lowHint = hints.empty() ? 0.0f : hintAt(WaterDesign::FarHint::LOWLAND, px, pz, d, foot);
		const float edge = std::max(at(wide, bx, bz), 0.85f * at(near5, bx, bz) + 0.15f * at(wide, bx, bz));
		const float land = edge + (borderMean - edge) * 0.7f * wild
			+ 0.2f * relief * Fbm(seed, px, pz, 60.0f, 2, 40, foot) + far * 0.45f * relief * Fbm(seed, px, pz, 420.0f, 3, 41, foot)
			+ wild * (1 - lowHint) * (0.3f * relief + 0.35f * wildRelief) * Fbm(seed, px, pz, 300.0f, 3, 43, foot)
			+ mtnHint * (1 - wet) * 0.18f * massifHeight;
		const float sea = seaBed - 0.12f * relief - far * 0.1f * relief;
		return land + (sea - land) * wet;
	};
	// The land forms at a place: ranges where the map's edge (sampled through a warp that grows
	// with the distance) is rocky or rough, and here and there farther out; worn hills
	// elsewhere; the sea floor off the sea. Also the place's mountain and sea shares and the
	// border point it was sampled at.
	// (seaFrac: of the edge's water there, the sea's share; the rest a river's or a lake's)
	struct Land { float detail, mtn, wet, bx, bz, d, lake, seaFrac; };
	auto landAt = [&](float px, float pz, float foot = 0.0f) {
		Land L;
		const float sx = px - n, sz = pz - n;
		const float dx = std::max({ -sx, sx - w, 0.0f }), dz = std::max({ -sz, sz - h, 0.0f });
		L.d = std::sqrt(dx * dx + dz * dz);
		const float warp = 6.0f + 0.7f * std::min(L.d, 200.0f);
		float wx = sx + warp * Fbm(seed, px, pz, 22.0f, 3, 10, foot), wz = sz + warp * Fbm(seed, px, pz, 22.0f, 3, 11, foot);
		bigWarp(px, pz, L.d, foot, wx, wz);
		NearestOnBorder(wx, wz, (float)w, (float)h, L.bx, L.bz);
		const float rockiness = std::clamp(at(rockyB, L.bx, L.bz) * 1.5f, 0.0f, 1.0f);
		const float roughness = at(rough, L.bx, L.bz);
		// the sea's share from the border point farBase takes it from (the broad warp alone): through
		// the land forms' warp, up to 80 tiles that turns every few tiles, neighbouring vertices had
		// read unrelated stretches of the border, sea and land by turns, and the sea's cap had cut
		// trenches a vertex wide down to the sea's floor through the mountains, thin walls and horns
		// standing between them (the play test of 2026-11-29)
		{
			float cx = sx, cz = sz, cbx, cbz;
			bigWarp(px, pz, L.d, foot, cx, cz);
			NearestOnBorder(cx, cz, (float)w, (float)h, cbx, cbz);
			L.wet = coastal(std::clamp(at(wetB, cbx, cbz) * 1.6f, 0.0f, 1.0f), px, pz, foot);
			L.seaFrac = at(seaB, cbx, cbz) / std::max(at(wetB, cbx, cbz), 1e-3f);
		}
		float mtnHint = 0, lowHint = 0;
		if (!hints.empty()) {
			const float wet0 = L.wet;
			L.wet = hintedWet(L.wet, px, pz, L.d, foot);
			// (the hinted sea's water is the sea's)
			if (L.wet > wet0)
				L.seaFrac = L.seaFrac + (1.0f - L.seaFrac) * std::clamp((L.wet - wet0) / std::max(L.wet, 1e-3f), 0.0f, 1.0f);
			mtnHint = hintAt(WaterDesign::FarHint::MOUNTAINS, px, pz, L.d, foot);
			lowHint = hintAt(WaterDesign::FarHint::LOWLAND, px, pz, L.d, foot);
		}
		// the edge's own character fades out far away, where the land goes its own way
		const float own = 1.0f - std::clamp((L.d - 2.0f * n) / 400.0f, 0.0f, 0.7f);
		float mtn = own * std::clamp(std::max(rockiness, roughness / (0.04f * relief + 0.5f) - 0.6f), 0.0f, 1.0f);
		mtn = std::max(mtn, std::clamp((Fbm(seed, px, pz, 90.0f + 0.15f * std::min(L.d, 1500.0f), 2, 50, foot) - 0.25f) * 3.0f, 0.0f, 1.0f)
			* std::clamp(L.d / 40.0f, 0.0f, 1.0f) * (1 - L.wet));
		// far out, ranges of the land's own in a good share of it
		const float wild = wildAt(L.d);
		// (a hinted range: ranges at least as high as the far land's great massifs' outer parts)
		const float reliefW = relief + wild * wildRelief + mtnHint * std::max(0.0f, 0.6f * massifHeight - relief);
		// (dispersed: groups of mountains here and there, not ranges over half the land)
		mtn = std::max(mtn, wild * std::clamp((Fbm(seed, px, pz, 75.0f, 3, 52, foot) - 0.12f) * 3.5f, 0.0f, 1.0f) * (1 - L.wet));
		mtn = std::max(mtn, mtnHint * (1 - L.wet)) * (1 - lowHint);
		L.mtn = mtn;
		// a broad warp first (the ranges curve), then the forms: ranges as bands of ridges with
		// valleys between them, worn hills
		const float qx = px + 22.0f * Fbm(seed, px, pz, 70.0f, 2, 20, foot) + 5.0f * Fbm(seed, px, pz, 18.0f, 2, 22, foot);
		const float qz = pz + 22.0f * Fbm(seed, px, pz, 70.0f, 2, 21, foot) + 5.0f * Fbm(seed, px, pz, 18.0f, 2, 23, foot);
		// (rougher and smoother in broad patches far out)
		const float hillsAmp = (0.09f * reliefW + 2.0f) * (1.0f + wild * (1.2f * std::clamp(Fbm(seed, px, pz, 220.0f, 2, 53, foot) + 0.5f, 0.0f, 1.0f) - 0.3f));
		const float hills = ErodedFbm(seed, qx, qz, 46.0f, 5, 60, foot) * hillsAmp;
		const float band = std::clamp(0.5f + 1.6f * Fbm(seed, qx, qz, 85.0f, 2, 71, foot), 0.0f, 1.0f);
		// (a little lower than at first: a row of tall narrow peaks read as spikes, the play test
		// of 2026-11-11)
		const float ridges = (Ridged(seed, qx, qz, 62.0f, 5, 70, foot) * (0.35f + 0.65f * band) - 0.2f) * (0.45f * reliefW + 6.0f);
		const float seaFloor = ErodedFbm(seed, qx, qz, 40.0f, 4, 80, foot) * (0.03f * relief + 0.6f);
		float detail = hills * (1 - mtn) + ridges * mtn;
		// Far out, here and there cliffs: tilted layers, each rising gently to its edge and
		// dropping steeply there (a cuesta), the edges wandering; where the grid is too coarse for
		// a cliff they fade out
		{
			const float cuesta = wild * std::clamp((Fbm(seed, px, pz, 300.0f, 2, 330, foot) - 0.12f) * 3.0f, 0.0f, 1.0f)
				* (1 - L.wet) * (1 - mtn) * std::clamp(1.0f - (foot - 2.0f) / 4.0f, 0.0f, 1.0f);
			if (cuesta > 0) {
				// (one direction for the map's extension, bent by a broad warp: an angle that varied
				// with the place, times the place's far coordinates, had packed the cliffs into rows
				// of spikes, the play test of 2026-11-11)
				const float ang = 3.14159265f * Unit(HashAt(seed, 0, 0, 331));
				const float ca = std::cos(ang), sa = std::sin(ang);
				auto uAt = [&](float x, float z) {
					return (x * ca + z * sa) / 55.0f + 1.6f * Fbm(seed, x, z, 220.0f, 2, 333, foot) + 0.3f * Fbm(seed, x, z, 70.0f, 2, 332, foot);
				};
				const float u = uAt(px, pz);
				const float t = u - std::floor(u);
				// (the drop at least 3 grid steps wide, measured along the bent layers: where the
				// warps squeezed them, a drop sized by the straight layers' spacing had been a single
				// grid step, a row of teeth along the cliff, the play tests of 2026-11-11 and -12;
				// where the grid can't hold a cliff at all, none)
				const float g = std::max(foot, 1.0f);
				const float gu = std::hypot(uAt(px + g, pz) - u, uAt(px, pz + g) - u) / g;
				const float need = 3.0f * g * gu;
				const float dw = std::clamp(need, 0.14f, 0.6f);
				const float hold = std::clamp((0.75f - need) / 0.2f, 0.0f, 1.0f);
				const float drop = std::clamp((t - (1.0f - dw)) / dw, 0.0f, 1.0f);
				const float profile = t * (1.0f - drop * drop * (3 - 2 * drop));
				detail += cuesta * hold * (0.22f * reliefW + 4.0f) * (profile - 0.45f);
			}
		}
		// Far out, here and there a great massif (several times the map's relief, at least 220
		// units: the far land had shown no mountain big enough to stand out at that distance, the
		// play test of 2026-11-11), its rock and snow the map's own as for any high ground
		// A massif is a mountain region: ordinary ranges over its outer part, rising over a broad
		// swell to the great peaks in its core (a lone great mountain out of flat land had looked
		// wrong, the play test of 2026-11-11)
		const float region = (1 - lowHint) * std::clamp((L.d - 250.0f) / 350.0f, 0.0f, 1.0f)
			* std::clamp((Fbm(seed, px, pz, 520.0f, 2, 310, foot) - 0.05f) / 0.45f, 0.0f, 1.0f) * (1 - L.wet);
		if (region > 0) {
			const float foothills = std::clamp(region / 0.35f, 0.0f, 1.0f);
			const float fh = foothills * foothills * (3 - 2 * foothills);
			// the region's own ranges at the usual height first
			detail += fh * (1 - mtn) * (ridges - hills);
			const float core = std::clamp((region - 0.3f) / 0.7f, 0.0f, 1.0f);
			const float c2 = core * core * (3 - 2 * core);
			// (peaked: a dome had read as a white blob)
			const float r = Ridged(seed, qx, qz, 110.0f, 6, 320, foot);
			detail += c2 * massifHeight * (0.25f + 0.75f * r * std::sqrt(std::max(r, 0.0f)));
			L.mtn = std::max(L.mtn, fh);
		}
		// and lakes in broad basins away from the mountains (their level: FarRing's)
		L.lake = std::clamp((L.d - n - 40.0f) / 80.0f, 0.0f, 1.0f) * (1 - L.wet) * (1 - L.mtn)
			* std::clamp((Fbm(seed, px, pz, 260.0f, 2, 300, foot) - 0.28f) / 0.12f, 0.0f, 1.0f);
		L.detail = detail * (1 - L.wet) + seaFloor * L.wet;
		return L;
	};
	// Out on the sea (its share over a half) the land stays under it, deeper the farther out: the
	// sea floor's relief had stood out of the water in sandbanks, holes in the sea (the play test
	// of 2026-11-11)
	auto seaCap = [&](float v, float wet) {
		if (seaLevel < -1e29f)
			return v;
		const float k = std::clamp((wet - 0.5f) / 0.3f, 0.0f, 1.0f);
		const float sm = k * k * (3 - 2 * k);
		v += (std::min(v, seaLevel - 0.6f - 2.4f * sm) - v) * sm;
		// (no lift inland: where the map's fjords carry on its sea reaches far in with a small
		// share, and lifted it had become land laced with water)
		return v;
	};

	// ring 0's grid spacing (tiles) by the detail (Low 20 units, Medium 10, High 5, Ultra 2.5)
	const float farFoot0 = std::array<float, 4>{ 4.0f, 2.0f, 1.0f, 0.5f }[std::clamp(detail, 0, 3)];

	// ---- The macro surface: a membrane from the map's own vertices out to the far boundary,
	// where it is the edge's wide mean (sea floor off the sea), with slow undulations
	std::vector<float> base((size_t)EW * EH, 0.0f);
	std::vector<uint8_t> fixed((size_t)EW * EH, 0);
	for (int Z = 0; Z < EH; Z++)
		for (int X = 0; X < EW; X++) {
			const size_t i = (size_t)Z * EW + X;
			if (inMapV(X, Z)) {
				base[i] = mapV(X - n, Z - n);
				fixed[i] = 1;
			}
			else if (X == 0 || Z == 0 || X == EW - 1 || Z == EH - 1) {
				base[i] = farBase((float)X, (float)Z);
				fixed[i] = 1;
			}
		}
	lap("setup");
	SolveMembrane(base, fixed, EW, EH);

	// ---- Land forms on top, fading in from the map's edge: ranges where the edge is rocky or
	// rough, worn hills elsewhere; positions warped so nothing lines up with the grid
	std::vector<float> height((size_t)EW * EH);
	std::vector<float> mountainAt((size_t)EW * EH, 0.0f);
	// the small relief per scale (calibrated below), and where the ground is dry
	std::vector<float> bump1((size_t)EW * EH, 0.0f), bump3((size_t)EW * EH, 0.0f), bump8((size_t)EW * EH, 0.0f);
	std::vector<uint8_t> dryAt((size_t)EW * EH, 0);
	std::vector<float> wetAt((size_t)EW * EH, 0.0f); // the land's sea share (landAt)
	// (in parallel: each vertex its own)
	ParallelFor(EH, [&](int Z) {
		for (int X = 0; X < EW; X++) {
			const size_t i = (size_t)Z * EW + X;
			if (inMapV(X, Z)) {
				height[i] = base[i];
				continue;
			}
			const float px = (float)X, pz = (float)Z;
			// Over the near ring's outer part its land loses the detail the first far ring hasn't
			// (the octaves finer than that ring's grid, the small relief), so the two meet without a
			// step in the detail (the play test of 2026-11-10: a hard border)
			const float cheb = (float)std::max({ n - X, X - (n + w), n - Z, Z - (n + h), 0 });
			const float toFar = farRings > 0 ? std::clamp((cheb / n - 0.4f) / 0.6f, 0.0f, 1.0f) : 0.0f;
			const float toFar2 = toFar * toFar * (3 - 2 * toFar);
			const Land L = landAt(px, pz, toFar2 * farFoot0);
			const float d = L.d, wet = L.wet, bx = L.bx, bz = L.bz;
			mountainAt[i] = L.mtn;
			const float ramp = std::clamp(d / 14.0f, 0.0f, 1.0f);
			const float ramp2 = ramp * ramp * (3 - 2 * ramp);
			// the small relief, as rough as the map's own (its edge's near the seam), rougher and
			// smoother in patches; its finest scale comes in at once, so the seam shows no change
			const float patch = 0.6f + 0.6f * std::clamp(Fbm(seed, px, pz, 40.0f, 2, 76) + 0.5f, 0.0f, 1.0f);
			const float near = std::clamp(d / 20.0f, 0.0f, 1.0f);
			const float localScale = (at(fineLocal, bx, bz) * (1 - near) + at(fineSide, bx, bz) * near) * 0.8f / fineGlobal;
			const float fineRamp = std::clamp(d / 3.0f, 0.0f, 1.0f);
			const float amp = fineRamp * patch * std::clamp(localScale, 0.5f, 1.6f) * (1 - wet) * (1 - toFar2);
			bump1[i] = amp * sigma1 * ValueNoise(seed, px / 1.6f, pz / 1.6f, 77);
			bump3[i] = amp * sigma3 * ValueNoise(seed, px / 4.0f, pz / 4.0f, 78);
			bump8[i] = amp * sigma8 * Fbm(seed, px, pz, 11.0f, 2, 79);
			dryAt[i] = wet < 0.3f;
			wetAt[i] = wet;
			{
				// (fading in from the map's edge like the land forms, so the seam shows no step)
				const float h0 = base[i] + ramp2 * L.detail + bump1[i] + bump3[i] + bump8[i];
				height[i] = h0 + (seaCap(h0, wet) - h0) * ramp2;
			}
			// the map's own far land: its heights (fading in over the first tiles from the map, and
			// out where the store ends), its sea; none of the generated small relief there
			{
				float sw;
				const float sv = storeAt(px, pz, sw);
				if (sw > 0) {
					const float k = sw * std::clamp(d / 3.0f, 0.0f, 1.0f);
					height[i] += (sv - height[i]) * k;
					bump1[i] *= 1 - k; bump3[i] *= 1 - k; bump8[i] *= 1 - k;
					if (store->seaLevel > -1e29f) {
						const float sWet = sv < store->seaLevel - 0.2f ? 1.0f : 0.0f;
						wetAt[i] += (sWet - wetAt[i]) * k;
						dryAt[i] = wetAt[i] < 0.3f;
					}
				}
			}
		}
	});
	// The small relief calibrated: measured on the map's edge band and on the extension alike
	// (medians of how far each vertex stands from its neighbours' mean at about 1, 3 and 8 tiles),
	// each scale's detail is scaled until the extension is as rough as the band beside it
	{
		auto boxE = [&](const std::vector<float>& in, int R) {
			std::vector<float> tmp(in.size()), out(in.size());
			for (int Z = 0; Z < EH; Z++)
				for (int X = 0; X < EW; X++) {
					float s = 0;
					for (int k = -R; k <= R; k++)
						s += in[(size_t)Z * EW + std::clamp(X + k, 0, EW - 1)];
					tmp[(size_t)Z * EW + X] = s / (2 * R + 1);
				}
			for (int Z = 0; Z < EH; Z++)
				for (int X = 0; X < EW; X++) {
					float s = 0;
					for (int k = -R; k <= R; k++)
						s += tmp[(size_t)std::clamp(Z + k, 0, EH - 1) * EW + X];
					out[(size_t)Z * EW + X] = s / (2 * R + 1);
				}
			return out;
		};
		auto isBand = [&](int X, int Z) {
			const int sx = X - n, sz = Z - n;
			return inMapV(X, Z) && (sx < map.edge || sz < map.edge || sx > w - map.edge || sz > h - map.edge)
				&& wetV[(size_t)sz * VW + sx] == 0;
		};
		// (the inner part of the near ring only: its outer part fades towards the far rings)
		auto isExt = [&](int X, int Z) {
			const int cheb = std::max({ n - X, X - (n + w), n - Z, Z - (n + h), 0 });
			return !inMapV(X, Z) && X >= 8 && Z >= 8 && X <= W - 8 && Z <= H - 8 && dryAt[(size_t)Z * EW + X]
				&& (farRings <= 0 || cheb < 0.4f * n);
		};
		auto measure = [&](bool band, float out[3]) {
			const std::vector<float> c1 = boxE(height, 1), c3 = boxE(height, 3), c8 = boxE(height, 8);
			std::vector<float> v[3];
			for (int Z = 0; Z < EH; Z++)
				for (int X = 0; X < EW; X++) {
					if (band ? !isBand(X, Z) : !isExt(X, Z))
						continue;
					const size_t i = (size_t)Z * EW + X;
					v[0].push_back(std::abs(height[i] - c1[i]));
					v[1].push_back(std::abs(c1[i] - c3[i]));
					v[2].push_back(std::abs(c3[i] - c8[i]));
				}
			for (int k = 0; k < 3; k++) {
				if (v[k].empty()) { out[k] = 0; continue; }
				std::nth_element(v[k].begin(), v[k].begin() + v[k].size() / 2, v[k].end());
				out[k] = v[k][v[k].size() / 2] * 1.48f;
			}
		};
		float target[3], got[3];
		measure(true, target);
		for (int iter = 0; iter < 3; iter++) {
			measure(false, got);
			float r[3];
			for (int k = 0; k < 3; k++)
				r[k] = got[k] > 1e-3f ? std::clamp(target[k] / got[k], 0.5f, 3.0f) : 1.0f;
			// the coarser scales also carry part of the finer ones' measure: correct the finest first
			std::vector<float>* parts[3] = { &bump1, &bump3, &bump8 };
			for (int k = 0; k < 3; k++)
				for (size_t i = 0; i < height.size(); i++) {
					const float add = (r[k] - 1.0f) * (*parts[k])[i];
					height[i] += add;
					(*parts[k])[i] += add;
				}
		}
		measure(false, got);
		printf("Extend map: small relief, band %.2f / %.2f / %.2f, extension %.2f / %.2f / %.2f (1, 3, 8 tiles)\n",
			target[0], target[1], target[2], got[0], got[1], got[2]);
	}

	// ---- Tiles: the map's own in the middle (water and textures chosen below for the rest)
	e.tiles = new Terrain::Tile[(size_t)W * H];
	for (int Z = 0; Z < H; Z++)
		for (int X = 0; X < W; X++) {
			Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
			if (inMapT(X, Z))
				t = *map.getTile(X - n, Z - n);
			else {
				t.texture = mats.groups.empty() ? map.getTile(0, 0)->texture : mats.groups[matGrass]->textures.begin()->second.get();
				t.rot = t.xflip = t.zflip = 0;
				t.waterLevel = -1.0f;
				t.fullOfWater = false;
			}
			t.x = X;
			t.z = Z;
		}
	CopySlopedSurface(map, e, n);
	auto H_ = [&](int X, int Z) -> float& { return height[(size_t)std::clamp(Z, 0, H) * EW + std::clamp(X, 0, W)]; };

	// ---- Rivers: each narrow water at the map's mesh edge carries on outwards, meandering,
	// carving its bed and stepping down with the land (cascades where it drops)
	std::vector<float> riverLevel((size_t)W * H, -1e30f);
	struct RiverPt { float x, z, level, half; };
	std::vector<RiverPt> riverPts; // every river's course, also beyond the copy (the far rings')
	std::vector<float> riverU((size_t)EW * EH, 1e30f), riverL((size_t)EW * EH, 0.0f), riverHalf((size_t)EW * EH, 1.0f);
	struct Exit { int side; float along; int width; float level; };
	std::vector<Exit> exits;
	for (int side = 0; side < 4; side++) {
		const int len = side < 2 ? w : h;
		int run = 0;
		for (int k = 0; k <= len; k++) {
			const Terrain::Tile* t = nullptr;
			if (k < len)
				t = side == 0 ? map.getTile(k, 0) : side == 1 ? map.getTile(k, h - 1) : side == 2 ? map.getTile(0, k) : map.getTile(w - 1, k);
			if (t && t->fullOfWater) {
				run++;
				continue;
			}
			if (run > 0 && run < std::min(30, len / 3)) {
				const int mid = k - run / 2 - 1;
				const Terrain::Tile* m = side == 0 ? map.getTile(mid, 0) : side == 1 ? map.getTile(mid, h - 1) : side == 2 ? map.getTile(0, mid) : map.getTile(w - 1, mid);
				exits.push_back({ side, k - run * 0.5f, run, m->waterLevel });
			}
			run = 0;
		}
	}
	for (size_t r = 0; r < exits.size(); r++) {
		const Exit& ex = exits[r];
		const float ox = ex.side == 2 ? -1.0f : ex.side == 3 ? 1.0f : 0.0f, oz = ex.side == 0 ? -1.0f : ex.side == 1 ? 1.0f : 0.0f;
		float px = ex.side < 2 ? n + ex.along : (ex.side == 2 ? (float)n : (float)(n + w));
		float pz = ex.side < 2 ? (ex.side == 0 ? (float)n : (float)(n + h)) : n + ex.along;
		const float half0 = std::clamp(ex.width * 0.5f, 1.5f, 7.0f);
		float level = ex.level;
		const float a0 = std::atan2(oz, ox);
		// a river hint for this exit (the one nearest its point within 60 m, else every exit on
		// the side it points to): the course turns its way over its first 15 steps, less wandering
		float turnTo = 0.0f, turnW = 0.0f;
		{
			const float ex0 = (ex.side < 2 ? ex.along : (ex.side == 2 ? 0.0f : (float)w)) * 5.0f - map.edge * 5.0f;
			const float ez0 = (ex.side < 2 ? (ex.side == 0 ? 0.0f : (float)h) : ex.along) * 5.0f - map.edge * 5.0f;
			for (const WaterDesign::FarHint& hint : hints) {
				if (hint.kind != WaterDesign::FarHint::RIVER || hint.weight <= turnW)
					continue;
				const float ha = hint.degrees / 57.2957795f;
				if (hint.hasAt ? std::hypot(ex0 - hint.at.x, ez0 - hint.at.z) > 60.0f : ox * std::cos(ha) + oz * std::sin(ha) <= 0.3f)
					continue;
				// (never back into the map: at most 75 degrees off straight out)
				turnTo = std::clamp(std::remainder(ha - a0, 6.2831853f), -1.309f, 1.309f);
				turnW = hint.weight;
			}
			if (turnW > 0)
				printf("Extend map: the river leaving at (%.0f, %.0f) turns %.0f degrees by a hint\n", ex0, ez0, turnTo * 57.2957795f);
		}
		const float phase = Unit(HashAt(seed, (int)r, 0, 91)) * 6.2832f;
		// its valley: banks rising from the water at up to VALLEY_SLOPE units per tile, so the land
		// opens up around the river instead of standing over it as walls
		constexpr float VALLEY = RIVER_VALLEY_REACH;
		// (with far rings it carries on through them: its points beyond the copy are kept for them)
		const int steps = farRings > 0 ? 3 * n + 700 : 3 * n;
		// The course first: meanders (a slow swing, a faster one, a wander) and a broad drift of
		// its whole direction (the rivers ran out nearly straight, the play tests of 2026-11-10/11),
		// with the land's own height at each step (the land forms included: the smooth base alone
		// put the river over the valleys beside it, which it flooded)
		struct Step { float x, z, half, ground; bool inCopy; };
		std::vector<Step> course;
		for (int s = 0; s < steps; s++) {
			const float turn = turnW * std::min(s / 15.0f, 1.0f);
			// (a hinted river still meanders, half as much, but no longer wanders off its way)
			const float a = a0 + turnTo * turn + (1.0f - 0.5f * turnW) * (0.85f * std::sin(s / 19.0f + phase) + 0.35f * std::sin(s / 7.3f + 2 * phase))
				+ (1.0f - 0.7f * turn) * 0.75f * Fbm(seed, (float)s, (float)r * 37.0f, 30.0f, 2, 90)
				+ (1.0f - 0.85f * turn) * 1.1f * Fbm(seed, (float)s, (float)r * 53.0f, 160.0f, 2, 92);
			px += std::cos(a);
			pz += std::sin(a);
			const bool inCopy = px >= 1 && pz >= 1 && px <= W - 1 && pz <= H - 1;
			if (!inCopy && farRings <= 0)
				break;
			// narrower farther from the map (a river seen from its lower course up is wider)
			const float half = std::max(1.5f, half0 * (1.0f - 0.4f * std::min(s / (3.0f * n), 1.0f)));
			float ground;
			if (inCopy) {
				// the lowest of the land round the point (the channel's width of it)
				ground = 1e30f;
				const int hr = (int)std::ceil(half);
				for (int dz = -hr; dz <= hr; dz++)
					for (int dx = -hr; dx <= hr; dx++) {
						const int X = std::clamp((int)std::lround(px) + dx, 0, W), Z = std::clamp((int)std::lround(pz) + dz, 0, H);
						ground = std::min(ground, inMapV(X, Z) ? base[(size_t)Z * EW + X] : height[(size_t)Z * EW + X]);
					}
			}
			else
				ground = farBase(px, pz) + landAt(px, pz).detail;
			course.push_back({ px, pz, half, ground, inCopy });
		}
		// The level: following the land down (never up), then smoothed along the course over 31
		// steps, so it slopes down gently instead of dropping at once (a drop left the bed bare,
		// a hole in the river), and never more than 0.3 over the land's level line (a level kept
		// up over the land flooded it beside the river, the play test of 2026-11-11)
		std::vector<float> lv(course.size());
		for (size_t k = 0; k < course.size(); k++) {
			level = std::min(level, std::max(course[k].ground - 0.6f, seaLevel > -1e29f ? seaLevel : -1e30f));
			lv[k] = level;
		}
		std::vector<float> lvs(course.size());
		for (size_t k = 0; k < course.size(); k++) {
			double sum = 0;
			int cnt = 0;
			for (int o = -15; o <= 15; o++) {
				const int kk = std::clamp((int)k + o, 0, (int)course.size() - 1);
				sum += lv[kk];
				cnt++;
			}
			lvs[k] = std::min((float)(sum / cnt), lv[k] + 0.3f);
			if (k > 0)
				lvs[k] = std::min(lvs[k], lvs[k - 1]); // (still downhill only)
		}
		if (!course.empty())
			lvs[0] = lv[0]; // (the map's own level where it leaves the map)
		for (size_t k = 0; k < course.size(); k++) {
			const Step& st = course[k];
			const float half = st.half;
			level = lvs[k];
			px = st.x;
			pz = st.z;
			riverPts.push_back({ px, pz, level, half });
			if (!st.inCopy)
				continue;
			const int R = (int)std::ceil(half + VALLEY);
			// each vertex remembers the river point it is nearest to (beyond the channel's edge)
			for (int dz = -R; dz <= R; dz++)
				for (int dx = -R; dx <= R; dx++) {
					const int X = (int)std::lround(px) + dx, Z = (int)std::lround(pz) + dz;
					if (X < 0 || Z < 0 || X > W || Z > H)
						continue;
					const float dist = std::sqrt((X - px) * (X - px) + (Z - pz) * (Z - pz));
					const size_t vi = (size_t)Z * EW + X;
					if (dist - half < riverU[vi]) {
						riverU[vi] = dist - half;
						riverL[vi] = level;
						riverHalf[vi] = half;
					}
				}
		}
	}
	// The river's tiles: every tile the channel reaches at a corner, at its lowest level there.
	// The water covers them whole and the banks rise out of it, so the shore follows the banks
	// within the tiles (the tiles whose middle lay in the channel drew it in steps, with dry pits
	// beside it, the play test of 2026-11-10)
	for (int Z = 0; Z < H; Z++)
		for (int X = 0; X < W; X++) {
			if (inMapT(X, Z))
				continue;
			float rl = -1e30f;
			for (int c = 0; c < 4; c++) {
				const size_t vi = (size_t)(Z + (c >> 1)) * EW + X + (c & 1);
				if (riverU[vi] <= 0.6f)
					rl = rl < -1e29f ? riverL[vi] : std::min(rl, riverL[vi]);
			}
			riverLevel[(size_t)Z * W + X] = rl;
		}
	// the channels and their valleys, each vertex by its nearest river point: the bed under
	// the water, banks that hold it, and the valley's sides opening up from them
	std::vector<float> bankFrom((size_t)EW * EH, 1e30f); // a bank's height before it was raised
	for (int Z = 0; Z <= H; Z++)
		for (int X = 0; X <= W; X++) {
			const size_t vi = (size_t)Z * EW + X;
			if (riverU[vi] > RIVER_VALLEY_REACH || inMapV(X, Z))
				continue;
			const float u = riverU[vi], half = riverHalf[vi];
			// the bed under the lowest level near (no bare bed where the level steps down)
			float level = riverL[vi];
			if (u <= 1.0f)
				for (int dz = -2; dz <= 2; dz++)
					for (int dx = -2; dx <= 2; dx++) {
						const int X2 = X + dx, Z2 = Z + dz;
						if (X2 < 0 || Z2 < 0 || X2 > W || Z2 > H)
							continue;
						const size_t v2 = (size_t)Z2 * EW + X2;
						if (riverU[v2] <= 1.0f)
							level = std::min(level, riverL[v2]);
					}
			float& v = H_(X, Z);
			if (u <= 0) // (down from the bank's height without a step: the step drew lines in the water)
				v = std::min(v, std::max(level + 0.35f + 2.0f * u, level - 2.2f - 1.6f * std::min(-u / half, 1.0f)));
			else {
				v = RiverValley(v, level, u);
				if (u < 1.5f)
				{
					// the bank itself holds the water (the land's own height kept: another water at
					// a lower level spreads over it, so no sand levee stands between the two, the
					// play test of 2026-11-11)
					bankFrom[vi] = std::min(bankFrom[vi], v);
					v = std::max(v, level + 0.25f);
				}
			}
		}

	lap("land and rivers");
	// ---- Seas and lakes at the edge spread out over the land below their level (their shores
	// follow the land's shape); the rivers' channels take their own levels
	std::vector<uint8_t> waterSrc((size_t)W * H, 0); // (the dump's: 1 river, 2 spread, 3 sea rule, 4 lake)
	for (int Z = 0; Z < H; Z++)
		for (int X = 0; X < W; X++) {
			if (inMapT(X, Z) || riverLevel[(size_t)Z * W + X] < -1e29f)
				continue;
			Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
			t.fullOfWater = true;
			t.waterLevel = riverLevel[(size_t)Z * W + X];
			waterSrc[(size_t)Z * W + X] = 1;
		}
	{
		std::deque<std::pair<int, int>> queue;
		for (int Z = 0; Z < H; Z++)
			for (int X = 0; X < W; X++)
				if (inMapT(X, Z) && e.tiles[(size_t)Z * W + X].fullOfWater && (X == n || Z == n || X == n + w - 1 || Z == n + h - 1)) {
					// (the seas and lakes only, not the rivers leaving the map: their water spread
					// over the low land beside them, the play test of 2026-11-11; the rivers carry
					// on in their channels)
					const int x = X - n, z = Z - n;
					bool river = false;
					for (const Exit& ex : exits) {
						const bool onSide = ex.side == 0 ? z == 0 : ex.side == 1 ? z == h - 1 : ex.side == 2 ? x == 0 : x == w - 1;
						const float at = ex.side < 2 ? x + 0.5f : z + 0.5f;
						if (onSide && std::abs(at - ex.along) <= ex.width * 0.5f + 1.0f)
							river = true;
					}
					if (!river)
						queue.push_back({ X, Z });
				}
		while (!queue.empty()) {
			const auto [x, z] = queue.front();
			queue.pop_front();
			const float lvl = e.tiles[(size_t)z * W + x].waterLevel;
			const int nb[4][6] = { { x + 1, z, x + 1, z, x + 1, z + 1 }, { x - 1, z, x, z, x, z + 1 },
				{ x, z + 1, x, z + 1, x + 1, z + 1 }, { x, z - 1, x, z, x + 1, z } };
			for (const auto& q : nb) {
				if (q[0] < 0 || q[1] < 0 || q[0] >= W || q[1] >= H || inMapT(q[0], q[1]))
					continue;
				Terrain::Tile& t = e.tiles[(size_t)q[1] * W + q[0]];
				if (t.fullOfWater && t.waterLevel >= lvl)
					continue;
				auto own = [&](int vx, int vz) { return std::min(H_(vx, vz), bankFrom[(size_t)vz * EW + vx]); };
				if (std::min(own(q[2], q[3]), own(q[4], q[5])) >= lvl)
					continue;
				t.fullOfWater = true;
				t.waterLevel = lvl;
				waterSrc[(size_t)q[1] * W + q[0]] = 2;
				queue.push_back({ q[0], q[1] });
			}
		}
	}

	// The sea over the land below its level near the map's seas, as the far rings have it (the sea
	// share over 0.02): the two meet without the coast breaking off along the near ring's edge
	if (seaLevel > -1e29f)
		for (int Z = 0; Z < H; Z++)
			for (int X = 0; X < W; X++) {
				Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
				if (inMapT(X, Z) || t.fullOfWater)
					continue;
				float wetMax = 0, lowest = 1e30f;
				for (int c = 0; c < 4; c++) {
					const size_t vi = (size_t)(Z + (c >> 1)) * EW + X + (c & 1);
					wetMax = std::max(wetMax, wetAt[vi]);
					lowest = std::min(lowest, height[vi]);
				}
				if (wetMax > 0.3f && lowest < seaLevel) {
					t.fullOfWater = true;
					t.waterLevel = seaLevel;
					waterSrc[(size_t)Z * W + X] = 3;
				}
			}
	// ... and from every tile of the sea on over the land it reaches below its level (none left
	// dry under it beside the sea, holes in it), not over a river's water
	if (seaLevel > -1e29f) {
		std::deque<std::pair<int, int>> queue;
		for (int Z = 0; Z < H; Z++)
			for (int X = 0; X < W; X++) {
				const Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
				if (!inMapT(X, Z) && t.fullOfWater && t.waterLevel <= seaLevel + 0.01f && waterSrc[(size_t)Z * W + X] != 1)
					queue.push_back({ X, Z });
			}
		while (!queue.empty()) {
			const auto [x, z] = queue.front();
			queue.pop_front();
			const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
			for (const auto& q : nb) {
				if (q[0] < 0 || q[1] < 0 || q[0] >= W || q[1] >= H || inMapT(q[0], q[1]))
					continue;
				Terrain::Tile& t = e.tiles[(size_t)q[1] * W + q[0]];
				if (t.fullOfWater)
					continue;
				// (the land's own height under a river's bank: the sea goes over it)
				auto own = [&](int vx, int vz) { return std::min(H_(vx, vz), bankFrom[(size_t)vz * EW + vx]); };
				if (std::min({ own(q[0], q[1]), own(q[0] + 1, q[1]), own(q[0], q[1] + 1), own(q[0] + 1, q[1] + 1) }) >= seaLevel)
					continue;
				t.fullOfWater = true;
				t.waterLevel = seaLevel;
				waterSrc[(size_t)q[1] * W + q[0]] = 3;
				queue.push_back({ q[0], q[1] });
			}
		}
	}
	// Inside the water (all four tiles round a vertex under it) the land stays under it: a river's
	// banks where a sea spread over them drew jagged lines of sand in the water (the play test of
	// 2026-11-10)
	for (int Z = 1; Z < H; Z++)
		for (int X = 1; X < W; X++) {
			if (inMapV(X, Z))
				continue;
			float lvl = 1e30f;
			bool all = true;
			for (int c = 0; c < 4; c++) {
				const Terrain::Tile& t = e.tiles[(size_t)(Z - 1 + (c >> 1)) * W + X - 1 + (c & 1)];
				all = all && t.fullOfWater;
				lvl = std::min(lvl, t.waterLevel);
			}
			if (all)
				H_(X, Z) = std::min(H_(X, Z), lvl - 0.6f);
		}

	// ---- Lakes and ponds where the land holds water: a priority flood from the copy's outer
	// edge and the map (where water drains away) fills every hollow to its spill height; the
	// hollows big and deep enough become lakes, the small ones ponds, a little under their rim
	int lakes = 0, ponds = 0;
	{
		std::vector<float> filled((size_t)EW * EH, 0.0f);
		std::vector<uint8_t> done((size_t)EW * EH, 0);
		using QE = std::pair<float, uint32_t>;
		std::priority_queue<QE, std::vector<QE>, std::greater<QE>> pq;
		for (int Z = 0; Z <= H; Z++)
			for (int X = 0; X <= W; X++) {
				const size_t vi = (size_t)Z * EW + X;
				if (X == 0 || Z == 0 || X == W || Z == H || inMapV(X, Z)) {
					filled[vi] = H_(X, Z);
					done[vi] = 1;
					pq.push({ filled[vi], (uint32_t)vi });
				}
			}
		while (!pq.empty()) {
			const auto [f, vi] = pq.top();
			pq.pop();
			const int X = (int)(vi % EW), Z = (int)(vi / EW);
			const int nb[4][2] = { { X + 1, Z }, { X - 1, Z }, { X, Z + 1 }, { X, Z - 1 } };
			for (const auto& q : nb) {
				if (q[0] < 0 || q[1] < 0 || q[0] > W || q[1] > H)
					continue;
				const size_t ni = (size_t)q[1] * EW + q[0];
				if (done[ni])
					continue;
				done[ni] = 1;
				filled[ni] = std::max(H_(q[0], q[1]), f);
				pq.push({ filled[ni], (uint32_t)ni });
			}
		}
		// the hollow tiles, grouped: a tile is in a hollow if its lowest corner lies under the
		// filled surface there
		std::vector<int> label((size_t)W * H, -1);
		struct Basin { std::vector<std::pair<int, int>> tiles; float spill; bool lake; float rank; };
		std::vector<Basin> basins;
		for (int Z = 0; Z < H; Z++)
			for (int X = 0; X < W; X++) {
				if (inMapT(X, Z) || label[(size_t)Z * W + X] >= 0 || e.tiles[(size_t)Z * W + X].fullOfWater)
					continue;
				auto hollow = [&](int x, int z) {
					const float f = std::min({ filled[(size_t)z * EW + x], filled[(size_t)z * EW + x + 1], filled[(size_t)(z + 1) * EW + x], filled[(size_t)(z + 1) * EW + x + 1] });
					const float lowCorner = std::min({ H_(x, z), H_(x + 1, z), H_(x, z + 1), H_(x + 1, z + 1) });
					return f - lowCorner > 0.35f;
				};
				if (!hollow(X, Z))
					continue;
				std::vector<std::pair<int, int>> tilesOf{ { X, Z } };
				label[(size_t)Z * W + X] = 1;
				float spill = 1e30f, deepest = 0.0f;
				for (size_t k = 0; k < tilesOf.size(); k++) {
					const auto [x, z] = tilesOf[k];
					spill = std::min(spill, filled[(size_t)z * EW + x]);
					deepest = std::max(deepest, filled[(size_t)z * EW + x] - H_(x, z));
					const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
					for (const auto& q : nb) {
						if (q[0] < 0 || q[1] < 0 || q[0] >= W || q[1] >= H || inMapT(q[0], q[1]))
							continue;
						int& l = label[(size_t)q[1] * W + q[0]];
						if (l >= 0 || e.tiles[(size_t)q[1] * W + q[0]].fullOfWater || !hollow(q[0], q[1]))
							continue;
						l = 1;
						tilesOf.push_back({ q[0], q[1] });
					}
				}
				// keep the real ones: a lake from 40 tiles, a pond from 6 (and only some of the
				// small ones, chosen by the place), never a puddle under a metre deep
				const size_t area = tilesOf.size();
				const bool pond = area >= 6 && area < 40 && deepest > 0.9f;
				const bool lake = area >= 40 && deepest > 1.5f;
				if (pond || lake)
					basins.push_back({ std::move(tilesOf), spill, lake, (float)area * (0.5f + Unit(HashAt(seed, X, Z, 95))) });
			}
		// not every hollow holds water: the biggest (with a random lean), a few per area of land
		std::sort(basins.begin(), basins.end(), [](const Basin& a, const Basin& b) { return a.rank > b.rank; });
		const int outside = W * H - w * h;
		// (none any more: the hollows' water stood in blocks beside the rivers and coasts, the
		// splotches of the play tests of 2026-11-11)
		const int maxLakes = 0 * std::max(2, outside / 9000), maxPonds = 0 * std::max(3, outside / 5000);
		for (const Basin& b : basins) {
			if (b.lake ? lakes >= maxLakes : ponds >= maxPonds)
				continue;
			const float level = b.spill - 0.25f;
			for (const auto& [x, z] : b.tiles) {
				if (std::min({ H_(x, z), H_(x + 1, z), H_(x, z + 1), H_(x + 1, z + 1) }) >= level)
					continue;
				Terrain::Tile& t = e.tiles[(size_t)z * W + x];
				t.fullOfWater = true;
				t.waterLevel = level;
				waterSrc[(size_t)z * W + x] = 4;
			}
			(b.lake ? lakes : ponds)++;
		}
	}

	lap("water");
	// ---- Materials, per vertex. Zones (the bed under water, sand along it, rock on steep
	// slopes, snow above the map's snow line) each reach their material through a chain of the
	// map's own transitions from the ground (grass -> snow -> mountain, say): the stronger the
	// zone at a vertex, the farther along its chain, so neighbours differ by one link at most and
	// a transition tile always joins them. Elsewhere the map's ground, with patches of its others.
	std::vector<std::vector<int>> pairsOf(M);
	for (const auto& [key, table] : mats.fits) {
		pairsOf[key.first].push_back(key.second);
		pairsOf[key.second].push_back(key.first);
	}
	// the shortest chain of materials from a to b (each step a transition pair), at most 4 long,
	// through no material of the kind `avoid` on the way
	auto chain = [&](int a, int b, int avoid = -1) {
		std::vector<int> path;
		if (a < 0 || b < 0)
			return path;
		if (a == b)
			return std::vector<int>{ a };
		std::vector<int> prev(M, -2);
		std::deque<int> q{ a };
		prev[a] = -1;
		while (!q.empty() && prev[b] == -2) {
			const int c = q.front();
			q.pop_front();
			for (int nb : pairsOf[c])
				if (prev[nb] == -2 && (nb == b || (int)mats.kinds[nb] != avoid)) {
					prev[nb] = c;
					q.push_back(nb);
				}
		}
		if (prev[b] == -2)
			return path;
		for (int c = b; c != -1; c = prev[c])
			path.push_back(c);
		std::reverse(path.begin(), path.end());
		if (path.size() > 4)
			path.clear();
		return path;
	};
	// a zone's material: the most used of its kind that a chain reaches from the ground
	// (rock not by way of snow: half-strength rock came out as snow along the shores, the
	// play test of 2026-11-10; else any)
	auto zoneChain = [&](Kind k, int preferred) {
		const int avoid = k == K_ROCK ? (int)K_SNOW : -1;
		std::vector<int> best = chain(matGrass, preferred, avoid);
		if (!best.empty())
			return best;
		for (int i = 0; i < M; i++)
			if (mats.kinds[i] == k && matCount[i] > 0) {
				std::vector<int> c = chain(matGrass, i, avoid);
				if (!c.empty() && (best.empty() || c.size() < best.size() || (c.size() == best.size() && matCount[i] > matCount[best.back()])))
					best = c;
			}
		return best;
	};
	const std::vector<int> bedChain = zoneChain(K_SAND, matBed), sandChain = zoneChain(K_SAND, matSand);
	const std::vector<int> rockChain = zoneChain(K_ROCK, matRock), snowChain = zoneChain(K_SNOW, matSnow);
	printf("Extend map: zone chains from the ground: bed %zu, sand %zu, rock %zu, snow %zu materials\n", bedChain.size(), sandChain.size(), rockChain.size(), snowChain.size());
	for (const auto* zc : { &bedChain, &sandChain, &rockChain, &snowChain }) {
		std::string names;
		for (int m : *zc)
			names += " " + mats.groups[m]->name;
		printf("Extend map:  chain%s\n", names.c_str());
	}
	std::vector<int> mat((size_t)EW * EH, matGrass);
	std::vector<uint8_t> matFixed((size_t)EW * EH, 0);
	std::vector<float> zoneStrength((size_t)EW * EH, 0.0f); // the strongest zone's (the filter below leaves the strong ones)
	// the near ring's rock by its mountain share (tenths): the far rings' grids are too coarse
	// for their slopes, they take the share of rock the near ring's ground of their kind has
	std::array<double, 11> rockBinSum{}, rockBinN{};
	// the forest floor, if the map has one that joins its ground
	int matForestZone = mats.find(K_FOREST, matCount);
	if (matForestZone >= 0 && (matCount[matForestZone] == 0 || !mats.hasPair(matForestZone, matGrass)))
		matForestZone = -1;
	// the slope at each vertex, and averaged over 3 x 3 (the rock zone's)
	std::vector<float> riseAt((size_t)EW * EH, 0.0f), riseAvg((size_t)EW * EH, 0.0f);
	for (int Z = 0; Z < EH; Z++)
		for (int X = 0; X < EW; X++) {
			const float v = H_(X, Z);
			riseAt[(size_t)Z * EW + X] = std::max({ std::abs(H_(X + 1, Z) - v), std::abs(H_(X - 1, Z) - v), std::abs(H_(X, Z + 1) - v), std::abs(H_(X, Z - 1) - v) }) / 5.0f;
		}
	for (int Z = 0; Z < EH; Z++)
		for (int X = 0; X < EW; X++) {
			float sum = 0;
			int cnt = 0;
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int X2 = X + dx, Z2 = Z + dz;
					if (X2 < 0 || Z2 < 0 || X2 >= EW || Z2 >= EH)
						continue;
					sum += riseAt[(size_t)Z2 * EW + X2];
					cnt++;
				}
			riseAvg[(size_t)Z * EW + X] = sum / cnt;
		}
	for (int Z = 0; Z < EH; Z++)
		for (int X = 0; X < EW; X++) {
			const size_t i = (size_t)Z * EW + X;
			const int sx = X - n, sz = Z - n;
			if (inMapV(X, Z)) {
				if (sx == 0 || sz == 0 || sx == w || sz == h) {
					const int sm = seamMat[(size_t)sz * VW + sx];
					mat[i] = sm >= 0 ? sm : matGrass;
					matFixed[i] = 1;
				}
				else
					matFixed[i] = 2; // inside the map: not drawn by the extension
				continue;
			}
			if (M == 0)
				continue;
			const float px = (float)X, pz = (float)Z;
			const float v = H_(X, Z);
			const float rise = std::max({ std::abs(H_(X + 1, Z) - v), std::abs(H_(X - 1, Z) - v), std::abs(H_(X, Z + 1) - v), std::abs(H_(X, Z - 1) - v) }) / 5.0f;
			bool wetHere = false, nearWater = false;
			float level = -1e30f;
			for (int tz = Z - 3; tz < Z + 3; tz++)
				for (int tx = X - 3; tx < X + 3; tx++) {
					const Terrain::Tile* t = e.getTile(tx, tz);
					if (!t || !t->fullOfWater)
						continue;
					nearWater = true;
					level = std::max(level, t->waterLevel);
					if (tx >= X - 1 && tx <= X && tz >= Z - 1 && tz <= Z)
						wetHere = true;
				}
			const float jitter = Fbm(seed, px, pz, 9.0f, 3, 33);
			// each zone's strength, 0 to 1
			const float sBed = wetHere ? std::clamp((level - v) / 1.5f, 0.0f, 1.0f) : 0.0f;
			const float sSand = nearWater && !wetHere ? std::clamp(1.0f - (v - level) / (1.8f + jitter), 0.0f, 1.0f) * std::clamp(1.0f - (rise - 0.3f) / 0.2f, 0.0f, 1.0f) : 0.0f;
			const float sSnow = snowAt(v, riseAvg[i], jitter);
			const float sRock = rockAt(v, riseAvg[i], jitter) * (1 - sSnow);
			// (a dry map's sand away from the water, in the sand zone's steps from the grass)
			const float sDry = wetHere ? 0.0f : aridAt(px + 2.0f * jitter, pz) * (1 - sSnow);
			if (!wetHere && !nearWater) {
				const int b = std::clamp((int)std::lround(mountainAt[i] * 10.0f), 0, 10);
				(void)b;
			}
			struct Zone { float s; const std::vector<int>* c; };
			const Zone zones[5] = { { sBed, &bedChain }, { sSand, &sandChain }, { sRock, &rockChain }, { sSnow, &snowChain }, { sDry, &sandChain } };
			int m = matGrass;
			float strongest = 0.0f;
			for (const Zone& z : zones)
				if (z.s > strongest && z.c->size() > 1) {
					strongest = z.s;
					const size_t k = std::min(z.c->size() - 1, (size_t)(z.s * z.c->size()));
					m = (*z.c)[k];
				}
			// next to the map, its edge's own ground carried on outwards (the nearest seam corner's,
			// where it is a ground that joins the extension's), giving way to the extension's ground
			// along a wandering line 6 to 30 tiles out. (The ring's ground had begun right at the
			// map's mesh, a straight line between the map's edge ground and another, the play test
			// of 2026-11-28.)
			if (strongest <= 0.0f) {
				const int sx = std::clamp(X - n, 0, w), sz = std::clamp(Z - n, 0, h);
				const int sm = seamMat[(size_t)sz * VW + sx];
				const float out = (float)std::max({ n - X, X - (n + w), n - Z, Z - (n + h), 0 });
				const float reach = 18.0f + 12.0f * Fbm(seed, px + 2.0f * jitter, pz, 14.0f, 3, 191);
				if (sm >= 0 && sm < M && sm != matGrass && out < reach && mats.hasPair(sm, matGrass)) {
					const Kind kd = mats.kinds[sm];
					if (kd == K_GRASS || kd == K_DIRT || kd == K_FOREST) {
						m = sm;
						strongest = 1.0f;
					}
				}
			}
			// forests where the map grows them (its forest floor), in big patches on gentle ground
			if (strongest <= 0.0f && matForestZone >= 0 && rise < 0.45f) {
				const float f = Fbm(seed, px + 4.0f * jitter, pz, 38.0f, 4, 140);
				if (f > 0.18f + 0.5f * dry) {
					m = matForestZone;
					strongest = 1.0f;
				}
			}
			if (strongest <= 0.0f && landMats.size() > 1) {
				// patches of the map's other ground (meadows, earth, scrub), where they join it
				// each of the map's other grounds in its own patches (its own noise), the first that
				// joins the ground wins
				for (size_t k = 1; k < landMats.size() && k < 6; k++) {
					const float p = Fbm(seed, px + 3.0f * jitter, pz, 22.0f + 6.0f * k, 4, 34 + (int)k * 7);
					const float need = 0.22f + 0.05f * k; // the map's commoner grounds in more patches
					if (p > need && mats.hasPair(landMats[k], matGrass)) {
						m = landMats[k];
						break;
					}
				}
			}
			mat[i] = m;
			zoneStrength[i] = strongest;
		}
	// (No majority filter over the materials any more: it put grass straight beside rock, which no
	// picture joins, and the tiles' fixing below took the rock back to grass, the play test of
	// 2026-11-11. The rock zone takes the slope averaged over 3 x 3 instead, so it doesn't flip
	// from one vertex to the next.)
	{
		// (test runs: how much of the extension each material covers, and how steep it is)
		std::vector<int> cnt(M + 1, 0);
		double steep = 0, all = 0;
		for (int Z = 1; Z + 1 < EH; Z++)
			for (int X = 1; X + 1 < EW; X++) {
				const size_t i = (size_t)Z * EW + X;
				if (matFixed[i] || mat[i] < 0 || mat[i] >= M)
					continue;
				cnt[mat[i]]++;
				const float v = height[i];
				const float rise = std::max({ std::abs(height[i + 1] - v), std::abs(height[i - 1] - v), std::abs(height[i + EW] - v), std::abs(height[i - EW] - v) }) / 5.0f;
				all += 1;
				steep += rise > rockSlope;
			}
		std::string list;
		for (int m = 0; m < M; m++)
			if (cnt[m] * 200 > all)
				list += " " + mats.groups[m]->name + " " + std::to_string((int)(100.0 * cnt[m] / all)) + "%";
		printf("Extend map: materials%s; %.0f%% steeper than the rock slope\n", list.c_str(), all > 0 ? 100.0 * steep / all : 0.0);
	}
	// the near ring's rock by its mountain share, from the materials it shows (rock and snow
	// whole, the steps of the chain towards rock half): the far rings take it for their land (the
	// zones' strengths gave far more rock than the near ring shows, a beige far ring against a
	// green near one, the play test of 2026-11-10)
	for (int Z = 0; Z < EH; Z++)
		for (int X = 0; X < EW; X++) {
			const size_t i = (size_t)Z * EW + X;
			if (matFixed[i] || !dryAt[i] || mat[i] < 0 || mat[i] >= M)
				continue;
			const Kind kd = mats.kinds[mat[i]];
			float r = kd == K_ROCK || kd == K_SNOW ? 1.0f : 0.0f;
			if (r == 0 && rockChain.size() > 2 && std::find(rockChain.begin() + 1, rockChain.end() - 1, mat[i]) != rockChain.end() - 1)
				r = 0.5f;
			const int b = std::clamp((int)std::lround(mountainAt[i] * 10.0f), 0, 10);
			rockBinSum[b] += r;
			rockBinN[b] += 1;
		}
	// Every tile must have a picture: one material, or two that a transition of the map's joins
	// in that pattern. A tile that has none goes back to the ground (or to its seam corner's
	// material, by the map's edge), and its neighbours are looked at again.
	auto tileOk = [&](int X, int Z) {
		const int c[4] = { mat[(size_t)Z * EW + X], mat[(size_t)Z * EW + X + 1], mat[(size_t)(Z + 1) * EW + X + 1], mat[(size_t)(Z + 1) * EW + X] };
		int a = c[0], b = -1;
		for (int k = 1; k < 4; k++)
			if (c[k] != a) {
				if (b >= 0 && c[k] != b)
					return false;
				b = c[k];
			}
		if (b < 0)
			return true;
		const int lo2 = std::min(a, b), hi2 = std::max(a, b);
		auto it = mats.fits.find({ lo2, hi2 });
		if (it == mats.fits.end())
			return false;
		int bits = 0;
		for (int k = 0; k < 4; k++)
			if (c[k] == hi2)
				bits |= 1 << k;
		return !it->second[bits].empty();
	};
	for (int pass = 0; pass < 16; pass++) {
		bool changed = false;
		for (int Z = 0; Z < H; Z++)
			for (int X = 0; X < W; X++) {
				if (inMapT(X, Z) || tileOk(X, Z))
					continue;
				const size_t ci[4] = { (size_t)Z * EW + X, (size_t)Z * EW + X + 1, (size_t)(Z + 1) * EW + X + 1, (size_t)(Z + 1) * EW + X };
				// keep the material that most of the corners can join (a seam corner's first; on a
				// tie the zone's rather than the ground, so peaks keep their snow), and bring the
				// corners that can't join it to it
				int keep = -1;
				for (size_t c : ci)
					if (matFixed[c] == 1) { keep = mat[c]; break; }
				if (keep < 0) {
					int bestScore = -1;
					for (size_t c : ci) {
						const int cand = mat[c];
						int score = 0;
						for (size_t o : ci)
							score += (mat[o] == cand || mats.hasPair(mat[o], cand)) ? 2 : 0;
						score += cand != matGrass;
						if (pass >= 10)
							score = cand == matGrass ? 100 : 0; // at last, the ground
						if (score > bestScore) { bestScore = score; keep = cand; }
					}
				}
				// the other material the tile may keep: the first corner that joins keep
				int other = -1;
				for (size_t c : ci)
					if (mat[c] != keep && mats.hasPair(mat[c], keep)) { other = mat[c]; break; }
				for (size_t c : ci)
					if (!matFixed[c] && mat[c] != keep && (mat[c] != other || pass >= 6)) {
						mat[c] = keep;
						changed = true;
					}
			}
		if (!changed)
			break;
	}
	int unmatched = 0;
	// A material's pictures as the map uses them: each by how often its tiles show it, picked in
	// patches about 6 tiles across (a smooth noise), turned and flipped at random. (Picked at
	// random per tile, pictures of different brightness checkered the hills, the play test of
	// 2026-11-10.)
	std::map<const TerrainTexture*, int> pictureUse;
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++)
			pictureUse[map.getTile(x, z)->texture]++;
	auto pickPicture = [&](int m, int X, int Z) -> TerrainTexture* {
		const auto& group = mats.groups[m]->textures;
		double total = 0;
		for (const auto& [k, tex] : group)
			total += pictureUse[tex.get()] + 0.02;
		const float u = std::clamp(0.5f + 0.9f * Fbm(seed, (float)X, (float)Z, 6.0f, 2, 170 + m), 0.0f, 0.9999f);
		double acc = 0;
		for (const auto& [k, tex] : group) {
			acc += (pictureUse[tex.get()] + 0.02) / total;
			if (u < acc)
				return tex.get();
		}
		return group.rbegin()->second.get();
	};
	for (int Z = 0; Z < H; Z++)
		for (int X = 0; X < W; X++) {
			if (inMapT(X, Z))
				continue;
			Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
			const int c[4] = { mat[(size_t)Z * EW + X], mat[(size_t)Z * EW + X + 1], mat[(size_t)(Z + 1) * EW + X + 1], mat[(size_t)(Z + 1) * EW + X] };
			const uint64_t r = HashAt(seed, X, Z, 1);
			int a = c[0], b = -1;
			for (int k = 1; k < 4; k++)
				if (c[k] != a)
					b = c[k];
			bool done = false;
			if (b >= 0) {
				const int lo2 = std::min(a, b), hi2 = std::max(a, b);
				auto it = mats.fits.find({ lo2, hi2 });
				if (it != mats.fits.end()) {
					int bits = 0;
					for (int k = 0; k < 4; k++)
						if (c[k] == hi2)
							bits |= 1 << k;
					const std::vector<Oriented>& options = it->second[bits];
					bool pure = true;
					for (int k = 0; k < 4; k++)
						pure = pure && (c[k] == lo2 || c[k] == hi2);
					if (!options.empty() && pure) {
						// (in patches, as the plain tiles: at random they checkered the slopes)
						const float u = std::clamp(0.5f + 0.9f * Fbm(seed, (float)X, (float)Z, 6.0f, 2, 180), 0.0f, 0.9999f);
						const Oriented& o = options[std::min((size_t)(u * options.size()), options.size() - 1)];
						t.texture = o.tex;
						t.rot = o.rot;
						t.xflip = o.xf;
						t.zflip = o.zf;
						done = true;
					}
				}
				if (!done) {
					// no picture joins these corners: one material, the seam's by the map's edge (so
					// the edge's row doesn't turn into battlements), else the corners' commonest
					unmatched++;
					const size_t ci[4] = { (size_t)Z * EW + X, (size_t)Z * EW + X + 1, (size_t)(Z + 1) * EW + X + 1, (size_t)(Z + 1) * EW + X };
					int best = -1, bestN = -1;
					for (int k = 0; k < 4; k++) {
						int cnt = 0;
						for (int o = 0; o < 4; o++)
							cnt += c[o] == c[k];
						cnt += matFixed[ci[k]] == 1 ? 10 : 0;
						if (cnt > bestN) { bestN = cnt; best = c[k]; }
					}
					a = best;
				}
			}
			if (!done && a >= 0 && a < M) {
				t.texture = pickPicture(a, X, Z);
				t.rot = (r >> 8) & 3;
				t.xflip = (r >> 10) & 1;
				t.zflip = (r >> 11) & 1;
			}
		}

	// test runs: "WKB_EXTEND_HEIGHTS=<file>": the copy's vertex heights, (W + 1) x (H + 1) floats
	// after a header of 5 (W + 1, H + 1, n, w, h)
	if (const char* dump = getenv("WKB_EXTEND_HEIGHTS"))
		if (FILE* f = fopen(dump, "wb")) {
			const float hdr[5] = { (float)EW, (float)EH, (float)n, (float)w, (float)h };
			fwrite(hdr, sizeof(float), 5, f);
			fwrite(height.data(), sizeof(float), height.size(), f);
			fclose(f);
		}
	// test runs: "WKB_EXTEND_DUMP=<file.ppm>": the copy from above, a pixel per tile (material
	// kinds' colours, hill-shaded; water blue; the map's mesh edge marked)
	if (const char* dump = getenv("WKB_EXTEND_DUMP"))
		if (FILE* f = fopen(dump, "wb")) {
			fprintf(f, "P6\n%d %d\n255\n", W, H);
			static const uint8_t KC[7][3] = { { 110, 170, 70 }, { 130, 125, 120 }, { 245, 245, 250 }, { 220, 200, 140 }, { 40, 100, 40 }, { 140, 105, 70 }, { 200, 0, 200 } };
			for (int Z = H - 1; Z >= 0; Z--)
				for (int X = 0; X < W; X++) {
					const Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
					const float v = H_(X, Z), gx = H_(X + 1, Z) - v, gz = H_(X, Z + 1) - v;
					const float shade = std::clamp(0.75f + (-gx + gz) * 0.06f, 0.3f, 1.3f) * (0.6f + 0.4f * std::clamp((v - lo) / relief, 0.0f, 1.0f));
					int k = K_OTHER;
					if (t.texture) {
						auto mi = mats.index.find(t.texture->grp);
						if (mi != mats.index.end())
							k = mats.kinds[mi->second];
						else if (auto tc = mats.transitionCorners.find(t.texture); tc != mats.transitionCorners.end())
							k = mats.kinds[tc->second[0]];
					}
					uint8_t px[3];
					for (int c = 0; c < 3; c++)
						px[c] = (uint8_t)std::clamp(KC[k][c] * shade, 0.0f, 255.0f);
					// ("WKB_EXTEND_DUMP_COLOUR": each tile its material's mean colour, unshaded; a
					// transition its corners' mean)
					if (getenv("WKB_EXTEND_DUMP_COLOUR") && t.texture) {
						const std::array<int, 4> cm = TileCornerMaterials(mats, &t);
						float sum[3] = { 0, 0, 0 };
						int cnt = 0;
						for (int m : cm)
							if (m >= 0 && m < M) {
								for (int c = 0; c < 3; c++)
									sum[c] += mats.colour[m][c];
								cnt++;
							}
						if (cnt > 0)
							for (int c = 0; c < 3; c++)
								px[c] = (uint8_t)std::clamp(sum[c] / cnt, 0.0f, 255.0f);
					}
					if (t.fullOfWater) {
						const float depth = std::clamp((t.waterLevel - v) / 8.0f, 0.0f, 1.0f);
						px[0] = (uint8_t)(40 - 20 * depth); px[1] = (uint8_t)(110 - 50 * depth); px[2] = (uint8_t)(210 - 60 * depth);
						if (getenv("WKB_EXTEND_DUMP_SRC")) {
							static const uint8_t SC[5][3] = { { 0, 0, 0 }, { 0, 220, 255 }, { 30, 60, 200 }, { 230, 0, 230 }, { 255, 80, 0 } };
							const uint8_t sc = waterSrc[(size_t)Z * W + X];
							if (sc)
								for (int c = 0; c < 3; c++)
									px[c] = SC[sc][c];
						}
					}
					else if (getenv("WKB_EXTEND_DUMP_SRC") && seaLevel > -1e29f && std::min({ v, H_(X + 1, Z), H_(X, Z + 1), H_(X + 1, Z + 1) }) < seaLevel) {
						px[0] = 255; px[1] = 0; px[2] = 0; // dry but below the sea
					}
					const bool edgeLine = ((X == n - 1 || X == n + w) && Z >= n - 1 && Z <= n + h) || ((Z == n - 1 || Z == n + h) && X >= n - 1 && X <= n + w);
					if (edgeLine) { px[0] = 255; px[1] = 220; px[2] = 0; }
					fwrite(px, 1, 3, f);
				}
			fclose(f);
		}

	{
		// how much of the extension is under water, and how deep (the log)
		int riverTiles = 0, seaTiles = 0;
		double riverDepth = 0;
		for (int Z = 0; Z < H; Z++)
			for (int X = 0; X < W; X++) {
				if (inMapT(X, Z))
					continue;
				const Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
				if (!t.fullOfWater)
					continue;
				if (riverLevel[(size_t)Z * W + X] > -1e29f) {
					riverTiles++;
					riverDepth += t.waterLevel - 0.25f * (H_(X, Z) + H_(X + 1, Z) + H_(X, Z + 1) + H_(X + 1, Z + 1));
				}
				else
					seaTiles++;
			}
		printf("Extend map: water outside the map: %d river tiles (mean depth %.2f), %d sea and lake tiles\n", riverTiles, riverTiles ? riverDepth / riverTiles : 0.0, seaTiles);
	}
	// ---- Trees: forests on the forest floor (dense), copses where its patches thin out, and
	// lone trees over the meadows in loose groups; none in water, on sand, rock or snow, or on
	// steep ground. Places jittered from the tile's hash, so they keep no grid.
	if (trees) {
		trees->clear();
		const int matForest = mats.find(K_FOREST, matCount);
		auto heightAt = [&](float x, float z) {
			const int ix = std::clamp((int)x, 0, W - 1), iz = std::clamp((int)z, 0, H - 1);
			const float fx = x - ix, fz = z - iz;
			const float a = H_(ix, iz) + (H_(ix + 1, iz) - H_(ix, iz)) * fx;
			const float b = H_(ix, iz + 1) + (H_(ix + 1, iz + 1) - H_(ix, iz + 1)) * fx;
			return a + (b - a) * fz;
		};
		for (int Z = 1; Z < H - 1; Z++)
			for (int X = 1; X < W - 1; X++) {
				if (inMapT(X, Z))
					continue;
				const Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
				if (t.fullOfWater)
					continue;
				const int c[4] = { mat[(size_t)Z * EW + X], mat[(size_t)Z * EW + X + 1], mat[(size_t)(Z + 1) * EW + X + 1], mat[(size_t)(Z + 1) * EW + X] };
				int forestCorners = 0, badCorners = 0;
				for (int k = 0; k < 4; k++) {
					if (c[k] < 0 || c[k] >= M)
						continue;
					const Kind kd = mats.kinds[c[k]];
					forestCorners += c[k] == matForest || kd == K_FOREST;
					badCorners += kd == K_ROCK || kd == K_SNOW || kd == K_SAND;
				}
				if (badCorners > 0)
					continue;
				const float rise = std::max({ std::abs(H_(X + 1, Z) - H_(X, Z)), std::abs(H_(X, Z + 1) - H_(X, Z)), std::abs(H_(X + 1, Z + 1) - H_(X, Z)) }) / 5.0f;
				if (rise > 0.5f)
					continue;
				// trees per tile: a forest's, its edge's, or the meadows' (grouped by a noise)
				const float groves = Fbm(seed, (float)X, (float)Z, 16.0f, 3, 120);
				// (without a forest floor of its own, the map's trees gather in copses)
				const float copse = matForest >= 0 && matCount[matForest] > 0 ? 0.12f : 0.4f;
				float density = forestCorners == 4 ? 0.8f : forestCorners > 0 ? 0.35f : (groves > 0.38f ? copse : 0.004f);
				density *= std::clamp(1.0f - (rise - 0.3f) / 0.2f, 0.0f, 1.0f);
				// (a dry map's grass: few trees, as along a desert's watercourses)
				density *= 1.0f - 0.85f * dry;
				for (int k = 0; k < 2; k++) {
					const uint64_t r = HashAt(seed, X, Z, 130 + k);
					if (Unit(r) >= density * 0.5f)
						continue;
					const float fx = X + Unit(Mix(r)), fz = Z + Unit(Mix(r ^ 0x55));
					ExtendedTree tr;
					tr.x = (fx - e.edge) * 5.0f;
					tr.z = (fz - e.edge) * 5.0f;
					tr.y = heightAt(fx, fz);
					tr.yaw = Unit(Mix(r ^ 0x77)) * 6.2831853f;
					tr.scale = 0.8f + 0.45f * Unit(Mix(r ^ 0x99));
					tr.variant = (uint32_t)(Mix(r ^ 0xAB) >> 32);
					tr.forest = forestCorners > 0;
					trees->push_back(tr);
				}
			}
	}

	// ---- The far rings (FarTerrain): nested square rings around the copy, each twice as coarse as
	// the one inside it. Their land is the near ring's own (farBase and landAt, the same noise), the
	// rivers carry on as water along their courses, the sea is its flat surface; colours from the
	// map's materials by the same zones. Each ring's outer edge follows the next ring's inner edge,
	// and the copy's outer edge ring 0's, so no crack opens between them.
	// The far part from the cache when it was made before for the same map, generator and settings
	// (FarLandCache.h): its key, everything it depends on
	FarLandCache::Key farKey;
	bool farCached = false;
	const auto farStart = std::chrono::steady_clock::now();
	if (far && farRings > 0 && FarLandCache::Enabled()) {
		FarLandCache::Hasher k;
		k.value(FarLandCache::FORMAT_VERSION);
		k.value(EXTEND_MAP_ALGORITHM);
		k.text(__DATE__ " " __TIME__); // (any rebuild of this file: a change of the generator)
		k.value(FarLandCache::Salt());
		k.value(n);
		k.value(farRings);
		k.value(detail);
		k.value(shadows);
		k.value(seed);
		k.value(map.width);
		k.value(map.height);
		k.value(map.edge);
		k.array(map.vertices);
		if (store) {
			k.value(store->x0); k.value(store->z0); k.value(store->cell); k.value(store->w); k.value(store->h); k.value(store->seaLevel);
			k.array(store->v);
		}
		k.array(map.heightFraction);
		for (int z = 0; z < (int)map.height; z++)
			for (int x = 0; x < (int)map.width; x++) {
				const Terrain::Tile* t = map.getTile(x, z);
				const int tex = t && t->texture ? t->texture->id : -1;
				k.value(tex);
				k.value((uint8_t)(t ? t->rot | (t->xflip << 2) | (t->zflip << 3) | (t->fullOfWater << 4) : 0));
				k.value(t ? t->waterLevel : 0.0f);
				if (map.waterDesign)
					k.value(map.waterDesign->at(x, z));
			}
		for (const Vector3& l : map.lakes)
			k.value(l);
		if (map.waterDesign)
			for (const WaterDesign::FarHint& hint : map.waterDesign->farland) {
				k.value((int)hint.kind); k.value(hint.degrees); k.value(hint.spread); k.value(hint.from); k.value(hint.weight);
				k.value(hint.hasAt); k.value(hint.at); k.value(hint.level);
			}
		k.value(M);
		for (int i = 0; i < M; i++) {
			k.value(mats.colour[i]);
			k.value(mats.kinds[i]);
		}
		k.array(height);
		farKey = { k.a, k.b };
		farCached = FarLandCache::Load(farKey, *far, height);
		if (farCached) {
			const FarLandCache::Stats st = FarLandCache::GetStats();
			printf("Extend map: far land from the cache (%016llx): %.0f ms, %.0f ms saved so far\n",
				(unsigned long long)farKey.a, st.loadMs, st.savedMs);
			lap("far land from the cache");
		}
	}
	if (far && farRings > 0 && !farCached) {
		far->vertices.clear();
		far->indices.clear();
		far->blocks.clear();
		const float S0 = farFoot0; // ring 0's spacing, tiles
		constexpr float B0 = 48.0f;  // ring 0's width, tiles; each ring twice the one before
		// the river points in buckets of 32 tiles, for the nearest one to a place (on a flat grid,
		// 5 x 5 buckets searched: at least 64 tiles round, beyond the valleys' reach)
		constexpr float RB = 32.0f;
		constexpr int RR = 2;
		static_assert(RB * RR >= RIVER_VALLEY_REACH, "the lookup must reach the valleys' edge");
		int rbx0 = 0, rbz0 = 0, rbx1 = -1, rbz1 = -1;
		for (size_t k = 0; k < riverPts.size(); k++) {
			const int bx = (int)std::floor(riverPts[k].x / RB), bz = (int)std::floor(riverPts[k].z / RB);
			if (k == 0) { rbx0 = rbx1 = bx; rbz0 = rbz1 = bz; }
			rbx0 = std::min(rbx0, bx); rbx1 = std::max(rbx1, bx);
			rbz0 = std::min(rbz0, bz); rbz1 = std::max(rbz1, bz);
		}
		const int rbw = rbx1 - rbx0 + 1, rbh = rbz1 - rbz0 + 1;
		std::vector<std::vector<int>> riverBuckets((size_t)std::max(rbw, 0) * std::max(rbh, 0));
		for (size_t k = 0; k < riverPts.size(); k++)
			riverBuckets[(size_t)((int)std::floor(riverPts[k].z / RB) - rbz0) * rbw + (int)std::floor(riverPts[k].x / RB) - rbx0].push_back((int)k);
		auto nearestRiver = [&](float px, float pz, float& u, float& level, float& half) {
			u = 1e30f;
			const int bx = (int)std::floor(px / RB) - rbx0, bz = (int)std::floor(pz / RB) - rbz0;
			for (int z = std::max(bz - RR, 0); z <= std::min(bz + RR, rbh - 1); z++)
				for (int x = std::max(bx - RR, 0); x <= std::min(bx + RR, rbw - 1); x++)
					for (int k : riverBuckets[(size_t)z * rbw + x]) {
						const RiverPt& p = riverPts[k];
						const float dd = std::sqrt((p.x - px) * (p.x - px) + (p.z - pz) * (p.z - pz)) - p.half;
						if (dd < u) { u = dd; level = p.level; half = p.half; }
					}
		};
		// (more saturated and a little darker than the pictures' means: averaged, a picture's
		// colour is paler than the picture looks, and without its relief and the screen's
		// occlusion the far land had stood too bright and grey beside the map, at dawn and dusk
		// most, the play test of 2026-11-11)
		auto colourOf = [&](int m) {
			std::array<float, 3> c = m >= 0 && m < M ? mats.colour[m] : std::array<float, 3>{ 90, 110, 60 };
			const float lum = 0.299f * c[0] + 0.587f * c[1] + 0.114f * c[2];
			for (int q = 0; q < 3; q++)
				c[q] = std::clamp((lum + (c[q] - lum) * 1.35f) * 0.86f, 0.0f, 255.0f);
			return c;
		};
		std::array<float, 11> rockShare{};
		for (int b = 0; b <= 10; b++)
			rockShare[b] = rockBinN[b] >= 20 ? (float)(rockBinSum[b] / rockBinN[b]) : (b > 0 ? rockShare[b - 1] : 0.0f);
		printf("Extend map: rock share by mountain share: %.2f %.2f %.2f %.2f %.2f %.2f\n", rockShare[0], rockShare[2], rockShare[4], rockShare[6], rockShare[8], rockShare[10]);
		// the near ring's colour field: its vertices' materials' mean colours, smoothed twice over
		// 3 x 3 (PS: the pictures fade into it towards the far rings)
		{
			std::vector<std::array<float, 3>> cf((size_t)EW * EH);
			for (size_t i = 0; i < cf.size(); i++)
				cf[i] = colourOf(mat[i]);
			for (int pass = 0; pass < 2; pass++) {
				std::vector<std::array<float, 3>> out = cf;
				for (int Z = 0; Z < EH; Z++)
					for (int X = 0; X < EW; X++) {
						std::array<float, 3> sum = { 0, 0, 0 };
						int cnt = 0;
						for (int dz = -1; dz <= 1; dz++)
							for (int dx = -1; dx <= 1; dx++) {
								const int X2 = X + dx, Z2 = Z + dz;
								if (X2 < 0 || Z2 < 0 || X2 >= EW || Z2 >= EH)
									continue;
								for (int q = 0; q < 3; q++)
									sum[q] += cf[(size_t)Z2 * EW + X2][q];
								cnt++;
							}
						for (int q = 0; q < 3; q++)
							out[(size_t)Z * EW + X][q] = sum[q] / cnt;
					}
				cf.swap(out);
			}
			far->nearColour.resize(cf.size());
			for (size_t i = 0; i < cf.size(); i++) {
				auto b8 = [&](float f) { return (uint32_t)std::clamp((int)std::lround(f), 0, 255); };
				far->nearColour[i] = b8(cf[i][0]) | (b8(cf[i][1]) << 8) | (b8(cf[i][2]) << 16) | (255u << 24);
			}
		}
		const std::array<float, 3> cGrass = colourOf(matGrass), cRock = colourOf(matRock >= 0 ? matRock : matGrass);
		const std::array<float, 3> cSnow = matSnow >= 0 ? colourOf(matSnow) : std::array<float, 3>{ 235, 238, 242 };
		const std::array<float, 3> cSand = colourOf(matSand >= 0 ? matSand : matGrass);
		const std::array<float, 3> cForest = matForestZone >= 0 ? colourOf(matForestZone)
			: std::array<float, 3>{ cGrass[0] * 0.55f, cGrass[1] * 0.62f, cGrass[2] * 0.5f };
		auto mix3 = [](std::array<float, 3> a, const std::array<float, 3>& b, float t) {
			for (int c = 0; c < 3; c++)
				a[c] += (b[c] - a[c]) * std::clamp(t, 0.0f, 1.0f);
			return a;
		};

		lap("materials and trees");
		struct Ring {
			std::vector<float> xs, zs;   // the grid's lines (copy tile coordinates)
			float ix0, iz0, ix1, iz1;    // its hole: the ring inside it
			float s = 1;                 // its spacing, tiles
			std::vector<float> hgt;      // per grid point: the land (under water its bed)
			std::vector<float> lvl;      // per grid point: the water's level over it (-1e30: none)
			std::vector<uint8_t> water;  // per grid point: under water (lvl over hgt)
			std::vector<uint8_t> used;   // per grid point: on a drawn cell
			std::vector<uint8_t> lake;   // per grid point: its water a lake's (spreads no further)
			std::vector<uint8_t> fresh;  // per grid point: its water a river's or a lake's (not the sea's)
			std::vector<float> mtn;      // per grid point: the land's mountain share
			std::vector<float> flat;     // per grid point: how far the last ring has settled to its level
			int nx() const { return (int)xs.size(); }
			int nz() const { return (int)zs.size(); }
		};
		// A ring's grid lines: outwards from its hole at its spacing, and along the hole's edge the
		// lines of the grid inside it, every other one (ring 0: the copy's vertices, every
		// round(s)-th; at a spacing under a tile all of them and the points between). So each of a
		// ring's points along its hole lies on a vertex of the grid inside, which the stitching
		// below puts on the ring's own edge. (The edge's points had been spread evenly over it:
		// almost none of them on the inner grid's vertices, the two edges cut the corners
		// differently, and on steep ground the cracks between them showed the sky through the
		// mountains as tall bright slits, like waterfalls out of thin air, the play test of
		// 2026-11-28.)
		auto edgeLines = [](const std::vector<float>* inner, float i0, float i1, float s) {
			std::vector<float> v;
			if (inner) {
				for (size_t k = 0; k < inner->size(); k += 2)
					v.push_back((*inner)[k]);
				if ((inner->size() & 1) == 0)
					v.push_back(inner->back());
				return v;
			}
			if (s < 1.0f) {
				const int m = std::max(1, (int)std::lround((i1 - i0) / s));
				for (int k = 0; k <= m; k++)
					v.push_back(i0 + (i1 - i0) * k / m);
				return v;
			}
			const int step = std::max(1, (int)std::lround(s));
			const int a = (int)std::lround(i0), b = (int)std::lround(i1);
			for (int x = a; x < b; x += step)
				v.push_back((float)x);
			if (v.size() > 1 && b - (int)v.back() < step / 2)
				v.pop_back(); // (no sliver of a cell at the end)
			v.push_back((float)b);
			return v;
		};
		auto lines = [](float o0, const std::vector<float>& mid, float o1, float s) {
			std::vector<float> v;
			for (float x = o0; x < mid.front() - 0.5f * s; x += s)
				v.push_back(x);
			v.insert(v.end(), mid.begin(), mid.end());
			for (float x = mid.back() + s; x <= o1 + 0.5f * s; x += s)
				v.push_back(x);
			return v;
		};
		std::vector<Ring> rings(farRings);
		// (test runs: "WKB_FAR_NOWATER": the far rings without their water's surfaces)
		const bool noFarWater = getenv("WKB_FAR_NOWATER") != nullptr, ringTint = getenv("WKB_FAR_RINGTINT") != nullptr;
		// ("WKB_FAR_OLDLAKES": the lakes cut down to their level anywhere, as before 2026-11-29; with the cache off)
		const bool oldLakes = getenv("WKB_FAR_OLDLAKES") != nullptr;
		float x0 = 0, z0 = 0, x1 = (float)W, z1 = (float)H;
		// the detail's cut-off at a place of a ring: its spacing at its inner edge, the next ring's
		// at its outer edge
		auto footAt = [](const auto& R, float px, float pz) {
			const float bw = std::max(R.ix0 - R.xs.front(), 1.0f);
			const float f = std::clamp(std::max({ R.ix0 - px, px - R.ix1, R.iz0 - pz, pz - R.iz1 }) / bw, 0.0f, 1.0f);
			return R.s * (1.0f + f * f * (3 - 2 * f));
		};
		// the height of the land alone (no rivers) at a place of a ring: for the normals
		auto landHeight = [&](const auto& R, float px, float pz) {
			const float foot = footAt(R, px, pz);
			float sw;
			const float sv = storeAt(px, pz, sw);
			const float gen = sw < 1 ? farBase(px, pz, foot) + landAt(px, pz, foot).detail : 0.0f;
			return gen + (sv - gen) * sw;
		};
		// The extension's end is round: the distance from the playable area (copy tiles) out to
		// where the ground beyond takes over, the same as the shaders' FarGroundShare; the rings'
		// cells beyond it are not made (its square corners had shown as a quad on the horizon,
		// the play test of 2026-11-13; and they cost polygons)
		const float playX0 = (float)e.edge, playX1 = (float)(e.edge + map.width - 2 * map.edge);
		const float playZ0 = (float)e.edge, playZ1 = (float)(e.edge + map.height - 2 * map.edge);
		const float roundEnd = (float)e.edge + B0 * (float)((1 << farRings) - 1);
		auto outOfPlay = [&](float px, float pz) {
			const float ox = std::max({ playX0 - px, px - playX1, 0.0f }), oz = std::max({ playZ0 - pz, pz - playZ1, 0.0f });
			return std::sqrt(ox * ox + oz * oz);
		};
		for (int k = 0; k < farRings; k++) {
			Ring& R = rings[k];
			const float s = S0 * (float)(1 << k), b = B0 * (float)(1 << k);
			R.s = s;
			R.ix0 = x0; R.iz0 = z0; R.ix1 = x1; R.iz1 = z1;
			R.xs = lines(x0 - b, edgeLines(k > 0 ? &rings[k - 1].xs : nullptr, x0, x1, s), x1 + b, s);
			R.zs = lines(z0 - b, edgeLines(k > 0 ? &rings[k - 1].zs : nullptr, z0, z1, s), z1 + b, s);
			x0 -= b; z0 -= b; x1 += b; z1 += b;
			const int NX = R.nx(), NZ = R.nz();
			R.hgt.assign((size_t)NX * NZ, 0.0f);
			R.lvl.assign((size_t)NX * NZ, -1e30f);
			R.water.assign((size_t)NX * NZ, 0);
			R.lake.assign((size_t)NX * NZ, 0);
			R.fresh.assign((size_t)NX * NZ, 0);
			R.used.assign((size_t)NX * NZ, 0);
			R.mtn.assign((size_t)NX * NZ, 0.0f);
			R.flat.assign((size_t)NX * NZ, 0.0f);
			for (int j = 0; j + 1 < NZ; j++)
				for (int i = 0; i + 1 < NX; i++) {
					const float cx = 0.5f * (R.xs[i] + R.xs[i + 1]), cz = 0.5f * (R.zs[j] + R.zs[j + 1]);
					if (cx > R.ix0 && cx < R.ix1 && cz > R.iz0 && cz < R.iz1)
						continue; // the hole
					if (outOfPlay(cx, cz) > roundEnd + 0.75f * s)
						continue; // beyond the round end
					for (int c = 0; c < 4; c++)
						R.used[(size_t)(j + (c >> 1)) * NX + i + (c & 1)] = 1;
				}
			// The land keeps its own bed everywhere; the water is a level over it (a river's, the
			// sea's), drawn as a flat surface, so its shore is where the land rises out of it (the
			// grid points set to the water's level had torn the slopes beside them into walls and
			// holes, and drawn the shores along the grid, the play test of 2026-11-10)
			ParallelFor(NZ, [&](int j) {
				for (int i = 0; i < NX; i++) {
					const size_t gi = (size_t)j * NX + i;
					if (!R.used[gi])
						continue;
					const float px = R.xs[i], pz = R.zs[j];
					// (the noise without the octaves finer than the grid, which aliased into spikes; the
					// cut-off growing across the ring to the next ring's, so the detail falls off
					// smoothly instead of halving at each ring's edge)
					const float foot = footAt(R, px, pz);
					Land L = landAt(px, pz, foot);
					float v = seaCap(farBase(px, pz, foot) + L.detail, L.wet);
					// the map's own far land: its heights and its sea, no generated lakes
					{
						float sw;
						const float sv = storeAt(px, pz, sw);
						if (sw > 0) {
							v += (sv - v) * sw;
							L.lake *= 1 - sw;
							if (store->seaLevel > -1e29f) {
								const float sWet = sv < store->seaLevel - 0.2f ? 1.0f : 0.0f;
								L.wet += (sWet - L.wet) * sw;
							}
						}
					}
					R.mtn[gi] = L.mtn;
					float lvl = -1e30f;
					// a lake: its level the broad base's (without the octaves under 150 tiles, so
					// it stays nearly flat over the lake), the land sinking under it towards the
					// middle; its shores where the land rises out of it
					// (its water spreads no further, and along its edge the land rises over it: a lake
					// over lower land beside it had run out to the near ring's edge and stopped
					// there in a straight line, a hole, the play test of 2026-11-11)
					// (the nearest river first: no lake within its valley's reach, where the valley cut the land
					// out from under the lake's level and the lake's water had hung in the air over it, a sheet
					// standing against the sky; its pits beside the river, the play test of 2026-11-29)
					float u, level = 0, half = 1;
					nearestRiver(px, pz, u, level, half);
					const float u2 = u - 0.35f * s;
					if (!oldLakes) {
						const float away = std::clamp((u2 - (RIVER_VALLEY_REACH + s)) / 30.0f, 0.0f, 1.0f);
						L.lake *= away * away * (3 - 2 * away);
					}
					bool lakeHere = false;
					float lakeAt = -1e30f;
					if (L.lake > 0) {
						const float lakeLevel = farBase(px, pz, std::max(foot, 150.0f)) - 1.0f;
						// (only where the land lies near the lake's level already: on a hillside, tens of
						// units over the broad base's level, the land cut down to it had stood in pits with
						// stepped walls and dry floors, the play test of 2026-11-29)
						const float lowLand = std::clamp(1.0f - (v - lakeLevel - 3.0f) / (5.0f + 0.03f * relief), 0.0f, 1.0f);
						if (!oldLakes)
							L.lake *= lowLand * lowLand * (3 - 2 * lowLand);
					}
					if (L.lake > 0) {
						const float lakeLevel = farBase(px, pz, std::max(foot, 150.0f)) - 1.0f;
						const float k = L.lake * L.lake * (3 - 2 * L.lake);
						v += (std::min(v, lakeLevel - 2.0f - 0.03f * relief) - v) * k;
						if (k > 0.05f) {
							lvl = lakeAt = lakeLevel;
							lakeHere = true;
						}
						else {
							const float r = std::clamp(L.lake / 0.13f, 0.0f, 1.0f);
							v += (std::max(v, lakeLevel + 0.4f) - v) * r * r * (3 - 2 * r);
						}
					}
					// rivers: the water's level along a corridor (a river narrower than the grid
					// still shows), the bed sloping down through it from the banks without a step
					// (the step and the banks held over the water drew terraces and holes in the
					// rivers, the play test of 2026-11-10)
					bool riverHere = false;
					if (u2 < 2.5f * s) {
						lvl = level;
						riverHere = true;
					}
					if (u2 <= 0)
						v = std::min(v, std::max(level + 0.35f + 0.9f * u2, level - 2.5f));
					else if (u2 < RIVER_VALLEY_REACH + s) {
						v = RiverValley(v, level, u2);
						// (over the river's level along its corridor: hollows beside it under its
						// level showed as splotches of water)
						// (not where it runs at the sea's level into the sea: a strip of land had
						// stood between the two)
						if (u2 < 2.5f * s && (seaLevel < -1e29f || (level > seaLevel + 0.3f && L.wet <= 0.3f)))
							v = std::max(v, level + 0.3f);
					}
					// the sea's level over the land near the map's seas
					// (over 0.3: a little of it put the sea over the low land along the rivers, in
					// blocks of water beside them, the play test of 2026-11-11)
					if (seaLevel > -1e29f && L.wet > 0.3f)
						lvl = std::max(lvl, seaLevel);
					R.hgt[gi] = v;
					R.lvl[gi] = lvl;
					R.lake[gi] = lakeHere && lvl == lakeAt; // (not where a river's or the sea's took over)
					// (fresh where the river or the lake is, unless the sea's rule holds there: rivers in
					// the fjords run at the sea's level, and by the level alone they had counted as
					// the sea, blue in a flood, the play test of 2026-11-12)
					// (where the edge's water carries on: the kind it is on the map, a wide river
					// running out as a river)
					R.fresh[gi] = seaLevel > -1e29f && L.wet > 0.3f ? L.seaFrac < 0.5f : (R.lake[gi] || riverHere);
				}
			});
		}
		// The ground beyond the last ring (to the horizon, drawn by the sky): the sea if most of the
		// last ring's outer edge is, at its level; else land at the edge's mean height. Over the
		// last ring's outer part its land settles to that level, along a line wandering with a
		// noise (a straight one drew straight coasts), the sea's shores rising out of it.
		{
			Ring& R = rings.back();
			const int NX = R.nx(), NZ = R.nz();
			double wetN = 0, all = 0, hsum = 0;
			for (int j = 0; j < NZ; j++)
				for (int i = 0; i < NX; i++) {
					// (its round end: the points of its last cells)
					const size_t gi = (size_t)j * NX + i;
					if (!R.used[gi] || outOfPlay(R.xs[i], R.zs[j]) < roundEnd - 1.5f * R.s)
						continue;
					all += 1;
					const bool wet = R.lvl[gi] > R.hgt[gi];
					wetN += wet;
					if (!wet)
						hsum += R.hgt[gi];
				}
			far->outerSea = seaLevel > -1e29f && wetN > 0.5 * all;
			far->outerLevel = far->outerSea ? seaLevel : (all > wetN ? (float)(hsum / (all - wetN)) : seaLevel);
			if (!far->outerSea && seaLevel > -1e29f)
				far->outerLevel = std::max(far->outerLevel, seaLevel + 1.0f);
			const float bw = std::max(R.ix0 - R.xs.front(), 1.0f);
			for (int j = 0; j < NZ; j++)
				for (int i = 0; i < NX; i++) {
					const size_t gi = (size_t)j * NX + i;
					if (!R.used[gi])
						continue;
					const float px = R.xs[i], pz = R.zs[j];
					// (round, as the end: by the distance from the playable area, all of it settled a
					// little before the end)
					const float f = std::clamp((outOfPlay(px, pz) - (roundEnd - bw)) / (0.85f * bw), 0.0f, 1.2f)
						+ 0.12f * Fbm(seed, px, pz, 90.0f, 3, 160, R.s);
					const float k = std::clamp((f - 0.7f) / 0.3f, 0.0f, 1.0f);
					const float wgt = k * k * (3 - 2 * k);
					R.flat[gi] = wgt;
					if (far->outerSea) {
						// the land sinks under the sea towards the end
						R.hgt[gi] += (far->outerLevel - 3.0f - R.hgt[gi]) * wgt;
						if (wgt > 0) {
							R.lvl[gi] = std::max(R.lvl[gi], far->outerLevel);
							R.fresh[gi] = 0;
						}
					}
					else // the land settles to the level, the sea's floor rises out of it
						R.hgt[gi] += (far->outerLevel - R.hgt[gi]) * wgt;
				}
		}
		for (Ring& R : rings)
			for (size_t gi = 0; gi < R.hgt.size(); gi++)
				R.water[gi] = R.used[gi] && R.lvl[gi] > R.hgt[gi];
		// The water on over every point it reaches below its level (a sea's, a river's): a point
		// under it beside the water but outside its rule had drawn the cell between them dry, sand
		// in stair steps along the shores and holes in the sea (the play test of 2026-11-11)
		for (Ring& R : rings) {
			const int NX = R.nx(), NZ = R.nz();
			std::deque<size_t> queue;
			for (size_t gi = 0; gi < R.hgt.size(); gi++)
				if (R.water[gi] && !R.lake[gi])
					queue.push_back(gi);
			while (!queue.empty()) {
				const size_t gi = queue.front();
				queue.pop_front();
				const int i = (int)(gi % NX), j = (int)(gi / NX);
				for (const auto& [di, dj] : { std::pair{ 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } }) {
					const int i2 = i + di, j2 = j + dj;
					if (i2 < 0 || j2 < 0 || i2 >= NX || j2 >= NZ)
						continue;
					const size_t g = (size_t)j2 * NX + i2;
					if (!R.used[g] || R.water[g] || R.hgt[g] >= R.lvl[gi])
						continue;
					R.lvl[g] = std::max(R.lvl[g], R.lvl[gi]);
					R.water[g] = 1;
					R.fresh[g] = R.fresh[gi];
					queue.push_back(g);
				}
			}
		}
		// Detail falling off gradually: over the outer part of each ring its land is smoothed
		// towards the next ring's coarser grid (the step from one ring to the next was abrupt, the
		// play test of 2026-11-10)
		for (Ring& R : rings) {
			const int NX = R.nx(), NZ = R.nz();
			const float bw = std::max(R.ix0 - R.xs.front(), 1.0f);
			for (int pass = 0; pass < 2; pass++) {
				std::vector<float> out = R.hgt;
				for (int j = 1; j + 1 < NZ; j++)
					for (int i = 1; i + 1 < NX; i++) {
						const size_t gi = (size_t)j * NX + i;
						if (!R.used[gi] || R.water[gi])
							continue;
						const float px = R.xs[i], pz = R.zs[j];
						const float out_ = std::max({ R.ix0 - px, px - R.ix1, R.iz0 - pz, pz - R.iz1 }); // into the ring
						const float f = std::clamp(out_ / bw, 0.0f, 1.0f);
						const float wgt = std::clamp((f - 0.35f) / 0.65f, 0.0f, 1.0f);
						if (wgt <= 0)
							continue;
						float sum = 0, cnt = 0;
						for (const auto& [di, dj] : { std::pair{ 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } }) {
							const size_t g = (size_t)(j + dj) * NX + i + di;
							if (R.used[g]) { sum += R.hgt[g]; cnt += 1; }
						}
						if (cnt > 0)
							out[gi] = R.hgt[gi] + (sum / cnt - R.hgt[gi]) * 0.5f * wgt * wgt * (3 - 2 * wgt);
					}
				R.hgt.swap(out);
			}
		}
		// No far land steeper than FAR_SLOPE_CAP (height over distance, world units) above its
		// neighbours: the sea's share and the land forms are worked out apart, so a massif or a range
		// had risen out of the water within a grid step, 900 units over 80 out on the coarse rings,
		// and the ranges' crests had stood as knife edges: spires and horns against the sky, and walls
		// a tile wide beside the water nearer in (the play test of 2026-11-29). The land falls away to
		// the water and the lower land round it at most this steeply, about 42 degrees, as steep as
		// mountains' slopes stand (two sweeps over each ring, each point against its 8 neighbours
		// already done). The copy's own: SLOPE_CAP, a little steeper (45 degrees), its land forms finer.
		constexpr float SLOPE_CAP = 1.0f, FAR_SLOPE_CAP = 0.9f;
		// (keepEdge: its outer row as stitched to the next ring stays, the rest falls away from it)
		auto capRing = [&](Ring& R, bool keepEdge) {
			const int NX = R.nx(), NZ = R.nz();
			auto relax = [&](int i, int j, int di, int dj) {
				const int i2 = i + di, j2 = j + dj;
				if (i2 < 0 || j2 < 0 || i2 >= NX || j2 >= NZ)
					return;
				const size_t gi = (size_t)j * NX + i, g2 = (size_t)j2 * NX + i2;
				if (!R.used[g2])
					return;
				const float dx = (R.xs[i2] - R.xs[i]) * 5.0f, dz = (R.zs[j2] - R.zs[j]) * 5.0f;
				// (from the water's surface beside it, not its bed: no dry pits under the water's level)
				const float from = R.water[g2] ? std::max(R.hgt[g2], R.lvl[g2]) : R.hgt[g2];
				R.hgt[gi] = std::min(R.hgt[gi], from + FAR_SLOPE_CAP * std::sqrt(dx * dx + dz * dz));
			};
			auto movable = [&](int i, int j) {
				const size_t gi = (size_t)j * NX + i;
				return R.used[gi] && !R.water[gi] && !(keepEdge && (i == 0 || j == 0 || i == NX - 1 || j == NZ - 1));
			};
			for (int j = 0; j < NZ; j++)
				for (int i = 0; i < NX; i++)
					if (movable(i, j)) {
						relax(i, j, -1, 0); relax(i, j, -1, -1); relax(i, j, 0, -1); relax(i, j, 1, -1);
					}
			for (int j = NZ - 1; j >= 0; j--)
				for (int i = NX - 1; i >= 0; i--)
					if (movable(i, j)) {
						relax(i, j, 1, 0); relax(i, j, 1, 1); relax(i, j, 0, 1); relax(i, j, -1, 1);
					}
		};
		for (Ring& R : rings)
			capRing(R, false);
		// and across the rings' seams, from the inside out: each ring's points along its hole no higher
		// than the ring inside it there (its outer row lies on them), then that ring capped again, so
		// the land falls away on both sides of a seam (stitched after, a ring's outer row had stood as
		// a wall over its next row, 300 units over 60, the play test of 2026-11-29)
		for (size_t k = 0; k + 1 < rings.size(); k++) {
			const Ring& R = rings[k];
			Ring& O = rings[k + 1];
			const int NX = O.nx(), NZ = O.nz(), RX = R.nx(), RZ = R.nz();
			auto exact = [](const std::vector<float>& ls, float p) {
				const int a = (int)(std::lower_bound(ls.begin(), ls.end(), p - 1e-3f) - ls.begin());
				return a < (int)ls.size() && std::abs(ls[a] - p) < 1e-3f ? a : -1;
			};
			for (int j = 0; j < NZ; j++)
				for (int i = 0; i < NX; i++) {
					const float px = O.xs[i], pz = O.zs[j];
					const bool onX = std::abs(px - O.ix0) < 1e-3f || std::abs(px - O.ix1) < 1e-3f;
					const bool onZ = std::abs(pz - O.iz0) < 1e-3f || std::abs(pz - O.iz1) < 1e-3f;
					if (!((onX && pz >= O.iz0 - 1e-3f && pz <= O.iz1 + 1e-3f) || (onZ && px >= O.ix0 - 1e-3f && px <= O.ix1 + 1e-3f)))
						continue;
					const int ri = exact(R.xs, px), rj = exact(R.zs, pz);
					const size_t gi = (size_t)j * NX + i;
					if (ri < 0 || rj < 0 || ri >= RX || rj >= RZ || !O.used[gi] || O.water[gi])
						continue;
					const size_t rg = (size_t)rj * RX + ri;
					const float inner = R.water[rg] ? std::max(R.hgt[rg], R.lvl[rg]) : R.hgt[rg];
					O.hgt[gi] = std::min(O.hgt[gi], inner);
				}
			capRing(O, false);
		}
		// (test runs: "WKB_FAR_SPIKES": each ring's points standing farthest from their neighbours'
		// mean, in world units)
		if (getenv("WKB_FAR_SPIKES"))
			for (size_t k = 0; k < rings.size(); k++) {
				const Ring& R = rings[k];
				const int NX = R.nx(), NZ = R.nz();
				std::vector<std::pair<float, size_t>> worst;
				for (int j = 1; j + 1 < NZ; j++)
					for (int i = 1; i + 1 < NX; i++) {
						const size_t gi = (size_t)j * NX + i;
						if (!R.used[gi] || !R.used[gi - 1] || !R.used[gi + 1] || !R.used[gi - NX] || !R.used[gi + NX])
							continue;
						const float d = R.hgt[gi] - 0.25f * (R.hgt[gi - 1] + R.hgt[gi + 1] + R.hgt[gi - NX] + R.hgt[gi + NX]);
						worst.push_back({ std::abs(d), gi });
					}
				std::sort(worst.begin(), worst.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
				for (size_t q = 0; q < worst.size() && q < 6; q++) {
					const size_t gi = worst[q].second;
					const int i = (int)(gi % NX), j = (int)(gi / NX);
					printf("Extend map: ring %zu (grid %.2f) spike %.1f at world (%.0f, %.0f), height %.1f, water %d, mtn %.2f\n", k, R.s, worst[q].first,
						(R.xs[i] - n) * 5.0f, (R.zs[j] - n) * 5.0f, R.hgt[gi], (int)R.water[gi], R.mtn[gi]);
				}
			}
		// a ring's height along its hole's edge, between its own grid points there
		auto edgeHeight = [](const Ring& R, float px, float pz) {
			const int NX = R.nx();
			auto along = [](const std::vector<float>& ls, float p, int& a, float& t) {
				a = (int)(std::upper_bound(ls.begin(), ls.end(), p) - ls.begin()) - 1;
				a = std::clamp(a, 0, (int)ls.size() - 2);
				t = std::clamp((p - ls[a]) / std::max(ls[a + 1] - ls[a], 1e-4f), 0.0f, 1.0f);
			};
			int a, c;
			float t, q;
			along(R.xs, px, a, t);
			along(R.zs, pz, c, q);
			// on a vertical edge (x fixed): interpolate along z, and the other way
			if (std::abs(px - R.ix0) < 1e-3f || std::abs(px - R.ix1) < 1e-3f) {
				const int i = (int)(std::lower_bound(R.xs.begin(), R.xs.end(), px - 1e-3f) - R.xs.begin());
				return R.hgt[(size_t)c * NX + i] * (1 - q) + R.hgt[(size_t)(c + 1) * NX + i] * q;
			}
			const int j = (int)(std::lower_bound(R.zs.begin(), R.zs.end(), pz - 1e-3f) - R.zs.begin());
			return R.hgt[(size_t)j * NX + a] * (1 - t) + R.hgt[(size_t)j * NX + a + 1] * t;
		};
		// Stitching: ring k's outer edge on ring k + 1's inner edge (from the outside in, so each
		// ring's edge takes the next one's as that one already stands)
		for (int k = farRings - 2; k >= 0; k--) {
			Ring& R = rings[k];
			const Ring& O = rings[k + 1];
			const int NX = R.nx(), NZ = R.nz();
			for (int j = 0; j < NZ; j++)
				for (int i = 0; i < NX; i++) {
					if (!(i == 0 || j == 0 || i == NX - 1 || j == NZ - 1))
						continue;
					const size_t gi = (size_t)j * NX + i;
					R.hgt[gi] = edgeHeight(O, R.xs[i], R.zs[j]);
					R.water[gi] = R.lvl[gi] > R.hgt[gi];
				}
		}
		// (and each ring falling away from its stitched outer row: no wall along a seam)
		for (Ring& R : rings)
			capRing(R, true);
		// and the copy's outer edge on ring 0's inner edge. Where ring 0 is water there, the copy
		// keeps its own bed if it is deeper (lifted, its last tile was shallow water over a dark bed
		// with the surf's foam, a dark line along the seam at dusk)
		auto edgeWet = [](const Ring& R, float px, float pz) {
			const int NX = R.nx();
			auto idx = [](const std::vector<float>& ls, float p) {
				int a = (int)(std::upper_bound(ls.begin(), ls.end(), p) - ls.begin()) - 1;
				return std::clamp(a, 0, (int)ls.size() - 2);
			};
			const int a = idx(R.xs, px), c = idx(R.zs, pz);
			const int i = (int)(std::lower_bound(R.xs.begin(), R.xs.end(), px - 1e-3f) - R.xs.begin());
			const int j = (int)(std::lower_bound(R.zs.begin(), R.zs.end(), pz - 1e-3f) - R.zs.begin());
			if (std::abs(px - R.ix0) < 1e-3f || std::abs(px - R.ix1) < 1e-3f)
				return R.water[(size_t)c * NX + i] && R.water[(size_t)(c + 1) * NX + i];
			return R.water[(size_t)j * NX + a] && R.water[(size_t)j * NX + a + 1];
		};
		// ring 0's land along its hole no higher than the copy there, ring 0 falling away from it again
		// (its outer row kept): the copy's edge takes ring 0's heights, and where ring 0 stood far over
		// the copy's land (or under it, as below) the copy's last tile had been a wall a tile wide, a
		// blade against the sky (the play test of 2026-11-29)
		{
			Ring& R = rings[0];
			const int NX = R.nx(), NZ = R.nz();
			for (int j = 0; j < NZ; j++)
				for (int i = 0; i < NX; i++) {
					const float px = R.xs[i], pz = R.zs[j];
					const bool onX = std::abs(px - R.ix0) < 1e-3f || std::abs(px - R.ix1) < 1e-3f;
					const bool onZ = std::abs(pz - R.iz0) < 1e-3f || std::abs(pz - R.iz1) < 1e-3f;
					if (!((onX && pz >= R.iz0 - 1e-3f && pz <= R.iz1 + 1e-3f) || (onZ && px >= R.ix0 - 1e-3f && px <= R.ix1 + 1e-3f)))
						continue;
					const size_t gi = (size_t)j * NX + i;
					if (!R.used[gi] || R.water[gi])
						continue;
					const float along = onX ? pz : px;
					const int a = std::clamp((int)std::floor(along + 1e-4f), 0, onX ? H : W);
					const float t = std::clamp(along - a, 0.0f, 1.0f);
					const int X = std::clamp((int)std::lround(px), 0, W), Z = std::clamp((int)std::lround(pz), 0, H);
					const float h0 = onX ? H_(X, a) : H_(a, Z), h1 = onX ? H_(X, std::min(a + 1, H)) : H_(std::min(a + 1, W), Z);
					R.hgt[gi] = std::min(R.hgt[gi], h0 + (h1 - h0) * t);
				}
			capRing(R, true);
		}
		for (int Z = 0; Z <= H; Z++)
			for (int X = 0; X <= W; X++) {
				if (!(X == 0 || Z == 0 || X == W || Z == H))
					continue;
				const float h = edgeHeight(rings[0], (float)X, (float)Z);
				if (edgeWet(rings[0], (float)X, (float)Z) && H_(X, Z) < h)
					continue;
				H_(X, Z) = h;
			}
		// and the copy's outer band from its edge, as stitched, into its own land further in, over
		// COPY_BLEND tiles: the copy had met the far land's heights only over its last few tiles, so
		// where ring 0 stood over the copy's land there, its edge was a rim a few tiles wide along
		// the whole side, 40 to 60 units over the land inside it; from the ground its straight line
		// was the flat top of a dark block on the skyline, the far land rising behind it showing over
		// it as slivers (the user's play test 10 of 17.9, 2026-12-04, item 1: half mountains). Each
		// point goes towards the straight line from the edge to the point COPY_BLEND tiles in,
		// all the way at the edge and less and less inwards; not by water (its tiles keep their
		// levels and beds)
		{
			constexpr int COPY_BLEND = 24;
			const std::vector<float> h0 = height;
			auto wetAround = [&](int X, int Z) {
				for (int dz = -1; dz <= 0; dz++)
					for (int dx = -1; dx <= 0; dx++) {
						const int tx = X + dx, tz = Z + dz;
						if (tx >= 0 && tz >= 0 && tx < W && tz < H && e.tiles[(size_t)tz * W + tx].fullOfWater)
							return true;
					}
				return false;
			};
			for (int Z = 1; Z < H; Z++)
				for (int X = 1; X < W; X++) {
					const int dx = std::min(X, W - X), dz = std::min(Z, H - Z), d = std::min(dx, dz);
					if (d >= COPY_BLEND || inMapV(X, Z) || wetAround(X, Z))
						continue;
					int eX = X, eZ = Z, iX = X, iZ = Z;
					if (dx <= dz) {
						eX = X < W - X ? 0 : W;
						iX = X < W - X ? COPY_BLEND : W - COPY_BLEND;
					}
					else {
						eZ = Z < H - Z ? 0 : H;
						iZ = Z < H - Z ? COPY_BLEND : H - COPY_BLEND;
					}
					const float t = (float)d / COPY_BLEND, k = t * t * (3 - 2 * t);
					const float edgeH = h0[(size_t)eZ * EW + eX], innerH = h0[(size_t)iZ * EW + iX];
					const float line = edgeH + (innerH - edgeH) * t;
					H_(X, Z) = line + (h0[(size_t)Z * EW + X] - line) * k;
				}
		}
		// (ring 0 finer than the copy, under a tile: its points between the copy's vertices on the
		// copy's edge, straight between them as the copy draws it)
		{
			Ring& R = rings[0];
			const int NX = R.nx(), NZ = R.nz();
			for (int j = 0; j < NZ; j++)
				for (int i = 0; i < NX; i++) {
					const float px = R.xs[i], pz = R.zs[j];
					const bool onX = std::abs(px - R.ix0) < 1e-3f || std::abs(px - R.ix1) < 1e-3f;
					const bool onZ = std::abs(pz - R.iz0) < 1e-3f || std::abs(pz - R.iz1) < 1e-3f;
					if (!((onX && pz >= R.iz0 - 1e-3f && pz <= R.iz1 + 1e-3f) || (onZ && px >= R.ix0 - 1e-3f && px <= R.ix1 + 1e-3f)))
						continue;
					const float along = onX ? pz : px;
					const int a = std::clamp((int)std::floor(along + 1e-4f), 0, onX ? H : W);
					const float t = along - a;
					if (t < 1e-3f)
						continue; // on a copy vertex (which took this point's height)
					const int X = (int)std::lround(px), Z = (int)std::lround(pz);
					const float h0 = onX ? H_(X, a) : H_(a, Z), h1 = onX ? H_(X, std::min(a + 1, H)) : H_(std::min(a + 1, W), Z);
					const size_t gi = (size_t)j * NX + i;
					R.hgt[gi] = h0 + (h1 - h0) * t;
					R.water[gi] = R.lvl[gi] > R.hgt[gi];
				}
		}
		// and the copy no steeper either, from a few tiles out from the map (the map's own cliffs carry
		// on over those, steep at first: SLOPE_CAP from 12 tiles out), falling away from its edge as
		// stitched; no lower than the water over its tiles (no dry pits by the shores). (Its rivers'
		// valleys end 60 tiles out from the river: where a mountain stood higher than the valley's
		// side reached, a wall stood round the valley's end, a curved blade against the sky, the play
		// test of 2026-11-29.)
		{
			std::vector<float> floorV((size_t)EW * EH, -1e30f);
			for (int Z = 0; Z < H; Z++)
				for (int X = 0; X < W; X++) {
					const Terrain::Tile& t = e.tiles[(size_t)Z * W + X];
					if (!t.fullOfWater)
						continue;
					for (int c = 0; c < 4; c++) {
						float& f = floorV[(size_t)(Z + (c >> 1)) * EW + X + (c & 1)];
						f = std::max(f, t.waterLevel);
					}
				}
			auto chebOf = [&](int X, int Z) { return std::max({ n - X, X - (n + w), n - Z, Z - (n + h), 0 }); };
			auto movable = [&](int X, int Z) {
				return !inMapV(X, Z) && !(X == 0 || Z == 0 || X == W || Z == H) && chebOf(X, Z) >= 3;
			};
			const std::vector<float> uncapped = height;
			auto relax = [&](int X, int Z, int dx, int dz) {
				const int X2 = X + dx, Z2 = Z + dz;
				if (X2 < 0 || Z2 < 0 || X2 > W || Z2 > H)
					return;
				const size_t vi = (size_t)Z * EW + X, v2 = (size_t)Z2 * EW + X2;
				const float from = std::max(height[v2], floorV[v2]);
				const float cap = SLOPE_CAP + (10.0f - SLOPE_CAP) * std::clamp((12.0f - chebOf(X, Z)) / 9.0f, 0.0f, 1.0f);
				height[vi] = std::max(std::min(height[vi], from + cap * 5.0f * std::sqrt((float)(dx * dx + dz * dz))), std::min(height[vi], floorV[vi]));
			};
			for (int Z = 0; Z <= H; Z++)
				for (int X = 0; X <= W; X++)
					if (movable(X, Z)) {
						relax(X, Z, -1, 0); relax(X, Z, -1, -1); relax(X, Z, 0, -1); relax(X, Z, 1, -1);
					}
			for (int Z = H; Z >= 0; Z--)
				for (int X = W; X >= 0; X--)
					if (movable(X, Z)) {
						relax(X, Z, 1, 0); relax(X, Z, 1, 1); relax(X, Z, 0, 1); relax(X, Z, -1, 1);
					}
			// the other way too over the copy's outer band (its last 48 tiles): no point lower than
			// its neighbours by more than the cap, the land rising to the edge as stitched (the cap
			// lowers only: where ring 0 stood over the copy, it had trimmed the copy's rise to it
			// and left the fixed edge standing, a rim one tile wide along the side, the play test
			// of 2026-12-04, item 1)
			auto band = [&](int X, int Z) {
				return movable(X, Z) && std::min({ X, W - X, Z, H - Z }) <= 48;
			};
			auto lift = [&](int X, int Z, int dx, int dz) {
				const int X2 = X + dx, Z2 = Z + dz;
				if (X2 < 0 || Z2 < 0 || X2 > W || Z2 > H)
					return;
				const size_t vi = (size_t)Z * EW + X, v2 = (size_t)Z2 * EW + X2;
				if (floorV[vi] > -1e29f || floorV[v2] > -1e29f)
					return; // (by water: its level and bed as they are)
				height[vi] = std::max(height[vi], height[v2] - SLOPE_CAP * 5.0f * std::sqrt((float)(dx * dx + dz * dz)));
			};
			for (int pass = 0; pass < 2; pass++) {
				for (int Z = 0; Z <= H; Z++)
					for (int X = 0; X <= W; X++)
						if (band(X, Z)) {
							lift(X, Z, -1, 0); lift(X, Z, -1, -1); lift(X, Z, 0, -1); lift(X, Z, 1, -1);
						}
				for (int Z = H; Z >= 0; Z--)
					for (int X = W; X >= 0; X--)
						if (band(X, Z)) {
							lift(X, Z, 1, 0); lift(X, Z, 1, 1); lift(X, Z, 0, 1); lift(X, Z, -1, 1);
						}
			}
			// and the creases the cap left softened: it holds each point against its 8 neighbours,
			// so the land it cut stood in flat faces meeting in creases along the grid's 8
			// directions, which the tessellated surface drew as sawtooth teeth (a staircase on the
			// mountains beyond the map, the user's play test 10 of 17.9, 2026-12-04). The points the
			// cap moved and those beside them, twice towards their 3 x 3 mean, halfway (the map, the
			// copy's edge and the water as they are)
			{
				std::vector<uint8_t> moved((size_t)EW * EH, 0);
				for (int Z = 0; Z <= H; Z++)
					for (int X = 0; X <= W; X++)
						if (std::abs(height[(size_t)Z * EW + X] - uncapped[(size_t)Z * EW + X]) > 0.5f)
							for (int dz = -1; dz <= 1; dz++)
								for (int dx = -1; dx <= 1; dx++) {
									const int X2 = X + dx, Z2 = Z + dz;
									if (X2 >= 0 && Z2 >= 0 && X2 <= W && Z2 <= H)
										moved[(size_t)Z2 * EW + X2] = 1;
								}
				for (int pass = 0; pass < 2; pass++) {
					std::vector<float> out = height;
					for (int Z = 1; Z < H; Z++)
						for (int X = 1; X < W; X++) {
							const size_t vi = (size_t)Z * EW + X;
							if (!moved[vi] || !movable(X, Z) || floorV[vi] > -1e29f)
								continue;
							float sum = 0;
							for (int dz = -1; dz <= 1; dz++)
								for (int dx = -1; dx <= 1; dx++)
									sum += height[(size_t)(Z + dz) * EW + X + dx];
							out[vi] = height[vi] + (sum / 9.0f - height[vi]) * 0.5f;
						}
					height.swap(out);
				}
			}
		}
		// The fresh water held by the land as it now stands: the land was lowered after the water's
		// levels were set (the slopes' cap, the seams, the last ring settling), and a lake or a
		// river's pool over a dry neighbour lower than its level had hung in the air at its edge, a
		// sheet against the sky (174 units over the land, the play test of 2026-11-29). Such water
		// spills to its lowest dry neighbour's height, over a few passes, so it settles; where it no
		// longer stands over its bed it is gone. (The sea's level stays: its shores are the land's.)
		for (Ring& R : rings) {
			const int NX = R.nx(), NZ = R.nz();
			for (int pass = 0; pass < 12; pass++) {
				bool changed = false;
				for (int j = 0; j < NZ; j++)
					for (int i = 0; i < NX; i++) {
						const size_t gi = (size_t)j * NX + i;
						if (!R.used[gi] || !R.water[gi] || (seaLevel > -1e29f && R.lvl[gi] <= seaLevel + 0.5f))
							continue;
						float lowest = 1e30f;
						for (const auto& [di, dj] : { std::pair{ 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } }) {
							const int i2 = i + di, j2 = j + dj;
							if (i2 < 0 || j2 < 0 || i2 >= NX || j2 >= NZ)
								continue;
							const size_t g2 = (size_t)j2 * NX + i2;
							if (R.used[g2] && !R.water[g2])
								lowest = std::min(lowest, R.hgt[g2]);
						}
						if (lowest < R.lvl[gi] - 1.0f) {
							R.lvl[gi] = std::max(lowest, seaLevel > -1e29f ? seaLevel : -1e30f);
							R.water[gi] = R.lvl[gi] > R.hgt[gi];
							changed = true;
						}
					}
				if (!changed)
					break;
			}
		}
		// (the copy's trees on its land as it now stands)
		if (trees)
			for (ExtendedTree& tr : *trees) {
				const float x = tr.x / 5.0f + e.edge, z = tr.z / 5.0f + e.edge;
				const int ix = std::clamp((int)x, 0, W - 1), iz = std::clamp((int)z, 0, H - 1);
				const float fx = x - ix, fz = z - iz;
				const float a = H_(ix, iz) + (H_(ix + 1, iz) - H_(ix, iz)) * fx;
				const float b = H_(ix, iz + 1) + (H_(ix + 1, iz + 1) - H_(ix, iz + 1)) * fx;
				tr.y = a + (b - a) * fz;
			}
		// (test runs: "WKB_EXTEND_HEIGHTS2=<file>": the copy's heights as WKB_EXTEND_HEIGHTS, after the
		// far rings' stitch)
		if (const char* dump = getenv("WKB_EXTEND_HEIGHTS2"))
			if (FILE* f = fopen(dump, "wb")) {
				const float hdr[5] = { (float)EW, (float)EH, (float)n, (float)w, (float)h };
				fwrite(hdr, sizeof(float), 5, f);
				fwrite(height.data(), sizeof(float), height.size(), f);
				fclose(f);
			}

		lap("far rings");
		// The far land's terrain shadows: each point's horizon in 8 directions (the highest angle the
		// land rises to as seen from it, out to 2,500 tiles in growing steps, over the rings, the copy
		// and the map), drawn as the sun against it (VS_Far)
		std::vector<std::vector<std::array<uint32_t, 2>>> horizons(farRings);
		if (shadows) {
			const auto t0 = std::chrono::steady_clock::now();
			auto bilinear = [](const Ring& R, float px, float pz) {
				auto along = [](const std::vector<float>& ls, float p, int& a, float& t) {
					a = (int)(std::upper_bound(ls.begin(), ls.end(), p) - ls.begin()) - 1;
					a = std::clamp(a, 0, (int)ls.size() - 2);
					t = std::clamp((p - ls[a]) / std::max(ls[a + 1] - ls[a], 1e-4f), 0.0f, 1.0f);
				};
				int a, c;
				float t, q;
				along(R.xs, px, a, t);
				along(R.zs, pz, c, q);
				const int NX = R.nx();
				auto top = [&](int i, int j) { const size_t g = (size_t)j * NX + i; return std::max(R.hgt[g], R.lvl[g]); };
				return (top(a, c) * (1 - t) + top(a + 1, c) * t) * (1 - q) + (top(a, c + 1) * (1 - t) + top(a + 1, c + 1) * t) * q;
			};
			auto surface = [&](float px, float pz) {
				for (int k = 0; k < farRings; k++) {
					const Ring& R = rings[k];
					if (px < R.xs.front() || px > R.xs.back() || pz < R.zs.front() || pz > R.zs.back())
						continue;
					if (px > R.ix0 && px < R.ix1 && pz > R.iz0 && pz < R.iz1) {
						// (inside the first ring: the copy, the map in it)
						const int X = std::clamp((int)std::floor(px), 0, W - 1), Z = std::clamp((int)std::floor(pz), 0, H - 1);
						const float t = std::clamp(px - X, 0.0f, 1.0f), q = std::clamp(pz - Z, 0.0f, 1.0f);
						return (H_(X, Z) * (1 - t) + H_(X + 1, Z) * t) * (1 - q) + (H_(X, Z + 1) * (1 - t) + H_(X + 1, Z + 1) * t) * q;
					}
					return bilinear(R, px, pz);
				}
				return far->outerLevel;
			};
			for (int k = 0; k < farRings; k++) {
				const Ring& R = rings[k];
				const int NX = R.nx(), NZ = R.nz();
				horizons[k].assign((size_t)NX * NZ, { ~0u, ~0u });
				ParallelFor(NZ, [&](int j) {
					for (int i = 0; i < NX; i++) {
						const size_t gi = (size_t)j * NX + i;
						if (!R.used[gi])
							continue;
						const float px = R.xs[i], pz = R.zs[j];
						// (a little over the point: the bilinear surface between grid points dips under it)
						const float h0 = std::max(R.hgt[gi], R.lvl[gi]) + 0.5f + 0.1f * R.s;
						uint32_t words[2] = { 0, 0 };
						for (int m = 0; m < 8; m++) {
							const float dx = std::cos(m * 0.78539816f), dz = std::sin(m * 0.78539816f);
							float best = 0.0f;
							for (float dist = 1.5f * R.s; dist < 2500.0f; dist = dist * 1.28f + 0.5f * R.s) {
								const float rise = (surface(px + dx * dist, pz + dz * dist) - h0) / (5.0f * dist);
								best = std::max(best, rise);
							}
							const uint32_t b = (uint32_t)std::clamp((int)std::lround(std::atan(best) / 1.5707963f * 254.0f), 0, 254);
							words[m >> 2] |= b << ((m & 3) * 8);
						}
						horizons[k][gi] = { words[0], words[1] };
					}
				});
			}
			// and the copy's own vertices (the map's among them): the far land's shadows fall on
			// them too (its mountains' long shadows at a low sun had stopped at the near land's
			// edge, a line, the play test of 2026-11-11); from 8 tiles out
			far->nearHorizon[0].assign((size_t)EW * EH, 0);
			far->nearHorizon[1].assign((size_t)EW * EH, 0);
			// (at every other vertex, the others interpolated: soft anyway, and four times faster)
			ParallelFor((EH + 1) / 2, [&](int Zh) {
				const int Z = 2 * Zh;
				for (int X = 0; X < EW; X += 2) {
					const float px = (float)X, pz = (float)Z;
					const float h0 = H_(X, Z) + 0.5f;
					uint32_t words[2] = { 0, 0 };
					for (int m = 0; m < 8; m++) {
						const float dx = std::cos(m * 0.78539816f), dz = std::sin(m * 0.78539816f);
						float best = 0.0f;
						for (float dist = 8.0f; dist < 2500.0f; dist = dist * 1.25f + 1.0f) {
							const float rise = (surface(px + dx * dist, pz + dz * dist) - h0) / (5.0f * dist);
							best = std::max(best, rise);
						}
						const uint32_t b = (uint32_t)std::clamp((int)std::lround(std::atan(best) / 1.5707963f * 254.0f), 0, 254);
						words[m >> 2] |= b << ((m & 3) * 8);
					}
					far->nearHorizon[0][(size_t)Z * EW + X] = words[0];
					far->nearHorizon[1][(size_t)Z * EW + X] = words[1];
				}
			});
			// the odd ones: the mean of their computed neighbours, byte by byte
			auto meanOf = [](std::initializer_list<uint32_t> ws) {
				uint32_t out = 0;
				for (int b = 0; b < 4; b++) {
					uint32_t sum = 0;
					for (uint32_t w : ws)
						sum += (w >> (8 * b)) & 255;
					out |= ((sum + (uint32_t)ws.size() / 2) / (uint32_t)ws.size()) << (8 * b);
				}
				return out;
			};
			for (int k = 0; k < 2; k++) {
				std::vector<uint32_t>& hz = far->nearHorizon[k];
				auto H2 = [&](int X, int Z) { return hz[(size_t)std::clamp(Z, 0, EH - 1 - ((EH - 1) & 1)) * EW + std::clamp(X, 0, EW - 1 - ((EW - 1) & 1))]; };
				for (int Z = 0; Z < EH; Z += 2)
					for (int X = 1; X < EW; X += 2)
						hz[(size_t)Z * EW + X] = meanOf({ H2(X - 1, Z), H2(X + 1, Z) });
				for (int Z = 1; Z < EH; Z += 2)
					for (int X = 0; X < EW; X++)
						hz[(size_t)Z * EW + X] = (X & 1) ? meanOf({ H2(X - 1, Z - 1), H2(X + 1, Z - 1), H2(X - 1, Z + 1), H2(X + 1, Z + 1) })
							: meanOf({ H2(X, Z - 1), H2(X, Z + 1) });
			}
			printf("Extend map: far land shadows (8 horizons per point) worked out in %lld ms\n",
				(long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count());
		}

		// The vertices: normals from the grid's central differences (as the mesh stands), at the
		// rings' edges, where a neighbour is missing, from the land's own height function at the
		// ring's spacing (one-sided differences there had lit the low sun's land in lines), going
		// flat where the last ring settles to its level; colours by the zones.
		// Then the cells by blocks: the land, and over every cell with water at a corner the
		// water's flat surface at its highest level there (PS_FarSea; the land rises through it).
		auto pk = [](float f) { return (uint32_t)std::clamp((int)std::lround((f * 0.5f + 0.5f) * 1023.0f), 0, 1023); };
		const uint32_t upNormal = pk(0.0f) | (pk(1.0f) << 10) | (pk(0.0f) << 20) | (3u << 30);
		double outerSum[3] = {}, outerN = 0;
		for (int k = 0; k < farRings; k++) {
			const Ring& R = rings[k];
			const int NX = R.nx(), NZ = R.nz();
			const float s = R.s, d = 0.5f * s;
			// each water point's distance to the land (tiles; the sea's ice reaches out from the
			// coasts, SeaIceReach): a chamfer over the ring's grid
			std::vector<float> coast((size_t)NX * NZ, 0.0f);
			{
				for (size_t gi = 0; gi < coast.size(); gi++)
					coast[gi] = R.water[gi] || !R.used[gi] ? 1e9f : 0.0f;
				const float a = s, b = 1.41421356f * s;
				for (int j = 0; j < NZ; j++)
					for (int i = 0; i < NX; i++) {
						float& c = coast[(size_t)j * NX + i];
						if (i > 0) c = std::min(c, coast[(size_t)j * NX + i - 1] + a);
						if (j > 0) {
							c = std::min(c, coast[(size_t)(j - 1) * NX + i] + a);
							if (i > 0) c = std::min(c, coast[(size_t)(j - 1) * NX + i - 1] + b);
							if (i + 1 < NX) c = std::min(c, coast[(size_t)(j - 1) * NX + i + 1] + b);
						}
					}
				for (int j = NZ - 1; j >= 0; j--)
					for (int i = NX - 1; i >= 0; i--) {
						float& c = coast[(size_t)j * NX + i];
						if (i + 1 < NX) c = std::min(c, coast[(size_t)j * NX + i + 1] + a);
						if (j + 1 < NZ) {
							c = std::min(c, coast[(size_t)(j + 1) * NX + i] + a);
							if (i + 1 < NX) c = std::min(c, coast[(size_t)(j + 1) * NX + i + 1] + b);
							if (i > 0) c = std::min(c, coast[(size_t)(j + 1) * NX + i - 1] + b);
						}
					}
			}
			// fresh water (a river's, a lake's) where its level is over the sea's; the sea at it
			// (the two meet over a cell, without a line)
			auto waterWord = [&](size_t g, float level, bool cellFresh) {
				const bool fresh = seaLevel < -1e29f || cellFresh || level > seaLevel + 0.05f;
				const uint32_t cq = (uint32_t)std::clamp((int)std::lround(std::min(coast[g], 16000.0f) * 4.0f), 0, 65535);
				return (fresh ? 255u : 0u) | (cq << 16);
			};
			std::vector<std::array<float, 3>> grad((size_t)NX * NZ); // gx, gz, rise
			ParallelFor(NZ, [&](int j) {
				for (int i = 0; i < NX; i++) {
					const size_t gi = (size_t)j * NX + i;
					if (!R.used[gi])
						continue;
					const float px = R.xs[i], pz = R.zs[j];
					auto usedAt = [&](int ii, int jj) { return ii >= 0 && jj >= 0 && ii < NX && jj < NZ && R.used[(size_t)jj * NX + ii]; };
					float gx, gz;
					if (usedAt(i - 1, j) && usedAt(i + 1, j) && usedAt(i, j - 1) && usedAt(i, j + 1)) {
						gx = (R.hgt[gi + 1] - R.hgt[gi - 1]) / (5.0f * (R.xs[i + 1] - R.xs[i - 1]));
						gz = (R.hgt[gi + NX] - R.hgt[gi - NX]) / (5.0f * (R.zs[j + 1] - R.zs[j - 1]));
					}
					else {
						gx = (landHeight(R, px + d, pz) - landHeight(R, px - d, pz)) / (10.0f * d);
						gz = (landHeight(R, px, pz + d) - landHeight(R, px, pz - d)) / (10.0f * d);
					}
					const float keep = 1.0f - R.flat[gi];
					grad[gi] = { gx * keep, gz * keep, std::sqrt(gx * gx + gz * gz) * keep };
				}
			});
			std::vector<uint32_t> index((size_t)NX * NZ, ~0u);
			// (the vertices worked out in parallel, then numbered in order: alone this had taken
			// 7 s at Ultra)
			std::vector<FarVertex> made((size_t)NX * NZ);
			std::vector<std::array<double, 4>> rowOuter(NZ, { 0.0, 0.0, 0.0, 0.0 });
			ParallelFor(NZ, [&](int j) {
				for (int i = 0; i < NX; i++) {
					const size_t gi = (size_t)j * NX + i;
					if (!R.used[gi])
						continue;
					const float gx = grad[gi][0], gz = grad[gi][1], rise = grad[gi][2];
					Vector3 nrm(-gx, 1.0f, -gz);
					nrm = nrm.normal();
					const float px = R.xs[i], pz = R.zs[j], v = R.hgt[gi];
					std::array<float, 3> c = cGrass;
					// the map's other grounds in their patches, the forests in theirs (as the near ring's)
					for (size_t q = 1; q < landMats.size() && q < 6; q++) {
						const float p = Fbm(seed, px, pz, 22.0f + 6.0f * q, 4, 34 + (int)q * 7);
						if (p > 0.22f + 0.05f * q) {
							c = mix3(c, colourOf(landMats[q]), std::clamp((p - 0.22f - 0.05f * q) * 8.0f, 0.0f, 1.0f));
							break;
						}
					}
					const float fp = Fbm(seed, px, pz, 38.0f, 4, 140);
					// (the forest's share here, as the grounds over it leave it: the far land's trees, in
					// the colour's alpha; a dry map's fewer, as the near ring's)
					float wood = std::clamp((fp - 0.14f - 0.5f * dry) * 8.0f, 0.0f, 1.0f) * (rise < 0.45f ? 1.0f : 0.0f);
					c = mix3(c, cForest, wood);
					// and the open land's copses, as the near ring grows them on its meadows (in its
					// groves' noise, up to 60% as dense as a wood; a lone tree here and there between)
					const float groves = Fbm(seed, px, pz, 16.0f, 3, 120);
					wood = std::max(wood, (groves > 0.3f ? 0.6f * std::clamp((groves - 0.3f) * 8.0f, 0.0f, 1.0f) : 0.015f) * (rise < 0.45f ? 1.0f : 0.0f) * (1.0f - 0.85f * dry));
					// (a dry map's sand, as the near ring's: no trees on it)
					if (dry > 0.0f && !R.water[gi]) {
						const float arid = aridAt(px, pz);
						c = mix3(c, cSand, arid);
						wood *= 1.0f - arid;
					}
					const float jitter = Fbm(seed, px, pz, 9.0f, 3, 33);
					// sand along the water (the sea's and the rivers' shores): only where this point or
					// a neighbour is under water (low land anywhere near the sea's level had turned
					// beige far from any water, the play test of 2026-11-10)
					const float wl = R.lvl[gi] > -1e29f ? R.lvl[gi] : seaLevel;
					bool shore = R.water[gi];
					for (const auto& [di, dj] : { std::pair{ 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } }) {
						const int ii = i + di, jj = j + dj;
						if (ii >= 0 && jj >= 0 && ii < NX && jj < NZ && R.water[(size_t)jj * NX + ii])
							shore = true;
					}
					if (wl > -1e29f && shore) {
						const float sand = std::clamp(1.0f - (v - wl) / 2.0f, 0.0f, 1.0f) * std::clamp(1.0f - (rise - 0.3f) / 0.2f, 0.0f, 1.0f);
						c = mix3(c, cSand, sand);
						wood *= 1.0f - sand;
					}
					if (R.water[gi])
						wood = 0;
					// (the land's rock: by its height and slope, or the near ring's share for its kind)
					const float mb = std::clamp(R.mtn[gi] * 10.0f, 0.0f, 10.0f);
					const int m0 = std::min((int)mb, 9);
					const float share = rockShare[m0] + (rockShare[m0 + 1] - rockShare[m0]) * (mb - m0);
					const float rock = std::max(rockAt(v, rise, jitter), share) * (1.0f - R.flat[gi]);
					c = mix3(c, cRock, rock);
					wood *= 1.0f - rock;
					if (snowLine < 1e29f) {
						const float ox = std::max({ n - px, px - (n + w), 0.0f }), oz = std::max({ n - pz, pz - (n + h), 0.0f });
						const float dOut = std::sqrt(ox * ox + oz * oz);
						// (the massifs' snow only on their tops)
						const float snow = snowAt(v, rise, jitter, wildAt(dOut) * 0.45f * wildRelief + std::clamp((dOut - 250.0f) / 350.0f, 0.0f, 1.0f) * 0.55f * massifHeight);
						c = mix3(c, cSnow, snow);
						wood *= 1.0f - snow;
					}
					// near the near ring, the colours of its own edge (its materials along the nearest
					// stretch of its border), going over to the far rings' own over 30 tiles: the two
					// meet in the same colours
					if (k == 0 && M > 0) {
						const float dout = std::max({ -px, px - (float)W, -pz, pz - (float)H, 0.0f });
						const float t = 1.0f - std::clamp(dout / 30.0f, 0.0f, 1.0f);
						if (t > 0) {
							const int ex = std::clamp((int)std::lround(px), 0, W), ez = std::clamp((int)std::lround(pz), 0, H);
							std::array<float, 3> edge = { 0, 0, 0 };
							int cnt = 0;
							for (int dz = -3; dz <= 3; dz++)
								for (int dx = -3; dx <= 3; dx++) {
									const int X2 = std::clamp(ex + dx, 0, W), Z2 = std::clamp(ez + dz, 0, H);
									if (!(X2 <= 1 || Z2 <= 1 || X2 >= W - 1 || Z2 >= H - 1))
										continue;
									const std::array<float, 3> mc = colourOf(mat[(size_t)Z2 * EW + X2]);
									for (int q = 0; q < 3; q++)
										edge[q] += mc[q];
									cnt++;
								}
							if (cnt > 0) {
								for (int q = 0; q < 3; q++)
									edge[q] /= cnt;
								c = mix3(c, edge, t * t * (3 - 2 * t));
								wood *= 1.0f - t * t * (3 - 2 * t);
							}
						}
					}
					const float shade = 1.0f + 0.08f * Fbm(seed, px, pz, 5.0f, 2, 141) * (k == 0 ? 0.5f : 1.0f);
					// (test runs: "WKB_FAR_RINGTINT": each ring in a colour of its own)
					if (ringTint) {
						static const float RT[4][3] = { { 230, 60, 60 }, { 60, 200, 60 }, { 70, 90, 230 }, { 230, 210, 60 } };
						for (int q = 0; q < 3; q++)
							c[q] = RT[k & 3][q];
					}
					if (k == farRings - 1 && !R.water[gi]) {
						for (int q = 0; q < 3; q++)
							rowOuter[j][q] += c[q];
						rowOuter[j][3] += 1;
					}
					FarVertex fv;
					if (shadows) {
						fv.horizon[0] = horizons[k][gi][0];
						fv.horizon[1] = horizons[k][gi][1];
					}
					fv.x = (px - e.edge) * 5.0f;
					fv.z = (pz - e.edge) * 5.0f;
					fv.y = v;
					fv.normal = pk(nrm.x) | (pk(nrm.y) << 10) | (pk(nrm.z) << 20) | (3u << 30);
					auto b8 = [&](float f) { return (uint32_t)std::clamp((int)std::lround(f * shade), 0, 255); };
					// (alpha: 128 + the forest's share in 127ths; under 128 water)
					fv.colour = b8(c[0]) | (b8(c[1]) << 8) | (b8(c[2]) << 16) | ((128u + (uint32_t)std::lround(std::clamp(wood, 0.0f, 1.0f) * 127.0f)) << 24);
					made[gi] = fv;
				}
			});
			for (int j = 0; j < NZ; j++) {
				for (int q = 0; q < 3; q++)
					outerSum[q] += rowOuter[j][q];
				outerN += rowOuter[j][3];
			}
			far->vertices.reserve(far->vertices.size() + made.size());
			for (size_t gi = 0; gi < made.size(); gi++)
				if (R.used[gi]) {
					index[gi] = (uint32_t)far->vertices.size();
					far->vertices.push_back(made[gi]);
				}
			constexpr int BLOCK = 16;
			for (int bj = 0; bj + 1 < NZ; bj += BLOCK)
				for (int bi = 0; bi + 1 < NX; bi += BLOCK) {
					FarBlock blk;
					blk.first = (uint32_t)far->indices.size();
					float lo[3] = { 1e30f, 1e30f, 1e30f }, hi[3] = { -1e30f, -1e30f, -1e30f };
					auto grow = [&](const FarVertex& fv) {
						const float p[3] = { fv.x, fv.y, fv.z };
						for (int a = 0; a < 3; a++) {
							lo[a] = std::min(lo[a], p[a]);
							hi[a] = std::max(hi[a], p[a]);
						}
					};
					for (int j = bj; j < std::min(bj + BLOCK, NZ - 1); j++)
						for (int i = bi; i < std::min(bi + BLOCK, NX - 1); i++) {
							const size_t g0 = (size_t)j * NX + i, g1 = g0 + 1, g3 = g0 + NX, g2 = g3 + 1;
							const uint32_t c0 = index[g0], c1 = index[g1], c3 = index[g3], c2 = index[g2];
							const float cx = 0.5f * (R.xs[i] + R.xs[i + 1]), cz = 0.5f * (R.zs[j] + R.zs[j + 1]);
							if ((cx > R.ix0 && cx < R.ix1 && cz > R.iz0 && cz < R.iz1) || c0 == ~0u || c1 == ~0u || c2 == ~0u || c3 == ~0u)
								continue;
							for (uint32_t c : { c0, c3, c1, c1, c3, c2 })
								far->indices.push_back(c);
							for (uint32_t c : { c0, c1, c2, c3 })
								grow(far->vertices[c]);
							// the water's surface over the cell
							float wl = -1e30f;
							for (size_t g : { g0, g1, g2, g3 })
								if (R.water[g])
									wl = std::max(wl, R.lvl[g]);
							if (wl < -1e29f || noFarWater)
								continue;
							const uint32_t w0 = (uint32_t)far->vertices.size();
							// (each corner at its own level where it has one: a river's water slopes down
							// with it instead of stepping; but never more than 1 over the cell's lowest:
							// where a river met lower water, a cell between the two had tilted into a
							// jagged wall, holes and sinkholes in the rivers, the play test of 2026-11-11)
							float low = 1e30f;
							for (size_t g : { g0, g1, g2, g3 })
								if (R.water[g])
									low = std::min(low, R.lvl[g]);
							bool cellFresh = false; // (a land corner takes its water's kind)
							for (size_t g : { g0, g1, g2, g3 })
								cellFresh = cellFresh || (R.water[g] && R.fresh[g]);
							for (size_t g : { g0, g1, g2, g3 }) {
								FarVertex fv = far->vertices[index[g]];
								// (and never under the cell's lowest water: a dry corner in a river's corridor
								// has the river's level, which could lie far below another water at the
								// cell's other corners, a lake's or a higher stretch's; the cell had stood
								// up as a steep sheet of water on the mountainside, white with the sky's
								// mirror, a waterfall out of thin air, the play test of 2026-11-28)
								fv.y = std::clamp(R.lvl[g] > -1e29f ? R.lvl[g] : wl, low, low + 1.0f);
								fv.normal = upNormal;
								fv.colour = 0; // alpha 0: water (PS_FarSea)
								fv.water = waterWord(g, R.lvl[g] > -1e29f ? R.lvl[g] : wl, cellFresh);
								far->vertices.push_back(fv);
								grow(fv);
							}
							for (uint32_t c : { 0u, 3u, 1u, 1u, 3u, 2u })
								far->indices.push_back(w0 + c);
						}
					blk.count = (uint32_t)far->indices.size() - blk.first;
					if (blk.count == 0)
						continue;
					for (int a = 0; a < 3; a++) {
						blk.lo[a] = lo[a];
						blk.hi[a] = hi[a];
					}
					far->blocks.push_back(blk);
				}
		}
		far->reach = 5.0f * B0 * (float)((1 << farRings) - 1);
		// the land beyond: the last ring's mean colour (0-1, as PS_Far takes the vertex colours)
		for (int q = 0; q < 3; q++)
			far->outerColour[q] = std::clamp((outerN > 0 ? (float)(outerSum[q] / outerN) : cGrass[q]) / 255.0f, 0.0f, 1.0f);
		printf("Extend map: beyond the last ring %s at %.1f\n", far->outerSea ? "the sea" : "land", far->outerLevel);
		lap("far vertices");
		// (test runs: "WKB_FAR_VERTS=<file>": the far vertices' positions, x y z floats, then the
		// triangles' indices)
		if (const char* dump = getenv("WKB_FAR_VERTS"))
			if (FILE* f = fopen(dump, "wb")) {
				const uint32_t counts[2] = { (uint32_t)far->vertices.size(), (uint32_t)far->indices.size() };
				fwrite(counts, sizeof(uint32_t), 2, f);
				for (const FarVertex& v : far->vertices)
					fwrite(&v.x, sizeof(float), 3, f);
				fwrite(far->indices.data(), sizeof(uint32_t), far->indices.size(), f);
				fclose(f);
			}
		printf("Extend map: %d far rings to %.0f units beyond the near ring: %zu vertices, %zu triangles, %zu blocks\n",
			farRings, far->reach, far->vertices.size(), far->indices.size() / 3, far->blocks.size());
		if (FarLandCache::Enabled()) {
			const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - farStart).count();
			FarLandCache::Store(farKey, *far, height, ms);
			printf("Extend map: far land not in the cache (%016llx): made in %.0f ms and kept\n", (unsigned long long)farKey.a, ms);
		}
	}

	const size_t NV = (size_t)EW * EH;
	e.vertices.resize(NV);
	e.heightFraction.assign(NV, 0);
	// The copy's heights in steps of its own scale: the map's where they fit, else as coarse as
	// its highest point needs (255 whole steps, a 256th of a step finer). At the map's scale they
	// had been cut off at 255 of its steps: on a map whose land rises high beyond its edge (3
	// Player Fallen City, 318.75 units at 1.25 a step) the copy's mountains stood flat-topped at
	// that height, the far rings beyond (their heights unbounded) showing over them as slivers
	// (half mountains, the user's play test 10 of 17.9, 2026-12-04, item 1)
	{
		const float top = *std::max_element(height.begin(), height.end());
		e.scale = std::max(map.scale, top / 254.0f);
		if (e.scale > map.scale)
			printf("Extend map: the copy's heights to %.1f, in steps of %.3f (the map's %.3f)\n", top, e.scale, map.scale);
	}
	for (size_t i = 0; i < NV; i++)
		SetSteps(e, i, height[i]);
	SyncExtendedHeights(map, e); // the middle exactly as the map's
	printf("Extend map: the map's small relief %.2f / %.2f / %.2f (1, 3, 8 tiles)\n", sigma1, sigma3, sigma8);
	printf("Extend map: %d x %d tiles (+%d on each side), seed %016llx; %d materials, %zu transition pairs, %zu river exits, %d lakes, %d ponds, %zu trees, %d tiles without a fitting transition\n",
		W, H, n, (unsigned long long)seed, M, mats.fits.size(), exits.size(), lakes, ponds, trees ? trees->size() : (size_t)0, unmatched);
	return ext;
}

void SyncExtendedVertex(const Terrain& map, Terrain& ext, size_t s, size_t d)
{
	// (the same steps where the copy has the map's scale; else the height in the copy's own)
	if (ext.scale == map.scale) {
		ext.vertices[d] = map.vertices[s];
		ext.heightFraction[d] = map.heightFraction.empty() ? 0 : map.heightFraction[s];
	}
	else
		SetSteps(ext, d, map.heightSteps((int)s) * map.scale);
}

void SyncExtendedHeights(const Terrain& map, Terrain& ext)
{
	const int n = ext.extendedTiles, W = ext.width;
	for (int z = 0; z <= map.height; z++)
		for (int x = 0; x <= map.width; x++)
			SyncExtendedVertex(map, ext, (size_t)z * (map.width + 1) + x, (size_t)(z + n) * (W + 1) + (x + n));
}

void SyncExtendedTiles(const Terrain& map, Terrain& ext)
{
	const int n = ext.extendedTiles;
	for (int z = 0; z < map.height; z++)
		for (int x = 0; x < map.width; x++) {
			const Terrain::Tile* s = map.getTile(x, z);
			Terrain::Tile& t = ext.tiles[(size_t)(z + n) * ext.width + (x + n)];
			t.texture = s->texture;
			t.rot = s->rot;
			t.xflip = s->xflip;
			t.zflip = s->zflip;
		}
}

void SyncExtendedWater(const Terrain& map, Terrain& ext)
{
	// the map's own tiles' water; the extension's (its seas and rivers) stays as it was made
	const int n = ext.extendedTiles;
	ext.lakes.clear();
	for (Vector3 lake : map.lakes) {
		lake.x += 5.0f * n;
		lake.z += 5.0f * n;
		ext.lakes.push_back(lake);
	}
	ext.waterDesign = ShiftedDesign(map.waterDesign, ext.width, ext.height, n);
	ext.waterFrozen = map.waterFrozen;
	for (int z = 0; z < map.height; z++)
		for (int x = 0; x < map.width; x++) {
			const Terrain::Tile* s = map.getTile(x, z);
			Terrain::Tile& t = ext.tiles[(size_t)(z + n) * ext.width + (x + n)];
			t.fullOfWater = s->fullOfWater;
			t.slopedWater = s->slopedWater;
			t.waterLevel = s->waterLevel;
		}
	CopySlopedSurface(map, ext, n);
}

std::vector<uint32_t> FarDetailPictures(const Terrain& map, int size)
{
	const TerrainTextureDatabase& db = map.textures();
	std::map<std::string, Bitmap> atlases;
	// a picture boxed down to size x size (false: its atlas is missing)
	auto picture = [&](const TerrainTexture* t, uint32_t* out) {
		auto it = atlases.find(t->file);
		if (it == atlases.end()) {
			const std::string path = "Maps\\Map_Textures\\" + t->file;
			it = atlases.emplace(t->file, FileExists(path.c_str()) ? Bitmap::loadBitmap(path.c_str()).convertToR8G8B8A8() : Bitmap()).first;
		}
		const Bitmap& a = it->second;
		if (a.width <= 0 || a.height <= 0)
			return false;
		const float sx = a.width / 256.0f, sy = a.height / 256.0f;
		for (int y = 0; y < size; y++)
			for (int x = 0; x < size; x++) {
				const int x0 = (int)((t->startx + (float)x / size * t->width) * sx), x1 = std::max(x0 + 1, (int)((t->startx + (float)(x + 1) / size * t->width) * sx));
				const int y0 = (int)((t->starty + (float)y / size * t->height) * sy), y1 = std::max(y0 + 1, (int)((t->starty + (float)(y + 1) / size * t->height) * sy));
				uint32_t r = 0, g = 0, b = 0, n = 0;
				for (int py = std::max(y0, 0); py < std::min(y1, a.height); py++)
					for (int px = std::max(x0, 0); px < std::min(x1, a.width); px++) {
						const uint8_t* p = &a.pixels[((size_t)py * a.width + px) * 4];
						r += p[0]; g += p[1]; b += p[2]; n++;
					}
				n = std::max(n, 1u);
				out[(size_t)y * size + x] = (r / n) | ((g / n) << 8) | ((b / n) << 16) | (255u << 24);
			}
		return true;
	};
	// the materials' use on the map (a transition's tile counts for both of its materials)
	std::map<const TerrainTextureGroup*, double> used;
	for (int z = 0; z < map.height; z++)
		for (int x = 0; x < map.width; x++) {
			const Terrain::Tile* t = map.getTile(x, z);
			if (!t || !t->texture || !t->texture->grp)
				continue;
			const std::string& name = t->texture->grp->name;
			const size_t dash = name.find('-');
			if (dash == std::string::npos) {
				used[t->texture->grp] += 1;
				continue;
			}
			for (const std::string& part : { name.substr(0, dash), name.substr(dash + 1, name.find('-', dash + 1) - dash - 1) }) {
				auto g = db.groups.find(part);
				if (g != db.groups.end())
					used[g->second.get()] += 0.5;
			}
		}
	// the materials by their use, most first (unused ones last: a kind the map lacks still gets
	// its database's picture); each kind's first one with a picture: a white rock is snow
	static const Kind FAMILIES[5] = { K_GRASS, K_FOREST, K_SAND, K_ROCK, K_SNOW };
	std::vector<std::pair<double, const TerrainTextureGroup*>> order;
	for (const auto& [name, grp] : db.groups)
		if (name.find('-') == std::string::npos && !grp->textures.empty()) {
			const auto u = used.find(grp.get());
			order.push_back({ u != used.end() ? u->second : 0.0, grp.get() });
		}
	std::stable_sort(order.begin(), order.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
	const TerrainTextureGroup* best[5] = {};
	std::vector<uint32_t> pics[5];
	std::vector<uint32_t> px((size_t)size * size);
	for (const auto& [use, grp] : order) {
		Kind kd = KindOf(grp->name);
		const bool rock = kd == K_ROCK;
		int f = (int)(std::find(FAMILIES, FAMILIES + 5, kd) - FAMILIES);
		if (f >= 5 || (best[f] && !(rock && !best[4])))
			continue;
		if (!picture(grp->textures.begin()->second.get(), px.data()))
			continue;
		if (rock) {
			double r = 0, g = 0, b = 0;
			for (uint32_t p : px) { r += p & 255; g += (p >> 8) & 255; b += (p >> 16) & 255; }
			r /= px.size(); g /= px.size(); b /= px.size();
			if (0.299 * r + 0.587 * g + 0.114 * b >= 165 && std::max({ r, g, b }) - std::min({ r, g, b }) <= 40)
				f = 4;
		}
		if (best[f])
			continue;
		best[f] = grp;
		pics[f] = px;
	}
	std::vector<uint32_t> out((size_t)5 * size * size, 0xff808080u);
	for (int f = 0; f < 5; f++) {
		if (best[f])
			std::copy(pics[f].begin(), pics[f].end(), out.begin() + (size_t)f * size * size);
		printf("Extend map: far land picture %d: %s\n", f, best[f] ? best[f]->name.c_str() : "(none)");
	}
	return out;
}
