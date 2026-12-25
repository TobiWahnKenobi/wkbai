// wkbai - the test of missions and cinematics from data (Mission.h, Campaign.h; step 17.11)
// Licensed under the GNU General Public License 3

#include "Campaign.h"
#include "Mission.h"
#include "file.h"
#include "server.h"
#include "settings.h"
#include "gameset/gameset.h"
#include "gameset/GameTextWindow.h"
#include "gameset/ScriptContext.h"
#include "interface/CampaignProfile.h"
#include "interface/QuickSkirmishMenu.h"
#include "terrain.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <map>
#include <string>

void LoadBCP(const char* fn);
extern int g_testExitCode; // test.cpp

namespace {
	const char* const LEVEL = "Save_Games\\2 Player 4 Peaks.lvl";

	void Step(Server& server, float seconds)
	{
		server.timeManager.stepMs = 20;
		const int steps = (int)(seconds * 50.0f + 0.5f);
		for (int i = 0; i < steps; i++) {
			server.timeManager.pendingMs = server.timeManager.stepMs;
			if (server.timeManager.step())
				server.simulate();
		}
	}
	// the characters of a player: where they stand on average (x, z)
	std::pair<float, float> PlayerCentre(Server& server, uint32_t playerId)
	{
		double x = 0, z = 0;
		int n = 0;
		auto walk = [&](CommonGameObject* obj, auto& self) -> void {
			for (const auto& [type, list] : obj->children)
				for (CommonGameObject* c : list) {
					if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
						x += c->position.x;
						z += c->position.z;
						n++;
					}
					self(c, self);
				}
		};
		if (ServerGameObject* p = server.findObject(playerId))
			walk(p, walk);
		return n ? std::make_pair((float)(x / n), (float)(z / n)) : std::make_pair(0.0f, 0.0f);
	}
	// a campaign node's game: campaign mode, the player at position 1, the flags given
	void StartMissionGame(Server& server, const std::map<std::string, float>& flags)
	{
		server.loadSaveGame(LEVEL);
		g_settings["simSeed"] = 5;
		QuickSkirmishMenu skirmish;
		skirmish.campaignProfile = true;
		skirmish.campaignLevel = "2 Player 4 Peaks.lvl";
		skirmish.changeSettingsForLevel("2 Player 4 Peaks.lvl");
		std::vector<QuickSkirmishMenu::Slot> slots(2);
		slots[0].type = QuickSkirmishMenu::Slot::HUMAN;
		slots[1].type = QuickSkirmishMenu::Slot::EMPTY;
		skirmish.setSlots(slots);
		skirmish.campaignFlags = flags;
		server.timeManager.unpause();
		server.timeManager.stepMs = 20;
		skirmish.applySettings(server);
	}
	// the text windows shown to a player (GAME_TEXT_WINDOW indices), the newest last by index
	std::vector<int> Shown(Server& server, uint32_t player)
	{
		auto it = server.textWindowsShown.find(player);
		return it == server.textWindowsShown.end() ? std::vector<int>() : std::vector<int>(it->second.begin(), it->second.end());
	}
	// a window's button pressed by the player (as Server's NETSRVMSG_GAME_TEXT_WINDOW_BUTTON_CLICKED),
	// the window then closed (its CLOSE_WINDOW, which the client sends as a hide)
	void Press(Server& server, uint32_t player, int window, int button)
	{
		ServerGameObject* p = server.findObject(player);
		const GameTextWindow& w = server.gameSet->gameTextWindows[window];
		if (!p || button >= (int)w.buttons.size())
			return;
		server.hideGameTextWindow(p, window);
		SrvScriptContext ctx(&server, p);
		w.buttons[button].onClickSequence.run(&ctx);
	}
	int WindowWithButtons(Server& server, uint32_t player, size_t buttons)
	{
		for (int w : Shown(server, player))
			if (server.gameSet->gameTextWindows[w].buttons.size() == buttons)
				return w;
		return -1;
	}
	float Flag(Server& server, const std::string& name)
	{
		auto it = server.campaignFlags.find(name);
		return it == server.campaignFlags.end() ? -1.0f : it->second;
	}
	float LevelItem(Server& server, const std::string& name)
	{
		const int item = server.gameSet->items.names.getIndex(name);
		return item < 0 || !server.getLevel() ? -1.0f : server.getLevel()->getItem(item);
	}
}

// Missions and cinematics from data (Mission.h, Campaign.h; the RE repo's docs/engine/mission-json.md):
//  - campaign.json version 2: a branching campaign is accepted (version 1 refuses it), its
//    intro/outro steps made lists, "next" a shorthand for the outcome "*"; wrong files refused;
//  - Campaigns::Available: the nodes by outcome and flags (branching), conquest and chapters as
//    before (Kingmaker: Angland, then Aquilos);
//  - mission.json's checks; a mission compiled into game set script that the game set reads;
//  - the mission played on 4 Peaks in campaign mode: the players' aliases, the start actions, the
//    intro (time locked, interface off, its window; OK unlocks), a trigger reading a carried
//    flag, a "near" trigger (objective done, its marker gone, a flag added to), a cinematic
//    ending by its time, a trigger enabled by another, a choice window whose button wins with an
//    outcome; saved halfway and loaded: the flags, the script and the triggers go on, the other
//    choice wins with the other outcome; without a mission no start sequence;
//  - the sample campaign (samples\JarlsFord beside the exe, where the build copies it): it loads, every mission
//    compiles, its branches lead where they should, and its first mission starts.
void Test_MissionJson()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok) failures++;
		printf("MISSION %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
		fflush(stdout);
	};
	using json = nlohmann::json;
	LoadBCP("data.bcp");

	// ---- campaign.json version 2: branching ----
	const json branching = json::parse(R"({
		"format": "wkbai campaign", "version": 2, "id": "Branch", "kind": "branching",
		"flags": { "mercy": 0 },
		"intro": { "text": "Long ago..." },
		"nodes": [
			{ "id": "ford", "level": "a.lvl", "mission": "ford.mission.json",
			  "intro": [ { "text": "The ford" }, { "level": "b.lvl", "mission": "ford-intro.mission.json" } ],
			  "outcomes": {
				"spared": { "next": "keep", "flags": { "mercy": 1 }, "outro": { "text": "You spared him." } },
				"razed": { "next": ["burning"] }
			  } },
			{ "id": "keep", "level": "a.lvl", "next": [ { "node": "end", "if": { "mercy": 1 } }, { "node": "exile", "if": { "mercy": 0 } } ] },
			{ "id": "burning", "level": "a.lvl", "next": "end" },
			{ "id": "end", "level": "a.lvl" },
			{ "id": "exile", "level": "a.lvl", "requires": ["keep"] }
		]
	})");
	{
		json c = branching;
		const std::string problem = Campaigns::Check(c);
		check(problem.empty(), "a branching campaign (version 2) is accepted" + (problem.empty() ? std::string() : ": " + problem));
		const json* ford = Campaigns::FindNode(c, "ford");
		const json* keep = Campaigns::FindNode(c, "keep");
		check(ford && (*ford)["intro"].is_array() && (*ford)["intro"].size() == 2 && (*ford)["outcomes"]["spared"]["next"][0]["node"] == "keep"
			&& (*ford)["outcomes"]["spared"]["outro"].is_array() && c["intro"].is_array(), "intro/outro steps made lists, next entries made objects");
		check(keep && (*keep)["outcomes"].contains("*") && !(*keep).contains("next") && (*keep)["outcomes"]["*"]["next"].size() == 2,
			"\"next\" is the outcome \"*\"");
		using Won = std::vector<std::string>;
		using Flags = std::map<std::string, float>;
		check(Campaigns::Available(c, {}, {}, {}) == Won{ "ford" }, "nothing won: the first node");
		check(Campaigns::Available(c, { "ford" }, { { "ford", "spared" } }, { { "mercy", 1.0f } }) == Won{ "keep" }, "ford spared: the keep");
		check(Campaigns::Available(c, { "ford" }, { { "ford", "razed" } }, {}) == Won{ "burning" }, "ford razed: the burning");
		check(Campaigns::Available(c, { "ford" }, { { "ford", "fled" } }, {}).empty(), "an outcome with no entry and no \"*\": the end of the branch");
		check(Campaigns::Available(c, { "ford", "keep" }, { { "ford", "spared" } }, { { "mercy", 1.0f } }) == Won{ "end" }, "the keep with mercy 1: the end");
		check(Campaigns::Available(c, { "ford", "keep" }, { { "ford", "spared" } }, Flags{}) == Won{ "exile" }, "the keep with no mercy (a flag never set is 0): exile");
		check(Campaigns::Available(c, { "ford", "burning", "end" }, { { "ford", "razed" } }, {}).empty(), "all of a branch won: nothing left");
		check(Campaigns::OutcomeOf(*keep, "anything") == &(*keep)["outcomes"]["*"] && Campaigns::OutcomeOf(*ford, "fled") == nullptr, "OutcomeOf: the outcome, else \"*\"");
		check(Campaigns::MissionPath(c, *ford) == "Campaigns\\Branch\\ford.mission.json", "a node's mission in the campaign's folder");

		auto refused = [&](const char* what, auto change) {
			json bad = branching;
			change(bad);
			const std::string p = Campaigns::Check(bad);
			check(!p.empty(), std::string("refused: ") + what + " (" + p + ")");
		};
		refused("branching in version 1", [](json& b) { b["version"] = 1; });
		refused("a newer version", [](json& b) { b["version"] = 3; });
		refused("next naming no node", [](json& b) { b["nodes"][2]["next"] = "nowhere"; });
		refused("an outcome's flags not numbers", [](json& b) { b["nodes"][0]["outcomes"]["razed"]["flags"] = { { "burnt", "yes" } }; });
		refused("a flag with '='", [](json& b) { b["flags"] = { { "a=b", 1 } }; });
		refused("a step of two kinds", [](json& b) { b["nodes"][0]["intro"] = { { { "text", "x" }, { "video", "y.wmv" } } }; });
		refused("an empty mission name", [](json& b) { b["nodes"][0]["mission"] = ""; });

		json km;
		Campaigns::Load("Kingmaker", km);
		check(Campaigns::Available(km, {}, {}, {}) == Won{ "Angland" } && Campaigns::Available(km, { "Angland" }, {}, {}) == Won{ "Aquilos" },
			"Kingmaker (conquest) as before: Angland, then Aquilos");
		check(km["version"] == 1, "Kingmaker's conversion stays version 1");
	}

	// ---- a profile keeps the outcomes and flags ----
	{
		const std::string name = "wkbai mission test profile";
		CampaignProfile::remove(name);
		CampaignProfile p;
		p.name = name;
		p.campaign = "Branch";
		p.seed = 3;
		p.conquered = { "ford" };
		p.outcomes = { { "ford", "spared" } };
		p.flags = { { "mercy", 1.0f }, { "count", 2.5f } };
		CampaignProfile q;
		check(p.save() && CampaignProfile::load(name, q) && q.outcomes == p.outcomes && q.flags == p.flags, "a profile's outcomes and flags read back");
		CampaignProfile::remove(name);
	}

	// ---- mission.json: checks ----
	{
		const json good = json::parse(R"({ "format": "wkbai mission", "version": 1, "id": "m",
			"objectives": [ { "id": "a", "text": "A" } ],
			"triggers": [ { "id": "t", "when": { "objective": "a" }, "do": [ { "win": "x" } ] } ] })");
		check(Missions::Check(good).empty(), "a small mission is accepted: " + Missions::Check(good));
		auto refused = [&](const char* what, auto change) {
			json bad = good;
			change(bad);
			const std::string p = Missions::Check(bad);
			check(!p.empty(), std::string("mission refused: ") + what + " (" + p + ")");
		};
		refused("another format", [](json& b) { b["format"] = "wkbai campaign"; });
		refused("a newer version", [](json& b) { b["version"] = 2; });
		refused("an unknown objective", [](json& b) { b["triggers"][0]["when"] = { { "objective", "z" } }; });
		refused("an unknown action", [](json& b) { b["triggers"][0]["do"] = { { { "teleport", 1 } } }; });
		refused("a trigger twice", [](json& b) { b["triggers"].push_back(b["triggers"][0]); });
		refused("the time locked with nothing to end it", [](json& b) { b["intro"] = { { "lockTime", true } }; });
		refused("a flag with a quote", [](json& b) { b["triggers"][0]["do"] = { { { "flag", "a\"b" } } }; });
		refused("two comparisons", [](json& b) { b["triggers"][0]["when"] = { { "flag", "f" }, { ">=", 1 }, { "<=", 3 } }; });
		refused("a camera key without at", [](json& b) { b["cameras"] = { { "c", { { "keys", { { { "time", 1 } } } } } } }; });
	}

	// ---- a mission played ----
	std::pair<float, float> centre;
	{
		Server probe;
		probe.loadSaveGame(LEVEL);
		centre = PlayerCentre(probe, 1027);
		for (auto& [type, list] : probe.getLevel()->children)
			for (CommonGameObject* c : list)
				if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER) {
					const auto at = PlayerCentre(probe, c->id);
					printf("MISSION 4 Peaks: player %u (%s): characters around (%.1f, %.1f)\n", c->id, c->blueprint->name.c_str(), at.first, at.second);
				}
	}
	const float cx = centre.first, cz = centre.second;
	json mission = json::parse(R"({
		"format": "wkbai mission", "version": 1, "id": "test-ford", "name": "The Ford",
		"objectives": [ { "id": "reach", "text": "Reach the ford" }, { "id": "decide", "text": "Decide the jarl's fate", "state": "hide" } ],
		"cameras": { "sweep": { "keys": [] } },
		"intro": { "camera": "sweep", "text": "Welcome to the ford.", "then": [ { "flag": "introSeen" } ] },
		"start": [ { "item": "Gold", "player": 1, "set": 777 } ],
		"triggers": [
			{ "id": "carried", "when": { "flag": "carried", "==": 5 }, "do": [ { "flag": "readCarried", "set": 1 } ] },
			{ "id": "at ford", "when": { "near": { "player": 1, "radius": 120 } },
			  "do": [ { "objective": "reach", "state": "done" }, { "objective": "decide" }, { "flag": "count", "add": 2 } ] },
			{ "id": "later", "when": { "all": [ { "trigger": "at ford" }, { "after": 4 } ] },
			  "do": [ { "cinematic": { "camera": "sweep" } }, { "enable": "finish" } ] },
			{ "id": "finish", "enabled": false, "when": { "after": 9 },
			  "do": [ { "text": "The jarl kneels.", "buttons": [
				{ "text": "Spare him", "do": [ { "flag": "mercy", "set": 1 }, { "win": "spared" } ] },
				{ "text": "Burn the hall", "do": [ { "win": "razed" } ] } ] } ] },
			{ "id": "never", "when": { "alias": "Nobody Here", ">=": 1 }, "do": [ { "lose": true } ] }
		]
	})");
	mission["objectives"][0]["marker"] = { cx, cz };
	mission["triggers"][1]["when"]["near"]["at"] = { cx, cz };
	mission["cameras"]["sweep"]["keys"] = json::array({ { { "at", { cx, 60, cz - 40 } }, { "look", { cx, 0, cz } }, { "time", 0 } },
		{ { "at", { cx + 40, 60, cz } }, { "look", { cx, 0, cz } }, { "time", 3 } } });
	Missions::Compiled compiled;
	std::string error;
	const bool ok = Missions::Compile(mission, compiled, &error);
	check(ok, "the test mission compiles" + (ok ? std::string() : ": " + error));
	for (const char* word : { "MISSION_OBJECTIVES \"wkbai Mission\"", "GAME_TEXT_WINDOW", "CAMERA_PATH", "ACTION_SEQUENCE \"wkbai Mission Start\"",
		"SET_CAMPAIGN_FLAG \"readCarried\"", "CAMPAIGN_FLAG \"carried\"", "UNITS_NEAR_POSITION", "CONQUER_LEVEL \"spared\"", "LOCK_TIME", "DISABLE_GAME_INTERFACE" })
		check(compiled.script.find(word) != std::string::npos, std::string("the script has ") + word);
	check(compiled.texts.size() >= 8, "its text by keys of its own (" + std::to_string(compiled.texts.size()) + ")");
	const auto dir = g_userPath / "saved" / "Save_Games";
	std::error_code ec;
	std::filesystem::create_directories(dir, ec);
	const std::string savePath = PathToUtf8(dir / "wkbai mission test.sav");
	int spareWindow = -1;
	{
		Missions::Activate(compiled);
		Server server;
		StartMissionGame(server, { { "carried", 5.0f } });
		const GameSet& gs = *server.gameSet;
		check(gs.actionSequences.names.getIndex(Missions::START_SEQUENCE) >= 0 && gs.missionObjectives.names.getIndex("wkbai Mission") >= 0,
			"the game set read the mission's script");
		ServerGameObject* p1 = server.findObject(1027);
		const int gold = gs.items.names.getIndex("Gold");
		check(p1 && gold >= 0 && p1->getItem(gold) == 777.0f, "the start actions ran on Mission Player 1 (gold 777)");
		check(server.timeManager.scriptLocks == 1 && server.interfaceDisabled.count(1027) == 1 && Shown(server, 1027).size() == 1,
			"the intro: time locked, interface off, its window shown");
		const std::string reachKey = "WKBAI_MISSION_TEST_FORD_2";
		check(server.objectiveMarkers.count({ 1027, reachKey }) == 1, "the objective's marker at the start");
		Step(server, 2.0f);
		check(LevelItem(server, "wkbai Mission Seconds") == 0.0f && Flag(server, "readCarried") == -1.0f, "under the locked intro no trigger runs");
		Press(server, 1027, Shown(server, 1027).front(), 0);
		check(server.timeManager.scriptLocks == 0 && server.interfaceDisabled.count(1027) == 0 && Flag(server, "introSeen") == 1.0f,
			"the intro's OK: time unlocked, interface on, its \"then\" ran");
		Step(server, 2.5f);
		check(Flag(server, "readCarried") == 1.0f, "a trigger read the carried flag (CAMPAIGN_FLAG)");
		check(LevelItem(server, "wkbai Objective reach Done") == 1.0f && Flag(server, "count") == 2.0f && server.objectiveMarkers.count({ 1027, reachKey }) == 0,
			"the near trigger: objective done, its marker gone, a flag added to");
		check(server.saveGame(savePath.c_str()), "saved halfway");
		Step(server, 3.0f);
		check(server.interfaceDisabled.count(1027) == 1, "the cinematic: interface off");
		Step(server, 3.5f);
		check(server.interfaceDisabled.count(1027) == 0, "the cinematic ended by its time");
		Step(server, 3.0f);
		spareWindow = WindowWithButtons(server, 1027, 2);
		check(spareWindow >= 0, "the enabled trigger showed the choice");
		check(!server.levelConquered, "not won before the choice");
		if (spareWindow >= 0)
			Press(server, 1027, spareWindow, 0);
		check(server.levelConquered && server.levelOutcome == "spared" && Flag(server, "mercy") == 1.0f, "Spare him: won with the outcome \"spared\", mercy 1");
		const std::string settings = server.aiSettingsText();
		check(settings.find("campaignFlag.mercy=1\n") != std::string::npos, "the flags in the game's settings text");
		server.campaignFlags["a=b"] = 7.0f;
		const auto before = server.campaignFlags;
		const std::string withEquals = server.aiSettingsText();
		server.campaignFlags.clear();
		server.applyAiSettingsText(withEquals);
		check(server.campaignFlags == before, "a flag with a '=' in its name read back as written");
	}
	{
		Missions::Deactivate();
		Server server;
		server.loadSaveGame(savePath.c_str());
		check(Missions::Active() && Missions::ActiveMission().id == "test-ford", "the save's mission section activated the mission");
		check(Flag(server, "carried") == 5.0f && Flag(server, "readCarried") == 1.0f && Flag(server, "count") == 2.0f && Flag(server, "introSeen") == 1.0f,
			"the flags as saved");
		check(server.gameSet->actionSequences.names.getIndex("wkbai Mission Tick") >= 0, "the mission's script in the loaded game's game set");
		server.timeManager.unpause();
		Step(server, 10.0f);
		const int w = WindowWithButtons(server, 1027, 2);
		check(w >= 0, "the loaded game went on to the choice");
		if (w >= 0)
			Press(server, 1027, w, 1);
		check(server.levelConquered && server.levelOutcome == "razed" && Flag(server, "mercy") == -1.0f, "Burn the hall: won with \"razed\"");
	}
	{
		Missions::Deactivate();
		Server server;
		server.loadSaveGame(LEVEL);
		check(!Missions::Active() && server.gameSet->actionSequences.names.getIndex(Missions::START_SEQUENCE) < 0 && server.campaignFlags.empty(),
			"without a mission: no mission script, no flags");
		std::filesystem::remove(savePath, ec);
	}

	// ---- the sample campaign (samples\JarlsFord, a mod): the build's copy of samples beside the
	// exe is the mods folder here, whatever the run's own mods folder holds ----
	{
		const json savedSettings = g_settings;
		char* program = nullptr;
		_get_pgmptr(&program);
		const std::filesystem::path samples = std::filesystem::path(program ? program : "").parent_path() / "samples";
		printf("MISSION samples folder: %s\n", PathToUtf8(samples).c_str());
		g_settings["modsPath"] = PathToUtf8(samples);
		g_settings.erase("disabledMods");
		g_settings.erase("modLoadOrder");
		InitFileSystem();
		json c;
		std::string err;
		const bool loaded = Campaigns::Load("JarlsFord", c, &err);
		check(loaded, "the sample campaign JarlsFord is found" + (loaded ? std::string() : ": " + err));
		if (loaded) {
			check(c["kind"] == "branching" && c["nodes"].size() == 4, "branching, four nodes");
			int missions = 0, compiledOk = 0;
			std::vector<std::string> problems;
			auto compile = [&](const std::string& path) {
				missions++;
				Missions::Compiled m;
				std::string e;
				if (Missions::LoadAndCompile(path, m, &e))
					compiledOk++;
				else
					problems.push_back(e);
			};
			bool textIntro = false, cinematicIntro = false;
			for (const json& n : c["nodes"]) {
				if (!Campaigns::MissionPath(c, n).empty())
					compile(Campaigns::MissionPath(c, n));
				for (const json& s : n.value("intro", json::array())) {
					textIntro |= s.contains("text") || s.contains("textKey");
					if (s.contains("level")) {
						cinematicIntro = true;
						compile("Campaigns\\JarlsFord\\" + s["mission"].get<std::string>());
					}
				}
			}
			check(missions >= 4 && compiledOk == missions, "every mission of the sample compiles (" + std::to_string(compiledOk) + " of " + std::to_string(missions) + ")"
				+ (problems.empty() ? std::string() : ": " + problems[0]));
			check(textIntro && cinematicIntro, "text and cinematic intros");
			using Won = std::vector<std::string>;
			check(Campaigns::Available(c, {}, {}, {}) == Won{ "ford" }, "the sample starts at the ford");
			check(Campaigns::Available(c, { "ford" }, { { "ford", "spared" } }, { { "mercy", 1.0f } }) == Won{ "hall" }
				&& Campaigns::Available(c, { "ford" }, { { "ford", "razed" } }, {}) == Won{ "pursuit" }, "spared leads to the hall, razed to the pursuit");
			check(Campaigns::Available(c, { "ford", "hall" }, { { "ford", "spared" }, { "hall", "" } }, { { "mercy", 1.0f } }) == Won{ "crown" },
				"the hall leads to the crown");
			// its first mission starts on its level
			Missions::Compiled m;
			if (Missions::LoadAndCompile(Campaigns::MissionPath(c, *Campaigns::FindNode(c, "ford")), m, &err)) {
				Missions::Activate(m);
				Server server;
				StartMissionGame(server, {});
				check(server.gameSet->actionSequences.names.getIndex(Missions::START_SEQUENCE) >= 0 && !Shown(server, 1027).empty(),
					"the ford's mission starts with its intro window");
				// its places on dry ground, not up a peak: the ford's objective marker and the hall's
				auto ground = [&](float x, float z) {
					const float h = server.terrain->getHeight(x, z), w = server.terrain->getHeightEx(x, z, true);
					return std::make_pair(h, w);
				};
				const auto base = ground(cx, cz);
				for (const char* file : { "ford.mission.json", "hall.mission.json" }) {
					std::string text;
					char* data = nullptr;
					int size = 0;
					const std::string path = std::string("Campaigns\\JarlsFord\\") + file;
					LoadFile(path.c_str(), &data, &size, 1);
					if (data) { text.assign(data, size); free(data); }
					const json mj = json::parse(text, nullptr, false);
					const json at = mj.is_object() ? mj["objectives"][0]["marker"] : json();
					if (!at.is_array()) { check(false, std::string(file) + ": its marker"); continue; }
					const auto g = ground(at[0].get<float>(), at[1].get<float>());
					printf("MISSION sample %s at (%.1f, %.1f): ground %.1f (with water %.1f), player 1's base %.1f\n", file, at[0].get<float>(), at[1].get<float>(), g.first, g.second, base.first);
					check(g.second - g.first < 0.5f && std::abs(g.first - base.first) < 40.0f, std::string("the sample's ") + file + " objective is on dry ground near the base's height");
				}
				Missions::Deactivate();
			}
			// the hall reads the flag the ford's outcome set: with mercy the jarl's men bring 500 gold
			if (Missions::LoadAndCompile(Campaigns::MissionPath(c, *Campaigns::FindNode(c, "hall")), m, &err)) {
				float gained[2] = { 0, 0 };
				for (int mercy = 0; mercy < 2; mercy++) {
					Missions::Activate(m);
					Server server;
					StartMissionGame(server, { { "mercy", (float)mercy } });
					const int gold = server.gameSet->items.names.getIndex("Gold");
					ServerGameObject* p1 = server.findObject(1027);
					const std::vector<int> shown = Shown(server, 1027);
					if (p1 && gold >= 0 && !shown.empty()) {
						const float before = p1->getItem(gold);
						Press(server, 1027, shown.front(), 0);
						Step(server, 3.0f);
						gained[mercy] = p1->getItem(gold) - before;
					}
					Missions::Deactivate();
				}
				printf("MISSION sample hall: gold gained without mercy %.0f, with mercy %.0f\n", gained[0], gained[1]);
				check(gained[1] >= 500.0f && gained[0] < 500.0f, "the hall reads the carried flag: with mercy the jarl's men bring 500 gold");
			}
		}
		g_settings = savedSettings;
		InitFileSystem();
	}

	if (failures) {
		printf("MISSION FAILED (%d)\n", failures);
		g_testExitCode = 1;
	}
	else
		printf("MISSION all ok\n");
}
