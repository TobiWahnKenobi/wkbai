// wkbai - missions as data (timeline step 17.11; the RE repo's docs/engine/mission-json.md)
// Licensed under the GNU General Public License 3

#pragma once

// A mission.json gives a mission's objectives, triggers, intro and outro, camera paths, text and
// settings as data. Missions::Compile turns it into ordinary game set script, the same keywords
// the original's missions use (MISSION_OBJECTIVES, GAME_TEXT_WINDOW, CAMERA_PATH, ACTION_SEQUENCE,
// EQUATION, LOCK_TIME, the interface switches, the objective markers, CONQUER_LEVEL), plus wkbai's
// SET_CAMPAIGN_FLAG, CAMPAIGN_FLAG and UNITS_NEAR_POSITION. The script is given to the game set
// as the files of an overridden folder ("Warrior Kings Game Set\wkbai mission", parsed after
// wkbai's patches, GameSet::parsePatches), and the mission's own text to Language (by keys of its
// own) for the game it is played in. A save game keeps both (its "mission" section), so a saved
// mission goes on as it was. "wkbai --mission compile <file>" writes the script out.

#include <nlohmann/json.hpp>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Server;

namespace Missions {
	// mission.json's "format" and the newest "version" this build reads
	inline constexpr const char* FORMAT = "wkbai mission";
	inline constexpr int VERSION = 1;
	// the game set folder the compiled script is given as (g_gameSetFolderOverrides)
	inline constexpr const char* FOLDER = "Warrior Kings Game Set\\wkbai mission";
	// the sequence a new game of the mission runs on its level (Server::startLevel)
	inline constexpr const char* START_SEQUENCE = "wkbai Mission Start";
	// the aliases of the mission's players: "Mission Player 1" ... (player 1 is the human's place)
	inline constexpr int PLAYERS = 8;

	struct Compiled {
		std::string id;
		// the game set script
		std::string script;
		// the mission's own text by key (Language::SetMissionText)
		std::unordered_map<std::string, std::string> texts;
		// "settings.environment" as EnvironmentSettings::apply names them (MapFolder::EnvironmentBlock)
		std::vector<std::pair<std::string, float>> environment;
		// "level": the level it is made for ("" none given: the campaign node's)
		std::string level;
	};

	// A mission.json read: "" when it can be compiled, else the first problem
	std::string Check(const nlohmann::json& mission);
	// Checked and compiled; false with the reason in `error`
	bool Compile(const nlohmann::json& mission, Compiled& out, std::string* error = nullptr);
	// A mission.json by game path (data.bcp, a mod, the user folder's saved folder), else by a path
	// on disk; checked and compiled
	bool LoadAndCompile(const std::string& path, Compiled& out, std::string* error = nullptr);

	// The mission of the next game (its script and text), until Deactivate
	void Activate(const Compiled& mission);
	void Deactivate();
	bool Active();
	const Compiled& ActiveMission();
	// the save game's "mission" section (JSON: id, script, texts), and back
	std::string SaveText();
	bool ActivateSaveText(const std::string& text);

	// A new game's level start (Server::startLevel): with a mission active and its start sequence
	// in the game set, the aliases "Mission Player <n>" are given to the level's players (id 1027,
	// the human's place, then the others by id) and the start sequence runs on the level
	void StartLevel(Server& server);

	// "wkbai --mission compile <file> [<out.cpp>]" and "wkbai --mission check <file>"; the exit code
	int RunCommandLine(const std::vector<std::string>& args);
}
