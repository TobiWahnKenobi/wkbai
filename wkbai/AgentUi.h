// wkbai - agent control: what is on the screen, for aiming (the UI registry and the world)
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

// Agent control's eyes for aiming (docs/engine/agent-control.md in the RE repo). Nothing here
// acts: it says where things are drawn, so that AgentServer can move the agent's cursor there
// and click with AgentInput, as a person would.
//
// The UI registry: every interactive element the screen draws this frame (the Lua HUD's
// buttons, the front end's buttons and tabs, the minimap, ImGui's items) puts itself in a list,
// and the list of the last whole frame is what the agent sees. Elements of the same id get "#2",
// "#3" in drawing order. While agent control is off, Add returns at once.
namespace AgentUi {

struct Element {
	std::string id;     // "cmd:Build Farm", "tab:ECONOMIC", "button:Options", "imgui:Start level", "minimap"
	std::string label;  // what the player reads on it (may be empty)
	int x, y, w, h;     // window pixels (g_mouseX/Y)
	bool enabled;
	// the in-game help's ids for it, "a|b|c": the first with a page wins (help/Help.h); empty:
	// the help derives one from the id. A help-only element ("help:...") is no button to click.
	std::string help;
	// the label in English (Localization.h), which the help's headings are found by; Add fills it in
	std::string english;
};

// The registry is kept while agent control is on, and while the help wants it (right-click >
// Help, F1, "What's this?" find what is under the cursor in it: help/Help.cpp)
bool Recording();
void SetHelpRecording(bool on);

// in points (the UI's units: pixels / g_uiScale)
void Add(const std::string& id, const std::string& label, float x, float y, float w, float h, bool enabled, const std::string& help = {});
// a part of the screen that has help but is no button (a panel, a read-out): "help:<help ids>"
void AddHelpZone(const std::string& help, float x, float y, float w, float h);
// in window pixels
void AddPixels(const std::string& id, const std::string& label, int x, int y, int w, int h, bool enabled, const std::string& help = {});
// the frame is drawn: its list becomes the one the agent sees (ImGuiImpl_Render)
void EndFrame();
const std::vector<Element>& Elements();
const Element* Find(const std::string& id);
// the element at a pixel, the topmost (last drawn) one; nullptr: none
const Element* At(int x, int y);

// The minimap's map part (points) and the playable area it shows, for "camera" moves
struct Minimap {
	bool valid = false;
	float x = 0, y = 0, w = 0, h = 0;
	float areaWidth = 0, areaDepth = 0;
};
void SetMinimap(const Minimap& m);
const Minimap& GetMinimap();

// The 3D world as the player's screen shows it, from the game interface (ClientInterface sets
// these while a game is on; empty outside one)
struct World {
	// an object's screen point (window pixels), false with the reason (unknown, off the screen,
	// behind the camera)
	std::function<bool(uint32_t id, int& x, int& y, std::string& why)> objectPoint;
	// how big an object looks: its bounding sphere's radius on the screen (pixels), 0 unknown
	std::function<int(uint32_t id)> objectScreenRadius;
	// where an object is on the map (x, z in metres)
	std::function<bool(uint32_t id, float& x, float& z)> objectPosition;
	// a point on the ground (x, z in metres) on the screen
	std::function<bool(float x, float z, int& sx, int& sy, std::string& why)> groundPoint;
	// the object under the cursor this frame (the hover pick a click uses), 0: none
	std::function<uint32_t()> hovered;
	// the player's own objects (a player knows where they are): id, type, the screen point if on it
	struct Seen { uint32_t id; std::string type; int x, y; bool onScreen; bool character; };
	std::function<std::vector<Seen>()> ownOnScreen;
	// the player this screen plays (0: none, it watches)
	std::function<uint32_t()> player;
	// Layer 3: what the player sees, as JSON (AgentServer's "observe"): no more than the screen
	// and the HUD show, the fog of war as the player has it
	// ({ "scenery": true }: trees and other objects on the screen too)
	std::function<nlohmann::json(const nlohmann::json& request)> observe;
	// Test probes (AgentServer's "probe"): what a person can't see (paths, orders, the game's hash,
	// every object regardless of fog); only where cheat keys work (single player in cheat mode) or
	// in a replay, else an error
	std::function<nlohmann::json(const nlohmann::json& request)> probe;
	// Harness controls (single player with cheats, test runs): "lockstep" (on), "advance" (steps:
	// the reply's "until"), "done" (the steps run so far), "spawn" (type, count, x, z: the
	// player's units in a grid there)
	std::function<nlohmann::json(const nlohmann::json& request)> harness;
	// the selection's ids
	std::function<std::vector<uint32_t>()> selection;
	// Live map authoring (AgentServer's "author.*" ops, map-authoring.md section 3 and step 17.8):
	// heights, paint, water, place, remove, move, check, save, undo, redo, view; where cheats
	// work (the map editor, single player with cheat mode on, test runs), else an error
	std::function<nlohmann::json(const nlohmann::json& request)> author;
};
void SetWorld(const World* world);
const World* GetWorld();

}
