// wkbai - missions as data (timeline step 17.11; the RE repo's docs/engine/mission-json.md)
// Licensed under the GNU General Public License 3

#include "Mission.h"
#include "Language.h"
#include "MapFolder.h"
#include "file.h"
#include "server.h"
#include "gameset/gameset.h"
#include "gameset/actions.h"
#include "util/StriCompare.h"
#include "util/NetJson.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>

using json = nlohmann::json;

void LoadBCP(const char* fn);

namespace {
	struct Problem : std::runtime_error { using std::runtime_error::runtime_error; };
	[[noreturn]] void fail(const std::string& why) { throw Problem(why); }

	// a name that goes between quotes in the script (an item, an alias, a flag, a sound)
	std::string quotable(const json& v, const std::string& what)
	{
		if (!v.is_string() || v.get<std::string>().empty())
			fail(what + " is not a name");
		const std::string s = v.get<std::string>();
		if (s.find_first_of("\"\r\n") != std::string::npos)
			fail(what + " \"" + s + "\" has a quote or a line break");
		return s;
	}
	std::string num(double v)
	{
		char buf[48];
		snprintf(buf, sizeof(buf), "%.6g", v);
		return buf;
	}
	double number(const json& v, const std::string& what)
	{
		if (!v.is_number())
			fail(what + " is not a number");
		return v.get<double>();
	}
	// [x, z] (or [x, y, z]: y is not used) on the ground
	std::pair<double, double> groundPoint(const json& v, const std::string& what)
	{
		if (!v.is_array() || (v.size() != 2 && v.size() != 3))
			fail(what + " is not [x, z]");
		const double x = number(v[0], what), z = number(v[v.size() - 1], what);
		return { x, z };
	}
	// a key part of the mission's id: letters and digits, upper case
	std::string keyPart(const std::string& id)
	{
		std::string k;
		for (char c : id)
			k += isalnum((unsigned char)c) ? (char)toupper((unsigned char)c) : '_';
		return k;
	}

	// The compiler: the script's parts as they are made, then put together in order
	struct Compiler {
		const json& m;
		Missions::Compiled& out;
		std::string keyBase;
		std::set<std::string> objectiveIds, cameraIds, triggerIds;
		std::map<std::string, std::string> objectiveKeys; // id -> Language key
		std::map<std::string, std::string> windowsById;   // "windows" id -> GAME_TEXT_WINDOW name
		std::set<std::string> declaredItems, declaredAliases;
		std::vector<std::string> windows, cameras, sequences, equations;
		int textCount = 0, windowCount = 0, cinematicCount = 0, afterCount = 0, equationCount = 0, winCount = 0;
		std::map<std::string, std::string> winSequences; // outcome -> sequence
		std::set<std::string> flagsUsed;

		Compiler(const json& m, Missions::Compiled& out) : m(m), out(out) {}

		std::string text(const json& owner, const std::string& field, const std::string& what)
		{
			if (owner.contains(field + "Key")) {
				const json& k = owner[field + "Key"];
				if (!k.is_string() || k.get<std::string>().empty() || k.get<std::string>().find_first_of(" \t\"\r\n") != std::string::npos)
					fail(what + ": \"" + field + "Key\" is not a text key");
				return k.get<std::string>();
			}
			if (!owner.contains(field) || !owner[field].is_string())
				fail(what + " has no \"" + field + "\" (or \"" + field + "Key\")");
			const std::string key = keyBase + "_" + std::to_string(++textCount);
			out.texts[key] = owner[field].get<std::string>();
			return key;
		}
		std::string item(const std::string& name)
		{
			declaredItems.insert(name);
			return "\"" + name + "\"";
		}
		std::string player(const json& owner)
		{
			int p = 1;
			if (owner.contains("player")) {
				if (!owner["player"].is_number_integer() || owner["player"].get<int>() < 1 || owner["player"].get<int>() > Missions::PLAYERS)
					fail("\"player\" is not a number from 1 to " + std::to_string(Missions::PLAYERS));
				p = owner["player"].get<int>();
			}
			return "FINDER_ALIAS \"Mission Player " + std::to_string(p) + "\"";
		}
		static std::string indent(int depth) { return std::string(depth, '\t'); }
		// a small equation of its own, from ENODE lines at depth 1; its name
		std::string equation(const std::vector<std::string>& nodes)
		{
			const std::string name = "wkbai Equation " + std::to_string(++equationCount);
			std::string e = "EQUATION \"" + name + "\"\n";
			for (const std::string& n : nodes)
				e += n + "\n";
			e += "END_EQUATION\n";
			equations.push_back(e);
			return name;
		}

		// ---- conditions: ENODE lines ----
		void compare(const json& c, const std::string& value, const char* defaultOp, double defaultTo, int depth, std::vector<std::string>& L)
		{
			static const std::pair<const char*, const char*> ops[] = { { ">=", "GREATER_THAN_OR_EQUAL_TO" }, { "<=", "LESS_THAN_OR_EQUAL_TO" },
				{ ">", "GREATER_THAN" }, { "<", "LESS_THAN" }, { "==", "EQUALS" }, { "!=", "!=" } };
			const char* op = defaultOp;
			double to = defaultTo;
			int found = 0;
			for (const auto& [k, node] : ops)
				if (c.contains(k)) {
					op = k;
					to = number(c[k], std::string("\"") + k + "\"");
					found++;
				}
			if (found > 1)
				fail("a condition with two comparisons");
			const char* node = nullptr;
			for (const auto& [k, n] : ops)
				if (std::string(k) == op)
					node = n;
			if (std::string(op) == "!=") {
				L.push_back(indent(depth) + "ENODE NOT");
				depth++;
				node = "EQUALS";
			}
			L.push_back(indent(depth) + "ENODE " + node);
			L.push_back(indent(depth + 1) + "ENODE " + value);
			L.push_back(indent(depth + 1) + "ENODE CONSTANT " + num(to));
		}
		void condition(const json& c, int depth, std::vector<std::string>& L)
		{
			if (!c.is_object() || c.empty())
				fail("a condition is not an object");
			auto many = [&](const json& list, const char* node) {
				if (!list.is_array() || list.empty())
					fail(std::string("\"") + (std::string(node) == "AND" ? "all" : "any") + "\" is not a list of conditions");
				// AND and OR take two: a chain to the right
				std::function<void(size_t, int)> chain = [&](size_t i, int d) {
					if (i + 1 == list.size()) {
						condition(list[i], d, L);
						return;
					}
					L.push_back(indent(d) + "ENODE " + node);
					condition(list[i], d + 1, L);
					chain(i + 1, d + 1);
				};
				chain(0, depth);
			};
			if (c.contains("all"))
				many(c["all"], "AND");
			else if (c.contains("any"))
				many(c["any"], "OR");
			else if (c.contains("not")) {
				L.push_back(indent(depth) + "ENODE NOT");
				condition(c["not"], depth + 1, L);
			}
			else if (c.contains("start"))
				L.push_back(indent(depth) + "ENODE CONSTANT 1");
			else if (c.contains("after"))
				compare(json{ { ">=", number(c["after"], "\"after\"") } }, "ITEM_VALUE " + item("wkbai Mission Seconds") + " FINDER_LEVEL", ">=", 0, depth, L);
			else if (c.contains("flag")) {
				const std::string f = quotable(c["flag"], "a flag");
				if (f.find('=') != std::string::npos)
					fail("the flag \"" + f + "\" has a '='");
				flagsUsed.insert(f);
				compare(c, "CAMPAIGN_FLAG \"" + f + "\"", "!=", 0, depth, L);
			}
			else if (c.contains("item"))
				compare(c, "ITEM_VALUE " + item(quotable(c["item"], "an item")) + " " + player(c), ">=", 1, depth, L);
			else if (c.contains("near")) {
				const json& n = c["near"];
				if (!n.is_object() || !n.contains("at") || !n.contains("radius"))
					fail("\"near\" is not { \"at\": [x, z], \"radius\" }");
				const auto [x, z] = groundPoint(n["at"], "\"near.at\"");
				compare(c, "UNITS_NEAR_POSITION " + player(n) + " ABSOLUTE_POSITION " + num(x) + " 0 " + num(z) + " 0 0 CONSTANT "
					+ num(number(n["radius"], "\"near.radius\"")), ">=", 1, depth, L);
			}
			else if (c.contains("alias")) {
				const std::string a = quotable(c["alias"], "an alias");
				declaredAliases.insert(a);
				compare(c, "NUM_OBJECTS FINDER_ALIAS \"" + a + "\"", "<=", 0, depth, L);
			}
			else if (c.contains("objective")) {
				const std::string id = c["objective"].is_string() ? c["objective"].get<std::string>() : std::string();
				if (!objectiveIds.count(id))
					fail("a condition names no objective: " + c["objective"].dump());
				compare(c, "ITEM_VALUE " + item("wkbai Objective " + id + " Done") + " FINDER_LEVEL", "!=", 0, depth, L);
			}
			else if (c.contains("trigger")) {
				const std::string id = c["trigger"].is_string() ? c["trigger"].get<std::string>() : std::string();
				if (!triggerIds.count(id))
					fail("a condition names no trigger: " + c["trigger"].dump());
				compare(c, "ITEM_VALUE " + item("wkbai Trigger " + id + " Fired") + " FINDER_LEVEL", "!=", 0, depth, L);
			}
			else if (c.contains("script")) {
				if (!c["script"].is_string() || c["script"].get<std::string>().find_first_of("\r\n") != std::string::npos)
					fail("\"script\" in a condition is not one line of a value");
				compare(c, c["script"].get<std::string>(), "!=", 0, depth, L);
			}
			else
				fail("a condition of no known kind: " + c.dump());
		}

		// ---- camera paths ----
		// a camera path's keys as INTERPOLATE_TO lines; the time it takes
		double cameraKeys(const json& cam, const std::string& what, std::vector<std::string>& L)
		{
			if (!cam.is_object() || !cam.contains("keys") || !cam["keys"].is_array() || cam["keys"].empty())
				fail(what + " has no \"keys\"");
			double total = 0;
			for (const json& k : cam["keys"]) {
				if (!k.is_object() || !k.contains("at") || !k["at"].is_array() || k["at"].size() != 3)
					fail(what + ": a key without \"at\": [x, y, z]");
				const double x = number(k["at"][0], what), y = number(k["at"][1], what), z = number(k["at"][2], what);
				double pitch = 0, yaw = 0;
				if (k.contains("look")) {
					// the view from "at" to "look": yaw from the ground direction (the original's
					// paths: dx = -sin(yaw), dz = cos(yaw)), pitch up from the horizontal (negative:
					// down); both as the original's levels write them, from 0 to 2 pi
					if (!k["look"].is_array() || k["look"].size() != 3)
						fail(what + ": \"look\" is not [x, y, z]");
					const double dx = number(k["look"][0], what) - x, dy = number(k["look"][1], what) - y, dz = number(k["look"][2], what) - z;
					const double pi2 = 6.283185307179586;
					yaw = std::fmod(std::atan2(-dx, dz) + pi2, pi2); // det: not the simulation (the compiler's numbers, written into the script)
					pitch = std::fmod(std::atan2(dy, std::sqrt(dx * dx + dz * dz)) + pi2, pi2); // det: not the simulation (as above)
				}
				else {
					pitch = k.contains("pitch") ? number(k["pitch"], what + " \"pitch\"") : 0.0;
					yaw = k.contains("yaw") ? number(k["yaw"], what + " \"yaw\"") : 0.0;
				}
				const double t = k.contains("time") ? number(k["time"], what + " \"time\"") : 0.0;
				if (t < 0)
					fail(what + ": a negative \"time\"");
				if (&k != &cam["keys"][0])
					total += t;
				L.push_back("\tINTERPOLATE_TO ABSOLUTE_POSITION " + num(x) + " " + num(y) + " " + num(z) + " " + num(pitch) + " " + num(yaw) + " CONSTANT " + num(t));
			}
			return total;
		}
		const json& cameraOf(const json& ref, const std::string& what)
		{
			if (ref.is_string()) {
				if (!cameraIds.count(ref.get<std::string>()))
					fail(what + " names no camera: " + ref.dump());
				return m["cameras"][ref.get<std::string>()];
			}
			return ref;
		}

		// ---- text windows ----
		// a GAME_TEXT_WINDOW of the given pages with one OK button running `onOk`; its name
		std::string window(const json& owner, const std::string& what, const std::vector<std::string>& onOk)
		{
			const std::string name = "wkbai Text " + std::to_string(++windowCount);
			std::string w = "GAME_TEXT_WINDOW \"" + name + "\"\n\tPIXEL_WIDTH 540\n";
			if (owner.value("bottom", true))
				w += "\tPUT_AT_BOTTOM_OF_SCREEN\n";
			json pages = json::array();
			if (owner.contains("pages")) {
				if (!owner["pages"].is_array() || owner["pages"].empty())
					fail(what + ": \"pages\" is not a list");
				pages = owner["pages"];
			}
			else
				pages.push_back(owner);
			for (json page : pages) {
				if (page.is_string())
					page = json{ { "text", page } };
				if (!page.is_object())
					fail(what + ": a page is not text or { \"text\" }");
				w += "\tPAGE\n\t\tTEXT_BODY " + text(page, "text", what) + "\n";
				if (page.contains("sound"))
					w += "\t\tACTIVATION_SOUND \"" + quotable(page["sound"], what + " \"sound\"") + "\"\n";
				w += "\tPAGE_END\n";
			}
			// its buttons: OK, or the choices given ("buttons": [ { "text" | "textKey", "do": [...] } ]),
			// each closing the window and running `onOk`, then its own actions
			json buttons = json::array({ json::object() });
			if (owner.contains("buttons")) {
				if (!owner["buttons"].is_array() || owner["buttons"].empty() || owner["buttons"].size() > 4)
					fail(what + ": \"buttons\" is not a list of 1 to 4 buttons");
				buttons = owner["buttons"];
			}
			for (const json& b : buttons) {
				if (!b.is_object())
					fail(what + ": a button is not an object");
				const std::string label = b.contains("text") || b.contains("textKey") ? text(b, "text", what + " button") : keyBase + "_OK";
				w += "\tBUTTON\n\t\tBUTTON_TEXT " + label + "\n\t\tON_CLICK_WINDOW_ACTION CLOSE_WINDOW\n\t\tON_CLICK_SEQUENCE\n";
				std::vector<std::string> lines = onOk;
				if (b.contains("do"))
					actions(b["do"], what + " button \"do\"", 0, lines);
				for (const std::string& a : lines)
					w += "\t\t\t" + a + "\n";
				w += "\t\tEND_ON_CLICK_SEQUENCE\n\tBUTTON_END\n";
			}
			w += "GAME_TEXT_WINDOW_END\n";
			windows.push_back(w);
			return name;
		}

		// ---- cinematics (intro, outro, "cinematic") ----
		// The player's interface off (and the time locked when asked: by default with text), a
		// camera path played, a text window shown; it ends with the window's OK, or without text
		// when the path has played (its time, in game time, or the path's own end), then the
		// interface comes back, the time is unlocked and `then` runs. Returns the action that
		// starts it.
		std::string cinematic(const json& c, const std::string& what, const std::vector<std::string>& thenExtra = {})
		{
			if (!c.is_object())
				fail(what + " is not an object");
			const int n = ++cinematicCount;
			const std::string start = "wkbai Cinematic " + std::to_string(n), end = start + " End";
			const std::string done = item(start + " Done");
			const bool hasText = c.contains("text") || c.contains("textKey") || c.contains("pages");
			const bool lock = c.contains("lockTime") ? c["lockTime"].get<bool>() : hasText;
			const bool interfaceOff = c.value("interface", false) == false;
			const std::string p1 = "FINDER_ALIAS \"Mission Player 1\"";
			std::vector<std::string> startLines, endLines;
			startLines.push_back("ACTION SET_ITEM " + done + " FINDER_LEVEL CONSTANT 0");
			if (lock)
				startLines.push_back("ACTION LOCK_TIME");
			if (interfaceOff)
				startLines.push_back("ACTION DISABLE_GAME_INTERFACE " + p1);
			double duration = c.contains("seconds") ? number(c["seconds"], what + " \"seconds\"") : 0.0;
			bool loop = false;
			if (c.contains("camera")) {
				const json& cam = cameraOf(c["camera"], what);
				std::vector<std::string> keys;
				const double t = cameraKeys(cam, what + " camera", keys);
				loop = cam.value("loop", false);
				if (!c.contains("seconds"))
					duration = t;
				const std::string path = "wkbai Camera " + std::to_string(n);
				std::string p = "CAMERA_PATH \"" + path + "\"\n";
				if (cam.value("fromCurrent", false))
					p += "\tSTART_AT_CURRENT_CAMERA_POSITION\n";
				for (const std::string& k : keys)
					p += k + "\n";
				if (loop)
					p += "\tLOOP_CAMERA_PATH\n";
				else
					p += "\tPOST_PLAY_SEQUENCE\n\t\tACTION EXECUTE_SEQUENCE \"" + end + "\" FINDER_LEVEL\n\tEND_POST_PLAY_SEQUENCE\n";
				p += "END_CAMERA_PATH\n";
				cameras.push_back(p);
				startLines.push_back("ACTION PLAY_CAMERA_PATH \"" + path + "\" " + p1);
				endLines.push_back("ACTION STOP_CAMERA_PATH_PLAYBACK " + p1 + " SKIP_ACTIONS");
			}
			if (hasText)
				startLines.push_back("ACTION DISPLAY_GAME_TEXT_WINDOW \"" + window(c, what, { "ACTION EXECUTE_SEQUENCE \"" + end + "\" FINDER_LEVEL" }) + "\" " + p1);
			else {
				if (lock && (!c.contains("camera") || loop))
					fail(what + ": the time locked with nothing to end it (give it text, or a camera path that doesn't loop)");
				if (loop && !c.contains("seconds"))
					fail(what + ": a looping camera path without text needs \"seconds\"");
				if (!lock)
					startLines.push_back("ACTION EXECUTE_SEQUENCE_AFTER_DELAY \"" + end + "\" FINDER_LEVEL CONSTANT " + num(std::max(duration, 0.05)));
			}
			if (interfaceOff)
				endLines.push_back("ACTION ENABLE_GAME_INTERFACE " + p1);
			if (lock)
				endLines.push_back("ACTION UNLOCK_TIME");
			if (c.contains("then"))
				actions(c["then"], what + " \"then\"", 0, endLines);
			endLines.insert(endLines.end(), thenExtra.begin(), thenExtra.end());
			std::string s = "ACTION_SEQUENCE \"" + start + "\"\n";
			for (const std::string& l : startLines)
				s += "\t" + l + "\n";
			s += "END_ACTION_SEQUENCE\n";
			const std::string notDone = equation({ "\tENODE IS_ZERO", "\t\tENODE ITEM_VALUE " + done + " FINDER_LEVEL" });
			s += "ACTION_SEQUENCE \"" + end + "\"\n\tACTION UPON_CONDITION EQUATION_RESULT \"" + notDone + "\" FINDER_LEVEL\n";
			s += "\t\tACTION SET_ITEM " + done + " FINDER_LEVEL CONSTANT 1\n";
			for (const std::string& l : endLines)
				s += "\t\t" + l + "\n";
			s += "\tEND_UPON_CONDITION\nEND_ACTION_SEQUENCE\n";
			sequences.push_back(s);
			return "ACTION EXECUTE_SEQUENCE \"" + start + "\" FINDER_LEVEL";
		}

		// ---- actions: ACTION lines ----
		void actions(const json& list, const std::string& what, int depth, std::vector<std::string>& L)
		{
			if (!list.is_array())
				fail(what + " is not a list of actions");
			for (const json& a : list)
				action(a, what, depth, L);
		}
		std::string objectiveKey(const json& v, const std::string& what)
		{
			const std::string id = v.is_string() ? v.get<std::string>() : std::string();
			if (!objectiveIds.count(id))
				fail(what + " names no objective: " + v.dump());
			return objectiveKeys[id];
		}
		void setOrAdd(const json& a, const std::string& value, const std::string& target, const std::string& what, std::vector<std::string>& L, bool flag)
		{
			std::string v;
			if (a.contains("set"))
				v = "CONSTANT " + num(number(a["set"], what + " \"set\""));
			else if (a.contains("add"))
				v = "";
			else
				v = "CONSTANT 1"; // a flag named alone: set to 1
			if (flag) {
				if (a.contains("add")) {
					// SET_CAMPAIGN_FLAG takes a value: the flag plus the number, by an equation
					const std::string e = equation({ "\tENODE ADDITION", "\t\tENODE " + value, "\t\tENODE CONSTANT " + num(number(a["add"], what + " \"add\"")) });
					v = "EQUATION_RESULT \"" + e + "\" FINDER_LEVEL";
				}
				L.push_back("ACTION SET_CAMPAIGN_FLAG " + target + " " + v);
			}
			else if (a.contains("add"))
				L.push_back("ACTION INCREASE_ITEM " + target + " CONSTANT " + num(number(a["add"], what + " \"add\"")));
			else
				L.push_back("ACTION SET_ITEM " + target + " " + v);
		}
		void action(const json& a, const std::string& what, int depth, std::vector<std::string>& L)
		{
			if (!a.is_object() || a.empty())
				fail(what + ": an action is not an object");
			const std::string p1 = "FINDER_ALIAS \"Mission Player 1\"";
			if (a.contains("objective")) {
				const std::string key = objectiveKey(a["objective"], what);
				const std::string state = a.value("state", std::string("show"));
				const std::string id = a["objective"].get<std::string>();
				if (state == "show")
					L.push_back("ACTION SHOW_MISSION_OBJECTIVES_ENTRY " + key + " " + p1);
				else if (state == "inactive")
					L.push_back("ACTION SHOW_MISSION_OBJECTIVES_ENTRY_INACTIVE " + key + " " + p1);
				else if (state == "hide")
					L.push_back("ACTION HIDE_MISSION_OBJECTIVES_ENTRY " + key + " " + p1);
				else if (state == "done") {
					L.push_back("ACTION SHOW_MISSION_OBJECTIVES_ENTRY_INACTIVE " + key + " " + p1);
					L.push_back("ACTION STOP_INDICATING_POSITION_OF_MISSION_OBJECTIVES_ENTRY " + key + " " + p1);
					L.push_back("ACTION SET_ITEM " + item("wkbai Objective " + id + " Done") + " FINDER_LEVEL CONSTANT 1");
				}
				else
					fail(what + ": objective state \"" + state + "\" (show, inactive, hide or done)");
			}
			else if (a.contains("marker")) {
				const std::string key = objectiveKey(a["marker"], what);
				if (a.value("off", false))
					L.push_back("ACTION STOP_INDICATING_POSITION_OF_MISSION_OBJECTIVES_ENTRY " + key + " " + p1);
				else if (a.contains("follow")) {
					const std::string al = quotable(a["follow"], "\"follow\"");
					declaredAliases.insert(al);
					L.push_back("ACTION TRACK_OBJECT_POSITION_FROM_MISSION_OBJECTIVES_ENTRY " + key + " FINDER_ALIAS \"" + al + "\" " + p1);
				}
				else {
					const auto [x, z] = groundPoint(a.value("at", json()), what + " \"marker\" \"at\"");
					L.push_back("ACTION INDICATE_POSITION_OF_MISSION_OBJECTIVES_ENTRY " + key + " ABSOLUTE_POSITION " + num(x) + " 0 " + num(z) + " 0 0 " + p1);
				}
			}
			else if (a.contains("text") || a.contains("textKey") || a.contains("pages")) {
				std::vector<std::string> onOk;
				if (a.contains("then"))
					actions(a["then"], what + " \"then\"", 0, onOk);
				L.push_back("ACTION DISPLAY_GAME_TEXT_WINDOW \"" + window(a, what, onOk) + "\" " + p1);
			}
			else if (a.contains("window")) {
				const std::string id = a["window"].is_string() ? a["window"].get<std::string>() : std::string();
				if (!windowsById.count(id))
					fail(what + " names no window: " + a["window"].dump());
				L.push_back("ACTION DISPLAY_GAME_TEXT_WINDOW \"" + windowsById[id] + "\" " + p1);
			}
			else if (a.contains("flag")) {
				const std::string f = quotable(a["flag"], "a flag");
				if (f.find('=') != std::string::npos)
					fail("the flag \"" + f + "\" has a '='");
				flagsUsed.insert(f);
				setOrAdd(a, "CAMPAIGN_FLAG \"" + f + "\"", "\"" + f + "\"", what, L, true);
			}
			else if (a.contains("item"))
				setOrAdd(a, "", item(quotable(a["item"], "an item")) + " " + player(a), what, L, false);
			else if (a.contains("camera")) {
				// a camera path played alone (the interface and the time left as they are)
				const json& cam = cameraOf(a["camera"], what);
				std::vector<std::string> keys;
				cameraKeys(cam, what + " camera", keys);
				const std::string path = "wkbai Camera Path " + std::to_string(++cinematicCount);
				std::string p = "CAMERA_PATH \"" + path + "\"\n";
				if (cam.value("fromCurrent", false))
					p += "\tSTART_AT_CURRENT_CAMERA_POSITION\n";
				for (const std::string& k : keys)
					p += k + "\n";
				if (cam.value("loop", false))
					p += "\tLOOP_CAMERA_PATH\n";
				p += "END_CAMERA_PATH\n";
				cameras.push_back(p);
				L.push_back("ACTION PLAY_CAMERA_PATH \"" + path + "\" " + p1);
			}
			else if (a.contains("cinematic"))
				L.push_back(cinematic(a["cinematic"].is_string() ? json{ { "camera", a["cinematic"] } } : a["cinematic"], what + " \"cinematic\""));
			else if (a.contains("enable") || a.contains("disable")) {
				const bool on = a.contains("enable");
				const json& t = a[on ? "enable" : "disable"];
				const std::string id = t.is_string() ? t.get<std::string>() : std::string();
				if (!triggerIds.count(id))
					fail(what + " names no trigger: " + t.dump());
				L.push_back("ACTION SET_ITEM " + item("wkbai Trigger " + id + " Off") + " FINDER_LEVEL CONSTANT " + (on ? "0" : "1"));
			}
			else if (a.contains("after")) {
				const double s = number(a["after"], what + " \"after\"");
				const std::string name = "wkbai After " + std::to_string(++afterCount);
				std::vector<std::string> body;
				actions(a.value("do", json::array()), what + " \"after\" \"do\"", 0, body);
				std::string seq = "ACTION_SEQUENCE \"" + name + "\"\n";
				for (const std::string& l : body)
					seq += "\t" + l + "\n";
				seq += "END_ACTION_SEQUENCE\n";
				sequences.push_back(seq);
				L.push_back("ACTION EXECUTE_SEQUENCE_AFTER_DELAY \"" + name + "\" FINDER_LEVEL CONSTANT " + num(std::max(s, 0.0)));
			}
			else if (a.contains("win")) {
				const json& w = a["win"];
				std::string outcome;
				if (w.is_string())
					outcome = w.get<std::string>().empty() ? std::string() : quotable(w, "an outcome");
				else if (!w.is_boolean())
					fail(what + ": \"win\" is not an outcome or true");
				const std::string conquer = outcome.empty() ? std::string("ACTION CONQUER_LEVEL") : "ACTION CONQUER_LEVEL \"" + outcome + "\"";
				// the mission's outro first (an outcome's own when it has one), then the win
				json outro;
				if (m.contains("outcomes") && m["outcomes"].is_object() && m["outcomes"].contains(outcome) && m["outcomes"][outcome].contains("outro"))
					outro = m["outcomes"][outcome]["outro"];
				else if (m.contains("outro"))
					outro = m["outro"];
				if (outro.is_null())
					L.push_back(conquer);
				else {
					if (!winSequences.count(outcome))
						winSequences[outcome] = cinematic(outro, "the outro", { conquer });
					L.push_back(winSequences[outcome]);
				}
			}
			else if (a.contains("lose"))
				L.push_back("ACTION EXIT_TO_MAIN_MENU");
			else if (a.contains("end"))
				L.push_back("ACTION CONQUER_LEVEL");
			else if (a.contains("lockTime"))
				L.push_back(a["lockTime"].get<bool>() ? "ACTION LOCK_TIME" : "ACTION UNLOCK_TIME");
			else if (a.contains("interface"))
				L.push_back(std::string(a["interface"].get<bool>() ? "ACTION ENABLE_GAME_INTERFACE " : "ACTION DISABLE_GAME_INTERFACE ") + p1);
			else if (a.contains("script")) {
				json lines = a["script"].is_string() ? json::array({ a["script"] }) : a["script"];
				if (!lines.is_array())
					fail(what + ": \"script\" is not a line or a list of lines");
				for (const json& l : lines) {
					if (!l.is_string() || l.get<std::string>().find_first_of("\r\n") != std::string::npos)
						fail(what + ": a \"script\" line is not one line");
					L.push_back(l.get<std::string>());
				}
			}
			else
				fail(what + ": an action of no known kind: " + a.dump());
		}

		void run()
		{
			if (!m.is_object())
				fail("not a JSON object");
			if (m.value("format", std::string()) != Missions::FORMAT)
				fail(std::string("\"format\" is not \"") + Missions::FORMAT + "\"");
			const json version = m.value("version", json(1));
			if (!version.is_number_integer() || version.get<int>() < 1)
				fail("\"version\" is not a whole number from 1");
			if (version.get<int>() > Missions::VERSION)
				fail("made for a newer wkbai (mission version " + std::to_string(version.get<int>()) + ", this one reads " + std::to_string(Missions::VERSION) + ")");
			if (!m.contains("id") || !m["id"].is_string() || m["id"].get<std::string>().empty() || m["id"].get<std::string>().size() > 64
				|| m["id"].get<std::string>().find_first_of("\"\\/:*?<>|\r\n") != std::string::npos)
				fail("\"id\" is missing or not a file name");
			out.id = m["id"].get<std::string>();
			keyBase = "WKBAI_MISSION_" + keyPart(out.id);
			out.texts[keyBase + "_OK"] = "OK";
			if (m.contains("level")) {
				if (!m["level"].is_string())
					fail("\"level\" is not a file name");
				out.level = m["level"].get<std::string>();
			}
			if (m.contains("settings")) {
				const json& s = m["settings"];
				if (!s.is_object())
					fail("\"settings\" is not an object");
				if (s.contains("environment")) {
					if (!s["environment"].is_object())
						fail("\"settings.environment\" is not an object");
					out.environment = MapFolder::EnvironmentBlock(s["environment"], "mission " + out.id);
				}
			}
			// the names first, so that anything may refer to anything
			if (m.contains("objectives")) {
				if (!m["objectives"].is_array())
					fail("\"objectives\" is not a list");
				for (const json& o : m["objectives"])
					if (!o.is_object() || !o.contains("id") || !o["id"].is_string() || o["id"].get<std::string>().empty()
						|| o["id"].get<std::string>().find_first_of("\"\r\n") != std::string::npos || !objectiveIds.insert(o["id"].get<std::string>()).second)
						fail("an objective without an \"id\", or one twice");
			}
			if (m.contains("cameras")) {
				if (!m["cameras"].is_object())
					fail("\"cameras\" is not an object of camera paths by id");
				for (const auto& [id, cam] : m["cameras"].items()) {
					std::vector<std::string> keys;
					cameraKeys(cam, "camera \"" + id + "\"", keys);
					cameraIds.insert(id);
				}
			}
			if (m.contains("triggers")) {
				if (!m["triggers"].is_array())
					fail("\"triggers\" is not a list");
				for (const json& t : m["triggers"])
					if (!t.is_object() || !t.contains("id") || !t["id"].is_string() || t["id"].get<std::string>().empty()
						|| t["id"].get<std::string>().find_first_of("\"\r\n") != std::string::npos || !triggerIds.insert(t["id"].get<std::string>()).second)
						fail("a trigger without an \"id\", or one twice");
			}
			if (m.contains("outcomes") && !m["outcomes"].is_object())
				fail("\"outcomes\" is not an object of outcomes");

			// the objectives (MISSION_OBJECTIVES; the window's title the mission's name)
			std::string objectives;
			std::vector<std::string> startLines;
			if (!objectiveIds.empty()) {
				objectives = "MISSION_OBJECTIVES \"wkbai Mission\"\n";
				if (m.contains("name") || m.contains("nameKey"))
					objectives += "\tMISSION_NAME " + text(m, "name", "the mission") + "\n";
				for (const json& o : m["objectives"]) {
					const std::string id = o["id"].get<std::string>();
					const std::string what = "objective \"" + id + "\"";
					const std::string key = text(o, "text", what);
					objectiveKeys[id] = key;
					const std::string state = o.value("state", std::string("show"));
					if (state != "show" && state != "hide" && state != "inactive")
						fail(what + ": state \"" + state + "\" (show, hide or inactive)");
					objectives += "\tMISSION_OBJECTIVE " + key + " " + (state == "show" ? "SHOW" : state == "inactive" ? "SHOW_INACTIVE" : "HIDE") + "\n";
					if (o.contains("marker")) {
						const auto [x, z] = groundPoint(o["marker"], what + " \"marker\"");
						startLines.push_back("ACTION INDICATE_POSITION_OF_MISSION_OBJECTIVES_ENTRY " + key + " ABSOLUTE_POSITION " + num(x) + " 0 " + num(z) + " 0 0 FINDER_ALIAS \"Mission Player 1\"");
					}
				}
				objectives += "END_MISSION_OBJECTIVES\n";
				startLines.insert(startLines.begin(), "ACTION SET_ACTIVE_MISSION_OBJECTIVES \"wkbai Mission\" FINDER_ALIAS \"Mission Player 1\"");
			}
			// named text windows ("windows": { "<id>": { "text" | "pages", "then" } })
			if (m.contains("windows")) {
				if (!m["windows"].is_object())
					fail("\"windows\" is not an object of text windows by id");
				for (const auto& [id, w] : m["windows"].items()) {
					std::vector<std::string> onOk;
					if (w.is_object() && w.contains("then"))
						actions(w["then"], "window \"" + id + "\" \"then\"", 0, onOk);
					windowsById[id] = window(w, "window \"" + id + "\"", onOk);
				}
			}
			// the triggers: off when not enabled from the start
			if (m.contains("triggers"))
				for (const json& t : m["triggers"])
					if (!t.value("enabled", true))
						startLines.push_back("ACTION SET_ITEM " + item("wkbai Trigger " + t["id"].get<std::string>() + " Off") + " FINDER_LEVEL CONSTANT 1");
			// the intro, then the start actions (they run under the intro: objectives, items)
			if (m.contains("intro"))
				startLines.push_back(cinematic(m["intro"], "the intro"));
			if (m.contains("start"))
				actions(m["start"], "\"start\"", 0, startLines);
			startLines.push_back("ACTION EXECUTE_SEQUENCE_AFTER_DELAY \"wkbai Mission Tick\" FINDER_LEVEL CONSTANT 1");
			// the tick: every second of game time, the seconds counted and each trigger checked in
			// the file's order
			std::vector<std::string> tickLines = { "ACTION INCREASE_ITEM " + item("wkbai Mission Seconds") + " FINDER_LEVEL CONSTANT 1" };
			std::vector<std::string> triggerSeqs;
			if (m.contains("triggers"))
				for (const json& t : m["triggers"]) {
					const std::string id = t["id"].get<std::string>();
					const std::string what = "trigger \"" + id + "\"";
					if (!t.contains("when"))
						fail(what + " has no \"when\"");
					std::vector<std::string> nodes;
					// ready: not off, not fired (unless it repeats), and its condition
					nodes.push_back("\tENODE AND");
					nodes.push_back("\t\tENODE IS_ZERO");
					nodes.push_back("\t\t\tENODE ITEM_VALUE " + item("wkbai Trigger " + id + " Off") + " FINDER_LEVEL");
					if (t.value("repeat", false))
						condition(t["when"], 2, nodes);
					else {
						nodes.push_back("\t\tENODE AND");
						nodes.push_back("\t\t\tENODE IS_ZERO");
						nodes.push_back("\t\t\t\tENODE ITEM_VALUE " + item("wkbai Trigger " + id + " Fired") + " FINDER_LEVEL");
						condition(t["when"], 3, nodes);
					}
					const std::string ready = equation(nodes);
					std::vector<std::string> body;
					actions(t.value("do", json::array()), what + " \"do\"", 0, body);
					std::string seq = "ACTION_SEQUENCE \"wkbai Trigger " + id + "\"\n";
					for (const std::string& l : body)
						seq += "\t" + l + "\n";
					seq += "END_ACTION_SEQUENCE\n";
					triggerSeqs.push_back(seq);
					tickLines.push_back("ACTION UPON_CONDITION EQUATION_RESULT \"" + ready + "\" FINDER_LEVEL");
					tickLines.push_back("\tACTION SET_ITEM " + item("wkbai Trigger " + id + " Fired") + " FINDER_LEVEL CONSTANT 1");
					tickLines.push_back("\tACTION EXECUTE_SEQUENCE \"wkbai Trigger " + id + "\" FINDER_LEVEL");
					tickLines.push_back("END_UPON_CONDITION");
				}
			tickLines.push_back("ACTION EXECUTE_SEQUENCE_AFTER_DELAY \"wkbai Mission Tick\" FINDER_LEVEL CONSTANT 1");

			// put together: declarations, objectives, windows, paths, equations, sequences
			std::string s = "// The mission \"" + out.id + "\" (mission.json), compiled by wkbai (Missions::Compile, step 17.11).\n"
				"// The original's keywords, and wkbai's SET_CAMPAIGN_FLAG, CAMPAIGN_FLAG and UNITS_NEAR_POSITION.\n\n";
			for (const std::string& i : declaredItems)
				s += "DECLARE_ITEM \"" + i + "\"\n";
			for (int p = 1; p <= Missions::PLAYERS; p++)
				s += "DECLARE_ALIAS \"Mission Player " + std::to_string(p) + "\"\n";
			for (const std::string& a : declaredAliases)
				s += "DECLARE_ALIAS \"" + a + "\"\n";
			s += "\n" + objectives;
			for (const std::string& w : windows)
				s += "\n" + w;
			for (const std::string& c : cameras)
				s += "\n" + c;
			for (const std::string& e : equations)
				s += "\n" + e;
			s += "\nACTION_SEQUENCE \"" + std::string(Missions::START_SEQUENCE) + "\"\n";
			for (const std::string& l : startLines)
				s += "\t" + l + "\n";
			s += "END_ACTION_SEQUENCE\n\nACTION_SEQUENCE \"wkbai Mission Tick\"\n";
			for (const std::string& l : tickLines)
				s += "\t" + l + "\n";
			s += "END_ACTION_SEQUENCE\n";
			for (const std::string& q : triggerSeqs)
				s += "\n" + q;
			for (const std::string& q : sequences)
				s += "\n" + q;
			out.script = s;
		}
	};

	Missions::Compiled s_active;
	bool s_isActive = false;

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
}

namespace Missions {

bool Compile(const json& mission, Compiled& out, std::string* error)
{
	out = {};
	try {
		Compiler c(mission, out);
		c.run();
	}
	catch (const Problem& p) {
		if (error)
			*error = p.what();
		return false;
	}
	catch (const json::exception& e) {
		if (error)
			*error = std::string("a value of the wrong kind (") + e.what() + ")";
		return false;
	}
	return true;
}

std::string Check(const json& mission)
{
	Compiled c;
	std::string error;
	return Compile(mission, c, &error) ? std::string() : error;
}

bool LoadAndCompile(const std::string& path, Compiled& out, std::string* error)
{
	std::string text;
	if (!ReadGameFile(path, text)) {
		std::ifstream f(PathFromUtf8(path), std::ios::binary);
		if (!f) {
			if (error)
				*error = path + " not found";
			return false;
		}
		std::ostringstream ss;
		ss << f.rdbuf();
		text = ss.str();
	}
	const json m = json::parse(text, nullptr, false);
	if (m.is_discarded()) {
		if (error)
			*error = path + " is not JSON";
		return false;
	}
	std::string why;
	if (!Compile(m, out, &why)) {
		if (error)
			*error = path + ": " + why;
		return false;
	}
	return true;
}

void Activate(const Compiled& mission)
{
	s_active = mission;
	s_isActive = true;
	auto& folder = g_gameSetFolderOverrides[FOLDER];
	folder.clear();
	folder[mission.id + ".cpp"] = mission.script;
	Language::SetMissionText(mission.texts);
	printf("Mission %s: %zu lines of script, %zu texts\n", mission.id.c_str(), (size_t)std::count(mission.script.begin(), mission.script.end(), '\n'), mission.texts.size());
}

void Deactivate()
{
	if (!s_isActive)
		return;
	s_active = {};
	s_isActive = false;
	g_gameSetFolderOverrides.erase(FOLDER);
	Language::SetMissionText({});
}

bool Active() { return s_isActive; }
const Compiled& ActiveMission() { return s_active; }

std::string SaveText()
{
	json j = { { "id", s_active.id }, { "script", s_active.script }, { "texts", s_active.texts } };
	if (!s_active.level.empty())
		j["level"] = s_active.level;
	return j.dump();
}

bool ActivateSaveText(const std::string& text)
{
	// (a host's snapshot too)
	const json j = NetJson::Parse(text, NetJson::MAX_FILE_DEPTH);
	if (!j.is_object() || !j.contains("script") || !j["script"].is_string()
		|| (j.contains("id") && !j["id"].is_string()) || (j.contains("level") && !j["level"].is_string()))
		return false;
	Compiled c;
	c.id = j.value("id", std::string("mission"));
	c.script = j["script"].get<std::string>();
	c.level = j.value("level", std::string());
	if (j.contains("texts") && j["texts"].is_object())
		for (const auto& [k, v] : j["texts"].items())
			if (v.is_string())
				c.texts[k] = v.get<std::string>();
	Activate(c);
	return true;
}

void StartLevel(Server& server)
{
	if (!s_isActive || !server.gameSet)
		return;
	const GameSet& gs = *server.gameSet;
	const int seq = gs.actionSequences.names.getIndex(START_SEQUENCE);
	ServerGameObject* level = server.getLevel();
	if (seq < 0 || !level)
		return;
	// the players: the human's place (1027) first, then the others by id (the neutral player left out)
	std::vector<ServerGameObject*> players;
	for (auto& [type, list] : level->children)
		for (CommonGameObject* c : list)
			if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && c->id >= 1027 && c->blueprint->name.find("Neutral") == std::string::npos)
				players.push_back(c->dyncast<ServerGameObject>());
	std::sort(players.begin(), players.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
	for (int i = 0; i < PLAYERS; i++) {
		const int alias = gs.aliases.names.getIndex("Mission Player " + std::to_string(i + 1));
		if (alias < 0)
			continue;
		server.clearAlias(alias);
		if (i < (int)players.size())
			server.assignAlias(alias, players[i]);
	}
	printf("Mission %s: started with %zu players\n", s_active.id.c_str(), players.size());
	gs.actionSequences[seq].run(level);
}

int RunCommandLine(const std::vector<std::string>& args)
{
	LoadBCP("data.bcp");
	const std::string cmd = args.empty() ? std::string() : args[0];
	if ((cmd == "compile" || cmd == "check") && args.size() >= 2) {
		Compiled c;
		std::string error;
		if (!LoadAndCompile(args[1], c, &error)) {
			printf("Mission: %s\n", error.c_str());
			return 1;
		}
		if (cmd == "check") {
			printf("Mission %s: %zu lines of script, %zu texts: OK\n", c.id.c_str(), (size_t)std::count(c.script.begin(), c.script.end(), '\n'), c.texts.size());
			return 0;
		}
		const std::filesystem::path out = args.size() >= 3 ? PathFromUtf8(args[2]) : g_userPath / "exported" / "Missions" / PathFromUtf8(c.id + ".cpp");
		std::error_code ec;
		if (out.has_parent_path())
			std::filesystem::create_directories(out.parent_path(), ec);
		std::ofstream f(out, std::ios::binary);
		f << c.script;
		f << "\n// The mission's text (Language keys of its own):\n";
		std::map<std::string, std::string> sorted(c.texts.begin(), c.texts.end());
		for (const auto& [k, v] : sorted)
			f << "// " << k << " " << json(v).dump() << "\n";
		if (!f) {
			printf("Mission: could not write %s\n", PathToUtf8(out).c_str());
			return 1;
		}
		printf("Mission %s compiled into %s\n", c.id.c_str(), PathToUtf8(out).c_str());
		return 0;
	}
	printf("wkbai --mission compile <mission.json> [<out.cpp>] | check <mission.json>\n");
	return 2;
}

}
