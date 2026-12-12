// wkbai - generated ground transitions (TransitionGen.h)
// Licensed under the GNU General Public License 3

#include "TransitionGen.h"
#include <functional>
#include "MapFolder.h"
#include "util/LoadingProgress.h"
#include "TrnTextureDb.h"
#include "MapMaterials.h"
#include "file.h"
#include "gfx/bitmap.h"
#include "gfx/Bc7Encode.h"
#include "util/StriCompare.h"
#include <nlohmann/json.hpp>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#include <stb_image_write.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <sstream>
#include <thread>

namespace fs = std::filesystem;
using json = nlohmann::json;

namespace {
	std::mutex g_mutex; // (the background map compile and the game may load a database at once)

	uint32_t Hash(uint32_t a, uint32_t b, uint32_t c)
	{
		uint32_t h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u ^ (c + 0x165667B1u) * 0xC2B2AE3Du;
		h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12; h *= 0x297A2D39u; h ^= h >> 15;
		return h;
	}
	// a picture's fingerprint: FNV-1a over its pixels (the stamp: a source replaced under the same
	// name and size, a mod's, is noticed; the name and size alone had missed it)
	template <class A, class B> std::string Fingerprint(const A& a, const B& b)
	{
		uint64_t h = 1469598103934665603ull;
		for (size_t i = 0; i < a.size(); i++) { h ^= a[i]; h *= 1099511628211ull; }
		for (size_t i = 0; i < b.size(); i++) { h ^= b[i]; h *= 1099511628211ull; }
		char buf[20];
		snprintf(buf, sizeof(buf), "%016llx", (unsigned long long)h);
		return buf;
	}
	float Unit(uint32_t h) { return (h >> 8) * (1.0f / 16777216.0f); }
	// value noise on a lattice, smooth between
	float Noise(float x, float y, uint32_t s)
	{
		const int ix = (int)std::floor(x), iy = (int)std::floor(y);
		const float fx = x - ix, fy = y - iy;
		const float u = fx * fx * (3 - 2 * fx), v = fy * fy * (3 - 2 * fy);
		auto at = [&](int a, int b) { return Unit(Hash(s, (uint32_t)(ix + a), (uint32_t)(iy + b))); };
		const float p = at(0, 0) + (at(1, 0) - at(0, 0)) * u, q = at(0, 1) + (at(1, 1) - at(0, 1)) * u;
		return p + (q - p) * v;
	}
	float Fbm(float x, float y, uint32_t s)
	{
		float sum = 0, amp = 0.5f, norm = 0;
		for (int i = 0; i < 4; i++) {
			sum += amp * Noise(x, y, s + (uint32_t)i * 977u);
			norm += amp;
			amp *= 0.5f;
			x *= 2.07f;
			y *= 2.07f;
		}
		return sum / norm;
	}
	float SmoothStep(float a, float b, float x)
	{
		const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
		return t * t * (3 - 2 * t);
	}

	// a pure group's pictures: (file, the 64-pixel cell's corner in the original 256-pixel atlas)
	struct Cell { std::string file; int x, y; };
	std::vector<Cell> CellsOf(const TerrainTextureGroup& g)
	{
		std::vector<Cell> out;
		for (const auto& [id, t] : g.textures)
			if (t && t->width == 64 && t->height == 64)
				out.push_back({ t->file, t->startx, t->starty });
		return out;
	}

	// A pair's 8 pictures: the corners that are B (picture corners 0 (u0, v0), 1 (u1, v0), 2 (u1, v1),
	// 3 (u0, v1), as the solver's), two variants of each
	const int PATTERNS[8] = { 0b0001, 0b0011, 0b0101, 0b0111, 0b0001, 0b0011, 0b0101, 0b0111 };
	// A triple's corner layouts: every way three groups share four corners up to the solver's turns
	// and flips (one group on two corners, side by side or across, each of the three): 6, two
	// variants of each = 12 pictures. Indices into the triple's groups per picture corner
	const int TRIPLE_LAYOUTS[6][4] = {
		{ 0, 0, 1, 2 }, { 1, 1, 2, 0 }, { 2, 2, 0, 1 }, // two corners side by side
		{ 0, 1, 0, 2 }, { 1, 2, 1, 0 }, { 2, 0, 2, 1 }, // two corners across
	};

	std::string Lower(std::string s)
	{
		for (char& c : s) c = (char)tolower((unsigned char)c);
		return s;
	}

	// the atlas's pixels (RGBA), its file as found (an HD replacement or the original)
	struct Atlas { Bitmap bmp; std::string source; };
	bool LoadAtlas(const std::string& file, Atlas& a)
	{
		const std::string path = "Maps\\Map_Textures\\" + file;
		a.source = Bitmap::replacementFile(path);
		if (!FileExists(a.source.c_str()))
			return false;
		a.bmp = Bitmap::loadBitmapExact(a.source.c_str()).convertToR8G8B8A8();
		return a.bmp.width >= 256 && a.bmp.height >= 64;
	}
	bool LoadBump(const std::string& file, Bitmap& b)
	{
		const size_t dot = file.rfind('.');
		const std::string path = "Maps\\Map_Textures\\" + (dot == std::string::npos ? file : file.substr(0, dot)) + "_BumpMap.pcx";
		if (!FileExists(path.c_str()))
			return false;
		b = Bitmap::loadBitmapExact(path.c_str());
		return b.format == BMFORMAT_P8 && b.width >= 256;
	}

	// a cell's pixel (RGBA) at (u, v) 0-1 in the cell, bilinear
	void Sample(const Bitmap& b, const Cell& c, float u, float v, float out[4])
	{
		const float s = b.width / 256.0f; // an HD atlas is the original's size times s
		const float cs = 64 * s;
		const float fx = c.x * s + std::clamp(u * cs - 0.5f, 0.0f, cs - 1.001f), fy = c.y * s + std::clamp(v * cs - 0.5f, 0.0f, cs - 1.001f);
		const int x0 = (int)fx, y0 = (int)fy;
		const int x1 = std::min(x0 + 1, b.width - 1), y1 = std::min(y0 + 1, b.height - 1);
		const float tx = fx - x0, ty = fy - y0;
		const uint8_t* p = b.pixels.data();
		for (int k = 0; k < 4; k++) {
			const float a = p[((size_t)y0 * b.width + x0) * 4 + k] + (p[((size_t)y0 * b.width + x1) * 4 + k] - p[((size_t)y0 * b.width + x0) * 4 + k]) * tx;
			const float d = p[((size_t)y1 * b.width + x0) * 4 + k] + (p[((size_t)y1 * b.width + x1) * 4 + k] - p[((size_t)y1 * b.width + x0) * 4 + k]) * tx;
			out[k] = a + (d - a) * ty;
		}
	}

	// The groups' shares at (u, v) of a picture whose corner k is group corner[k] (of n groups):
	// per group its corners' mix, a ragged edge by noise that fades out close to the picture's
	// border (so a side is the same function of its two corners on every picture: neighbours meet
	// without a seam, a triple's side exactly as the pair's picture of those two), a fine grain on the
	// edge (as the game's own fringes), then a soft ramp. With three groups the shares are sharpened
	// inside (the border kept), so the middle shows one ground rather than a mix of three.
	// (Version 1: a hard ramp 0.4-0.6 and the noise faded over a fifth of the picture: the borders
	// followed the tile grid in rounded squares.)
	// (Version 3: the ramp twice as wide, 0.12-0.88 for 0.30-0.70, the edge's wander by the noise
	// a third more (0.85 for 0.65), and the grounds' own relief in
	// it, h their bump maps' heights 0-1 here: the higher ground shows through the lower one first,
	// rock's stones through the grass, in a ragged fringe as the game's own transitions have. The
	// ramp over two fifths of a tile had drawn a hard line between grass and rock seen from the
	// usual height, the user's play test 17 of 17.9, 2026-12-08: "Sand and stone blend, and snow
	// and stone blend, but grass and stone do not". At the border both fade out as before, so a
	// side is still the same function of its corners on every picture.)
	void Shares(const int corner[4], int n, float u, float v, uint32_t seed, const float h[3], float out[3])
	{
		const float bw[4] = { (1 - u) * (1 - v), u * (1 - v), u * v, (1 - u) * v };
		const float border = std::min({ u, 1 - u, v, 1 - v });
		const float e = SmoothStep(0.0f, 0.10f, border);
		const float lo = 0.12f, hi = 0.88f;
		if (n == 2) {
			// (the pair's form: B's share by one noise and the two heights)
			float f = 0;
			for (int k = 0; k < 4; k++) f += corner[k] == 1 ? bw[k] : 0;
			const float nz = Fbm(u * 3.1f + 11.0f, v * 3.1f + 5.0f, seed) - 0.5f;
			const float grain = Noise(u * 22.0f + 3.0f, v * 22.0f + 7.0f, seed ^ 0x9e37u) - 0.5f;
			out[1] = SmoothStep(lo, hi, f + e * (0.85f * nz + 0.22f * grain + 0.6f * (h[1] - h[0])));
			out[0] = 1 - out[1];
			return;
		}
		float mean = 0;
		for (int g = 0; g < n; g++) mean += h[g] / n;
		float sum = 0;
		const float p = 1 + 2.0f * e;
		for (int g = 0; g < n; g++) {
			float f = 0;
			for (int k = 0; k < 4; k++) f += corner[k] == g ? bw[k] : 0;
			const uint32_t sg = seed + (uint32_t)g * 0x51ed27u;
			const float nz = Fbm(u * 3.1f + 11.0f, v * 3.1f + 5.0f, sg) - 0.5f;
			const float grain = Noise(u * 22.0f + 3.0f, v * 22.0f + 7.0f, sg ^ 0x9e37u) - 0.5f;
			const float w = SmoothStep(lo, hi, f + e * (0.85f * nz + 0.22f * grain + 0.6f * (h[g] - mean))) + 1e-4f * f;
			out[g] = std::pow(w, p);
			sum += out[g];
		}
		for (int g = 0; g < n; g++) out[g] /= sum;
	}

	bool WriteStamp(const fs::path& p, const json& j)
	{
		std::ofstream f(p, std::ios::binary);
		f << j.dump(1);
		return (bool)f;
	}

	// a generated group's pictures: per picture its corners (indices into the groups) and the
	// variant (which of each group's own pictures it takes)
	struct Layout { int corner[4]; int variant; };
	std::vector<Layout> LayoutsFor(int n)
	{
		std::vector<Layout> out;
		if (n == 2)
			for (int k = 0; k < 8; k++) {
				Layout l;
				for (int c = 0; c < 4; c++) l.corner[c] = (PATTERNS[k] >> c) & 1;
				l.variant = k / 4;
				out.push_back(l);
			}
		else
			for (int v = 0; v < 2; v++)
				for (const auto& t : TRIPLE_LAYOUTS) {
					Layout l;
					std::memcpy(l.corner, t, sizeof(l.corner));
					l.variant = v;
					out.push_back(l);
				}
		return out;
	}

	// a source file's pictures (colour and heights) and its stamp entry, loaded once for every group
	// that takes it; ok false: missing
	struct Source { bool ok = false; Atlas atlas; Bitmap bump; json stamp; };
	using Sources = std::map<std::string, Source>;
	const Source& SourceOf(Sources& sources, const std::string& file)
	{
		auto [it, isNew] = sources.try_emplace(file);
		Source& src = it->second;
		if (isNew && LoadAtlas(file, src.atlas) && LoadBump(file, src.bump)) {
			src.ok = true;
			src.stamp = { { "file", src.atlas.source }, { "size", src.atlas.bmp.width }, { "pixels", Fingerprint(src.atlas.bmp.pixels, src.bump.pixels) } };
		}
		return src;
	}

	// a group to be made: its sources (loaded, Sources) and stamp; then whether it is FRESH (made
	// already from the same sources), STALE (to be made) or MISSING (a source picture lacking)
	enum class Made { FRESH, STALE, MADE, MISSING };
	struct Plan {
		std::vector<std::vector<Cell>> cells;
		std::map<std::string, const Source*> sources;
		json stamp;
	};
	Made Prepare(const std::string& name, const std::vector<const TerrainTextureGroup*>& groups, int pairsVersion, const fs::path& dir, Sources& all, Plan& plan)
	{
		json sources = json::array();
		for (const TerrainTextureGroup* g : groups) {
			plan.cells.push_back(CellsOf(*g));
			if (plan.cells.back().empty())
				return Made::MISSING;
		}
		// the sources: each variant takes the groups' first and second pictures
		for (const std::vector<Cell>& list : plan.cells)
			for (const Cell& c : list) {
				if (plan.sources.count(c.file)) continue;
				const Source& src = SourceOf(all, c.file);
				if (!src.ok) return Made::MISSING;
				sources.push_back(src.stamp);
				plan.sources.emplace(c.file, &src);
			}
		plan.stamp = { { "generator", TransitionGen::VERSION }, { "pairs", pairsVersion }, { "sources", sources } };
		std::ifstream f(dir / (name + ".json"), std::ios::binary);
		std::stringstream ss;
		ss << f.rdbuf();
		const json old = json::parse(ss.str(), nullptr, false);
		if (f && !old.is_discarded() && old == plan.stamp && (fs::exists(dir / (name + ".dds")) || fs::exists(dir / (name + ".png")))
			&& fs::exists(dir / (name + "_BumpMap.png")))
			return Made::FRESH;
		return Made::STALE;
	}

	// makes Generated\<name>.dds (or .png) and _BumpMap.png from a prepared group (reads only its
	// plan: several are made at once, on their own threads)
	Made Make(const std::string& name, int n, const Plan& plan, const fs::path& dir)
	{
		const auto& cells = plan.cells;
		// the cell size: the largest source's (an HD pack's 256 pixels, else 64)
		int cs = 64;
		for (const auto& [f, src] : plan.sources) cs = std::max(cs, src->atlas.bmp.width / 4);
		const int W = cs * 4;
		std::vector<uint8_t> rgba((size_t)W * W * 4, 255);
		std::vector<uint8_t> bump(256 * 256, 128);
		const std::vector<Layout> layouts = LayoutsFor(n);
		for (int k = 0; k < (int)layouts.size(); k++) {
			const Layout& l = layouts[k];
			std::vector<const Cell*> src;
			std::vector<const Source*> from;
			for (int g = 0; g < n; g++) {
				src.push_back(&cells[g][l.variant % cells[g].size()]);
				from.push_back(plan.sources.at(src.back()->file));
			}
			const uint32_t seed = Hash(0x7a11u, (uint32_t)k, (uint32_t)std::hash<std::string>()(Lower(name)) & 0xffffffu);
			const int ox = (k % 4) * cs, oy = (k / 4) * cs;
			float w[3], px[3][4], hs[3] = { 0, 0, 0 };
			// the grounds' heights at (u, v): their bump maps (the original's size, 64 a cell), bilinear
			auto heights = [&](float u, float v) {
				for (int g = 0; g < n; g++) {
					const Bitmap& b = bumps[src[g]->file];
					const float fx = std::clamp(u * 64 - 0.5f, 0.0f, 62.999f), fy = std::clamp(v * 64 - 0.5f, 0.0f, 62.999f);
					const int x0 = (int)fx, y0 = (int)fy;
					const float tx = fx - x0, ty = fy - y0;
					auto at = [&](int x, int y) { return (float)b.pixels[(size_t)(src[g]->y + y) * b.width + src[g]->x + x]; };
					const float a = at(x0, y0) + (at(x0 + 1, y0) - at(x0, y0)) * tx;
					const float d = at(x0, y0 + 1) + (at(x0 + 1, y0 + 1) - at(x0, y0 + 1)) * tx;
					hs[g] = (a + (d - a) * ty) / 255.0f;
				}
			};
			for (int y = 0; y < cs; y++)
				for (int x = 0; x < cs; x++) {
					const float u = (x + 0.5f) / cs, v = (y + 0.5f) / cs;
					heights(u, v);
					Shares(l.corner, n, u, v, seed, hs, w);
					float o[3] = { 0, 0, 0 };
					for (int g = 0; g < n; g++) {
						Sample(from[g]->atlas.bmp, *src[g], u, v, px[g]);
						for (int c = 0; c < 3; c++) o[c] += px[g][c] * w[g];
					}
					uint8_t* d = &rgba[((size_t)(oy + y) * W + ox + x) * 4];
					for (int c = 0; c < 3; c++)
						d[c] = (uint8_t)std::clamp(o[c] + 0.5f, 0.0f, 255.0f);
				}
			// the bump map at the original size (64 a cell): the heights mixed alike
			for (int y = 0; y < 64; y++)
				for (int x = 0; x < 64; x++) {
					const float u = (x + 0.5f) / 64, v = (y + 0.5f) / 64;
					heights(u, v);
					Shares(l.corner, n, u, v, seed, hs, w);
					float h = 0;
					for (int g = 0; g < n; g++) {
						const Bitmap& b = from[g]->bump;
						h += b.pixels[(size_t)(src[g]->y + y) * b.width + src[g]->x + x] * w[g];
					}
					bump[(size_t)((k / 4) * 64 + y) * 256 + (k % 4) * 64 + x] = (uint8_t)std::clamp(h + 0.5f, 0.0f, 255.0f);
				}
		}
		std::error_code ec;
		fs::create_directories(dir, ec);
		// the colour as BC7 with every mip level (the renderer uploads it as it is); a PNG when the
		// DDS can't be written. The heights as an 8-bit grey PNG (the renderer makes the normals)
		fs::remove(dir / (name + ".dds"), ec);
		fs::remove(dir / (name + ".png"), ec);
		if (!Bc7::WriteDds(PathToUtf8(dir / (name + ".dds")), rgba.data(), W, W)) {
			fs::remove(dir / (name + ".dds"), ec);
			if (!stbi_write_png(PathToUtf8(dir / (name + ".png")).c_str(), W, W, 4, rgba.data(), W * 4))
				return Made::MISSING;
		}
		if (!stbi_write_png(PathToUtf8(dir / (name + "_BumpMap.png")).c_str(), 256, 256, 1, bump.data(), 256))
			return Made::MISSING;
		WriteStamp(dir / (name + ".json"), plan.stamp);
		printf("Generated transition %s: %d x %d pixels a picture (from %zu sources)\n", name.c_str(), cs, cs, plan.sources.size());
		return Made::MADE;
	}

	// a generated group to add: its base groups and name (a pair the game has: "<A>-<B>_GEN", its
	// patterns the game lacks: the solver takes a generated picture only for a corner pattern no
	// game picture has, a diagonal of GRASS1-MIDHILL1...); false: a group db doesn't have, or added
	struct Job { std::string name; std::vector<std::string> names; std::vector<const TerrainTextureGroup*> groups; Made state = Made::FRESH; Plan plan; };
	bool JobFor(const TerrainTextureDatabase& db, const std::vector<std::string>& names, Job& job)
	{
		job.names = names;
		for (const std::string& g : names) {
			auto it = db.groups.find(g);
			if (it == db.groups.end() || !it->second)
				return false;
			job.groups.push_back(it->second.get());
			job.name += (job.name.empty() ? "" : "-") + g;
		}
		if (names.size() == 2 && (db.groups.count(job.name) || db.groups.count(names[1] + "-" + names[0])))
			job.name += "_GEN";
		return !db.groups.count(job.name);
	}

	// the group's pictures into db (made already)
	void AddGroup(TerrainTextureDatabase& db, const Job& job)
	{
		auto g = std::make_unique<TerrainTextureGroup>();
		g->name = job.name;
		const std::vector<Layout> layouts = LayoutsFor((int)job.names.size());
		for (int k = 0; k < (int)layouts.size(); k++) {
			auto t = std::make_unique<TerrainTexture>();
			t->id = k;
			t->grp = g.get();
			// (a .pcx that isn't there: the loaders take its .dds or .png replacement, Bitmap::replacementFile)
			t->file = "Generated\\" + job.name + ".pcx";
			t->startx = (k % 4) * 64;
			t->starty = (k / 4) * 64;
			t->width = t->height = 64;
			for (int c = 0; c < 4; c++)
				t->genCorners[c] = job.names[layouts[k].corner[c]];
			g->textures.emplace(k, std::move(t));
		}
		db.groups.emplace(job.name, std::move(g));
	}

	std::function<void(int, int, const std::string&)> g_observer;

	// done of total groups made, name the last (empty: none yet): the loading screen (when a load
	// is on), the map compile's window (when this thread compiles), the console, a test's observer;
	// called on the thread that loads the database, now and then while the others make them
	void Report(int done, int total, const std::string& name)
	{
		if (!name.empty()) {
			printf("Making ground transitions %d of %d: %s\n", done, total, name.c_str());
			fflush(stdout);
		}
		const std::string label = "making ground transitions " + std::to_string(done) + " of " + std::to_string(total);
		if (LoadingActive()) {
			// (a one-off: made once, then cached; its time kept out of the next load's pacing)
			LoadingOneOffBegin("Making the ground transitions (once)");
			LoadingOneOffCount((size_t)done, (size_t)total); // (pumps a loading frame on the main thread)
		}
		// no load on (the host's lobby looking at a level): its connections kept up all the same
		// (LoadingSetWorkerPump: the guests would time out in the minute this takes)
		else
			LoadingTick();
		if (MapFolder::CompilingOnThisThread())
			MapFolder::ReportTransitions("the ground: " + label, done, total);
		if (g_observer && !name.empty())
			g_observer(done, total, name);
	}
}

void TransitionGen::SetProgressObserver(std::function<void(int, int, const std::string&)> observer)
{
	std::lock_guard<std::mutex> lock(g_mutex);
	g_observer = std::move(observer);
}

int TransitionGen::Add(TerrainTextureDatabase& db, const std::string& dbFile)
{
	std::lock_guard<std::mutex> lock(g_mutex);
	std::vector<std::string> warnings;
	const json data = MapMaterials::LoadMaterials(dbFile, json::object(), warnings);
	if (!data.contains("generatedTransitions") || !data["generatedTransitions"].is_object())
		return 0;
	const json& gt = data["generatedTransitions"];
	const int pairsVersion = gt.value("version", 1);
	const fs::path dir = g_userPath / "saved" / "Maps" / "Map_Textures" / "Generated";
	// first which groups are to be made (their count for the progress), then each made and added
	std::vector<Job> jobs;
	Sources sources;
	for (const char* list : { "pairs", "triples" }) {
		const size_t want = list[0] == 'p' ? 2 : 3;
		for (const json& p : gt.value(list, json::array())) {
			if (!p.is_array() || p.size() != want)
				continue;
			std::vector<std::string> names;
			for (const json& e : p)
				if (e.is_string()) names.push_back(e.get<std::string>());
			Job job;
			if (names.size() != want || !JobFor(db, names, job))
				continue;
			job.state = Prepare(job.name, job.groups, pairsVersion, dir, sources, job.plan);
			if (job.state == Made::MISSING)
				printf("Generated transition %s: a source picture is missing, left out\n", job.name.c_str());
			else
				jobs.push_back(std::move(job));
		}
	}
	std::vector<Job*> stale;
	for (Job& job : jobs)
		if (job.state == Made::STALE) stale.push_back(&job);
	const int toMake = (int)stale.size();
	if (toMake) {
		// made on worker threads (each group's pictures its own: the same pixels however many),
		// this thread reporting their count and pumping its loading frames meanwhile (the window
		// answers; a host's guests stay connected)
		const auto start = std::chrono::steady_clock::now();
		Report(0, toMake, std::string());
		std::atomic<int> next = 0;
		std::mutex doneMutex;
		std::vector<std::string> doneNames;
		auto work = [&]() {
			for (int i; (i = next++) < toMake;) {
				Job& job = *stale[i];
				try {
					job.state = Make(job.name, (int)job.names.size(), job.plan, dir);
				}
				catch (const std::exception& e) {
					printf("Generated transition %s: not made (%s), left out\n", job.name.c_str(), e.what());
					job.state = Made::MISSING;
				}
				std::lock_guard<std::mutex> lock(doneMutex);
				doneNames.push_back(job.name);
			}
		};
		const int threads = std::clamp((int)std::thread::hardware_concurrency() - 1, 1, std::min(toMake, 16));
		std::vector<std::thread> pool;
		for (int t = 0; t < threads; t++)
			pool.emplace_back(work);
		size_t reported = 0;
		try {
			for (;;) {
				std::vector<std::string> now;
				{
					std::lock_guard<std::mutex> lock(doneMutex);
					now.assign(doneNames.begin() + reported, doneNames.end());
				}
				for (const std::string& name : now)
					Report((int)++reported, toMake, name);
				if ((int)reported == toMake)
					break;
				Report((int)reported, toMake, std::string()); // (the frames go on between)
				std::this_thread::sleep_for(std::chrono::milliseconds(8));
			}
		}
		catch (...) {
			// (a background map compile cancelled: MapFolder::ReportProgress throws) the workers
			// finish the group they are on and take no other
			next = toMake;
			for (std::thread& t : pool)
				t.join();
			throw;
		}
		for (std::thread& t : pool)
			t.join();
		printf("Made %d ground transitions in %.1f s on %d threads\n", toMake,
			std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count(), threads);
		fflush(stdout);
	}
	int added = 0;
	for (Job& job : jobs) {
		if (job.state == Made::MISSING)
			continue;
		AddGroup(db, job);
		added++;
	}
	if (toMake && LoadingActive()) {
		LoadingOneOffCount((size_t)toMake, (size_t)toMake);
		LoadingOneOffEnd();
	}
	if (toMake && MapFolder::CompilingOnThisThread())
		MapFolder::ReportTransitions("the ground: ground transitions made", toMake, toMake);
	return added;
}
