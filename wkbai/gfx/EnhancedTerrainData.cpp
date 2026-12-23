// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "EnhancedTerrainData.h"
#include "../util/LoadingProgress.h"
#include "../terrain.h"
#include "TextureCache.h"
#include "bitmap.h"
#include "../settings.h"
#include "../file.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <array>
#include <map>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <string>
#include <utility>
#include <chrono>

static constexpr uint32_t Vec3ToR10G10B10A2(const Vector3& vec) {
	uint32_t res = (uint32_t)(vec.x * 1023.0f);
	res |= (uint32_t)(vec.y * 1023.0f) << 10;
	res |= (uint32_t)(vec.z * 1023.0f) << 20;
	return res;
}
static constexpr uint32_t NormalToR10G10B10A2(const Vector3& vec) {
	return Vec3ToR10G10B10A2((vec + Vector3(1, 1, 1)) * 0.5f);
}

// The up component of a bump map texel's normal before normalizing, against height differences
// / 510: fitted so the terrain is as dark as the original's on 4 Peaks (docs/engine/
// original-comparison.md in the RE repository); Rock1's normals then average 0.80 up
static constexpr float BUMP_NORMAL_UP = 0.05f;

// (MapDataCache.h: any rebuild of this file counts as a change of the maps it works out)
const char* EnhancedTerrainDataBuildTime() { return __DATE__ " " __TIME__; }

std::string TerrainOverrideMap(TextureCache* texcache, const std::string& atlasFile, const char* suffix)
{
	const size_t ext = atlasFile.rfind('.');
	const std::string base = ext != std::string::npos ? atlasFile.substr(0, ext) : atlasFile;
	for (const char* e : { ".png", ".tga", ".dds", ".ktx2" }) {
		const std::string name = base + suffix + e;
		if (FileExists((texcache->directory + name).c_str()))
			return name;
	}
	return {};
}

void LoadEnhancedTerrainTextures(Terrain* terrain, TextureCache* texcache, std::map<TerrainTexture*, EnhancedTerrainTexture>& textures)
{
	// Load terrain color textures
	LoadingDetail("tile textures");
	// (how long each kind took, printed at the end)
	using Clock = std::chrono::steady_clock;
	double msMaps[5] = {}; // pictures, material maps, height maps, normal maps, bump maps made into normals
	int counts[5] = {};
	auto since = [](Clock::time_point t) { return std::chrono::duration<double, std::milli>(Clock::now() - t).count(); };
	// the override pack's maps of each atlas file, looked for once (the map's tile textures share
	// their files: every one had looked for the same files again, 3.7 of Tribes Unite's 10 s)
	std::map<std::pair<std::string, const char*>, std::string> overrides;
	auto overrideMap = [&](const std::string& file, const char* suffix) -> const std::string& {
		auto it = overrides.find({ file, suffix });
		if (it == overrides.end())
			it = overrides.emplace(std::make_pair(file, suffix), TerrainOverrideMap(texcache, file, suffix)).first;
		return it->second;
	};
	size_t groupsDone = 0;
	for (const auto &grp : terrain->textures().groups) {
		LoadingCount(groupsDone++, terrain->textures().groups.size());
		printf("%s\n", grp.first.c_str());
		for (const auto &tex : grp.second->textures) {
			EnhancedTerrainTexture ld;
			Clock::time_point t0 = Clock::now();
			ld.diffuseMap = texcache->getTexture(tex.second->file.c_str());
			msMaps[0] += since(t0); counts[0]++;
			// the override pack's material maps (docs/engine/terrain-pbr.md in the RE repository)
			t0 = Clock::now();
			if (const std::string& f = overrideMap(tex.second->file, "_orm"); !f.empty()) {
				ld.ormMap = texcache->getTexture(f.c_str());
				counts[1]++;
			}
			msMaps[1] += since(t0);
			t0 = Clock::now();
			if (const std::string& f = overrideMap(tex.second->file, "_height"); !f.empty()) {
				ld.heightMap = texcache->getTexture(f.c_str());
				counts[2]++;
			}
			msMaps[2] += since(t0);
			t0 = Clock::now();
			if (const std::string& f = overrideMap(tex.second->file, "_normal"); !f.empty()) {
				ld.normalMap = texcache->getTexture(f.c_str());
				ld.nativeNormal = true;
				msMaps[3] += since(t0); counts[3]++;
				textures[tex.second.get()] = ld;
				continue;
			}

			std::string nrm;
			size_t ext = tex.second->file.rfind('.');
			if (ext != nrm.npos)
				nrm = tex.second->file.substr(0, ext);
			else
				nrm = tex.second->file;
			if (g_settings.value<int>("gameVersion", 0) < 2) {
				nrm.append("_NormalMap.pcx");
				ld.normalMap = texcache->getTexture(nrm.c_str());
			}
			else {
				nrm.append("_BumpMap.pcx");
				ld.normalMap = texcache->getTextureIfCached(nrm.c_str());
				counts[4]++;
				if (!ld.normalMap) {
					Bitmap bmp = Bitmap::loadBitmap((texcache->directory + nrm).c_str());
					// a bump map as a grey PNG (the generated transitions', TransitionGen.h): its
					// first channel, a byte a texel as the PCX's
					if (bmp.format != BMFORMAT_P8) {
						const Bitmap rgba = bmp.convertToR8G8B8A8();
						bmp.format = BMFORMAT_P8;
						bmp.pixels.resize((size_t)bmp.width * bmp.height);
						for (size_t i = 0; i < (size_t)bmp.width * bmp.height; i++)
							bmp.pixels[i] = rgba.pixels[i * 4];
					}
					Bitmap nmap; nmap.width = bmp.width; nmap.height = bmp.height; nmap.format = BMFORMAT_R8G8B8A8;
					nmap.pixels.resize(nmap.width * nmap.height * 4);
					uint8_t* bmpix = (uint8_t*)bmp.pixels.data();
					uint8_t* nmpix = (uint8_t*)nmap.pixels.data();
					int pitch = nmap.width;
					for (int tz = 0; tz < 4; tz++) {
						for (int tx = 0; tx < 4; tx++) {
							int sx = 64 * tx, sz = 64 * tz;
							for (int cz = 0; cz < 64; cz++) {
								for (int cx = 0; cx < 64; cx++) {
									int ax = (cx + 1) & 63, az = (cz + 1) & 63;
									int bx = (cx - 1) & 63, bz = (cz - 1) & 63;

									int cheight = bmpix[(sz + cz) * pitch + sx + cx];

									int dx1 = 0, dx2 = 0, dz1 = 0, dz2 = 0;
									if(ax != 0)
										dx1 = (int)bmpix[(sz + cz) * pitch + sx + ax] - cheight;
									if(bx != 63)
										dx2 = (int)bmpix[(sz + cz) * pitch + sx + bx] - cheight;
									if(az != 0)
										dz1 = (int)bmpix[(sz + az) * pitch + sx + cx] - cheight;
									if(bz != 63)
										dz2 = (int)bmpix[(sz + bz) * pitch + sx + cx] - cheight;

									float fx = (-dx1+dx2) / 510.0f, fz = (-dz1+dz2) / 510.0f;
									//fx *= 3.0f; fz *= 3.0f;
									//float fy = 1.0f - fx * fx - fz * fz;
									float fy = BUMP_NORMAL_UP;
									float norm = std::sqrt(fx * fx + fy * fy + fz * fz);
									fx /= norm; fy /= norm; fz /= norm;

									int dx = (int)(fx * 255.0f);
									int dy = (int)(fy * 255.0f);
									int dz = (int)(fz * 255.0f);

									uint8_t* out = nmpix + ((sz + cz) * pitch + sx + cx) * 4;
									out[0] = (uint8_t)((dx + 255) / 2);
									out[1] = (uint8_t)((dy + 255) / 2);
									out[2] = (uint8_t)((dz + 255) / 2);
									out[3] = 255;
								}
							}
						}
					}
					ld.normalMap = texcache->createTexture(nrm.c_str(), 0, nmap);
					// (kept for a restart of the map: made again when the bump map changed)
					const std::string from = Bitmap::replacementFile(texcache->directory + nrm);
					texcache->derivedFrom[nrm] = { from, FileModificationTime(from.c_str()) };
				}
				msMaps[4] += since(t0);
			}
			textures[tex.second.get()] = ld;
		}
	}
	printf("Tile textures: pictures %.0f ms (%d), material maps %.0f ms (%d), height maps %.0f ms (%d), normal maps %.0f ms (%d), bump maps %.0f ms (%d)\n",
		msMaps[0], counts[0], msMaps[1], counts[1], msMaps[2], counts[2], msMaps[3], counts[3], msMaps[4], counts[4]);
}

// The atlas UVs (0..1 over the 256-texel atlas) at a tile's corners (x, z), (x + 1, z),
// (x + 1, z + 1), (x, z + 1): its texture's rectangle, flipped and turned as the tile says
static std::array<std::pair<float, float>, 4> TileCornerUVs(const TerrainTile* tile)
{
	const TerrainTexture* trntex = tile->texture;
	float sx = trntex->startx / 256.0f;
	float sy = trntex->starty / 256.0f;
	float tw = trntex->width / 256.0f;
	float th = trntex->height / 256.0f;
	std::array<std::pair<float, float>, 4> uvs{ { {sx, sy}, {sx + tw, sy}, { sx + tw, sy + th }, {sx, sy + th } } };
	bool xflip = (bool)tile->xflip != (bool)(tile->rot & 2);
	bool zflip = (bool)tile->zflip != (bool)(tile->rot & 2);
	bool rot = tile->rot & 1;
	if (!xflip) {
		std::swap(uvs[0], uvs[3]);
		std::swap(uvs[1], uvs[2]);
	}
	if (zflip) {
		std::swap(uvs[0], uvs[1]);
		std::swap(uvs[2], uvs[3]);
	}
	if (rot) {
		auto tmp = uvs[0];
		uvs[0] = uvs[1];
		uvs[1] = uvs[2];
		uvs[2] = uvs[3];
		uvs[3] = tmp;
	}
	return uvs;
}

// tile (x, z)'s four vertices into out (normalAt(x, z): the packed normal of the terrain's vertex)
// (pictureTile: the tile whose picture, turn and flips it takes; the tile's own without)
template <class NormalAt>
static void EnhancedTileVertices(Terrain* terrain, int x, int z, const NormalAt& normalAt, EnhancedTerrainVertex* outvert, const TerrainTile* pictureTile = nullptr)
{
	int lx = x - terrain->edge, lz = z - terrain->edge;
	const Terrain::Tile* tile = terrain->getTile(x, z);

	const std::array<std::pair<float, float>, 4> uvs = TileCornerUVs(pictureTile ? pictureTile : tile);

	constexpr float tilesize = 5.0f;
	Vector3 poses[4];
	poses[0] = Vector3(lx * tilesize, terrain->getVertex(x, z), lz * tilesize);
	poses[1] = Vector3((lx + 1) * tilesize, terrain->getVertex(x + 1, z), lz * tilesize);
	poses[2] = Vector3((lx + 1) * tilesize, terrain->getVertex(x + 1, z + 1), (lz + 1) * tilesize);
	poses[3] = Vector3(lx * tilesize, terrain->getVertex(x, z + 1), (lz + 1) * tilesize);

	float du1 = uvs[3].first - uvs[0].first, dv1 = uvs[3].second - uvs[0].second;
	float du2 = uvs[1].first - uvs[0].first, dv2 = uvs[1].second - uvs[0].second;
	Vector3 edge1 = poses[3] - poses[0];
	Vector3 edge2 = poses[1] - poses[0];
	float idet = 1.0f / (du1 * dv2 - du2 * dv1);
	Vector3 tangent = (edge1 * dv2 - edge2 * dv1) * idet;
	Vector3 bitangent = (edge2 * du1 - edge1 * du2) * idet;
	uint32_t cmprTangent = NormalToR10G10B10A2(tangent.normal());
	uint32_t cmprBitangent = NormalToR10G10B10A2(bitangent.normal());

	// (with Extend map, the band and the land beyond it at the full light: the band darker
	// would be a dark frame between the map and the extension)
	const uint32_t colorBits = (terrain->extendedTiles > 0
		|| (x >= terrain->edge && z >= terrain->edge && x < terrain->width - terrain->edge && z < terrain->height - terrain->edge)) ?
		0xC000'0000 : 0;

	outvert[0].pos = poses[0];
	outvert[0].normal = normalAt(x, z) | colorBits;
	outvert[0].tangent = cmprTangent;
	outvert[0].bitangent = cmprBitangent;
	outvert[0].u = uvs[0].first;
	outvert[0].v = uvs[0].second;
	outvert[1].pos = poses[1];
	outvert[1].normal = normalAt(x + 1, z) | colorBits;
	outvert[1].tangent = cmprTangent;
	outvert[1].bitangent = cmprBitangent;
	outvert[1].u = uvs[1].first;
	outvert[1].v = uvs[1].second;
	outvert[2].pos = poses[2];
	outvert[2].normal = normalAt(x + 1, z + 1) | colorBits;
	outvert[2].tangent = cmprTangent;
	outvert[2].bitangent = cmprBitangent;
	outvert[2].u = uvs[2].first;
	outvert[2].v = uvs[2].second;
	outvert[3].pos = poses[3];
	outvert[3].normal = normalAt(x, z + 1) | colorBits;
	outvert[3].tangent = cmprTangent;
	outvert[3].bitangent = cmprBitangent;
	outvert[3].u = uvs[3].first;
	outvert[3].v = uvs[3].second;
}

std::vector<EnhancedTerrainVertex> BuildEnhancedTerrainVertices(Terrain* terrain, const std::vector<TileDonor>* donors)
{
	// Precompute terrain normals
	std::vector<uint32_t> trnNormals((terrain->width + 1) * (terrain->height + 1));
	size_t ni = 0;
	for (int z = 0; z <= terrain->height; z++) {
		for (int x = 0; x <= terrain->width; x++) {
			trnNormals[ni++] = NormalToR10G10B10A2(terrain->getNormal(x, z));
		}
	}
	auto normalAt = [&](int x, int z) { return trnNormals[z * (terrain->width + 1) + x]; };

	// Terrain vertex buffer
	assert(terrain != nullptr);
	const size_t tiles = (size_t)terrain->width * terrain->height;
	std::vector<EnhancedTerrainVertex> trnVertices((tiles + (donors ? donors->size() : 0)) * 4);
	for (int z = 0; z < terrain->height; z++)
		for (int x = 0; x < terrain->width; x++)
			EnhancedTileVertices(terrain, x, z, normalAt, &trnVertices[((size_t)z * terrain->width + x) * 4]);
	if (donors)
		for (size_t i = 0; i < donors->size(); i++) {
			const TileDonor& d = (*donors)[i];
			EnhancedTileVertices(terrain, d.tile % terrain->width, d.tile / terrain->width, normalAt, &trnVertices[(tiles + i) * 4],
				terrain->getTile(d.donor % terrain->width, d.donor / terrain->width));
		}
	return trnVertices;
}

void BuildEnhancedDonorVertices(Terrain* terrain, const std::vector<TileDonor>& donors, std::vector<EnhancedTerrainVertex>& out)
{
	auto normalAt = [&](int x, int z) { return NormalToR10G10B10A2(terrain->getNormal(x, z)); };
	out.resize(donors.size() * 4);
	for (size_t i = 0; i < donors.size(); i++) {
		const TileDonor& d = donors[i];
		EnhancedTileVertices(terrain, d.tile % terrain->width, d.tile / terrain->width, normalAt, &out[i * 4],
			terrain->getTile(d.donor % terrain->width, d.donor / terrain->width));
	}
}

std::vector<TileDonor> FindTileDonors(const Terrain* terrain)
{
	std::vector<TileDonor> out;
	if (!terrain || !terrain->adaptiveDiagonals)
		return out;
	const int W = terrain->width, H = terrain->height;
	auto rise = [&](int x, int z) {
		const float h[4] = { terrain->getVertex(x, z), terrain->getVertex(x + 1, z), terrain->getVertex(x + 1, z + 1), terrain->getVertex(x, z + 1) };
		return std::max(std::max(h[0], h[1]), std::max(h[2], h[3])) - std::min(std::min(h[0], h[1]), std::min(h[2], h[3]));
	};
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			int apart = -1;
			const int half = terrain->flatHalf(x, z, &apart);
			if (half < 0)
				continue;
			const TerrainTile* tile = terrain->getTile(x, z);
			if (!tile || !tile->texture || tile->fullOfWater)
				continue;
			// the flat half's two sides on the tile's border: the two not touching the corner left
			// out (sides 0-1 south, 1-2 east, 2-3 north, 3-0 west); the level neighbour across one
			// of them with a picture of its own, the flatter first
			static const int SIDE[4][2] = { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } }; // south, east, north, west
			static const int SIDES_WITHOUT[4][2] = { { 1, 2 }, { 2, 3 }, { 3, 0 }, { 0, 1 } };
			int best = -1;
			float bestRise = 5.0f; // a level tile only (one a unit could stand on)
			for (const int sd : SIDES_WITHOUT[apart]) {
				const int nx = x + SIDE[sd][0], nz = z + SIDE[sd][1];
				if (nx < 0 || nz < 0 || nx >= W || nz >= H)
					continue;
				const TerrainTile* n = terrain->getTile(nx, nz);
				if (!n || !n->texture || n->fullOfWater || n->texture == tile->texture)
					continue;
				const float r = rise(nx, nz);
				if (r < bestRise) {
					bestRise = r;
					best = nz * W + nx;
				}
			}
			if (best >= 0)
				out.push_back({ z * W + x, half, best });
		}
	return out;
}

void BuildEnhancedTerrainTiles(Terrain* terrain, int x0, int z0, int x1, int z1, std::vector<EnhancedTerrainVertex>& out)
{
	auto normalAt = [&](int x, int z) { return NormalToR10G10B10A2(terrain->getNormal(x, z)); };
	out.resize((size_t)(x1 - x0 + 1) * (z1 - z0 + 1) * 4);
	size_t i = 0;
	for (int z = z0; z <= z1; z++)
		for (int x = x0; x <= x1; x++, i += 4)
			EnhancedTileVertices(terrain, x, z, normalAt, &out[i]);
}

// the picture's colour at (fx, fz) within the tile (0-1, the corners' UVs bilinearly), over
// 3 x 3 texels: a single one is often a dark speck of the picture
static void GrassTexel(const Bitmap& a, const std::array<std::pair<float, float>, 4>& uvs, float fx, float fz, float& r, float& g, float& b)
{
	const float u = (uvs[0].first + (uvs[1].first - uvs[0].first) * fx) * (1 - fz) + (uvs[3].first + (uvs[2].first - uvs[3].first) * fx) * fz;
	const float v = (uvs[0].second + (uvs[1].second - uvs[0].second) * fx) * (1 - fz) + (uvs[3].second + (uvs[2].second - uvs[3].second) * fx) * fz;
	r = g = b = 0;
	for (int dz = -1; dz <= 1; dz++)
		for (int dx = -1; dx <= 1; dx++) {
			const int px = std::clamp((int)(u * a.width) + dx, 0, a.width - 1), pz = std::clamp((int)(v * a.height) + dz, 0, a.height - 1);
			const uint8_t* t = &a.pixels[(pz * a.width + px) * 4];
			r += t[0] / 9.0f; g += t[1] / 9.0f; b += t[2] / 9.0f;
		}
}
// green enough for blades (not rock, sand, earth, snow)
// green grass, or dry and barren grass (straw: yellower, but still far more green than blue; sand,
// earth and rock are paler: their blue is closer to their green)
static bool IsGrassColour(float r, float g, float b)
{
	if (g > r * 1.05f && g > b * 1.15f && g > 40)
		return true;
	return g > 40 && g > r * 0.8f && (g - b) > 0.55f * g;
}

// smooth value noise, 0-1, on a lattice of one unit (the blend's shifts; build time only)
static float GrassNoise(float x, float z, uint32_t salt)
{
	auto hash = [salt](int ix, int iz) {
		uint32_t h = (uint32_t)ix * 374761393u + (uint32_t)iz * 668265263u + salt * 2246822519u;
		h = (h ^ (h >> 13)) * 1274126177u;
		return ((h ^ (h >> 16)) & 0xFFFF) / 65535.0f;
	};
	const float fx = std::floor(x), fz = std::floor(z);
	const int ix = (int)fx, iz = (int)fz;
	float tx = x - fx, tz = z - fz;
	tx = tx * tx * (3 - 2 * tx); tz = tz * tz * (3 - 2 * tz);
	const float a = hash(ix, iz) + (hash(ix + 1, iz) - hash(ix, iz)) * tx;
	const float c = hash(ix, iz + 1) + (hash(ix + 1, iz + 1) - hash(ix, iz + 1)) * tx;
	return a + (c - a) * tz;
}

const Bitmap* TerrainGrassBuilder::grassPicture(Terrain* terrain, int x, int z)
{
	const TerrainTile* tile = terrain->getTile(x, z);
	if (tile->fullOfWater || !tile->texture)
		return nullptr;
	constexpr float tilesize = 5.0f;
	const float h00 = terrain->getVertex(x, z), h10 = terrain->getVertex(x + 1, z);
	const float h11 = terrain->getVertex(x + 1, z + 1), h01 = terrain->getVertex(x, z + 1);
	// none on steep ground: a rise of more than 1 per unit, 45 degrees (from 0.6, 31 degrees: the
	// grass slopes of the hills stood bare, the user's play test 8 of 17.9, 2026-11-30: "Why do
	// grass slopes dont have grass? Too steep?")
	const float rise = std::max({ std::abs(h10 - h00), std::abs(h01 - h00), std::abs(h11 - h01), std::abs(h11 - h10) }) / tilesize;
	if (rise > 1.0f)
		return nullptr;
	auto it = atlases.find(tile->texture->file);
	if (it == atlases.end())
		it = atlases.emplace(tile->texture->file, Bitmap::loadBitmap(("Maps\\Map_Textures\\" + tile->texture->file).c_str()).convertToR8G8B8A8()).first;
	const Bitmap& a = it->second;
	if (a.width <= 0 || a.height <= 0)
		return nullptr;
	return &a;
}

const TerrainGrassBuilder::TileShare& TerrainGrassBuilder::tileShare(Terrain* terrain, int x, int z)
{
	x = std::clamp(x, 0, terrain->width - 1);
	z = std::clamp(z, 0, terrain->height - 1);
	const size_t n = (size_t)terrain->width * terrain->height, i = (size_t)z * terrain->width + x;
	if (shares.size() != n) {
		shares.assign(n, TileShare());
		shareDone.assign(n, 0);
	}
	TileShare& s = shares[i];
	if (shareDone[i])
		return s;
	shareDone[i] = 1;
	const Bitmap* a = grassPicture(terrain, x, z);
	if (!a)
		return s;
	// 8 x 8 points over the tile
	const auto uvs = TileCornerUVs(terrain->getTile(x, z));
	constexpr int N = 8;
	int hits = 0;
	for (int pz = 0; pz < N; pz++)
		for (int px = 0; px < N; px++) {
			float r, g, b;
			GrassTexel(*a, uvs, (px + 0.5f) / N, (pz + 0.5f) / N, r, g, b);
			if (IsGrassColour(r, g, b)) {
				hits++;
				s.r += r; s.g += g; s.b += b;
			}
		}
	s.share = hits / (float)(N * N);
	if (hits > 0) {
		s.r /= hits; s.g /= hits; s.b /= hits;
	}
	// the ground's mean per quarter tile: 8 x 8 single texels in each (the picture's mip there)
	constexpr int Q = 8;
	for (int cz = 0; cz < 4; cz++)
		for (int cx = 0; cx < 4; cx++) {
			float sum[3] = {};
			for (int pz = 0; pz < Q; pz++)
				for (int px = 0; px < Q; px++) {
					const float fx = (cx + (px + 0.5f) / Q) / 4, fz = (cz + (pz + 0.5f) / Q) / 4;
					const float u = (uvs[0].first + (uvs[1].first - uvs[0].first) * fx) * (1 - fz) + (uvs[3].first + (uvs[2].first - uvs[3].first) * fx) * fz;
					const float v = (uvs[0].second + (uvs[1].second - uvs[0].second) * fx) * (1 - fz) + (uvs[3].second + (uvs[2].second - uvs[3].second) * fx) * fz;
					const int tx = std::clamp((int)(u * a->width), 0, a->width - 1), tz = std::clamp((int)(v * a->height), 0, a->height - 1);
					const uint8_t* t = &a->pixels[((size_t)tz * a->width + tx) * 4];
					for (int k = 0; k < 3; k++)
						sum[k] += t[k];
				}
			for (int k = 0; k < 3; k++)
				s.ground[cz][cx][k] = (uint8_t)std::clamp(sum[k] / (Q * Q) + 0.5f, 0.0f, 255.0f);
		}
	s.hasGround = true;
	return s;
}

void TerrainGrassBuilder::groundColour(Terrain* terrain, int x, int z, float gx, float gz, float& r, float& g, float& b)
{
	// the four quarter-tile cells around (gx, gz), by their centres; a cell of a tile without a
	// picture (water, steep ground, off the map) is left out of the blend
	const float cx = gx * 4 - 0.5f, cz = gz * 4 - 0.5f;
	const int ix = (int)std::floor(cx), iz = (int)std::floor(cz);
	const float tx = cx - ix, tz = cz - iz;
	float sum = 0;
	r = g = b = 0;
	for (int k = 0; k < 4; k++) {
		const int qx = ix + (k & 1), qz = iz + (k >> 1);
		const int tileX = (int)std::floor(qx / 4.0f), tileZ = (int)std::floor(qz / 4.0f);
		if (tileX < 0 || tileZ < 0 || tileX >= (int)terrain->width || tileZ >= (int)terrain->height)
			continue;
		const TileShare& s = tileShare(terrain, tileX, tileZ);
		if (!s.hasGround)
			continue;
		const float w = ((k & 1) ? tx : 1 - tx) * ((k >> 1) ? tz : 1 - tz);
		const uint8_t* c = s.ground[qz - tileZ * 4][qx - tileX * 4];
		r += w * c[0]; g += w * c[1]; b += w * c[2];
		sum += w;
	}
	if (sum > 1e-4f) {
		r /= sum; g /= sum; b /= sum;
		return;
	}
	const TileShare& own = tileShare(terrain, x, z);
	const int ox = std::clamp((int)((gx - x) * 4), 0, 3), oz = std::clamp((int)((gz - z) * 4), 0, 3);
	r = own.ground[oz][ox][0]; g = own.ground[oz][ox][1]; b = own.ground[oz][ox][2];
}

void TerrainGrassBuilder::addTile(Terrain* terrain, int x, int z, float density, std::vector<GrassBlade>& out)
{
	const Bitmap* picture = grassPicture(terrain, x, z);
	if (!picture)
		return;
	const Bitmap& a = *picture;
	const TerrainTile* tile = terrain->getTile(x, z);
	constexpr float tilesize = 5.0f;
	const float h00 = terrain->getVertex(x, z), h10 = terrain->getVertex(x + 1, z);
	const float h11 = terrain->getVertex(x + 1, z + 1), h01 = terrain->getVertex(x, z + 1);
	const auto uvs = TileCornerUVs(tile);
	// this tile and its 8 neighbours' shares; the blend reaches only into the neighbours
	const TileShare* near[3][3];
	bool even = true;
	const float own = tileShare(terrain, x, z).share;
	for (int dz = -1; dz <= 1; dz++)
		for (int dx = -1; dx <= 1; dx++) {
			near[dz + 1][dx + 1] = &tileShare(terrain, x + dx, z + dz);
			even = even && std::abs(near[dz + 1][dx + 1]->share - own) < 0.02f;
		}
	uint32_t seed = ((uint32_t)x * 73856093u) ^ ((uint32_t)z * 19349663u) ^ 0x9e3779b9u;
	auto rnd = [&]() {
		seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
		return (seed & 0xFFFFFF) / 16777216.0f;
	};
	const float lx = (x - (int)terrain->edge) * tilesize, lz = (z - (int)terrain->edge) * tilesize;
	const int count = (int)(density * tilesize * tilesize + 0.5f);
	for (int i = 0; i < count; i++) {
		const float fx = rnd(), fz = rnd();
		float r, g, b;
		GrassTexel(a, uvs, fx, fz, r, g, b);
		const bool green = IsGrassColour(r, g, b);
		float heightScale = 1.0f;
		if (!even) {
			// the shares blended between the tiles' centres at a point shifted by noise (two
			// octaves, up to 0.55 of a tile): the change runs from one tile's centre to the next
			// along a ragged line, not the tile's edge
			const float px = x + fx, pz = z + fz;
			const float sx = (GrassNoise(px * 0.8f, pz * 0.8f, 1) - 0.5f) * 0.8f + (GrassNoise(px * 2.3f, pz * 2.3f, 3) - 0.5f) * 0.3f;
			const float sz = (GrassNoise(px * 0.8f, pz * 0.8f, 2) - 0.5f) * 0.8f + (GrassNoise(px * 2.3f, pz * 2.3f, 4) - 0.5f) * 0.3f;
			const float gx = std::clamp(fx + sx - 0.5f, -1.0f, 0.999f), gz = std::clamp(fz + sz - 0.5f, -1.0f, 0.999f);
			const int ix = (int)std::floor(gx), iz = (int)std::floor(gz);
			const float tx = gx - ix, tz = gz - iz;
			const TileShare* c[4] = { near[iz + 1][ix + 1], near[iz + 1][ix + 2], near[iz + 2][ix + 1], near[iz + 2][ix + 2] };
			const float w[4] = { (1 - tx) * (1 - tz), tx * (1 - tz), (1 - tx) * tz, tx * tz };
			float want = 0, cr = 0, cg = 0, cb = 0, high = 0;
			for (int k = 0; k < 4; k++) {
				want += w[k] * c[k]->share;
				cr += w[k] * c[k]->share * c[k]->r; cg += w[k] * c[k]->share * c[k]->g; cb += w[k] * c[k]->share * c[k]->b;
				high = std::max(high, c[k]->share * std::min(1.0f, w[k] * 4)); // (fading out with its weight: no step)
			}
			// the own picture's grass kept at the blended chance (want / own), its bare texels
			// grown over at the rest ((want - own) / (1 - own)): on average want blades in all
			const float keep = rnd();
			if (green) {
				if (own > want && keep * own >= want)
					continue;
			}
			else {
				if (want <= own || keep * (1 - own) >= want - own || want <= 0)
					continue;
				// a bare texel overgrown: the neighbours' grass colour
				r = cr / want; g = cg / want; b = cb / want;
			}
			// thinning out, the blades get shorter too (half height where none would be left)
			heightScale = 0.5f + 0.5f * std::min(1.0f, want / std::max(high, 1e-3f));
		}
		else if (!green)
			continue; // not grass: rock, sand, earth, snow
		// the ground's own colour under the blade (its quarter-tile means, TileShare::ground), with
		// a little shade of its own (+-8%) and a touch more or less yellow (+-3% red): one surface
		// with the ground between the blades and beyond them
		groundColour(terrain, x, z, x + fx, z + fz, r, g, b);
		// none where the ground there is not grass (a patch of earth, rock or sand among grass
		// tiles): the blend above overgrew its bare texels from the grassy neighbours, and with the
		// ground's colour they stood as brown blades all over the patch (the user's play test of
		// 2026-12-02: "Why does grass now grow on non grass tiles?"); a green texel's own blade
		// stays (grass in a mixed picture)
		if (!green && !IsGrassColour(r, g, b))
			continue;
		const float shade = 0.92f + 0.16f * rnd(), warm = 0.97f + 0.06f * rnd();
		r *= warm;
		auto channel = [&](float c) { return (uint32_t)std::clamp(c * shade, 0.0f, 255.0f); };
		GrassBlade blade;
		blade.x = lx + fx * tilesize;
		blade.z = lz + fz * tilesize;
		blade.y = (h00 + (h10 - h00) * fx) * (1 - fz) + (h01 + (h11 - h01) * fx) * fz;
		blade.colour = channel(r) | (channel(g) << 8) | (channel(b) << 16) | ((uint32_t)(rnd() * 255.0f) << 24);
		blade.yaw = rnd() * 6.2831853f;
		blade.height = (0.4f + 0.45f * rnd()) * heightScale;
		out.push_back(blade);
	}
}

std::vector<float> BuildRiverField(Terrain* terrain, const std::vector<uint8_t>& flow, std::vector<float>* halfWidth)
{
	constexpr int R = RIVER_FIELD_RES;
	constexpr float cell = 5.0f / R;
	const int W = (int)terrain->width, H = (int)terrain->height;
	const int GW = W * R, GH = H * R;
	const size_t N = (size_t)GW * GH;
	std::vector<float> out(N * 4, 0.0f);
	if (halfWidth)
		halfWidth->assign(N, 0.0f);
	// the river share between the tiles' centres
	auto share = [&](float gx, float gz) {
		const float fx = gx - 0.5f, fz = gz - 0.5f;
		const int ix = (int)std::floor(fx), iz = (int)std::floor(fz);
		const float tx = fx - ix, tz = fz - iz;
		auto at = [&](int x, int z) {
			x = std::clamp(x, 0, W - 1);
			z = std::clamp(z, 0, H - 1);
			return flow[((size_t)z * W + x) * 4 + 3] / 255.0f;
		};
		return (at(ix, iz) * (1 - tx) + at(ix + 1, iz) * tx) * (1 - tz) + (at(ix, iz + 1) * (1 - tx) + at(ix + 1, iz + 1) * tx) * tz;
	};
	// The field is only worked out near the rivers: within NEAR_TILES of a tile with any river
	// share. Beyond, the shaders don't use it (their river look is weighted by that share), and
	// working it out over a whole sea took seconds on the large maps (Continent: 6 s).
	constexpr int NEAR_TILES = 3;
	std::vector<uint8_t> nearTile((size_t)W * H, 0);
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++)
			if (flow[((size_t)z * W + x) * 4 + 3] > 0)
				for (int dz = -NEAR_TILES; dz <= NEAR_TILES; dz++)
					for (int dx = -NEAR_TILES; dx <= NEAR_TILES; dx++)
						if (x + dx >= 0 && z + dz >= 0 && x + dx < W && z + dz < H)
							nearTile[(size_t)(z + dz) * W + x + dx] = 1;
	// wet: water above the smooth ground (away from the rivers, just the water tiles: there it
	// only sizes the wide water); wn: wet and near the rivers, where the distances are worked out
	std::vector<uint8_t> wet(N, 0), riv(N, 0), wn(N, 0);
	bool anyRiver = false;
	for (int z = 0; z < GH; z++)
		for (int x = 0; x < GW; x++) {
			const TerrainTile* tile = terrain->getTile(x / R, z / R);
			if (!tile->fullOfWater)
				continue;
			const size_t i = (size_t)z * GW + x;
			if (!nearTile[(size_t)(z / R) * W + x / R]) {
				wet[i] = 1;
				continue;
			}
			const float gx = (x + 0.5f) / R, gz = (z + 0.5f) / R;
			const float ground = terrain->getSmoothHeight((gx - terrain->edge) * 5.0f, (gz - terrain->edge) * 5.0f);
			if (tile->waterLevel <= ground)
				continue;
			wet[i] = wn[i] = 1;
			if (share(gx, gz) >= 0.5f) {
				riv[i] = 1;
				anyRiver = true;
			}
		}
	if (!anyRiver)
		return out;
	using Item = std::pair<float, int>;
	// the nearest bank: each texel keeps the dry point it was reached from (Euclidean distance)
	std::vector<float> bank(N, 1e30f);
	std::vector<int> from(N, -1);
	{
		std::vector<Item> heap;
		for (int i = 0; i < (int)N; i++)
			if (!wet[i]) {
				const int x = i % GW, z = i / GW;
				bool nearWet = false;
				for (int dz = -1; dz <= 1 && !nearWet; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int ax = x + dx, az = z + dz;
						if (ax >= 0 && az >= 0 && ax < GW && az < GH && wn[(size_t)az * GW + ax]) {
							nearWet = true;
							break;
						}
					}
				if (nearWet) {
					bank[i] = 0;
					from[i] = i;
					heap.push_back({ 0.0f, i });
				}
			}
		std::make_heap(heap.begin(), heap.end(), std::greater<>());
		while (!heap.empty()) {
			std::pop_heap(heap.begin(), heap.end(), std::greater<>());
			const auto [dt, i] = heap.back();
			heap.pop_back();
			if (dt > bank[i])
				continue;
			const int x = i % GW, z = i / GW;
			const int sx = from[i] % GW, sz = from[i] / GW;
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int ax = x + dx, az = z + dz;
					if ((dx == 0 && dz == 0) || ax < 0 || az < 0 || ax >= GW || az >= GH)
						continue;
					const int n = az * GW + ax;
					if (!wn[n])
						continue;
					const float nd = std::sqrt((float)((ax - sx) * (ax - sx) + (az - sz) * (az - sz))) * cell;
					if (nd < bank[n]) {
						bank[n] = nd;
						from[n] = from[i];
						heap.push_back({ nd, n });
						std::push_heap(heap.begin(), heap.end(), std::greater<>());
					}
				}
		}
	}
	// the way to the mouth along the channel: Dijkstra over the river texels with sixteen
	// neighbours (the knight's moves too, so that the fronts stay round and cross the channel
	// at right angles), from the texels next to wide water
	static const int mx[16] = { 1, -1, 0, 0, 1, 1, -1, -1, 2, 2, -2, -2, 1, 1, -1, -1 };
	static const int mz[16] = { 0, 0, 1, -1, 1, -1, 1, -1, 1, -1, 1, -1, 2, -2, 2, -2 };
	std::vector<float> down(N, 1e30f);
	auto march = [&](std::vector<Item> heap) {
		std::make_heap(heap.begin(), heap.end(), std::greater<>());
		while (!heap.empty()) {
			std::pop_heap(heap.begin(), heap.end(), std::greater<>());
			const auto [dt, i] = heap.back();
			heap.pop_back();
			if (dt > down[i])
				continue;
			const int x = i % GW, z = i / GW;
			for (int k = 0; k < 16; k++) {
				const int ax = x + mx[k], az = z + mz[k];
				if (ax < 0 || az < 0 || ax >= GW || az >= GH)
					continue;
				const int n = az * GW + ax;
				if (!riv[n])
					continue;
				if (k >= 8) { // a knight's move: through river water only
					const int hx = x + (mx[k] / 2), hz = z + (mz[k] / 2);
					const int ox = x + mx[k] - (mx[k] / 2), oz = z + mz[k] - (mz[k] / 2);
					if (!riv[(size_t)hz * GW + hx] || !riv[(size_t)oz * GW + ox])
						continue;
				}
				const float nd = dt + std::sqrt((float)(mx[k] * mx[k] + mz[k] * mz[k])) * cell;
				if (nd < down[n]) {
					down[n] = nd;
					heap.push_back({ nd, n });
					std::push_heap(heap.begin(), heap.end(), std::greater<>());
				}
			}
		}
	};
	// Each river network (river texels, connected) flows into the largest wide water it meets,
	// or off the map's edge: a small lake on its way feeds it instead of drawing it both ways
	{
		std::vector<int> wide(N, -1), wideSize;
		for (int i = 0; i < (int)N; i++) {
			if (!wet[i] || riv[i] || wide[i] >= 0)
				continue;
			const int c = (int)wideSize.size();
			std::vector<int> stack = { i };
			wide[i] = c;
			int size = 0;
			while (!stack.empty()) {
				const int t = stack.back();
				stack.pop_back();
				size++;
				const int x = t % GW, z = t / GW;
				for (int k = 0; k < 4; k++) {
					const int ax = x + mx[k], az = z + mz[k];
					if (ax < 0 || az < 0 || ax >= GW || az >= GH)
						continue;
					const int n = az * GW + ax;
					if (wet[n] && !riv[n] && wide[n] < 0) {
						wide[n] = c;
						stack.push_back(n);
					}
				}
			}
			wideSize.push_back(size);
		}
		std::vector<uint8_t> inNet(N, 0);
		for (int i = 0; i < (int)N; i++) {
			if (!riv[i] || inNet[i])
				continue;
			std::vector<int> net = { i };
			inNet[i] = 1;
			for (size_t c = 0; c < net.size(); c++) {
				const int x = net[c] % GW, z = net[c] / GW;
				for (int k = 0; k < 4; k++) {
					const int ax = x + mx[k], az = z + mz[k];
					if (ax < 0 || az < 0 || ax >= GW || az >= GH)
						continue;
					const int n = az * GW + ax;
					if (riv[n] && !inNet[n]) {
						inNet[n] = 1;
						net.push_back(n);
					}
				}
			}
			// its outlet: the map's edge (-2) above all, else its largest wide water
			int best = -1;
			auto outletOf = [&](int t) {
				const int x = t % GW, z = t / GW;
				int o = -1;
				if (x == 0 || z == 0 || x == GW - 1 || z == GH - 1)
					return -2;
				for (int k = 0; k < 4; k++) {
					const int n = (z + mz[k]) * GW + x + mx[k];
					if (wide[n] >= 0 && (o < 0 || wideSize[wide[n]] > wideSize[o]))
						o = wide[n];
				}
				return o;
			};
			auto better = [&](int a, int b) { return a == -2 ? b != -2 : a >= 0 && b != -2 && (b < 0 || wideSize[a] > wideSize[b]); };
			for (int t : net) {
				const int o = outletOf(t);
				if (better(o, best))
					best = o;
			}
			std::vector<Item> seeds;
			// a designed waterway's mouth (its last point) in this network: the river flows there
			if (const WaterDesign* design = terrain->waterDesign.get())
				for (const auto& way : design->waterways) {
					const Vector3& mouth = way.points.back();
					for (int t : net) {
						const float wx = ((t % GW + 0.5f) / R - terrain->edge) * 5.0f, wz = ((t / GW + 0.5f) / R - terrain->edge) * 5.0f;
						if (std::hypot(wx - mouth.x, wz - mouth.z) <= std::max(way.width * 0.5f, 5.0f)) {
							down[t] = 0;
							seeds.push_back({ 0.0f, t });
						}
					}
				}
			if (!seeds.empty())
				best = -1; // not the outlet found
			for (int t : net)
				if (best != -1) {
					const int o = outletOf(t);
					bool touches = o == best;
					if (!touches && best >= 0) { // any wide neighbour of that water, not only the largest
						const int x = t % GW, z = t / GW;
						for (int k = 0; k < 4 && !touches; k++) {
							const int ax = x + mx[k], az = z + mz[k];
							if (ax >= 0 && az >= 0 && ax < GW && az < GH && wide[(size_t)az * GW + ax] == best)
								touches = true;
						}
					}
					if (touches) {
						down[t] = 0;
						seeds.push_back({ 0.0f, t });
					}
				}
			march(seeds);
		}
	}
	// rivers without a mouth: towards their widest point
	for (int i = 0; i < (int)N; i++) {
		if (!riv[i] || down[i] < 1e29f)
			continue;
		std::vector<int> comp = { i };
		std::vector<uint8_t> seen(N, 0);
		seen[i] = 1;
		int widest = i;
		for (size_t c = 0; c < comp.size(); c++) {
			const int x = comp[c] % GW, z = comp[c] / GW;
			if (bank[comp[c]] > bank[widest])
				widest = comp[c];
			for (int k = 0; k < 4; k++) {
				const int ax = x + mx[k], az = z + mz[k];
				if (ax < 0 || az < 0 || ax >= GW || az >= GH)
					continue;
				const int n = az * GW + ax;
				if (riv[n] && !seen[n] && down[n] >= 1e29f) {
					seen[n] = 1;
					comp.push_back(n);
				}
			}
		}
		down[widest] = 0;
		march({ { 0.0f, widest } });
	}
	// on into the wide water: the distance falls on past the mouth (negative), so that the river
	// look fades out over coordinates that carry on outwards (a constant value there had drawn
	// its ripples as stripes)
	std::vector<uint8_t> has(N, 0);
	{
		std::vector<float> seaDist(N, 1e30f), origin(N, 0.0f);
		std::vector<Item> heap;
		for (int i = 0; i < (int)N; i++) {
			if (!riv[i] || down[i] >= 1e29f)
				continue;
			has[i] = 1;
			const int x = i % GW, z = i / GW;
			for (int k = 0; k < 4; k++) {
				const int ax = x + mx[k], az = z + mz[k];
				if (ax >= 0 && az >= 0 && ax < GW && az < GH && wet[(size_t)az * GW + ax] && !riv[(size_t)az * GW + ax]) {
					seaDist[i] = 0;
					origin[i] = down[i];
					heap.push_back({ 0.0f, i });
					break;
				}
			}
		}
		std::make_heap(heap.begin(), heap.end(), std::greater<>());
		while (!heap.empty()) {
			std::pop_heap(heap.begin(), heap.end(), std::greater<>());
			const auto [dt, i] = heap.back();
			heap.pop_back();
			if (dt > seaDist[i])
				continue;
			const int x = i % GW, z = i / GW;
			for (int k = 0; k < 8; k++) {
				const int ax = x + mx[k], az = z + mz[k];
				if (ax < 0 || az < 0 || ax >= GW || az >= GH)
					continue;
				const int n = az * GW + ax;
				if (!wn[n] || riv[n])
					continue;
				const float nd = dt + (k < 4 ? 1.0f : 1.41421f) * cell;
				if (nd < seaDist[n]) {
					seaDist[n] = nd;
					origin[n] = origin[i];
					heap.push_back({ nd, n });
					std::push_heap(heap.begin(), heap.end(), std::greater<>());
				}
			}
		}
		for (int i = 0; i < (int)N; i++)
			if (!riv[i] && seaDist[i] < 1e29f) {
				down[i] = origin[i] - seaDist[i];
				has[i] = 1;
			}
	}
	// the way downstream: down the distance, smoothed (three 3 x 3 passes) and of unit length
	std::vector<float> tx(N, 0.0f), tz(N, 0.0f);
	for (int i = 0; i < (int)N; i++) {
		if (!has[i])
			continue;
		const int x = i % GW, z = i / GW;
		auto at = [&](int ax, int az) {
			if (ax < 0 || az < 0 || ax >= GW || az >= GH || !has[(size_t)az * GW + ax])
				return down[i];
			return down[(size_t)az * GW + ax];
		};
		tx[i] = at(x - 1, z) - at(x + 1, z);
		tz[i] = at(x, z - 1) - at(x, z + 1);
	}
	for (int pass = 0; pass < 3; pass++) {
		std::vector<float> ax(N, 0.0f), az(N, 0.0f);
		for (int i = 0; i < (int)N; i++) {
			if (!has[i])
				continue;
			const int x = i % GW, z = i / GW;
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int bx = x + dx, bz = z + dz;
					if (bx < 0 || bz < 0 || bx >= GW || bz >= GH || !has[(size_t)bz * GW + bx])
						continue;
					ax[i] += tx[(size_t)bz * GW + bx];
					az[i] += tz[(size_t)bz * GW + bx];
				}
		}
		tx = std::move(ax);
		tz = std::move(az);
	}
	// the half width: the largest bank distance, falling off by 0.15 per unit away from it (so
	// it reaches the banks at 85% and changes gently along the river)
	if (halfWidth) {
		std::vector<float>& hw = *halfWidth;
		std::vector<Item> heap;
		// (from the river texels only: from all the water, a sea's distance to its shore, hundreds of
		// units out, had carried over the whole map, and rivers beside it were taken for that wide)
		for (int i = 0; i < (int)N; i++)
			if (riv[i]) {
				hw[i] = bank[i];
				heap.push_back({ -bank[i], i });
			}
		std::make_heap(heap.begin(), heap.end(), std::greater<>());
		// largest first: a max-heap by -value under std::greater is a min-heap of -value
		while (!heap.empty()) {
			std::pop_heap(heap.begin(), heap.end(), std::greater<>());
			const auto [nv, i] = heap.back();
			heap.pop_back();
			if (-nv < hw[i])
				continue;
			const int x = i % GW, z = i / GW;
			for (int k = 0; k < 8; k++) {
				const int ax = x + mx[k], az = z + mz[k];
				if (ax < 0 || az < 0 || ax >= GW || az >= GH)
					continue;
				const int n = az * GW + ax;
				if (!wn[n])
					continue;
				const float v = hw[i] - 0.15f * cell * (k < 4 ? 1.0f : 1.41421f);
				if (v > hw[n]) {
					hw[n] = v;
					heap.push_back({ -v, n });
					std::push_heap(heap.begin(), heap.end(), std::greater<>());
				}
			}
		}
		// onto the land beside, for the filtering
		for (int pass = 0; pass < 4; pass++) {
			std::vector<float> next = hw;
			for (int i = 0; i < (int)N; i++) {
				if (wet[i])
					continue;
				const int x = i % GW, z = i / GW;
				float m = 0;
				for (int k = 0; k < 8; k++) {
					const int ax = x + mx[k], az = z + mz[k];
					if (ax >= 0 && az >= 0 && ax < GW && az < GH)
						m = std::max(m, hw[(size_t)az * GW + ax]);
				}
				next[i] = m;
			}
			hw = std::move(next);
		}
	}
	std::vector<uint8_t> done(N, 0);
	for (int i = 0; i < (int)N; i++) {
		if (!has[i] || down[i] >= 1e29f)
			continue;
		const float len = std::sqrt(tx[i] * tx[i] + tz[i] * tz[i]);
		out[i * 4] = down[i];
		out[i * 4 + 1] = bank[i];
		out[i * 4 + 2] = len > 1e-6f ? tx[i] / len : 0.0f;
		out[i * 4 + 3] = len > 1e-6f ? tz[i] / len : 0.0f;
		done[i] = 1;
	}
	// out from the rivers: their values carried over all the water around them (as far as the
	// flow map gives it any river share, so the river look fades out on valid coordinates; six
	// texels had left a jagged line in the sea) and three texels onto the land (the bank's
	// distance 0 there)
	for (int pass = 0, landPasses = 0; ; pass++) {
		bool grew = false;
		const bool land = landPasses < 3;
		landPasses++;
		std::vector<uint8_t> next = done;
		for (int i = 0; i < (int)N; i++) {
			if (done[i] || (!wn[i] && !land))
				continue;
			const int x = i % GW, z = i / GW;
			float acc[4] = {};
			int n = 0;
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int bx = x + dx, bz = z + dz;
					if (bx < 0 || bz < 0 || bx >= GW || bz >= GH || !done[(size_t)bz * GW + bx])
						continue;
					for (int c = 0; c < 4; c++)
						acc[c] += out[((size_t)bz * GW + bx) * 4 + c];
					n++;
				}
			if (n == 0)
				continue;
			for (int c = 0; c < 4; c++)
				out[i * 4 + c] = acc[c] / n;
			if (!wn[i])
				out[i * 4 + 1] = 0;
			else
				out[i * 4 + 1] = std::min(out[i * 4 + 1], bank[i]);
			// the way downstream kept at unit length (the averages shrink it where flows part)
			const float len = std::sqrt(out[i * 4 + 2] * out[i * 4 + 2] + out[i * 4 + 3] * out[i * 4 + 3]);
			if (len > 1e-4f) {
				out[i * 4 + 2] /= len;
				out[i * 4 + 3] /= len;
			}
			next[i] = 1;
			grew = true;
		}
		done = std::move(next);
		if (!grew || pass > 4 * (GW + GH))
			break;
	}
	// debugging: "WKB_DUMP_RIVER=<file>" writes the field as a PPM: red the distance downstream
	// in bands of 10 units, green the bank's distance (up to 25 units), blue the river texels
	if (const char* dump = getenv("WKB_DUMP_RIVER")) {
		if (FILE* f = fopen(dump, "wb")) {
			fprintf(f, "P6\n%d %d\n255\n", GW, GH);
			for (size_t i = 0; i < N; i++) {
				const uint8_t px[3] = { (uint8_t)(done[i] ? std::fmod(std::fmod(out[i * 4], 10.0f) + 10.0f, 10.0f) * 25.5f : 0),
					(uint8_t)std::min(out[i * 4 + 1] * 10.0f, 255.0f), (uint8_t)(riv[i] ? 200 : wet[i] ? 80 : 0) };
				fwrite(px, 1, 3, f);
			}
			fclose(f);
		}
	}
	return out;
}

std::vector<uint8_t> BuildWaveRegions(Terrain* terrain, const std::vector<uint8_t>& sea)
{
	const int W = (int)terrain->width, H = (int)terrain->height;
	const WaterDesign* design = terrain->waterDesign.get();
	const int regions = design ? std::min((int)design->seas.size(), WaterDesign::MAX_SEA_REGIONS) : 1;
	std::vector<uint8_t> out((size_t)W * H * 8, 0);
	if (regions <= 1)
		return out; // one region everywhere: the shaders' default
	// per region, its sea tiles counted over a square of 2 * WAVE_BLEND_TILES + 1 (summed areas)
	std::vector<std::vector<float>> share(regions, std::vector<float>((size_t)W * H, 0.0f));
	std::vector<int> sum((size_t)(W + 1) * (H + 1));
	for (int r = 0; r < regions; r++) {
		std::fill(sum.begin(), sum.end(), 0);
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				const size_t t = (size_t)z * W + x;
				const int painted = WaterDesign::seaRegionOf(design->at(x, z));
				const int region = sea[t] ? (painted >= 0 ? painted : 0) : -1;
				sum[(size_t)(z + 1) * (W + 1) + x + 1] = (region == r ? 1 : 0) + sum[(size_t)z * (W + 1) + x + 1] + sum[(size_t)(z + 1) * (W + 1) + x] - sum[(size_t)z * (W + 1) + x];
			}
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				const int x0 = std::max(0, x - WAVE_BLEND_TILES), x1 = std::min(W, x + WAVE_BLEND_TILES + 1);
				const int z0 = std::max(0, z - WAVE_BLEND_TILES), z1 = std::min(H, z + WAVE_BLEND_TILES + 1);
				share[r][(size_t)z * W + x] = (float)(sum[(size_t)z1 * (W + 1) + x1] - sum[(size_t)z0 * (W + 1) + x1] - sum[(size_t)z1 * (W + 1) + x0] + sum[(size_t)z0 * (W + 1) + x0]);
			}
	}
	for (size_t t = 0; t < (size_t)W * H; t++) {
		float total = 0;
		for (int r = 0; r < regions; r++)
			total += share[r][t];
		if (total <= 0)
			continue;
		for (int r = 0; r < regions; r++)
			out[t * 8 + r] = (uint8_t)std::lround(share[r][t] / total * 255.0f);
	}
	return out;
}

std::vector<uint8_t> BuildDesignedCurrent(const Terrain* terrain)
{
	const int W = (int)terrain->width, H = (int)terrain->height;
	std::vector<uint8_t> out((size_t)W * H, 0);
	const WaterDesign* design = terrain->waterDesign.get();
	if (!design || std::none_of(design->waterways.begin(), design->waterways.end(), [](const WaterDesign::Waterway& w) { return w.hasSpeed(); }))
		return out;
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			if (!terrain->getTile(x, z)->fullOfWater)
				continue;
			const float ms = design->designedSpeed((x - (int)terrain->edge + 0.5f) * 5.0f, (z - (int)terrain->edge + 0.5f) * 5.0f);
			if (ms > 0.0f)
				out[(size_t)z * W + x] = (uint8_t)std::clamp((int)std::lround(ms * 20.0f), 1, 255);
		}
	// one tile onto the land (the most of its water neighbours)
	std::vector<uint8_t> spread = out;
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			if (out[(size_t)z * W + x])
				continue;
			uint8_t best = 0;
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int ax = x + dx, az = z + dz;
					if (ax >= 0 && az >= 0 && ax < W && az < H)
						best = std::max(best, out[(size_t)az * W + ax]);
				}
			spread[(size_t)z * W + x] = best;
		}
	return spread;
}

std::vector<uint8_t> BuildWaterFlow(Terrain* terrain, std::vector<uint8_t>* sea)
{
	const int W = (int)terrain->width, H = (int)terrain->height;
	std::vector<uint8_t> out((size_t)W * H * 4);
	for (size_t i = 0; i < (size_t)W * H; i++) {
		out[i * 4] = out[i * 4 + 1] = 128;
		out[i * 4 + 2] = 0;
		out[i * 4 + 3] = 255;
	}
	auto isWater = [&](int x, int z) { return x >= 0 && z >= 0 && x < W && z < H && terrain->getTile(x, z)->fullOfWater; };
	auto level = [&](int t) { return terrain->getTile(t % W, t / W)->waterLevel; };
	auto depth = [&](int t) {
		const int x = t % W, z = t / W;
		return level(t) - (terrain->getVertex(x, z) + terrain->getVertex(x + 1, z) + terrain->getVertex(x, z + 1) + terrain->getVertex(x + 1, z + 1)) * 0.25f;
	};
	static const int nx[8] = { 1, -1, 0, 0, 1, 1, -1, -1 }, nz[8] = { 0, 0, 1, -1, 1, -1, 1, -1 };

	// distance to the shore, in tiles
	std::vector<int> shore((size_t)W * H, 1 << 30);
	std::vector<int> queue;
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++)
			if (!isWater(x, z)) {
				shore[z * W + x] = 0;
				queue.push_back(z * W + x);
			}
	for (size_t qi = 0; qi < queue.size(); qi++) {
		const int t = queue[qi], x = t % W, z = t / W;
		for (int k = 0; k < 4; k++) {
			const int ax = x + nx[k], az = z + nz[k];
			if (ax < 0 || az < 0 || ax >= W || az >= H)
				continue;
			const int a = az * W + ax;
			if (shore[a] > shore[t] + 1) {
				shore[a] = shore[t] + 1;
				queue.push_back(a);
			}
		}
	}

	std::vector<int> body((size_t)W * H, -1);
	std::vector<float> dist((size_t)W * H, 1e30f);
	std::vector<float> dirX((size_t)W * H, 0), dirZ((size_t)W * H, 0), speed((size_t)W * H, 0);
	std::vector<float> river((size_t)W * H, 0); // 1 in rivers, 0 in wide water (a sea, a lake), between off a river's mouth
	// the bodies of water: their tiles, level and widest point
	struct Body { std::vector<int> tiles, edge; float lo = 1e30f, hi = -1e30f; int widest = 0; bool border = false; };
	std::vector<Body> bodies;
	for (int start = 0; start < W * H; start++) {
		if (body[start] >= 0 || !isWater(start % W, start / W))
			continue;
		Body bd;
		bd.tiles = { start };
		body[start] = (int)bodies.size();
		for (size_t i = 0; i < bd.tiles.size(); i++) {
			const int x = bd.tiles[i] % W, z = bd.tiles[i] / W;
			for (int k = 0; k < 4; k++) {
				const int ax = x + nx[k], az = z + nz[k];
				if (isWater(ax, az) && body[az * W + ax] < 0) {
					body[az * W + ax] = (int)bodies.size();
					bd.tiles.push_back(az * W + ax);
				}
			}
		}
		for (int t : bd.tiles) {
			const int x = t % W, z = t / W;
			bd.lo = std::min(bd.lo, level(t));
			bd.hi = std::max(bd.hi, level(t));
			bd.widest = std::max(bd.widest, shore[t]);
			if (shore[t] == 1)
				bd.edge.push_back(t);
			if (x == 0 || z == 0 || x == W - 1 || z == H - 1)
				bd.border = true;
		}
		bodies.push_back(std::move(bd));
	}
	// Dijkstra over body bi from seeds (eight neighbours), through the tiles allowed
	auto distances = [&](int bi, const std::vector<int>& seeds, auto allowed, std::vector<float>& d) {
		for (int t : bodies[bi].tiles)
			d[t] = 1e30f;
		std::vector<std::pair<float, int>> heap;
		for (int t : seeds) {
			d[t] = 0;
			heap.push_back({ 0.0f, t });
		}
		std::make_heap(heap.begin(), heap.end(), std::greater<>());
		while (!heap.empty()) {
			std::pop_heap(heap.begin(), heap.end(), std::greater<>());
			const auto [dt, t] = heap.back();
			heap.pop_back();
			if (dt > d[t])
				continue;
			const int x = t % W, z = t / W;
			for (int k = 0; k < 8; k++) {
				const int ax = x + nx[k], az = z + nz[k];
				if (!isWater(ax, az) || body[az * W + ax] != bi || !allowed(az * W + ax))
					continue;
				const int n = az * W + ax;
				const float nd = dt + (k < 4 ? 1.0f : 1.41421f);
				if (nd < d[n]) {
					d[n] = nd;
					heap.push_back({ nd, n });
					std::push_heap(heap.begin(), heap.end(), std::greater<>());
				}
			}
		}
	};
	// the direction down a distance field at tile t; a neighbour outside the field counts as
	// higher (or lower, with dryIsLow: for the way to the shore)
	auto downhill = [&](int t, const std::vector<float>& d, bool dryIsLow, float& gx, float& gz) {
		const int x = t % W, z = t / W;
		auto at = [&](int ax, int az) {
			if (isWater(ax, az) && body[az * W + ax] == body[t] && d[az * W + ax] < 1e29f)
				return d[az * W + ax];
			return dryIsLow ? d[t] - 1.0f : d[t] + 1.0f;
		};
		gx = at(x - 1, z) - at(x + 1, z);
		gz = at(x, z - 1) - at(x, z + 1);
		const float len = std::sqrt(gx * gx + gz * gz);
		if (len < 1e-4f) {
			gx = gz = 0;
			return false;
		}
		gx /= len;
		gz /= len;
		return true;
	};
	std::vector<float> toOpen((size_t)W * H, 1e30f), toRiver((size_t)W * H, 1e30f), toShore((size_t)W * H, 1e30f);
	const auto everywhere = [](int) { return true; };
	std::vector<uint8_t> wideByShape((size_t)W * H, 0); // the wide water found (not a river by its shape)
	int flowing = 0;
	for (int bi = 0; bi < (int)bodies.size(); bi++) {
		const Body& bd = bodies[bi];
		flowing++;
		// wide water: a third of the body's widest point from the shore (6-30 tiles), so a fjord's
		// channels are rivers of its sea and a lake's middle is its open water
		const float openAt = std::clamp(bd.widest / 3.0f, 6.0f, 30.0f);
		std::vector<int> open;
		for (int t : bd.tiles)
			if (shore[t] >= openAt)
				open.push_back(t);
		// where the body's water lies at several levels (a stream down steps or a slope), its
		// lowest: the water runs there, never back up (towards the widest part, the stream below
		// a pool had flowed up into it, the user's play test 5 of 17.9, 2026-11-29: "water still
		// seems visually to flow upstream before a water cascade")
		const bool stepped = bd.hi - bd.lo > 0.1f;
		std::vector<float> toLowest;
		if (stepped) {
			std::vector<int> lowest;
			for (int t : bd.tiles)
				if (level(t) <= bd.lo + 0.05f)
					lowest.push_back(t);
			toLowest.assign((size_t)W * H, 1e30f);
			distances(bi, lowest, everywhere, toLowest);
		}
		if (open.empty()) {
			// narrow all through: towards its widest part, or down to its lowest
			std::vector<int> widest;
			for (int t : bd.tiles)
				if (shore[t] == bd.widest)
					widest.push_back(t);
			if (stepped)
				toOpen = toLowest;
			else
				distances(bi, widest, everywhere, toOpen);
			for (int t : bd.tiles) {
				downhill(t, toOpen, false, dirX[t], dirZ[t]);
				speed[t] = std::clamp((7.0f - shore[t]) / 5.0f, 0.4f, 1.0f);
				river[t] = 1.0f;
			}
			continue;
		}
		// the rivers: narrow water beyond the wide water's coastal band, flowing into it
		distances(bi, open, everywhere, toOpen);
		// (well beyond the coastal band, so that a bay of the coast stays the sea's)
		auto isRiver = [&](int t) { return shore[t] < openAt && toOpen[t] > openAt * 1.6f + 6.0f; };
		std::vector<int> rivers, coast;
		for (int t : bd.tiles) {
			if (isRiver(t))
				rivers.push_back(t);
			if (shore[t] == 1 && !isRiver(t))
				coast.push_back(t);
		}
		// how far the rivers' water reaches into the wide water, and the way to its shore
		distances(bi, rivers, [&](int n) { return !isRiver(n); }, toRiver);
		distances(bi, coast, [&](int n) { return !isRiver(n); }, toShore);
		// (the wide water's lowest level: river water below it runs away from it, to the lowest)
		float openLow = 1e30f;
		for (int t : open)
			openLow = std::min(openLow, level(t));
		for (int t : bd.tiles) {
			if (isRiver(t)) {
				downhill(t, stepped && level(t) < openLow - 0.1f ? toLowest : toOpen, false, dirX[t], dirZ[t]);
				speed[t] = std::clamp((8.0f - shore[t]) / 5.0f, 0.45f, 1.0f);
				river[t] = 1.0f;
				continue;
			}
			// wide water: towards the nearest shore, except off a river's mouth, where the
			// river's water carries on out into it
			wideByShape[t] = 1;
			float sx, sz, rx = 0, rz = 0;
			downhill(t, toShore, true, sx, sz);
			// (into a lake, enclosed by land, only a few tiles: carried on out over its open water,
			// a lake had shown a current running across it, and no waves where it ran, the user,
			// 2026-12-06: "large lakes should not have a visible flow direction but their surface
			// should have waves that are wind dependent")
			const float w = rivers.empty() ? 0.0f : std::clamp(1.0f - toRiver[t] / std::max(10.0f, openAt), 0.0f, 1.0f);
			if (w > 0) {
				downhill(t, toRiver, false, rx, rz); // towards the river: its water comes the other way
				rx = -rx;
				rz = -rz;
			}
			float gx = sx * (1 - w) + rx * w, gz = sz * (1 - w) + rz * w;
			const float len = std::sqrt(gx * gx + gz * gz);
			dirX[t] = len > 1e-4f ? gx / len : 0.0f;
			dirZ[t] = len > 1e-4f ? gz / len : 0.0f;
			speed[t] = 0.3f + 0.5f * w;
			river[t] = w;
		}
	}
	const int numBodies = (int)bodies.size();
	// the map's water design (WaterDesign.h), over what was found: its waterways make the water
	// along them a river flowing their way; its painted rivers are rivers (flowing the way found,
	// unless a waterway is there), its painted lakes and seas wide water
	const WaterDesign* design = terrain->waterDesign.get();
	int designed = 0;
	// the lakes' wide water as found by the shapes: pieces of it enclosed by land, not reaching
	// the map's edge. A river's water carries on into them only a few tiles: carried on out over
	// a lake's open water (10 tiles and more, as into a sea), a lake had shown a current running
	// across it, and no waves where it ran (the user, 2026-12-06: "large lakes should not have a
	// visible flow direction but their surface should have waves that are wind dependent")
	std::vector<uint8_t> inLake((size_t)W * H, 0);
	{
		constexpr float LAKE_PLUME = 4.0f;
		std::vector<uint8_t> seen((size_t)W * H, 0);
		auto wide = [&](int x, int z) { return isWater(x, z) && wideByShape[z * W + x]; };
		for (int start = 0; start < W * H; start++) {
			if (seen[start] || !wide(start % W, start / W))
				continue;
			std::vector<int> piece = { start };
			seen[start] = 1;
			bool edge = false;
			for (size_t i = 0; i < piece.size(); i++) {
				const int x = piece[i] % W, z = piece[i] / W;
				edge = edge || x == 0 || z == 0 || x == W - 1 || z == H - 1;
				for (int k = 0; k < 4; k++) {
					const int ax = x + nx[k], az = z + nz[k];
					if (wide(ax, az) && !seen[az * W + ax]) {
						seen[az * W + ax] = 1;
						piece.push_back(az * W + ax);
					}
				}
			}
			if (!edge)
				for (int t : piece) {
					inLake[t] = 1;
					const float w = std::clamp(1.0f - toRiver[t] / LAKE_PLUME, 0.0f, 1.0f);
					if (river[t] > w) {
						river[t] = w;
						speed[t] = 0.3f + 0.5f * w;
					}
				}
		}
	}
	if (design) {
		for (int t = 0; t < W * H; t++) {
			const int x = t % W, z = t / W;
			if (!isWater(x, z))
				continue;
			const char c = design->at(x, z);
			float wx, wz, wd, toMouth;
			const bool onWay = design->nearestWaterway((x - terrain->edge + 0.5f) * 5.0f, (z - terrain->edge + 0.5f) * 5.0f, wx, wz, wd, toMouth) >= 0;
			// (a waterway through a lake's open water, wide by its shape and enclosed by land, leaves
			// it a lake: made a river there, the lake had flowed along the waterway, its ripples
			// carried across it and no waves on it, the user, 2026-12-06: "large lakes should not
			// have a visible flow direction")
			const bool lakeOpen = c == WaterDesign::AUTO && inLake[t];
			if (onWay && !lakeOpen && (c == WaterDesign::AUTO || c == WaterDesign::RIVER)) {
				dirX[t] = wx;
				dirZ[t] = wz;
				// (its designed current where it has one: 2.5 m/s and more full flow; else by the
				// distance to the shore)
				const float ms = design->designedSpeed((x - terrain->edge + 0.5f) * 5.0f, (z - terrain->edge + 0.5f) * 5.0f);
				speed[t] = ms > 0.0f ? std::clamp(ms / 2.5f, 0.2f, 1.0f) : std::clamp((8.0f - shore[t]) / 5.0f, 0.45f, 1.0f);
				river[t] = 1.0f;
				designed++;
			}
			else if (c == WaterDesign::RIVER) {
				if (river[t] < 0.5f) // wide water made a river: along the way it went
					speed[t] = std::clamp((8.0f - shore[t]) / 5.0f, 0.45f, 1.0f);
				river[t] = 1.0f;
				designed++;
			}
			else if (c != WaterDesign::AUTO) {
				river[t] = 0.0f;
				speed[t] = std::min(speed[t], 0.3f);
				designed++;
			}
		}
	}
	// the seas: the wide water (less than half river) in pieces of its own, those reaching the
	// map's edge (or as the design paints them)
	int seas = 0, lakes = 0;
	if (sea) {
		sea->assign((size_t)W * H, 0);
		std::vector<int8_t> seen((size_t)W * H, 0);
		auto wide = [&](int x, int z) { return isWater(x, z) && river[z * W + x] < 0.5f; };
		for (int start = 0; start < W * H; start++) {
			if (seen[start] || !wide(start % W, start / W))
				continue;
			std::vector<int> piece = { start };
			seen[start] = 1;
			bool edge = false;
			for (size_t i = 0; i < piece.size(); i++) {
				const int x = piece[i] % W, z = piece[i] / W;
				edge = edge || x == 0 || z == 0 || x == W - 1 || z == H - 1;
				for (int k = 0; k < 4; k++) {
					const int ax = x + nx[k], az = z + nz[k];
					if (wide(ax, az) && !seen[az * W + ax]) {
						seen[az * W + ax] = 1;
						piece.push_back(az * W + ax);
					}
				}
			}
			(edge ? seas : lakes)++;
			if (edge)
				for (int t : piece)
					(*sea)[t] = 255;
		}
		if (design)
			for (int t = 0; t < W * H; t++) {
				if (!isWater(t % W, t / W))
					continue;
				const char c = design->at(t % W, t / W);
				if (WaterDesign::seaRegionOf(c) >= 0)
					(*sea)[t] = 255;
				else if (c != WaterDesign::AUTO)
					(*sea)[t] = 0;
			}
		// a bay: water beside the sea, all of it at the sea's level, no waterway through it and
		// some width, is the sea's too (narrow, far from the open water, it had been called a
		// river: drawn as a lake without the sea's waves, muddy in the rain and taken for a river's
		// flood, the user's play test 12 of 17.9, 2026-12-05: "Why is this not ocean but lake???",
		// "Still flood in ocean without a river!")
		std::vector<int8_t> done((size_t)W * H, 0);
		std::vector<int> piece;
		for (int start = 0; start < W * H; start++) {
			if (done[start] || (*sea)[start] || !isWater(start % W, start / W))
				continue;
			piece.assign(1, start);
			done[start] = 1;
			float seaLevel = 1e30f;
			bool flat = true, painted = false;
			int widest = 0;
			const float lv0 = level(start);
			for (size_t i = 0; i < piece.size(); i++) {
				const int t = piece[i], x = t % W, z = t / W;
				flat = flat && std::fabs(level(t) - lv0) <= 0.3f;
				widest = std::max(widest, shore[t]);
				painted = painted || (design && design->at(x, z) != WaterDesign::AUTO);
				for (int k = 0; k < 4; k++) {
					const int ax = x + nx[k], az = z + nz[k];
					if (!isWater(ax, az))
						continue;
					const int a = az * W + ax;
					if ((*sea)[a])
						seaLevel = std::min(seaLevel, level(a));
					else if (!done[a]) {
						done[a] = 1;
						piece.push_back(a);
					}
				}
			}
			if (seaLevel > 1e29f || !flat || painted || widest < 3 || std::fabs(lv0 - seaLevel) > 0.3f)
				continue;
			bool onWay = false;
			if (design)
				for (size_t i = 0; i < piece.size() && !onWay; i++) {
					float wx, wz, wd, toMouth;
					onWay = design->nearestWaterway((piece[i] % W - (int)terrain->edge + 0.5f) * 5.0f, (piece[i] / W - (int)terrain->edge + 0.5f) * 5.0f, wx, wz, wd, toMouth) >= 0;
				}
			if (onWay)
				continue;
			for (int t : piece) {
				(*sea)[t] = 255;
				river[t] = 0.0f;
				speed[t] = std::min(speed[t], 0.3f);
			}
		}
	}
	// smoothed: the velocity (direction x speed) and the river share, ten passes of a 3 x 3
	// average over water tiles of the same body. Two passes of the bare direction had left it
	// turning from tile to tile, and the ripples carried along it tore into swirls and streaks;
	// averaging the velocity also slows the water where flows meet instead of turning it.
	for (int t = 0; t < W * H; t++) {
		dirX[t] *= speed[t];
		dirZ[t] *= speed[t];
	}
	for (int pass = 0; pass < 10; pass++) {
		std::vector<float> sx = dirX, sz = dirZ, sr = river;
		for (int t = 0; t < W * H; t++) {
			if (body[t] < 0)
				continue;
			const int x = t % W, z = t / W;
			float ax = 0, az = 0, ar = 0;
			int n = 0;
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++)
					if (isWater(x + dx, z + dz) && body[(z + dz) * W + x + dx] == body[t]) {
						const int u = (z + dz) * W + x + dx;
						ax += dirX[u];
						az += dirZ[u];
						ar += river[u];
						n++;
					}
			sx[t] = ax / n;
			sz[t] = az / n;
			sr[t] = ar / n;
		}
		dirX = std::move(sx);
		dirZ = std::move(sz);
		river = std::move(sr);
	}
	for (int t = 0; t < W * H; t++) {
		const float len = std::sqrt(dirX[t] * dirX[t] + dirZ[t] * dirZ[t]);
		speed[t] = std::min(len, 1.0f);
		if (len > 1e-4f) {
			dirX[t] /= len;
			dirZ[t] /= len;
		}
	}
	// never uphill: where the water's own surface falls (a sloped river's surface, or the steps
	// down to a lower water tile beside it), the flow runs down it. The way to a narrow body's
	// widest part and the smoothing across its levels had turned the water above a cascade back
	// up the stream (the user's play test 5 of 17.9, 2026-11-29: "water still seems visually to
	// flow upstream before a water cascade")
	for (int t = 0; t < W * H; t++) {
		if (body[t] < 0)
			continue;
		const int x = t % W, z = t / W;
		// The way down, tile to tile, never back (the user, play test 7 of 17.9, 2026-11-29: "The
		// river/stream flow goes from one water tile to the next in a succession. And it can never
		// reverse direction and flow against its path"): on a sloped river its surface's way down
		// (over the tile and the sloped tiles round it, so a bend's tilt towards a bank does not
		// turn it across), on stepped water the steps down to lower water beside it. A designed
		// waterway's path (within its width and two tiles beside it) gives the way where it runs
		// down that too, following its bends; level water takes the path's way as it is.
		float wayX = 0, wayZ = 0;
		bool onWay = false;
		if (design) {
			const char c = design->at(x, z);
			if (c == WaterDesign::AUTO || c == WaterDesign::RIVER) {
				const float px = (x - terrain->edge + 0.5f) * 5.0f, pz = (z - terrain->edge + 0.5f) * 5.0f;
				float best = 1e30f;
				for (const auto& way : design->waterways)
					for (size_t i = 0; i + 1 < way.points.size(); i++) {
						const float ax = way.points[i].x, az = way.points[i].z, sx = way.points[i + 1].x - ax, sz = way.points[i + 1].z - az;
						const float len2 = sx * sx + sz * sz;
						if (len2 < 1e-6f)
							continue;
						const float u = std::clamp(((px - ax) * sx + (pz - az) * sz) / len2, 0.0f, 1.0f);
						const float dx = px - (ax + sx * u), dz = pz - (az + sz * u), d = dx * dx + dz * dz;
						const float reach = way.width + 10.0f;
						if (d < best && d <= reach * reach) {
							best = d;
							const float len = std::sqrt(len2);
							wayX = sx / len;
							wayZ = sz / len;
							onWay = true;
						}
					}
			}
		}
		auto slopedDown = [&](int ax, int az, float& sx, float& sz) {
			const TerrainTile* a = terrain->getTile(ax, az);
			if (!a || !a->slopedWater)
				return false;
			const float s00 = terrain->slopedSurfaceAt(ax, az), s10 = terrain->slopedSurfaceAt(ax + 1, az);
			const float s01 = terrain->slopedSurfaceAt(ax, az + 1), s11 = terrain->slopedSurfaceAt(ax + 1, az + 1);
			if (s00 == Terrain::NO_SLOPED_SURFACE || s10 == Terrain::NO_SLOPED_SURFACE || s01 == Terrain::NO_SLOPED_SURFACE || s11 == Terrain::NO_SLOPED_SURFACE)
				return false;
			sx = ((s00 + s01) - (s10 + s11)) * 0.5f; // downhill
			sz = ((s00 + s10) - (s01 + s11)) * 0.5f;
			return true;
		};
		float gx = 0, gz = 0;
		if (terrain->getTile(x, z)->slopedWater)
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					float sx, sz;
					if (slopedDown(x + dx, z + dz, sx, sz)) {
						gx += sx * (dx == 0 && dz == 0 ? 2.0f : 1.0f);
						gz += sz * (dx == 0 && dz == 0 ? 2.0f : 1.0f);
					}
				}
		if (gx * gx + gz * gz < 0.02f * 0.02f) {
			// the steps down to lower water round it, in the same body
			gx = gz = 0;
			for (int k = 0; k < 8; k++) {
				const int ax = x + nx[k], az = z + nz[k];
				if (!isWater(ax, az) || body[az * W + ax] != body[t])
					continue;
				const float drop = level(t) - level(az * W + ax);
				if (drop <= 0.02f)
					continue;
				const float inv = k < 4 ? 1.0f : 0.70711f;
				gx += nx[k] * inv * drop;
				gz += nz[k] * inv * drop;
			}
		}
		const float g = std::sqrt(gx * gx + gz * gz);
		if (g < 0.02f) {
			// level water: the path's way where it has one, else as found
			if (onWay) {
				dirX[t] = wayX;
				dirZ[t] = wayZ;
				speed[t] = std::max(speed[t], 0.5f);
			}
			continue;
		}
		gx /= g;
		gz /= g;
		if (onWay && wayX * gx + wayZ * gz > 0.3f) {
			dirX[t] = wayX; // the path, running down the water (within 70 degrees)
			dirZ[t] = wayZ;
		}
		else if (dirX[t] * gx + dirZ[t] * gz < 0.9f) {
			dirX[t] = gx; // straight down the water (the way found was off it by more than 25 degrees)
			dirZ[t] = gz;
		}
		speed[t] = std::max(speed[t], 0.5f);
	}
	for (int t = 0; t < W * H; t++) {
		out[t * 4] = (uint8_t)std::clamp(dirX[t] * 127.5f + 128.0f, 0.0f, 255.0f);
		out[t * 4 + 1] = (uint8_t)std::clamp(dirZ[t] * 127.5f + 128.0f, 0.0f, 255.0f);
		out[t * 4 + 2] = (uint8_t)std::clamp(speed[t] * 255.0f, 0.0f, 255.0f);
		out[t * 4 + 3] = (uint8_t)std::clamp(river[t] * 255.0f, 0.0f, 255.0f);
	}
	printf("Water flow: %d bodies of water, %d flowing; open water: %d seas, %d lakes; %d tiles as designed\n", numBodies, flowing, seas, lakes, designed);
	// debugging: "WKB_DUMP_FLOW=<file>" writes the flow map as a PPM (direction in red/green,
	// speed in blue) and the water tiles (body, level, depth, shore distance, river) as text beside it
	if (const char* dump = getenv("WKB_DUMP_FLOW")) {
		if (FILE* f = fopen(dump, "wb")) {
			fprintf(f, "P6\n%d %d\n255\n", W, H);
			for (int t = 0; t < W * H; t++)
				fwrite(&out[t * 4], 1, 3, f);
			fclose(f);
		}
		if (FILE* f = fopen((std::string(dump) + ".txt").c_str(), "w")) {
			for (int t = 0; t < W * H; t++)
				if (body[t] >= 0)
					fprintf(f, "%d %d %d %.2f %.2f %d %.2f\n", t % W, t / W, body[t], level(t), depth(t), shore[t], river[t]);
			fclose(f);
		}
	}
	return out;
}
