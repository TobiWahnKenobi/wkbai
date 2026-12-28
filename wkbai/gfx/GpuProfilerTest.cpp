// wkbai - test of the per-pass frame timings (GpuProfiler) with a simulated GPU
// Licensed under the GNU General Public License 3

#include "GpuProfiler.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace {
	// a GPU `lag` frames behind: a frame's stamps can be read that many frames later. Each stamp is
	// one step of the frame's own length after the one before
	struct FakeGpu : GpuTimestampSource {
		uint64_t now = 0;
		uint32_t lag = 2, most = 0;
		int overwritten = 0;
		bool fail = false;
		uint64_t stampedAt[PROFILER_FRAMES] = {};
		double step[PROFILER_FRAMES] = {};
		bool unread[PROFILER_FRAMES] = {};
		void stamp(uint32_t slot, uint32_t index) override {
			if (index == 0) {
				overwritten += unread[slot];
				unread[slot] = true;
				stampedAt[slot] = now;
				step[slot] = 1.0 + (double)(now % 7);
			}
			most = std::max(most, index + 1);
		}
		Result read(uint32_t slot, uint32_t count, std::vector<double>& ms) override {
			if (fail) {
				unread[slot] = false;
				return FAILED;
			}
			if (now < stampedAt[slot] + lag)
				return NOT_YET;
			unread[slot] = false;
			ms.resize(count);
			for (uint32_t i = 0; i < count; i++)
				ms[i] = i * step[slot];
			return READY;
		}
	};
}

void Test_GpuProfiler()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok) failures++;
		printf("GPUPROFILER %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
		fflush(stdout);
	};
	auto find = [](const char* name) -> const ProfileEntry* {
		for (const ProfileEntry& e : ProfilerEntries())
			if (e.name == name)
				return &e;
		return nullptr;
	};
	FakeGpu gpu;
	ProfilerSetGpuSource(&gpu);
	// frames of a pass with `parts` parts, then a last pass; how often the first pass's GPU time changed
	// (distinct: the parts each their own name)
	bool distinct = false;
	auto run = [&](int frames, int parts) {
		int changes = 0;
		double last = -2.0;
		for (int i = 0; i < frames; i++) {
			gpu.now++;
			ProfilerBeginFrame(gpu.now, 16.0);
			if (const ProfileEntry* e = find("Outer"); e && e->gpuMs >= 0 && e->gpuMs != last) {
				changes++;
				last = e->gpuMs;
			}
			{
				PROFILE_SCOPE("Outer");
				for (int p = 0; p < parts; p++) {
					const std::string part = distinct ? "Part " + std::to_string(p) : "Part";
					PROFILE_SCOPE(part.c_str());
				}
			}
			PROFILE_SCOPE("Last");
		}
		return changes;
	};
	auto text = [](const char* what, int changes) {
		const ProfilerGpuCoverage& c = ProfilerCoverage();
		return std::string(what) + " (" + std::to_string(c.timed) + " of " + std::to_string(c.frames) + " frames timed, " + std::to_string(changes)
			+ " changes, longest gap " + std::to_string(c.longestGap) + ", " + std::to_string(c.untimedScopes) + " scopes over the limit)";
	};

	run(20, 3);
	ProfilerResetTotals();
	int changes = run(200, 3);
	check(ProfilerCoverage().timed == 200 && changes > 190 && ProfilerCoverage().longestGap == 0, text("the GPU 2 frames behind: every frame timed", changes));
	{
		// a pass of 3 parts: 7 steps from its begin to its end; the last pass 1
		const ProfileEntry *o = find("Outer"), *p = find("Outer/Part"), *l = find("Last");
		check(o && p && l && std::fabs(o->gpuMs - 7.0 * l->gpuMs) < 1e-9 && std::fabs(p->gpuMs - 3.0 * l->gpuMs) < 1e-9 && p->calls == 3, "a pass's, its parts' and the next pass's times");
	}
	for (uint32_t lag : { 5u, 6u, 8u, 20u }) {
		gpu.lag = lag;
		run(60, 3);
		ProfilerResetTotals();
		changes = run(400, 3);
		check(ProfilerCoverage().timed >= 400 * PROFILER_FRAMES / (lag + 1) - 10 && changes > 40 && ProfilerCoverage().longestGap <= lag,
			text(("the GPU " + std::to_string(lag) + " frames behind: the times keep coming").c_str(), changes));
	}
	check(gpu.overwritten == 0, "no frame's stamps written over unread");
	gpu.lag = 2;
	run(60, 3);
	ProfilerResetTotals();
	changes = run(200, 1000);
	check(ProfilerCoverage().timed >= 195 && changes > 150 && ProfilerCoverage().untimedScopes > 0 && find("Last")->gpuMs > 0,
		text("a part called 1000 times in a frame: the passes after it keep their times", changes));
	distinct = true;
	ProfilerResetTotals();
	changes = run(200, 400);
	check(ProfilerCoverage().timed >= 195 && changes > 150 && ProfilerCoverage().untimedScopes > 0 && gpu.most > PROFILER_MAX_STAMPS - 4 && gpu.most <= PROFILER_MAX_STAMPS,
		text("400 different parts in a frame: only the scopes over the limit go without", changes));
	distinct = false;
	{
		const ProfileEntry* o = find("Outer");
		check(o && o->gpuMs > 0, "the pass open at the limit has its end");
	}
	gpu.fail = true;
	run(30, 3);
	gpu.fail = false;
	run(10, 3);
	ProfilerResetTotals();
	changes = run(100, 3);
	check(ProfilerCoverage().timed == 100, text("after stamps that could not be read, the times come again", changes));

	ProfilerSetGpuSource(nullptr);
	if (failures)
		printf("GPUPROFILER FAILED (%d)\n", failures);
	else
		printf("GPUPROFILER passed\n");
}
