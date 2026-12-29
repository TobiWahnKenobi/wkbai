// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include <cmath>
#include <map>
#include <utility>
#include <vector>
#include <string>
#include "util/vecmat.h"
#include "TrnTextureDb.h"
#include "util/DynArray.h"
#include "WaterDesign.h"
#include <filesystem>
#include <memory>

struct BitReader
{
	uint8_t *bytepos;
	unsigned int bitpos;
	// the data's end (nullptr: none): past it reads 0 and sets overrun (a damaged file's counts)
	const uint8_t* end = nullptr;
	bool overrun = false;

	int readbit()
	{
		int a;
		if(bitpos >= 8) {bitpos = 0; bytepos++;}
		if (end && bytepos >= end) { overrun = true; bitpos++; return 0; }
		a = ((*bytepos) & (1<<bitpos))?1:0;
		bitpos++;
		return a;
	}
	int readnb(int b)
	{
		int a = 0;
		for(int i = 0; i < b; i++)
			a |= readbit() << i;
		return a;
	}

	BitReader(void *data, const void* end = nullptr) : bytepos((uint8_t*)data), bitpos(0), end((const uint8_t*)end) {}
};

struct TerrainTexture;
struct TideMap;
struct FogMap;

struct TerrainTile {
	TerrainTexture *texture;
	unsigned int rot : 2, xflip : 1, zflip : 1;
	unsigned int x, z;
	float waterLevel = -1.0f; bool fullOfWater = false;
	// under a sloped river (Terrain::applySlopedWater): its surface is Terrain::slopedSurface at
	// the tile's corners, waterLevel their mean
	bool slopedWater = false;
	//unsigned int lakeId; // when removing lake, do a full autofill again.
};

// the lowest terrain vertex of the map last loaded (Terrain::readFromFile)
extern float g_lowestTerrainHeight;
// when terrain.cpp was built (MapDataCache.h: the cached water maps' code)
const char* TerrainBuildTime();

inline uint32_t g_terrainInstances = 0;

// A map's own far land (a wkbai map folder's farland.png, kept with its cache as <map>.farland):
// heights on a coarse grid round the map that Extend map takes instead of generating them (the
// real land round a map made from elevation data). Positions in the whole map's world units (tile 0
// at 0, x east, z north); row 0 is the south edge.
struct StoredFarLand {
	float x0 = 0, z0 = 0, cell = 40;
	int w = 0, h = 0;
	float seaLevel = -1e30f;
	std::vector<float> v;
	// the height at a place; weight: 1 inside, falling to 0 over the store's outer tenth (where the
	// generated land takes over), 0 off it
	float sample(float wx, float wz, float& weight) const;
};

struct Terrain
{
	typedef TerrainTile Tile;

	int width, height, edge;
	float scale;
	uint32_t fogColor, sunColor;
	Vector3 sunVector;
	std::wstring texDbPath, skyTextureDirectory, filePath;
	std::vector<Vector3> lakes;
	// the map's file (as readFromFile got it), and its water design (<map>.water, WaterDesign.h;
	// null: none, everything found automatically)
	std::string mapFile;
	std::shared_ptr<WaterDesign> waterDesign;
	// the map's own far land (<map>.farland beside the BCM; null: none, Extend map generates it)
	std::shared_ptr<StoredFarLand> farLand;
	static std::shared_ptr<StoredFarLand> readFarLand(const std::string& path);
	static bool writeFarLand(const std::filesystem::path& path, const StoredFarLand& f);
	// the texture translation (.lttt) readBCM applies: empty, the one named after the BCM
	// (Maps\Map_Textures\<name>.lttt); "-" none. A wkbai map folder's (MapFolder.h) names its own.
	std::string ltttPath;

	TerrainTextureDatabase texDb;
	// wkbai's Extend map (ExtendMap.h): this terrain is a client-only, bigger copy of a map for the
	// terrain renderer, with extendedTiles more tiles on each side (0: a map itself) and the map's
	// texture database (sharedTexDb: the copy has none of its own; textures() gives the one in use)
	int extendedTiles = 0;
	const TerrainTextureDatabase* sharedTexDb = nullptr;
	const TerrainTextureDatabase& textures() const { return sharedTexDb ? *sharedTexDb : texDb; }
	DynArray<uint8_t> vertices;
	Tile *tiles;

	// Minimap image of the playable area (row 0 = north edge), RGBA; empty if the map has none
	std::vector<uint8_t> minimapRGBA;
	int minimapWidth = 0, minimapHeight = 0;
	// A 128 x 128 RGB minimap of the playable area drawn from the terrain, as the BCM's: each
	// tile's texture's mean colour, lit by the sun on its slope, water tinted. flipX/flipZ: the
	// orientation (test 33 found the BCM's by comparing with the maps' own minimaps).
	std::vector<uint8_t> drawMinimap(bool flipX = false, bool flipZ = true) const;

	std::pair<int, int> getNumPlayableTiles() const { return { width - 2 * edge, height - 2 * edge }; }
	std::pair<float, float> getPlayableArea() const { return { 5.0f * (width - 2 * edge), 5.0f * (height - 2 * edge) }; }

	inline float getVertex(int x, int z) const
	{
		return heightSteps(z * (width + 1) + x) * scale;
	}
	// The heights the terrain is drawn with where it is tessellated (getSmoothHeight, the
	// renderer's height texture): the vertices, smoothed along the water's banks by the renderer
	// (SmoothDrawnBanks), only to be drawn; the game's own stay getVertex. Empty: as they are.
	mutable std::vector<float> drawnVertices;
	inline float getDrawnVertex(int x, int z) const
	{
		return drawnVertices.size() == (size_t)(width + 1) * (height + 1) ? drawnVertices[(size_t)z * (width + 1) + x] : getVertex(x, z);
	}
	// a vertex's height in steps, with its fraction (wkbai maps: finer than the BCM's whole steps)
	inline float heightSteps(int i) const
	{
		return heightFraction.empty() ? (float)vertices[i] : vertices[i] + heightFraction[i] * (1.0f / 256.0f);
	}
	void setHeightSteps(int i, float steps);
	// The vertices the game has levelled under buildings (Server::levelTerrainUnder), with their
	// heights as the map was read. While an AsRead is there, those are the terrain's again: the
	// flood land, the currents and the tides are worked out from the map as it was made, so that a
	// loaded game, whose ground is levelled from its start, has the same as the one that was saved.
	std::map<int, float> levelledFrom;
	struct AsRead {
		Terrain* t;
		std::vector<std::pair<int, float>> now;
		explicit AsRead(Terrain* t);
		~AsRead();
		AsRead(const AsRead&) = delete;
		AsRead& operator=(const AsRead&) = delete;
	private:
		void set(int i, float steps);
	};
	// For the path finding's cached blocked tiles (MovementController): setHeightSteps logs each
	// vertex it sets; a change the log doesn't follow (the map editor's heights, the water, the
	// textures) bumps revision, and everything is looked at again. instanceId tells terrains apart.
	std::vector<int> changedVertices;
	uint32_t revision = 0;
	uint32_t instanceId = ++g_terrainInstances;
	// per vertex, the fraction of a step above `vertices` in 256ths; empty: none (as every BCM)
	std::vector<uint8_t> heightFraction;
	// <map>.wkbmap, what the BCM can't hold: finer heights, more than 63 lakes
	void readMapExtras(const char* filename);
	bool needsMapExtras() const;
	bool writeMapExtras(const std::filesystem::path& path) const;

	float getHeight(float x, float z) const;
	// the smooth surface the tessellated terrain is drawn with: a Catmull-Rom spline through the
	// drawn vertex heights (getDrawnVertex; exact at them), as the terrain renderer's SmoothHeight; with
	// adaptiveDiagonals, drawn towards the tiles' flat triangles where a tile has a corner cut
	// (cornerCutWeight)
	float getSmoothHeight(float x, float z) const;
	// wkbai's own maps (a .wkbai folder that isn't an imported original; map.json heights.split
	// "auto" or "fixed" decides): each tile drawn as two triangles cut along the diagonal whose
	// corners differ least, so that a cliff running across the grid's diagonal is drawn as a
	// straight edge instead of a staircase of whole tiles. The game follows the drawn triangles
	// too: getHeight is the triangles' height, and the slope test takes the flat half a cut leaves
	// on a cliff's top (TileRise). Originals and imported maps exactly as before.
	bool adaptiveDiagonals = false;
	// the tile (x, z) drawn cut from corner (x, z) to (x + 1, z + 1) (else from (x + 1, z) to (x, z + 1))
	bool tileCut02(int x, int z) const;
	// the same for a tile's corner heights a (x, z), b (x + 1, z), c (x + 1, z + 1), d (x, z + 1)
	static bool CutAlong02(float a, float b, float c, float d) { return std::abs(a - c) + 0.05f < std::abs(b - d); }
	// The tile's rise for the slope tests (MAX_GRADIENT: a rise over 5 m x tan of it blocks):
	// its highest corner minus its lowest; with adaptive cuts (adaptiveDiagonals), where the cut
	// leaves the lowest corner alone in one triangle (a cliff's top corner tile), the other
	// triangle's rise: the flat half walkable, as drawn. (Only the half away from the lowest
	// corner: two tiles next to each other that pass then always share a corner within the
	// limit, so a cliff stays a barrier; its foot's flat halves stay blocked.)
	static float TileRise(float a, float b, float c, float d, bool adaptive);
	float tileRise(int x, int z) const {
		return TileRise(getVertex(x, z), getVertex(x + 1, z), getVertex(x + 1, z + 1), getVertex(x, z + 1), adaptiveDiagonals);
	}
	// Which drawn triangle of the tile is the flat half of a cliff tile (a steep tile, its cut
	// leaving the lowest or the highest corner alone, the other triangle nearly level): 0 or 1, the
	// triangle's place in the tile's corner list (0 3 1, 1 3 2; cut 0-2: 0 3 2, 0 2 1), and the
	// corner left out in *apart; -1 none. Drawing (the ground pictures), with adaptiveDiagonals.
	int flatHalf(int x, int z, int* apart = nullptr) const;
	// 0-1 at a point of the vertex grid (gx, gz, the edge included): how much the drawn smooth
	// surface keeps to the tiles' flat triangles there; 1 near tiles twisted by a cut corner (a
	// diagonal cliff), 0 on straight cliffs and smooth slopes; bilinear over the vertices, so the
	// tessellated surface has no cracks. 0 without adaptiveDiagonals.
	float cornerCutWeight(float gx, float gz) const;
	// the same at a vertex
	float cornerCutVertex(int x, int z) const;
	float getHeightEx(float x, float z, bool floatOnWater) const;
	// the rivers and lakes frozen over hard enough to walk on (wkbai's weather): everything
	// stands on the water's surface, as boats do (getHeightEx)
	bool waterFrozen = false;
	// with it, the open sea (seaTiles 1) frozen only out to seaIceReach tiles from its coasts
	// (coastTiles: each tile's distance to the land in quarter tiles; SeaIceReach, SeaIceEdge,
	// PrepareSeaIce in Environment.h); per tile in row order, empty: all the water freezes
	std::vector<uint8_t> seaTiles, coastTiles;
	float seaIceReach = 0.0f;
	// what the map gives each kind of fog, by 20 m blocks (FogKinds.h, PrepareFogMap; null: not asked for yet)
	std::shared_ptr<const FogMap> fogMap;
	// ebb and tide (Tide.h; the lobby's "tides"): the map of the tidal water and its regions'
	// shapes now (the server's once a game second, a client's every frame; null: no tide, the sea
	// at the map's level as always). The water's surface on a tidal tile (waterSurfaceAt, the
	// boats' heights) and its depth for the path finding (MovementController::isTerrainBlocked)
	// are lower by tideOffset.
	std::shared_ptr<const TideMap> tide;
	float tideShape[8] = {};
	// a tile's level below the map's water now (full tile coordinates; metres, 0 .. -3)
	float tideOffset(int tx, int tz) const;
	// whether a tile's water (full tile coordinates) is frozen over
	bool frozenAt(int tx, int tz) const;
	// holes in the ice that artillery broke (ServerEnvironment::iceStruck, the server's; the
	// clients get them by NETCLIMSG_ICE_HOLES): each a disc (playable world coordinates) open
	// out to radius (refreezing, it shrinks), and the widest it was (the new ice drawn thinner
	// out to there). A tile whose centre lies inside a hole's radius (and the tile its centre is
	// on, while it is at least ICE_HOLE_MIN wide) is open water: not frozenAt, so the units
	// standing on it fall in, the path finding goes round it, boats in it are free.
	struct IceHole { float x = 0, z = 0, radius = 0, widest = 0; };
	static constexpr float ICE_HOLE_MIN = 0.6f;
	std::vector<IceHole> iceHoles;
	std::vector<uint8_t> iceOpen; // per tile (full coordinates, row order), 1: open; empty: none
	// the holes set (and the open tiles worked out again); true when the open tiles changed
	// (then revision is bumped: the path finding's cached tiles are looked at again)
	bool setIceHoles(const std::vector<IceHole>& holes);
	bool iceOpenAt(int tx, int tz) const { return !iceOpen.empty() && tx >= 0 && tz >= 0 && tx < width && tz < height && iceOpen[(size_t)tz * width + tx]; }

	Vector3 getNormal(int x, int z) const;

	const Tile* getTile(int tx, int tz) const { return (tx >= 0 && tx < width && tz >= 0 && tz < height) ? &tiles[tz * width + tx] : nullptr; }
	const Tile* getPlayableTile(int tx, int tz) const { return getTile(tx + edge, tz + edge); }

	void freeArrays() {
		vertices.resize(0);
		if (tiles) delete[] tiles;
	}

	void createEmpty(int newWidth, int newHeight);

	static int GetMaxBits(int x);

	void readFromFile(const char* filename);
	void readBCM(const char *filename);
	// The BCM as read, for the map editor: writeBCM writes that file again with the current tiles
	// and heights (everything else unchanged). Its texture group and id tables, where they start
	// (bits from the file's start), the (group, id) list after the tiles, and where the heights
	// start; textures painted that the tables lack are appended to them
	std::vector<uint8_t> bcmData;
	uint64_t bcmLakesBitOffset = 0, bcmTablesBitOffset = 0, bcmHeightBitOffset = 0;
	size_t bcmMinimapOffset = 0; // the 128 x 128 RGB minimap's first byte
	std::vector<uint8_t> lakeExtraBits; // per lake, the 2 bits after its point (unknown; 0 for new lakes)
	std::vector<TerrainTextureGroup*> bcmGroups;
	std::vector<int> bcmIds;
	uint32_t bcmExtraConstant = 0x62;
	std::vector<std::pair<TerrainTextureGroup*, int>> bcmExtra;
	Tile* getTileMutable(int tx, int tz) { return (tx >= 0 && tx < width && tz >= 0 && tz < height) ? &tiles[tz * width + tx] : nullptr; }
	// newMinimap: the minimap drawn again from the terrain (the map editor), else as read
	bool writeBCM(const std::filesystem::path& path, bool newMinimap = false) const;
	// a new map of another size: playable tiles (plus this map's edge on each side), flat at
	// height steps, one texture, no lakes; header (texture database, scale, sun, fog, sky) as this
	// map's, the minimap one colour (this map's minimap's mean)
	bool writeBlankBCM(const std::filesystem::path& path, int playableWidth, int playableHeight, const TerrainTexture* texture, uint8_t heightSteps) const;
	void readSNR(const char* filename);
	void readTRN(const char* filename);

	void floodfillWater();
	// the water again from the lakes (the map editor added, moved or removed one)
	void refillWater();

	// wkbai's sloped rivers (WaterDesign::Waterway::levels): the water design's sloped waterways
	// laid over the level water (floodfillWater does it after the lakes; readFromFile again once
	// the design is read). Per vertex the sloped surface's height (NO_SLOPED_SURFACE: none), and
	// per tile under it slopedWater, fullOfWater and waterLevel (the mean of its corners). A lake
	// or the sea keeps its own tiles where its level is as high: a river runs into it at its level,
	// and its points out on a lake take the lake's level. The rivers are the lakes' outlets: a
	// lake's flood stops where a river's surface drops below its level (floodfillWater).
	static constexpr float NO_SLOPED_SURFACE = -1e30f;
	std::vector<float> slopedSurface;
	// per vertex: how far slopedSurface was lowered there to the ground beyond a course's reach
	// (a stream along a hillside: its corners down the slope; for drawing only, the water fades out
	// toward them)
	std::vector<float> slopedCut;
	void applySlopedWater();
	// the sloped courses' surface (slopedSurface) and per tile within them its level (the mean of
	// its corners; NO_SLOPED_SURFACE outside) and the course's half width; toLakes: the courses
	// at the lakes' levels where they are on them (else the design's own levels). Their number.
	int slopedCorridor(bool toLakes, std::vector<float>& tileLevel, std::vector<float>& tileHalf);
	// the sloped surface at a vertex (full coordinates; NO_SLOPED_SURFACE where none)
	float slopedSurfaceAt(int vx, int vz) const
	{
		return (slopedSurface.empty() || vx < 0 || vz < 0 || vx > width || vz > height) ? NO_SLOPED_SURFACE : slopedSurface[(size_t)vz * (width + 1) + vx];
	}
	// the water's surface at a point (world x, z of the playable area) over a water tile: its level,
	// or the sloped river's surface between the tile's corners
	float waterSurfaceAt(float x, float z, const Tile* tile) const;
	// how deep a water tile (full coordinates) is for wading: its level over its lowest corner;
	// on a sloped river the deepest of its corners (its surface there over the ground there)
	float waterDepthAt(int tx, int tz) const;
};
		