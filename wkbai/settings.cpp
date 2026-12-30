// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "settings.h"
#include "Localization.h"
#include "util/util.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include "platform.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif

nlohmann::json g_settings;

static const std::filesystem::path configPath = "wkconfig.json";

static void ResetDefaultSettings()
{
	g_settings["gamePath"] = ".";
	// "gameVersion" is left out: main finds it from the game folder (a fixed 0, the original
	// Warrior Kings, had a new install read Battles' terrain as the original's: black tiles)
	g_settings["musicEnabled"] = true;
	g_settings["renderer"] = "diligent";
	g_settings["diligentBackend"] = "d3d12"; // or "vulkan"
	g_settings["enhancedGraphics"] = true;
	g_settings["vsync"] = true;
	g_settings["language"] = "auto"; // the system's, or the player is asked (Localization.h, Loc::Init)
}

static void WriteSettings()
{
	// whole or not at all: a crash or a power cut while it is written keeps the settings there were
	// (a cut-off wkconfig.json is a parsing error at every start, every setting lost)
	const std::string text = g_settings.dump(4);
	WriteFileWhole(configPath, text.data(), text.size());
}

void SaveSettings() {
	WriteSettings();
}

void LoadSettings() {

	if (!std::filesystem::exists(configPath)) {
		ResetDefaultSettings();
		WriteSettings();
		return;
	}

	std::ifstream file(configPath);
	if (file.good()) {
		try {
			file >> g_settings;
		}
		catch (const nlohmann::json::exception &exc) {
			Loc::InitForMessage();
			ShowErrorBox("wkbai", Tr("box.settings-parse", "The settings file wkconfig.json can't be read:") + "\n\n" + exc.what());
		}
	}
	else {
		Loc::InitForMessage();
		ShowErrorBox("wkbai", Tr("box.settings-open", "The settings file wkconfig.json could not be opened."));
	}
}