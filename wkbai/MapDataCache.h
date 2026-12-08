// wkbai - data worked out from a map alone, kept on disk (<user folder>\mapcache), so a load or a
// restart of the same map reads it instead of working it out again.
// Licensed under the GNU General Public License 3
//
// What is kept: the terrain renderer's water maps (the flow, the open sea, the coast distance, the
// wave regions, the river field: DiligentEnhancedTerrainRenderer's buildWaterMaps), which took
// most of half a minute on a large map with rivers.
//
// Each entry is kept by a hash of everything its contents depend on (TerrainKey: the terrain's
// size, heights and their fractions, every tile's water and picture, the lakes, the water design;
// with a version number and the build times of the files that work it out, so any rebuild of them
// counts as a change of the code). It is the terrain as the renderer has it (Extend map's copy
// included), so an edited or regenerated map is a different entry.
//
// The entries' bytes are kept with their runs of zeros packed (the water maps are 95% zeros: 216 MB
// for 3 Player Fallen City, about a twentieth packed).
//
// Robustness, as FarLandCache.h: an entry is written to a temporary name and renamed over; one that
// is short, has the wrong format, key or contents hash is a miss (made again and rewritten). The
// folder is kept under 512 MB, least recently used entries first; entries unused for 90 days are
// removed. RenderSettings::farLandCache off, or "mapDataCache": false in the settings (test runs:
// the load without it, the tile textures not kept either): no reading, no writing either.

#pragma once

#include "FarLandCache.h"

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

struct Terrain;

namespace MapDataCache {

// raised whenever an entry's layout changes: every older entry is a miss
constexpr uint32_t FORMAT_VERSION = 2;

using Hasher = FarLandCache::Hasher;
using Key = FarLandCache::Key;

// The terrain's own data, everything a map's derived data can depend on, into h
void HashTerrain(Hasher& h, const Terrain* t);

// An entry: named arrays of bytes
struct Entry {
	std::vector<std::pair<std::string, std::vector<uint8_t>>> parts;
	template <class T> void put(const std::string& name, const std::vector<T>& v)
	{
		std::vector<uint8_t> b(v.size() * sizeof(T));
		if (!b.empty())
			memcpy(b.data(), v.data(), b.size());
		parts.emplace_back(name, std::move(b));
	}
	// false when there is no such part or its size doesn't fit T
	template <class T> bool get(const std::string& name, std::vector<T>& v) const
	{
		for (const auto& [n, b] : parts)
			if (n == name && b.size() % sizeof(T) == 0) {
				v.resize(b.size() / sizeof(T));
				if (!b.empty())
					memcpy(v.data(), b.data(), b.size());
				return true;
			}
		return false;
	}
};

// Test runs (WKB_MAPCACHE_VERIFY set): a hit is made again too, and compared with the entry byte
// for byte (Compare prints the result)
bool Verifying();
// the first part that differs ("" when all are the same), printed as "Map data cache check: ..."
std::string Compare(const char* kind, const Entry& cached, const Entry& made);

bool Enabled();
// "mapDataCache" in the settings (default on): off, the terrain renderer's tile textures aren't
// kept for a restart either
bool SettingOn();
// kind: what the entry is ("water maps"; the file's name starts with it)
bool Load(const char* kind, const Key& key, Entry& entry);
void Store(const char* kind, const Key& key, const Entry& entry, double buildMs);

std::filesystem::path Directory();
// tests: the folder (empty: the user folder's mapcache)
void SetDirectoryForTest(const std::filesystem::path& dir);

}
