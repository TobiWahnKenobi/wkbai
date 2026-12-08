// wkbai - data worked out from a map alone, kept on disk (MapDataCache.h)
// Licensed under the GNU General Public License 3

#include "MapDataCache.h"
#include "terrain.h"
#include "WaterDesign.h"
#include "file.h"
#include "gfx/RenderSettings.h"
#include "settings.h"
#include <nlohmann/json.hpp>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <mutex>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

namespace MapDataCache {

namespace {

constexpr uint32_t ENTRY_MAGIC = 0x4D44574B; // "KWDM"
constexpr const char* ENTRY_EXT = ".wkm";
constexpr auto STALE_AFTER = std::chrono::hours(24 * 90);
constexpr uint64_t CAP_BYTES = 512ull << 20;

#pragma pack(push, 1)
struct EntryHeader {
	uint32_t magic;
	uint32_t format;
	uint64_t key;      // the file's name
	uint64_t check;    // the key's second hash
	float buildMs;     // how long it took to make
	uint32_t parts;
	uint64_t size;     // of the data (unpacked)
	uint64_t packed;   // of the bytes after this header (PackZeros)
	uint64_t dataHash; // of the packed bytes
};
#pragma pack(pop)

struct State {
	std::mutex lock;
	std::filesystem::path testDir;
	bool pruned = false;
	std::atomic<uint32_t> tmpCounter{ 0 };
};
State& S()
{
	static State s;
	return s;
}

uint64_t HashBytes(const void* data, size_t size)
{
	Hasher h;
	h.bytes(data, size);
	return h.b;
}

// The data with its runs of zeros packed: [literal count][literal bytes][zero count], repeated (u32
// counts); a run of zeros shorter than 16 stays among the literal bytes
std::vector<uint8_t> PackZeros(const std::vector<uint8_t>& in)
{
	constexpr size_t MIN_RUN = 16;
	std::vector<uint8_t> out;
	out.reserve(in.size() / 8 + 64);
	auto u32 = [&](uint64_t v) { const uint32_t x = (uint32_t)v; out.insert(out.end(), (const uint8_t*)&x, (const uint8_t*)&x + 4); };
	const size_t n = in.size();
	size_t i = 0;
	while (i < n) {
		// the literal bytes up to the next long run of zeros (or the end), each piece under 4 GB
		size_t j = i, run = 0;
		while (j < n && j - i < 0x7fffffff) {
			if (in[j] != 0) {
				j++;
				continue;
			}
			size_t r = 0;
			while (j + r < n && in[j + r] == 0 && r < 0x7fffffff)
				r++;
			if (r >= MIN_RUN || j + r == n) {
				run = r;
				break;
			}
			j += r;
		}
		u32(j - i);
		out.insert(out.end(), in.begin() + i, in.begin() + j);
		u32(run);
		i = j + run;
	}
	return out;
}

// false: damaged
bool UnpackZeros(const uint8_t* p, size_t size, std::vector<uint8_t>& out, size_t expect)
{
	out.assign(expect, 0);
	size_t at = 0, o = 0;
	auto u32 = [&](uint32_t& v) {
		if (at + 4 > size)
			return false;
		memcpy(&v, p + at, 4);
		at += 4;
		return true;
	};
	while (at < size) {
		uint32_t lit = 0, zeros = 0;
		if (!u32(lit) || at + lit > size || o + lit > expect)
			return false;
		memcpy(out.data() + o, p + at, lit);
		at += lit;
		o += lit;
		if (!u32(zeros) || o + zeros > expect)
			return false;
		o += zeros; // (already zero)
	}
	return o == expect;
}

bool WriteAtomic(const std::filesystem::path& p, const void* a, size_t aSize, const void* b, size_t bSize)
{
	std::error_code ec;
	std::filesystem::create_directories(p.parent_path(), ec);
	char suffix[64];
	snprintf(suffix, sizeof(suffix), ".%lu.%u.tmp", GetCurrentProcessId(), S().tmpCounter++);
	std::filesystem::path tmp = p;
	tmp += suffix;
	{
		std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
		if (!out)
			return false;
		out.write((const char*)a, (std::streamsize)aSize);
		if (bSize)
			out.write((const char*)b, (std::streamsize)bSize);
		out.flush();
		if (!out) {
			out.close();
			std::filesystem::remove(tmp, ec);
			return false;
		}
	}
	if (!MoveFileExW(tmp.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING)) {
		std::filesystem::remove(tmp, ec);
		return false;
	}
	return true;
}

// Removes temporary files, entries unused for 90 days, then the least recently used entries until
// the folder is under the cap
void Prune(const std::filesystem::path& dir)
{
	std::error_code ec;
	struct File { std::filesystem::path path; std::filesystem::file_time_type time; uint64_t size; };
	std::vector<File> entries;
	const auto now = std::filesystem::file_time_type::clock::now();
	for (auto it = std::filesystem::directory_iterator(dir, ec); !ec && it != std::filesystem::directory_iterator(); it.increment(ec)) {
		const std::filesystem::path& p = it->path();
		if (p.extension() == ".tmp") {
			std::filesystem::remove(p, ec);
			continue;
		}
		if (p.extension() != ENTRY_EXT)
			continue;
		const auto t = std::filesystem::last_write_time(p, ec);
		const uint64_t size = std::filesystem::file_size(p, ec);
		if (now - t > STALE_AFTER) {
			std::filesystem::remove(p, ec);
			continue;
		}
		entries.push_back({ p, t, size });
	}
	std::sort(entries.begin(), entries.end(), [](const File& a, const File& b) { return a.time > b.time; });
	uint64_t total = 0;
	size_t kept = 0;
	for (const File& e : entries) {
		total += e.size;
		if (total > CAP_BYTES && kept > 0) // (the newest is always kept)
			std::filesystem::remove(e.path, ec);
		else
			kept++;
	}
}

std::filesystem::path EntryPath(const char* kind, const Key& key)
{
	std::string name;
	for (const char* c = kind; *c; c++)
		name += (*c >= 'a' && *c <= 'z') || (*c >= '0' && *c <= '9') ? *c : '-';
	char hex[32];
	snprintf(hex, sizeof(hex), "-%016llx", (unsigned long long)key.a);
	return Directory() / (name + hex + ENTRY_EXT);
}

}

void HashTerrain(Hasher& h, const Terrain* t)
{
	h.value(t->width);
	h.value(t->height);
	h.value(t->edge);
	h.value(t->scale);
	h.value(t->extendedTiles);
	h.value(t->adaptiveDiagonals);
	h.array(t->vertices);
	h.array(t->heightFraction);
	for (int z = 0; z < t->height; z++)
		for (int x = 0; x < t->width; x++) {
			const Terrain::Tile* tile = t->getTile(x, z);
			const int tex = tile->texture ? (int)tile->texture->id : -1;
			h.value(tex);
			h.value((uint8_t)(tile->rot | (tile->xflip << 2) | (tile->zflip << 3) | (tile->fullOfWater << 4) | (tile->slopedWater << 5)));
			h.value(tile->waterLevel);
		}
	h.array(t->lakes);
	h.array(t->slopedSurface);
	h.array(t->slopedCut);
	const std::string design = t->waterDesign ? t->waterDesign->toText() : std::string();
	h.text(design.c_str());
}

bool Verifying()
{
	static const bool on = getenv("WKB_MAPCACHE_VERIFY") != nullptr;
	return on;
}

std::string Compare(const char* kind, const Entry& cached, const Entry& made)
{
	std::string differs;
	if (cached.parts.size() != made.parts.size())
		differs = "the number of parts";
	for (size_t i = 0; i < cached.parts.size() && i < made.parts.size() && differs.empty(); i++)
		if (cached.parts[i].first != made.parts[i].first || cached.parts[i].second != made.parts[i].second)
			differs = made.parts[i].first;
	size_t bytes = 0;
	for (const auto& [name, b] : made.parts)
		bytes += b.size();
	printf("Map data cache check: %s %s (%zu parts, %zu bytes)\n", kind, differs.empty() ? "identical" : ("DIFFER in " + differs).c_str(),
		made.parts.size(), bytes);
	return differs;
}

bool SettingOn()
{
	return g_settings.value("mapDataCache", true);
}

bool Enabled()
{
	return g_renderSettings.farLandCache && SettingOn() && !Directory().empty();
}

std::filesystem::path Directory()
{
	State& s = S();
	if (!s.testDir.empty())
		return s.testDir;
	if (g_userPath.empty())
		return {};
	return g_userPath / "mapcache";
}

void SetDirectoryForTest(const std::filesystem::path& dir)
{
	std::lock_guard<std::mutex> lock(S().lock);
	S().testDir = dir;
	S().pruned = false;
}

bool Load(const char* kind, const Key& key, Entry& entry)
{
	if (!Enabled())
		return false;
	State& s = S();
	std::lock_guard<std::mutex> lock(s.lock);
	if (!s.pruned) {
		s.pruned = true;
		Prune(Directory());
	}
	const std::filesystem::path p = EntryPath(kind, key);
	std::ifstream in(p, std::ios::binary);
	if (!in)
		return false;
	auto corrupt = [&](const char* why) {
		printf("Map data cache: %s damaged (%s): made again\n", p.filename().string().c_str(), why);
		return false;
	};
	EntryHeader hd{};
	if (!in.read((char*)&hd, sizeof(hd)))
		return corrupt("short");
	if (hd.magic != ENTRY_MAGIC || hd.format != FORMAT_VERSION)
		return corrupt("format");
	if (hd.key != key.a || hd.check != key.b)
		return corrupt("key");
	std::vector<uint8_t> packed((size_t)hd.packed), data;
	if (hd.packed && !in.read((char*)packed.data(), (std::streamsize)hd.packed))
		return corrupt("short");
	if (HashBytes(packed.data(), packed.size()) != hd.dataHash)
		return corrupt("contents");
	if (!UnpackZeros(packed.data(), packed.size(), data, (size_t)hd.size))
		return corrupt("packing");
	packed = {};
	in.close();
	// the parts: name length, name, size, bytes
	entry.parts.clear();
	size_t at = 0;
	auto read = [&](void* to, size_t n) {
		if (at + n > data.size())
			return false;
		memcpy(to, data.data() + at, n);
		at += n;
		return true;
	};
	for (uint32_t i = 0; i < hd.parts; i++) {
		uint32_t nameLen = 0;
		uint64_t size = 0;
		if (!read(&nameLen, 4) || nameLen > 256)
			return corrupt("parts");
		std::string name(nameLen, '\0');
		if (!read(name.data(), nameLen) || !read(&size, 8) || at + size > data.size())
			return corrupt("parts");
		std::vector<uint8_t> b(data.begin() + at, data.begin() + at + (size_t)size);
		at += (size_t)size;
		entry.parts.emplace_back(std::move(name), std::move(b));
	}
	// (used now: the last to go when the folder is pruned)
	std::error_code ec;
	std::filesystem::last_write_time(p, std::filesystem::file_time_type::clock::now(), ec);
	return true;
}

void Store(const char* kind, const Key& key, const Entry& entry, double buildMs)
{
	if (!Enabled())
		return;
	State& s = S();
	std::lock_guard<std::mutex> lock(s.lock);
	std::vector<uint8_t> data;
	auto put = [&](const void* p, size_t n) {
		const size_t at = data.size();
		data.resize(at + n);
		if (n)
			memcpy(data.data() + at, p, n);
	};
	for (const auto& [name, b] : entry.parts) {
		const uint32_t nameLen = (uint32_t)name.size();
		const uint64_t size = b.size();
		put(&nameLen, 4);
		put(name.data(), nameLen);
		put(&size, 8);
		put(b.data(), b.size());
	}
	EntryHeader hd{};
	hd.magic = ENTRY_MAGIC;
	hd.format = FORMAT_VERSION;
	hd.key = key.a;
	hd.check = key.b;
	hd.buildMs = (float)buildMs;
	hd.parts = (uint32_t)entry.parts.size();
	hd.size = data.size();
	const std::vector<uint8_t> packed = PackZeros(data);
	hd.packed = packed.size();
	hd.dataHash = HashBytes(packed.data(), packed.size());
	const std::filesystem::path p = EntryPath(kind, key);
	if (WriteAtomic(p, &hd, sizeof(hd), packed.data(), packed.size()))
		Prune(Directory());
	else
		printf("Map data cache: could not write %s\n", p.string().c_str());
}

}
