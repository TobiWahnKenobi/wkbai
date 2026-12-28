// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

// Per-pass frame timings: named scopes around the frame's passes (nested scopes are their
// parts), timed on the CPU and, with a renderer that has timestamp queries (the Diligent one),
// on the GPU. The GPU's times come back a few frames later, without waiting. Shown in the
// frame-time window (Ctrl+F12) and in the benchmark report ("gpuPassesMs", "cpuPassesMs").

#include <cstdint>
#include <string>
#include <vector>

struct ProfileEntry {
	std::string name;     // the scope's path ("Terrain/Water")
	int depth = 0;        // how deep it is nested (0: a pass of the frame)
	double gpuMs = 0.0;   // the last frame's (all its calls), -1 unknown
	double cpuMs = 0.0;
	double gpuAvg = 0.0, cpuAvg = 0.0; // smoothed over about a second
	double gpuPeak = 0.0;              // the highest of the last 2 seconds
	int calls = 0;
	// the benchmark's: summed over the frames recorded since ProfilerResetTotals
	double gpuTotal = 0.0, cpuTotal = 0.0;
	int frames = 0, gpuFrames = 0;
	uint64_t lastFrame = 0;
};

// The renderer's GPU timestamps (set by the Diligent renderer). The profiler has PROFILER_FRAMES
// slots of stamps and keeps a frame's slot until its stamps are read: when the GPU is further
// behind than that, the frames in between go without GPU times (before 2026-12-25 the slot was
// used again unread, so with the GPU always further behind no time ever came).
struct GpuTimestampSource {
	enum Result {
		READY,
		NOT_YET, // the GPU has not come to them: asked again in the next frame
		FAILED   // they will never come: the frame is given up
	};
	virtual ~GpuTimestampSource() {}
	// a timestamp now for the slot's query `index` (it makes more as needed)
	virtual void stamp(uint32_t slot, uint32_t index) = 0;
	// the slot's first `count` stamps in ms from the first, without waiting
	virtual Result read(uint32_t slot, uint32_t count, std::vector<double>& ms) = 0;
};

constexpr uint32_t PROFILER_FRAMES = 5; // the slots: how many frames can wait for their stamps
// the most stamps in a frame; a scope past them has no GPU time (the others keep theirs, the
// scopes already open their end)
constexpr uint32_t PROFILER_MAX_STAMPS = 640;
// the most calls of one scope that are stamped in a frame, so that one drawn very often leaves the
// others theirs
constexpr int PROFILER_MAX_CALLS = 32;

void ProfilerSetGpuSource(GpuTimestampSource* source);
// once a frame, before its first scope and after the last frame's present: reads the frames
// whose stamps are in, starts this frame's (frame: the renderer's frame index)
void ProfilerBeginFrame(uint64_t frame, double frameCpuMs);
void ProfilerBegin(const char* name);
void ProfilerEnd();
const std::vector<ProfileEntry>& ProfilerEntries();
// the frame times of the last frames (ms): the whole frame's on the CPU, and the GPU's sum of
// the passes (and the renderer's own whole-frame time, g_gpuFrameMs)
const std::vector<float>& ProfilerCpuHistory();
const std::vector<float>& ProfilerGpuHistory();
void ProfilerResetTotals();
// how the GPU's times came since the start or ProfilerResetTotals (the frame-time window's last
// line, the benchmark's "gpuTimes")
struct ProfilerGpuCoverage {
	uint32_t frames = 0;        // begun
	uint32_t timed = 0;         // whose GPU times came
	uint32_t longestGap = 0;    // the most frames in a row without new GPU times
	uint32_t slotsFull = 0;     // not stamped: every slot waited for the GPU
	uint32_t failed = 0;        // stamped, but the stamps could not be read
	uint32_t untimedScopes = 0; // past PROFILER_MAX_STAMPS or PROFILER_MAX_CALLS
	uint32_t mostStamps = 0;    // in a frame
	uint32_t gap = 0;           // frames since the last new GPU times
	uint32_t behind = 0;        // how many frames the GPU was behind when they came
};
const ProfilerGpuCoverage& ProfilerCoverage();
// the frame whose passes took the most CPU time since ProfilerResetTotals (the benchmark's
// "slowestFrame"): per pass its CPU and GPU time (GPU -1: unknown)
struct ProfileFrame {
	uint64_t frame = 0;
	double cpuMs = 0.0;
	std::vector<std::pair<std::string, std::pair<double, double>>> passes; // path, (cpu, gpu)
};
const ProfileFrame& ProfilerSlowestFrame();

struct ProfileScope {
	explicit ProfileScope(const char* name) { ProfilerBegin(name); }
	~ProfileScope() { ProfilerEnd(); }
	ProfileScope(const ProfileScope&) = delete;
	ProfileScope& operator=(const ProfileScope&) = delete;
};
#define PROFILE_CONCAT2(a, b) a##b
#define PROFILE_CONCAT(a, b) PROFILE_CONCAT2(a, b)
#define PROFILE_SCOPE(name) ProfileScope PROFILE_CONCAT(profileScope_, __LINE__)(name)
