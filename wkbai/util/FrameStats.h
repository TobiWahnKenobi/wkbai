// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>
#include "vecmat.h"

// Frame times of the last frames (CPU wall time between two presented frames),
// used for the debug overlay and the benchmark report.
struct FrameStats {
	struct Summary {
		size_t frames = 0;
		double avgMs = 0, p50Ms = 0, p95Ms = 0, p99Ms = 0, maxMs = 0;
	};

	explicit FrameStats(size_t window = 300) : window(window) {}
	void frameEnd();
	void reset();
	Summary summarize() const;
	const std::vector<float>& frameTimes() const { return times; }

	size_t window; // 0 = keep every frame
private:
	std::vector<float> times;
	size_t next = 0;
	uint64_t lastTicksNS = 0;
};

extern FrameStats g_frameStats;

// Benchmark mode, enabled by the "benchmark" object in wkconfig.json:
//   "benchmark": { "saveGame": "<file in Save_Games>", "warmupFrames": 120, "frames": 600,
//                  "report": "benchmark.json" }
// "preset": "<Original|Low|Medium|High|Very high|Ultra>" sets that graphics quality first (not
// saved; GraphicsPresets.h ApplyBenchmarkPreset), "rayTracing": false as on a card without it
// The game loads the save game, skips the warm-up frames (counted once the map is loaded),
// records the frame times and writes the report, then quits. "frameBudgetMs" (default
// 16.667) sets the budget the report is checked against. With "paused": true the game clock
// stays at the save game's start, so every run renders the same frame (for comparing renderers).
// "camera": [x, y, z, pitch, yaw] holds the camera there; "screenshot": "<file.bmp>" saves the
// first recorded frame (after the warm-up).
// the GPU's time for the last frame whose timestamps came back (ms; < 0 unknown), from the
// Diligent renderer's timestamp queries: the benchmark report's gpu* values
extern double g_gpuFrameMs;
// the dynamic GI's passes in that frame (DiligentGI; < 0 unknown or off): the report's giGpu* values
extern double g_giGpuMs;
// the Ultra GI's lights from the emissive maps in the last frame (DiligentEnhancedSceneRenderer)
extern int g_giEmitterLights;
// the graphics memory in use (DXGI's CurrentUsage, every 30 frames; Direct3D 12 only; < 0 unknown):
// the report's vramMaxMB
extern double g_vramUsedMB;

bool BenchmarkEnabled();
bool BenchmarkCamera(Vector3& position, Vector3& orientation);
const char* BenchmarkScreenshotDue();
bool BenchmarkPaused();
const char* BenchmarkSaveGame();
void BenchmarkFrameEnd(bool worldLoaded);
// "restarts": n restarts the level n times, "restartFrame" frames (default 60) after each load,
// before the benchmark proper runs on the last one (a restart's loading time: each load's
// checkpoints in loading-times.load<k>.json); true once when one is due
bool BenchmarkRestartDue();
