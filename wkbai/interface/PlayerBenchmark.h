// wkbai - the player's graphics benchmark (Options > Graphics > Quality > Benchmark)
// Licensed under the GNU General Public License 3

#pragma once

#include <string>
#include <vector>
#include "../util/vecmat.h"

// A short fixed scene: an original level that every install has (SceneLevel), started from the
// main menu with the game paused, the camera turning once round its start position. The quality
// tiers (GraphicsPresets.h) are tried in turn from Low up, a few seconds each, until one misses
// the target (60 frames a second for 95 % of the frames, at the window's resolution, V-sync off
// while it runs); the highest that held it is suggested, with Accept and Cancel. Accept applies
// and saves it; Cancel, closing the window or leaving the game puts every setting back exactly as
// it was (nothing is saved while it runs). Not the test runs' "benchmark" of wkconfig.json
// (FrameStats.h), which stays as it was.
namespace PlayerBenchmark {
	// one tier's measurement
	struct TierResult {
		int tier = 0;
		size_t frames = 0;
		double frameP95Ms = 0, frameAvgMs = 0; // the frames' times (CPU, wall clock)
		double gpuP95Ms = -1;                  // the GPU's (timestamps; < 0 unknown)
		bool passed = false;
	};

	// the Options screen's request (FrontEnd "graphics_benchmark"): QuickStartMenu starts the scene
	void Request();
	bool TakeRequest();
	// the scene runs for the benchmark (from its start until Accept or Cancel)
	bool Active();
	// before each frame is drawn: the benchmark's camera (in: the camera as the level put it,
	// taken as the start; out: this frame's). False: not running.
	bool Camera(Vector3& position, Vector3& orientation);
	// each frame's end: measures and steps through the tiers
	void FrameEnd(bool worldLoaded);
	// the progress and result window; asks to leave the level when done ("exit_to_menu")
	void DrawUi(std::string& leaveAction);
	// once back in the main menu: open the Options screen at Graphics > Quality again
	bool TakeReturnToOptions();
	// the level left before it finished (Esc menu, closing): the settings put back
	void Abort();

	// The tier to suggest: the highest that passed; Original when none did. (Pure, for the tests.)
	int Suggest(const std::vector<TierResult>& results);
	// whether a tier's numbers hold the target frame time
	bool Holds(double frameP95Ms, double gpuP95Ms, double targetMs);
	// the scene's level from the levels the game lists (the first of a few known original levels,
	// else the first .lvl); empty: none
	std::string SceneLevel(const std::vector<std::string>& levels);
	// the next tier to try after one that passed or not (PRESET_CUSTOM: done). first: the run's
	// first tier (Low); a failed Low tries Original once.
	int NextTier(int tier, bool passed);
}
