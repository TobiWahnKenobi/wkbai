// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "Campaign.h"
#include "MapFolder.h"
#include "file.h"
#include "util/StriCompare.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>

using json = nlohmann::json;
using ojson = nlohmann::ordered_json;

namespace {
	// WKB.exe's province table (0x8c0268, 22 records of 0x68 bytes; the RE repo's
	// tools/campaign_table.py and docs/engine/campaign.md): the key (FRONT_END_CAMPAIGN_<key>,
	// Province_Bonus_<key>, Province_<key>, Interface\FrontEnd\Regions\<key>.tga), the level, the
	// region image's top-left corner and the marker's place on Orbis_Map.tga (the exe's numbers
	// divided by 1.875), and the neighbours (indices into this table, the exe's order).
	struct KingmakerProvince {
		const char* key;
		const char* level;
		double x, y, mx, my;
		std::vector<int> neighbours; // 1-based, as wkbai's earlier Lua table
	};
	const std::vector<KingmakerProvince>& KingmakerTable()
	{
		static const std::vector<KingmakerProvince> table = {
			{ "Akaia", "CH2_Akaia.lvl", 1011.7, 902.4, 1145.6, 958.9, { 19, 20 } },
			{ "Amboise", "CH2_Amboise.lvl", 619.7, 517.9, 684.3, 633.6, { 17, 5, 8, 21, 12 } },
			{ "Andalus", "CH2_Andalus.lvl", 125.9, 882.7, 164.8, 1002.1, { 11 } },
			{ "Angland", "CH2_Angland.lvl", 243.7, 255.5, 337.6, 404.8, { 5 } },
			{ "Aquilos", "CH2_Aquilos.lvl", 369.1, 475.7, 560.0, 619.7, { 16, 4, 17, 2 } },
			{ "Bohemundia", "CH2_Bohemundia.lvl", 1072.5, 392.5, 1188.3, 580.3, { 14, 18, 22, 15, 9 } },
			{ "Burgosia", "CH2_Burgosia.lvl", 392.0, 946.1, 490.1, 969.6, { 10, 11, 20 } },
			{ "Cravant", "CH2_Cravant.lvl", 716.3, 467.7, 857.1, 526.4, { 2, 21 } },
			{ "Dacianus", "CH2_Dacianus.lvl", 926.4, 653.3, 1110.9, 737.6, { 14, 6, 15, 19 } },
			{ "Etruscia", "CH2_Etruscia.lvl", 747.7, 883.7, 814.4, 929.6, { 7, 13, 20 } },
			{ "Ibericus", "CH2_Ibericus.lvl", 161.6, 567.5, 289.1, 759.5, { 3, 7, 16 } },
			{ "Illyricus", "CH2_Illyricus.lvl", 734.9, 630.9, 772.8, 725.9, { 2, 21, 14, 19 } },
			{ "Liguriensis", "CH2_Liguriensis.lvl", 604.3, 810.7, 676.8, 930.7, { 17, 10 } },
			{ "Losatia", "CH2_Losatia.lvl", 910.4, 402.7, 1082.7, 584.5, { 21, 6, 9, 12 } },
			{ "Magiaria", "CH2_Magiaria.lvl", 1112.0, 694.9, 1249.1, 733.9, { 19, 9, 6, 22, 18 } },
			{ "Occitania", "CH2_Occitania.lvl", 401.6, 698.1, 489.6, 747.7, { 11, 17, 5 } },
			{ "Ostrovir", "CH2_Ostrovir.lvl", 586.1, 645.3, 626.1, 714.1, { 16, 5, 2, 13 } },
			{ "Rusland", "CH2_Rusland.lvl", 1220.3, 227.2, 1393.6, 459.7, { 6, 15, 22 } },
			{ "Ryetia", "CH2_Ryetia.lvl", 920.5, 759.5, 1039.5, 779.2, { 12, 9, 15, 1 } },
			{ "Samnos", "CH2_Samnos.lvl", 884.8, 917.9, 924.8, 1027.2, { 1, 7, 10 } },
			{ "Tharingia", "CH2_Tharingia.lvl", 800.0, 258.1, 973.9, 498.1, { 2, 8, 14, 12 } },
			{ "Valakia", "CH2_Valakia.lvl", 1270.4, 527.5, 1329.6, 601.6, { 6, 18, 15 } },
		};
		return table;
	}

	// The story Generals as WKB.exe's 0x63a870 deals them (the RE repo's
	// docs/re/campaign-comparison.md), in its order: on a fixed place of a province, on a free
	// place of one province, or of one province drawn from a few
	struct StoryGeneral { const char* general; std::vector<const char*> provinces; int place; };
	const std::vector<StoryGeneral>& KingmakerStory()
	{
		static const std::vector<StoryGeneral> story = {
			{ "Grayhame, Prince of Pies Kingmaker", { "Angland" }, 1 },
			{ "Roland the Weaver Kingmaker", { "Aquilos" }, 1 },
			{ "Ignis the Lord Protector Kingmaker", { "Liguriensis" }, 1 },
			{ "Marjoria, War Queen of the Dawn Kingmaker", { "Rusland" }, 0 },
			{ "The Countess Wendlyna Kingmaker", { "Valakia" }, 0 },
			{ "Alexandros the Dowdey Kingmaker", { "Akaia", "Ryetia" }, 0 },
			{ "High Queen Zinerva Kingmaker", { "Amboise", "Bohemundia", "Tharingia" }, 0 },
			{ "Sir Piter Von Hovart Kingmaker", { "Bohemundia", "Dacianus", "Illyricus", "Tharingia" }, 0 },
			{ "Vlad Komar the Sorceror-Priest Kingmaker", { "Bohemundia", "Dacianus", "Magiaria", "Rusland" }, 0 },
		};
		return story;
	}

	std::string Lower(std::string s)
	{
		for (char& c : s)
			c = (char)tolower((unsigned char)c);
		return s;
	}
	// "Save_Games\CH2_Angland.lvl" -> "CH2_Angland.lvl"
	std::string FileNameOf(const std::string& path)
	{
		const size_t slash = path.find_last_of("\\/");
		return slash == std::string::npos ? path : path.substr(slash + 1);
	}

	const char* SEASONS[4] = { "spring", "summer", "autumn", "winter" };
	int SeasonIndex(const json& v)
	{
		if (v.is_number_integer())
			return std::clamp(v.get<int>(), 0, 3);
		if (v.is_string())
			for (int i = 0; i < 4; i++)
				if (Lower(v.get<std::string>()) == SEASONS[i])
					return i;
		return -1;
	}

	bool ReadGameFile(const std::string& path, std::string& out)
	{
		if (!FileExists(path.c_str()))
			return false;
		char* data = nullptr;
		int size = 0;
		LoadFile(path.c_str(), &data, &size, 1);
		if (!data)
			return false;
		out.assign(data, size);
		free(data);
		return true;
	}

	std::string CampaignPath(const std::string& id) { return "Campaigns\\" + id + "\\campaign.json"; }
	std::string CamPath(const std::string& id) { return "Campaigns\\" + id + ".cam"; }
	// the .cam files converted when they have no campaign.json: the original's Battles campaign
	// (the original Warrior Kings' "The House of Cravant" and the tutorials play from their menus)
	bool Convertible(const std::string& id) { return id == "Kingmaker"; }

	bool ValidId(const std::string& id)
	{
		return !id.empty() && id.size() <= 64 && id.find_first_of("\\/:*?\"<>|") == std::string::npos && id.find_first_not_of(" .") != std::string::npos;
	}

	// An intro or outro (step 17.11): one step or a list of them, each { "text" | "textKey" (with
	// "title"/"titleKey", "image") }, { "video": game path } or { "level": file (with "mission") };
	// made a list. "" or the problem.
	std::string CheckSteps(json& steps, const std::string& what)
	{
		if (steps.is_object())
			steps = json::array({ steps });
		if (!steps.is_array())
			return what + " is not a step or a list of steps";
		for (const json& s : steps) {
			if (!s.is_object())
				return what + ": a step is not an object";
			const int kinds = (s.contains("text") || s.contains("textKey") ? 1 : 0) + (s.contains("video") ? 1 : 0) + (s.contains("level") ? 1 : 0);
			if (kinds != 1)
				return what + ": a step is not one of text, video or level";
			for (const char* k : { "text", "textKey", "title", "titleKey", "video", "level", "mission", "image" })
				if (s.contains(k) && !s[k].is_string())
					return what + ": \"" + k + "\" is not text";
		}
		return "";
	}
	std::string CheckFlags(const json& flags, const std::string& what)
	{
		if (!flags.is_object())
			return what + " is not an object of flags";
		for (const auto& [name, value] : flags.items())
			if (name.empty() || name.find_first_of("=\"\r\n") != std::string::npos || !value.is_number())
				return what + ": \"" + name + "\" is not a flag name with a number";
		return "";
	}
	// a "next" entry's flag conditions: every flag named has that value (a flag never set is 0)
	bool FlagsMatch(const json& want, const std::map<std::string, float>& flags)
	{
		if (!want.is_object())
			return true;
		for (const auto& [name, value] : want.items()) {
			auto it = flags.find(name);
			const float have = it == flags.end() ? 0.0f : it->second;
			if (!value.is_number() || have != value.get<float>())
				return false;
		}
		return true;
	}

	bool NumberPair(const json& v) { return v.is_array() && v.size() == 2 && v[0].is_number() && v[1].is_number(); }

	// what the campaign screen reads as tables and numbers (FrontEndUI.lua): "" or what is wrong
	std::string CheckShapes(const json& c)
	{
		for (const char* key : { "map", "brief", "generals" })
			if (c.contains(key) && !c[key].is_object())
				return std::string("\"") + key + "\" is not an object";
		if (c.contains("map")) {
			const json& m = c["map"];
			if (m.contains("image") && !m["image"].is_string())
				return "\"map.image\" is not a file name";
			if (m.contains("size") && !(NumberPair(m["size"]) && m["size"][0] > 0 && m["size"][1] > 0))
				return "\"map.size\" is not [width, height]";
		}
		if (c.contains("start") && c["start"].is_object())
			for (const char* key : { "defaults", "items" }) {
				if (!c["start"].contains(key))
					continue;
				const json& values = c["start"][key];
				if (!values.is_object() || !std::all_of(values.begin(), values.end(), [](const json& v) { return v.is_number(); }))
					return std::string("\"start.") + key + "\" is not an object of numbers";
			}
		for (const json& n : c["nodes"]) {
			const std::string of = " of node \"" + n["id"].get<std::string>() + "\"";
			if (n.contains("region")) {
				const json& r = n["region"];
				if (!r.is_object() || (r.contains("image") && !r["image"].is_string()) || (r.contains("at") && !NumberPair(r["at"])))
					return "\"region\"" + of + " is not { \"image\", \"at\": [x, y] }";
			}
			if (n.contains("label") && !NumberPair(n["label"]))
				return "\"label\"" + of + " is not [x, y]";
		}
		return "";
	}

	std::string CheckFields(json& c);
}

namespace Campaigns {

std::string Check(json& c)
{
	// a value of another type than the field's throws in nlohmann: refused, as a mod's file may
	// hold anything
	try {
		return CheckFields(c);
	}
	catch (const json::exception& e) {
		return std::string("a value of the wrong type: ") + e.what();
	}
}

}

namespace {
std::string CheckFields(json& c)
{
	using namespace Campaigns;
	if (!c.is_object())
		return "not a JSON object";
	if (c.contains("format") && !c["format"].is_string())
		return "\"format\" is not a text";
	if (c.contains("kind") && !c["kind"].is_string())
		return "\"kind\" is not a text";
	if (c.value("format", std::string()) != FORMAT)
		return std::string("\"format\" is not \"") + FORMAT + "\"";
	const json version = c.value("version", json(1));
	if (!version.is_number_integer() || version.get<int>() < 1)
		return "\"version\" is not a whole number from 1";
	if (version.get<int>() > VERSION)
		return "made for a newer wkbai (campaign version " + std::to_string(version.get<int>()) + ", this one reads " + std::to_string(VERSION) + ")";
	if (!c.contains("id") || !c["id"].is_string() || !ValidId(c["id"].get<std::string>()))
		return "\"id\" is missing or not a folder name";
	const std::string kind = c.value("kind", std::string("conquest"));
	if (kind != "conquest" && kind != "chapters" && kind != "branching")
		return "\"kind\" is \"" + kind + "\" (conquest, chapters or branching)";
	if (kind == "branching" && version.get<int>() < 2)
		return "\"kind\": \"branching\" needs \"version\": 2";
	c["kind"] = kind;
	if (!c.contains("nodes") || !c["nodes"].is_array() || c["nodes"].empty())
		return "no \"nodes\"";
	std::set<std::string> ids;
	for (const json& n : c["nodes"]) {
		if (!n.is_object() || !n.contains("id") || !n["id"].is_string() || n["id"].get<std::string>().empty())
			return "a node without an \"id\"";
		const std::string id = n["id"].get<std::string>();
		if (!ids.insert(id).second)
			return "node \"" + id + "\" twice";
		if (!n.contains("level") || !n["level"].is_string() || n["level"].get<std::string>().empty())
			return "node \"" + id + "\" has no \"level\"";
	}
	auto knownList = [&](const json& n, const char* key, std::string& error) {
		if (!n.contains(key))
			return true;
		if (!n[key].is_array()) {
			error = std::string("\"") + key + "\" of node \"" + n["id"].get<std::string>() + "\" is not a list";
			return false;
		}
		for (const json& v : n[key])
			if (!v.is_string() || !ids.count(v.get<std::string>())) {
				error = std::string("\"") + key + "\" of node \"" + n["id"].get<std::string>() + "\" names no node: " + v.dump();
				return false;
			}
		return true;
	};
	for (json& n : c["nodes"]) {
		std::string error;
		if (!knownList(n, "neighbours", error) || !knownList(n, "requires", error) || !knownList(n, "unlocks", error))
			return error;
		if (n.contains("generals")) {
			if (!n["generals"].is_array())
				return "\"generals\" of node \"" + n["id"].get<std::string>() + "\" is not a list";
			for (const json& g : n["generals"])
				if (!g.is_string())
					return "a general of node \"" + n["id"].get<std::string>() + "\" is not a tier name";
		}
		if (n.contains("environment") && !n["environment"].is_object())
			return "\"environment\" of node \"" + n["id"].get<std::string>() + "\" is not an object";
		// step 17.11: the intro and outro, the mission, the outcomes ("next" a shorthand for "*")
		const std::string nid = n["id"].get<std::string>();
		for (const char* k : { "intro", "outro" })
			if (n.contains(k))
				if (std::string e = CheckSteps(n[k], std::string("\"") + k + "\" of node \"" + nid + "\""); !e.empty())
					return e;
		if (n.contains("mission") && (!n["mission"].is_string() || n["mission"].get<std::string>().empty()))
			return "\"mission\" of node \"" + nid + "\" is not a file name";
		if (n.contains("next")) {
			if (!n.contains("outcomes"))
				n["outcomes"] = json::object();
			if (!n["outcomes"].is_object())
				return "\"outcomes\" of node \"" + nid + "\" is not an object";
			if (!n["outcomes"].contains("*"))
				n["outcomes"]["*"] = json::object();
			n["outcomes"]["*"]["next"] = n["next"];
			n.erase("next");
		}
		if (n.contains("outcomes")) {
			if (!n["outcomes"].is_object())
				return "\"outcomes\" of node \"" + nid + "\" is not an object";
			for (auto& [outcome, o] : n["outcomes"].items()) {
				const std::string what = "outcome \"" + outcome + "\" of node \"" + nid + "\"";
				if (outcome.find_first_of("\"\r\n") != std::string::npos || !o.is_object())
					return what + " is not an object";
				if (o.contains("next")) {
					if (o["next"].is_string() || o["next"].is_object())
						o["next"] = json::array({ o["next"] });
					if (!o["next"].is_array())
						return what + ": \"next\" is not a node or a list";
					for (json& e : o["next"]) {
						if (e.is_string())
							e = json{ { "node", e } };
						if (!e.is_object() || !e.contains("node") || !e["node"].is_string() || !ids.count(e["node"].get<std::string>()))
							return what + ": \"next\" names no node: " + e.dump();
						if (e.contains("if"))
							if (std::string f = CheckFlags(e["if"], what + " \"if\""); !f.empty())
								return f;
					}
				}
				if (o.contains("flags"))
					if (std::string f = CheckFlags(o["flags"], what + " \"flags\""); !f.empty())
						return f;
				if (o.contains("outro"))
					if (std::string e = CheckSteps(o["outro"], what + " \"outro\""); !e.empty())
						return e;
			}
		}
	}
	if (c.contains("flags"))
		if (std::string f = CheckFlags(c["flags"], "\"flags\""); !f.empty())
			return f;
	if (c.contains("intro"))
		if (std::string e = CheckSteps(c["intro"], "the campaign's \"intro\""); !e.empty())
			return e;
	if (!c.contains("first"))
		c["first"] = c["nodes"][0]["id"];
	if (!c["first"].is_string() || !ids.count(c["first"].get<std::string>()))
		return "\"first\" names no node";
	if (c.contains("generals") && c["generals"].is_object() && c["generals"].contains("story")) {
		const json& story = c["generals"]["story"];
		if (!story.is_array())
			return "\"generals.story\" is not a list";
		for (const json& s : story) {
			if (!s.is_object() || !s.contains("general") || !s["general"].is_string())
				return "a story general without \"general\"";
			if (!s.contains("nodes") || !s["nodes"].is_array() || s["nodes"].empty())
				return "story general \"" + s["general"].get<std::string>() + "\" has no \"nodes\"";
			for (const json& v : s["nodes"])
				if (!v.is_string() || !ids.count(v.get<std::string>()))
					return "story general \"" + s["general"].get<std::string>() + "\" names no node: " + v.dump();
			if (s.contains("place") && (!s["place"].is_number_integer() || s["place"].get<int>() < 1))
				return "story general \"" + s["general"].get<std::string>() + "\": \"place\" is not a number from 1";
		}
	}
	// what carries over from one node to the next: the USER object's items, all or the ones named
	if (!c.contains("carry"))
		c["carry"] = { { "items", "all" } };
	if (!c["carry"].is_object())
		return "\"carry\" is not an object";
	const json items = c["carry"].value("items", json("all"));
	if (!(items.is_string() && (items == "all" || items == "none")) && !items.is_array())
		return "\"carry.items\" is not \"all\", \"none\" or a list of item names";
	c["carry"]["items"] = items;
	if (!c.contains("replay"))
		c["replay"] = true;
	if (!c.contains("start"))
		c["start"] = json::object();
	if (!c["start"].is_object())
		return "\"start\" is not an object";
	if (c.contains("environment") && !c["environment"].is_object())
		return "\"environment\" is not an object";
	if (c.contains("calendar")) {
		const json& cal = c["calendar"];
		if (!cal.is_object())
			return "\"calendar\" is not an object";
		if (cal.contains("start") && (!cal["start"].is_object() || (cal["start"].contains("season") && SeasonIndex(cal["start"]["season"]) < 0)))
			return "\"calendar.start\" is not { \"year\", \"season\" }";
		if (cal.contains("advance")) {
			const json& a = cal["advance"];
			if (!(a.is_number_integer() && a.get<int>() >= 0) && !(a.is_string() && (a == "none" || a == "season" || a == "year")))
				return "\"calendar.advance\" is not none, season, year or a number of seasons";
		}
	}
	return CheckShapes(c);
}
}

namespace Campaigns {

ojson ConvertCam(const std::string& camText, const std::string& id)
{
	// the .cam: tagged lines as the game set's (GSFileParser's syntax, but small enough to read here)
	std::string first, synopsis;
	bool skirmish = false;
	struct Level { std::string file; std::vector<std::string> tiers; int count = 0; };
	std::vector<Level> levels;
	Level* current = nullptr;
	std::istringstream in(camText);
	std::string line;
	auto quoted = [](const std::string& rest) {
		const size_t a = rest.find('"');
		const size_t b = a == std::string::npos ? std::string::npos : rest.find('"', a + 1);
		if (a != std::string::npos && b != std::string::npos)
			return rest.substr(a + 1, b - a - 1);
		size_t s = rest.find_first_not_of(" \t");
		size_t e = rest.find_last_not_of(" \t\r");
		return s == std::string::npos ? std::string() : rest.substr(s, e - s + 1);
	};
	while (std::getline(in, line)) {
		std::istringstream ls(line);
		std::string word;
		if (!(ls >> word))
			continue;
		std::string rest;
		std::getline(ls, rest);
		if (word == "FIRST_LEVEL")
			first = FileNameOf(quoted(rest));
		else if (word == "SKIRMISH")
			skirmish = true;
		else if (word == "SYNOPSIS")
			synopsis = quoted(rest);
		else if (word == "LEVEL") {
			levels.push_back({ FileNameOf(quoted(rest)) });
			current = &levels.back();
		}
		else if (word == "NUM_GENERALS" && current)
			current->count = atoi(rest.c_str());
		else if (word == "CHOOSE_FROM" && current)
			current->tiers.push_back(quoted(rest));
		else if (word == "END_LEVEL")
			current = nullptr;
	}
	auto tiersOf = [&](const std::string& level) {
		for (const Level& l : levels)
			if (Lower(l.file) == Lower(level))
				return l.tiers;
		return std::vector<std::string>();
	};

	ojson c;
	c["format"] = FORMAT;
	c["version"] = 1; // (a conversion uses nothing of version 2: older builds read it)
	c["id"] = id;
	c["converted"] = { { "from", CamPath(id) }, { "tool", "wkbai --campaign convert" } };
	if (id == "Kingmaker") {
		const auto& table = KingmakerTable();
		std::string firstId;
		for (const auto& p : table)
			if (Lower(p.level) == Lower(first))
				firstId = p.key;
		c["name"] = "Kingmaker";
		c["nameKey"] = "FRONT_END_MAIN_MENU_CAMPAIGN";
		c["kind"] = "conquest";
		c["map"] = { { "image", "Interface\\FrontEnd\\Orbis_Map.tga" }, { "size", { 1600, 1236 } } };
		c["brief"] = { { "textKey", "Campaign_Story_Brief" } };
		// the original's campaign-start options (WKB.exe's new campaign dialog): the starting
		// resources and up to 3 Advances of each kind, as the USER object's first items
		c["start"] = { { "options", true }, { "defaults", { { "food", 500 }, { "wood", 500 }, { "gold", 200 }, { "pagan", 0 }, { "imperial", 0 }, { "renaissance", 0 } } } };
		c["first"] = firstId.empty() ? std::string("Angland") : firstId;
		c["skirmishMaps"] = skirmish;
		c["replay"] = true;
		c["carry"] = { { "items", "all" } };
		ojson story = ojson::array();
		for (const auto& s : KingmakerStory()) {
			ojson g = { { "general", s.general }, { "nodes", s.provinces } };
			if (s.place > 0)
				g["place"] = s.place;
			story.push_back(g);
		}
		c["generals"] = { { "deal", "seed" }, { "story", story } };
		ojson nodes = ojson::array();
		for (const auto& p : table) {
			ojson n;
			n["id"] = p.key;
			n["level"] = p.level;
			n["nameKey"] = std::string("FRONT_END_CAMPAIGN_") + p.key;
			n["bonusKey"] = std::string("Province_Bonus_") + p.key;
			n["descriptionKey"] = std::string("Province_") + p.key;
			n["region"] = { { "image", std::string("Interface\\FrontEnd\\Regions\\") + p.key + ".tga" }, { "at", { p.x, p.y } } };
			n["label"] = { p.mx, p.my };
			ojson nb = ojson::array();
			for (int i : p.neighbours)
				nb.push_back(table[i - 1].key);
			n["neighbours"] = nb;
			n["generals"] = tiersOf(p.level);
			nodes.push_back(n);
		}
		c["nodes"] = nodes;
	}
	else {
		// another .cam: its levels as chapters, in the file's order (the first level first)
		c["name"] = id;
		if (!synopsis.empty())
			c["descriptionKey"] = synopsis;
		c["kind"] = "chapters";
		std::vector<Level> ordered = levels;
		if (!first.empty() && std::none_of(ordered.begin(), ordered.end(), [&](const Level& l) { return Lower(l.file) == Lower(first); }))
			ordered.insert(ordered.begin(), Level{ first });
		ojson nodes = ojson::array();
		for (const Level& l : ordered) {
			std::string nid = l.file;
			if (nid.size() > 4 && Lower(nid.substr(nid.size() - 4)) == ".lvl")
				nid.resize(nid.size() - 4);
			nodes.push_back({ { "id", nid }, { "level", l.file }, { "name", nid }, { "generals", l.tiers } });
		}
		c["nodes"] = nodes;
		if (!nodes.empty())
			c["first"] = nodes[0]["id"];
		c["skirmishMaps"] = skirmish;
	}
	c["victory"] = { { "nodes", "all" } };
	return c;
}

std::vector<std::string> List()
{
	std::set<std::string> found;
	std::unique_ptr<std::vector<std::string>> dirs(ListDirectories("Campaigns"));
	for (const std::string& d : *dirs)
		if (ValidId(d) && FileExists(CampaignPath(d).c_str()))
			found.insert(d);
	std::error_code ec;
	for (const auto& root : { g_userPath / "saved" / "Campaigns", g_gamePath / "saved" / "Campaigns" })
		for (const auto& e : std::filesystem::directory_iterator(root, ec))
			if (e.is_directory(ec) && std::filesystem::is_regular_file(e.path() / "campaign.json", ec))
				found.insert(PathToUtf8(e.path().filename()));
	if (FileExists(CamPath("Kingmaker").c_str()))
		found.insert("Kingmaker");
	std::vector<std::string> list(found.begin(), found.end());
	std::sort(list.begin(), list.end(), [](const std::string& a, const std::string& b) {
		if ((a == "Kingmaker") != (b == "Kingmaker"))
			return a == "Kingmaker";
		return StrCICompare(a, b) < 0;
	});
	return list;
}

std::string SourceOf(const std::string& id)
{
	if (!ValidId(id))
		return "";
	if (FileExists(CampaignPath(id).c_str()))
		return CampaignPath(id);
	if (Convertible(id) && FileExists(CamPath(id).c_str()))
		return "converted from " + CamPath(id);
	return "";
}

bool Load(const std::string& id, json& out, std::string* error)
{
	auto fail = [&](const std::string& why) {
		if (error)
			*error = why;
		printf("Campaign %s: %s\n", id.c_str(), why.c_str());
		return false;
	};
	if (!ValidId(id))
		return fail("not a campaign id");
	std::string text;
	if (ReadGameFile(CampaignPath(id), text)) {
		out = json::parse(text, nullptr, false);
		if (out.is_discarded())
			return fail(CampaignPath(id) + " is not JSON");
	}
	else if (Convertible(id) && ReadGameFile(CamPath(id), text))
		out = json(ConvertCam(text, id));
	else
		return fail("not found");
	const std::string problem = Check(out);
	if (!problem.empty())
		return fail(problem);
	if (out["id"] != id)
		return fail("its \"id\" is \"" + out["id"].get<std::string>() + "\", not its folder's name");
	return true;
}

const json* FindNode(const json& campaign, const std::string& nodeId)
{
	if (!campaign.is_object() || !campaign.contains("nodes") || !campaign["nodes"].is_array())
		return nullptr;
	for (const json& n : campaign["nodes"])
		if (n.is_object() && n.value("id", std::string()) == nodeId)
			return &n;
	return nullptr;
}

const json* OutcomeOf(const json& node, const std::string& outcome)
{
	if (!node.contains("outcomes") || !node["outcomes"].is_object())
		return nullptr;
	const json& o = node["outcomes"];
	if (o.contains(outcome))
		return &o[outcome];
	if (o.contains("*"))
		return &o["*"];
	return nullptr;
}

std::vector<std::string> Available(const json& c, const std::vector<std::string>& won,
	const std::map<std::string, std::string>& outcomes, const std::map<std::string, float>& flags)
{
	std::vector<std::string> out;
	if (!c.contains("nodes") || !c["nodes"].is_array())
		return out;
	const std::set<std::string> done(won.begin(), won.end());
	auto met = [&](const json& n) {
		for (const json& r : n.value("requires", json::array()))
			if (r.is_string() && !done.count(r.get<std::string>()))
				return false;
		return true;
	};
	std::set<std::string> open;
	const std::string kind = c.value("kind", std::string("conquest"));
	if (kind == "chapters") {
		for (const json& n : c["nodes"])
			if (!done.count(n["id"].get<std::string>())) {
				if (met(n))
					open.insert(n["id"].get<std::string>());
				break;
			}
	}
	else {
		for (const json& n : c["nodes"]) {
			const std::string id = n["id"].get<std::string>();
			if (!done.count(id))
				continue;
			std::vector<std::string> next;
			if (kind == "branching") {
				auto it = outcomes.find(id);
				if (const json* o = OutcomeOf(n, it == outcomes.end() ? std::string() : it->second); o && o->contains("next"))
					for (const json& e : (*o)["next"])
						if (FlagsMatch(e.value("if", json()), flags))
							next.push_back(e["node"].get<std::string>());
			}
			else
				for (const char* list : { "neighbours", "unlocks" })
					for (const json& k : n.value(list, json::array()))
						next.push_back(k.get<std::string>());
			for (const std::string& k : next)
				if (const json* m = FindNode(c, k); m && !done.count(k) && met(*m))
					open.insert(k);
		}
		if (done.empty() && c.contains("first"))
			open.insert(c["first"].get<std::string>());
	}
	for (const json& n : c["nodes"])
		if (open.count(n["id"].get<std::string>()))
			out.push_back(n["id"].get<std::string>());
	return out;
}

std::string MissionPath(const json& c, const json& node)
{
	if (!node.contains("mission") || !node["mission"].is_string())
		return "";
	const std::string m = node["mission"].get<std::string>();
	if (m.find_first_of("\\/") != std::string::npos)
		return m;
	return "Campaigns\\" + c.value("id", std::string()) + "\\" + m;
}

std::vector<std::pair<std::string, float>> NodeEnvironment(const json& campaign, const std::string& nodeId, int season)
{
	std::vector<std::pair<std::string, float>> out;
	const std::string where = "campaign " + campaign.value("id", std::string());
	if (campaign.contains("environment") && campaign["environment"].is_object())
		out = MapFolder::EnvironmentBlock(campaign["environment"], where);
	if (season >= 0 && campaign.contains("calendar"))
		out.emplace_back("startSeason", (float)season);
	if (const json* n = FindNode(campaign, nodeId); n && n->contains("environment") && (*n)["environment"].is_object()) {
		auto more = MapFolder::EnvironmentBlock((*n)["environment"], where + ", node " + nodeId);
		out.insert(out.end(), more.begin(), more.end());
	}
	return out;
}

bool StartDate(const json& campaign, int& year, int& season)
{
	if (!campaign.contains("calendar") || !campaign["calendar"].is_object())
		return false;
	const json start = campaign["calendar"].value("start", json::object());
	year = start.is_object() && start.contains("year") && start["year"].is_number_integer() ? start["year"].get<int>() : 1000;
	season = start.is_object() && start.contains("season") ? std::max(0, SeasonIndex(start["season"])) : 0;
	return true;
}

void AdvanceDate(const json& campaign, int& year, int& season)
{
	if (!campaign.contains("calendar") || !campaign["calendar"].is_object())
		return;
	const json a = campaign["calendar"].value("advance", json("season"));
	int seasons = 0;
	if (a.is_number_integer())
		seasons = std::max(0, a.get<int>());
	else if (a == "season")
		seasons = 1;
	else if (a == "year")
		seasons = 4;
	const int total = std::clamp(season, 0, 3) + seasons;
	year += total / 4;
	season = total % 4;
}

int RunCommandLine(const std::vector<std::string>& args)
{
	LoadBCP("data.bcp");
	const std::string cmd = args.empty() ? std::string() : args[0];
	const std::string id = args.size() >= 2 ? args[1] : std::string("Kingmaker");
	if (cmd == "convert") {
		std::string text;
		if (!ReadGameFile(CamPath(id), text)) {
			printf("Campaign: %s not found in the game data\n", CamPath(id).c_str());
			return 1;
		}
		const ojson c = ConvertCam(text, id);
		json check = json(c);
		const std::string problem = Check(check);
		if (!problem.empty()) {
			printf("Campaign: the conversion of %s is not playable: %s\n", CamPath(id).c_str(), problem.c_str());
			return 1;
		}
		const std::filesystem::path out = args.size() >= 3 ? PathFromUtf8(args[2])
			: g_userPath / "exported" / "Campaigns" / PathFromUtf8(id) / "campaign.json";
		std::error_code ec;
		if (out.has_parent_path())
			std::filesystem::create_directories(out.parent_path(), ec);
		std::ofstream f(out, std::ios::binary);
		f << c.dump(1, '\t') << "\n";
		if (!f) {
			printf("Campaign: could not write %s\n", PathToUtf8(out).c_str());
			return 1;
		}
		printf("Campaign: %s converted into %s (%zu nodes)\n", CamPath(id).c_str(), PathToUtf8(out).c_str(), c["nodes"].size());
		return 0;
	}
	if (cmd == "check") {
		json c;
		std::string error;
		if (!Load(id, c, &error)) {
			printf("Campaign %s: %s\n", id.c_str(), error.c_str());
			return 1;
		}
		printf("Campaign %s (%s): %zu nodes, %s, first %s: OK\n", id.c_str(), SourceOf(id).c_str(), c["nodes"].size(),
			c["kind"].get<std::string>().c_str(), c["first"].get<std::string>().c_str());
		return 0;
	}
	if (cmd == "list") {
		for (const std::string& c : List())
			printf("%s\t%s\n", c.c_str(), SourceOf(c).c_str());
		return 0;
	}
	printf("wkbai --campaign convert [<id> [<file>]] | check [<id>] | list\n");
	return 2;
}

}
