// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "TimeManager.h"
#include "Localization.h"
#include "util/GSFileParser.h"
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <cmath>
#include "imgui/imgui.h"

void TimeManager::reset(game_time_t initialTime) {
	psCurrentTime = (uint32_t)(initialTime * 1000.0f);
	currentTime = previousTime = psCurrentTime / 1000.0f; elapsedTime = 0;
	timeSpeed = 1.0f;
	paused = true; lockCount = 1;
	previousSDLTime = SDL_GetTicks();
}

void TimeManager::load(GSFileParser &gsf) {
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string tag = gsf.nextTag();
		if (tag == "CURRENT_TIME") {
			currentTime = gsf.nextFloat();
			// (rounded: the float is the milliseconds over 1000, a little under them as often as over)
			psCurrentTime = (uint32_t)std::lround(currentTime * 1000.0);
		}
		else if (tag == "PREVIOUS_TIME")
			previousTime = gsf.nextFloat();
		else if (tag == "ELAPSED_TIME")
			elapsedTime = gsf.nextFloat();
		else if (tag == "PAUSED")
			paused = gsf.nextInt();
		else if (tag == "LOCK_COUNT")
			lockCount = gsf.nextInt();
		else if (tag == "END_TIME_MANAGER_STATE")
			break;
		gsf.advanceLine();
	}
}

void TimeManager::tick() {
	uint32_t nextSDLTime = SDL_GetTicks();
	uint32_t elapsedSDLTime = nextSDLTime - previousSDLTime;
	previousSDLTime = nextSDLTime;
	if (paused || scriptLocks) return;
	if (elapsedSDLTime >= 1000)
		elapsedSDLTime = 34;
	if (stepMs) {
		// at most 10 steps behind: a slow frame doesn't make the next ones catch up for long
		pendingMs = std::min(pendingMs + (uint32_t)roundf(elapsedSDLTime * timeSpeed), 10 * stepMs);
		return;
	}
	previousTime = currentTime;
	psCurrentTime += (uint32_t)roundf(elapsedSDLTime * timeSpeed);
	currentTime = (float)psCurrentTime / 1000.0f;
	elapsedTime = currentTime - previousTime;
}

bool TimeManager::step() {
	if (paused || scriptLocks || !stepMs || pendingMs < stepMs)
		return false;
	pendingMs -= stepMs;
	previousTime = currentTime;
	psCurrentTime += stepMs;
	currentTime = (float)psCurrentTime / 1000.0f;
	elapsedTime = currentTime - previousTime;
	return true;
}

void TimeManager::imgui() {
	ImGui::Begin(TrId("dev.time-manager", "Time Manager").c_str());
	ImGui::Value("Current time", currentTime);
	ImGui::Value("Previous time", previousTime);
	ImGui::Value("Elapsed time", elapsedTime);
	ImGui::DragFloat(TrId("dev.speed", "Speed").c_str(), &timeSpeed);
	ImGui::InputScalar("Lock count", ImGuiDataType_U32, &lockCount);
	ImGui::Checkbox(TrId("dev.paused", "Paused").c_str(), &paused);
	ImGui::End();
}