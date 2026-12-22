// wkbai - the test of campaigns as data (Campaign.h, timeline step 17.10)
// Licensed under the GNU General Public License 3

#include "Campaign.h"
#include "Language.h"
#include "file.h"
#include "settings.h"
#include "interface/CampaignProfile.h"
#include "interface/QuickSkirmishMenu.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>

void LoadBCP(const char* fn);
extern int g_testExitCode; // test.cpp

// Campaigns as data (Campaign.h; the RE repo's docs/engine/campaign-json.md):
//  - Kingmaker converted from the game's Campaigns\Kingmaker.cam and WKB.exe's province table:
//    checked, 22 provinces in the table's order, Angland first, the .cam's tiers, neighbours both
//    ways, every level, region image and text key found in the game data; the same as Load gives
//    with no campaign.json (converted at load); written out and read back the same;
//  - Check refuses a wrong format, a newer version, a node twice, an unknown neighbour, a
//    branching campaign and a bad calendar, and fills in the defaults;
//  - the calendar: spring 1000 on by a season, a year, six seasons; a node's environment from the
//    campaign's block, the calendar's season and the node's block; none for Kingmaker;
//  - a profile keeps its campaign and date (and old profiles are Kingmaker's);
//  - a node of a mod's campaign plays in campaign mode from the campaign map only;
//  - mod format 3: in a mods folder of its own, mods of formats 1, 2 and 3 load without a problem,
//    one of format 4 is marked; the format 3 mod's campaign is listed (by the mod and by
//    Campaigns::List, after Kingmaker), loads, and its Languages\Add lines are merged by key.
void Test_CampaignJson()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok) failures++;
		printf("CAMPAIGN %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
		fflush(stdout);
	};
	using json = nlohmann::json;
	LoadBCP("data.bcp");

	// ---- Kingmaker converted ----
	json km;
	{
		const bool hasCam = FileExists("Campaigns\\Kingmaker.cam");
		check(hasCam, "the game data has Campaigns\\Kingmaker.cam");
		char* data = nullptr;
		int size = 0;
		std::string cam;
		if (hasCam) {
			LoadFile("Campaigns\\Kingmaker.cam", &data, &size, 1);
			cam.assign(data, size);
			free(data);
		}
		const nlohmann::ordered_json converted = Campaigns::ConvertCam(cam, "Kingmaker");
		km = json(converted);
		const std::string problem = Campaigns::Check(km);
		check(problem.empty(), "the conversion is a playable campaign" + (problem.empty() ? std::string() : ": " + problem));
		check(km["nodes"].size() == 22, "22 provinces (" + std::to_string(km["nodes"].size()) + ")");
		check(km["first"] == "Angland" && km["kind"] == "conquest" && km["replay"] == true && km["carry"]["items"] == "all",
			"Angland first, conquest, replays, all items carried");
		check(km["nodes"][0]["id"] == "Akaia" && km["nodes"][21]["id"] == "Valakia", "the table's order (Akaia ... Valakia)");
		auto node = [&](const char* id) { const json* n = Campaigns::FindNode(km, id); return n ? *n : json(); };
		check(node("Akaia")["generals"] == json({ "VETERAN", "VETERAN", "ELITE" }) && node("Samnos")["generals"] == json({ "ELITE" })
			&& node("Angland")["generals"] == json({ "CONSCRIPT", "CONSCRIPT" }) && node("Rusland")["generals"] == json({ "ELITE", "ELITE", "ELITE" }),
			"the .cam's tiers (Akaia V V E, Samnos E, Angland C C, Rusland E E E)");
		check(node("Angland")["neighbours"] == json({ "Aquilos" }) && node("Angland")["level"] == "CH2_Angland.lvl"
			&& std::abs(node("Angland")["label"][0].get<float>() - 337.6f) < 0.01f, "Angland: its level, its neighbour Aquilos, its marker");
		int oneWay = 0, missing = 0, keys = 0, storyNodes = 0;
		Language lang;
		lang.load("Languages\\Language.txt");
		for (const json& n : km["nodes"]) {
			for (const json& nb : n["neighbours"]) {
				const json* m = Campaigns::FindNode(km, nb.get<std::string>());
				if (!m || std::find((*m)["neighbours"].begin(), (*m)["neighbours"].end(), n["id"]) == (*m)["neighbours"].end())
					oneWay++;
			}
			if (!FileExists(("Save_Games\\" + n["level"].get<std::string>()).c_str()) || !FileExists(n["region"]["image"].get<std::string>().c_str()))
				missing++;
			for (const char* k : { "nameKey", "bonusKey", "descriptionKey" })
				if (lang.getText(n[k].get<std::string>()) != n[k].get<std::string>())
					keys++;
		}
		for (const json& s : km["generals"]["story"])
			storyNodes += (int)s["nodes"].size();
		check(oneWay == 0, "the neighbours go both ways (" + std::to_string(oneWay) + " one way)");
		check(missing == 0, "every level and region image is in the game data (" + std::to_string(missing) + " missing)");
		check(keys == 66 && lang.getText("Campaign_Story_Brief") != "Campaign_Story_Brief", "every name, bonus and description key is in Language.txt (" + std::to_string(keys) + " of 66) and the brief");
		check(km["generals"]["story"].size() == 9 && storyNodes == 18 && km["generals"]["story"][0]["place"] == 1
			&& km["generals"]["story"][5]["nodes"] == json({ "Akaia", "Ryetia" }), "the nine story Generals and their provinces (Alexandros in Akaia or Ryetia)");

		json loaded;
		std::string error;
		const bool ok = Campaigns::Load("Kingmaker", loaded, &error);
		check(ok && loaded == km, "Load(Kingmaker) gives the conversion" + (ok ? std::string() : ": " + error));
		const std::string source = Campaigns::SourceOf("Kingmaker");
		check(source == "converted from Campaigns\\Kingmaker.cam" || source == "Campaigns\\Kingmaker\\campaign.json", "its source: " + source);
		const std::vector<std::string> list = Campaigns::List();
		check(!list.empty() && list[0] == "Kingmaker", "Kingmaker is listed first");
		json back = json::parse(converted.dump(1, '\t'), nullptr, false);
		Campaigns::Check(back);
		check(back == km, "written out and read back the same");
	}

	// ---- Check ----
	{
		const json good = { { "format", "wkbai campaign" }, { "version", 1 }, { "id", "Test" }, { "kind", "chapters" },
			{ "nodes", { { { "id", "a" }, { "level", "a.lvl" } }, { { "id", "b" }, { "level", "b.lvl" }, { "requires", { "a" } } } } } };
		json c = good;
		check(Campaigns::Check(c).empty() && c["first"] == "a" && c["carry"]["items"] == "all" && c["replay"] == true, "a small chapters campaign, defaults filled in");
		auto refused = [&](const char* what, auto change) {
			json bad = good;
			change(bad);
			const std::string problem = Campaigns::Check(bad);
			check(!problem.empty(), std::string("refused: ") + what + " (" + problem + ")");
		};
		refused("another format", [](json& b) { b["format"] = "wkbai map"; });
		refused("a newer version", [](json& b) { b["version"] = Campaigns::VERSION + 1; });
		refused("a node twice", [](json& b) { b["nodes"][1]["id"] = "a"; });
		refused("an unknown neighbour", [](json& b) { b["nodes"][0]["neighbours"] = { "z" }; });
		refused("a branching campaign in version 1 (step 17.11: version 2)", [](json& b) { b["kind"] = "branching"; });
		refused("a node without a level", [](json& b) { b["nodes"][0].erase("level"); });
		refused("a bad calendar", [](json& b) { b["calendar"] = { { "advance", "fortnight" } }; });
		refused("carry by a number", [](json& b) { b["carry"] = { { "items", 3 } }; });
		refused("an id that is no folder name", [](json& b) { b["id"] = "a/b"; });
		// values of another type than the field's: refused in words, no exception
		refused("a format that is a number", [](json& b) { b["format"] = 5; });
		refused("a kind that is a number", [](json& b) { b["kind"] = 3; });
		refused("a map that is a text", [](json& b) { b["map"] = "map.tga"; });
		refused("a map size in words", [](json& b) { b["map"] = { { "size", { "a", "b" } } }; });
		refused("a brief that is a text", [](json& b) { b["brief"] = "hello"; });
		refused("a region that is a text", [](json& b) { b["nodes"][0]["region"] = "a.tga"; });
		refused("a label of one number", [](json& b) { b["nodes"][0]["label"] = json::array({ 1 }); });
		refused("start defaults that are a number", [](json& b) { b["start"] = { { "defaults", 3 } }; });
	}

	// ---- the calendar and the environment ----
	{
		json c = { { "format", "wkbai campaign" }, { "id", "Cal" }, { "kind", "chapters" },
			{ "calendar", { { "start", { { "year", 1000 }, { "season", "spring" } } }, { "advance", "season" } } },
			{ "environment", { { "seasons", { { "on", true } } } } },
			{ "nodes", { { { "id", "a" }, { "level", "a.lvl" }, { "environment", { { "dayNight", { { "on", true }, { "start", 6 } } } } } }, { { "id", "b" }, { "level", "b.lvl" } } } } };
		check(Campaigns::Check(c).empty(), "a campaign with a calendar and environments");
		int year = 0, season = -1;
		const bool started = Campaigns::StartDate(c, year, season);
		check(started && year == 1000 && season == 0, "the calendar starts in spring 1000");
		for (int i = 0; i < 4; i++)
			Campaigns::AdvanceDate(c, year, season);
		check(year == 1001 && season == 0, "four nodes on by a season each: spring 1001");
		c["calendar"]["advance"] = "year";
		Campaigns::AdvanceDate(c, year, season);
		check(year == 1002 && season == 0, "on by a year: spring 1002");
		c["calendar"]["advance"] = 6;
		season = 2;
		Campaigns::AdvanceDate(c, year, season);
		check(year == 1004 && season == 0, "autumn 1002 on by six seasons: spring 1004");
		const auto env = Campaigns::NodeEnvironment(c, "a", 3);
		std::map<std::string, float> e(env.begin(), env.end());
		check(e.count("seasons") && e["seasons"] == 1.0f && e.count("startSeason") && e["startSeason"] == 3.0f && e.count("dayNight") && e["dayNight"] == 1.0f
			&& e.count("startHour") && e["startHour"] == 6.0f, "node a: seasons on, winter by the calendar, day and night from 6:00");
		check(Campaigns::NodeEnvironment(c, "b", 1).size() == 2, "node b: the campaign's block and the calendar only");
		check(Campaigns::NodeEnvironment(km, "Angland", -1).empty(), "Kingmaker's provinces: no environment (they play as before)");
		int y2 = 0, s2 = -1;
		check(!Campaigns::StartDate(km, y2, s2), "Kingmaker has no calendar");
	}

	// ---- profiles ----
	{
		const std::string name = "wkbai campaign test profile";
		CampaignProfile::remove(name);
		CampaignProfile p;
		p.name = name;
		p.campaign = "Cal";
		p.year = 1001;
		p.season = 2;
		p.seed = 7;
		p.conquered = { "a" };
		check(p.save(), "a profile saved");
		CampaignProfile q;
		check(CampaignProfile::load(name, q) && q.campaign == "Cal" && q.year == 1001 && q.season == 2 && q.conquered == p.conquered,
			"its campaign and date read back");
		{
			std::ofstream old(g_userPath / "saved" / "Campaigns" / (name + ".json"));
			old << R"({ "campaign": "Kingmaker", "conquered": ["Angland"], "items": { "Food": 600 }, "seed": 5 })";
		}
		CampaignProfile r;
		check(CampaignProfile::load(name, r) && r.campaign == "Kingmaker" && r.season == -1 && r.items["Food"] == 600.0f, "a profile from before: Kingmaker's, no date");
		CampaignProfile::remove(name);
	}

	// ---- campaign mode ----
	{
		QuickSkirmishMenu menu;
		menu.campaignProfile = true;
		menu.campaignLevel = "Crusade 1.lvl";
		menu.changeSettingsForLevel("Crusade 1.lvl");
		check(menu.isCampaignMode(), "a mod campaign's node from the campaign map: campaign mode");
		menu.campaignProfile = false;
		menu.campaignLevel.clear();
		menu.changeSettingsForLevel("Crusade 1.lvl");
		check(!menu.isCampaignMode(), "the same level from the skirmish menu: not campaign mode");
	}

	// ---- mod format 3 ----
	{
		namespace fs = std::filesystem;
		const json savedSettings = g_settings;
		const fs::path mods = g_userPath / "campaign-test-mods";
		std::error_code ec;
		fs::remove_all(mods, ec);
		auto write = [](const fs::path& p, const std::string& text) {
			fs::create_directories(p.parent_path());
			std::ofstream(p, std::ios::binary) << text;
		};
		write(mods / "Format1" / "mod.json", R"({ "name": "Format 1", "wkbai": 1 })");
		write(mods / "Format2" / "mod.json", R"({ "name": "Format 2", "wkbre2": 2 })");
		write(mods / "Format3" / "mod.json", R"({ "name": "Format 3", "wkbai": 3, "id": "crusade" })");
		write(mods / "Format4" / "mod.json", R"({ "name": "Format 4", "wkbai": 4 })");
		write(mods / "Format3" / "Campaigns" / "TestCrusade" / "campaign.json", R"({
	"format": "wkbai campaign", "version": 1, "id": "TestCrusade", "kind": "chapters",
	"nameKey": "TEST_CRUSADE_NAME",
	"nodes": [
		{ "id": "ford", "level": "Save_Games\\CH2_Angland.lvl", "nameKey": "TEST_CRUSADE_FORD" },
		{ "id": "keep", "level": "CH2_Aquilos.lvl", "name": "The Keep", "generals": ["VETERAN"] }
	],
	"carry": { "items": ["Gold"] }
})");
		write(mods / "Format3" / "Languages" / "Add" / "crusade.txt",
			"TEST_CRUSADE_NAME \"The Test Crusade\"\nTEST_CRUSADE_FORD \"The Ford \xC3\xA9\"\nFRONT_END_CAMPAIGN_TITLE \"Campaigns\"\n");
		g_settings["modsPath"] = mods.string();
		g_settings.erase("disabledMods");
		g_settings.erase("modLoadOrder");
		InitFileSystem();
		std::map<std::string, const ModInfo*> byName;
		for (const ModInfo& m : GetMods())
			byName[m.name] = &m;
		const bool all = byName.count("Format 1") && byName.count("Format 2") && byName.count("Format 3") && byName.count("Format 4");
		check(all, "four test mods found");
		if (all) {
			check(byName["Format 1"]->problem.empty() && byName["Format 2"]->problem.empty() && byName["Format 3"]->problem.empty(),
				"formats 1, 2 and 3 load without a problem");
			check(byName["Format 4"]->problem.find("newer") != std::string::npos, "format 4 is marked: " + byName["Format 4"]->problem);
			check(byName["Format 3"]->campaigns == std::vector<std::string>{ "TestCrusade" } && byName["Format 1"]->campaigns.empty(), "the format 3 mod brings TestCrusade");
		}
		const std::vector<std::string> list = Campaigns::List();
		check(list.size() >= 2 && list[0] == "Kingmaker" && std::count(list.begin(), list.end(), "TestCrusade") == 1, "TestCrusade listed after Kingmaker");
		json tc;
		std::string error;
		check(Campaigns::Load("TestCrusade", tc, &error) && tc["kind"] == "chapters" && tc["first"] == "ford" && tc["carry"]["items"] == json({ "Gold" }),
			"TestCrusade loads: chapters, the ford first, gold carried" + (error.empty() ? std::string() : ": " + error));
		check(Campaigns::SourceOf("TestCrusade") == "Campaigns\\TestCrusade\\campaign.json", "from the mod's campaign.json");
		Language lang;
		lang.load("Languages\\Language.txt");
		check(lang.getText("TEST_CRUSADE_NAME") == "The Test Crusade" && lang.getText("TEST_CRUSADE_FORD") == "The Ford \xC3\xA9", "the mod's text added (UTF-8 kept)");
		check(lang.getText("FRONT_END_CAMPAIGN_TITLE") == "Campaigns", "a game line changed by the mod");
		check(lang.getText("FRONT_END_CAMPAIGN_Angland") != "FRONT_END_CAMPAIGN_Angland", "the game's other lines kept");

		g_settings = savedSettings;
		InitFileSystem();
		fs::remove_all(mods, ec);
		check(!Campaigns::Load("TestCrusade", tc), "the mod off: TestCrusade gone");
	}

	if (failures) {
		printf("CAMPAIGN FAILED (%d)\n", failures);
		g_testExitCode = 1;
	}
	else
		printf("CAMPAIGN all ok\n");
}
