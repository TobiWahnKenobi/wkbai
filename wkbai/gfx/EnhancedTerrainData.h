// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <algorithm>
#include <cmath>

#include "renderer.h"
#include "../util/vecmat.h"
#include "bitmap.h"
#include <cstdint>
#include <map>
#include <string>
#include <vector>

struct Terrain;
struct TerrainTexture;
struct TextureCache;

// CPU-side data of the enhanced terrain renderer (shared with the former D3D11 version).

// Terrain vertex: normal, tangent and bitangent packed as R10G10B10A2 (n * 0.5 + 0.5); the
// normal's 2-bit alpha is 3 inside the playable area and 0 on the map edge (drawn darker).
struct EnhancedTerrainVertex {
	Vector3 pos;
	uint32_t normal, tangent, bitangent;
	float u, v;
};

struct EnhancedTerrainTexture {
	texture diffuseMap;
	// the shader's own layout (x along the atlas' u, y up, z along v), from the game's normal or
	// bump map; or an override pack's <atlas>_normal (nativeNormal: tangent space, +z out, as
	// the models': x along u, y along v)
	texture normalMap;
	bool nativeNormal = false;
	// override packs: <atlas>_orm (occlusion, roughness, metalness) and <atlas>_height (the relief
	// for parallax occlusion mapping: 1 the surface, 0 TERRAIN_POM_RANGE below); nullptr without
	// (the renderer's defaults: no PBR terms, no relief)
	texture ormMap = nullptr;
	texture heightMap = nullptr;
};

// How deep the terrain's parallax relief goes (world units; a tile is 5): a height map's 0
static constexpr float TERRAIN_POM_RANGE = 0.12f;

// The override pack's map beside a terrain atlas: <atlas without extension><suffix> with .png,
// .tga, .dds or .ktx2 (the models' convention), or "" without one
std::string TerrainOverrideMap(TextureCache* texcache, const std::string& atlasFile, const char* suffix);

// Diffuse and normal map of every terrain texture. Warrior Kings has normal maps; Battles has
// bump (height) maps, which are turned into normal maps here; an override pack's <atlas>_normal
// takes their place, and its <atlas>_orm and <atlas>_height are loaded too.
void LoadEnhancedTerrainTextures(Terrain* terrain, TextureCache* texcache, std::map<TerrainTexture*, EnhancedTerrainTexture>& textures);

// Four vertices per tile, for the whole map, tile (x, z) at 4 * (z * width + x); after them,
// with donors, four more per donor (at 4 * (width * height + i)): the tile's corners with its
// donor tile's picture (TileDonor)
struct TileDonor;
std::vector<EnhancedTerrainVertex> BuildEnhancedTerrainVertices(Terrain* terrain, const std::vector<TileDonor>* donors = nullptr);
// The donors' vertices alone (the four per donor above)
void BuildEnhancedDonorVertices(Terrain* terrain, const std::vector<TileDonor>& donors, std::vector<EnhancedTerrainVertex>& out);

// wkbai's own maps (Terrain::adaptiveDiagonals): a cliff tile's flat half (Terrain::flatHalf) is
// drawn with the ground picture of the level tile next to it across that half's sides, the
// plateau's or the valley floor's, rather than the cliff's: the picture's border then follows the
// cliff's drawn diagonal too, not the tiles' staircase. Per such tile: its index (z * width + x),
// its flat half (0 or 1 of its corner list) and the tile whose picture it takes.
struct TileDonor {
	int tile = 0, half = 0, donor = 0;
	bool operator==(const TileDonor& o) const { return tile == o.tile && half == o.half && donor == o.donor; }
};
std::vector<TileDonor> FindTileDonors(const Terrain* terrain);
// The same for the tiles x0-x1, z0-z1 only (inclusive), row by row: a few tiles changed
void BuildEnhancedTerrainTiles(Terrain* terrain, int x0, int z0, int x1, int z1, std::vector<EnhancedTerrainVertex>& out);

// Grass (RenderSettings::grass): short blades scattered over a tile where its picture is green,
// coloured from the picture under them (with the tile's turn and flips), on gentle dry ground
struct GrassBlade {
	float x, y, z;     // root, in world units
	uint32_t colour;   // RGB8, R in the low byte; A: a random 0-255, drawn while below the density
	float yaw, height; // the direction it leans in (radians), its height in world units
};
struct TerrainGrassBuilder {
	std::map<std::string, Bitmap> atlases; // the tile pictures, by texture file
	static constexpr float MAX_DENSITY = 24.0f; // blades per square unit at the density slider's top
	// the blades are built in steps of 6 per square unit, at least the density in use: the
	// density slider then draws a share of them (rebuilt when it goes above)
	static float BuildDensity(float density) { return std::clamp(std::ceil(density / 6.0f - 1e-3f) * 6.0f, 6.0f, MAX_DENSITY); }
	// adds tile (x, z)'s blades, about density per square unit
	void addTile(Terrain* terrain, int x, int z, float density, std::vector<GrassBlade>& out);

	// Each tile's grass share (the part of its picture green enough for blades; 0 on water,
	// steep or bare ground) and its grass's mean colour, worked out once per tile. A blade's
	// chance follows these shares blended between the neighbouring tiles' centres at a
	// noise-shifted point, so dense grass thins out across the tile edge into sparser ground
	// instead of stopping at it (the play test of 2026-11-15); inside even ground each tile
	// keeps its own picture's patches, as before.
	// The blades' colour is the ground's own under them, as its mip shows it from a few metres
	// off: the picture's mean over each quarter of the tile (ground, 4 x 4 cells of all its
	// texels, grass or not; RGB8), blended between the cells' centres across the tile edges,
	// with only a little shade of its own per blade. The picture's single grass texels had made
	// the blades a dark olive over a bright yellow-green ground (the 17.9 play test of 2026-11-28).
	struct TileShare { float share = 0, r = 0, g = 0, b = 0; bool hasGround = false; uint8_t ground[4][4][3] = {}; };
	std::vector<TileShare> shares;
	std::vector<uint8_t> shareDone;
	const TileShare& tileShare(Terrain* terrain, int x, int z);
	// the tile's picture (nullptr where it gets no blades: water, no texture, steep ground)
	const Bitmap* grassPicture(Terrain* terrain, int x, int z);
	// the ground's mean colour at (gx, gz) in tiles, the quarter-tile cells blended between their
	// centres (tile (x, z)'s own cell where the neighbours have no picture)
	void groundColour(Terrain* terrain, int x, int z, float gx, float gz, float& r, float& g, float& b);
};

// The water's flow (RenderSettings::waterFlow), one RGBA8 texel per tile ((x, z) at
// z * width + x): the direction it flows in (x, z as r, g; n * 0.5 + 0.5), its speed (b, 0-1)
// and how much it is a river (a: 1 a river, 0 wide water). In each body of water (connected
// water tiles), its wide water is what lies more than a third of its widest point from the
// shore (6-30 tiles): a sea, a lake. Rivers are its narrow water beyond the wide water's coastal
// band; they flow from their narrow parts into the wide water, faster where narrower. Wide water
// flows towards its shore (waves rolling in), except off a river's mouth, where the river's
// water carries on out into it. A body narrow all through flows towards its widest part.
// sea (if given) gets one byte per tile: 255 in the open water of a sea, 0 elsewhere. A sea is
// wide water that reaches the map's edge; wide water enclosed by land is a lake, also when a
// river joins it to the sea (the wide water is grouped apart from the rivers).
std::vector<uint8_t> BuildWaterFlow(Terrain* terrain, std::vector<uint8_t>* sea = nullptr);
// The water design's current per tile (WaterDesign::designedSpeed, its waterways' speed and
// speeds): one byte a tile, m/s x 20 (0.05 steps to 12.75), 0 where none is set; spread one tile
// onto the land beside it, so the river's edge doesn't fall back to the width's current. The river
// shader's current takes it (the rapids map's g) instead of the one by the river's width.
std::vector<uint8_t> BuildDesignedCurrent(const Terrain* terrain);

// How much each of the water design's sea regions (WaterDesign::seas, at most 8) drives the waves
// at each tile: 8 bytes per tile (z * width + x), the regions' shares in 255ths, summing to 255
// (or 0 away from any sea: the first region's waves, as on lakes). A tile of the sea is in the
// region the design paints it with, else in the first; the shares are the regions' part of the
// sea tiles within WAVE_BLEND_TILES, so that where regions meet their waves cross-fade.
constexpr int WAVE_BLEND_TILES = 6;
std::vector<uint8_t> BuildWaveRegions(Terrain* terrain, const std::vector<uint8_t>& sea);

// The rivers' own coordinates (High's river look, from Medium), RIVER_FIELD_RES texels per tile
// edge, four floats per texel ((x, z) at z * width * RES + x): how far downstream the river's
// mouth still is along the channel (world units), how far the nearest bank is, and the way
// downstream (x, z; unit length). The banks are where the water level meets the terrain's smooth
// surface, not the tiles' edges, so the coordinates follow the river's real shape, as a mesh
// laid along it would. Its mouth is where it meets its wide water (the flow map's river share
// falls below a half); a river with none flows towards its widest point. Wide water and land
// get the values of the nearest river texels, a few texels out, so the filtering doesn't mix
// in nonsense at the shore.
constexpr int RIVER_FIELD_RES = 4;
// when this file was built (MapDataCache.h: the cached water maps' code)
const char* EnhancedTerrainDataBuildTime();
// halfWidth (if given) gets the river's half width at each texel (world units; the widest
// bank distance nearby, carried across and along the channel with a slope of 0.15).
std::vector<float> BuildRiverField(Terrain* terrain, const std::vector<uint8_t>& flow, std::vector<float>* halfWidth = nullptr);
