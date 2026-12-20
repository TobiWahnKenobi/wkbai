// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

// Campaigns as data (timeline step 17.10; the RE repo's docs/engine/campaign-json.md):
// Campaigns\<id>\campaign.json, in a mod (mod format 3), in the user folder's saved folder or
// in the game data. The original's Kingmaker campaign is converted from its Campaigns\Kingmaker.cam
// and WKB.exe's province table (0x8c0268) when no campaign.json of it is found, so the game data
// is never copied; "wkbai --campaign convert" writes the conversion out as a file.

#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace Campaigns {
	// campaign.json's "format" and the newest "version" this build reads
	inline constexpr const char* FORMAT = "wkbai campaign";
	inline constexpr int VERSION = 1;

	// A campaign.json read and checked: "" when it can be played, else what is wrong (the first
	// problem). Fills in the defaults (kind "conquest", carry "all", replay true, ...) in `campaign`.
	std::string Check(nlohmann::json& campaign);

	// A .cam file (the original's campaign definition: FIRST_LEVEL, SKIRMISH, SYNOPSIS, LEVEL
	// blocks with NUM_GENERALS and CHOOSE_FROM) as a campaign.json. With id "Kingmaker" the
	// provinces of WKB.exe's table (region images, their places, the markers, the neighbours,
	// the text keys) and its story Generals (0x63a870) are added; for any other .cam, the levels
	// become chapters in the file's order.
	nlohmann::ordered_json ConvertCam(const std::string& camText, const std::string& id);

	// The campaigns that can be played, by id, sorted (Kingmaker first): Campaigns\<id>\campaign.json
	// in the game data and mods, and in the user folder's saved\Campaigns, and Kingmaker from its
	// .cam when there is no campaign.json of it
	std::vector<std::string> List();
	// A campaign by id, checked (Check); false with the reason in `error`
	bool Load(const std::string& id, nlohmann::json& out, std::string* error = nullptr);
	// Where Load found it: a game path ("Campaigns\Kingmaker\campaign.json") or
	// "converted from Campaigns\Kingmaker.cam"
	std::string SourceOf(const std::string& id);

	// A node (mission) of a loaded campaign by id, or nullptr
	const nlohmann::json* FindNode(const nlohmann::json& campaign, const std::string& nodeId);

	// The environment settings a campaign gives a node's game (the campaign's "environment" block,
	// then the calendar's season, then the node's own block), as EnvironmentSettings::apply names
	// them; `season`: the profile's date (0 spring ... 3 winter, -1 none). Empty for Kingmaker.
	std::vector<std::pair<std::string, float>> NodeEnvironment(const nlohmann::json& campaign, const std::string& nodeId, int season);

	// The calendar after a node was won: {year, season} moved on by "calendar.advance" ("none",
	// "season", "year" or a number of seasons); unchanged without a calendar
	void AdvanceDate(const nlohmann::json& campaign, int& year, int& season);
	// The calendar's start ({ "year": 1000, "season": "spring" }); false without a calendar
	bool StartDate(const nlohmann::json& campaign, int& year, int& season);

	// "wkbai --campaign convert [<id> [<file>]]" (the .cam as campaign.json, by default into the
	// user folder's exported\Campaigns\<id>\campaign.json) and "wkbai --campaign check <id>";
	// returns the process's exit code
	int RunCommandLine(const std::vector<std::string>& args);
}
