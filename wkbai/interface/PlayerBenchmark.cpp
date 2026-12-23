// wkbai - the player's graphics benchmark (Options > Graphics > Quality > Benchmark)
// Licensed under the GNU General Public License 3

#include "PlayerBenchmark.h"
#include "../gfx/GraphicsPresets.h"
#include "../gfx/RenderSettings.h"
#include "../util/FrameStats.h"
#include "../settings.h"
#include "../window.h"
#include "../imgui/imgui.h"
#include <SDL3/SDL_timer.h>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>

namespace PlayerBenchmark {

namespace {
	enum State { IDLE, LOADING, WARMUP, RECORD, RESULT };
	State state = IDLE;
	bool requested = false, returnToOptions = false;
	RenderSettings saved;            // the settings before it started: Cancel puts them back
	int tier = PRESET_LOW;
	std::vector<TierResult> results;
	int suggestion = PRESET_ORIGINAL;
	uint64_t phaseStartNS = 0, lastFrameNS = 0;
	int phaseFrames = 0, settleFrames = 0;
	std::vector<float> frameTimes, gpuTimes;
	bool cameraTaken = false;
	Vector3 basePosition, baseOrientation;
	float yaw = 0.0f;

	// test runs: "playerBenchmarkTest": { "choose": "accept" or "cancel", "warmupSeconds",
	// "recordSeconds" } starts it from the main menu, answers the result itself and quits
	nlohmann::json testConfig() { return g_settings.value("playerBenchmarkTest", nlohmann::json()); }
	bool testing() { return testConfig().is_object(); }
	double warmupSeconds(bool first)
	{
		const double s = testing() ? testConfig().value("warmupSeconds", 1.0) : 1.5;
		return first ? s + 1.5 : s; // (the first tier: the shaders of the level's first frames too)
	}
	double recordSeconds() { return testing() ? testConfig().value("recordSeconds", 2.0) : 4.0; }
	double targetMs()
	{
		const double fps = std::clamp(g_settings.value("benchmarkTargetFps", 60.0), 20.0, 360.0);
		return 1000.0 / fps;
	}
	double seconds(uint64_t fromNS) { return (double)(SDL_GetTicksNS() - fromNS) / 1e9; }

	double percentile(std::vector<float> v, double p)
	{
		if (v.empty())
			return -1.0;
		std::sort(v.begin(), v.end());
		const size_t i = (size_t)(p * (double)(v.size() - 1) + 0.5);
		return v[std::min(i, v.size() - 1)];
	}

	void startTier(int t)
	{
		tier = t;
		RenderSettings rs = saved;
		ApplyGraphicsPreset(rs, t, g_gpuInfo.rayTracing);
		rs.vsync = false;          // (the frames as fast as they come)
		rs.fpsLimit = 0;
		rs.applyExtendMap();       // (the far land built now, in the warm-up's first frame)
		g_renderSettings = rs;
		state = WARMUP;
		phaseStartNS = SDL_GetTicksNS();
		phaseFrames = 0;
		printf("PLAYERBENCH tier %s: warming up\n", GraphicsPresetName(t));
		fflush(stdout);
	}

	void finishTier()
	{
		TierResult r;
		r.tier = tier;
		r.frames = frameTimes.size();
		r.frameP95Ms = percentile(frameTimes, 0.95);
		double sum = 0;
		for (float f : frameTimes) sum += f;
		r.frameAvgMs = frameTimes.empty() ? 0.0 : sum / frameTimes.size();
		r.gpuP95Ms = percentile(gpuTimes, 0.95);
		r.passed = Holds(r.frameP95Ms, r.gpuP95Ms, targetMs());
		results.push_back(r);
		printf("PLAYERBENCH tier %s: %zu frames, avg %.2f ms, p95 %.2f ms, GPU p95 %.2f ms: %s (target %.2f ms)\n",
			GraphicsPresetName(tier), r.frames, r.frameAvgMs, r.frameP95Ms, r.gpuP95Ms, r.passed ? "holds" : "misses", targetMs());
		const int next = NextTier(tier, r.passed);
		if (next != PRESET_CUSTOM) {
			startTier(next);
			return;
		}
		suggestion = Suggest(results);
		state = RESULT;
		g_renderSettings = saved; // (shown as the player has it while the result is read)
		printf("PLAYERBENCH suggestion: %s\n", GraphicsPresetName(suggestion));
		fflush(stdout);
	}

	void finish(bool accept, std::string& leaveAction)
	{
		if (accept) {
			RenderSettings rs = saved;
			ApplyGraphicsPreset(rs, suggestion, g_gpuInfo.rayTracing);
			rs.applyExtendMap();
			g_renderSettings = rs;
			g_renderSettings.save();
		}
		else
			g_renderSettings = saved;
		printf("PLAYERBENCH %s: %s\n", accept ? "accepted" : "cancelled", accept ? GraphicsPresetName(suggestion) : "the settings as they were");
		fflush(stdout);
		state = IDLE;
		returnToOptions = true;
		leaveAction = "exit_to_menu";
		if (testing())
			g_windowQuit = true;
	}
}

void Request()
{
	requested = true;
	saved = g_renderSettings;
	results.clear();
	cameraTaken = false;
	settleFrames = 0;
	lastFrameNS = 0;
	state = LOADING;
	printf("PLAYERBENCH requested (target %.2f ms)\n", targetMs());
}

bool TakeRequest()
{
	// (test runs: requested by the configuration, once)
	static bool testStarted = false;
	if (!testStarted && testing() && state == IDLE) {
		testStarted = true;
		Request();
	}
	const bool r = requested;
	requested = false;
	return r;
}

bool Active() { return state != IDLE; }

bool Camera(Vector3& position, Vector3& orientation)
{
	if (state != WARMUP && state != RECORD && state != RESULT)
		return false;
	if (!cameraTaken) {
		cameraTaken = true;
		basePosition = position;
		baseOrientation = orientation;
	}
	position = basePosition;
	orientation = baseOrientation;
	orientation.y += yaw;
	return true;
}

void FrameEnd(bool worldLoaded)
{
	if (state == IDLE || state == RESULT)
		return;
	const uint64_t now = SDL_GetTicksNS();
	const float dt = lastFrameNS ? (float)((double)(now - lastFrameNS) / 1e6) : 0.0f;
	lastFrameNS = now;
	if (state == LOADING) {
		// a few frames after the level appeared (its first frames load textures and shaders)
		if (worldLoaded && ++settleFrames >= 30)
			startTier(PRESET_LOW);
		return;
	}
	phaseFrames++;
	if (state == WARMUP) {
		yaw = 0.0f;
		if (phaseFrames >= 60 && seconds(phaseStartNS) >= warmupSeconds(results.empty() && tier == PRESET_LOW)) {
			state = RECORD;
			phaseStartNS = now;
			phaseFrames = 0;
			frameTimes.clear();
			gpuTimes.clear();
		}
		return;
	}
	// RECORD: once round, the same path for every tier
	const double t = seconds(phaseStartNS) / recordSeconds();
	yaw = (float)(std::min(t, 1.0) * 2.0 * 3.14159265358979);
	if (phaseFrames > 1)
		frameTimes.push_back(dt);
	if (g_gpuFrameMs >= 0.0)
		gpuTimes.push_back((float)g_gpuFrameMs);
	if (t >= 1.0)
		finishTier();
}

void DrawUi(std::string& leaveAction)
{
	if (state == IDLE)
		return;
	const ImVec2 display = ImGui::GetIO().DisplaySize;
	const bool result = state == RESULT;
	ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, result ? display.y * 0.4f : display.y * 0.12f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowSize(ImVec2(std::min(result ? 620.0f : 460.0f, display.x - 40.0f), 0.0f), ImGuiCond_Always);
	if (ImGui::Begin("Graphics benchmark###playerBenchmark", nullptr,
		ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings)) {
		if (!result) {
			if (state == LOADING)
				ImGui::TextUnformatted("Preparing the scene...");
			else {
				const int step = (int)results.size() + 1;
				ImGui::Text("Trying %s (%d of up to %d)", GraphicsPresetName(tier), step, tier == PRESET_ORIGINAL ? step : step + (PRESET_ULTRA - tier));
				const double total = warmupSeconds(results.empty() && tier == PRESET_LOW) + recordSeconds();
				const double done = state == WARMUP ? std::min(seconds(phaseStartNS), warmupSeconds(results.empty() && tier == PRESET_LOW))
					: warmupSeconds(results.empty() && tier == PRESET_LOW) + seconds(phaseStartNS);
				ImGui::ProgressBar((float)std::clamp(done / total, 0.0, 1.0), ImVec2(-1.0f, 0.0f), state == WARMUP ? "warming up" : "measuring");
			}
			ImGui::TextWrapped("Target: %.0f frames a second for 95 %% of the frames, at %d x %d. V-sync is off while it runs.",
				1000.0 / targetMs(), g_windowWidth, g_windowHeight);
			if (ImGui::Button("Cancel")) {
				finish(false, leaveAction);
			}
		}
		else {
			if (ImGui::BeginTable("tiers", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
				ImGui::TableSetupColumn("Quality");
				ImGui::TableSetupColumn("Frame time (95 %)");
				ImGui::TableSetupColumn("Graphics card (95 %)");
				ImGui::TableSetupColumn("Holds the target");
				ImGui::TableHeadersRow();
				for (const TierResult& r : results) {
					ImGui::TableNextRow();
					ImGui::TableNextColumn(); ImGui::TextUnformatted(GraphicsPresetName(r.tier));
					ImGui::TableNextColumn(); ImGui::Text("%.1f ms (%.0f fps)", r.frameP95Ms, r.frameP95Ms > 0 ? 1000.0 / r.frameP95Ms : 0.0);
					ImGui::TableNextColumn();
					if (r.gpuP95Ms >= 0) ImGui::Text("%.1f ms", r.gpuP95Ms); else ImGui::TextUnformatted("-");
					ImGui::TableNextColumn(); ImGui::TextUnformatted(r.passed ? "yes" : "no");
				}
				ImGui::EndTable();
			}
			ImGui::Spacing();
			ImGui::TextWrapped("Suggested: %s. Accept sets the graphics quality to %s and saves it; Cancel keeps your settings exactly as they were.",
				GraphicsPresetName(suggestion), GraphicsPresetName(suggestion));
			ImGui::TextWrapped("Building shadow detail and texture filtering take effect from the next map, so they were measured as you have them now.");
			if (suggestion == PRESET_ULTRA && !g_gpuInfo.rayTracing)
				ImGui::TextWrapped("Your graphics card has no ray tracing: Ultra keeps Very high's shadows and reflections.");
			bool accept = ImGui::Button("Accept"), cancel = false;
			ImGui::SameLine();
			cancel = ImGui::Button("Cancel");
			if (testing()) {
				accept = testConfig().value("choose", std::string("accept")) == "accept";
				cancel = !accept;
			}
			if (accept || cancel)
				finish(accept, leaveAction);
		}
	}
	ImGui::End();
}

bool TakeReturnToOptions()
{
	const bool r = returnToOptions;
	returnToOptions = false;
	return r;
}

void Abort()
{
	if (state == IDLE)
		return;
	g_renderSettings = saved;
	state = IDLE;
	printf("PLAYERBENCH cancelled: the level was left\n");
}

int Suggest(const std::vector<TierResult>& list)
{
	int best = PRESET_ORIGINAL;
	for (const TierResult& r : list)
		if (r.passed && r.tier > best)
			best = r.tier;
	return best;
}

bool Holds(double frameP95Ms, double gpuP95Ms, double targetMs)
{
	// (a hair's breadth over: the timer's and the display's jitter)
	const double limit = targetMs * 1.02;
	return frameP95Ms > 0.0 && frameP95Ms <= limit && (gpuP95Ms < 0.0 || gpuP95Ms <= limit);
}

std::string SceneLevel(const std::vector<std::string>& levels)
{
	auto lower = [](std::string s) { for (char& c : s) c = (char)std::tolower((unsigned char)c); return s; };
	for (const char* wanted : { "2 Player 4 Peaks.lvl", "2 Player Forking River.lvl", "8 Player Continent.lvl" })
		for (const std::string& l : levels)
			if (lower(l) == lower(wanted))
				return l;
	for (const std::string& l : levels)
		if (l.size() > 4 && lower(l.substr(l.size() - 4)) == ".lvl")
			return l;
	return std::string();
}

int NextTier(int t, bool passed)
{
	if (t == PRESET_LOW && !passed)
		return PRESET_ORIGINAL; // (whether even the original's look holds it)
	if (t == PRESET_ORIGINAL || !passed || t >= PRESET_ULTRA)
		return PRESET_CUSTOM;
	return t + 1;
}

}
