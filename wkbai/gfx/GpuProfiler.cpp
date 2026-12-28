// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "GpuProfiler.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <map>

namespace {
	using Clock = std::chrono::steady_clock;

	// a scope as recorded in a frame: its path, depth, the stamps' indices, the CPU's time
	struct Record {
		std::string path;
		int depth;
		uint32_t begin, end; // NO_STAMP: without GPU times
		double cpuMs;
	};
	constexpr uint32_t NO_STAMP = ~0u;
	struct FrameRecords {
		std::vector<Record> records;
		uint32_t stamps = 0;
		uint64_t frame = 0;
		bool pending = false;
	};

	GpuTimestampSource* g_source = nullptr;
	// the slots, a ring: g_nextSlot the next frame's (the oldest one, when it still waits)
	FrameRecords g_frames[PROFILER_FRAMES];
	uint32_t g_nextSlot = 0;
	FrameRecords g_untimed; // a frame without a slot: the CPU's times alone
	FrameRecords* g_current = nullptr;
	uint32_t g_currentSlot = 0;
	bool g_stamping = false; // this frame has a slot of the source's
	std::map<std::string, int> g_calls; // this frame's, by path
	uint32_t g_openStamped = 0; // open scopes that still need their end's stamp
	ProfilerGpuCoverage g_coverage;
	struct Open { size_t record; Clock::time_point start; };
	std::vector<Open> g_stack;
	std::string g_path;

	std::vector<ProfileEntry> g_entries;
	std::map<std::string, size_t> g_index;
	std::vector<float> g_cpuHistory, g_gpuHistory;
	ProfileFrame g_slowest;
	constexpr size_t HISTORY = 300;

	ProfileEntry& entry(const std::string& path, int depth)
	{
		auto it = g_index.find(path);
		if (it != g_index.end())
			return g_entries[it->second];
		// in the order first seen (the frame's order), a part after its parent
		g_index[path] = g_entries.size();
		g_entries.push_back({});
		g_entries.back().name = path;
		g_entries.back().depth = depth;
		return g_entries.back();
	}

	void push(std::vector<float>& h, float v)
	{
		h.push_back(v);
		if (h.size() > HISTORY)
			h.erase(h.begin(), h.begin() + (h.size() - HISTORY));
	}

	// a finished frame's times into the entries (GPU: from the stamps, or unknown)
	void accumulate(FrameRecords& f, const std::vector<double>* stamps)
	{
		std::map<std::string, std::pair<double, double>> sums; // path -> gpu, cpu
		std::map<std::string, int> calls, depths, timed;
		for (const Record& r : f.records) {
			double gpu = -1.0;
			if (stamps && r.end < stamps->size() && r.begin < stamps->size())
				gpu = std::max(0.0, (*stamps)[r.end] - (*stamps)[r.begin]);
			auto& s = sums[r.path];
			if (gpu >= 0) {
				s.first += gpu;
				timed[r.path]++;
			}
			s.second += r.cpuMs;
			calls[r.path]++;
			depths[r.path] = r.depth;
		}
		// (tests: WKB_GPU_SPIKES=ms, every pass that took the GPU longer, by frame: Windows resets a
		// GPU that takes about 2 s over one command list)
		static const double spikes = [] { const char* e = getenv("WKB_GPU_SPIKES"); return e ? atof(e) : 0.0; }();
		if (spikes > 0 && stamps)
			for (auto& [path, s] : sums)
				if (s.first > spikes)
					printf("GPU spike: frame %llu, %s %.0f ms\n", (unsigned long long)f.frame, path.c_str(), s.first), fflush(stdout);
		double gpuFrame = 0.0;
		for (auto& [path, s] : sums) {
			ProfileEntry& e = entry(path, depths[path]);
			const bool gpuKnown = timed[path] > 0;
			e.gpuMs = gpuKnown ? s.first : -1.0;
			e.cpuMs = s.second;
			e.calls = calls[path];
			const double k = 0.08;
			if (gpuKnown)
				e.gpuAvg += (s.first - e.gpuAvg) * k;
			e.cpuAvg += (s.second - e.cpuAvg) * k;
			if (gpuKnown) {
				if (f.frame - e.lastFrame > 120 || s.first > e.gpuPeak)
					e.gpuPeak = s.first;
				else
					e.gpuPeak = std::max(s.first, e.gpuPeak * 0.995);
				e.gpuTotal += s.first;
				e.gpuFrames++;
			}
			e.cpuTotal += s.second;
			e.frames++;
			e.lastFrame = f.frame;
			if (e.depth == 0 && stamps)
				gpuFrame += s.first;
		}
		// the slowest frame on the CPU, its passes
		double cpuFrame = 0.0;
		for (auto& [path, s] : sums)
			if (depths[path] == 0)
				cpuFrame += s.second;
		if (cpuFrame > g_slowest.cpuMs) {
			g_slowest.frame = f.frame;
			g_slowest.cpuMs = cpuFrame;
			g_slowest.passes.clear();
			for (auto& [path, s] : sums)
				g_slowest.passes.push_back({ path, { s.second, timed[path] > 0 ? s.first : -1.0 } });
		}
		// entries not in this frame: their last times stay, marked by lastFrame
		if (stamps)
			push(g_gpuHistory, (float)gpuFrame);
	}
}

void ProfilerSetGpuSource(GpuTimestampSource* source)
{
	g_source = source;
}

void ProfilerBeginFrame(uint64_t frame, double frameCpuMs)
{
	if (frameCpuMs > 0)
		push(g_cpuHistory, (float)frameCpuMs);
	// (tests: WKB_GPU_LAG=n, the GPU's stamps taken as at least n frames late; WKB_GPU_SCOPES=n, n
	// scopes more in each frame)
	static const uint32_t testLag = [] { const char* e = getenv("WKB_GPU_LAG"); return e ? (uint32_t)atoi(e) : 0u; }();
	static const int testScopes = [] { const char* e = getenv("WKB_GPU_SCOPES"); return e ? atoi(e) : 0; }();
	// the last frame without a slot
	if (g_untimed.pending) {
		accumulate(g_untimed, nullptr);
		g_untimed.pending = false;
	}
	// the frames whose stamps are in, the oldest first; the first one still on the GPU ends it
	// (the later ones are too), and keeps its slot
	bool came = false;
	std::vector<double> stamps;
	for (uint32_t n = 0; n < PROFILER_FRAMES; n++) {
		const uint32_t i = (g_nextSlot + n) % PROFILER_FRAMES;
		FrameRecords& f = g_frames[i];
		if (!f.pending)
			continue;
		const auto result = !g_source || !f.stamps ? GpuTimestampSource::FAILED
			: frame < f.frame + testLag ? GpuTimestampSource::NOT_YET : g_source->read(i, f.stamps, stamps);
		if (result == GpuTimestampSource::NOT_YET)
			break;
		const bool ready = result == GpuTimestampSource::READY;
		accumulate(f, ready ? &stamps : nullptr);
		f.pending = false;
		if (ready) {
			came = true;
			g_coverage.behind = (uint32_t)(frame - f.frame);
			g_coverage.timed++;
		}
		else if (g_source && f.stamps)
			g_coverage.failed++;
	}
	if (came)
		g_coverage.gap = 0;
	else if (g_current && !g_current->records.empty()) // (a frame without passes, a menu's, asks for none)
		g_coverage.gap++;
	g_coverage.longestGap = std::max(g_coverage.longestGap, g_coverage.gap);
	// (said once a standstill, for the log of a player's game)
	if (g_coverage.gap == 300 && g_source)
		printf("GPU profiler: no GPU times for 300 frames (%u without a free slot, %u failed, %u scopes over the limit, at most %u stamps a frame)\n",
			g_coverage.slotsFull, g_coverage.failed, g_coverage.untimedScopes, g_coverage.mostStamps), fflush(stdout);
	g_coverage.frames++;
	g_stamping = g_source && !g_frames[g_nextSlot].pending;
	if (g_stamping || !g_source) {
		g_current = &g_frames[g_nextSlot];
		g_currentSlot = g_nextSlot;
		g_nextSlot = (g_nextSlot + 1) % PROFILER_FRAMES;
	}
	else {
		g_current = &g_untimed; // every slot waits for the GPU
		g_coverage.slotsFull++;
	}
	g_current->records.clear();
	g_current->stamps = 0;
	g_current->frame = frame;
	g_current->pending = true;
	g_openStamped = 0;
	g_calls.clear();
	g_stack.clear();
	g_path.clear();
	for (int i = 0; i < testScopes; i++) {
		PROFILE_SCOPE("Test scopes");
	}
}

void ProfilerBegin(const char* name)
{
	if (!g_current)
		return;
	Record r;
	r.depth = (int)g_stack.size();
	r.path = g_path.empty() ? std::string(name) : g_path + "/" + name;
	r.begin = r.end = NO_STAMP;
	r.cpuMs = 0.0;
	// (room for this scope's two stamps and the open scopes' ends)
	if (g_stamping && g_current->stamps + g_openStamped + 2 <= PROFILER_MAX_STAMPS && ++g_calls[r.path] <= PROFILER_MAX_CALLS) {
		r.begin = g_current->stamps++;
		g_openStamped++;
		g_source->stamp(g_currentSlot, r.begin);
	}
	else if (g_stamping)
		g_coverage.untimedScopes++;
	g_current->records.push_back(r);
	g_stack.push_back({ g_current->records.size() - 1, Clock::now() });
	g_path = r.path;
}

void ProfilerEnd()
{
	if (!g_current || g_stack.empty())
		return;
	const Open o = g_stack.back();
	g_stack.pop_back();
	Record& r = g_current->records[o.record];
	if (r.begin != NO_STAMP) {
		r.end = g_current->stamps++;
		g_openStamped--;
		g_source->stamp(g_currentSlot, r.end);
		g_coverage.mostStamps = std::max(g_coverage.mostStamps, g_current->stamps);
	}
	r.cpuMs = std::chrono::duration<double, std::milli>(Clock::now() - o.start).count();
	const size_t slash = r.path.find_last_of('/');
	g_path = slash == std::string::npos ? std::string() : r.path.substr(0, slash);
}

const std::vector<ProfileEntry>& ProfilerEntries() { return g_entries; }
const std::vector<float>& ProfilerCpuHistory() { return g_cpuHistory; }
const std::vector<float>& ProfilerGpuHistory() { return g_gpuHistory; }
const ProfileFrame& ProfilerSlowestFrame() { return g_slowest; }
const ProfilerGpuCoverage& ProfilerCoverage() { return g_coverage; }

void ProfilerResetTotals()
{
	for (ProfileEntry& e : g_entries) {
		e.gpuTotal = e.cpuTotal = 0.0;
		e.frames = e.gpuFrames = 0;
	}
	g_slowest = ProfileFrame();
	g_coverage = ProfilerGpuCoverage();
}
