// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "terrain.h"
#include "MapFolder.h"
#include "Environment.h"
#include "Tide.h"
#include "file.h"
#include "platform.h"
#include "util/util.h"
#include "util/DetMath.h"
#include "util/GSFileParser.h"
#include "util/StriCompare.h"
#include "gfx/bitmap.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <set>
#include <array>
#include <map>
#include <cstring>
#include <fstream>

float Terrain::getHeight(float ipx, float ipy) const {
	//int tx = floorf(x / 5) + edge, tz = floorf(z / 5) + edge;
	//if (tx < 0 || tx >= width || tz < 0 || tz >= height)
	//	return 0.0f;
	//return getVertex(tx, tz);
	float x = edge + ipx / 5.0f, y = edge + ipy / 5.0f;
	// (a NaN to the edge too: a damaged save's read the heights' far outside)
	if (!(x >= 0)) x = 0; if (x >= width) x = width - 0.001f;
	if (!(y >= 0)) y = 0; if (y >= height) y = height - 0.001f;
	float h1 = getVertex((int)x, (int)y), h2 = getVertex((int)x + 1, (int)y);
	float h3 = getVertex((int)x, (int)y + 1), h4 = getVertex((int)x + 1, (int)y + 1);
	int rx = (int)x; int ry = (int)y;
	float qx = x - rx, qy = y - ry;
	float h5 = h1 * (1.0f - qx) + h2 * qx;
	float h6 = h3 * (1.0f - qx) + h4 * qx;
	float hr = h5 * (1.0f - qy) + h6 * qy;
	if (adaptiveDiagonals) {
		// wkbai's own maps: the drawn triangles' height (tileCut02), so that what stands on a cliff's
		// cut corner stands on the ground drawn there (plain products and sums: the same everywhere)
		if (CutAlong02(h1, h2, h4, h3))
			return qx >= qy ? h1 + (h2 - h1) * qx + (h4 - h2) * qy : h1 + (h3 - h1) * qy + (h4 - h3) * qx;
		return qx + qy <= 1.0f ? h1 + (h2 - h1) * qx + (h3 - h1) * qy : h4 + (h3 - h4) * (1.0f - qx) + (h2 - h4) * (1.0f - qy);
	}
	return hr;
}

float Terrain::TileRise(float a, float b, float c, float d, bool adaptive)
{
	const float hi = std::max(std::max(a, b), std::max(c, d)), lo = std::min(std::min(a, b), std::min(c, d));
	if (!adaptive)
		return hi - lo;
	// the lowest corner (the first of equals)
	const float h[4] = { a, b, c, d };
	int low = 0;
	for (int k = 1; k < 4; k++)
		if (h[k] < h[low])
			low = k;
	// left alone by the cut (not on its diagonal): the rise of the triangle without it
	const bool cut02 = CutAlong02(a, b, c, d);
	if (cut02 ? (low == 0 || low == 2) : (low == 1 || low == 3))
		return hi - lo;
	float thi = -1e30f, tlo = 1e30f;
	for (int k = 0; k < 4; k++)
		if (k != low) {
			thi = std::max(thi, h[k]);
			tlo = std::min(tlo, h[k]);
		}
	return thi - tlo;
}

int Terrain::flatHalf(int x, int z, int* apart) const
{
	if (!adaptiveDiagonals)
		return -1;
	const float h[4] = { getVertex(x, z), getVertex(x + 1, z), getVertex(x + 1, z + 1), getVertex(x, z + 1) };
	const float hi = std::max(std::max(h[0], h[1]), std::max(h[2], h[3])), lo = std::min(std::min(h[0], h[1]), std::min(h[2], h[3]));
	if (hi - lo <= 5.0f)
		return -1; // not a cliff tile
	const bool cut02 = CutAlong02(h[0], h[1], h[2], h[3]);
	// the corners off the cut's diagonal, each alone in its triangle: the one far below or above
	// the other three, those three nearly level, is the cliff's; the triangle of the others flat
	const int offs[2] = { cut02 ? 1 : 0, cut02 ? 3 : 2 };
	for (const int e : offs) {
		float thi = -1e30f, tlo = 1e30f;
		for (int k = 0; k < 4; k++)
			if (k != e) {
				thi = std::max(thi, h[k]);
				tlo = std::min(tlo, h[k]);
			}
		if (thi - tlo > std::max(1.0f, 0.25f * (hi - lo)))
			continue;
		if (apart)
			*apart = e;
		// the triangle without corner e: cut 1-3 (0 3 1, 1 3 2): without 2 the first, without 0
		// the second; cut 0-2 (0 3 2, 0 2 1): without 1 the first, without 3 the second
		return cut02 ? (e == 1 ? 0 : 1) : (e == 2 ? 0 : 1);
	}
	return -1;
}

float Terrain::getSmoothHeight(float ipx, float ipz) const
{
	const float gx = edge + ipx / 5.0f, gz = edge + ipz / 5.0f;
	const int ix = (int)std::floor(gx), iz = (int)std::floor(gz);
	const float fx = gx - ix, fz = gz - iz;
	auto at = [&](int x, int z) {
		return getDrawnVertex(std::clamp(x, 0, (int)width), std::clamp(z, 0, (int)height));
	};
	// (kept between its two middle points, as the tessellated terrain's shader: no overshoot at a
	// cliff's edge, the bumps along every cliff top; step 17.9)
	auto spline = [](float a, float b, float c, float d, float t) {
		const float s = 0.5f * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t * t * t);
		return std::clamp(s, std::min(b, c), std::max(b, c));
	};
	float row[4];
	for (int k = -1; k <= 2; k++)
		row[k + 1] = spline(at(ix - 1, iz + k), at(ix, iz + k), at(ix + 1, iz + k), at(ix + 2, iz + k), fx);
	const float smooth = spline(row[0], row[1], row[2], row[3], fz);
	if (!adaptiveDiagonals)
		return smooth;
	const float w = cornerCutWeight(gx, gz);
	if (w <= 0)
		return smooth;
	// the tile's flat triangle under the point, as drawn (tileCut02)
	const int tx = std::clamp(ix, 0, (int)width - 1), tz = std::clamp(iz, 0, (int)height - 1);
	const float u = std::clamp(gx - tx, 0.0f, 1.0f), v = std::clamp(gz - tz, 0.0f, 1.0f);
	const float a = at(tx, tz), b = at(tx + 1, tz), c = at(tx + 1, tz + 1), d = at(tx, tz + 1);
	float flat;
	if (tileCut02(tx, tz))
		flat = u >= v ? a + (b - a) * u + (c - b) * v : a + (d - a) * v + (c - d) * u;
	else
		flat = u + v <= 1 ? a + (b - a) * u + (d - a) * v : c + (d - c) * (1 - u) + (b - c) * (1 - v);
	return smooth + (flat - smooth) * w;
}

bool Terrain::tileCut02(int x, int z) const
{
	if (!adaptiveDiagonals)
		return false;
	// (a margin in CutAlong02, so that near-equal diagonals keep the original's cut)
	return CutAlong02(getVertex(x, z), getVertex(x + 1, z), getVertex(x + 1, z + 1), getVertex(x, z + 1));
}

float Terrain::cornerCutVertex(int x, int z) const
{
	if (!adaptiveDiagonals)
		return 0.0f;
	// the most twisted of the four tiles around the vertex: a + c - b - d is 0 for a flat or
	// evenly sloping tile and for a cliff along one of its sides, the cliff's height for one with a
	// corner cut off
	float w = 0;
	for (int tz = z - 1; tz <= z; tz++)
		for (int tx = x - 1; tx <= x; tx++) {
			if (tx < 0 || tz < 0 || tx >= (int)width || tz >= (int)height)
				continue;
			const float twist = std::abs(getVertex(tx, tz) + getVertex(tx + 1, tz + 1) - getVertex(tx + 1, tz) - getVertex(tx, tz + 1));
			const float t = std::clamp((twist - 1.5f) / 2.5f, 0.0f, 1.0f);
			w = std::max(w, t * t * (3 - 2 * t));
		}
	// Extend map's copy: the map's cliffs only, going over to none over its first 4 tiles beyond
	// the map. Its generated land twists past the threshold on every steep slope (no drawn cliffs
	// there): held to the tiles' flat triangles, the tessellated slopes beyond the map had stood
	// as sawtooth terraces, a staircase on every mountain (the user's play test 10 of 17.9,
	// 2026-12-04). (The game's own map has none: its heights as they were.)
	if (extendedTiles > 0) {
		const int n = extendedTiles;
		const int out = std::max({ n - x, x - ((int)width - n), n - z, z - ((int)height - n), 0 });
		w *= std::clamp(1.0f - out / 4.0f, 0.0f, 1.0f);
	}
	return w;
}

float Terrain::cornerCutWeight(float gx, float gz) const
{
	if (!adaptiveDiagonals)
		return 0.0f;
	gx = std::clamp(gx, 0.0f, (float)width);
	gz = std::clamp(gz, 0.0f, (float)height);
	const int x0 = std::min((int)gx, (int)width - 1), z0 = std::min((int)gz, (int)height - 1);
	const float u = gx - x0, v = gz - z0;
	const float w00 = cornerCutVertex(x0, z0), w10 = cornerCutVertex(x0 + 1, z0), w01 = cornerCutVertex(x0, z0 + 1), w11 = cornerCutVertex(x0 + 1, z0 + 1);
	return (w00 * (1 - u) + w10 * u) * (1 - v) + (w01 * (1 - u) + w11 * u) * v;
}

float Terrain::tideOffset(int tx, int tz) const
{
	return tide ? tide->offset(tx, tz, tideShape) : 0.0f;
}

bool Terrain::frozenAt(int tx, int tz) const
{
	if (!waterFrozen || tx < 0 || tz < 0 || tx >= (int)width || tz >= (int)height)
		return false;
	const size_t i = (size_t)tz * width + tx;
	if (!iceOpen.empty() && iceOpen[i])
		return false; // (a hole broken in it)
	if (seaTiles.size() != (size_t)width * height || coastTiles.size() != seaTiles.size() || !seaTiles[i])
		return true;
	if (seaIceReach <= 0.0f)
		return false;
	const float wx = ((float)(tx - (int)edge) + 0.5f) * 5.0f, wz = ((float)(tz - (int)edge) + 0.5f) * 5.0f;
	return coastTiles[i] / 4.0f + SeaIceEdge(wx, wz, seaIceReach) <= seaIceReach;
}

bool Terrain::setIceHoles(const std::vector<IceHole>& holes)
{
	iceHoles = holes;
	std::vector<uint8_t> open;
	bool any = false;
	for (const IceHole& h : holes) {
		if (h.radius < ICE_HOLE_MIN)
			continue;
		if (!any)
			open.assign((size_t)width * height, 0);
		any = true;
		// (playable world coordinates: tile tx's centre at (tx - edge + 0.5) * 5)
		const int x0 = (int)std::floor((h.x - h.radius) / 5.0f) + edge, x1 = (int)std::floor((h.x + h.radius) / 5.0f) + edge;
		const int z0 = (int)std::floor((h.z - h.radius) / 5.0f) + edge, z1 = (int)std::floor((h.z + h.radius) / 5.0f) + edge;
		const int cx = (int)std::floor(h.x / 5.0f) + edge, cz = (int)std::floor(h.z / 5.0f) + edge;
		for (int tz = std::max(z0, 0); tz <= std::min(z1, height - 1); tz++)
			for (int tx = std::max(x0, 0); tx <= std::min(x1, width - 1); tx++) {
				const float dx = ((float)(tx - edge) + 0.5f) * 5.0f - h.x, dz = ((float)(tz - edge) + 0.5f) * 5.0f - h.z;
				if ((tx == cx && tz == cz) || dx * dx + dz * dz <= h.radius * h.radius)
					open[(size_t)tz * width + tx] = 1;
			}
	}
	if (open == iceOpen)
		return false;
	iceOpen.swap(open);
	revision++;
	return true;
}

float Terrain::getHeightEx(float x, float z, bool floatOnWater) const
{
	float h = getHeight(x, z);
	if (floatOnWater || waterFrozen) {
		int ix = (int)(edge + x / 5.0f);
		int iz = (int)(edge + z / 5.0f);
		if (ix >= 0 && ix < width && iz >= 0 && iz < height && (floatOnWater || frozenAt(ix, iz))) {
			if (const Tile* tile = getTile(ix, iz)) {
				if (tile->fullOfWater) {
					const float level = waterSurfaceAt(x, z, tile);
					if (level > h)
						h = level;
				}
			}
		}
	}
	return h;
}

Vector3 Terrain::getNormal(int x, int z) const {
	//Vector3 nrm(0,0,0);
	//float h = getVertex(x, z);
	//if (x > 0 && z > 0)
	//	nrm += Vector3(h - getVertex(x - 1, z), 1, h - getVertex(x, z - 1)).normal();
	//if (x < width && z > 0)
	//	nrm += Vector3(h - getVertex(x + 1, z), 1, h - getVertex(x, z - 1)).normal();
	//if (x < width && z < height)
	//	nrm += Vector3(h - getVertex(x + 1, z), 1, h - getVertex(x, z + 1)).normal();
	//if (x > 0 && z < height)
	//	nrm += Vector3(h - getVertex(x - 1, z), 1, h - getVertex(x, z + 1)).normal();
	//return nrm.normal();
	Vector3 nrm(0, 0, 0);
	float h = getVertex(x, z);

	float a, b, c, d;
	if (z > 0)		a = getVertex(x, z - 1) - h;
	if (x > 0)		b = getVertex(x - 1, z) - h;
	if (z < height)	c = getVertex(x, z + 1) - h;
	if (x < width)	d = getVertex(x + 1, z) - h;

	if (x > 0 && z > 0)				nrm += Vector3(b , 5,  a);
	if (x > 0 && z < height)		nrm += Vector3(b , 5, -c);
	if (x < width && z < height)	nrm += Vector3(-d, 5, -c);
	if (x < width && z > 0)			nrm += Vector3(-d, 5,  a);
	return nrm.normal();

}

void Terrain::createEmpty(int newWidth, int newHeight) {
	width = newWidth; height = newHeight; edge = 0;
	scale = 1.0f;
	fogColor = 0x9FC5E6;
	sunColor = -1;
	sunVector = Vector3(1, 1, 1);
}

int Terrain::GetMaxBits(int x)
{
	for (int i = 1; i < 32; i++)
		if ((1 << i) > x) // > sign (not >=) intentional!
			return i;
	//assert(0 & (int)"no max bits found");
	return 0;
}

void Terrain::readFromFile(const char* filename)
{
	// a wkbai map folder (MapFolder.h): its cache (compiled first when stale), a BCM with its
	// .wkbmap and .water beside it, and the folder's texture translation
	std::string loadFrom = filename;
	if (MapFolder::IsMapPath(filename)) {
		loadFrom = MapFolder::TerrainFileOf(filename);
		if (loadFrom.empty())
			ferr("The map folder \"%s\" could not be found or compiled (its build\\report.json says why).", filename);
		const std::string translation = MapFolder::TranslationOf(MapFolder::Resolve(filename));
		ltttPath = translation.empty() ? "-" : translation;
	}
	// wkbai's own maps: tiles cut along the diagonal that fits (drawing only); originals as they were
	adaptiveDiagonals = MapFolder::IsMapPath(filename) && MapFolder::AdaptiveDiagonalsOf(MapFolder::Resolve(filename));
	const char* ext = strrchr(loadFrom.c_str(), '.');
	if (!StrCICompare(ext, ".bcm"))
		readBCM(loadFrom.c_str());
	else
		readSNR(loadFrom.c_str());
	// the map's file (its regions are kept by its name: MapRegions)
	filePath = PathFromUtf8(filename).wstring();
	mapFile = filename;
	printf("Map: %s (%d x %d tiles)\n", filename, width, height);
	// the map's water design, if it has one
	waterDesign.reset();
	auto design = std::make_shared<WaterDesign>();
	std::string error;
	if (!design->load(loadFrom, error))
		printf("WARNING: %s\n", error.c_str());
	else if (design->width == width && design->height == height) {
		waterDesign = design;
		printf("Water design: %s (%zu sea regions, %zu waterways, %zu waterfalls)\n", WaterDesign::pathFor(loadFrom).c_str(),
			design->seas.size(), design->waterways.size(), design->waterfalls.size());
		// (the BCM's water was flooded before the design was read: again, its rivers the lakes'
		// outlets)
		if (design->hasSlopedWater())
			refillWater();
	}
	else if (design->width)
		printf("WARNING: %s is for a map of %d x %d tiles, not %d x %d; not used\n", WaterDesign::pathFor(loadFrom).c_str(), design->width, design->height, width, height);
	// the lowest vertex, as WKB.exe's terrain keeps it (0x60DD50, +0x30): sight grows with the
	// height above it
	float lowest = std::numeric_limits<float>::max();
	for (int i = 0; i < (width + 1) * (height + 1); i++)
		lowest = std::min(lowest, heightSteps(i) * scale);
	g_lowestTerrainHeight = lowest == std::numeric_limits<float>::max() ? 0.0f : lowest;
}

// (MapDataCache.h: any rebuild of this file counts as a change of the maps worked out from it)
const char* TerrainBuildTime() { return __DATE__ " " __TIME__; }

float g_lowestTerrainHeight = 0.0f;

void Terrain::readBCM(const char * filename) {
	char *fcnt, *fp; int fsize;

	LoadFile(filename, &fcnt, &fsize);
	// A map from another computer (a host's, NetMaps.h) may be damaged or made to harm: every size
	// and index checked, a file that fails refused (as a damaged save game) rather than read past
	const char* fend = fcnt + fsize;
	auto need = [&](size_t bytes) {
		if (!fcnt || fp < fcnt || (size_t)(fend - fp) < bytes)
			ferr("The terrain file \"%s\" is damaged: it ends too soon.", filename);
	};
	fp = fcnt;
	need(12 + 12 + 2);
	fp = fcnt + 12;
	width = *(int32_t*)fp; fp += 4;
	height = *(int32_t*)fp; fp += 4;
	edge = *(int32_t*)fp; fp += 4;
	// (the originals: up to 512 tiles a side, an edge of a few)
	if (width < 1 || height < 1 || width > 4096 || height > 4096 || edge < 0 || 2 * edge >= width || 2 * edge >= height)
		ferr("The terrain file \"%s\" is damaged: a size of %d x %d tiles with an edge of %d.", filename, width, height, edge);
	// the strings: UTF-16 code units, little-endian (as wchar_t only on Windows: its 4 bytes on Linux
	// and macOS took two units each and read past them)
	auto utf16 = [&](uint16_t units) {
		need((size_t)units * 2 + 2);
		std::wstring s(units, L'\0');
		for (uint16_t i = 0; i < units; i++)
			s[i] = (wchar_t)((uint8_t)fp[2 * i] | ((uint8_t)fp[2 * i + 1] << 8));
		fp += units * 2;
		return s;
	};
	uint16_t strs1 = *(uint16_t*)fp / 2; fp += 2;
	texDbPath = utf16(strs1);
	need(4 + 12 + 12 + 12 + 2);
	scale = *(float*)fp; fp += 4;
	if (!(scale > 0.0f && scale < 1000.0f))
		ferr("The terrain file \"%s\" is damaged: a height step of %f.", filename, scale);
	sunColor = (*(uint8_t*)fp << 16) | ((*(uint8_t*)(fp + 4)) << 8) | (*(uint8_t*)(fp + 8)); fp += 12;
	sunVector.x = *(float*)fp; sunVector.y = *(float*)(fp + 4); sunVector.z = *(float*)(fp + 8); fp += 12;
	fogColor = (*(uint8_t*)fp << 16) | ((*(uint8_t*)(fp + 4)) << 8) | (*(uint8_t*)(fp + 8)); fp += 12;
	uint16_t strs2 = *(uint16_t*)fp / 2; fp += 2;
	skyTextureDirectory = utf16(strs2);

	std::string ctexDbPath(texDbPath.begin(), texDbPath.end()); // (each unit as a char, as before)
	texDb.load(ctexDbPath.c_str());
	if (ltttPath != "-")
		texDb.translate((ltttPath.empty() ? texDb.getLTTTPath(filename) : ltttPath).c_str());

	int numVerts = (width + 1)*(height + 1);
	vertices.resize(numVerts);

	// 128x128 RGB minimap of the playable area
	need(0xC000);
	bcmMinimapOffset = (size_t)((const char*)fp - (const char*)fcnt);
	minimapWidth = minimapHeight = 128;
	minimapRGBA.resize(128 * 128 * 4);
	for (int i = 0; i < 128 * 128; i++) {
		minimapRGBA[i * 4 + 0] = (uint8_t)fp[i * 3 + 0];
		minimapRGBA[i * 4 + 1] = (uint8_t)fp[i * 3 + 1];
		minimapRGBA[i * 4 + 2] = (uint8_t)fp[i * 3 + 2];
		minimapRGBA[i * 4 + 3] = 255;
	}

	BitReader br(fp + 0xC000, fend);

	// Lakes
	bcmLakesBitOffset = (uint64_t)(br.bytepos - (uint8_t*)fcnt) * 8 + br.bitpos;
	int mapnlakes = br.readnb(6);
	lakeExtraBits.clear();
	for (int i = 0; i < mapnlakes; i++)
	{
		Vector3 v; int j;
		j = br.readnb(32); v.x = *(float*)&j;
		j = br.readnb(32); v.y = *(float*)&j;
		j = br.readnb(32); v.z = *(float*)&j;
		const uint8_t extra = (uint8_t)br.readnb(2);
		// (a lake at no place: none)
		if (!std::isfinite(v.x) || !std::isfinite(v.y) || !std::isfinite(v.z))
			continue;
		lakeExtraBits.push_back(extra);
		lakes.push_back(std::move(v));
	}

	// Group name table
	bcmTablesBitOffset = (uint64_t)(br.bytepos - (uint8_t*)fcnt) * 8 + br.bitpos;
	int nnames = br.readnb(16);
	TerrainTextureGroup **grptable = new TerrainTextureGroup*[nnames];
	for (int i = 0; i < nnames; i++)
	{
		int n = br.readnb(8);
		char *a = new char[n + 1];
		for (int j = 0; j < n; j++) a[j] = br.readnb(8);
		a[n] = 0;
		const auto git = texDb.groups.find(a);
		grptable[i] = git != texDb.groups.end() ? git->second.get() : nullptr;
		// (a terrain read without wkbai's generated transitions, the skirmish lobby's look at a
		// level for its size and start markers, meets their groups in a wkbai map's file: its
		// tiles keep no picture there, play test 18's crash on opening the lobby)
		if (grptable[i] == nullptr && texDb.withGeneratedTransitions)
			ferr("BCM file uses unknown texture group.");
		delete[] a;
	}

	// ID table
	int nids = br.readnb(16);
	int *idtable = new int[nids];
	for (int i = 0; i < nids; i++)
		idtable[i] = br.readnb(32);

	// Tiles
	tiles = new Tile[width*height];
	Tile *t = tiles;
	int ngrpbits = GetMaxBits(nnames);
	int nidbits = GetMaxBits(nids);
	for (int z = height - 1; z >= 0; z--) {
		t = &tiles[z*width];
		for (int x = 0; x < width; x++)
		{
			int tg = br.readnb(ngrpbits); int ti = br.readnb(nidbits);
			int tr = br.readnb(2); int tx = br.readbit(); int tz = br.readbit();
			if (tg >= nnames || ti >= nids || br.overrun)
				ferr("The terrain file \"%s\" is damaged: its tiles don't match its texture tables.", filename);
			TerrainTextureGroup *g = grptable[tg];
			int id = idtable[ti];
			// (no group: the lobby's read without wkbai's generated transitions, 107dccb; the tile keeps no picture)
			TerrainTexture *tex = nullptr;
			if (g) {
				auto found = g->textures.find(id);
				if (found == g->textures.end() || !found->second)
					ferr("The terrain file \"%s\" uses a texture its group \"%s\" doesn't have (%d).", filename, g->name.c_str(), id);
				tex = found->second.get();
			}
			t->texture = tex;
			t->rot = tr; t->xflip = tx; t->zflip = tz;
			t->x = x; t->z = z;
			t++;
		}
	}
	bcmGroups.assign(grptable, grptable + nnames);
	bcmIds.assign(idtable, idtable + nids);

	// ?
	// (a count read past the end: the loop below would run for ever)
	int nunk = br.readnb(32);
	if (nunk < 0 || br.overrun || (uint64_t)nunk * (ngrpbits + nidbits) > (uint64_t)(fend - (const char*)br.bytepos) * 8)
		ferr("The terrain file \"%s\" is damaged: %d tile kinds listed after its tiles.", filename, nunk);
	bcmExtraConstant = br.readnb(32); // this should return 0x62
	bcmExtra.clear();
	for (int i = 0; i < nunk; i++)
	{
		const int g = br.readnb(ngrpbits), d = br.readnb(nidbits);
		bcmExtra.emplace_back(g < nnames ? grptable[g] : nullptr, d < nids ? idtable[d] : 0);
	}
	delete[] grptable; delete[] idtable;

	// Heightmap (kept with the file's bytes for writeBCM)
	bcmData.assign((uint8_t*)fcnt, (uint8_t*)fcnt + fsize);
	bcmHeightBitOffset = (uint64_t)(br.bytepos - (uint8_t*)fcnt) * 8 + br.bitpos;
	for (int y = 0; y <= height; y++)
		for (int x = 0; x <= width; x++)
			vertices[(height - y) * (width + 1) + x] = (uint8_t)br.readnb(8);
	if (br.overrun)
		ferr("The terrain file \"%s\" is damaged: it ends too soon.", filename);

	free(fcnt);

	// what the original's format can't hold, from <map>.wkbmap next to it (wkbai's map editor)
	std::string extras = filename;
	extras = extras.substr(0, extras.size() - 4) + ".wkbmap";
	if (FileExists(extras.c_str()))
		readMapExtras(extras.c_str());
	// a map folder's far land (MapFolder's cache: map.farland)
	{
		std::string fl = filename;
		fl = fl.substr(0, fl.size() - 4) + ".farland";
		farLand = FileExists(fl.c_str()) ? readFarLand(fl) : nullptr;
	}

	floodfillWater();
}

// <map>.wkbmap: "WKBMAP\0\0", u32 version (1), then chunks of a 4-character tag, a u32 size and
// the data; chunks with other tags are skipped, so later versions can add their own.
//   HFRC: per vertex (rows as `vertices`), the fraction of a height step above it, in 256ths
//   LAKE: u32 count, then per lake f32 x, y, z and u8 the 2 bits the BCM keeps (all of them;
//         the BCM holds at most 63)
static const char MAP_EXTRAS_MAGIC[8] = { 'W', 'K', 'B', 'M', 'A', 'P', 0, 0 };

float StoredFarLand::sample(float wx, float wz, float& weight) const
{
	weight = 0;
	if (w < 2 || h < 2)
		return 0;
	const float fx = (wx - x0) / cell, fz = (wz - z0) / cell;
	if (fx < 0 || fz < 0 || fx > w - 1 || fz > h - 1)
		return 0;
	const int ix = std::min((int)fx, w - 2), iz = std::min((int)fz, h - 2);
	const float tx = fx - ix, tz = fz - iz;
	const float a = v[(size_t)iz * w + ix] + (v[(size_t)iz * w + ix + 1] - v[(size_t)iz * w + ix]) * tx;
	const float b = v[(size_t)(iz + 1) * w + ix] + (v[(size_t)(iz + 1) * w + ix + 1] - v[(size_t)(iz + 1) * w + ix]) * tx;
	// over the outer tenth, fading out
	const float edge = std::min({ fx, fz, (w - 1) - fx, (h - 1) - fz }) / (0.1f * std::min(w, h));
	const float k = std::clamp(edge, 0.0f, 1.0f);
	weight = k * k * (3 - 2 * k);
	return a + (b - a) * tz;
}

// <map>.farland: "WKBFARL\0", u32 version (1), f32 x0, z0, cell, i32 w, h, f32 seaLevel, then w x h f32
std::shared_ptr<StoredFarLand> Terrain::readFarLand(const std::string& path)
{
	char* data = nullptr;
	int size = 0;
	LoadFile(path.c_str(), &data, &size);
	if (!data)
		return nullptr;
	std::shared_ptr<StoredFarLand> f;
	if (size >= 36 && memcmp(data, "WKBFARL", 7) == 0) {
		uint32_t version;
		memcpy(&version, data + 8, 4);
		auto out = std::make_shared<StoredFarLand>();
		memcpy(&out->x0, data + 12, 4);
		memcpy(&out->z0, data + 16, 4);
		memcpy(&out->cell, data + 20, 4);
		memcpy(&out->w, data + 24, 4);
		memcpy(&out->h, data + 28, 4);
		memcpy(&out->seaLevel, data + 32, 4);
		const size_t n = (size_t)std::max(out->w, 0) * std::max(out->h, 0);
		if (version == 1 && out->w > 1 && out->h > 1 && (size_t)size >= 36 + n * 4) {
			out->v.resize(n);
			memcpy(out->v.data(), data + 36, n * 4);
			f = out;
		}
	}
	free(data);
	return f;
}

bool Terrain::writeFarLand(const std::filesystem::path& path, const StoredFarLand& f)
{
	std::string out("WKBFARL\0", 8);
	auto put = [&](const void* p, size_t n) { out.append((const char*)p, n); };
	const uint32_t version = 1;
	put(&version, 4);
	put(&f.x0, 4); put(&f.z0, 4); put(&f.cell, 4);
	put(&f.w, 4); put(&f.h, 4);
	put(&f.seaLevel, 4);
	put(f.v.data(), f.v.size() * 4);
	FILE* file = _wfopen(path.c_str(), L"wb");
	if (!file)
		return false;
	const bool ok = fwrite(out.data(), 1, out.size(), file) == out.size();
	fclose(file);
	return ok;
}

void Terrain::readMapExtras(const char* filename)
{
	char* data; int size;
	LoadFile(filename, &data, &size);
	const uint8_t* p = (const uint8_t*)data;
	const uint8_t* end = p + size;
	if (size < 12 || memcmp(p, MAP_EXTRAS_MAGIC, 8) != 0) {
		printf("WARNING: %s is not a wkbai map file\n", filename);
		free(data);
		return;
	}
	p += 12;
	while (end - p >= 8) {
		char tag[5] = {};
		memcpy(tag, p, 4);
		uint32_t len;
		memcpy(&len, p + 4, 4);
		p += 8;
		if ((size_t)(end - p) < len)
			break;
		if (!strcmp(tag, "HFRC") && len == vertices.size())
			heightFraction.assign(p, p + len);
		else if (!strcmp(tag, "LAKE") && len >= 4) {
			uint32_t n;
			memcpy(&n, p, 4);
			if (len >= 4 + n * 13ull) {
				lakes.clear();
				lakeExtraBits.clear();
				for (uint32_t i = 0; i < n; i++) {
					const uint8_t* l = p + 4 + i * 13;
					Vector3 v;
					memcpy(&v.x, l, 4);
					memcpy(&v.y, l + 4, 4);
					memcpy(&v.z, l + 8, 4);
					if (!std::isfinite(v.x) || !std::isfinite(v.y) || !std::isfinite(v.z))
						continue; // (a damaged file's: no place)
					lakes.push_back(v);
					lakeExtraBits.push_back(l[12]);
				}
			}
		}
		p += len;
	}
	free(data);
}

bool Terrain::needsMapExtras() const
{
	return lakes.size() > 63 || std::any_of(heightFraction.begin(), heightFraction.end(), [](uint8_t f) { return f != 0; });
}

bool Terrain::writeMapExtras(const std::filesystem::path& path) const
{
	std::vector<uint8_t> out(MAP_EXTRAS_MAGIC, MAP_EXTRAS_MAGIC + 8);
	auto put32 = [&](uint32_t v) { out.insert(out.end(), (const uint8_t*)&v, (const uint8_t*)&v + 4); };
	auto chunk = [&](const char* tag, const std::vector<uint8_t>& data) {
		out.insert(out.end(), tag, tag + 4);
		put32((uint32_t)data.size());
		out.insert(out.end(), data.begin(), data.end());
	};
	put32(1);
	if (std::any_of(heightFraction.begin(), heightFraction.end(), [](uint8_t f) { return f != 0; }))
		chunk("HFRC", heightFraction);
	if (lakes.size() > 63) {
		std::vector<uint8_t> l;
		const uint32_t n = (uint32_t)lakes.size();
		l.insert(l.end(), (const uint8_t*)&n, (const uint8_t*)&n + 4);
		for (size_t i = 0; i < lakes.size(); i++) {
			for (float f : { lakes[i].x, lakes[i].y, lakes[i].z })
				l.insert(l.end(), (const uint8_t*)&f, (const uint8_t*)&f + 4);
			l.push_back(i < lakeExtraBits.size() ? lakeExtraBits[i] : 0);
		}
		chunk("LAKE", l);
	}
	std::error_code ec;
	std::filesystem::create_directories(path.parent_path(), ec);
	return WriteFileWhole(path, out.data(), out.size());
}

void Terrain::setHeightSteps(int i, float steps)
{
	changedVertices.push_back(i);
	steps = std::clamp(steps, 0.0f, 255.0f + 255.0f / 256.0f);
	int whole = (int)std::floor(steps);
	int frac = (int)std::lround((steps - whole) * 256.0f);
	if (frac >= 256) {
		frac -= 256;
		whole++;
	}
	if (whole > 255) {
		whole = 255;
		frac = 255;
	}
	vertices[i] = (uint8_t)whole;
	if (frac && heightFraction.size() != vertices.size())
		heightFraction.assign(vertices.size(), 0);
	if (!heightFraction.empty())
		heightFraction[i] = (uint8_t)frac;
}

Terrain::AsRead::AsRead(Terrain* t) : t(t)
{
	if (!t)
		return;
	now.reserve(t->levelledFrom.size());
	for (const auto& [i, steps] : t->levelledFrom)
		now.push_back({ i, t->heightSteps(i) });
	for (const auto& [i, steps] : t->levelledFrom)
		set(i, steps);
}

Terrain::AsRead::~AsRead()
{
	for (const auto& [i, steps] : now)
		set(i, steps);
}

// (not logged: the path finding's cached tiles see no change)
void Terrain::AsRead::set(int i, float steps)
{
	t->setHeightSteps(i, steps);
	t->changedVertices.pop_back();
}

std::vector<uint8_t> Terrain::drawMinimap(bool flipX, bool flipZ) const
{
	std::vector<uint8_t> rgb(128 * 128 * 3, 0);
	if (!tiles || width <= 2 * edge || height <= 2 * edge)
		return rgb;
	// the mean colour of each texture's piece of its atlas
	std::map<const TerrainTexture*, std::array<float, 3>> colours;
	std::map<std::string, Bitmap> atlases;
	auto colourOf = [&](const TerrainTexture* tex) -> const std::array<float, 3>& {
		auto it = colours.find(tex);
		if (it != colours.end())
			return it->second;
		auto at = atlases.find(tex->file);
		if (at == atlases.end())
			at = atlases.emplace(tex->file, Bitmap::loadBitmap(("Maps\\Map_Textures\\" + tex->file).c_str()).convertToR8G8B8A8()).first;
		const Bitmap& a = at->second;
		double sum[3] = {};
		int n = 0;
		const int s = std::max(a.width / 256, 1); // a high-resolution mod's atlas: its texels per original texel
		for (int z = tex->starty * s; z < (tex->starty + tex->height) * s && z < a.height; z++)
			for (int x = tex->startx * s; x < (tex->startx + tex->width) * s && x < a.width; x++, n++)
				for (int c = 0; c < 3; c++)
					sum[c] += a.pixels[(z * a.width + x) * 4 + c];
		std::array<float, 3> mean = { 128, 128, 128 };
		if (n > 0)
			mean = { (float)(sum[0] / n), (float)(sum[1] / n), (float)(sum[2] / n) };
		return colours[tex] = mean;
	};
	const int pw = width - 2 * edge, ph = height - 2 * edge;
	const Vector3 sun = sunVector.normal();
	for (int py = 0; py < 128; py++)
		for (int px = 0; px < 128; px++) {
			int tx = px * pw / 128, tz = py * ph / 128;
			if (flipX) tx = pw - 1 - tx;
			if (flipZ) tz = ph - 1 - tz;
			const Tile* tile = getPlayableTile(tx, tz);
			std::array<float, 3> c = tile && tile->texture ? colourOf(tile->texture) : std::array<float, 3>{ 128, 128, 128 };
			const Vector3 n = getNormal(tx + edge, tz + edge);
			const float light = std::clamp(0.45f + 0.75f * (n.x * sun.x + n.y * sun.y + n.z * sun.z), 0.35f, 1.15f);
			// the original's minimaps are more saturated than the textures' means
			const float grey = 0.299f * c[0] + 0.587f * c[1] + 0.114f * c[2];
			for (float& v : c)
				v = (grey + (v - grey) * 1.4f) * light;
			if (tile && tile->fullOfWater) { // water: blue over the bed
				c[0] = c[0] * 0.3f + 60 * 0.7f;
				c[1] = c[1] * 0.3f + 140 * 0.7f;
				c[2] = c[2] * 0.3f + 185 * 0.7f;
			}
			for (int k = 0; k < 3; k++)
				rgb[(py * 128 + px) * 3 + k] = (uint8_t)std::clamp(c[k], 0.0f, 255.0f);
		}
	return rgb;
}

bool Terrain::writeBCM(const std::filesystem::path& path, bool newMinimap) const
{
	if (bcmData.empty() || !tiles)
		return false;
	// everything before the lakes as read (header, minimap), then the lakes, texture tables, tiles,
	// the (group, id) list and the heights written again, then whatever followed them
	std::vector<uint8_t> out(bcmData.begin(), bcmData.begin() + (size_t)((bcmLakesBitOffset + 7) / 8));
	if (newMinimap && bcmMinimapOffset > 0 && bcmMinimapOffset + 128 * 128 * 3 <= out.size()) {
		const std::vector<uint8_t> minimap = drawMinimap();
		std::copy(minimap.begin(), minimap.end(), out.begin() + bcmMinimapOffset);
	}
	uint64_t bit = bcmLakesBitOffset;
	// the bits as BitReader reads them: least significant first
	auto put = [&](uint32_t value, int bits) {
		for (int i = 0; i < bits; i++, bit++) {
			const size_t byte = (size_t)(bit / 8);
			const uint8_t mask = (uint8_t)(1 << (bit % 8));
			if (byte >= out.size())
				out.resize(byte + 1, 0);
			out[byte] = ((value >> i) & 1) ? (out[byte] | mask) : (out[byte] & ~mask);
		}
	};
	// the tables as read, with the textures painted since appended
	std::vector<TerrainTextureGroup*> groups = bcmGroups;
	std::vector<int> ids = bcmIds;
	auto indexOf = [](auto& list, auto value) {
		const auto it = std::find(list.begin(), list.end(), value);
		if (it != list.end())
			return (uint32_t)(it - list.begin());
		list.push_back(value);
		return (uint32_t)(list.size() - 1);
	};
	for (int i = 0; i < width * height; i++)
		if (TerrainTexture* tex = tiles[i].texture) {
			indexOf(groups, tex->grp);
			indexOf(ids, tex->id);
		}
	// the lakes: a point each (its y is the water level), at most 63
	const size_t lakeCount = std::min<size_t>(lakes.size(), 63);
	put((uint32_t)lakeCount, 6);
	for (size_t i = 0; i < lakeCount; i++) {
		for (float f : { lakes[i].x, lakes[i].y, lakes[i].z }) {
			uint32_t u;
			memcpy(&u, &f, 4);
			put(u, 32);
		}
		put(i < lakeExtraBits.size() ? lakeExtraBits[i] : 0, 2);
	}
	put((uint32_t)groups.size(), 16);
	for (TerrainTextureGroup* g : groups) {
		put((uint32_t)g->name.size(), 8);
		for (char c : g->name)
			put((uint8_t)c, 8);
	}
	put((uint32_t)ids.size(), 16);
	for (int id : ids)
		put((uint32_t)id, 32);
	const int groupBits = GetMaxBits((int)groups.size()), idBits = GetMaxBits((int)ids.size());
	for (int z = height - 1; z >= 0; z--)
		for (int x = 0; x < width; x++) {
			const Tile& t = tiles[z * width + x];
			put(t.texture ? indexOf(groups, t.texture->grp) : 0, groupBits);
			put(t.texture ? indexOf(ids, t.texture->id) : 0, idBits);
			put(t.rot, 2);
			put(t.xflip, 1);
			put(t.zflip, 1);
		}
	// the (group, id) list: in all 54 shipped maps exactly the textures the tiles use, each once,
	// and the original's loader looks a tile's texture up in it (a painted texture missing from it
	// crashed the original). The pairs read are kept in their order while still used, new ones added
	std::vector<std::pair<TerrainTextureGroup*, int>> extra;
	{
		std::set<std::pair<TerrainTextureGroup*, int>> used;
		std::vector<std::pair<TerrainTextureGroup*, int>> usedInOrder;
		for (int i = 0; i < width * height; i++)
			if (TerrainTexture* tex = tiles[i].texture)
				if (used.insert({ tex->grp, tex->id }).second)
					usedInOrder.push_back({ tex->grp, tex->id });
		std::set<std::pair<TerrainTextureGroup*, int>> listed;
		for (const auto& pair : bcmExtra)
			if (used.count(pair) && listed.insert(pair).second)
				extra.push_back(pair);
		for (const auto& pair : usedInOrder)
			if (listed.insert(pair).second)
				extra.push_back(pair);
	}
	put((uint32_t)extra.size(), 32);
	put(bcmExtraConstant, 32);
	for (const auto& [g, id] : extra) {
		put(g ? indexOf(groups, g) : 0, groupBits);
		put(indexOf(ids, id), idBits);
	}
	for (int y = 0; y <= height; y++)
		for (int x = 0; x <= width; x++)
			put(vertices[(height - y) * (width + 1) + x], 8);
	// the rest of the file after the heights, bit by bit
	const uint64_t end = (uint64_t)bcmData.size() * 8;
	for (uint64_t from = bcmHeightBitOffset + (uint64_t)(width + 1) * (height + 1) * 8; from < end; from++)
		put((bcmData[(size_t)(from / 8)] >> (from % 8)) & 1, 1);
	std::error_code ec;
	std::filesystem::create_directories(path.parent_path(), ec);
	return WriteFileWhole(path, out.data(), out.size());
}

bool Terrain::writeBlankBCM(const std::filesystem::path& path, int playableWidth, int playableHeight, const TerrainTexture* texture, uint8_t heightSteps) const
{
	if (bcmData.size() < 0x18 || bcmMinimapOffset < 0x18 || !texture || !texture->grp || playableWidth <= 0 || playableHeight <= 0)
		return false;
	const uint32_t w = (uint32_t)(playableWidth + 2 * edge), h = (uint32_t)(playableHeight + 2 * edge), e = (uint32_t)edge;
	// the 12 header bytes, the size, then this map's texture database, scale, sun, fog and sky
	std::vector<uint8_t> out(bcmData.begin(), bcmData.begin() + 12);
	for (uint32_t v : { w, h, e })
		out.insert(out.end(), (const uint8_t*)&v, (const uint8_t*)&v + 4);
	out.insert(out.end(), bcmData.begin() + 0x18, bcmData.begin() + bcmMinimapOffset);
	// the minimap: one colour, the mean of this map's (the editor draws it again on saving)
	uint32_t sum[3] = {};
	for (size_t i = 0; i < minimapRGBA.size() / 4; i++)
		for (int c = 0; c < 3; c++)
			sum[c] += minimapRGBA[i * 4 + c];
	const size_t n = std::max<size_t>(1, minimapRGBA.size() / 4);
	for (int i = 0; i < 128 * 128; i++)
		for (int c = 0; c < 3; c++)
			out.push_back((uint8_t)(sum[c] / n));
	uint64_t bit = (uint64_t)out.size() * 8;
	auto put = [&](uint32_t value, int bits) {
		for (int i = 0; i < bits; i++, bit++) {
			const size_t byte = (size_t)(bit / 8);
			if (byte >= out.size())
				out.resize(byte + 1, 0);
			if ((value >> i) & 1)
				out[byte] |= (uint8_t)(1 << (bit % 8));
		}
	};
	put(0, 6); // no lakes
	put(1, 16);
	put((uint32_t)texture->grp->name.size(), 8);
	for (char c : texture->grp->name)
		put((uint8_t)c, 8);
	put(1, 16);
	put((uint32_t)texture->id, 32);
	const int groupBits = GetMaxBits(1), idBits = GetMaxBits(1);
	for (uint32_t i = 0; i < w * h; i++) {
		put(0, groupBits);
		put(0, idBits);
		put(0, 4); // no turn, no flips
	}
	// the (group, id) list of the textures used: the one
	put(1, 32);
	put(bcmExtraConstant, 32);
	put(0, groupBits);
	put(0, idBits);
	for (uint32_t i = 0; i < (w + 1) * (h + 1); i++)
		put(heightSteps, 8);
	std::error_code ec;
	std::filesystem::create_directories(path.parent_path(), ec);
	return WriteFileWhole(path, out.data(), out.size());
}

void Terrain::readSNR(const char* filename)
{
	char* text; int textsize;
	LoadFile(filename, &text, &textsize, 1);
	text[textsize] = 0;

	GSFileParser gsf(text);
	while (!gsf.eof) {
		auto tag = gsf.nextTag();
		if (tag == "SCENARIO_DIMENSIONS") {
			width = gsf.nextInt();
			height = gsf.nextInt();
		}
		else if (tag == "SCENARIO_EDGE_WIDTH")
			edge = gsf.nextInt();
		else if (tag == "SCENARIO_TEXTURE_DATABASE") {
			auto str = gsf.nextString(true);
			texDbPath = std::wstring(str.begin(), str.end());
			texDb.load(str.c_str());
		}
		else if (tag == "SCENARIO_TERRAIN") {
			auto str = gsf.nextString(true);
			readTRN(str.c_str());
			texDb.translate(texDb.getLTTTPath(str).c_str());
		}
		else if (tag == "SCENARIO_HEIGHTMAP") {
			int numVerts = (width + 1) * (height + 1);
			Bitmap bmp = Bitmap::loadBitmap(gsf.nextString(true).c_str());
			if (bmp.width != width + 1 || bmp.height != height + 1)
				ferr("Incorrect heightmap bitmap size");
			vertices.resize(numVerts);
			for (int y = 0; y <= height; ++y)
				memcpy(vertices.data() + (height - y) * (width + 1), bmp.pixels.data() + y * (width + 1), width + 1);
		}
		else if (tag == "SCENARIO_HEIGHT_SCALE_FACTOR") {
			scale = gsf.nextFloat();
		}
		else if (tag == "SCENARIO_SUN_COLOUR") {
			sunColor = 0;
			for (int i = 0; i < 3; i++)
				sunColor = (sunColor << 8) | gsf.nextInt();
		}
		else if (tag == "SCENARIO_SUN_VECTOR") {
			for (float& f : sunVector)
				f = gsf.nextFloat();
		}
		else if (tag == "SCENARIO_FOG_COLOUR") {
			fogColor = 0;
			for (int i = 0; i < 3; i++)
				fogColor = (fogColor << 8) | gsf.nextInt();
		}
		else if (tag == "SCENARIO_SKY_TEXTURES_DIRECTORY") {
			auto str = gsf.nextString(true);
			skyTextureDirectory = std::wstring(str.begin(), str.end());
		}
		else if (tag == "SCENARIO_MINIMAP") {
			std::string minimapFile = gsf.nextString(true);
			if (!minimapFile.empty() && FileExists(minimapFile.c_str())) {
				Bitmap bmp = Bitmap::loadBitmap(minimapFile.c_str()).convertToR8G8B8A8();
				minimapWidth = bmp.width;
				minimapHeight = bmp.height;
				minimapRGBA.assign(bmp.pixels.data(), bmp.pixels.data() + bmp.width * bmp.height * 4);
			}
		}
		else if (tag == "SCENARIO_LAKE") {
			Vector3 vec;
			for (float& f : vec) f = gsf.nextFloat();
			lakes.push_back(vec);
		}

		gsf.advanceLine();
	}

	free(text);

	floodfillWater();
}

void Terrain::readTRN(const char* filename)
{
	tiles = new Tile[width * height];

	char* text; int textsize;
	LoadFile(filename, &text, &textsize, 1);
	text[textsize] = 0;

	GSFileParser gsf(text);
	while (!gsf.eof) {
		std::string str;

		str = gsf.nextString();
		if (str == "X") {
			int x = gsf.nextInt() - 1;

			str = gsf.nextString();
			int z = gsf.nextInt() - 1;

			str = gsf.nextString();
			auto grp = gsf.nextString(true);

			str = gsf.nextString();
			int id = gsf.nextInt();

			str = gsf.nextString();
			int rot = gsf.nextInt();

			str = gsf.nextString();
			bool xflip = gsf.nextInt();

			str = gsf.nextString();
			bool zflip = gsf.nextInt();

			Tile& t = tiles[width * z + x];
			t.x = x; t.z = z;
			t.rot = rot; t.xflip = xflip; t.zflip = zflip;
			t.texture = texDb.groups.at(grp)->textures.at(id).get();
		}
		gsf.advanceLine();
	}

	free(text);
}

// how far from a sloped river's course its channel's banks reach (MapTerrain's CarveChannel: the
// bed, then banks of 1.5 widths rising to the land): a lake's dam at its outlet (floodfillWater)
static float OutletZone(float halfWidth) { return halfWidth * 4.0f + 10.0f; }

void Terrain::floodfillWater()
{
	// Each lake is a point whose height is its water level. The water spreads from the point's
	// tile to a neighbour only across their shared edge, where one of the edge's two corners is
	// below the level: a tile that merely touches the water with its other corners stays dry.
	// (Spreading to any tile with a corner below the level let a mountain tarn on 6 Player Tribes
	// Unite leak over its rim through diagonal corners and flood the whole map.) A higher lake
	// overrides a lower one's tiles.
	std::vector<std::pair<int, int>> queue;
	// Sloped rivers (applySlopedWater) are the lakes' outlets. Where a river's surface first drops
	// below a lake's level along its course (it runs out of the lake there, at the lake's level:
	// the terrain generator writes the levels so), the lake stops: a dam without any ground, a
	// half disc across the channel and its banks (OutletZone) on its downstream side. Else a lake
	// would run out down the channel cut through its rim (and over its banks, which slope up from
	// the river below the lake's level near it) and flood the low land.
	struct Dam { float x, z, dx, dz, r; };
	const bool sloped = waterDesign && waterDesign->hasSlopedWater();
	float damsFor = NO_SLOPED_SURFACE;
	std::vector<Dam> dams;
	auto makeDams = [&](float lvl) {
		damsFor = lvl;
		dams.clear();
		for (const WaterDesign::Waterway& way : waterDesign->waterways) {
			if (!way.sloped())
				continue;
			const float below = lvl - 0.25f;
			for (size_t i = 1; i < way.points.size(); i++) {
				const float a = way.levels[i - 1], b = way.levels[i];
				if (!(a >= below && b < below))
					continue;
				const float t = a > b ? (a - below) / (a - b) : 0.0f;
				const Vector3 p = way.points[i - 1] + (way.points[i] - way.points[i - 1]) * t;
				const float sx = way.points[i].x - way.points[i - 1].x, sz = way.points[i].z - way.points[i - 1].z;
				const float len = std::max(dm::hypot(sx, sz), 1e-4f);
				dams.push_back({ p.x, p.z, sx / len, sz / len, OutletZone(way.width * 0.5f) });
			}
		}
	};
	auto outlet = [&](int tx, int tz, float lvl) {
		if (!sloped)
			return false;
		if (damsFor != lvl)
			makeDams(lvl);
		const float cx = (tx - (int)edge + 0.5f) * 5.0f, cz = (tz - (int)edge + 0.5f) * 5.0f;
		for (const Dam& d : dams) {
			const float ox = cx - d.x, oz = cz - d.z;
			if (ox * ox + oz * oz <= d.r * d.r && ox * d.dx + oz * d.dz >= -2.5f)
				return true;
		}
		return false;
	};
	for (const Vector3& lake : lakes) {
		const int sx = (int)(lake.x / 5.0f), sz = (int)(lake.z / 5.0f);
		const float lvl = lake.y;
		if (sx < 0 || sz < 0 || sx >= (int)width || sz >= (int)height)
			continue;
		Tile& seed = tiles[sz * width + sx];
		if ((seed.fullOfWater && lvl <= seed.waterLevel)
			|| std::min({ getVertex(sx, sz), getVertex(sx + 1, sz), getVertex(sx, sz + 1), getVertex(sx + 1, sz + 1) }) >= lvl)
			continue;
		seed.waterLevel = lvl;
		seed.fullOfWater = true;
		queue.assign(1, { sx, sz });
		for (size_t q = 0; q < queue.size(); q++) {
			const auto [x, z] = queue[q];
			// the neighbour, and the two corners of the edge shared with it
			const int nb[4][6] = { { x + 1, z, x + 1, z, x + 1, z + 1 }, { x - 1, z, x, z, x, z + 1 },
				{ x, z + 1, x, z + 1, x + 1, z + 1 }, { x, z - 1, x, z, x + 1, z } };
			for (const auto& n : nb) {
				if (n[0] < 0 || n[1] < 0 || n[0] >= (int)width || n[1] >= (int)height)
					continue;
				Tile& tile = tiles[n[1] * width + n[0]];
				if (tile.fullOfWater && lvl <= tile.waterLevel)
					continue;
				if (std::min(getVertex(n[2], n[3]), getVertex(n[4], n[5])) >= lvl)
					continue;
				if (outlet(n[0], n[1], lvl))
					continue;
				tile.waterLevel = lvl;
				tile.fullOfWater = true;
				queue.push_back({ n[0], n[1] });
			}
		}
		if (sloped)
			printf("Sloped water: lake at (%.0f, %.0f), level %.2f: %zu tiles\n", lake.x, lake.z, lvl, queue.size());
	}
	applySlopedWater();
}

void Terrain::applySlopedWater()
{
	const bool any = waterDesign && waterDesign->hasSlopedWater();
	if (!any) {
		slopedSurface.clear();
		return;
	}
	std::vector<float> level, half;
	const int ways = slopedCorridor(true, level, half);
	// the tiles: within the half width (and half a tile) of a course, their ground below the surface
	int tilesSloped = 0;
	for (int z = 0; z < (int)height; z++)
		for (int x = 0; x < (int)width; x++) {
			const size_t i = (size_t)z * width + x;
			if (level[i] == NO_SLOPED_SURFACE)
				continue;
			const float ground = std::min({ getVertex(x, z), getVertex(x + 1, z), getVertex(x, z + 1), getVertex(x + 1, z + 1) });
			if (level[i] <= ground + 0.02f)
				continue;
			Tile& tile = tiles[i];
			if (tile.fullOfWater && !tile.slopedWater && tile.waterLevel >= level[i] - 0.02f)
				continue; // the lake's (or the sea's) own water
			// (nor where the course drops to that water within the tile: the drop into it, over a
			// cliff, is its fall; made a ramp of the river's, a sea cliff's face tile had stood
			// between the river's last tile at the lip and the sea, and no sheet fell, the user's play
			// test 18 of 17.9, 2026-12-13)
			if (tile.fullOfWater && !tile.slopedWater) {
				const int VW = (int)width + 1;
				// (a fall: the course dropping more than 6 m within the tile, a sloped tile's step, down to
				// that water; a flat cliff top's tile the sea's for its corners at the foot is the river's,
				// and a river coming down to a lake's level over a gentle slope is still the river's there)
				const float c[4] = { slopedSurface[(size_t)z * VW + x], slopedSurface[(size_t)z * VW + x + 1],
					slopedSurface[(size_t)(z + 1) * VW + x], slopedSurface[(size_t)(z + 1) * VW + x + 1] };
				const float hi = std::max({ c[0], c[1], c[2], c[3] }), lo = std::min({ c[0], c[1], c[2], c[3] });
				if (lo != NO_SLOPED_SURFACE && hi - lo > 6.0f && lo <= tile.waterLevel + 1.5f)
					continue;
			}
			tile.fullOfWater = true;
			tile.slopedWater = true;
			tile.waterLevel = level[i];
			tilesSloped++;
		}
	printf("Sloped water: %d waterways over %d tiles\n", ways, tilesSloped);
}

int Terrain::slopedCorridor(bool toLakes, std::vector<float>& tileLevel, std::vector<float>& tileHalf)
{
	const int VW = width + 1, VH = height + 1;
	slopedSurface.assign((size_t)VW * VH, NO_SLOPED_SURFACE);
	slopedCut.assign((size_t)VW * VH, 0.0f);
	// per vertex: the distance to the nearest sloped course and that waterway's half width
	std::vector<float> nearest((size_t)VW * VH, 1e30f), halfWidth((size_t)VW * VH, 0.0f);
	int ways = 0;
	for (const WaterDesign::Waterway& way : waterDesign->waterways) {
		if (!way.sloped())
			continue;
		ways++;
		std::vector<float> levels = way.levels;
		// its points out on a lake's water at the lake's level (crossing it, or leaving it)
		for (size_t i = 0; toLakes && i < levels.size(); i++) {
			const Vector3& p = way.points[i];
			const Tile* u = getTile(edge + (int)std::floor(p.x / 5.0f), edge + (int)std::floor(p.z / 5.0f));
			if (u && u->fullOfWater && !u->slopedWater && u->waterLevel > levels[i])
				levels[i] = u->waterLevel;
		}
		// and off the lake's water down from its level at most OUTLET_SLOPE a metre, until it
		// meets its own levels: a course leaving a lake below the lake's level had dropped up to a
		// metre within a tile at its rim, its first stretch a flat patch apart from the lake (the
		// user's play test of 3 Player Fallen City, 2026-11-28: "Something wrong with the lake
		// draining river connection"). (Only up to its own levels: never higher than the lake.)
		constexpr float OUTLET_SLOPE = 0.08f;
		for (size_t i = 1; toLakes && i < levels.size(); i++) {
			const float dx = way.points[i].x - way.points[i - 1].x, dz = way.points[i].z - way.points[i - 1].z;
			const float eased = levels[i - 1] - OUTLET_SLOPE * std::sqrt(dx * dx + dz * dz);
			if (eased > levels[i] && i < way.levels.size() && levels[i - 1] > way.levels[i - 1])
				levels[i] = eased; // (the previous point raised to a lake's level, or eased from one)
		}
		// into a lake or the sea: at its level, never below it, and its points out on the lake's
		// water at the lake's level (the river runs down into it, no ledge over it)
		if (toLakes) {
			const Vector3& mouth = way.points.back();
			const Tile* t = getTile(edge + (int)std::floor(mouth.x / 5.0f), edge + (int)std::floor(mouth.z / 5.0f));
			if (t && t->fullOfWater && !t->slopedWater) {
				const float lake = t->waterLevel;
				for (float& l : levels)
					l = std::max(l, lake);
				for (size_t i = levels.size(); i-- > 0;) {
					const Vector3& p = way.points[i];
					const int ux = edge + (int)std::floor(p.x / 5.0f), uz = edge + (int)std::floor(p.z / 5.0f);
					const Tile* u = getTile(ux, uz);
					// (out on the lake's open water, over half a metre deep: where the lake only just
					// floods the river's channel back, the river had been lowered onto its floor there,
					// the water no depth at all, and the stream broke off short of the lake)
					// (all of the tile: a sea cliff's face tile is the sea's, its foot corners deep under
					// it, and a sea fall's lip on it had been lowered to the sea, the river's last tiles
					// over the cliff top sloping down under their ground, the river ending 10 m short of
					// the lip, the user's play test 18 of 17.9, 2026-12-13)
					if (!u || !u->fullOfWater || u->slopedWater || std::abs(u->waterLevel - lake) > 0.01f
						|| lake - std::max({ getVertex(ux, uz), getVertex(ux + 1, uz), getVertex(ux, uz + 1), getVertex(ux + 1, uz + 1) }) < 0.5f)
						break;
					levels[i] = lake;
				}
			}
		}
		const float hw = way.width * 0.5f, reach = hw + 7.5f;
		for (size_t i = 0; i + 1 < way.points.size(); i++) {
			const Vector3 a = way.points[i], b = way.points[i + 1];
			const float sx = b.x - a.x, sz = b.z - a.z, len2 = sx * sx + sz * sz;
			const int vx0 = std::max(0, (int)std::floor((std::min(a.x, b.x) - reach) / 5.0f) + (int)edge);
			const int vx1 = std::min(VW - 1, (int)std::ceil((std::max(a.x, b.x) + reach) / 5.0f) + (int)edge);
			const int vz0 = std::max(0, (int)std::floor((std::min(a.z, b.z) - reach) / 5.0f) + (int)edge);
			const int vz1 = std::min(VH - 1, (int)std::ceil((std::max(a.z, b.z) + reach) / 5.0f) + (int)edge);
			for (int vz = vz0; vz <= vz1; vz++)
				for (int vx = vx0; vx <= vx1; vx++) {
					const float px = (vx - (int)edge) * 5.0f, pz = (vz - (int)edge) * 5.0f;
					const float t = len2 > 1e-6f ? std::clamp(((px - a.x) * sx + (pz - a.z) * sz) / len2, 0.0f, 1.0f) : 0.0f;
					const float d = dm::hypot(px - (a.x + sx * t), pz - (a.z + sz * t));
					const size_t k = (size_t)vz * VW + vx;
					if (d <= reach && d < nearest[k]) {
						nearest[k] = d;
						halfWidth[k] = hw;
						slopedSurface[k] = levels[i] + (levels[i + 1] - levels[i]) * t;
					}
				}
		}
	}
	// Beyond the river's reach (its half width and half a tile: its channel's floor, which the
	// terrain generator makes at least a tile wide, stays under the water; at its own half width
	// the water had dipped under the floor and the stream broke) the water stands no higher than
	// the ground there (else, where
	// the land beside it lies lower, below a cliff or on a slope across it, the tiles' water
	// stood over it and ended in their square corners): the surface dips under the ground at
	// such a corner, so the water ends where it meets the land. Not beside a lake's water (the
	// river meets the lake at its level there).
	if (toLakes)
		for (int vz = 0; vz < VH; vz++)
			for (int vx = 0; vx < VW; vx++) {
				const size_t k = (size_t)vz * VW + vx;
				if (slopedSurface[k] == NO_SLOPED_SURFACE || nearest[k] <= halfWidth[k] + 2.5f)
					continue;
				bool byLake = false;
				for (int dz = -1; dz <= 0 && !byLake; dz++)
					for (int dx = -1; dx <= 0 && !byLake; dx++)
						if (const Tile* t = getTile(vx + dx, vz + dz))
							byLake = t->fullOfWater && !t->slopedWater;
				if (!byLake) {
					const float was = slopedSurface[k];
					slopedSurface[k] = std::min(slopedSurface[k], getVertex(vx, vz) - 0.05f);
					slopedCut[k] = was - slopedSurface[k];
				}
			}
	// the tiles within the half width (and half a tile) of a course: the mean of their corners
	tileLevel.assign((size_t)width * height, NO_SLOPED_SURFACE);
	tileHalf.assign((size_t)width * height, 0.0f);
	for (int z = 0; z < (int)height; z++)
		for (int x = 0; x < (int)width; x++) {
			const size_t k[4] = { (size_t)z * VW + x, (size_t)z * VW + x + 1, (size_t)(z + 1) * VW + x, (size_t)(z + 1) * VW + x + 1 };
			float sum = 0, closest = 1e30f, hw = 0;
			bool all = true;
			for (size_t c : k) {
				all = all && slopedSurface[c] != NO_SLOPED_SURFACE;
				sum += slopedSurface[c];
				if (nearest[c] < closest) {
					closest = nearest[c];
					hw = halfWidth[c];
				}
			}
			if (!all || closest > hw + 2.5f)
				continue;
			tileLevel[(size_t)z * width + x] = sum * 0.25f;
			tileHalf[(size_t)z * width + x] = hw;
		}
	return ways;
}

float Terrain::waterDepthAt(int tx, int tz) const
{
	const Tile* t = getTile(tx, tz);
	if (!t || !t->fullOfWater)
		return 0.0f;
	if (t->slopedWater && !slopedSurface.empty()) {
		float deepest = -1e30f;
		for (int c = 0; c < 4; c++) {
			const int vx = tx + (c & 1), vz = tz + (c >> 1);
			const float s = slopedSurfaceAt(vx, vz);
			if (s != NO_SLOPED_SURFACE)
				deepest = std::max(deepest, s - getVertex(vx, vz));
		}
		if (deepest > -1e29f)
			return deepest;
	}
	return t->waterLevel - std::min({ getVertex(tx, tz), getVertex(tx + 1, tz), getVertex(tx, tz + 1), getVertex(tx + 1, tz + 1) });
}

float Terrain::waterSurfaceAt(float x, float z, const Tile* tile) const
{
	if (!tile || !tile->slopedWater || slopedSurface.empty()) {
		if (tile && tide)
			return tile->waterLevel + tideOffset((int)(edge + x / 5.0f), (int)(edge + z / 5.0f));
		return tile ? tile->waterLevel : -1.0f;
	}
	const float fx = edge + x / 5.0f, fz = edge + z / 5.0f;
	const int ix = std::clamp((int)std::floor(fx), 0, (int)width - 1), iz = std::clamp((int)std::floor(fz), 0, (int)height - 1);
	const float u = std::clamp(fx - ix, 0.0f, 1.0f), v = std::clamp(fz - iz, 0.0f, 1.0f);
	const float a = slopedSurfaceAt(ix, iz), b = slopedSurfaceAt(ix + 1, iz), c = slopedSurfaceAt(ix, iz + 1), d = slopedSurfaceAt(ix + 1, iz + 1);
	if (a == NO_SLOPED_SURFACE || b == NO_SLOPED_SURFACE || c == NO_SLOPED_SURFACE || d == NO_SLOPED_SURFACE)
		return tile->waterLevel;
	return (a + (b - a) * u) * (1 - v) + (c + (d - c) * u) * v;
}

void Terrain::refillWater()
{
	revision++;
	for (int i = 0; i < width * height; i++) {
		tiles[i].fullOfWater = false;
		tiles[i].slopedWater = false;
		tiles[i].waterLevel = -1.0f;
	}
	floodfillWater();
}
