// wkbai - the map data cache's test (MapDataCache.h): an entry's parts come back byte for byte
// (runs of zeros packed), a damaged or another key's entry is a miss; the open sea and coasts
// (PrepareSeaIce) from the cache are the bytes worked out without it, a changed map has its own
// entry; FindFloodLand worked out once per terrain as it stands, again after a change.
// Licensed under the GNU General Public License 3

#include "MapDataCache.h"
#include "Environment.h"
#include "terrain.h"
#include "file.h"
#include "gfx/RenderSettings.h"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

void Test_MapDataCache()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok)
			failures++;
		printf("UNITTEST %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
	};
	const std::filesystem::path dir = std::filesystem::temp_directory_path() / "wkbai-mapdatacache-test";
	std::error_code ec;
	std::filesystem::remove_all(dir, ec);
	MapDataCache::SetDirectoryForTest(dir);
	const bool wasOn = g_renderSettings.farLandCache;
	g_renderSettings.farLandCache = true;
	auto countEntries = [&]() {
		int n = 0;
		for (auto it = std::filesystem::directory_iterator(dir, ec); !ec && it != std::filesystem::directory_iterator(); it.increment(ec))
			n += it->path().extension() == ".wkm";
		return n;
	};

	// an entry: long runs of zeros, short ones, none, and an empty part
	{
		std::vector<uint8_t> zeros(1 << 20, 0), mixed(100000), empty;
		std::vector<float> floats(5000);
		for (size_t i = 0; i < mixed.size(); i++)
			mixed[i] = (i / 7) % 5 == 0 ? 0 : (uint8_t)(i * 31 + 7);
		for (size_t i = 0; i < floats.size(); i++)
			floats[i] = i % 100 < 90 ? 0.0f : (float)i * 0.25f;
		zeros[12345] = 1;
		MapDataCache::Entry e;
		e.put("zeros", zeros);
		e.put("mixed", mixed);
		e.put("empty", empty);
		e.put("floats", floats);
		const MapDataCache::Key key{ 0x1234, 0x5678 };
		MapDataCache::Store("test", key, e, 1.0);
		MapDataCache::Entry back;
		std::vector<uint8_t> z, m, em;
		std::vector<float> f;
		const bool loaded = MapDataCache::Load("test", key, back);
		check(loaded && back.get("zeros", z) && z == zeros && back.get("mixed", m) && m == mixed && back.get("empty", em) && em.empty()
			&& back.get("floats", f) && f.size() == floats.size() && memcmp(f.data(), floats.data(), f.size() * 4) == 0,
			"an entry's parts come back byte for byte");
		std::filesystem::path file;
		for (auto it = std::filesystem::directory_iterator(dir, ec); !ec && it != std::filesystem::directory_iterator(); it.increment(ec))
			file = it->path();
		const uint64_t raw = zeros.size() + mixed.size() + floats.size() * 4;
		const uint64_t size = std::filesystem::file_size(file, ec);
		check(size < raw / 3, "its runs of zeros packed (" + std::to_string(raw) + " bytes in " + std::to_string(size) + ")");
		MapDataCache::Entry other;
		check(!MapDataCache::Load("test", MapDataCache::Key{ 0x1234, 0x9999 }, other), "the same name with another second hash is a miss");
		check(!MapDataCache::Load("test", MapDataCache::Key{ 0x4321, 0x5678 }, other), "another key is a miss");
		// a byte changed in the middle of the file
		{
			std::fstream io(file, std::ios::in | std::ios::out | std::ios::binary);
			io.seekg(size / 2);
			char c = 0;
			io.read(&c, 1);
			c ^= 0x5a;
			io.seekp(size / 2);
			io.write(&c, 1);
		}
		check(!MapDataCache::Load("test", key, other), "a changed byte is a miss (the contents hash)");
		std::filesystem::resize_file(file, size / 2, ec);
		check(!MapDataCache::Load("test", key, other), "a short file is a miss");
		std::filesystem::remove(file, ec);
	}

	// the open sea and coasts of a map with sea: from the cache the bytes worked out without it
	LoadBCP("data.bcp");
	auto readMap = [](Terrain& t) {
		t.readBCM("Maps\\128_4Peaks\\128_4Peaks.bcm");
		t.floodfillWater();
	};
	{
		Terrain a;
		readMap(a);
		g_renderSettings.farLandCache = false;
		PrepareSeaIce(&a); // (the reference: no cache)
		g_renderSettings.farLandCache = true;
		check(countEntries() == 0, "with the cache off nothing is written");
		Terrain b;
		readMap(b);
		PrepareSeaIce(&b); // cold: made and kept
		check(countEntries() == 1, "a cold one is kept");
		Terrain c;
		readMap(c);
		PrepareSeaIce(&c); // warm
		check(b.seaTiles == a.seaTiles && b.coastTiles == a.coastTiles && c.seaTiles == a.seaTiles && c.coastTiles == a.coastTiles
			&& !a.seaTiles.empty(), "the open sea and coasts from the cache are the bytes made without it");
		int sea = 0;
		for (uint8_t s : a.seaTiles)
			sea += s != 0;
		printf("  4 Peaks: %d open sea tiles of %zu\n", sea, a.seaTiles.size());
		// a changed map: its own entry
		Terrain d;
		readMap(d);
		d.tiles[10 * d.width + 10].fullOfWater = !d.tiles[10 * d.width + 10].fullOfWater;
		PrepareSeaIce(&d);
		check(countEntries() == 2, "a changed map makes its own entry");

		// FindFloodLand: the same each time the terrain is as it was, worked out again after a change
		const std::vector<FloodLand> f1 = FindFloodLand(&a), f2 = FindFloodLand(&a);
		auto same = [](const std::vector<FloodLand>& x, const std::vector<FloodLand>& y) {
			return x.size() == y.size() && (x.empty() || memcmp(x.data(), y.data(), x.size() * sizeof(FloodLand)) == 0);
		};
		check(same(f1, f2), "FindFloodLand twice: the same land (" + std::to_string(f1.size()) + " tiles)");
		check(same(f1, FindFloodLand(&c)), "another copy of the map: the same land");
		// raise a vertex beside the water (as the game does: changedVertices and the revision)
		const int vx = a.edge + (f1.empty() ? 5 : f1[0].x), vz = a.edge + (f1.empty() ? 5 : f1[0].z);
		const int vi = vz * (a.width + 1) + vx;
		a.setHeightSteps(vi, a.heightSteps(vi) + 40.0f);
		a.changedVertices.push_back(vi);
		a.revision++;
		const std::vector<FloodLand> f3 = FindFloodLand(&a);
		check(!same(f1, f3), "after a height change it is worked out again (" + std::to_string(f3.size()) + " tiles)");
	}

	g_renderSettings.farLandCache = wasOn;
	MapDataCache::SetDirectoryForTest({});
	std::filesystem::remove_all(dir, ec);
	printf("MAPDATACACHE failures %d\n", failures);
	printf(failures == 0 ? "UNITTEST PASSED\n" : "UNITTEST FAILED\n");
	fflush(stdout);
}
