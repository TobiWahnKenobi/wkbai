// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include <chrono>
#include "../help/Help.h"
#include "../SoundPlayer.h"
#include "../Order.h"
#include "../MovementController.h"
#include "../AgentUi.h"
#include "ClientInterface.h"
#include "../AgentInput.h"
#include "../AgentServer.h"
#include "ChronicleNarrator.h"
#include "GeneralNames.h"
#include "../gfx/GpuProfiler.h"
#include "../gfx/TerrainRenderer.h"
#include "../gfx/FarTrees.h"
#include "../gfx/DefaultTerrainRenderer.h"
#include "../client.h"
#include "../gfx/renderer.h"
#include "ClientDebugger.h"
#include "../imguiimpl.h"
#include "../window.h"
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>
#include "../tags.h"
#include "../gameset/gameset.h"
#include "../gfx/SceneRenderer.h"
#include "../gfx/DefaultSceneRenderer.h"
#include "../imgui/imgui.h"
#include <ctime>
#include <map>
#include <optional>
#include <random>
#include "../terrain.h"
#include <SDL3/SDL_timer.h>
#include "../gameset/ScriptContext.h"
#include <stdexcept>
#include "../ParticleContainer.h"
#include "../ParticleSystem.h"
#include "../gfx/DefaultParticleRenderer.h"
#include "../gfx/FireEffects.h"
#include "../gfx/ChimneySmoke.h"
#include "../gfx/BloodDrip.h"
#include "EnvironmentView.h"
#include "AmbientAudio.h"
#include "../Climate.h"
#include "../TreeModels.h"
#include "../settings.h"
#include <nlohmann/json.hpp>
#include "../gfx/renderer_diligent.h"
#include "../gfx/DiligentEnhancedSceneRenderer.h"
#include "../gfx/DiligentEnhancedTerrainRenderer.h"
#include "../gfx/DiligentSkyRenderer.h"
#include "../gfx/RenderSettings.h"
#include "../StampdownPlan.h"
#include "../gfx/BitmapFont.h"
#include "../LocalizationLua.h"
#include "../gfx/LineBreak.h"
#include "../HostText.h"
#include "../gfx/TerrainSpriteContainer.h"
#include "../gfx/TerrainSpriteRenderer.h"
#include "../gfx/bitmap.h"
#include "../mesh.h"
#include "../file.h"
#include "TimelineExport.h"

#define SOL_NO_CHECK_NUMBER_PRECISION 1
#include <sol/sol.hpp>
#include "FrontEnd.h"
#include "KeyBindings.h"
#include "LuaScripts.h"
#include "../gameset/finder.h"
#include "../gameset/Footprint.h"
#include "../server.h"
#include "../gameset/OrderBlueprint.h"
#include <tracy/Tracy.hpp>
#include <tracy/TracyC.h>
#include "../util/FrameStats.h"
#include "PlayerBenchmark.h"
#include "../util/LoadingProgress.h"
#include "../Wind.h"
#include "../Tide.h"
#include "../imgui/imgui_internal.h"

static std::string PauseClock(uint32_t ms); // m:ss (below)

// The HUD's own text and marks (the wind gauge, the FPS line, the lockstep wait, a refused
// placement): a window under all the others that takes no input. They were on ImGui's foreground
// list, which would now lie over the in-game menu (FrontEnd draws it in a window of its own,
// under the help window, play test 13).
static ImDrawList* HudLayer()
{
	static int frame = -1;
	static ImDrawList* dl = nullptr;
	if (frame != ImGui::GetFrameCount() || !dl) {
		frame = ImGui::GetFrameCount();
		const ImGuiViewport* vp = ImGui::GetMainViewport();
		ImGui::SetNextWindowPos(vp->Pos);
		ImGui::SetNextWindowSize(vp->Size);
		ImGui::Begin("##hudlayer", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoBackground
			| ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoBringToFrontOnFocus);
		ImGui::BringWindowToDisplayBack(ImGui::GetCurrentWindow());
		dl = ImGui::GetWindowDrawList();
		ImGui::End();
	}
	return dl;
}

// The wind's look on the models (Wind.h):
// the banners and flags (a model whose file's path names a flag, banner or pennant): with the
// lobby's wind their animation runs on the wind's flag clock (slower in a calm, up to 2.2 times
// in a gale), each a little apart (offset: its id's); without it as before
static bool IsBannerModel(Model* m)
{
	static std::unordered_map<Model*, bool> known;
	auto [it, isNew] = known.try_emplace(m, false);
	if (isNew && m) {
		std::string n;
		if (auto* am = dynamic_cast<AnimatedModel*>(m))
			n = am->fileName;
		else if (StaticModel* sm = m->getStaticModel())
			n = sm->fileName;
		for (char& c : n)
			c = (char)std::tolower((unsigned char)c);
		it->second = n.find("flag") != std::string::npos || n.find("banner") != std::string::npos || n.find("pennant") != std::string::npos;
	}
	return it->second;
}

static uint32_t WindAnimTime(Model* m, uint32_t ms, uint32_t offset, float speed)
{
	if (!g_wind.on || !m || !IsBannerModel(m))
		return ms;
	return (uint32_t)(g_wind.flagClock * 1000.0 * std::max(speed, 0.05f)) + offset * 7919u % 4000u;
}

// a model the forest can draw (gfx/Forest.h): none of its attachment points does anything drawn
// (drawAttachmentPoints: particles "PS_..." or an attached model; the trees' work positions do nothing)
static bool ForestModelOk(Model* m)
{
	static std::unordered_map<Model*, bool> known;
	auto [it, isNew] = known.try_emplace(m, true);
	if (isNew)
		for (size_t i = 0; i < m->getNumAPs(); i++) {
			const AttachmentPoint& ap = m->getAPInfo(i);
			if (!ap.path.empty() || (ap.tag.size() >= 3 && (ap.tag[0] == 'P' || ap.tag[0] == 'p') && (ap.tag[1] == 'S' || ap.tag[1] == 's') && ap.tag[2] == '_'))
				it->second = false;
		}
	return it->second;
}

// What casts a shadow though its game set entry declares none (the user's play test 15, item 20,
// and the list after it). The original's static shadow was only a soft dark square under a
// building; wkbai draws the shapes from the sun, so every standing thing gets one:
// - the ruins: the "Ruined <building>" props (Mechanics\Derelict Buildings.cpp, a building's
//   "Destroyed Version" and the maps' ruins) and "Henge Destroyed";
// - the rocks, deposits, wrecks, fallen trees, henge stones, stumps and the like;
// - the Observatory and the Stone Shop (HAS_STATIC_SHADOW 0) and the Rural Tavern (no line).
// Not the foundations, farms and other flat things, nor the effects.
static bool CastsShadowAnyway(const GameObjBlueprint* bp)
{
	static std::unordered_map<const GameObjBlueprint*, bool> known;
	auto [it, isNew] = known.try_emplace(bp, false);
	if (isNew && bp && bp->bpClass != Tags::GAMEOBJCLASS_CHARACTER) {
		const std::string& n = bp->name;
		auto starts = [&](const char* p) { return n.rfind(p, 0) == 0; };
		auto ends = [&](const char* s) { const size_t l = strlen(s); return n.size() >= l && n.compare(n.size() - l, l, s) == 0; };
		static const char* const exact[] = { "Observatory", "Shop Stone", "Rural Tavern", "Michael Statue Plinth", "Training Dummy",
			"Broken Supply Wagon", "Tree Stump", "Stone1", "Stone2", "Stone3", "Portal", "Stargate", "Giant Abaddon", "Giant Michael" };
		bool on = starts("Ruined ") || ends(" Destroyed") || starts("Rock Outcrop") || starts("Gold Deposit") || starts("Shipwreck")
			|| starts("Dark Portal") || (starts("Henge ") && n.find("Foundation") == std::string::npos)
			|| (starts("Fallen ") && bp->bpClass == Tags::GAMEOBJCLASS_CONTAINER);
		for (const char* e : exact)
			on |= n == e;
		it->second = on;
	}
	return it->second;
}

// The units whose game set entry declares no HAS_DYNAMIC_SHADOW though they stand and walk about:
// the chickens and sheep, the cart without its rider, the Peasant Farmer and the campaign's Squire
// and his son. They take the units' shadow (the shape from the sun's map, or the round blob).
static bool HasUnitShadow(const GameObjBlueprint* bp)
{
	if (bp->hasDynamicShadow)
		return true;
	static std::unordered_map<const GameObjBlueprint*, bool> known;
	auto [it, isNew] = known.try_emplace(bp, false);
	if (isNew && bp->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
		static const char* const names[] = { "Chicken", "Sheep", "Cart sans Rider", "Peasant Farmer", "Squire", "Squire's Son" };
		for (const char* e : names)
			it->second |= bp->name == e;
	}
	return it->second;
}

// the trees and bushes that bend in it (SEFLAG_WIND): by their blueprint's name, as the seasons'
static bool IsWindTree(const GameObjBlueprint* bp)
{
	static std::unordered_map<const GameObjBlueprint*, bool> known;
	auto [it, isNew] = known.try_emplace(bp, false);
	if (isNew && bp) {
		const std::string& name = bp->name;
		it->second = (name.find("Tree") != std::string::npos && name.find("Bird") == std::string::npos && name.find("Stump") == std::string::npos)
			|| name.find("Bush") != std::string::npos || name.find("Deciduous") != std::string::npos || name.find("Willow") != std::string::npos
			|| name.find("Pine") != std::string::npos || name.find("Fir ") != std::string::npos || name.find("Cedar") != std::string::npos;
	}
	return it->second;
}

// The players' colours by index, taken from the HUD's Interface/InGame/Top Panel/Player<n>.tga
static const ImU32 playerColors[9] = {
	IM_COL32(200, 200, 200, 255), IM_COL32(114, 97, 187, 255), IM_COL32(212, 198, 74, 255),
	IM_COL32(226, 50, 55, 255), IM_COL32(93, 155, 57, 255), IM_COL32(212, 91, 173, 255),
	IM_COL32(204, 99, 55, 255), IM_COL32(103, 160, 182, 255), IM_COL32(180, 74, 32, 255),
};

namespace {
	Vector3 getRay(const Camera &cam) {
		//float ay = (1 - g_mouseX * 2.0f / g_windowWidth) * 0.45 * g_windowWidth / g_windowHeight;
		//float ax = (1 - g_mouseY * 2.0f / g_windowHeight) * 0.45;
		//Vector3 direction = Vector3(
		//	-sin(cam.orientation.y + ay)*cos(cam.orientation.x + ax),
		//	sin(cam.orientation.x + ax),
		//	cos(cam.orientation.y + ay)*cos(cam.orientation.x + ax)
		//);
		//return direction;
		const float zNear = 0.1f;
		Vector3 xvec = cam.direction.normal().cross(Vector3(0, 1, 0)).normal();
		Vector3 yvec = cam.direction.normal().cross(xvec).normal();
		//Vector3 nearori = cam.position + cam.direction.normal() * zNear;
		float ys = tan(cam.fovY * 0.5f) * zNear; // half the vertical field of view
		yvec *= ys;
		xvec *= ys * g_windowWidth / g_windowHeight;
		yvec *= (1 - g_mouseY * 2.0f / g_windowHeight);
		xvec *= (1 - g_mouseX * 2.0f / g_windowWidth);
		//Vector3 posonnear = nearori + xvec - yvec;
		//return posonnear - cam.position;
		return cam.direction.normal() * zNear + xvec - yvec;
	}

	int InMap(const Vector3 &v, const Terrain &map)
	{
		//printf("%f < %f < %f\n", (float)(-(int)map.edge * 5), v.x, (float)((map.width - map.edge) * 5));
		if ((v.x >= -(map.edge * 5.0f)) && (v.x < ((map.width - map.edge) * 5.0f)))
			if ((v.z >= -(map.edge * 5.0f)) && (v.z < ((map.height - map.edge) * 5.0f)))
				return 1;
		return 0;
	}
	
	// onWater: the ray stops on the water's surface (a click on water aims where it is seen, for
	// boats and on ice; the play test of 2026-11-13); else on the ground under it (the editor's)
	Vector3 CalcStampdownPos(const Vector3 &raystart, const Vector3 &raydir, const Terrain &terrain, bool onWater = true)
	{
		float lv = 4;

		Vector3 ptt = raystart, vta = raydir.normal() * lv;

		float h;
		const float farzvalue = 250.0f;
		int nlp = static_cast<int>(farzvalue * 1.5f / lv);
		// (on the water's surface or the ice: a click on it had aimed at the bed under it)
		int m = (ptt.y < terrain.getHeightEx(ptt.x, ptt.z, onWater)) ? 0 : 1;

		for (int i = 0; i < nlp; i++) {
			ptt += vta;
			if (!InMap(ptt, terrain)) continue;
			h = terrain.getHeightEx(ptt.x, ptt.z, onWater);

			if (ptt.y == h)
				break;

			if (m ^ ((ptt.y > h) ? 1 : 0)) {
				vta *= -0.5f; m = 1 - m;
			}
		}

		if (InMap(ptt, terrain)) {
			Vector3 mapstdownpos = ptt; mapstdownpos.y = h; //mapstdownvalid = 1;
			return mapstdownpos;
		}
		else
			return Vector3(0, 0, 0);
		//if (mapstdownvalid && InLevel(mapstdownpos)) {
		//	stdownpos = mapstdownpos; stdownvalid = 1;
		//}
		//else	stdownvalid = 0;
	}

	std::optional<Vector3> RayIntersectsSphere(const Vector3 &raystart, const Vector3 &raydir, const Vector3 &center, float radius)
	{
		const Vector3 rdnorm = raydir.normal();
		const Vector3 smc = raystart - center;
		const float ddt = rdnorm.dot(smc);
		
		const float delta = ddt * ddt - (smc.sqlen3() - radius * radius);
		if (delta < 0.0f)
			return std::nullopt;

		const float k1 = -ddt + std::sqrt(delta);
		const float k2 = -ddt - std::sqrt(delta);
		if (k1 < 0.0f && k2 < 0.0f)
			return std::nullopt;
		if (k1 >= 0.0f && k2 >= 0.0f)
			return raystart + raydir * std::min(k1, k2);
		return raystart + raydir * std::max(k1, k2);
	}

	std::optional<Vector3> getRayTriangleIntersection(const Vector3& rayStart, const Vector3& _rayDir, const Vector3& p1, const Vector3& p2, const Vector3& p3) {
		Vector3 rayDir = _rayDir.normal();
		Vector3 v2 = p2 - p1, v3 = p3 - p1;
		Vector3 trinorm = v2.cross(v3).normal(); // order?
		if (trinorm == Vector3(0, 0, 0))
			return std::nullopt;
		float rayDir_dot_trinorm = rayDir.dot(trinorm);
		if (rayDir_dot_trinorm < 0.0f)
			return std::nullopt;
		float p = p1.dot(trinorm);
		float alpha = (p - rayStart.dot(trinorm)) / rayDir_dot_trinorm;
		if (alpha < 0.0f)
			return std::nullopt;
		Vector3 intersectingPoint = rayStart + rayDir * alpha;

		Vector3 c = intersectingPoint - p1;
		float d = v2.sqlen3() * v3.sqlen3() - v2.dot(v3) * v2.dot(v3);
		//assert(d != 0.0f);
		float a = (c.dot(v2) * v3.sqlen3() - c.dot(v3) * v2.dot(v3)) / d;
		float b = (c.dot(v3) * v2.sqlen3() - c.dot(v2) * v3.dot(v2)) / d;
		if (a >= 0.0f && b >= 0.0f && (a + b) <= 1.0f)
			return intersectingPoint;
		else
			return std::nullopt;
	}
}

ClientInterface::~ClientInterface()
{
	FireFx::Reset(); // (the next game's objects have the same ids)
	// the terrain renderer goes with the game (it had stayed, every restart's GPU textures and
	// buffers with it); its tile textures are kept for a restart of the same map (KeepTileTextures)
	delete terrainRenderer;
	terrainRenderer = nullptr;
	SetKeyCheatGate(nullptr);
	Help::SetGame(nullptr, nullptr);
	if (AgentUi::GetWorld() == &agentWorld)
		AgentUi::SetWorld(nullptr);
}

// Agent control's eyes in the game (AgentUi::World): where objects and ground points are on the
// screen, what the hover pick has under the cursor, the player's own objects in view
void ClientInterface::setUpAgentWorld()
{
	if (AgentUi::GetWorld() == &agentWorld)
		return;
	auto project = [this](const Vector3& p, int& sx, int& sy, std::string& why) {
		const Camera& cam = client->camera;
		if ((p - cam.position).dot(cam.direction) <= 0.1f) { why = "behind the camera"; return false; }
		const Vector3 ndc = p.transformScreenCoords(cam.sceneMatrix);
		sx = (int)((ndc.x + 1.0f) * g_windowWidth / 2.0f);
		sy = (int)((-ndc.y + 1.0f) * g_windowHeight / 2.0f);
		if (sx < 0 || sy < 0 || sx >= g_windowWidth || sy >= g_windowHeight) { why = "off the screen"; return false; }
		return true;
	};
	auto centreOf = [](ClientGameObject* obj) {
		Vector3 c = obj->position;
		if (obj->sceneEntity.model)
			c = obj->position + obj->sceneEntity.model->getSphereCenter() * obj->scale;
		return c;
	};
	agentWorld.objectPoint = [this, project, centreOf](uint32_t id, int& x, int& y, std::string& why) {
		ClientGameObject* obj = client->findObject(id) ? client->findObject(id)->dyncast<ClientGameObject>() : nullptr;
		if (!obj) { why = "no such object"; return false; }
		return project(centreOf(obj), x, y, why);
	};
	agentWorld.objectScreenRadius = [this, project, centreOf](uint32_t id) -> int {
		ClientGameObject* obj = client->findObject(id) ? client->findObject(id)->dyncast<ClientGameObject>() : nullptr;
		if (!obj || !obj->sceneEntity.model)
			return 0;
		const Vector3 c = centreOf(obj);
		const float r = obj->sceneEntity.model->getSphereRadius() * obj->scale.x;
		const Vector3 side = client->camera.direction.cross(Vector3(0, 1, 0)).normal();
		int x0, y0, x1, y1;
		std::string why;
		if (!project(c, x0, y0, why) || !project(c + side * r, x1, y1, why))
			return 0;
		return (int)std::hypot((float)(x1 - x0), (float)(y1 - y0));
	};
	agentWorld.objectPosition = [this](uint32_t id, float& x, float& z) {
		ClientGameObject* obj = client->findObject(id) ? client->findObject(id)->dyncast<ClientGameObject>() : nullptr;
		if (!obj) return false;
		x = obj->position.x; z = obj->position.z;
		return true;
	};
	agentWorld.groundPoint = [this, project](float x, float z, int& sx, int& sy, std::string& why) {
		if (!client->terrain) { why = "no map"; return false; }
		return project(Vector3(x, client->terrain->getHeight(x, z), z), sx, sy, why);
	};
	agentWorld.hovered = [this]() -> uint32_t { ClientGameObject* o = nextSelectedObject; return o ? o->id : 0; };
	agentWorld.selection = [this]() {
		std::vector<uint32_t> ids;
		for (const CliGORef& ref : selection)
			if (ClientGameObject* o = ref)
				ids.push_back(o->id);
		return ids;
	};
	agentWorld.player = [this]() -> uint32_t { ClientGameObject* p = client->clientPlayer; return p ? p->id : 0; };
	agentWorld.ownOnScreen = [this, project, centreOf]() {
		std::vector<AgentUi::World::Seen> list;
		ClientGameObject* own = client->clientPlayer;
		if (!own)
			return list;
		auto walk = [&](ClientGameObject* obj, auto& self) -> void {
			for (const auto& [type, children] : obj->children)
				for (CommonGameObject* c : children) {
					ClientGameObject* o = c->dyncast<ClientGameObject>();
					int x = -1, y = -1;
					std::string why;
					const bool seen = o->sceneEntity.model && project(centreOf(o), x, y, why);
					if (o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER || o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING)
						list.push_back({ o->id, o->blueprint->name, x, y, seen, o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER });
					self(o, self);
				}
		};
		walk(own, walk);
		return list;
	};
	// what the player sees: the HUD's numbers, the selection, every object the screen or the
	// minimap could show under this player's fog of war (enemy buildings as last seen)
	agentWorld.observe = [this, project, centreOf](const nlohmann::json& req) {
		const bool scenery = req.value("scenery", false);
		nlohmann::json j;
		const GameSet* gs = client->gameSet.get();
		auto item = [gs](ClientGameObject* o, const char* name) -> float {
			const int id = gs ? gs->items.names.getIndex(name) : -1;
			return (o && id >= 0) ? o->getItem(id) : 0.0f;
		};
		auto health = [&](ClientGameObject* o) -> nlohmann::json {
			const bool building = o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING;
			const float hp = item(o, building ? "Structural Integrity" : "Hit Points");
			const float cap = item(o, building ? "Structural Integrity Capacity" : "Hit Point Capacity");
			return cap > 0 ? nlohmann::json{ hp, cap } : nlohmann::json();
		};
		const char* kinds[] = { "other", "character", "building" };
		auto kindOf = [&](ClientGameObject* o) {
			return o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER ? kinds[1] : o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING ? kinds[2] : kinds[0];
		};
		j["time"] = client->timeManager.currentTime;
		j["speed"] = client->timeManager.timeSpeed;
		j["paused"] = client->timeManager.paused;
		j["window"] = { g_windowWidth, g_windowHeight };
		j["camera"] = { client->camera.position.x, client->camera.position.y, client->camera.position.z };
		if (client->terrain) {
			const auto [areaW, areaD] = client->terrain->getPlayableArea();
			j["map"] = { areaW, areaD }; // the playable area in metres (as the minimap shows it)
		}
		ClientGameObject* player = client->clientPlayer;
		j["player"] = player ? player->id : 0;
		if (player) {
			nlohmann::json res;
			for (const char* r : { "Food", "Wood", "Gold", "Stone" })
				res[r] = item(player, r);
			j["resources"] = res;
			j["population"] = { item(player, "Population Count"), item(player, "Total Population Count") };
		}
		nlohmann::json sel = nlohmann::json::array();
		for (const CliGORef& ref : selection)
			if (ClientGameObject* o = ref)
				sel.push_back({ { "id", o->id }, { "type", o->blueprint->name }, { "kind", kindOf(o) }, { "health", health(o) },
					{ "position", { o->position.x, o->position.z } } });
		j["selection"] = sel;
		ClientGameObject* hov = nextSelectedObject;
		j["hovered"] = hov ? hov->id : 0;
		// a building being placed: what, its turn (quarters), and the refusal box's text if shown
		if (stampdownBlueprint)
			j["placing"] = { { "type", stampdownBlueprint->name }, { "turn", stampdownQuarter }, { "refusal", stampdownRefusal } };
		j["cursor"] = WndCursorPath(shownCursor);
		// the objects: characters and buildings (trees and other scenery left out), as the fog shows them
		const bool fogOn = fogOfWarOn();
		nlohmann::json objs = nlohmann::json::array();
		auto add = [&](ClientGameObject* o, bool remembered) {
			nlohmann::json e = { { "id", o->id }, { "type", o->blueprint->name }, { "kind", kindOf(o) },
				{ "position", { o->position.x, o->position.z } } };
			CommonGameObject* owner = o->getPlayer();
			e["player"] = owner ? owner->id : 0;
			e["own"] = owner && player && owner == (CommonGameObject*)player;
			if (remembered)
				e["remembered"] = true; // as last seen
			else
				e["health"] = health(o);
			int x, y;
			std::string why;
			if (o->sceneEntity.model && project(centreOf(o), x, y, why))
				e["screen"] = { x, y };
			objs.push_back(e);
		};
		auto walk = [&](ClientGameObject* obj, auto& self) -> void {
			for (const auto& [type, children] : obj->children)
				for (CommonGameObject* c : children) {
					ClientGameObject* o = c->dyncast<ClientGameObject>();
					self(o, self);
					const int cls = o->blueprint->bpClass;
					if (o->flags & ClientGameObject::fTerminated)
						continue;
					if (cls != Tags::GAMEOBJCLASS_CHARACTER && cls != Tags::GAMEOBJCLASS_BUILDING) {
						// scenery (trees, resources) only on the screen and where the player sees
						int sx, sy;
						std::string why;
						if (scenery && o->sceneEntity.model && o->blueprint->bpClass != Tags::GAMEOBJCLASS_MISSILE
							&& (!fogOn || fogOfWar.isSeen(o->position)) && project(centreOf(o), sx, sy, why))
							add(o, false);
						continue;
					}
					// the same rules as the drawing and the minimap (drawObject, drawMinimap)
					if (fogOn && cls == Tags::GAMEOBJCLASS_CHARACTER && !fogOfWar.isSeen(o->position) && !fogOfWar.isFriendly(client, o))
						continue;
					if (fogOn && cls == Tags::GAMEOBJCLASS_BUILDING && !fogOfWar.isBuildingSeen(o->position) && fogOfWar.isRemembered(client, o))
						continue;
					add(o, false);
				}
		};
		if (client->getLevel())
			walk(client->getLevel(), walk);
		if (fogOn)
			for (const auto& [id, copy] : fogOfWar.remembered)
				if (copy && !fogOfWar.isBuildingSeen(copy->position))
					add(copy.get(), true);
		j["objects"] = objs;
		j["fogOfWar"] = fogOn;
		j["fogReady"] = !fogOfWar.tiles.empty(); // (before its first update everything counts as seen, as drawn)
		// the chat and the game's messages, the last 10
		nlohmann::json chat = nlohmann::json::array();
		const auto& msgs = client->chatMessages;
		for (size_t i = msgs.size() > 10 ? msgs.size() - 10 : 0; i < msgs.size(); i++)
			chat.push_back(msgs[i]);
		j["chat"] = chat;
		return j;
	};
	// the harness: lockstep and made units, where cheats are allowed
	agentWorld.harness = [this](const nlohmann::json& req) -> nlohmann::json {
		if (!cheatKeysAllowed() || !withServer)
			return { { "ok", false }, { "error", "harness controls work in single player with cheat mode on (or test runs)" } };
		nlohmann::json out = { { "ok", true } };
		const std::string what = req.value("what", std::string());
		withServer([&](Server& server) {
			if (what == "lockstep") {
				server.lockstep = req.value("on", true);
				server.lockstepSteps = 0;
				out["lockstep"] = server.lockstep;
				out["done"] = server.lockstepDone;
			}
			else if (what == "advance") {
				if (!server.lockstep) { out = { { "ok", false }, { "error", "harness.lockstep first" } }; return; }
				const uint32_t steps = (uint32_t)std::clamp(req.value("steps", 1), 1, 100000);
				server.lockstepSteps += steps;
				out["until"] = server.lockstepDone + server.lockstepSteps;
				out["stepMs"] = server.timeManager.stepMs;
			}
			else if (what == "done")
				out["done"] = server.lockstepDone;
			else if (what == "spawn") {
				const GameObjBlueprint* bp = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, req.value("type", std::string("Peasant")));
				ClientGameObject* me = client->clientPlayer;
				ServerGameObject* player = me && server.findObject(me->id) ? server.findObject(me->id)->dyncast<ServerGameObject>() : nullptr;
				if (!bp || !player) { out = { { "ok", false }, { "error", bp ? "no player" : "no such character type" } }; return; }
				const int count = std::clamp(req.value("count", 1), 1, 2000);
				const float x = req.value("x", 0.0f), z = req.value("z", 0.0f), spacing = req.value("spacing", 2.5f);
				const int side = (int)std::ceil(std::sqrt((float)count));
				nlohmann::json ids = nlohmann::json::array();
				for (int i = 0; i < count; i++) {
					const Vector3 at(x + (i % side - side / 2) * spacing, 0, z + (i / side - side / 2) * spacing);
					if (ServerGameObject* u = server.spawnObject(bp, player, at, Vector3(0, 0, 0)))
						ids.push_back(u->id);
				}
				out["spawned"] = ids;
			}
			else
				out = { { "ok", false }, { "error", "harness: lockstep, advance or spawn" } };
		});
		return out;
	};
	// the test probes: the server's own state, where cheats are allowed (or in a replay)
	agentWorld.probe = [this](const nlohmann::json& req) -> nlohmann::json {
		if (!(cheatKeysAllowed() || replayMode) || !withServer)
			return { { "ok", false }, { "error", "probes work in single player with cheat mode on, or in a replay" } };
		nlohmann::json out = { { "ok", true }, { "probe", true } };
		const std::string what = req.value("what", std::string("hash"));
		withServer([&](Server& server) {
			const GameSet* gs = server.gameSet.get();
			if (!gs || !server.getLevel()) { out = { { "ok", false }, { "error", "no game" } }; return; }
			if (what == "hash") {
				// the game's state (Test_Determinism's hash: ids, positions, orientations, items)
				uint64_t hash = 1469598103934665603ull;
				auto mix = [&](const void* data, size_t n) {
					for (size_t i = 0; i < n; i++) { hash ^= ((const uint8_t*)data)[i]; hash *= 1099511628211ull; }
				};
				size_t objects = 0;
				auto walk = [&](CommonGameObject* obj, auto& self) -> void {
					objects++;
					mix(&obj->id, sizeof(obj->id));
					mix(&obj->position, sizeof(obj->position));
					mix(&obj->orientation, sizeof(obj->orientation));
					for (const auto& [item, value] : obj->items) { mix(&item, sizeof(item)); mix(&value, sizeof(value)); }
					for (const auto& [type, children] : obj->children)
						for (CommonGameObject* child : children)
							self(child, self);
				};
				walk(server.getLevel(), walk);
				char hex[17];
				snprintf(hex, sizeof(hex), "%016llx", (unsigned long long)hash);
				out["hash"] = hex;
				out["objects"] = objects;
				out["time"] = server.timeManager.currentTime;
			}
			else if (what == "unit") {
				ServerGameObject* obj = server.findObject(req.value("object", 0u)) ? server.findObject(req.value("object", 0u))->dyncast<ServerGameObject>() : nullptr;
				if (!obj) { out = { { "ok", false }, { "error", "no such object" } }; return; }
				out["type"] = obj->blueprint->name;
				out["position"] = { obj->position.x, obj->position.y, obj->position.z };
				out["orientation"] = obj->orientation.y; // (radians about the vertical)
				// its items by name ("items": a village's food and wood stock, a unit's hit points)
				if (req.value("items", false)) {
					nlohmann::json items = nlohmann::json::object();
					for (const auto& [item, value] : obj->items)
						if (item >= 0 && (size_t)item < gs->items.names.size())
							items[gs->items.names.getString(item)] = value;
					out["items"] = items;
				}
				nlohmann::json orders = nlohmann::json::array();
				for (Order& o : obj->orderConfig.orders) {
					nlohmann::json tasks = nlohmann::json::array();
					for (size_t t = 0; t < o.tasks.size(); t++)
						tasks.push_back({ { "task", gs->tasks.getString(o.tasks[t]->blueprint) }, { "state", o.tasks[t]->state }, { "current", (int)t == o.currentTask } });
					orders.push_back({ { "order", gs->orders.getString(o.blueprint) }, { "state", o.state }, { "tasks", tasks } });
				}
				out["orders"] = orders;
				const MovementController& mc = obj->movementController;
				nlohmann::json path = nlohmann::json::array();
				// m_pathNodes: the destination first, the next point last
				for (auto it = mc.m_pathNodes.rbegin(); it != mc.m_pathNodes.rend(); ++it)
					path.push_back({ it->x, it->z });
				out["movement"] = { { "moving", mc.isMoving() }, { "searching", mc.isPending() }, { "searchFailed", mc.m_searchFailed },
					{ "destination", { mc.getDestination().x, mc.getDestination().z } }, { "path", path } };
			}
			else if (what == "objects") {
				// every character and building, whatever the fog
				nlohmann::json list = nlohmann::json::array();
				auto walk = [&](CommonGameObject* obj, auto& self) -> void {
					for (const auto& [type, children] : obj->children)
						for (CommonGameObject* c : children) {
							if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER || c->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
								CommonGameObject* owner = c->getPlayer();
								list.push_back({ { "id", c->id }, { "type", c->blueprint->name }, { "player", owner ? owner->id : 0 },
									{ "position", { c->position.x, c->position.z } } });
							}
							self(c, self);
						}
				};
				walk(server.getLevel(), walk);
				out["objects"] = list;
			}
			else
				out = { { "ok", false }, { "error", "probe what: hash, unit or objects" } };
		});
		return out;
	};
	// live map authoring (interface/MapEditorAuthor.cpp)
	agentWorld.author = [this](const nlohmann::json& req) -> nlohmann::json {
		if (!cheatKeysAllowed() || !withServer)
			return { { "ok", false }, { "error", "author ops work in the map editor, in single player with cheat mode on, or in test runs" } };
		return authorOp(req);
	};
	AgentUi::SetWorld(&agentWorld);
}

bool ClientInterface::cheatKeysAllowed() const
{
	if (!withServer || !singlePlayer || replayMode || !Server::instance)
		return false;
	return Server::instance->cheatMode || editorAllowed || BenchmarkEnabled();
}

bool ClientInterface::drawMinimap(int x, int y, int w, int h)
{
	const Terrain* terrain = client->terrain;
	if (!terrain || w <= 0 || h <= 0)
		return false;

	if (minimapTerrain != terrain) {
		if (minimapTexture)
			gfx->FreeTexture(minimapTexture);
		minimapTexture = nullptr;
		if (!terrain->minimapRGBA.empty()) {
			Bitmap bmp;
			bmp.width = terrain->minimapWidth;
			bmp.height = terrain->minimapHeight;
			bmp.format = BMFORMAT_R8G8B8A8;
			bmp.pixels.resize(terrain->minimapRGBA.size());
			memcpy(bmp.pixels.data(), terrain->minimapRGBA.data(), terrain->minimapRGBA.size());
			minimapTexture = gfx->CreateTexture(bmp, 1);
		}
		minimapTerrain = terrain;
	}

	ImDrawList* drawList = ImGui::GetBackgroundDrawList();
	const ImVec2 p0((float)x, (float)y), p1((float)(x + w), (float)(y + h));
	// Image row 0 is the north edge (largest z) of the playable area
	const auto [areaWidth, areaDepth] = terrain->getPlayableArea();
	if (minimapTexture)
		drawList->AddImage(minimapTexture, p0, p1);
	else
		drawList->AddRectFilled(p0, p1, IM_COL32(0, 0, 0, 255));

	// A non-square map is letterboxed in the square image, centred with dark bars (e.g.
	// Sutherlands Siege, 150x250 tiles), and the original shows it that way: the map part is
	// this rectangle of the widget.
	float mapX = (float)x, mapY = (float)y, mapW = (float)w, mapH = (float)h;
	if (areaWidth < areaDepth) {
		mapW = w * areaWidth / areaDepth;
		mapX = x + (w - mapW) * 0.5f;
	}
	else if (areaDepth < areaWidth) {
		mapH = h * areaDepth / areaWidth;
		mapY = y + (h - mapH) * 0.5f;
	}
	// agent control: the map part, for moving the camera by a click on it
	AgentUi::AddPixels("minimap", "Minimap", (int)(mapX * g_uiScale), (int)(mapY * g_uiScale), (int)(mapW * g_uiScale), (int)(mapH * g_uiScale), true);
	AgentUi::SetMinimap({ true, mapX, mapY, mapW, mapH, areaWidth, areaDepth });
	auto toMinimap = [&](float px, float pz) {
		return ImVec2(mapX + std::clamp(px / areaWidth, 0.0f, 1.0f) * mapW, mapY + std::clamp(1.0f - pz / areaDepth, 0.0f, 1.0f) * mapH);
	};

	// wkbai's weather: the snow and the ice
	DrawMinimapWeather(gfx, client, drawList, mapX, mapY, mapX + mapW, mapY + mapH);
	// the fog of war, darker where the player's units don't see (as on the original's minimap)
	const bool fogOn = fogOfWarOn() && !fogOfWar.tiles.empty();
	if (fogOn && fogOfWar.version != minimapFogVersion) {
		Bitmap bmp;
		bmp.width = (int)fogOfWar.width;
		bmp.height = (int)fogOfWar.height;
		bmp.format = BMFORMAT_R8G8B8A8;
		bmp.pixels.resize((size_t)bmp.width * bmp.height * 4);
		const float dark = 1.0f - g_renderSettings.fogOfWarBrightness;
		for (int z = 0; z < bmp.height; z++)
			for (int x = 0; x < bmp.width; x++) {
				// image row 0 is the north edge (largest z)
				uint8_t* px = &bmp.pixels[((size_t)(bmp.height - 1 - z) * bmp.width + x) * 4];
				px[0] = px[1] = px[2] = 0;
				px[3] = (uint8_t)((255 - fogOfWar.tiles[z * fogOfWar.width + x]) * dark);
			}
		if (minimapFogTexture && (minimapFogWidth != fogOfWar.width || minimapFogHeight != fogOfWar.height)) {
			gfx->FreeTexture(minimapFogTexture);
			minimapFogTexture = nullptr;
		}
		if (minimapFogTexture)
			gfx->UpdateTexture(minimapFogTexture, bmp);
		else
			minimapFogTexture = gfx->CreateTexture(bmp, 1);
		minimapFogWidth = fogOfWar.width;
		minimapFogHeight = fogOfWar.height;
		minimapFogVersion = fogOfWar.version;
	}
	if (fogOn && minimapFogTexture)
		drawList->AddImage(minimapFogTexture, ImVec2(mapX, mapY), ImVec2(mapX + mapW, mapY + mapH));

	// Objects whose blueprint has DISPLAY_ON_MINIMAP, in their player's colour
	// the trees under snow (wkbai's seasons): white as the snow lies, a little greyer than the
	// snow on the land so they still show on it (the user's play test of 3 Player Fallen City,
	// item 20: "the minimap shows all trees as green instead of white")
	const int treeSnow = MinimapTreeSnow();
	const ImU32 treeDotColor = [&] {
		auto mix = [&](int a, int b) { return (a * (16 - treeSnow) + b * treeSnow) / 16; };
		return IM_COL32(mix(28, 214), mix(72, 222), mix(24, 232), 255);
	}();
	// The trees' dots, one per minimap pixel: a map with 30,000 trees had 30,000 dots (120,000
	// vertices) a frame, most of them on top of each other in a dense forest. A tree dot whose
	// centre falls on a pixel that already has one is left out (the same colour and size, less than
	// a pixel apart)
	static std::vector<uint8_t> treePixels;
	const int cellsW = std::max(1, (int)std::ceil(mapW)), cellsH = std::max(1, (int)std::ceil(mapH));
	treePixels.assign((size_t)cellsW * cellsH, 0);
	// the forest's trees (gfx/Forest.h): their dots in one picture, made again when the forest
	// changed, by the same rules as drawDot's (the trees the forest has are those drawn, real or as
	// the fog of war's ghosts)
	if (forestOn) {
		const int tw = std::max(1, (int)std::lround(mapW * g_uiScale)), th = std::max(1, (int)std::lround(mapH * g_uiScale));
		const uint32_t now = SDL_GetTicks();
		const bool resized = tw != minimapForestW || th != minimapForestH;
		if ((forest.version != minimapForestVersion || minimapHiddenCategories != minimapForestCats || treeSnow != minimapForestSnow || resized)
			&& (now - minimapForestTick >= 500 || !minimapForestTexture || resized)) {
			Bitmap bmp;
			bmp.width = tw;
			bmp.height = th;
			bmp.format = BMFORMAT_R8G8B8A8;
			bmp.pixels.resize((size_t)tw * th * 4);
			memset(bmp.pixels.data(), 0, bmp.pixels.size());
			const float half = 1.5f * g_uiScale;
			for (const ForestTree& t : forest.trees) {
				if ((t.hidden && !t.lifted) || !(t.minimap & 0x8000))
					continue;
				const uint8_t cats = (uint8_t)(t.minimap & 0xFF);
				if (cats && !(cats & ~minimapHiddenCategories))
					continue;
				const float fx = std::clamp(t.transform._41 / areaWidth, 0.0f, 1.0f) * tw;
				const float fy = std::clamp(1.0f - t.transform._43 / areaDepth, 0.0f, 1.0f) * th;
				const ImU32 col = t.color == 0 ? treeDotColor : playerColors[(t.color >= 0 && t.color < 9) ? t.color : 0];
				// (as wide as drawDot's square: 3 points)
				const int side = std::max(1, (int)std::lround(2.0f * half));
				const int sx = (int)std::lround(fx - half), sy = (int)std::lround(fy - half);
				const int x0 = std::max(0, sx), x1 = std::min(tw, sx + side);
				const int y0 = std::max(0, sy), y1 = std::min(th, sy + side);
				for (int y = y0; y < y1; y++)
					for (int x = x0; x < x1; x++)
						memcpy(&bmp.pixels[((size_t)y * tw + x) * 4], &col, 4); // (ImU32: r, g, b, a in memory)
			}
			if (minimapForestTexture && resized) {
				gfx->FreeTexture(minimapForestTexture);
				minimapForestTexture = nullptr;
			}
			if (minimapForestTexture)
				gfx->UpdateTexture(minimapForestTexture, bmp);
			else
				minimapForestTexture = gfx->CreateTexture(bmp, 1);
			minimapForestVersion = forest.version;
			minimapForestCats = minimapHiddenCategories;
			minimapForestSnow = treeSnow;
			minimapForestW = tw;
			minimapForestH = th;
			minimapForestTick = now;
		}
		if (minimapForestTexture)
			drawList->AddImage(minimapForestTexture, ImVec2(mapX, mapY), ImVec2(mapX + mapW, mapY + mapH));
	}
	auto drawDot = [&](ClientGameObject* obj, bool remembered) {
		if (!obj->blueprint || !obj->blueprint->displayOnMinimap || (obj->flags & ClientGameObject::fTerminated))
			return;
		if (forestOn && forestHas(obj))
			return; // (in the forest's picture)
		// enemy characters in the fog of war aren't shown, and enemy buildings only as last seen
		if (fogOn && (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER || obj->blueprint->bpClass == Tags::GAMEOBJCLASS_MISSILE)
			&& !fogOfWar.isSeen(obj->position) && !fogOfWar.isFriendly(client, obj))
			return;
		if (fogOn && !remembered && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && !fogOfWar.isBuildingSeen(obj->position) && fogOfWar.isRemembered(client, obj))
			return;
		// and the trees as last seen
		if (fogOn && !remembered && fogOfWar.treeHidden(obj))
			return;
		// Hidden when all its display categories are toggled off
		const uint8_t categories = obj->blueprint->minimapCategories;
		if (categories && !(categories & ~minimapHiddenCategories))
			return;
		CommonGameObject* player = obj->getPlayer();
		int color = remembered ? obj->color : player ? player->color : 0;
		// a disguised enemy: a dot of this player's colour, as its own peasants
		if (!remembered && client->clientPlayer && client->disguiseFor(obj))
			color = client->clientPlayer->color;
		ImU32 dotColor = playerColors[(color >= 0 && color < 9) ? color : 0];
		if (color == 0 && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CONTAINER)
			dotColor = treeDotColor; // neutral resources such as trees
		const float size = (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) ? 2.5f : 1.5f;
		ImVec2 c = toMinimap(obj->position.x, obj->position.z);
		if (dotColor == treeDotColor) {
			const int cx = std::clamp((int)(c.x - mapX), 0, cellsW - 1), cy = std::clamp((int)(c.y - mapY), 0, cellsH - 1);
			uint8_t& cell = treePixels[(size_t)cy * cellsW + cx];
			if (cell)
				return;
			cell = 1;
		}
		drawList->AddRectFilled(ImVec2(c.x - size, c.y - size), ImVec2(c.x + size, c.y + size), dotColor);
	};
	auto drawDots = [&](ClientGameObject* obj, const auto& self) -> void {
		for (const auto& [type, children] : obj->children) {
			// a group of still trees: all of them in the forest's picture (or the fog's, as last
			// seen); its lifted (hovered) tree too, with the dot drawDot would add
			if (const ForestGroup* g = forestGroupStill(children)) {
				for (ClientGameObject* o : g->loose)
					drawDot(o, false);
				continue;
			}
			for (CommonGameObject* child : children)
				self((ClientGameObject*)child, self);
		}
		drawDot(obj, false);
	};
	if (client->getLevel())
		drawDots(client->getLevel(), drawDots);
	if (fogOn) {
		for (const auto& [id, copy] : fogOfWar.remembered)
			if (!fogOfWar.isBuildingSeen(copy->position))
				drawDot(copy.get(), true);
		for (const auto& [id, copy] : fogOfWar.treeGhosts)
			if (!fogOfWar.isSeen(copy->position))
				drawDot(copy.get(), true);
	}
	// the selection keys' pings: a ring shrinking onto the object for a second and a half
	{
		const uint32_t now = SDL_GetTicks();
		std::erase_if(minimapPings, [now](const auto& p) { return now - p.second > 1500; });
		drawList->PushClipRect(p0, p1, true);
		for (const auto& [pos, time] : minimapPings) {
			const float t = (now - time) / 1500.0f;
			const ImVec2 c = toMinimap(pos.x, pos.z);
			drawList->AddCircle(c, 4.0f + 18.0f * (1.0f - t), IM_COL32(255, 255, 255, (int)(255 * (1.0f - t))), 24, 2.0f);
		}
		drawList->PopClipRect();
	}
	// the scripts' alerts (SHOW_BLINKING_DOT_ON_MINIMAP, COLLAPSING_CIRCLE_ON_MINIMAP): a dot
	// blinking twice a second for its seconds; circles shrinking onto the place one after another
	// within its seconds
	if (!client->minimapAlerts.empty()) {
		const uint32_t now = SDL_GetTicks();
		std::erase_if(client->minimapAlerts, [now](const Client::MinimapAlert& a) { return now - a.start > (uint32_t)(a.seconds * 1000.0f); });
		drawList->PushClipRect(p0, p1, true);
		const float scale = std::max(1.0f, std::min(w, h) / 200.0f);
		for (const Client::MinimapAlert& a : client->minimapAlerts) {
			uint32_t rgb = a.colour & 0xFFFFFF;
			if ((a.colour & 0xFF000000) == 0xFF000000) {
				const ImU32 pc = playerColors[(a.colour & 0xFF) < 9 ? (a.colour & 0xFF) : 0];
				rgb = (pc & 0xFF) << 16 | (pc >> 8 & 0xFF) << 8 | (pc >> 16 & 0xFF);
			}
			const ImU32 col = IM_COL32(rgb >> 16 & 0xFF, rgb >> 8 & 0xFF, rgb & 0xFF, 255);
			const float t = (now - a.start) / 1000.0f;
			const ImVec2 c = toMinimap(a.x, a.z);
			if (!a.circle) {
				if (std::fmod(t, 0.5f) < 0.3f) {
					const float r = 2.5f * scale;
					drawList->AddRectFilled(ImVec2(c.x - r, c.y - r), ImVec2(c.x + r, c.y + r), col);
					drawList->AddRect(ImVec2(c.x - r - 1, c.y - r - 1), ImVec2(c.x + r + 1, c.y + r + 1), IM_COL32(0, 0, 0, 160));
				}
			}
			else {
				const float each = a.seconds / std::max(1, a.circles);
				const float f = std::fmod(t, each) / each; // 0..1 within this circle
				drawList->AddCircle(c, (2.0f + 16.0f * (1.0f - f)) * scale, (col & 0x00FFFFFF) | (ImU32)(255 * std::min(1.0f, 1.5f - f)) << 24, 24, 1.5f * scale);
			}
		}
		drawList->PopClipRect();
	}
	// the mission objectives' position markers (INDICATE_POSITION_OF_MISSION_OBJECTIVES_ENTRY,
	// TRACK_OBJECT_POSITION_FROM_...): a gold ring breathing round the place, or round the object
	// it follows, wherever it goes
	if (!client->objectiveMarkers.empty()) {
		const float scale = std::max(1.0f, std::min(w, h) / 200.0f);
		const float pulse = 0.5f + 0.5f * std::sin(SDL_GetTicks() / 250.0f);
		drawList->PushClipRect(p0, p1, true);
		for (const auto& [key, m] : client->objectiveMarkers) {
			float x = m.x, z = m.z;
			if (m.kind == 2) {
				ClientGameObject* obj = client->findObject(m.object);
				if (!obj || (obj->flags & ClientGameObject::fTerminated))
					continue;
				x = obj->position.x;
				z = obj->position.z;
			}
			const ImVec2 c = toMinimap(x, z);
			drawList->AddCircle(c, (5.0f + 3.0f * pulse) * scale, IM_COL32(255, 215, 64, 255), 20, 2.0f * scale);
			drawList->AddCircleFilled(c, 1.5f * scale, IM_COL32(255, 215, 64, 255));
		}
		drawList->PopClipRect();
	}
	// a replay's events, marked for a while
	if (replayMode) {
		drawList->PushClipRect(p0, p1, true);
		replayView.drawMinimapMarkers(drawList, uiTexCache, [&](float px, float pz) { return toMinimap(px, pz); }, (float)std::min(w, h));
		drawList->PopClipRect();
	}

	// Where the camera looks: its view direction hits the ground at about the camera's height
	const Camera& cam = client->camera;
	Vector3 lookAt = cam.position;
	if (cam.direction.y < -0.01f) {
		float groundY = terrain->getHeight(cam.position.x, cam.position.z);
		float t = (cam.position.y - groundY) / -cam.direction.y;
		lookAt = cam.position + cam.direction * t;
	}
	// The camera marker of the original: the flat mesh Interface\Mini_Map_Arrow4.mesh3 (tip at
	// +y), placed at the camera's position and pointing along its view. Its size follows the
	// minimap's (one mesh unit ≈ 0.16 of the side, measured on the original's frame).
	static const std::vector<Vector3> arrowTriangles = [] {
		std::vector<Vector3> tris;
		const char* path = "Interface\\Mini_Map_Arrow4.mesh3";
		if (!FileExists(path))
			return tris;
		Mesh mesh(path);
		for (size_t g = 0; g < mesh.polyLists[0].groups.size() && g < mesh.groupIndices.size(); g++)
			for (const auto& tri : mesh.polyLists[0].groups[g].tupleIndex)
				for (uint16_t t : tri)
					tris.push_back(*(const Vector3*)(mesh.vertices.data() + 3 * mesh.groupIndices[g][t].vertex));
		return tris;
	}();
	float forwardX = cam.direction.x, forwardZ = cam.direction.z;
	const float forwardLen = std::sqrt(forwardX * forwardX + forwardZ * forwardZ);
	if (forwardLen > 1e-4f && !arrowTriangles.empty()) {
		forwardX /= forwardLen; forwardZ /= forwardLen;
		const float unit = 0.16f * std::min(w, h);
		const ImVec2 origin = toMinimap(cam.position.x, cam.position.z);
		// Screen axes: forward is the view direction (minimap y grows southwards), right is
		// 90° clockwise from it.
		const ImVec2 sf(forwardX * unit, -forwardZ * unit), sr(forwardZ * unit, forwardX * unit);
		auto toScreen = [&](const Vector3& v) { return ImVec2(origin.x + v.x * sr.x + v.y * sf.x, origin.y + v.x * sr.y + v.y * sf.y); };
		drawList->PushClipRect(p0, p1, true);
		for (size_t i = 0; i + 2 < arrowTriangles.size(); i += 3)
			drawList->AddTriangleFilled(toScreen(arrowTriangles[i]), toScreen(arrowTriangles[i + 1]), toScreen(arrowTriangles[i + 2]), IM_COL32(255, 255, 255, 255));
		drawList->PopClipRect();
	}

	// Click or drag on the minimap: move the camera so it looks at that point
	const int mx = UiMouseX(), my = UiMouseY(); // the minimap is in points
	const bool hovered = mx >= x && mx < x + w && my >= y && my < y + h;
	// Camera Snapping (the options, off by default as WKB.exe's "minimap_camera_snapping"): a
	// click puts the camera there at once; off, it glides there in a third of a second. Dragging
	// follows the mouse either way.
	const uint32_t now = SDL_GetTicks();
	if (hovered && g_mouseDown[SDL_BUTTON_LEFT]) {
		// in the map part; a click on the bars goes to the nearest map edge
		float targetX = std::clamp((mx - mapX) / mapW, 0.0f, 1.0f) * areaWidth;
		float targetZ = (1.0f - std::clamp((my - mapY) / mapH, 0.0f, 1.0f)) * areaDepth;
		if (g_mousePressed[SDL_BUTTON_LEFT] && !g_settings.value("cameraSnapping", false)) {
			minimapGlide = Vector3(targetX - lookAt.x, 0.0f, targetZ - lookAt.z);
			minimapGlideTick = now;
		}
		else {
			minimapGlide = Vector3();
			client->camera.position.x += targetX - lookAt.x;
			client->camera.position.z += targetZ - lookAt.z;
		}
	}
	else if (hovered && g_mousePressed[SDL_BUTTON_RIGHT] && !stampdownBlueprint) {
		// a right-click on the map sends the selected units there, as a right-click on that
		// ground (the original's minimap orders: the ground command, "Move" for units)
		const float targetX = std::clamp((mx - mapX) / mapW, 0.0f, 1.0f) * areaWidth;
		const float targetZ = (1.0f - std::clamp((my - mapY) / mapH, 0.0f, 1.0f)) * areaDepth;
		std::vector<ClientGameObject*> selected;
		for (ClientGameObject* sel : selection)
			if (sel)
				selected.push_back(sel);
		const auto cmds = FindCursorCommands(client, selected, nullptr);
		if (!cmds.empty()) {
			const Vector3 pos(targetX, terrain->getHeightEx(targetX, targetZ, true), targetZ);
			sendRightClickCommand(cmds[0].second, nullptr, pos, Vector3(-1, 0, 0));
		}
	}
	if (!(hovered && g_mouseDown[SDL_BUTTON_LEFT]) && (minimapGlide.x != 0.0f || minimapGlide.z != 0.0f)) {
		// most of the way in a third of a second, the rest when it is under half a metre
		const float dt = std::min(0.1f, (now - minimapGlideTick) / 1000.0f);
		minimapGlideTick = now;
		const float k = 1.0f - std::exp(-dt * 12.0f);
		Vector3 move = minimapGlide * k;
		if (minimapGlide.len2xz() < 0.5f)
			move = minimapGlide;
		client->camera.position.x += move.x;
		client->camera.position.z += move.z;
		minimapGlide.x -= move.x;
		minimapGlide.z -= move.z;
		if (minimapGlide.len2xz() < 1e-4f)
			minimapGlide = Vector3();
	}
	return hovered;
}

// The original's minimap panel (CMinimapPanel) has four buttons on the arcs around the map:
// military units (left), civilian units (bottom), resources (right), each toggling that
// MINIMAP_DISPLAY_CATEGORY on the map, and the peasant activity interface (top). A category
// shown on the map shows the "Depressed" image (its green rim), a toggled-off one the panel's.
// Positions in Bottom_Right_Panel.tga found by matching the images against the panel.
bool ClientInterface::drawMinimapButtons(int panelX, int panelY)
{
	struct MinimapButton {
		const char* image;
		int x, y;
		uint8_t category;
		Bitmap mask; // alpha of the image, for hit tests on the arc
		texture tex = nullptr;
		bool loaded = false; // tried once (the null renderer's textures are null: it loaded the four every frame)
		int cx = 0, cy = 0; // a point inside the arc (agent control's registry)
	};
	static MinimapButton buttons[] = {
		{ "Interface\\InGame\\Military Mini Map Button Depressed.tga", 7, 67, GameObjBlueprint::MINIMAP_MILITARY },
		{ "Interface\\InGame\\Economic Mini Map Button Depressed.tga", 72, 294, GameObjBlueprint::MINIMAP_ECONOMIC },
		{ "Interface\\InGame\\Resource Mini Map Button Depressed.tga", 294, 70, GameObjBlueprint::MINIMAP_RESOURCE },
		{ "Interface\\InGame\\Statistics Mini Map Button Depressed.tga", 71, 7, 0 },
	};
	ImDrawList* drawList = ImGui::GetBackgroundDrawList();
	bool hoveredAny = false;
	for (MinimapButton& button : buttons) {
		if (!button.loaded) {
			button.loaded = true;
			if (!FileExists(button.image))
				continue;
			button.mask = Bitmap::loadBitmap(button.image).convertToR8G8B8A8();
			button.tex = gfx->CreateTexture(button.mask, 1);
			// the opaque pixel nearest the opaque pixels' mean
			double sx = 0, sy = 0; int n = 0;
			for (int y = 0; y < (int)button.mask.height; y++)
				for (int x = 0; x < (int)button.mask.width; x++)
					if (button.mask.pixels[4 * (y * button.mask.width + x) + 3] >= 128) { sx += x; sy += y; n++; }
			if (n) {
				const double mx = sx / n, my = sy / n;
				double best = 1e18;
				for (int y = 0; y < (int)button.mask.height; y++)
					for (int x = 0; x < (int)button.mask.width; x++)
						if (button.mask.pixels[4 * (y * button.mask.width + x) + 3] >= 128) {
							const double d = (x - mx) * (x - mx) + (y - my) * (y - my);
							if (d < best) { best = d; button.cx = x; button.cy = y; }
						}
			}
		}
		if (!button.mask.width) // (its image missing)
			continue;
		// agent control: a small box inside the arc (the click is hit-tested on the image)
		{
			static const char* const names[] = { "military", "economic", "resource", "activity" };
			const int bi = (int)(&button - buttons);
			const std::string label = bi == 0 ? Tr("minimap.military", "Military units on the minimap")
				: bi == 1 ? Tr("minimap.civilian", "Civilian units on the minimap")
				: bi == 2 ? Tr("minimap.resources", "Resources on the minimap")
				: Tr("minimap.peasants", "Display Peasant Activity Interface");
			AgentUi::Add(std::string("minimapButton:") + names[bi], label, (float)(panelX + button.x + button.cx - 1), (float)(panelY + button.y + button.cy - 1), 3.0f, 3.0f, true);
		}
		const int lx = UiMouseX() - (panelX + button.x), ly = UiMouseY() - (panelY + button.y);
		const bool hovered = lx >= 0 && ly >= 0 && lx < button.mask.width && ly < button.mask.height
			&& button.mask.pixels[4 * (ly * button.mask.width + lx) + 3] >= 128;
		hoveredAny |= hovered;
		if (hovered && button.category && g_mousePressed[SDL_BUTTON_LEFT])
			minimapHiddenCategories ^= button.category;
		// the top arc: the peasant activity interface (WKB.exe's CEconomicStatsWnd), each click
		// the next of closed, the idle peasants' bar, all five activities' bars
		if (hovered && !button.category) {
			ImGui::SetTooltip("%s", Tr("minimap.peasants", "Display Peasant Activity Interface").c_str());
			if (g_mousePressed[SDL_BUTTON_LEFT])
				peasantActivityMode = peasantActivityMode == -1 ? 0 : peasantActivityMode == 0 ? 1 : -1;
		}
		// the "Depressed" image (green-rimmed) shows what is on: a category shown on the map, the
		// peasant activity interface open
		const bool depressed = button.category ? (minimapHiddenCategories & button.category) == 0 : peasantActivityMode >= 0;
		if (depressed) {
			const ImVec2 p0((float)(panelX + button.x), (float)(panelY + button.y));
			drawList->AddImage(button.tex, p0, ImVec2(p0.x + button.mask.width, p0.y + button.mask.height));
		}
	}
	return hoveredAny;
}

// A peasant activity row's icon clicked: the player's peasants doing that activity (by the
// order the server reports for each, as Server::updatePeasantActivity counts them) become the
// selection (shift: are added); rows 1-5: shop keepers and gold miners, farmers, wood choppers
// and stone miners, builders, idle peasants. Returns how many.
int ClientInterface::selectPeasantsByActivity(int row)
{
		const GameSet* gs = client->gameSet.get();
		ClientGameObject* player = client->clientPlayer.get();
		if (!gs || !player)
			return 0;
		static const char* rowCategories[5][2] = { { "Order Shop Keeping", "Order Gold Mining" }, { "Order Farming", nullptr },
			{ "Order Wood Chopping", "Order Mining" }, { "Order Build", "Order Repair" }, { nullptr, nullptr } };
		if (row < 1 || row > 5)
			return 0;
		std::set<int> categories;
		for (const char* name : rowCategories[row - 1])
			if (name)
				if (int c = gs->orderCategories.names.getIndex(name); c >= 0)
					categories.insert(c);
		const int isPeasant = gs->items.names.getIndex("I Am A Peasant");
		if (isPeasant < 0)
			return 0;
		std::vector<ClientGameObject*> found;
		auto walk = [&](ClientGameObject* obj, auto& self) -> void {
			for (const auto& [type, children] : obj->children)
				for (CommonGameObject* c : children) {
					auto* o = (ClientGameObject*)c;
					if (o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && !(o->flags & ClientGameObject::fTerminated) && o->getItem(isPeasant) > 0.0f) {
						const int order = o->reportedCurrentOrder;
						const bool match = row == 5 ? order < 0
							: order >= 0 && order < (int)gs->orders.size() && categories.count(gs->orders[order].category);
						if (match)
							found.push_back(o);
					}
					self(o, self);
				}
		};
		walk(player, walk);
		if (!found.empty()) {
			if (!g_modShift)
				selection.clear();
			for (ClientGameObject* o : found)
				selection.insert(o);
		}
		return (int)found.size();
}

// The enhanced scene and terrain renderers draw with Diligent directly, so they need the
// Diligent renderer (not the null renderer).
bool UseEnhancedRenderers(IRenderer* gfx)
{
	return g_settings.value<bool>("enhancedGraphics", false) && dynamic_cast<DiligentGfx*>(gfx) != nullptr;
}

// the buildings drawn this frame (drawObject), for drawBenchmarkFires
static std::vector<ClientGameObject*> s_benchFireBuildings;
// the trees burning this frame (drawObject; Client::treeBurnStart), for drawBurningTrees: the
// tree, its bounding sphere (as it stood, green), whether it is charred yet, and its fire's
// integrity (FireFx::SetDamage: low, a large fire)
struct BurningTree { uint32_t id; Vector3 centre; float radius; bool charred; float integrity; float age; };
static std::vector<BurningTree> s_burningTrees;

// The original's interface creates these markers (table at 0x8B5704, used at 0x64CA40):
// Flags\Way_Point1 at the ground target of a unit order, the buoy (Resources\Bouy) when that
// target is on water, and Flags\Land_Spawn_Rally_Point for a building's spawn rally point.
// The original keeps one of each in the interface ([ui+0x104], [ui+0x108]), so a new order's
// flag replaces the last. Here every ground point a unit is still sent to has its flag, the
// queued (Shift) ones too: each unit's points are kept in order (unitWaypoints), its first one
// dropped when it comes within 3 m of its own destination there (and any before it), all of them once the server
// reports it with no order for 0.3 s after it had one (stopped, done, gave up; not while the
// game is paused before it started). A flag stands at least 1 s and while a unit
// still has it; a rally point's or a patrol's (no units kept) for 3 s; a right-drag's until the
// button is released. Client-side only: the server's orders are as before.
void ClientInterface::updateOrderFlags()
{
	constexpr float ARRIVED = 3.0f;
	const uint64_t now = SDL_GetTicks();
	std::unordered_set<uint32_t> wanted;
	for (auto it = unitWaypoints.begin(); it != unitWaypoints.end();) {
		UnitWaypoints& uw = it->second;
		const ClientGameObject* unit = uw.unit.get();
		if (!unit || (unit->flags & ClientGameObject::fTerminated)) {
			it = unitWaypoints.erase(it);
			continue;
		}
		if (unit->reportedCurrentOrder != -1) {
			uw.sawOrder = true;
			uw.idleTicks = 0;
		}
		else if (uw.sawOrder) {
			if (!uw.idleTicks)
				uw.idleTicks = now;
			else if (now - uw.idleTicks >= 300)
				uw.points.clear();
		}
		// reached: the last point it stands at, with those before it (one it stopped short of)
		for (size_t i = uw.points.size(); i-- > 0;)
			if ((unit->position - uw.points[i].destination).sqlen2xz() <= ARRIVED * ARRIVED) {
				uw.points.erase(uw.points.begin(), uw.points.begin() + i + 1);
				break;
			}
		if (uw.points.empty()) {
			it = unitWaypoints.erase(it);
			continue;
		}
		for (const UnitWaypoint& p : uw.points)
			wanted.insert(p.flagId);
		++it;
	}
	orderFlags.remove_if([&](const OrderFlag& f) {
		const uint64_t age = now - f.startTicks;
		if (f.held)
			return false;
		if (f.timed)
			return age >= 3000;
		return age >= 1000 && !wanted.count(f.id);
	});
}

// As WKB.exe: on a selection change it lists the selected objects' offered commands that have a
// cursor, in the order offered, without the CURSOR_NOT_OFFERED_BY_DEFAULT ones and with "Move"
// held back to the end (0x78ef40, the list at +0x408). Each frame the first of them whose cursor
// shows is the cursor and the right-click (0x655aa3), Tab steps to the next (0x655bf0). A command's
// cursor shows when one of the selected objects offering it passes its cursor conditions with the
// hovered object as target (0x652f10, 0x4ffd60).
std::vector<std::pair<WndCursor*, Command*>> FindCursorCommands(Client* client, const std::vector<ClientGameObject*>& selection, ClientGameObject* target)
{
	const GameSet* gs = client->gameSet.get();
	if (!gs || selection.empty())
		return {};
	// the commands each selected object offers (a building: also those its units are sent off with)
	std::vector<std::vector<Command*>> offered(selection.size());
	std::vector<Command*> list;
	Command* move = nullptr;
	if (const int m = gs->commands.names.getIndex("Move"); m >= 0)
		move = const_cast<Command*>(&gs->commands[m]);
	// the commands some character type offers
	static uint64_t characterCommandsOf = 0; // (the serial: another game set can be made at the same address)
	static std::unordered_set<const Command*> characterCommands;
	if (characterCommandsOf != gs->serial) {
		characterCommandsOf = gs->serial;
		characterCommands.clear();
		const auto& characters = gs->objBlueprints[Tags::GAMEOBJCLASS_CHARACTER];
		for (size_t i = 0; i < characters.size(); i++)
			characterCommands.insert(characters[i].offeredCommands.begin(), characters[i].offeredCommands.end());
	}
	for (size_t s = 0; s < selection.size(); s++) {
		const ClientGameObject* sel = selection[s];
		std::vector<Command*>& cmds = offered[s];
		for (Command* scmd : sel->blueprint->offeredCommands) {
			// a formation offers a command only if one of its members does (Formations.cpp, as its
			// buttons), except its own ones that no character offers ("Formation Army Attack")
			if (sel->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION && !scmd->alwaysOfferedByFormation
				&& characterCommands.count(scmd)) {
				bool byMember = false;
				for (const auto& [type, members] : sel->children)
					if (!members.empty()) {
						const auto& memberCommands = members[0]->blueprint->offeredCommands;
						byMember = byMember || std::find(memberCommands.begin(), memberCommands.end(), scmd) != memberCommands.end();
					}
				if (!byMember)
					continue;
			}
			cmds.push_back(scmd);
			// commands for auto ordering spawned characters from building
			if (sel->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
				const std::string_view name = gs->commands.getString(scmd);
				if (name.substr(0, 6) == "Spawn ") {
					const int x = gs->objBlueprints[Tags::GAMEOBJCLASS_CHARACTER].names.getIndex(std::string(name.substr(6)));
					if (x >= 0)
						for (Command* cmd : gs->objBlueprints[Tags::GAMEOBJCLASS_CHARACTER][x].offeredCommands)
							if (cmd->canBeAssignedToSpawnedUnits)
								cmds.push_back(cmd);
				}
			}
		}
		for (Command* cmd : cmds)
			if ((cmd->cursor || !cmd->cursorAvailable.empty()) && !cmd->cursorNotOfferedByDefault && cmd != move
				&& std::find(list.begin(), list.end(), cmd) == list.end())
				list.push_back(cmd);
	}
	if (move && std::any_of(offered.begin(), offered.end(), [&](const auto& cmds) { return std::find(cmds.begin(), cmds.end(), move) != cmds.end(); }))
		list.push_back(move);

	std::vector<std::pair<WndCursor*, Command*>> found;
	for (Command* cmd : list) {
		// nothing pointed at: only the commands with a button (or the over-landscape ones)
		if (!target && !cmd->hasButton() && !cmd->evaluateConditionsOverLandscape)
			continue;
		for (size_t s = 0; s < selection.size(); s++) {
			if (std::find(offered[s].begin(), offered[s].end(), cmd) == offered[s].end())
				continue;
			// a unit is no target of its own commands (right-clicking one of the selected units
			// gave them all Guard on it, the unit guarding itself)
			if (target && selection[s] == target)
				continue;
			CliScriptContext ctx(client, selection[s]);
			auto _ = ctx.change(ctx.target, target);
			auto _sel = ctx.change(ctx.selectedObject, selection[s]);
			// the unit's cursor test (0x4ffd60): with CURSOR_AVAILABLE, the first of those whose
			// condition holds (none: no cursor); otherwise CURSOR, if all CURSOR_CONDITIONs hold
			WndCursor* cmdCursor = nullptr;
			if (!cmd->cursorAvailable.empty()) {
				for (auto& avcond : cmd->cursorAvailable) {
					if (avcond.first->test->eval(&ctx)) {
						cmdCursor = avcond.second;
						break;
					}
				}
			}
			else if (std::all_of(cmd->cursorConditions.begin(), cmd->cursorConditions.end(), [&](int eq) {return gs->equations[eq]->eval(&ctx) > 0.0f; }))
				cmdCursor = cmd->cursor;
			if (!cmdCursor)
				continue;
			found.emplace_back(cmdCursor, cmd);
			break;
		}
	}
	return found;
}

// The voices WKB.exe plays itself (it registers the sound tags "Selected" and "Move", 0x65c1de; the
// game set maps "Selected" for 350 types, marked "In Code"): the first own unit of the selection
// answers, at the listener, once
static void PlaySelectionVoice(Client* client, const std::unordered_set<CliGORef>& selection, const char* tagName)
{
	const int tag = client->gameSet->soundTags.names.getIndex(tagName);
	if (tag < 0)
		return;
	for (ClientGameObject* obj : selection) {
		if (!obj || obj->getPlayer() != client->clientPlayer.get())
			continue;
		ClientGameObject* unit = obj;
		// a formation: one of its members speaks
		if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
			unit = nullptr;
			for (const auto& [type, members] : obj->children)
				if (!members.empty()) { unit = (ClientGameObject*)members[0]; break; }
			if (!unit)
				continue;
		}
		std::string path; float refDist, maxDist;
		std::tie(path, refDist, maxDist) = unit->blueprint->getSound(tag, unit->subtype, 0.0f);
		if (path.empty())
			continue;
		SoundPlayer::getSoundPlayer()->playSound("Warrior Kings Game Set\\Sounds\\" + path, std::string("voice\n") + tagName);
		return;
	}
}

void ClientInterface::sendRightClickCommand(Command* rightClickCommand, ClientGameObject* nextSelectedObject, const Vector3& peapos, const Vector3& faceTo)
{
	// the order's acknowledgement: "Move" for a move, "Selected" for the others (or with no "Move")
	if (rightClickCommand) {
		const int moveTag = client->gameSet->soundTags.names.getIndex("Move");
		const bool isMove = client->gameSet->commands.names.getString(rightClickCommand->id) == "Move";
		bool hasMove = false;
		if (isMove && moveTag >= 0)
			for (ClientGameObject* obj : selection)
				if (obj && !std::get<0>(obj->blueprint->getSound(moveTag, obj->subtype, 0.0f)).empty()) { hasMove = true; break; }
		PlaySelectionVoice(client, selection, isMove && hasMove ? "Move" : "Selected");
	}
	bool rallyFlag = false; // a building's rally point set
	// the flag of the units sent to the ground point: a right-drag's, standing since the press,
	// or a new one
	const uint32_t heldFlag = dragFlagId;
	dragFlagId = 0;
	OrderFlag* dragFlag = nullptr;
	for (OrderFlag& f : orderFlags)
		if (f.id == heldFlag && heldFlag) {
			dragFlag = &f;
			f.held = false;
		}
	uint32_t flagId = 0;
	bool flagTried = false;
	Vector3 destPos = peapos;
	const int NUM_DIRECTIONS = 8;
	const float SEPARATION = 3.0f;
	const float TWOPI = 2.0f * 3.1415f;
	float nextPosDir = 0.0f;
	float nextPosRadius = SEPARATION;
	for (ClientGameObject *sel : selection) {
		if (sel) {
			// the command's target itself is not sent it (Guard on itself), nor the formation the
			// target is in ("Join Formation" on its own member disbanded it)
			if (nextSelectedObject && (sel == nextSelectedObject || nextSelectedObject->getParent() == sel))
				continue;
			if (std::find(sel->blueprint->offeredCommands.begin(), sel->blueprint->offeredCommands.end(), rightClickCommand) != sel->blueprint->offeredCommands.end()) {
				// if object offers this command, send the command
				int assignmentMode = g_modCtrl ? Tags::ORDERASSIGNMODE_DO_FIRST : (g_modShift ? Tags::ORDERASSIGNMODE_DO_LAST : Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
				// a group dragged: each unit faces the same way from its own spot (not all at one point)
				const Vector3 unitFaceTo = faceTo.x >= 0.0f ? destPos + (faceTo - peapos) : faceTo;
				client->sendCommand(sel, rightClickCommand, assignmentMode, nextSelectedObject, destPos, unitFaceTo);
				if (!nextSelectedObject) {
					if (!flagTried) {
						flagTried = true;
						flagId = dragFlag ? heldFlag : showOrderFlag(peapos, false);
						for (OrderFlag& f : orderFlags)
							if (f.id == flagId)
								f.timed = false;
					}
					if (flagId) {
						// the unit's points: this one replaces them, goes after them (Shift) or first (Ctrl)
						UnitWaypoints& uw = unitWaypoints[sel->id];
						uw.unit = sel;
						const UnitWaypoint wp{ flagId, destPos };
						if (assignmentMode == Tags::ORDERASSIGNMODE_DO_LAST && !uw.points.empty())
							uw.points.push_back(wp);
						else {
							if (assignmentMode == Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE || uw.points.empty()) {
								uw.points.clear();
								uw.sawOrder = false;
								uw.idleTicks = 0;
							}
							uw.points.push_front(wp);
						}
					}
				}
				else if (assignmentMode == Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE)
					unitWaypoints.erase(sel->id); // sent to an object: its ground points are forgotten
				// calc destination pos for next selected object
				destPos = peapos + Vector3(std::cos(nextPosDir), 0.0f, std::sin(nextPosDir)) * nextPosRadius;
				nextPosDir += SEPARATION / nextPosRadius;
				if (nextPosDir >= TWOPI) {
					nextPosDir = 0.0f;
					nextPosRadius += SEPARATION;
				}
			}
			else if (sel->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
				for (const auto* scmd : sel->blueprint->offeredCommands) {
					const std::string_view name = client->gameSet->commands.getString(scmd);
					if (name.substr(0, 6) == "Spawn ") {
						auto unitName = std::string(name.substr(6));
						int x = client->gameSet->objBlueprints[Tags::GAMEOBJCLASS_CHARACTER].names.getIndex(unitName);
						if (x >= 0) {
							const GameObjBlueprint* unitType = &client->gameSet->objBlueprints[Tags::GAMEOBJCLASS_CHARACTER][x];
							for (const auto* cmd : unitType->offeredCommands) {
								if (cmd == rightClickCommand && cmd->canBeAssignedToSpawnedUnits) {
									printf("Order for spawned unit changed to: %s\n", client->gameSet->commands.getString(cmd).c_str());
									if (cmd->order && cmd->order->classType == Tags::ORDTSKTYPE_MOVE) {
										client->sendSetBuildingSpawnedUnitOrderToDestination(sel, client->gameSet->commands.getIndex(cmd), peapos);
										rallyFlag = true;
									}
									else {
										client->sendSetBuildingSpawnedUnitOrderToTarget(sel, client->gameSet->commands.getIndex(cmd), nextSelectedObject);
									}
								}
							}
						}
					}
				}
			}
		}
	}
	if (rallyFlag && !flagId)
		showOrderFlag(peapos, true);
}

uint32_t ClientInterface::showOrderFlag(const Vector3& position, bool rallyPoint)
{
	if (!client->terrain || !client->gameSet)
		return 0;
	const float ground = client->terrain->getHeight(position.x, position.z);
	const float surface = client->terrain->getHeightEx(position.x, position.z, true);
	const bool onWater = surface > ground + 0.01f;
	const char* path = rallyPoint ? "Warrior Kings Game Set\\Flags\\Land_Spawn_Rally_Point.ANIM3"
		: onWater ? "Warrior Kings Game Set\\Resources\\Bouy\\DEFAULT.ANIM3"
		: "Warrior Kings Game Set\\Flags\\Way_Point1.ANIM3";
	if (!FileExists(path))
		return 0;
	OrderFlag& f = orderFlags.emplace_back();
	f.id = nextOrderFlagId++;
	f.entity.model = client->gameSet->modelCache.getModel(path);
	f.entity.transform = Matrix::getTranslationMatrix(Vector3(position.x, surface, position.z));
	f.entity.color = client->clientPlayer ? client->clientPlayer->color : 0;
	f.entity.flags = 0;
	f.startTicks = SDL_GetTicks();
	return f.id;
}

// The range circles (DISPLAY_SPRITE_WHEN_SELECTED / _STAMPING_DOWN): the "Border Bands" textures
// are strips (arrows, dots, links) that repeat around the circle: the texture's width runs along
// the circle, stretched to 5 band widths per repeat, its height across the band (top outwards).
// Drawn on the ground with the particles' state (alpha blended, depth tested); each repeat has
// its own texture coordinates 0..1 (the batch sampler clamps).
void ClientInterface::drawRangeBands()
{
	if (rangeBands.empty() || !client->terrain)
		return;
	constexpr int TILES_PER_BATCH = 256, SEGMENTS_PER_TILE = 4;
	// one texture repeat along the circle per 5 band widths (6 m): the strips' narrow marks (three
	// ovals or arrows per repeat) are stretched along the circle, as in the original
	constexpr float TILE_LENGTH = 5.0f, BAND_WIDTH = 1.2f;
	// with the depth pre-pass: projected onto the ground and the water (whole on slopes and the
	// tessellated relief, over the grass; strips through the ground cut them)
	auto* dgfx = dynamic_cast<DiligentGfx*>(gfx);
	if (dgfx && dgfx->ProjectedDecalsAvailable()) {
		const Terrain* terrain = client->terrain;
		for (const RangeBand& band : rangeBands) {
			const float width = std::min(BAND_WIDTH, band.radius);
			DiligentGfx::ProjectedDecal d;
			d.centre[0] = band.centre.x;
			d.centre[1] = band.centre.z;
			d.outer = band.radius;
			d.inner = std::max(0.0f, band.radius - width);
			d.tiles = (float)std::max(4, (int)std::round(2.0f * 3.14159265f * d.outer / (width * TILE_LENGTH)));
			// the box's height: the ground (and water) around the ring, with room
			float lo = 1e9f, hi = -1e9f;
			for (int i = 0; i <= 32; i++) {
				const float a = i * 2.0f * 3.14159265f / 32;
				const float r = i == 32 ? 0.0f : d.outer;
				const float y = terrain->getHeightEx(band.centre.x + std::cos(a) * r, band.centre.z + std::sin(a) * r, true);
				lo = std::min(lo, y);
				hi = std::max(hi, y);
			}
			d.yMin = lo - 3.0f;
			d.yMax = hi + 3.0f;
			dgfx->DrawProjectedDecals((texture)band.tex, &d, 1);
		}
		return;
	}
	if (!rangeBandBatch)
		rangeBandBatch = gfx->CreateBatch(TILES_PER_BATCH * SEGMENTS_PER_TILE * 4, TILES_PER_BATCH * SEGMENTS_PER_TILE * 12);
	gfx->BeginParticles();
	gfx->BeginBatchDrawing();
	gfx->SetBlendColor(-1);
	const Terrain* terrain = client->terrain;
	auto ground = [terrain](float x, float z) { return terrain->getHeightEx(x, z, true) + 0.15f; };
	for (const RangeBand& band : rangeBands) {
		gfx->SetTexture(0, (texture)band.tex);
		rangeBandBatch->begin();
		// the original's marks keep their size whatever the radius: about 1 m long and 0.6 m
		// across, one every 2 m (three per repeat)
		const float width = std::min(BAND_WIDTH, band.radius);
		const float outer = band.radius, inner = std::max(0.0f, band.radius - width);
		const float circumference = 2.0f * 3.14159265f * outer;
		const int tiles = std::max(4, (int)std::round(circumference / (width * TILE_LENGTH)));
		for (int t = 0; t < tiles; t++) {
			for (int s = 0; s < SEGMENTS_PER_TILE; s++) {
				const float u0 = (float)s / SEGMENTS_PER_TILE, u1 = (float)(s + 1) / SEGMENTS_PER_TILE;
				const float a0 = (t + u0) / tiles * 2.0f * 3.14159265f, a1 = (t + u1) / tiles * 2.0f * 3.14159265f;
				batchVertex* v;
				uint16_t* ix;
				uint32_t first;
				rangeBandBatch->next(4, 12, &v, &ix, &first);
				const float c0 = std::cos(a0), s0 = std::sin(a0), c1 = std::cos(a1), s1 = std::sin(a1);
				const Vector3 p[4] = {
					band.centre + Vector3(c0, 0, s0) * outer, band.centre + Vector3(c1, 0, s1) * outer,
					band.centre + Vector3(c1, 0, s1) * inner, band.centre + Vector3(c0, 0, s0) * inner };
				const float uv[4][2] = { { u0, 0 }, { u1, 0 }, { u1, 1 }, { u0, 1 } };
				for (int i = 0; i < 4; i++) {
					v[i].x = p[i].x;
					v[i].y = ground(p[i].x, p[i].z);
					v[i].z = p[i].z;
					v[i].u = uv[i][0];
					v[i].v = uv[i][1];
					v[i].color = 0xFFFFFFFF;
				}
				// both windings: seen from above whatever the batch pipeline culls
				for (const int& c : { 0, 1, 2, 0, 2, 3, 0, 2, 1, 0, 3, 2 })
					*(ix++) = (uint16_t)(first + c);
			}
		}
		rangeBandBatch->flush();
		rangeBandBatch->end();
	}
}

// The footprint squares of the building being placed, as WKB.exe draws them: one per tile, a
// little smaller than the tile so that they read as a grid, translucent red or green, lying on
// the ground (split in 2 x 2 so that they follow the smoothed terrain). An untextured look: a
// white texel tinted by the vertex colour, with the range bands' state.
void ClientInterface::drawFootprintTiles()
{
	if (footprintTiles.empty() || !client->terrain)
		return;
	constexpr int SPLIT = 2;
	constexpr float TILE = 5.0f, INSET = 0.3f;
	static std::optional<texture> white;
	if (!white) {
		Bitmap bmp;
		bmp.width = bmp.height = 1;
		bmp.format = BMFORMAT_R8G8B8A8;
		bmp.pixels.resize(4);
		for (int i = 0; i < 4; i++)
			bmp.pixels[i] = 255;
		white = gfx->CreateTexture(bmp, 1);
	}
	// with the depth pre-pass: projected onto the ground (whole on slopes, over the grass)
	auto* dgfx = dynamic_cast<DiligentGfx*>(gfx);
	if (dgfx && dgfx->ProjectedDecalsAvailable()) {
		std::vector<DiligentGfx::ProjectedDecal> squares;
		squares.reserve(footprintTiles.size());
		for (const FootprintTile& tile : footprintTiles) {
			DiligentGfx::ProjectedDecal d;
			d.centre[0] = tile.x * TILE + TILE * 0.5f;
			d.centre[1] = tile.z * TILE + TILE * 0.5f;
			d.outer = TILE * 0.5f - INSET;
			d.square = true;
			d.colour = tile.ok ? 0x8000E040 : 0x90F02020;
			float lo = 1e9f, hi = -1e9f;
			for (int i = 0; i < 9; i++) {
				const float y = client->terrain->getHeightEx(tile.x * TILE + (i % 3) * TILE * 0.5f, tile.z * TILE + (i / 3) * TILE * 0.5f, true);
				lo = std::min(lo, y);
				hi = std::max(hi, y);
			}
			d.yMin = lo - 3.0f;
			d.yMax = hi + 3.0f;
			squares.push_back(d);
		}
		dgfx->DrawProjectedDecals(*white, squares.data(), squares.size());
		return;
	}
	if (!footprintBatch)
		footprintBatch = gfx->CreateBatch(256 * SPLIT * SPLIT * 4, 256 * SPLIT * SPLIT * 6); // (a Manor's ring and footprint)
	gfx->BeginParticles();
	gfx->BeginBatchDrawing();
	gfx->SetBlendColor(-1);
	gfx->SetTexture(0, *white);
	const Terrain* terrain = client->terrain;
	// over the grass's blades (0.4 to 0.85 m at height 1), else they cover the squares in patches
	const float lift = 0.15f + (g_renderSettings.grass && UseEnhancedRenderers(gfx) ? 0.9f * std::max(0.0f, g_renderSettings.grassHeight) : 0.0f);
	footprintBatch->begin();
	for (const FootprintTile& tile : footprintTiles) {
		const uint32_t color = tile.ok ? 0x8000E040 : 0x90F02020;
		const float x0 = tile.x * TILE + INSET, z0 = tile.z * TILE + INSET, step = (TILE - 2 * INSET) / SPLIT;
		for (int sz = 0; sz < SPLIT; sz++)
			for (int sx = 0; sx < SPLIT; sx++) {
				batchVertex* v;
				uint16_t* ix;
				uint32_t first;
				footprintBatch->next(4, 6, &v, &ix, &first);
				const float corners[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
				for (int i = 0; i < 4; i++) {
					v[i].x = x0 + (sx + corners[i][0]) * step;
					v[i].z = z0 + (sz + corners[i][1]) * step;
					v[i].y = terrain->getHeightEx(v[i].x, v[i].z, true) + lift;
					v[i].u = v[i].v = 0.5f;
					v[i].color = color;
				}
				for (const int& c : { 0, 2, 1, 0, 3, 2 })
					*(ix++) = (uint16_t)(first + c);
			}
	}
	footprintBatch->flush();
	footprintBatch->end();
}

// The refusal while placing a building, as WKB.exe shows it: "Cannot build here : ..." in its
// in-game font (Fonts\Drop_Shadow_White) on a dark red box with a lighter red edge, under the
// cursor (the look from the user's screenshots of the original at 1920 x 1080)
std::vector<ClientInterface::WallPiece> ClientInterface::wallLine(const Vector3& from, const Vector3& to) const
{
	std::vector<WallPiece> line;
	if (!stampdownBlueprint)
		return line;
	const int x0 = (int)std::floor(from.x / 5.0f), z0 = (int)std::floor(from.z / 5.0f);
	const int x1 = (int)std::floor(to.x / 5.0f), z1 = (int)std::floor(to.z / 5.0f);
	const int dx = x1 - x0, dz = z1 - z0;
	const int sx = dx >= 0 ? 1 : -1, sz = dz >= 0 ? 1 : -1;
	// the first run along the drag's longer axis, the second (if any) along the other
	const bool alongX = std::abs(dx) >= std::abs(dz);
	const int n1 = std::min(alongX ? std::abs(dx) : std::abs(dz), 199);
	const int n2 = std::min(alongX ? std::abs(dz) : std::abs(dx), 199);
	auto add = [&](const GameObjBlueprint* bp, int tx, int tz, const Vector3& turn) {
		Vector3 pos(tx * 5.0f + 2.5f, 0.0f, tz * 5.0f + 2.5f);
		if (bp->footprint) {
			const auto rotOrigin = bp->footprint->rotateOrigin(turn.y);
			pos.x += rotOrigin.first;
			pos.z += rotOrigin.second;
		}
		if (client->terrain)
			pos.y = client->terrain->getHeightEx(pos.x, pos.z, false);
		line.push_back({ bp, pos, turn });
	};
	auto quarters = [](int q) { return StampdownPlan::quarterTurn(Vector3(0.0f, q * 1.5707964f, 0.0f)); };
	if (n2 == 0) {
		// one straight run: a straight piece runs along its model's x (Stockade*.mesh3), unturned
		// along x, a quarter along z
		const Vector3 turn = n1 == 0 ? stampdownOrientation() : quarters(alongX ? 0 : 1);
		for (int i = 0; i <= n1; i++)
			add(stampdownBlueprint, alongX ? x0 + i * sx : x0, alongX ? z0 : z0 + i * sz, turn);
		return line;
	}
	// An L. Its corner's arms point back along the first run and on along the second; the Corner
	// Out models (Stockade Corner Out.mesh3 and the others) have both arms along -x and -z when
	// unturned, and each quarter turns them as a city's ring turns its corners (StampdownPlan's
	// RingPiece). The runs' pieces face as the ring's sides do, the L's inside being the city's.
	const int armX = alongX ? -sx : sx, armZ = alongX ? sz : -sz;
	const int cornerQ = armX < 0 ? (armZ < 0 ? 0 : 3) : (armZ < 0 ? 1 : 2);
	const int runXQ = armZ > 0 ? 0 : 2; // a run along x, the inside towards armZ
	const int runZQ = armX > 0 ? 3 : 1; // a run along z, the inside towards armX
	const Vector3 firstTurn = quarters(alongX ? runXQ : runZQ), secondTurn = quarters(alongX ? runZQ : runXQ);
	for (int i = 0; i < n1; i++)
		add(stampdownBlueprint, alongX ? x0 + i * sx : x0, alongX ? z0 : z0 + i * sz, firstTurn);
	const int cx = alongX ? x1 : x0, cz = alongX ? z0 : z1;
	if (const GameObjBlueprint* corner = StampdownPlan::wallSetPiece(client->gameSet.get(), stampdownBlueprint, " Corner Out Foundation"))
		add(corner, cx, cz, quarters(cornerQ));
	else
		add(stampdownBlueprint, cx, cz, firstTurn);
	for (int j = 1; j <= n2; j++)
		add(stampdownBlueprint, alongX ? cx : cx + j * sx, alongX ? cz + j * sz : cz, secondTurn);
	return line;
}

Vector3 ClientInterface::stampdownOrientation() const
{
	return StampdownPlan::quarterTurn(Vector3(0.0f, stampdownQuarter * 1.5707964f, 0.0f));
}

void ClientInterface::drawStampdownRefusal()
{
	if (stampdownRefusal.empty())
		return;
	static std::unique_ptr<BitmapFont> font;
	static bool tried = false;
	if (!tried) {
		tried = true;
		const char* dir = "Fonts\\Drop_Shadow_White";
		std::unique_ptr<std::vector<std::string>> files(ListFiles(dir));
		if (files)
			for (const std::string& f : *files)
				if (!font && f.size() > 5 && StrCICompare(std::string_view(f).substr(f.size() - 5), ".font") == 0) {
					auto candidate = std::make_unique<BitmapFont>();
					if (candidate->load(gfx, std::string(dir) + "\\" + f))
						font = std::move(candidate);
				}
	}
	ImDrawList* dl = HudLayer();
	const float s = g_uiScale;
	const float textW = font ? font->measure(stampdownRefusal) * s : ImGui::CalcTextSize(stampdownRefusal.c_str()).x;
	const float textH = font ? font->height * s : ImGui::GetFontSize();
	const float padX = 3.0f * s, padY = 4.0f * s;
	float x = g_mouseX + 4.0f * s, y = g_mouseY + 30.0f * s;
	const float w = textW + 2 * padX, h = textH + 2 * padY;
	x = std::clamp(x, 0.0f, std::max(0.0f, g_windowWidth - w));
	y = std::clamp(y, 0.0f, std::max(0.0f, g_windowHeight - h));
	dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(140, 8, 8, 255));
	dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(228, 96, 96, 255), 0.0f, 0, std::max(1.0f, std::round(s)));
	if (font)
		font->draw(dl, std::round(x + padX), std::round(y + padY), stampdownRefusal, 0xFFFFFFFF, s);
	else
		dl->AddText(ImVec2(x + padX, y + padY), IM_COL32(255, 255, 255, 255), stampdownRefusal.c_str());
}

// The camera stays between a little above the ground under it and a high ceiling (for an
// overview of the map); the pitch limit is applied where the camera turns.
void ClientInterface::applyCameraLimits()
{
	if (!client->terrain)
		return;
	Vector3& pos = client->camera.position;
	const float ground = client->terrain->getHeight(pos.x, pos.z);
	pos.y = std::max(pos.y, ground + g_renderSettings.minHeightAboveGround);
	pos.y = std::min(pos.y, std::max(g_renderSettings.maxHeight, ground + g_renderSettings.minHeightAboveGround));
}

// ImGui::Combo with translated items
static bool TrCombo(const char* label, int* chosen, const std::string* items, int count)
{
	return ImGui::Combo(label, chosen, [](void* data, int i) { return ((const std::string*)data)[i].c_str(); }, (void*)items, count);
}

// Temporary settings window (F10) for trying the render and camera settings while playing.
// "Save" writes them to wkconfig.json; the renderer section only applies after a restart.
void ClientInterface::drawSettingsWindow(bool* open)
{
	RenderSettings& s = g_renderSettings;
	ImGui::SetNextWindowSize(ImVec2(560, 0), ImGuiCond_FirstUseEver);
	if (!ImGui::Begin(TrId("dev.settings-temporary-f10", "Settings (temporary, F10)").c_str(), open)) {
		ImGui::End();
		return;
	}
	if (ImGui::CollapsingHeader(TrId("dev.view-and-fog", "View and fog").c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
		ImGui::Checkbox(TrId("dev.view-distance-whole-map", "View distance: whole map").c_str(), &s.farClipWholeMap);
		ImGui::BeginDisabled(s.farClipWholeMap);
		ImGui::SliderFloat(TrId("dev.view-distance-sets-the-fog", "View distance (sets the fog)").c_str(), &s.farClip, 100.0f, 50000.0f, "%.0f", ImGuiSliderFlags_Logarithmic);
		ImGui::EndDisabled();
		ImGui::TextDisabled("%s", Tr("dev.the-originals-far-clip-350-options-slider-280", "The original's far_clip: 350 (options slider 280-1000)").c_str());
		ImGui::Checkbox(TrId("dev.fog-off", "Fog off").c_str(), &s.fogOff);
		ImGui::BeginDisabled(s.fogOff);
		ImGui::Checkbox(TrId("dev.own-fog-distances", "Own fog distances").c_str(), &s.fogCustom);
		if (s.fogCustom) {
			const float viewDistance = client->camera.farDist;
			ImGui::SliderFloat(TrId("dev.fog-near", "Fog near").c_str(), &s.fogNear, 0.0f, 50000.0f, "%.0f", ImGuiSliderFlags_Logarithmic);
			ImGui::SliderFloat(TrId("dev.fog-far-opaque", "Fog far (opaque)").c_str(), &s.fogFar, 1.0f, 50000.0f, "%.0f", ImGuiSliderFlags_Logarithmic);
			s.fogNear = std::min(s.fogNear, s.fogFar);
			if (s.fogFar > viewDistance)
				ImGui::TextDisabled("%s", Tr("dev.fog-far-capped", "Fog far is capped at the view distance ({metres})", { { "metres", LocalNumber(viewDistance, 0) } }).c_str());
		}
		else {
			// (the weather haze makes the fog in a game with day and night or seasons: writeFogBuffer)
			ImGui::BeginDisabled(s.airFog && g_environment.air.on);
			ImGui::SliderFloat(TrId("dev.fog-start-of-fog-end", "Fog start (of fog end)").c_str(), &s.fogStart, 0.0f, 0.99f, "%.2f");
			ImGui::EndDisabled();
		}
		ImGui::EndDisabled();
		ImGui::Checkbox(TrId("dev.map-edge-fog", "Map-edge fog").c_str(), &s.edgeFog);
		ImGui::TextDisabled("%s", Tr("dev.the-sliders-apply-to-long-views-fog-off-own-fog", "The sliders apply to long views (fog off, own fog, whole map, view distance > 525);\nwith the original fog the edge fog is gentle (0 to 0.95) to keep the distant mountains").c_str());
		ImGui::BeginDisabled(!s.edgeFog);
		ImGui::SliderFloat(TrId("dev.edge-fog-starts-of-edge-band", "Edge fog starts (of edge band)").c_str(), &s.edgeFogStart, -1.0f, 0.95f, "%.2f");
		ImGui::SliderFloat(TrId("dev.edge-fog-opaque-at-of-edge-band", "Edge fog opaque at (of edge band)").c_str(), &s.edgeFogOpaque, 0.0f, 0.95f, "%.2f");
		s.edgeFogStart = std::min(s.edgeFogStart, s.edgeFogOpaque);
		ImGui::TextDisabled("%s", Tr("dev.band-from-the-playable-areas-edge-0-to-the-map", "Band from the playable area's edge (0) to the map mesh's edge (1); below 0 is inside the playable area").c_str());
		ImGui::EndDisabled();
		ImGui::Checkbox(TrId("dev.own-fog-colour", "Own fog colour").c_str(), &s.fogColourOverride);
		ImGui::BeginDisabled(!s.fogColourOverride);
		ImGui::ColorEdit3(TrId("dev.fog-colour", "Fog colour").c_str(), s.fogColour);
		ImGui::EndDisabled();
		ImGui::SliderFloat(TrId("dev.field-of-view-vertical", "Field of view (vertical)").c_str(), &s.fovYDegrees, 20.0f, 100.0f, "%.1f\xC2\xB0");
	}
	if (ImGui::CollapsingHeader(TrId("dev.picture", "Picture").c_str())) {
		ImGui::SliderFloat(TrId("dev.exposure", "Exposure").c_str(), &s.exposure, 0.25f, 4.0f, "%.2f", ImGuiSliderFlags_Logarithmic);
		ImGui::SliderFloat(TrId("dev.brightness", "Brightness").c_str(), &s.brightness, -0.5f, 0.5f, "%.2f");
		ImGui::SliderFloat(TrId("dev.contrast", "Contrast").c_str(), &s.contrast, 0.25f, 2.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.saturation", "Saturation").c_str(), &s.saturation, 0.0f, 2.0f, "%.2f");
		ImGui::Checkbox(TrId("dev.hdr-look", "HDR look").c_str(), &s.hdrLook);
		ImGui::BeginDisabled(!s.hdrLook);
		ImGui::SliderFloat(TrId("dev.vibrance", "Vibrance").c_str(), &s.vibrance, 0.0f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.filmic-contrast", "Filmic contrast").c_str(), &s.filmicContrast, 0.0f, 2.0f, "%.2f");
		ImGui::Checkbox(TrId("dev.eye-adaptation", "Eye adaptation").c_str(), &s.eyeAdaptation);
		ImGui::EndDisabled();
		// the picture's tuning in the composite (RenderSettings::lookTemperature ... filmGrain)
		ImGui::SliderFloat(TrId("dev.colour-temperature-cool-warm", "Colour temperature (cool - warm)").c_str(), &s.lookTemperature, -1.0f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.tint-green-magenta", "Tint (green - magenta)").c_str(), &s.lookTint, -1.0f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.shadows", "Shadows").c_str(), &s.lookShadows, -1.0f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.midtones", "Midtones").c_str(), &s.lookMidtones, -1.0f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.highlights", "Highlights").c_str(), &s.lookHighlights, -1.0f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.vignette", "Vignette").c_str(), &s.vignette, 0.0f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.film-grain", "Film grain").c_str(), &s.filmGrain, 0.0f, 1.0f, "%.2f");
		if (ImGui::Button(TrId("dev.reset-picture", "Reset picture").c_str()))
			s.resetPicture();
		ImGui::TextDisabled("%s", Tr("dev.applies-to-the-3d-scene-not-the-hud", "Applies to the 3D scene, not the HUD").c_str());
	}
	// (grouped as the Options menu's graphics pages, MenuOptions.cpp)
	if (ImGui::CollapsingHeader(TrId("dev.sky-and-clouds", "Sky and clouds").c_str())) {
		ImGui::Checkbox(TrId("dev.sky", "Sky").c_str(), &s.sky);
		{
			const std::string cloudLevels[] = { Tr("dev.original-scrolling-map", "Original (scrolling map)"), Tr("dev.moving-cloud-shadows", "Moving cloud shadows"), Tr("dev.light-shafts", "+ light shafts"), Tr("dev.volumetric-clouds-in-the-sky", "+ volumetric clouds in the sky") };
			TrCombo(TrId("dev.clouds", "Clouds").c_str(), &s.dynamicClouds, cloudLevels, 4);
			const std::string skyModels[] = { Tr("dev.normal", "Normal"), Tr("dev.physical-earths-shadow-ozone-sunset-haze", "Physical (earth's shadow, ozone, sunset haze)") };
			ImGui::BeginDisabled(!s.sky || s.dynamicClouds < 3);
			TrCombo(TrId("dev.sky-model-volumetric-clouds-sky", "Sky model (volumetric clouds' sky)").c_str(), &s.skyModel, skyModels, 2);
			ImGui::EndDisabled();
			const std::string cloudQualities[] = { Tr("dev.low-quarter-size", "Low (quarter size)"), Tr("dev.medium-half-size", "Medium (half size)"), Tr("dev.high-full-size", "High (full size)"), Tr("dev.ultra-full-size-finer", "Ultra (full size, finer)") };
			TrCombo(TrId("dev.volumetric-cloud-quality", "Volumetric cloud quality").c_str(), &s.cloudQuality, cloudQualities, 4);
			const std::string cloudDetails[] = { Tr("dev.low-one-density", "Low (one density)"), Tr("dev.medium-varying-density", "Medium (varying density)"), Tr("dev.high-billows-cumulonimbus", "High (+ billows, cumulonimbus)"), Tr("dev.very-high-self-shadowed-billows-more-steps", "Very high (+ self-shadowed billows, more steps)"), Tr("dev.ultra-multiple-scattering-by-density", "Ultra (+ multiple scattering by density)") };
			TrCombo(TrId("dev.cloud-detail", "Cloud detail").c_str(), &s.cloudDetail, cloudDetails, 5);
			ImGui::BeginDisabled(s.cloudQuality < 2);
			ImGui::Checkbox(TrId("dev.cloud-reuse", "Reuse clouds between frames (High, Ultra)").c_str(), &s.cloudReuse);
			ImGui::EndDisabled();
		}
		ImGui::Checkbox(TrId("dev.cloud-shadows", "Cloud shadows").c_str(), &s.cloudShadows);
		ImGui::SliderFloat(TrId("dev.light-shafts-2", "Light shafts").c_str(), &s.lightShaftStrength, 0.0f, 4.0f, "%.2f");
		{
			const std::string cloudWeathers[] = { Tr("dev.by-the-cloud-cover", "By the cloud cover"), Tr("dev.clear", "Clear"), Tr("dev.cloudy", "Cloudy"), Tr("dev.rain", "Rain"), Tr("dev.heavy-rain", "Heavy rain"), Tr("dev.thunderstorm", "Thunderstorm"), Tr("dev.fog", "Fog"), Tr("dev.snow", "Snow"), Tr("dev.blizzard", "Blizzard"), Tr("dev.heatwave", "Heatwave"), Tr("dev.drought", "Drought") };
			// (outside a game only: in one, its settings set the clouds)
			ImGui::BeginDisabled(g_environment.active || g_environment.skyWeather >= 0);
			TrCombo(TrId("dev.cloud-weather", "Cloud weather").c_str(), &s.cloudWeather, cloudWeathers, 11);
			ImGui::SliderFloat(TrId("dev.cloud-cover", "Cloud cover").c_str(), &s.cloudCover, 0.0f, 1.0f, "%.2f");
			ImGui::EndDisabled();
		}
		{
			const std::string weatherLevels[] = { Tr("dev.low", "Low"), Tr("dev.medium-snow-on-roofs-and-models", "Medium (snow on roofs and models)"), Tr("dev.high-footprints", "High (footprints)"), Tr("dev.ultra", "Ultra") };
			TrCombo(TrId("dev.weather-and-season-effects", "Weather and season effects").c_str(), &s.weatherEffects, weatherLevels, 4);
			const std::string wetLevels[] = { Tr("dev.off-only-darker", "Off (only darker)"), Tr("dev.low-glossy", "Low (glossy)"), Tr("dev.high-glossy-puddles", "High (glossy, puddles)") };
			TrCombo(TrId("dev.wet-surfaces-in-rain", "Wet surfaces in rain").c_str(), &s.wetSurfaces, wetLevels, 3);
		}
	}
	if (ImGui::CollapsingHeader(TrId("dev.lights-and-shadows", "Lights and shadows").c_str())) {
		ImGui::SeparatorText(Tr("dev.shadows", "Shadows").c_str());
		ImGui::Checkbox(TrId("dev.static-shadows-buildings-trees", "Static shadows (buildings, trees)").c_str(), &s.staticShadows);
		ImGui::BeginDisabled(!s.staticShadows);
		ImGui::Checkbox(TrId("dev.ray-traced-shadows-buildings-trees-units-needs", "Ray-traced shadows (buildings, trees, units; needs DXR 1.1)").c_str(), &s.rtShadows);
		ImGui::SliderFloat(TrId("dev.light-in-static-shadows", "Light in static shadows").c_str(), &s.staticShadowLight, 0.0f, 1.0f, "%.3f");
		{
			const std::string levels[] = { Tr("dev.original-4-x-4-per-tile", "Original (4 x 4 per tile)"), Tr("dev.high-8-x-8", "High (8 x 8)"), Tr("dev.very-high-16-x-16", "Very high (16 x 16)") };
			int level = s.shadowResolution == 4 ? 2 : s.shadowResolution == 2 ? 1 : 0;
			if (TrCombo(TrId("dev.static-shadow-detail", "Static shadow detail").c_str(), &level, levels, 3))
				s.shadowResolution = level == 2 ? 4 : level == 1 ? 2 : 1;
		}
		ImGui::Checkbox(TrId("dev.wall-shadows", "Wall shadows").c_str(), &s.wallShadows);
		ImGui::EndDisabled();
		ImGui::Checkbox(TrId("dev.character-shadows", "Character shadows").c_str(), &s.characterShadows);
		ImGui::Checkbox(TrId("dev.real-character-shadows-shadow-map", "Real character shadows (shadow map)").c_str(), &s.realCharacterShadows);
		ImGui::Checkbox(TrId("dev.contact-shadows-where-feet-fences-and-walls", "Contact shadows (where feet, fences and walls meet the ground)").c_str(), &s.contactShadows);
		ImGui::Checkbox(TrId("dev.tree-ground-shadows-the-trees-beyond-the-shadow", "Tree ground shadows (the trees beyond the shadow map: soft patches at their feet and away from the sun)").c_str(), &s.treeGroundShadows);
		ImGui::SeparatorText(Tr("dev.light", "Light").c_str());
		ImGui::Checkbox(TrId("dev.light-from-the-sky-sky-occlusion-bounce", "Light from the sky (sky occlusion, bounce)").c_str(), &s.skyGI);
		{
			const std::string giLevels[] = { Tr("dev.off", "Off"), Tr("dev.low-buildings-one-bounce", "Low (buildings, one bounce)"), Tr("dev.high-units-too-two-bounces", "High (units too, two bounces)"), Tr("dev.ultra-high-light-from-the-glowing-texels", "Ultra (High, light from the glowing texels)") };
			ImGui::BeginDisabled(!s.skyGI);
			TrCombo(TrId("dev.bounced-light-dynamic-gi", "Bounced light (dynamic GI)").c_str(), &s.dynamicGI, giLevels, 4);
			ImGui::SliderFloat(TrId("dev.bounced-light-strength", "Bounced light strength").c_str(), &s.dynamicGIStrength, 0.0f, 3.0f, "%.2f");
			ImGui::BeginDisabled(s.dynamicGI < 3);
			ImGui::SliderFloat(TrId("dev.window-light-strength-ultra", "Window light strength (Ultra)").c_str(), &s.emissiveLightStrength, 0.0f, 3.0f, "%.2f");
			ImGui::EndDisabled();
			ImGui::EndDisabled();
			ImGui::SliderFloat(TrId("dev.night-light-distance", "Night light distance").c_str(), &s.nightLightDistance, 100.0f, 600.0f, "%.0f");
			ImGui::Checkbox(TrId("dev.weather-haze-air-fog", "Weather haze (air fog)").c_str(), &s.airFog);
			ImGui::BeginDisabled(!s.airFog);
			ImGui::Checkbox(TrId("dev.fog-banks-kinds-of-fog", "Fog banks (kinds of fog)").c_str(), &s.fogMap);
			ImGui::EndDisabled();
		}
		ImGui::Checkbox(TrId("dev.fires-light-their-surroundings", "Fires light their surroundings").c_str(), &s.fireLights);
		{
			const std::string fireLevels[] = { Tr("dev.original-the-sprites", "Original (the sprites)"), Tr("dev.low-procedural-flames", "Low (procedural flames)"), Tr("dev.high-finer-flames-glow-flicker-smoke-shimmer", "High (finer flames, glow, flicker, smoke, shimmer)") };
			TrCombo(TrId("dev.fire", "Fire").c_str(), &s.fireQuality, fireLevels, 3);
		}
		ImGui::Checkbox(TrId("dev.ambient-occlusion", "Ambient occlusion").c_str(), &s.ssao);
		ImGui::BeginDisabled(!s.ssao);
		ImGui::SliderFloat(TrId("dev.ao-radius", "AO radius").c_str(), &s.ssaoRadius, 0.5f, 10.0f, "%.1f");
		ImGui::SliderFloat(TrId("dev.ao-strength", "AO strength").c_str(), &s.ssaoStrength, 0.0f, 1.0f, "%.2f");
		ImGui::EndDisabled();
	}
	if (ImGui::CollapsingHeader(TrId("dev.water", "Water").c_str())) {
		{
			const std::string waterLevels[RenderSettings::WATER_LEVELS] = { Tr("dev.original-two-drifting-texture-layers", "Original (two drifting texture layers)"), Tr("dev.off-plain-colour", "Off (plain colour)"),
				Tr("dev.very-low-bump-mapped-ripples", "Very low (bump-mapped ripples)"), Tr("dev.low", "Low"), Tr("dev.medium", "Medium"), Tr("dev.high-tessellated-waves", "High (tessellated waves)"), Tr("dev.very-high", "Very high"), Tr("dev.ultra", "Ultra") };
			TrCombo(TrId("dev.water", "Water").c_str(), &s.waterQuality, waterLevels, RenderSettings::WATER_LEVELS);
		}
		ImGui::Checkbox(TrId("dev.rivers-flow-downstream", "Rivers flow downstream").c_str(), &s.waterFlow);
		ImGui::Checkbox(TrId("dev.screen-space-water-reflections-water-low-or", "Screen-space water reflections (water Low or better)").c_str(), &s.ssReflections);
		ImGui::Checkbox(TrId("dev.ray-traced-water-reflections-needs-dxr-1-1", "Ray-traced water reflections (needs DXR 1.1, water Low or better)").c_str(), &s.rtReflections);
		ImGui::Checkbox(TrId("dev.clouds-in-the-water-volumetric-clouds-water-low", "Clouds in the water (volumetric clouds, water Low or better)").c_str(), &s.cloudReflections);
	}
	if (ImGui::CollapsingHeader(TrId("dev.terrain-and-grass", "Terrain and grass").c_str())) {
		{
			const std::string tessLevels[] = { Tr("dev.off", "Off"), Tr("dev.low-4-per-tile-edge", "Low (4 per tile edge)"), Tr("dev.medium-8", "Medium (8)"), Tr("dev.high-16", "High (16)") };
			TrCombo(TrId("dev.terrain-tessellation", "Terrain tessellation").c_str(), &s.terrainTessellation, tessLevels, 4);
			const std::string extendLevels[] = { Tr("dev.off", "Off"), Tr("dev.near-64-tiles-beyond-the-edge", "Near (64 tiles beyond the edge)"), Tr("dev.far-to-about-3-6-km", "Far (to about 3.6 km)"), Tr("dev.horizon-to-about-30-km", "Horizon (to about 30 km)") };
			TrCombo(TrId("dev.extend-map-not-in-the-editor", "Extend map (not in the editor)").c_str(), &s.extendMap, extendLevels, 4);
			const std::string extendDetails[] = { Tr("dev.low", "Low"), Tr("dev.medium", "Medium"), Tr("dev.high", "High"), Tr("dev.ultra-slower-to-build", "Ultra (slower to build)") };
			ImGui::BeginDisabled(s.extendMap < 2);
			TrCombo(TrId("dev.extend-map-detail-far-land", "Extend map detail (far land)").c_str(), &s.extendMapDetail, extendDetails, 4);
			ImGui::Checkbox(TrId("dev.far-land-shadows-soft-terrain-shadows-a-little", "Far land shadows (soft terrain shadows, a little longer to build)").c_str(), &s.extendMapShadows);
			ImGui::Checkbox(TrId("dev.far-land-textures-the-grounds-pictures-ever", "Far land textures (the ground's pictures, ever coarser into the distance)").c_str(), &s.farLandTextures);
			ImGui::Checkbox(TrId("dev.far-land-trees-the-far-woods-as-pictures-of-the", "Far land trees (the far woods as pictures of the level's trees)").c_str(), &s.farLandTrees);
			ImGui::Checkbox(TrId("dev.far-land-tree-shadows-soft-patches-at-their", "Far land tree shadows (soft patches at their feet and away from the sun)").c_str(), &s.farLandTreeShadows);
			ImGui::EndDisabled();
			// (built anew only on Apply: it takes seconds)
			const bool pending = s.extendMap != s.appliedExtendMap || s.extendMapDetail != s.appliedExtendMapDetail
				|| s.extendMapShadows != s.appliedExtendMapShadows;
			ImGui::BeginDisabled(!pending);
			if (ImGui::Button(TrId("dev.apply-extend-map", "Apply Extend map").c_str()))
				s.applyExtendMap();
			ImGui::EndDisabled();
		}
		ImGui::Checkbox(TrId("dev.terrain-bump-mapping", "Terrain bump mapping").c_str(), &s.bumpMapping);
		{
			// (where an override pack has <texture>_height maps; costly: the ground fills the screen)
			const std::string pomLevels[] = { Tr("dev.off", "Off"), Tr("dev.low", "Low"), Tr("dev.medium", "Medium"), Tr("dev.high", "High") };
			TrCombo(TrId("dev.parallax-occlusion-mapping-terrain", "Parallax occlusion mapping (terrain)").c_str(), &s.pomTerrain, pomLevels, 4);
		}
		ImGui::BeginDisabled(s.pomTerrain == 0);
		ImGui::SliderFloat(TrId("dev.parallax-depth-terrain", "Parallax depth (terrain)").c_str(), &s.pomTerrainDepth, 0.0f, 4.0f, "%.2fx");
		ImGui::EndDisabled();
		ImGui::Checkbox(TrId("dev.terrain-lit-as-the-original-light-kept-at-least", "Terrain lit as the original (light kept at least 1/3 up)").c_str(), &s.terrainOriginalLight);
		ImGui::SliderFloat(TrId("dev.ground-fresnel-sky-sheen-at-grazing-angles-0-off", "Ground Fresnel (sky sheen at grazing angles; 0 off)").c_str(), &s.terrainFresnel, 0.0f, 1.0f);
		{
			const std::string windTreeLevels[] = { Tr("dev.off", "Off"), Tr("dev.sway", "Sway"), Tr("dev.sway-and-leaves", "Sway and leaves") };
			TrCombo(TrId("dev.trees-in-the-wind", "Trees in the wind").c_str(), &s.windTrees, windTreeLevels, 3);
		}
		ImGui::Checkbox(TrId("dev.light-through-leaves-and-skin-subsurface", "Light through leaves and skin (subsurface scattering)").c_str(), &s.leafScattering);
		ImGui::Checkbox(TrId("dev.grass", "Grass").c_str(), &s.grass);
		{
			const std::string grassWindLevels[] = { Tr("dev.off", "Off"), Tr("dev.waves", "Waves"), Tr("dev.field-shelter-gust-cells-swirl", "Field (shelter, gust cells, swirl)") };
			TrCombo(TrId("dev.grass-in-the-wind", "Grass in the wind").c_str(), &s.grassWind, grassWindLevels, 3);
		}
		ImGui::BeginDisabled(!s.grass);
		ImGui::SliderFloat(TrId("dev.grass-density-blades-per-m", "Grass density (blades per m²)").c_str(), &s.grassDensity, 0.0f, 24.0f, "%.1f");
		ImGui::SliderFloat(TrId("dev.grass-height", "Grass height").c_str(), &s.grassHeight, 0.2f, 3.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.grass-distance", "Grass distance").c_str(), &s.grassDistance, 10.0f, 250.0f, "%.0f");
		ImGui::EndDisabled();
	}
	if (ImGui::CollapsingHeader(TrId("dev.models", "Models").c_str())) {
		ImGui::Checkbox(TrId("dev.models-lit-per-pixel-with-highlights", "Models lit per pixel, with highlights").c_str(), &s.modelLighting);
		ImGui::BeginDisabled(!s.modelLighting);
		ImGui::SliderFloat(TrId("dev.model-highlight-strength", "Model highlight strength").c_str(), &s.modelSpecular, 0.0f, 3.0f, "%.2f");
		{
			const std::string reflLevels[] = { Tr("dev.low-sky-and-ground", "Low (sky and ground)"), Tr("dev.high-screen-space", "High (screen-space)"), Tr("dev.ultra-screen-space-ray-traced-needs-dxr-1-1", "Ultra (screen-space + ray-traced, needs DXR 1.1)") };
			TrCombo(TrId("dev.reflections-on-buildings-and-units", "Reflections on buildings and units").c_str(), &s.modelReflections, reflLevels, 3);
		}
		ImGui::SliderFloat(TrId("dev.model-detail-from-textures", "Model detail from textures").c_str(), &s.modelDetailNormals, 0.0f, 8.0f, "%.1f");
		{
			const std::string pomLevels[] = { Tr("dev.off", "Off"), Tr("dev.low", "Low"), Tr("dev.high", "High") };
			TrCombo(TrId("dev.parallax-occlusion-mapping-models", "Parallax occlusion mapping (models)").c_str(), &s.pomModels, pomLevels, 3);
		}
		ImGui::BeginDisabled(s.pomModels == 0);
		ImGui::SliderFloat(TrId("dev.parallax-depth-models", "Parallax depth (models)").c_str(), &s.pomModelsDepth, 0.0f, 4.0f, "%.2fx");
		ImGui::EndDisabled();
		ImGui::Checkbox(TrId("dev.sky-light-on-models", "Sky light on models").c_str(), &s.skyLight);
		ImGui::EndDisabled();
		ImGui::SliderFloat(TrId("dev.model-ambient", "Model ambient").c_str(), &s.meshAmbient, 0.0f, 1.0f, "%.3f");
		ImGui::SliderFloat(TrId("dev.model-sun-factor", "Model sun factor").c_str(), &s.meshDiffuse, 0.0f, 1.5f, "%.3f");
	}
	if (ImGui::CollapsingHeader(TrId("dev.anti-aliasing-and-post-effects", "Anti-aliasing and post effects").c_str())) {
		{
			const std::string aaLevels[] = { Tr("dev.off", "Off"), "FXAA", "TAA", "FSR 3.1" };
			TrCombo(TrId("dev.anti-aliasing", "Anti-aliasing").c_str(), &s.antiAliasing, aaLevels, 4);
		}
		ImGui::SliderInt(TrId("dev.anisotropic-filtering-next-map", "Anisotropic filtering (next map)").c_str(), &s.anisotropy, 1, 16);
		ImGui::Checkbox(TrId("dev.bloom", "Bloom").c_str(), &s.bloom);
		ImGui::BeginDisabled(!s.bloom);
		ImGui::SliderFloat(TrId("dev.bloom-threshold", "Bloom threshold").c_str(), &s.bloomThreshold, 0.3f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.bloom-intensity", "Bloom intensity").c_str(), &s.bloomIntensity, 0.0f, 1.5f, "%.2f");
		ImGui::EndDisabled();
		ImGui::SliderFloat(TrId("dev.camera-motion-blur", "Camera motion blur").c_str(), &s.motionBlur, 0.0f, 1.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.tilt-shift", "Tilt-shift").c_str(), &s.tiltShift, 0.0f, 1.0f, "%.2f");
	}
	if (ImGui::CollapsingHeader(TrId("dev.camera", "Camera").c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
		ImGui::SliderFloat(TrId("dev.movement-speed", "Movement speed").c_str(), &s.scrollSpeed, 0.1f, 5.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.wheel-speed", "Wheel speed").c_str(), &s.wheelSpeed, 0.25f, 4.0f, "%.2f");
		ImGui::SliderFloat(TrId("dev.shift-scroll-factor", "Shift scroll factor").c_str(), &s.shiftScrollFactor, 1.0f, 10.0f, "%.1f");
		ImGui::SliderFloat(TrId("dev.mouse-look-sensitivity", "Mouse look sensitivity").c_str(), &s.mouseLookSensitivity, 0.001f, 0.05f, "%.3f");
		ImGui::SliderFloat(TrId("dev.lowest-height-above-ground", "Lowest height above ground").c_str(), &s.minHeightAboveGround, 0.5f, 50.0f, "%.1f");
		ImGui::SliderFloat(TrId("dev.highest-camera-height", "Highest camera height").c_str(), &s.maxHeight, 100.0f, 3000.0f, "%.0f");
	}
	if (ImGui::CollapsingHeader(TrId("dev.renderer-after-a-restart", "Renderer (after a restart)").c_str())) {
		static const char* backends[] = { "d3d12", "vulkan" };
		std::string backend = g_settings.value<std::string>("diligentBackend", "d3d12");
		int backendIndex = backend == "vulkan" ? 1 : 0;
		if (ImGui::Combo(TrId("dev.backend", "Backend").c_str(), &backendIndex, backends, 2))
			g_settings["diligentBackend"] = backends[backendIndex];
		bool enhanced = g_settings.value<bool>("enhancedGraphics", false);
		if (ImGui::Checkbox(TrId("dev.enhanced-graphics", "Enhanced graphics").c_str(), &enhanced))
			g_settings["enhancedGraphics"] = enhanced;
		bool vsync = g_settings.value<bool>("vsync", true);
		if (ImGui::Checkbox(TrId("dev.vsync", "VSync").c_str(), &vsync))
			g_settings["vsync"] = vsync;
		bool validation = g_settings.value<bool>("gfxValidation", false);
		if (ImGui::Checkbox(TrId("dev.graphics-validation-debug", "Graphics validation (debug)").c_str(), &validation))
			g_settings["gfxValidation"] = validation;
		int size[2] = { g_settings.value<int>("windowWidth", 1280), g_settings.value<int>("windowHeight", 720) };
		if (ImGui::InputInt2(TrId("dev.window-size", "Window size").c_str(), size)) {
			g_settings["windowWidth"] = size[0];
			g_settings["windowHeight"] = size[1];
		}
	}
	ImGui::Checkbox(TrId("dev.show-fps-counter", "Show FPS counter").c_str(), &s.showFps);
	ImGui::Separator();
	if (ImGui::Button(TrId("dev.save-to-wkconfig-json", "Save to wkconfig.json").c_str()))
		s.save();
	ImGui::SameLine();
	if (ImGui::Button(TrId("dev.original-values", "Original values").c_str()))
		s = RenderSettings();
	ImGui::SameLine();
	if (ImGui::Button(TrId("dev.reload-saved", "Reload saved").c_str()))
		s.load();
	ImGui::End();
}

// wkbai's swimming (the river currents): the water's surface over a place, its tile's water (and
// the flooded land's, while a flood is up: FindFloodLand's tiles, as drawn) raised by the
// weather's rise; NAN where there is no water
static float SwimSurface(Client* client, const Vector3& at)
{
	const Terrain* t = client->terrain;
	if (!t)
		return NAN;
	const int tx = (int)std::floor(at.x / 5.0f), tz = (int)std::floor(at.z / 5.0f);
	const float rise = client->environmentActive ? client->environment.waterRise : 0.0f;
	static const Terrain* of = nullptr;
	static std::unordered_map<int64_t, std::pair<float, float>> flood;
	static std::vector<float> scale; // (FloodRiseScale: none at the open sea)
	if (of != t) {
		of = t;
		flood.clear();
		scale = FloodRiseScale(t);
		for (const FloodLand& f : FindFloodLand(t))
			flood[(int64_t)f.z << 32 | (uint32_t)f.x] = { f.water, f.riseScale };
	}
	if (const auto* tile = t->getPlayableTile(tx, tz); tile && tile->fullOfWater) {
		const size_t i = (size_t)(tz + (int)t->edge) * t->width + tx + (int)t->edge;
		return tile->waterLevel + rise * (i < scale.size() ? scale[i] : 1.0f);
	}
	if (rise <= 0.05f)
		return NAN;
	auto it = flood.find((int64_t)tz << 32 | (uint32_t)tx);
	return it != flood.end() ? it->second.first + rise * it->second.second : NAN;
}

// SHEAR_MODEL: a world-space shear that keeps the model upright but lifts each vertex by the
// ground's slope under the object, so that wall segments follow the terrain as one band. The
// slope comes from the ground heights at the ends of the model's bounding box along its own
// axes; the longer axis also sets the height, so that neighbouring segments meet at their ends.
// The ground's height where the terrain is drawn: the tessellated terrain's smooth surface, or
// the game's own heights
// The game set's snowy fir (the "Snowy Tree", Coniferous Snow\Pine01, which no map of the original
// game uses) is the winter look of the fir Pine04: the same height, outline and build (crossed
// upright cards and flat layers). For a model of Pine04 (its mesh or its swaying animation): that
// snowy fir; null for every other model.
static Model* SnowyFirModel(ModelCache& cache, Model* model)
{
	static std::unordered_map<Model*, Model*> known;
	if (!model)
		return nullptr;
	auto it = known.find(model);
	if (it != known.end())
		return it->second;
	std::string file;
	if (auto* s = dynamic_cast<StaticModel*>(model)) file = s->fileName;
	else if (auto* a = dynamic_cast<AnimatedModel*>(model)) file = a->fileName;
	for (char& c : file)
		c = c == '/' ? '\\' : (char)std::tolower((unsigned char)c);
	Model* snowy = file.find("trees\\coniferous\\pine04\\") != std::string::npos
		? cache.getModel("Warrior Kings Game Set\\Resources\\Trees\\Coniferous Snow\\Pine01\\DEFAULT.MESH3") : nullptr;
	known[model] = snowy;
	return snowy;
}

static float VisualGroundHeight(const Terrain* terrain, float x, float z)
{
	return g_terrainTessellationActive ? terrain->getSmoothHeight(x, z) : terrain->getHeight(x, z);
}

static Matrix GetShearToGroundMatrix(const Terrain* terrain, Model* model, const Matrix& world, const Vector3& position)
{
	const auto [low, high] = model->interpolateBoundingBox(0);
	const Vector3 centre = (low + high) * 0.5f;
	struct AxisSlope { Vector3 dir; float slope, length, midHeight; };
	auto axisSlope = [&](const Vector3& a, const Vector3& b) {
		const Vector3 wa = a.transform(world), wb = b.transform(world);
		Vector3 d(wb.x - wa.x, 0.0f, wb.z - wa.z);
		const float len = d.len2xz();
		const float ha = VisualGroundHeight(terrain, wa.x, wa.z), hb = VisualGroundHeight(terrain, wb.x, wb.z);
		return AxisSlope{ len > 1e-3f ? d / len : Vector3(0, 0, 0), len > 1e-3f ? (hb - ha) / len : 0.0f, len, (ha + hb) * 0.5f };
	};
	const AxisSlope ax = axisSlope(Vector3(low.x, 0, centre.z), Vector3(high.x, 0, centre.z));
	const AxisSlope az = axisSlope(Vector3(centre.x, 0, low.z), Vector3(centre.x, 0, high.z));
	// Ground gradient (the two axes are perpendicular in the ground plane)
	const float gx = ax.dir.x * ax.slope + az.dir.x * az.slope;
	const float gz = ax.dir.z * ax.slope + az.dir.z * az.slope;
	const float dy = (ax.length >= az.length ? ax.midHeight : az.midHeight) - position.y;
	// Row vectors: y' = y + gx * (x - px) + gz * (z - pz) + dy
	Matrix shear = Matrix::getIdentity();
	shear.m[0][1] = gx;
	shear.m[2][1] = gz;
	shear.m[3][1] = dy - gx * position.x - gz * position.z;
	return shear;
}

void ClientInterface::prewarmLevel()
{
	ZoneScopedN("Prewarm level");
	const bool newLevel = prewarmedLevel != client->getLevel();
	if (newLevel)
		prewarmedModels.clear();
	prewarmedLevel = client->getLevel();
	prewarmCountdown = 60;
	if (!client->getLevel() || !sceneRenderer)
		return;
	const uint64_t start = SDL_GetTicks();
	std::vector<Model*> models;
	auto collect = [&](ClientGameObject* obj, const auto& self) -> void {
		for (const auto& [type, children] : obj->children)
			for (CommonGameObject* child : children)
				self((ClientGameObject*)child, self);
		if (!obj->blueprint)
			return;
		// The animation it plays now and the default one, all variants
		if (const auto* appear = obj->blueprint->getAppearance(obj->subtype, obj->appearance)) {
			for (int index : { obj->animationIndex, 0 }) {
				auto it = appear->animations.find(index);
				if (it != appear->animations.end())
					for (Model* m : it->second)
						if (m && prewarmedModels.insert(m).second)
							models.push_back(m);
			}
		}
	};
	collect(client->getLevel(), collect);
	// When the game starts, besides: every building, character and missile the game set has, all
	// their appearances and animations (a building placed, a unit trained, an arrow shot for the
	// first time loaded its mesh and textures then, a stall in the game). Files missing (game-set
	// entries no map uses) are left out: loading them stops the game.
	const bool starting = newLevel && client->gameSet && g_settings.value<bool>("prewarmAllBlueprints", true);
	size_t fromLevel = models.size();
	if (starting) {
		auto meshExists = [](const std::string& file) {
			if (FileExists(file.c_str()))
				return true;
			const std::string base = file.substr(0, file.find_last_of('.'));
			return FileExists((base + ".glb").c_str()) || FileExists((base + ".gltf").c_str());
		};
		auto loadable = [&](Model* m) {
			if (auto* anim = dynamic_cast<AnimatedModel*>(m)) {
				if (!anim->ready && !(anim->madeFrom ? FileExists(anim->madeFrom->fileName.c_str()) : FileExists(anim->fileName.c_str())))
					return false;
				StaticModel* mesh = anim->getStaticModel();
				return mesh && (mesh->ready || mesh->generator || meshExists(mesh->fileName));
			}
			auto* mesh = (StaticModel*)m;
			return mesh->ready || mesh->generator || meshExists(mesh->fileName);
		};
		// ("prewarmClasses": which, a bit per GAMEOBJCLASS_; all three about 5 s on 12 cores and 0.7 GB of
		// the GPU's memory with the game set's 2500 models, the buildings alone 2 s)
		static const int classMask = g_settings.value<int>("prewarmClasses",
			(1 << Tags::GAMEOBJCLASS_BUILDING) | (1 << Tags::GAMEOBJCLASS_CHARACTER) | (1 << Tags::GAMEOBJCLASS_MISSILE));
		for (int cls : { Tags::GAMEOBJCLASS_BUILDING, Tags::GAMEOBJCLASS_CHARACTER, Tags::GAMEOBJCLASS_MISSILE })
			if (classMask & (1 << cls))
			for (size_t b = 0; b < client->gameSet->objBlueprints[cls].size(); b++) {
				const GameObjBlueprint& bp = client->gameSet->objBlueprints[cls][b];
				for (const auto& [subId, subtype] : bp.subtypes)
					for (const auto& [appId, appear] : subtype.appearances)
						for (const auto& [index, variants] : appear.animations)
							for (Model* m : variants)
								if (m && prewarmedModels.insert(m).second && loadable(m))
									models.push_back(m);
			}
	}
	// the files and textures here, then the GPU's buffers (the animations baked on all cores)
	const uint64_t t0 = SDL_GetTicksNS();
	// (the loading screen: a step each, counted per model)
	if (newLevel)
		LoadingEnterStep(LOADING_MODELS);
	for (size_t i = 0; i < models.size(); i++) {
		models[i]->prepare();
		if (StaticModel* sm = models[i]->getStaticModel())
			sm->prepare();
		if (newLevel)
			LoadingCount(i + 1, models.size());
	}
	const uint64_t t1 = SDL_GetTicksNS();
	if (newLevel)
		LoadingEnterStep(LOADING_TEXTURES);
	// (the level's own models' textures on the GPU at once when the game starts, the game set's
	// others into RAM, to the GPU when drawn or from the renderer's background queue: the GPU
	// memory budget; the objects that appear later (a building's new state) the same as those:
	// uploaded at once there, they stalled the frame for up to a second and a half, the HD play test)
	for (size_t i = 0; i < models.size(); i++) {
		scene->prewarm(models[i], newLevel && i < fromLevel);
		if (newLevel)
			LoadingCount(i + 1, models.size());
	}
	const uint64_t t2 = SDL_GetTicksNS();
	if (newLevel)
		LoadingEnterStep(LOADING_GPU_BUFFERS);
	sceneRenderer->prewarm(models);
	const uint64_t t3 = SDL_GetTicksNS();
	const uint64_t tFiles = t1 - t0, tTex = t2 - t1, tGpu = t3 - t2;
	if (!models.empty())
		printf("Prewarmed %zu models (%zu of the game set's besides the level's) in %llu ms (files %llu, textures %llu, GPU %llu)\n", models.size(),
			models.size() - fromLevel, (unsigned long long)(SDL_GetTicks() - start),
			(unsigned long long)(tFiles / 1000000), (unsigned long long)(tTex / 1000000), (unsigned long long)(tGpu / 1000000));
}

bool ClientInterface::showsEveryone() const
{
	return replayMode || client->spectator || client->ownOutcome() != 0;
}

bool ClientInterface::fogOfWarOn() const
{
	// not in the map editor, nor for an observer without a player
	// only the game option decides it: the lobby's Clear Fog Of War on, none (Client::clearFogOfWar)
	// and once the player's game is over (won or lost, still in the game: it watches, everything
	// shown; Client::finishedPlayers)
	return !client->clearFogOfWar && !editorOn && !replayMode && !client->spectator && client->clientPlayer && client->getLevel()
		&& !client->ownOutcome();
}

// The loading screen, measured on the original (1920 x 1080, from the screen's centre): the
// player's row 138 above it, name at -227 (in the player's colour), "stage/8" at +73, the bar from +130 to +225 (14 high,
// dark red, filling bright red); "Words of Wisdom" 38 below, over a dark box from -260 to +260,
// 50 to 230 below, with one of the FRONT_END_TIP_n texts. wkbai's bar is LoadingProgress's: the
// percentage where the original has the stage, and under the rows what is being done (the step,
// the shader or file, a count such as "Loading the models  812 / 2549").
void ClientInterface::drawLoadingScreen(bool countFrame)
{
	// (the map editor shows none: no loading frames for it either)
	if (editorOn)
		LoadingAbort();
	if (loadingDone || editorOn)
		return;
	if (loadingScreenIndex == 0) {
		std::random_device rd;
		loadingScreenIndex = (int)(rd() % 9) + 1;
		// a tip that the language file has (it numbers them 1-45 with gaps)
		for (int tries = 0; tries < 50 && !loadingTip; tries++) {
			const int n = (int)(rd() % 45) + 1;
			const std::string key = "FRONT_END_TIP_" + std::to_string(n);
			if (lang.getText(key) != key)
				loadingTip = n;
		}
	}
	// (the local server's state not read while its thread loads the game: the loading frames
	// are drawn meanwhile)
	const int loadingStep = LoadingGet().step;
	const bool serverLoading = client->localServer && loadingStep >= 0 && loadingStep < LOADING_TERRAIN;
	const Server* srv = client->localServer && !serverLoading ? Server::instance : nullptr;
	int stage = 1;
	if (serverLoading) stage = loadingStep == LOADING_GAME_SET ? 1 : 2;
	else if (srv && !srv->gameSet) stage = 1;
	else if (srv && !srv->terrain) stage = 2;
	else if (srv && !srv->getLevel()) stage = 3;
	else if (!client->gameSet) stage = 4;
	else if (!client->terrain) stage = 5;
	else if (!client->getLevel()) stage = 6;
	else if (framesWithLevel < 10) stage = 7;
	else stage = 8;
	// the game frames with the level, the last step (LoadingProgress's "Starting the game")
	// Then, in a multiplayer game, the loading screen stays until every player has loaded (the
	// host's clock stands until then: Server::waitForLoads), this one at 100%
	static constexpr int FIRST_FRAMES = 30;
	const bool ownLoadDone = framesWithLevel >= FIRST_FRAMES;
	if (countFrame && client->getLevel() && client->terrain && !ownLoadDone) {
		if (++framesWithLevel >= FIRST_FRAMES) {
			LoadingFinish();
			client->sendLoadingStage(100);
			loadingPercentSent = 100;
		}
		else {
			LoadingEnterStep(LOADING_FIRST_FRAMES);
			if (framesWithLevel == 1)
				LoadingDetail("first frames");
			LoadingCount(framesWithLevel, FIRST_FRAMES);
		}
	}
	const bool waitingForOthers = framesWithLevel >= FIRST_FRAMES && client->loadingRows.size() > 1 && client->loadingWaitForOthers;
	if (framesWithLevel >= FIRST_FRAMES && !waitingForOthers) {
		if (loadingWaitStarted)
			printf("Loading: waited %llu ms for the other players\n", (unsigned long long)(SDL_GetTicks() - loadingWaitStarted));
		loadingDone = true;
		return;
	}
	if (waitingForOthers && !loadingWaitStarted) {
		loadingWaitStarted = SDL_GetTicks();
		printf("Loading: loaded, waiting for the other players\n");
	}
	// (the original's eight stages, for the test screenshot's moment)
	loadingStage = stage;
	// how far it is (LoadingProgress: what the load does and the last load's times), to the
	// other players as a percentage (100 once loaded)
	LoadingView view = LoadingGet();
	if (waitingForOthers)
		view.label = Tr("loading.waiting-for-others", "Waiting for the other players");
	const float progress = waitingForOthers ? 1.0f : view.step >= 0 ? view.progress : std::clamp((stage - 1) / 8.0f, 0.0f, 1.0f);
	const int percent = waitingForOthers ? 100 : std::clamp((int)(progress * 100.0f), 0, 99);
	if (percent != loadingPercentSent) {
		loadingPercentSent = percent;
		client->sendLoadingStage(percent);
	}

	ImDrawList* dl = ImGui::GetForegroundDrawList();
	const ImVec2 size = ImGui::GetIO().DisplaySize;
	const std::string bg = "Interface\\Loading Screen " + std::to_string(loadingScreenIndex) + ".TGA";
	if (texture tex = uiTexCache.getTexture(bg.c_str(), false))
		dl->AddImage(tex, ImVec2(0, 0), size);
	else
		dl->AddRectFilled(ImVec2(0, 0), size, IM_COL32(0, 0, 0, 255));
	const float cx = size.x * 0.5f, cy = size.y * 0.5f;
	auto outlined = [dl](ImVec2 p, ImU32 colour, const std::string& text) {
		for (const ImVec2 d : { ImVec2(-1, 0), ImVec2(1, 0), ImVec2(0, -1), ImVec2(0, 1) })
			dl->AddText(ImVec2(p.x + d.x, p.y + d.y), IM_COL32(0, 0, 0, 220), text.c_str());
		dl->AddText(p, colour, text.c_str());
	};
	// the player's row, the name in the player's colour: the client's player once its level is in,
	// before that the local server's player for client 0
	const CommonGameObject* player = client->clientPlayer.get();
	if (!player && srv && srv->getLevel() && !srv->clientPlayerObjects.empty())
		player = srv->clientPlayerObjects[0].get();
	const std::string name = g_settings.value("playerName", lang.getText("DEFAULT_PLAYER_PROFILE"));
	const int colour = player ? player->color : 1;
	// (wkbai: the percentage where the original has "stage/8")
	auto row = [&](float y, int rowColour, const std::string& rowName, int rowPercent, float rowProgress) {
		outlined(ImVec2(cx - 227, y), playerColors[(rowColour >= 0 && rowColour < 9) ? rowColour : 1], rowName);
		outlined(ImVec2(cx + 73, y), IM_COL32(232, 214, 176, 255), std::to_string(rowPercent) + "%");
		dl->AddRectFilled(ImVec2(cx + 130, y + 2), ImVec2(cx + 225, y + 16), IM_COL32(96, 0, 0, 255));
		dl->AddRectFilled(ImVec2(cx + 130, y + 2), ImVec2(cx + 130 + 95 * rowProgress, y + 16), IM_COL32(210, 0, 0, 255));
	};
	// a multiplayer game: a row per human player, as the server reports them, 22 px apart: this
	// client's on top (its own progress), then the others' as they reported it; else this
	// player's alone
	// (more than six rows start higher, above the tip)
	const int rowCount = std::max<int>(1, (int)client->loadingRows.size());
	float y = cy - 140 - 22.0f * std::max(0, rowCount - 6);
	int ownColour = colour;
	if (!player)
		for (const Client::LoadingRow& r : client->loadingRows)
			if (r.own)
				ownColour = r.colour; // (as the server knows it, before the client's player is in)
	row(y, ownColour, name, percent, progress);
	y += 22;
	if (client->loadingRows.size() > 1)
		for (const Client::LoadingRow& r : client->loadingRows)
			if (!r.own) {
				row(y, r.colour, r.name, std::clamp(r.stage, 0, 100), std::clamp(r.stage / 100.0f, 0.0f, 1.0f));
				y += 22;
			}
	// what this computer is doing (wkbai's): the step, its detail or count, under the rows
	if (!view.label.empty()) {
		dl->PushClipRect(ImVec2(cx - 230, y - 2), ImVec2(cx + 228, y + 20), true);
		outlined(ImVec2(cx - 227, y), IM_COL32(232, 214, 176, 255), view.label);
		dl->PopClipRect();
	}
	// the tip
	if (loadingTip) {
		const std::string title = lang.getText("FRONT_END_TITLE_TIP_OF_THE_DAY");
		outlined(ImVec2(cx - ImGui::CalcTextSize(title.c_str()).x * 0.5f, cy + 30), IM_COL32(232, 214, 176, 255), title);
		dl->AddRectFilled(ImVec2(cx - 260, cy + 50), ImVec2(cx + 260, cy + 230), IM_COL32(0, 0, 0, 110));
		const std::string tip = lang.getText("FRONT_END_TIP_" + std::to_string(loadingTip));
		dl->AddText(nullptr, 0.0f, ImVec2(cx - 254, cy + 56), IM_COL32(235, 235, 235, 255), tip.c_str(), nullptr, 508.0f);
	}
}

// A frame with the loading screen alone, between the game's frames: LoadingProgress's pump (the
// terrain renderer, the shaders and the models made on the main thread) and the frames while the
// local server loads (QuickStartMenu)
void ClientInterface::loadingFrame()
{
	ZoneScopedN("Loading frame");
	if (!languageLoaded) {
		lang.load("Languages\\Language.txt");
		languageLoaded = true;
	}
	// the other players' progress as it came, though this client reads no messages meanwhile
	client->peekLoadingRows();
	ImGuiImpl_NewFrame();
	// (as a frame without a level: no post-processing)
	if (auto* postGfx = dynamic_cast<DiligentGfx*>(gfx))
		postGfx->BeginPostProcessing(false, UseEnhancedRenderers(gfx));
	gfx->ClearFrame(true, true, 0);
	gfx->BeginDrawing();
	drawLoadingScreen(false);
	gfx->InitImGuiDrawing();
	ImGuiImpl_Render(gfx);
	loadingScreenshots();
	gfx->EndDrawing();
	HandleWindow();
}

// Test runs: "benchmark": { ..., "loadingScreenshot": "<path>.bmp", "loadingScreenshots": [percent, ...] }
// saves <path>_<percent>.bmp once the bar is past each of those percentages
void ClientInterface::loadingScreenshots()
{
	if (!BenchmarkEnabled())
		return;
	const nlohmann::json& bench = g_settings["benchmark"];
	if (!bench.is_object() || !bench.contains("loadingScreenshots") || !bench["loadingScreenshots"].is_array())
		return;
	const nlohmann::json& list = bench["loadingScreenshots"];
	const std::string base = bench.value("loadingScreenshot", std::string());
	// (and <path>_wait.bmp a second into the wait for the other players)
	static bool waitShot = false;
	if (!base.empty() && !waitShot && !loadingDone && loadingWaitStarted && SDL_GetTicks() - loadingWaitStarted > 1000) {
		waitShot = true;
		const size_t dot = base.rfind('.');
		const std::string path = dot == std::string::npos ? base + "_wait" : base.substr(0, dot) + "_wait" + base.substr(dot);
		printf("Loading screenshot %s (waiting for the other players): %s\n", path.c_str(), gfx->SaveScreenshot(path.c_str()) ? "saved" : "failed");
	}
	if (base.empty() || loadingShotsTaken >= list.size())
		return;
	const LoadingView view = LoadingGet();
	if (view.step < 0 || view.progress * 100.0f < list[loadingShotsTaken].get<float>())
		return;
	const int at = list[loadingShotsTaken].get<int>();
	loadingShotsTaken++;
	const size_t dot = base.rfind('.');
	const std::string path = dot == std::string::npos ? base + "_" + std::to_string(at)
		: base.substr(0, dot) + "_" + std::to_string(at) + base.substr(dot);
	printf("Loading screenshot %s at %.1f%%, %.0f ms (%s): %s\n", path.c_str(), view.progress * 100.0f, view.elapsedMs,
		view.label.c_str(), gfx->SaveScreenshot(path.c_str()) ? "saved" : "failed");
	fflush(stdout);
}

// The level's models made before its first frame, with the loading screen moving (LoadingTick
// draws loading frames between the pieces; in the frame it could draw none): the models'
// renderer and its shaders, then the game set's models, their textures and GPU buffers
// (prewarmLevel)
void ClientInterface::prepareLevelBeforeFrame()
{
	static const bool prewarm = g_settings.value<bool>("prewarmModels", true);
	if (!prewarm || loadingDone || editorOn || !client->getLevel() || !client->terrain || !client->gameSet
		|| prewarmedLevel == client->getLevel())
		return;
	ZoneScopedN("Level preparation");
	// Test runs: "benchmark": { ..., "loadingDelayMs": n } a slower computer (the other players
	// wait for this one)
	if (BenchmarkEnabled())
		if (const int delay = g_settings["benchmark"].value("loadingDelayMs", 0); delay > 0) {
			LoadingDetail("test delay");
			const uint64_t until = SDL_GetTicks() + (uint64_t)delay;
			while (SDL_GetTicks() < until) {
				SDL_Delay(10);
				LoadingTick();
			}
		}
	LoadingEnterStep(LOADING_MODEL_SHADERS);
	if (!scene)
		scene = new Scene(gfx, &client->gameSet->modelCache);
	if (!sceneRenderer) {
		if (UseEnhancedRenderers(gfx))
			sceneRenderer = new DiligentEnhancedSceneRenderer(gfx, scene, &client->camera);
		else
			sceneRenderer = new DefaultSceneRenderer(gfx, scene, &client->camera);
	}
	prewarmLevel();
	LoadingEnterStep(LOADING_FIRST_FRAMES);
	// the post-processing's shaders, if the frames will use it (as in iter: the effects or the fog
	// of war on)
	if (auto* dgfx = dynamic_cast<DiligentGfx*>(gfx)) {
		const bool effects = UseEnhancedRenderers(gfx) && (g_renderSettings.ssao || g_renderSettings.bloom
			|| g_renderSettings.antiAliasing > 0 || g_renderSettings.upscaling > 0);
		if (effects || fogOfWarOn()) {
			LoadingDetail("post-processing");
			dgfx->PreparePostProcessing();
		}
	}
	// the first frame next: it sets up the ray tracing's shaders and buffers (in the frame: no
	// loading frames meanwhile)
	LoadingDetail("ray tracing and the first frame");
}

// wkbai's unit history: a unit's age as the panel shows it (the user): with the seasons on,
// 25 + the game years since its birth (a year: four seasons); with only the day and night, the
// days; else m:ss (h:mm:ss past an hour). "" for an untracked unit.
std::string UnitAgeText(Client* client, uint32_t id)
{
	auto it = client->unitInfo.find(id);
	if (it == client->unitInfo.end())
		return std::string();
	const float age = std::max(0.0f, (float)client->timeManager.currentTime - it->second.birth);
	const EnvironmentSettings& env = client->environmentSettings;
	// (a save from before the history: born at the game's start, its age the game's; no
	// "since loading", the user's wish)
	if (client->environmentActive && env.seasons && env.seasonLengthMin > 0) {
		const int years = (int)(age / (4.0f * env.seasonLengthMin * 60.0f));
		return Tr("panel.age", "Age {age}", { { "age", std::to_string(25 + years) } });
	}
	else if (client->environmentActive && env.dayNight && env.dayLengthMin > 0) {
		const int days = (int)(age / (env.dayLengthMin * 60.0f));
		return days == 0 ? Tr("panel.age.lessthanaday", "less than a day") : TrN("panel.age.days", "{n} day", "{n} days", (uint64_t)days);
	}
	char text[64];
	const int s = (int)age;
	if (s >= 3600)
		snprintf(text, sizeof(text), "%d:%02d:%02d", s / 3600, (s / 60) % 60, s % 60);
	else
		snprintf(text, sizeof(text), "%d:%02d", s / 60, s % 60);
	return Tr("panel.age", "Age {age}", { { "age", std::string(text) } });
}

// "9 kills", and a unit's type on its own as the player's language calls it ("Speerkämpfer")
static std::string KillsText(int kills) { return TrN("panel.kills", "{n} kill", "{n} kills", (uint64_t)std::max(0, kills)); }
static std::string UnitTypeText(const std::string& type)
{
	return ChronicleNarrator::capital(ChronicleNarrator::typeName(type, 1));
}

void ClientInterface::drawUnitHistoryOverlay()
{
	ImDrawList* dl = ImGui::GetBackgroundDrawList();
	auto toScreen = [this](const Vector3& p, bool& inFront) {
		const Vector3 t = p.transformScreenCoords(client->camera.sceneMatrix);
		inFront = t.z > -1.0f && t.z < 1.0f;
		return ImVec2((t.x + 1) * 0.5f * g_windowWidth / g_uiScale, (1 - t.y) * 0.5f * g_windowHeight / g_uiScale);
	};
	// the heroes' names over their heads, in their player's colour, fading out from 120 to 220 m
	if (g_settings.value("showHeroNames", true)) {
		for (const HeroLabel& label : heroLabels) {
			auto it = client->unitInfo.find(label.id);
			ClientGameObject* obj = client->findObject(label.id);
			if (it == client->unitInfo.end() || !obj)
				continue;
			const float dist = (label.top - client->camera.position).len3();
			const float alpha = std::clamp((220.0f - dist) / 100.0f, 0.0f, 1.0f);
			if (alpha <= 0.0f)
				continue;
			bool inFront = false;
			const ImVec2 at = toScreen(label.top + Vector3(0.0f, 0.3f, 0.0f), inFront);
			if (!inFront)
				continue;
			const CommonGameObject* player = obj->getPlayer();
			const int c = player ? player->color : 0;
			// the player's colour lightened a third towards white: dark blue was hard to read on grass
			const ImU32 pc = playerColors[(c >= 0 && c < 9) ? c : 0];
			auto lighten = [](ImU32 v) { return (v + (255 - v) / 3) & 255; };
			const ImU32 colour = lighten(pc & 255) | (lighten((pc >> 8) & 255) << 8) | (lighten((pc >> 16) & 255) << 16) | ((ImU32)(alpha * 255.0f) << 24);
			const std::string name = ChronicleNarrator::unitName(it->second.name);
			const ImVec2 size = ImGui::CalcTextSize(name.c_str());
			const ImVec2 p(at.x - size.x * 0.5f, at.y - size.y);
			for (const ImVec2 d : { ImVec2(-1, 0), ImVec2(1, 0), ImVec2(0, -1), ImVec2(0, 1) })
				dl->AddText(ImVec2(p.x + d.x, p.y + d.y), IM_COL32(0, 0, 0, (int)(alpha * 200.0f)), name.c_str());
			dl->AddText(p, colour, name.c_str());
		}
	}
	heroLabels.clear();
	// health bars above the buildings selected or under the mouse (WK1's manual; the setting
	// "buildingHealthBars"): green to red with the hit points, over a dark frame
	if (g_settings.value("buildingHealthBars", true)) {
		std::vector<ClientGameObject*> shown;
		for (ClientGameObject* sel : selection)
			if (sel)
				shown.push_back(sel);
		if (ClientGameObject* hov = nextSelectedObject.get(); hov && std::find(shown.begin(), shown.end(), hov) == shown.end())
			shown.push_back(hov);
		// (a building's are its "Structural Integrity" items, as the selection panel shows them)
		static uint64_t itemsOf = 0; // (the serial: another game set can be made at the same address)
		static int integrity = -1, integrityCapacity = -1;
		if (itemsOf != (client->gameSet ? client->gameSet->serial : 0)) {
			itemsOf = client->gameSet ? client->gameSet->serial : 0;
			integrity = client->gameSet ? client->gameSet->items.names.getIndex("Structural Integrity") : -1;
			integrityCapacity = client->gameSet ? client->gameSet->items.names.getIndex("Structural Integrity Capacity") : -1;
		}
		for (ClientGameObject* obj : shown) {
			if (obj->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || (obj->flags & ClientGameObject::fTerminated) || integrity < 0 || integrityCapacity < 0)
				continue;
			const float capacity = obj->getItem(integrityCapacity);
			if (!(capacity > 0.0f))
				continue;
			const float f = std::clamp(obj->getItem(integrity) / capacity, 0.0f, 1.0f);
			Model* model = obj->getModel();
			if (!model)
				continue;
			const Matrix world = obj->getWorldMatrix();
			const Vector3 centre = model->getSphereCenter().transform(world);
			const float radius = model->getSphereRadius() * std::max({ obj->scale.x, obj->scale.y, obj->scale.z });
			bool inFront = false;
			const ImVec2 at = toScreen(centre + Vector3(0.0f, radius * 0.9f, 0.0f), inFront);
			if (!inFront)
				continue;
			const float w = 64.0f, h = 7.0f;
			const ImVec2 p0(at.x - w * 0.5f, at.y - h), p1(at.x + w * 0.5f, at.y);
			dl->AddRectFilled(ImVec2(p0.x - 1, p0.y - 1), ImVec2(p1.x + 1, p1.y + 1), IM_COL32(0, 0, 0, 200));
			const int r = (int)(255.0f * std::min(1.0f, 2.0f * (1.0f - f))), g = (int)(255.0f * std::min(1.0f, 2.0f * f));
			dl->AddRectFilled(p0, ImVec2(p0.x + w * f, p1.y), IM_COL32(r, g, 40, 255));
			// the peasants asleep inside (wkbai's lodging, PeasantLodging.h: in at night, the farmers
			// in winter), under the bar: a moon (the night) or a snowflake (the winter) and the count
			if (const int sleepers = client->shelteredOf(obj); sleepers > 0) {
				const std::string count = std::to_string(sleepers);
				const ImVec2 ts = ImGui::CalcTextSize(count.c_str());
				const float icon = ts.y, gap = 4.0f, padX = 5.0f, padY = 1.0f;
				const float bw = padX + icon + gap + ts.x + padX, bh = ts.y + 2.0f * padY;
				const ImVec2 b0(at.x - bw * 0.5f, p1.y + 3.0f), b1(b0.x + bw, b0.y + bh);
				const ImU32 back = IM_COL32(24, 20, 14, 255), moon = IM_COL32(245, 225, 150, 255);
				dl->AddRectFilled(b0, b1, back, bh * 0.5f);
				dl->AddRect(b0, b1, IM_COL32(200, 170, 110, 200), bh * 0.5f);
				const ImVec2 ic(b0.x + padX + icon * 0.5f, b0.y + bh * 0.5f);
				const float ir = icon * 0.42f;
				if (client->shelteredWhy & 1) {
					// (the crescent: the disc, the background's disc over it off to the side)
					dl->AddCircleFilled(ic, ir, moon, 20);
					dl->AddCircleFilled(ImVec2(ic.x + ir * 0.55f, ic.y - ir * 0.25f), ir * 0.85f, back, 20);
				}
				else {
					for (int k = 0; k < 3; k++) {
						const float a = 3.14159265f * (float)k / 3.0f + 3.14159265f * 0.5f;
						const ImVec2 d(std::cos(a) * ir, std::sin(a) * ir);
						dl->AddLine(ImVec2(ic.x - d.x, ic.y - d.y), ImVec2(ic.x + d.x, ic.y + d.y), IM_COL32(210, 235, 255, 255), 1.5f);
					}
				}
				dl->AddText(ImVec2(b0.x + padX + icon + gap, b0.y + padY), IM_COL32(235, 225, 200, 255), count.c_str());
			}
		}
	}
	// the unit under the mouse: "Guillaume le Hardi · Knight · 9 kills" (the setting
	// "showUnitNamesOnHover")
	if (g_settings.value("showUnitNamesOnHover", true) && !ImGui::GetIO().WantCaptureMouse) {
		if (ClientGameObject* obj = nextSelectedObject.get()) {
			auto it = client->unitInfo.find(obj->id);
			const bool seen = !fogOfWarOn() || fogOfWar.isSeen(obj->position) || fogOfWar.isFriendly(client, obj);
			if (it != client->unitInfo.end() && seen) {
				std::string line = (it->second.name.empty() ? std::string() : ChronicleNarrator::unitName(it->second.name) + " \xC2\xB7 ") + UnitTypeText(obj->blueprint->name);
				if (obj->kills > 0)
					line += " \xC2\xB7 " + KillsText(obj->kills);
				ImGui::SetTooltip("%s", line.c_str());
			}
		}
	}
}

// The statistics (F6) and the timeline (F7), from GameChronicle. In a game the statistics show
// this player and its allies only, and the timeline what it saw; in a replay, everyone and
// everything. A timeline entry clicked moves the camera there.
void ClientInterface::drawWindGauge()
{
	if (!client || !client->windActive || !g_settings.value("windGauge", true))
		return;
	ImGuiIO& io = ImGui::GetIO();
	const float scale = std::clamp(io.DisplaySize.y / 1080.0f, 0.7f, 2.0f);
	const float r = 34.0f * scale;
	// (its reading below kept on the screen)
	const std::string name = WindSpeedText(g_wind.speed);
	const std::string from = CompassText(WindCompass(g_wind.dir.x, g_wind.dir.z));
	const float textHalf = std::max(ImGui::CalcTextSize("WSW 30 m/s").x, ImGui::CalcTextSize(name.c_str()).x) * 0.5f;
	const ImVec2 c(io.DisplaySize.x - std::max(r, textHalf) - 14.0f * scale, 150.0f * scale);
	ImDrawList* dl = HudLayer();
	// the camera's frame on the ground: up on the screen is where it looks
	Vector3 f(client->camera.direction.x, 0.0f, client->camera.direction.z);
	f = f.sqlen2xz() > 1e-6f ? f.normal2xz() : Vector3(0, 0, 1);
	const Vector3 right(f.z, 0.0f, -f.x);
	auto screen = [&](float wx, float wz, float len) { return ImVec2(c.x + (wx * right.x + wz * right.z) * len, c.y - (wx * f.x + wz * f.z) * len); };
	dl->AddCircleFilled(c, r, IM_COL32(20, 16, 10, 170), 40);
	dl->AddCircle(c, r, IM_COL32(200, 170, 110, 220), 40, 2.0f * scale);
	// north (+z) and the other points
	const std::string points[4] = { CompassText("N"), CompassText("E"), CompassText("S"), CompassText("W") };
	const float px[4] = { 0, 1, 0, -1 }, pz[4] = { 1, 0, -1, 0 };
	for (int i = 0; i < 4; i++) {
		const ImVec2 at = screen(px[i], pz[i], r - 8.0f * scale);
		const ImVec2 size = ImGui::CalcTextSize(points[i].c_str());
		dl->AddText(ImVec2(at.x - size.x * 0.5f, at.y - size.y * 0.5f), i == 0 ? IM_COL32(255, 220, 120, 255) : IM_COL32(190, 180, 160, 200), points[i].c_str());
	}
	// the arrow: from upwind to downwind, longer and redder the stronger (with the gust now)
	const float s = g_wind.strength();
	const float len = r * (0.35f + 0.45f * std::sqrt(s));
	const ImU32 col = s < 0.25f ? IM_COL32(150, 220, 150, 255) : s < 0.55f ? IM_COL32(240, 220, 110, 255) : IM_COL32(240, 110, 80, 255);
	const ImVec2 tail = screen(-g_wind.dir.x, -g_wind.dir.z, len), head = screen(g_wind.dir.x, g_wind.dir.z, len);
	dl->AddLine(tail, head, col, 3.0f * scale);
	const ImVec2 back = screen(-g_wind.dir.x, -g_wind.dir.z, 9.0f * scale), side = screen(g_wind.dir.z, -g_wind.dir.x, 5.0f * scale);
	const ImVec2 b(back.x - c.x, back.y - c.y), sd(side.x - c.x, side.y - c.y);
	dl->AddTriangleFilled(head, ImVec2(head.x + b.x + sd.x, head.y + b.y + sd.y), ImVec2(head.x + b.x - sd.x, head.y + b.y - sd.y), col);
	// the reading below: from where, how fast (the mean), its name
	const std::string text = Tr("wind.reading", "{from} {speed} m/s", { { "from", from }, { "speed", LocalNumber(g_wind.speed, 0) } });
	ImVec2 size = ImGui::CalcTextSize(text.c_str());
	dl->AddText(ImVec2(c.x - size.x * 0.5f, c.y + r + 4.0f * scale), IM_COL32(235, 225, 200, 255), text.c_str());
	size = ImGui::CalcTextSize(name.c_str());
	dl->AddText(ImVec2(c.x - size.x * 0.5f, c.y + r + 4.0f * scale + ImGui::GetTextLineHeight()), IM_COL32(190, 180, 160, 220), name.c_str());
	// its tooltip
	const ImVec2 m = io.MousePos;
	if ((m.x - c.x) * (m.x - c.x) + (m.y - c.y) * (m.y - c.y) < r * r) {
		ImGui::BeginTooltip();
		ImGui::TextUnformatted(Tr("wind.tip", "Wind from {from} at {speed} m/s ({name}), now {now} m/s", { { "from", from },
			{ "speed", LocalNumber(g_wind.speed, 1) }, { "name", name }, { "now", LocalNumber(g_wind.now(), 1) } }).c_str());
		if (client->environmentSettings.windEffects)
			ImGui::TextUnformatted(Tr("wind.tip.effects", "Boats run faster before it and slower into it. It fans wildfires\nand chills units in the cold.").c_str());
		ImGui::TextDisabled("%s", Tr("wind.tip.hide", "Options, Interface: \"Wind gauge (direction and strength)\" to hide it").c_str());
		ImGui::EndTooltip();
	}
}

void ClientInterface::drawChronicle()
{
	// a replay shows everyone and everything; a game the player's own statistics and its allies',
	// and the events it saw (with fog of war; without, all events); once the player has won or
	// lost (still in the game), everyone and everything too
	const int outcome = client->ownOutcome();
	const bool all = showsEveryone();
	chronicle.update(client, (all || !fogOfWarOn()) ? nullptr : &fogOfWar);
	// a replay: its controls (not over the in-game menu), and its events
	if (replayMode) {
		replayView.update(client, replayServer, chronicle, playerColors);
		FrontEnd* frontEnd = FrontEnd::get();
		if (!(frontEnd && frontEnd->isOpen())) {
			replayView.drawControls(client, replayServer, gfx);
			replayView.drawLog(client, uiTexCache);
		}
	}
	// wkbai's unit history: the units that became heroes (a replay: all; a game: the player's
	// own and its allies')
	if (!client->newHeroes.empty()) {
		CommonGameObject* me = client->clientPlayer.get();
		for (uint32_t id : client->newHeroes) {
			ClientGameObject* obj = client->findObject(id);
			CommonGameObject* p = obj ? obj->getPlayer() : nullptr;
			const int allied = client->gameSet ? client->gameSet->diplomaticStatuses.names.getIndex("Allied") : -1;
			if (all || (p && me && (p == me || (allied >= 0 && client->getDiplomaticStatus(me, p) == allied))))
				replayView.announceHero(client, id, playerColors);
		}
		client->newHeroes.clear();
	}
	// heroes fallen (a replay: all; a game: the player's own and its allies')
	if (!chronicle.fallenAnnouncements.empty()) {
		CommonGameObject* me = client->clientPlayer.get();
		const int allied = client->gameSet ? client->gameSet->diplomaticStatuses.names.getIndex("Allied") : -1;
		for (const GameChronicle::FallenHero& hero : chronicle.fallenAnnouncements) {
			const uint32_t player = hero.player;
			CommonGameObject* p = client->findObject(player);
			if (all || (p && me && (p == me || (allied >= 0 && client->getDiplomaticStatus(me, p) == allied)))) {
				auto it = chronicle.playerColours.find(player);
				const int c = it != chronicle.playerColours.end() ? it->second : (p ? p->color : 0);
				replayView.announceFallen(hero, playerColors[(c >= 0 && c < 9) ? c : 0], Vector3());
			}
		}
		chronicle.fallenAnnouncements.clear();
	}
	replayView.drawAnnouncements(uiTexCache, gfx);
	const uint32_t own = client->clientPlayer ? client->clientPlayer->id : 0;
	const int alliedStatus = client->gameSet ? client->gameSet->diplomaticStatuses.names.getIndex("Allied") : -1;
	auto shownPlayer = [&](uint32_t id) {
		if (all || id == own)
			return true;
		CommonGameObject* me = client->clientPlayer.get();
		CommonGameObject* other = client->findObject(id);
		return me && other && alliedStatus >= 0 && client->getDiplomaticStatus(me, other) == alliedStatus;
	};
	auto colourOf = [&](uint32_t id) {
		auto it = chronicle.playerColours.find(id);
		const int c = it != chronicle.playerColours.end() ? it->second : 0;
		return playerColors[(c >= 0 && c < 9) ? c : 0];
	};
	auto plainNameOf = [&](uint32_t id) {
		auto it = chronicle.playerNames.find(id);
		return it != chronicle.playerNames.end() ? it->second : std::to_string(id);
	};
	auto nameOf = [&](uint32_t id) { return ChronicleNarrator::playerName(plainNameOf(id)); };
	auto clock = [](float t) {
		char buf[16];
		snprintf(buf, sizeof(buf), "%d:%02d", (int)t / 60, (int)t % 60);
		return std::string(buf);
	};
	if (statisticsOpen) {
		ImGui::SetNextWindowPos(ImVec2(20, 110), ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(720, 400), ImGuiCond_FirstUseEver);
		if (ImGui::Begin((Tr("stats.title", "Statistics (F6)") + "###Statistics (F6)").c_str(), &statisticsOpen)) {
			if (outcome != 0 && !replayMode)
				ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.4f, 1.0f), "%s", (outcome == 1 ? Tr("stats.won", "You have won: every player shown")
					: Tr("stats.lost", "You have been defeated: every player shown")).c_str());
			// (each column as wide as its heading and names need)
			if (ImGui::BeginTable("stats", 9, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) {
				for (const std::string& h : { Tr("stats.player", "Player"), Tr("stats.food", "Food"), Tr("stats.wood", "Wood"), Tr("stats.gold", "Gold"),
					Tr("stats.peasants", "Peasants"), Tr("stats.soldiers", "Soldiers"), Tr("stats.buildings", "Buildings"),
					Tr("stats.units-lost", "Units lost"), Tr("stats.buildings-lost", "Buildings lost") })
					ImGui::TableSetupColumn(h.c_str());
				ImGui::TableHeadersRow();
				for (const auto& [id, list] : chronicle.samples) {
					if (list.empty() || !shownPlayer(id))
						continue;
					const GameChronicle::Sample& s = list.back();
					ImGui::TableNextRow();
					ImGui::TableNextColumn();
					ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(colourOf(id)), "%s", nameOf(id).c_str());
					for (float v : { s.food, s.wood, s.gold, (float)s.peasants, (float)s.soldiers, (float)s.buildings, (float)s.unitsLost, (float)s.buildingsLost }) {
						ImGui::TableNextColumn();
						ImGui::Text("%.0f", v);
					}
				}
				ImGui::EndTable();
			}
			const std::string kinds[6] = { Tr("stats.food", "Food"), Tr("stats.wood", "Wood"), Tr("stats.gold", "Gold"),
				Tr("stats.peasants", "Peasants"), Tr("stats.soldiers", "Soldiers"), Tr("stats.buildings", "Buildings") };
			const char* shown[6];
			for (int i = 0; i < 6; i++)
				shown[i] = kinds[i].c_str();
			ImGui::Combo((Tr("stats.graph", "Graph") + "###Graph").c_str(), &statisticsShown, shown, 6);
			// the graph: each player's line in its colour, over the game so far
			const ImVec2 p0 = ImGui::GetCursorScreenPos();
			const ImVec2 size(std::max(ImGui::GetContentRegionAvail().x, 100.0f), std::max(ImGui::GetContentRegionAvail().y - 4.0f, 80.0f));
			ImDrawList* dl = ImGui::GetWindowDrawList();
			dl->AddRectFilled(p0, ImVec2(p0.x + size.x, p0.y + size.y), IM_COL32(0, 0, 0, 120));
			auto value = [&](const GameChronicle::Sample& s) {
				switch (statisticsShown) {
				case 0: return s.food; case 1: return s.wood; case 2: return s.gold;
				case 3: return (float)s.peasants; case 4: return (float)s.soldiers; default: return (float)s.buildings;
				}
			};
			float tMax = 1.0f, vMax = 1.0f;
			for (const auto& [id, list] : chronicle.samples)
				if (shownPlayer(id))
					for (const auto& s : list) {
						tMax = std::max(tMax, s.time);
						vMax = std::max(vMax, value(s));
					}
			for (const auto& [id, list] : chronicle.samples) {
				if (!shownPlayer(id))
					continue;
				for (size_t i = 1; i < list.size(); i++) {
					const ImVec2 a(p0.x + size.x * list[i - 1].time / tMax, p0.y + size.y * (1.0f - value(list[i - 1]) / vMax));
					const ImVec2 b(p0.x + size.x * list[i].time / tMax, p0.y + size.y * (1.0f - value(list[i]) / vMax));
					dl->AddLine(a, b, colourOf(id), 2.0f);
				}
			}
			char label[32];
			snprintf(label, sizeof(label), "%.0f", vMax);
			dl->AddText(ImVec2(p0.x + 4, p0.y + 2), IM_COL32(255, 255, 255, 200), label);
			dl->AddText(ImVec2(p0.x + size.x - 40, p0.y + size.y - 16), IM_COL32(255, 255, 255, 200), clock(tMax).c_str());
			ImGui::Dummy(size);
		}
		ImGui::End();
	}
	// the timeline's Export (interface/TimelineExport.cpp): the events the window shows, as a
	// Markdown file or a web page in the user folder's "chronicles" folder
	auto exportTimeline = [&](bool html) {
		TimelineExport::Input in;
		in.chronicle = &chronicle;
		in.all = all;
		in.viewer = nameOf(own);
		in.name = nameOf;
		in.colour = [&](uint32_t p) { return (uint32_t)colourOf(p); };
		in.context.fromSettings(client->environmentSettings, client->environmentActive);
		in.context.playerName = plainNameOf;
		return TimelineExport::write(in, html);
	};
	static std::filesystem::path exported; // the last file the Export wrote (its line under the switch)
	static bool exportFailed = false;
	// test runs: "benchmark": { ..., "timelineExport": ["md", "html"] } exports once, 200 frames in
	// ("timelineExportAt": another frame, once a replay's jump has got there)
	if (BenchmarkEnabled()) {
		static int frames = 0;
		if (++frames == g_settings.value("benchmark", nlohmann::json::object()).value("timelineExportAt", 200))
			for (const auto& f : g_settings.value("benchmark", nlohmann::json::object()).value("timelineExport", nlohmann::json::array()))
				if (f.is_string()) {
					exported = exportTimeline(f.get<std::string>() == "html");
					exportFailed = exported.empty();
					printf("TIMELINE EXPORT %s %s\n", f.get<std::string>().c_str(), exportFailed ? "FAILED" : PathToUtf8(exported).c_str());
				}
	}
	if (timelineOpen) {
		ImGui::SetNextWindowPos(ImVec2(680, 110), ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(520, 400), ImGuiCond_FirstUseEver);
		if (ImGui::Begin((Tr("timeline.title", "Timeline (F7)") + "###Timeline (F7)").c_str(), &timelineOpen)) {
			// two views of the same events: the chronicle (a historian's paragraphs, oldest first,
			// like a journal) and the statistics (the numbers, newest first)
			const bool story = g_settings.value("timelineChronicle", true);
			if (ImGui::RadioButton(Tr("timeline.chronicle", "Chronicle").c_str(), story) && !story) {
				g_settings["timelineChronicle"] = true;
				SaveSettings();
			}
			ImGui::SameLine();
			if (ImGui::RadioButton(Tr("timeline.statistics", "Statistics").c_str(), !story) && story) {
				g_settings["timelineChronicle"] = false;
				SaveSettings();
			}
			// Export (at the row's right end): the events shown, as Markdown or a web page
			const std::string exportLabel = Tr("timeline.export", "Export...");
			const float exportWidth = ImGui::CalcTextSize(exportLabel.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.0f;
			ImGui::SameLine(std::max(ImGui::GetCursorPosX(), ImGui::GetWindowContentRegionMax().x - exportWidth));
			if (ImGui::Button(exportLabel.c_str()))
				ImGui::OpenPopup("##timelineExport");
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("%s", Tr("timeline.export.tip", "Save this timeline as a file: Markdown (for forums and wikis) or a web page").c_str());
			if (ImGui::BeginPopup("##timelineExport")) {
				int format = -1;
				if (ImGui::MenuItem("Markdown (.md)"))
					format = 0;
				if (ImGui::MenuItem(Tr("timeline.export.web", "Web page (.html)").c_str()))
					format = 1;
				if (format >= 0) {
					exported = exportTimeline(format == 1);
					exportFailed = exported.empty();
				}
				ImGui::EndPopup();
			}
			if (exportFailed)
				ImGui::TextColored(ImVec4(0.9f, 0.4f, 0.35f, 1.0f), "%s", Tr("timeline.export.failed", "The file could not be written.").c_str());
			else if (!exported.empty()) {
				ImGui::TextDisabled("%s", Tr("timeline.export.saved", "Saved: {file}", { { "file", PathToUtf8(exported.filename()) } }).c_str());
				ImGui::SameLine();
				if (ImGui::SmallButton(Tr("timeline.export.open", "Open").c_str()))
					ImGui::GetPlatformIO().Platform_OpenInShellFn(ImGui::GetCurrentContext(), PathToUtf8(exported).c_str());
				ImGui::SameLine();
				if (ImGui::SmallButton(Tr("timeline.export.folder", "Folder").c_str()))
					ImGui::GetPlatformIO().Platform_OpenInShellFn(ImGui::GetCurrentContext(), PathToUtf8(exported.parent_path()).c_str());
				ImGui::SameLine();
				if (ImGui::SmallButton("x"))
					exported.clear();
			}
			ImGui::Separator();
			ImGui::BeginChild("##entries");
			ChronicleNarrator::Context storyContext;
			storyContext.fromSettings(client->environmentSettings, client->environmentActive);
			storyContext.playerName = plainNameOf;
			int shownCount = 0;
			const size_t eventCount = chronicle.events.size();
			for (size_t k = 0; k < eventCount; k++) {
				const size_t i = story ? k : eventCount - 1 - k;
				const GameChronicle::Event& e = chronicle.events[i];
				if (!all && !e.seen)
					continue;
				shownCount++;
				std::string text = clock(e.time) + "  " + ChronicleNarrator::title(e);
				if (e.size)
					text += " " + Tr("timeline.entry.size", "({n} fighters, {duration})", { { "n", std::to_string(e.size) }, { "duration", clock(e.endTime - e.time) } });
				ImGui::PushID((int)i);
				// the camera looks at a place from where it is now, as high up
				auto lookAt = [&](const Vector3& at) {
					Camera& cam = client->camera;
					const Vector3 dir = cam.direction;
					const float down = std::max(-dir.y, 0.2f);
					const float reach = (cam.position.y - at.y) / down;
					cam.position.x = at.x - dir.x * reach;
					cam.position.z = at.z - dir.z * reach;
				};
				if (!story && ImGui::Selectable(text.c_str()))
					lookAt(e.position);
				// each side: its name, how many it brought, what it lost
				for (uint32_t p : story ? std::set<uint32_t>() : e.players)
					ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(colourOf(p)), "%s", ("    " + TimelineExport::sideText(e, p, nameOf(p))).c_str());
				// wkbai's unit history: each side's top killer here, the heroes who fought here,
				// the heroes who fell here, who razed the settlement. A name is a link: one's own
				// unit alive is selected and looked at; another's alive and in sight is looked at;
				// else the event's place.
				auto mentionClicked = [&](const GameChronicle::Mention& m) {
					ClientGameObject* o = m.dead ? nullptr : (ClientGameObject*)client->findObject(m.unit);
					if (o && (o->flags & ClientGameObject::fTerminated))
						o = nullptr;
					const bool own = o && client->clientPlayer && o->getPlayer() == client->clientPlayer;
					const bool inSight = o && (own || !fogOfWarOn() || fogOfWar.tiles.empty() || fogOfWar.isSeen(o->position) || fogOfWar.isFriendly(client, o));
					if (own) {
						selection.clear();
						selection.insert(o);
					}
					lookAt(inSight ? o->position : e.position);
				};
				auto linkTip = [](const GameChronicle::Mention& m) {
					return m.dead ? Tr("timeline.link.place", "Where it happened") : Tr("timeline.link.unit", "Look at it");
				};
				auto mentionLine = [&](int kind, const ImVec4& colour) {
					std::vector<size_t> list;
					for (size_t j = 0; j < e.mentions.size(); j++)
						if (e.mentions[j].kind == kind)
							list.push_back(j);
					if (list.empty())
						return;
					ImGui::Indent(24.0f);
					ImGui::TextColored(colour, "%s:", TimelineExport::mentionLabel(kind).c_str());
					for (size_t n = 0; n < list.size(); n++) {
						const GameChronicle::Mention& m = e.mentions[list[n]];
						auto [before, after] = TimelineExport::mentionText(m, nameOf(m.player));
						const std::string name = TimelineExport::mentionName(m);
						if (n + 1 < list.size())
							after += kind == GameChronicle::MENTION_FALLEN ? ";" : ",";
						// on this line if it fits, else the next
						const float width = ImGui::CalcTextSize((before + name + after).c_str()).x;
						ImGui::SameLine();
						if (ImGui::GetContentRegionAvail().x < width)
							ImGui::NewLine();
						if (!before.empty()) {
							ImGui::TextColored(colour, "%s", before.c_str());
							ImGui::SameLine(0.0f, 0.0f);
						}
						ImGui::PushID((int)list[n]);
						if (ImGui::TextLink(name.empty() ? "?" : name.c_str()))
							mentionClicked(m);
						if (ImGui::IsItemHovered())
							ImGui::SetTooltip("%s", linkTip(m).c_str());
						ImGui::PopID();
						if (!after.empty()) {
							ImGui::SameLine(0.0f, 0.0f);
							ImGui::TextColored(colour, "%s", after.c_str());
						}
					}
					ImGui::Unindent(24.0f);
				};
				if (story) {
					// the date, the title (a link to the place), the paragraph: word by word, wrapped
					// to the window, the players in their colours, the units named as links
					if (shownCount > 1)
						ImGui::Spacing();
					ImGui::TextDisabled("%s", ChronicleNarrator::dateLine(e.time, storyContext).c_str());
					ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.93f, 0.82f, 0.55f, 1.0f));
					if (ImGui::Selectable(ChronicleNarrator::title(e).c_str()))
						lookAt(e.position);
					ImGui::PopStyleColor();
					ImGui::Indent(10.0f);
					bool lineStart = true;
					int link = 0;
					for (const ChronicleNarrator::Piece& piece : ChronicleNarrator::narrate(e, storyContext)) {
						// the words of plain text (each with its space; Chinese: characters); a name is one piece
						std::vector<std::string> tokens;
						if (piece.mention >= 0 || piece.player)
							tokens.push_back(piece.text);
						else
							for (size_t a = 0; a < piece.text.size();) {
								const size_t b = LineBreak::PartEnd(piece.text, a);
								tokens.push_back(piece.text.substr(a, b - a));
								a = b;
							}
						for (const std::string& token : tokens) {
							if (token.empty())
								continue;
							const bool blank = token.find_first_not_of(' ') == std::string::npos;
							const float width = ImGui::CalcTextSize(token.c_str()).x;
							if (!lineStart) {
								ImGui::SameLine(0.0f, 0.0f);
								if (ImGui::GetContentRegionAvail().x < width) {
									if (blank)
										continue; // no space at a line's start
									ImGui::NewLine();
								}
							}
							else if (blank)
								continue;
							lineStart = false;
							if (piece.mention >= 0 && piece.mention < (int)e.mentions.size()) {
								ImGui::PushID(link++);
								if (ImGui::TextLink(token.c_str()))
									mentionClicked(e.mentions[piece.mention]);
								if (ImGui::IsItemHovered())
									ImGui::SetTooltip("%s", linkTip(e.mentions[piece.mention]).c_str());
								ImGui::PopID();
							}
							else if (piece.player)
								ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(colourOf(piece.player)), "%s", token.c_str());
							else
								ImGui::TextUnformatted(token.c_str());
						}
					}
					ImGui::Unindent(10.0f);
				}
				else {
					mentionLine(GameChronicle::MENTION_TOP_KILLER, ImVec4(0.92f, 0.92f, 0.92f, 1.0f));
					mentionLine(GameChronicle::MENTION_RAZED_BY, ImVec4(0.9f, 0.6f, 0.3f, 1.0f));
					mentionLine(GameChronicle::MENTION_PRESENT, ImVec4(0.9f, 0.78f, 0.27f, 1.0f));
					mentionLine(GameChronicle::MENTION_FALLEN, ImVec4(0.85f, 0.45f, 0.4f, 1.0f));
				}
				ImGui::PopID();
			}
			if (!shownCount)
				ImGui::TextUnformatted((all ? Tr("timeline.empty", "Nothing has happened yet.") : Tr("timeline.empty.seen", "Nothing seen yet.")).c_str());
			// the chronicle follows its newest entry while one reads at its end
			if (story && shownCount != timelineShownCount && ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 40.0f)
				ImGui::SetScrollHereY(1.0f);
			timelineShownCount = shownCount;
			ImGui::EndChild();
		}
		ImGui::End();
	}
	drawEnvironmentDebug();
	drawFrameTimings();
}

// The frame-time window (Ctrl+F12): the whole frame on the CPU and the GPU over the last
// seconds, and per pass of the frame (GpuProfiler's scopes: their parts indented) the GPU's and
// the CPU's time, smoothed, the last frame's and the GPU's peak, each pass's share of the GPU
// frame as a bar. The GPU's times come from timestamp queries (the Diligent renderer).
void ClientInterface::drawFrameTimings()
{
	if (!frameTimingsOpen)
		return;
	ImGui::SetNextWindowPos(ImVec2(40, 110), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(640, 720), ImGuiCond_FirstUseEver);
	if (!ImGui::Begin(TrId("dev.frame-timings-ctrl-f12", "Frame timings (Ctrl+F12)").c_str(), &frameTimingsOpen)) {
		ImGui::End();
		return;
	}
	const auto& cpu = ProfilerCpuHistory();
	const auto& gpu = ProfilerGpuHistory();
	auto stats = [](const std::vector<float>& v, float& avg, float& p99, float& mx) {
		avg = p99 = mx = 0.0f;
		if (v.empty())
			return;
		std::vector<float> sorted(v);
		std::sort(sorted.begin(), sorted.end());
		double sum = 0;
		for (float f : v)
			sum += f;
		avg = (float)(sum / v.size());
		p99 = sorted[std::min(sorted.size() - 1, (size_t)(sorted.size() * 0.99))];
		mx = sorted.back();
	};
	float cAvg, cP99, cMax, gAvg, gP99, gMax;
	stats(cpu, cAvg, cP99, cMax);
	stats(gpu, gAvg, gP99, gMax);
	ImGui::TextUnformatted(Tr("dev.timings.frame", "Frame (CPU): {average} ms avg ({fps} fps), p99 {p99}, max {max}", { { "average", LocalNumber(cAvg, 2) },
		{ "fps", LocalNumber(cAvg > 0 ? 1000.0f / cAvg : 0.0f, 0) }, { "p99", LocalNumber(cP99, 2) }, { "max", LocalNumber(cMax, 2) } }).c_str());
	if (gpu.empty())
		ImGui::TextDisabled("%s", Tr("dev.gpu-no-timestamp-queries-on-this-renderer", "GPU: no timestamp queries on this renderer").c_str());
	else
		ImGui::TextUnformatted(Tr("dev.timings.gpu", "GPU (the passes): {average} ms avg, p99 {p99}, max {max}; whole frame {frame} ms", { { "average", LocalNumber(gAvg, 2) },
			{ "p99", LocalNumber(gP99, 2) }, { "max", LocalNumber(gMax, 2) }, { "frame", LocalNumber(g_gpuFrameMs, 2) } }).c_str());
	const float graphMax = std::max({ 1000.0f / 30.0f, cP99 * 1.2f, gP99 * 1.2f });
	if (!cpu.empty())
		ImGui::PlotLines("##cpu", cpu.data(), (int)cpu.size(), 0, Tr("dev.timings.cpu-graph", "CPU frame").c_str(), 0.0f, graphMax, ImVec2(-1, 60));
	if (!gpu.empty())
		ImGui::PlotLines("##gpu", gpu.data(), (int)gpu.size(), 0, Tr("dev.timings.gpu-graph", "GPU passes").c_str(), 0.0f, graphMax, ImVec2(-1, 60));
	ImGui::TextDisabled("%s", Tr("dev.timings.graphs", "Graphs from 0 to {ms} ms ({sixty} ms: 60 fps)", { { "ms", LocalNumber(graphMax, 1) }, { "sixty", LocalNumber(16.7, 1) } }).c_str());
	// whether the GPU's times still come, and what kept them when they do not
	if (!gpu.empty() || ProfilerCoverage().mostStamps) {
		const ProfilerGpuCoverage& c = ProfilerCoverage();
		std::string line = c.gap > 60 ? TrN("dev.timings.gap", "No new GPU times for {n} frame", "No new GPU times for {n} frames", c.gap)
			: TrN("dev.timings.behind", "GPU times {n} frame behind", "GPU times {n} frames behind", c.behind);
		line += "; " + TrN("dev.timings.timed", "{timed} of {n} frame timed", "{timed} of {n} frames timed", c.frames, { { "timed", std::to_string(c.timed) } });
		if (c.slotsFull)
			line += "; " + Tr("dev.timings.skipped", "skipped, the GPU too far behind: {count}", { { "count", std::to_string(c.slotsFull) } });
		if (c.failed)
			line += "; " + Tr("dev.timings.unreadable", "unreadable: {count}", { { "count", std::to_string(c.failed) } });
		if (c.untimedScopes)
			line += "; " + Tr("dev.timings.over-limit", "passes over the limit: {count}", { { "count", std::to_string(c.untimedScopes) } });
		if (c.gap > 60)
			ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.3f, 1.0f), "%s", line.c_str());
		else
			ImGui::TextDisabled("%s", line.c_str());
	}
	ImGui::Separator();
	static bool showCpu = true, hideIdle = true;
	ImGui::Checkbox(TrId("dev.cpu-times", "CPU times").c_str(), &showCpu);
	ImGui::SameLine();
	ImGui::Checkbox(TrId("dev.hide-passes-not-drawn", "Hide passes not drawn").c_str(), &hideIdle);
	const auto& entries = ProfilerEntries();
	uint64_t newest = 0;
	for (const ProfileEntry& e : entries)
		newest = std::max(newest, e.lastFrame);
	const int columns = showCpu ? 6 : 4;
	if (ImGui::BeginTable("passes", columns, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingStretchProp)) {
		ImGui::TableSetupScrollFreeze(0, 1);
		ImGui::TableSetupColumn(Tr("dev.pass", "Pass").c_str(), ImGuiTableColumnFlags_WidthStretch, 3.0f);
		ImGui::TableSetupColumn(Tr("dev.gpu-ms", "GPU ms").c_str(), ImGuiTableColumnFlags_WidthStretch, 1.0f);
		ImGui::TableSetupColumn(Tr("dev.gpu-peak", "GPU peak").c_str(), ImGuiTableColumnFlags_WidthStretch, 1.0f);
		ImGui::TableSetupColumn(Tr("dev.share", "Share").c_str(), ImGuiTableColumnFlags_WidthStretch, 2.0f);
		if (showCpu) {
			ImGui::TableSetupColumn(Tr("dev.cpu-ms", "CPU ms").c_str(), ImGuiTableColumnFlags_WidthStretch, 1.0f);
			ImGui::TableSetupColumn(Tr("dev.calls", "Calls").c_str(), ImGuiTableColumnFlags_WidthStretch, 0.7f);
		}
		ImGui::TableHeadersRow();
		// as a tree: each pass, then its parts (in the order first seen)
		std::vector<const ProfileEntry*> order;
		auto addChildren = [&](const std::string& parent, int depth, auto& self) -> void {
			for (const ProfileEntry& c : entries)
				if (c.depth == depth && (depth == 0 || (c.name.size() > parent.size() + 1 && c.name.compare(0, parent.size(), parent) == 0 && c.name[parent.size()] == '/'))) {
					order.push_back(&c);
					self(c.name, depth + 1, self);
				}
		};
		addChildren(std::string(), 0, addChildren);
		for (const ProfileEntry* ep : order) {
			const ProfileEntry& e = *ep;
			if (hideIdle && newest > e.lastFrame + 30)
				continue;
			ImGui::TableNextRow();
			ImGui::TableNextColumn();
			const size_t slash = e.name.find_last_of('/');
			ImGui::Indent(14.0f * e.depth + 0.001f);
			ImGui::TextUnformatted(PassText(slash == std::string::npos ? e.name : e.name.substr(slash + 1)).c_str());
			ImGui::Unindent(14.0f * e.depth + 0.001f);
			ImGui::TableNextColumn();
			if (gpu.empty() || (e.gpuMs < 0 && e.gpuPeak <= 0)) // (never timed: past the frame's stamps)
				ImGui::TextDisabled("-");
			else
				ImGui::Text("%.3f", e.gpuAvg);
			ImGui::TableNextColumn();
			if (!gpu.empty())
				ImGui::Text("%.3f", e.gpuPeak);
			ImGui::TableNextColumn();
			if (gAvg > 0) {
				const float share = (float)std::clamp(e.gpuAvg / gAvg, 0.0, 1.0);
				char label[16];
				snprintf(label, sizeof(label), "%.0f%%", share * 100.0f);
				ImGui::ProgressBar(share, ImVec2(-1, 0), label);
			}
			if (showCpu) {
				ImGui::TableNextColumn();
				ImGui::Text("%.3f", e.cpuAvg);
				ImGui::TableNextColumn();
				ImGui::Text("%d", e.calls);
			}
		}
		ImGui::EndTable();
	}
	ImGui::End();
}

// The environment's debug panel (F9, single player): day and night, the seasons and the weather
// set by hand. Each change goes to the server as a message (NETSRVMSG_ENVIRONMENT_DEBUG), so a
// recording replays it; the panel shows what the server last sent.
// the F2 debugger's ambience tests (AmbientAudio.cpp): tools for a click on the map (a wildfire, a
// lightning strike: the server's, so the host's with cheats), thunder from a distance, the calls,
// and what the ambience plays now. The weather, the hour and the season: the F9 panel
void ClientInterface::drawAmbienceDebug()
{
	if (!ImGui::CollapsingHeader(TrId("dev.ambience-tests", "Ambience tests").c_str()))
		return;
	ImGui::TextUnformatted(Tr("dev.click-on-the-map-right-click-or-esc-stop", "Click on the map (right click or Esc: stop):").c_str());
	const std::string tools[] = { Tr("dev.off", "Off"), Tr("dev.small-wildfire", "Small wildfire"), Tr("dev.big-wildfire-roars", "Big wildfire (roars)"), Tr("dev.lightning-strike", "Lightning strike") };
	for (int i = 0; i < 4; i++) {
		if (i)
			ImGui::SameLine();
		ImGui::RadioButton(tools[i].c_str(), &ambienceTool, i);
	}
	if (ambienceTool)
		ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.3f, 1.0f), "%s", Tr("dev.click-the-map", "{tool}: click the map", { { "tool", tools[ambienceTool] } }).c_str());
	ImGui::TextUnformatted(Tr("dev.thunder-ahead-of-the-camera-no-strike", "Thunder ahead of the camera (no strike):").c_str());
	const std::pair<std::string, float> thunders[] = { { Tr("dev.thunder.near", "{km} km (near)", { { "km", LocalNumber(0.3, 1) } }), 300.0f },
		{ Tr("dev.thunder.near", "{km} km (near)", { { "km", "1" } }), 1000.0f }, { Tr("dev.thunder.rolling", "{km} km (rolling)", { { "km", LocalNumber(2.5, 1) } }), 2500.0f },
		{ Tr("dev.thunder.rumble", "{km} km (rumble)", { { "km", "6" } }), 6000.0f } };
	for (size_t i = 0; i < std::size(thunders); i++) {
		if (i)
			ImGui::SameLine();
		if (ImGui::Button(thunders[i].first.c_str()))
			AmbientDebugThunder(thunders[i].second);
	}
	ImGui::TextUnformatted(Tr("dev.calls-near-the-cameras-focus", "Calls near the camera's focus:").c_str());
	const std::pair<std::string, const char*> calls[] = { { TrId("dev.call.gull", "Gull"), "gull" }, { TrId("dev.call.owl", "Owl"), "owl" },
		{ TrId("dev.call.wolf", "Wolf (far)"), "wolf" }, { TrId("dev.call.woodpecker", "Woodpecker"), "woodpecker" }, { TrId("dev.call.duck", "Duck"), "duck" },
		{ TrId("dev.call.sheep", "Sheep"), "sheep" }, { TrId("dev.call.crash", "Wave crash"), "crash" }, { TrId("dev.call.crackle", "Fire crackle"), "crackle" },
		{ TrId("dev.call.chop", "Chopping"), "chop" }, { TrId("dev.call.bell", "Church bell"), "bell" } };
	for (size_t i = 0; i < std::size(calls); i++) {
		if (i % 5)
			ImGui::SameLine();
		if (ImGui::Button(calls[i].first.c_str()))
			AmbientDebugCall(calls[i].second);
	}
	ImGui::Separator();
	ImGui::TextUnformatted(Tr("dev.playing-now", "Playing now:").c_str());
	ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 560.0f);
	ImGui::TextUnformatted(AmbientDebugText().c_str());
	ImGui::PopTextWrapPos();
}

void ClientInterface::drawEnvironmentDebug()
{
	if (!environmentDebugOpen || !client || !client->getLevel())
		return;
	ImGui::SetNextWindowPos(ImVec2(40, 110), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(520, 0), ImGuiCond_FirstUseEver);
	if (!ImGui::Begin(TrId("dev.environment-debug-f9", "Environment debug (F9)").c_str(), &environmentDebugOpen)) {
		ImGui::End();
		return;
	}
	const EnvironmentSettings& es = client->environmentSettings;
	const EnvironmentState& st = client->environment;
	const bool on = client->environmentActive;
	auto send = [&](const char* name, float value) { client->sendEnvironmentDebug(name, value); };
	ImGui::PushTextWrapPos(0.0f); // (the lines are longer in some languages)

	// the state now
	if (on) {
		const float hour = g_environment.dayFraction * 24.0f;
		ImGui::Text("%02d:%02d  %s (%s)  %s  %s", (int)hour, (int)((hour - (int)hour) * 60.0f), SeasonText(es.climateClass, st.season).c_str(),
			(st.severity <= 0 ? Tr("dev.gentle", "gentle") : st.severity == 1 ? Tr("dev.normal-2", "normal") : Tr("dev.harsh", "harsh")).c_str(), WeatherText(st.weather).c_str(), FormatTemperature(st.temperatureC, es.tempScale).c_str());
		ImGui::TextUnformatted(Tr("dev.env.sky", "clouds {clouds} (drawn {drawn})  rain {rain}  snowfall {snowfall}  fog {fog}", { { "clouds", LocalNumber(st.cloudCover, 2) },
			{ "drawn", LocalNumber(g_environment.weatherCover, 2) }, { "rain", LocalNumber(st.rain, 2) }, { "snowfall", LocalNumber(st.snowfall, 2) }, { "fog", LocalNumber(st.fog, 2) } }).c_str());
		ImGui::TextUnformatted(Tr("dev.env.humidity", "humidity {percent}% (the light shafts' strength)", { { "percent", LocalNumber(g_environment.humidity * 100.0f, 0) } }).c_str());
		ImGui::TextUnformatted(Tr("dev.env.ground", "wet {wet}  snow cover {snow}  ice {ice}  water {water} m", { { "wet", LocalNumber(st.wetness, 2) }, { "snow", LocalNumber(st.snowCover, 2) },
			{ "ice", LocalNumber(st.ice, 2) + (st.ice >= ICE_WALKABLE ? " " + Tr("dev.env.walkable", "(walkable)") : std::string()) }, { "water", LocalNumber(st.waterRise, 1, true) } }).c_str());
		if (st.fogKinds)
			ImGui::TextUnformatted(Tr("dev.env.fogs", "morning fog {morning}  sea fog {sea} ({reach} m inland)  hills {hills} (from {base} m)  fog's depth {depth} m",
				{ { "morning", LocalNumber(st.morningFog, 2) }, { "sea", LocalNumber(st.seaFog, 2) }, { "reach", LocalNumber(st.seaReach, 0) },
				{ "hills", LocalNumber(st.hillFog, 2) }, { "base", LocalNumber(st.cloudBase, 0) }, { "depth", LocalNumber(st.fogDepth, 0) } }).c_str());
		ImGui::TextUnformatted(Tr("dev.env.sight", "sight {sight}  ground speed {speed}  daylight {daylight}", { { "sight", LocalNumber(st.sightFactor, 2) },
			{ "speed", LocalNumber(st.speedFactor, 2) }, { "daylight", LocalNumber(g_environment.sun.daylight, 2) } }).c_str());
		{
			// the moon: its phase (the setting's, or natural), how much is lit, its light now
			const SunState& sun = g_environment.sun;
			const int named = (int)std::floor(sun.moonAge * 8.0f + 0.5f) % 8 + 1;
			ImGui::TextUnformatted(Tr("dev.env.moon", "moon: {phase}, day {day} of {month}, lit {lit}%, light {light}", { { "phase", MoonPhaseText(named) }, { "day", LocalNumber(sun.moonAge * 29.53f, 1) },
				{ "month", LocalNumber(29.5, 1) }, { "lit", LocalNumber(sun.moonLit * 100.0f, 0) }, { "light", LocalNumber(sun.moonLight, 2) } }).c_str());
			int phase = es.moonPhase;
			if (ImGui::BeginCombo(TrId("dev.moon-phase", "Moon phase").c_str(), MoonPhaseText(phase).c_str())) {
				for (int p = 0; p <= 8; p++)
					if (ImGui::Selectable((MoonPhaseText(p) + "###" + MoonPhaseName(p)).c_str(), p == phase))
						send("moonPhase", (float)p);
				ImGui::EndCombo();
			}
		}
		// how often the weather changes, and in how long it does next
		const std::string stabilities[] = { Tr("dev.frequent", "Frequent"), Tr("dev.normal", "Normal"), Tr("dev.seldom", "Seldom"), Tr("dev.random", "Random"), Tr("dev.custom", "Custom") };
		std::string stability = stabilities[std::clamp(es.weatherStability, 0, 4)];
		float lo, hi;
		if (es.changeRange(lo, hi))
			stability += " " + Tr("dev.env.minutes", "({from}-{to} min)", { { "from", std::to_string((int)(lo / 60)) }, { "to", std::to_string((int)(hi / 60)) } });
		else
			stability += " " + Tr("dev.env.by-season", "(by the season's length)");
		const float left = client->environmentWeatherEnds - st.time;
		if (!es.seasons || left > 1e20f || client->environmentWeatherHeld >= 0)
			ImGui::TextUnformatted((client->environmentWeatherHeld >= 0 ? Tr("dev.env.held", "changes: {how}  next: never (held)", { { "how", stability } })
				: Tr("dev.env.no-seasons", "changes: {how}  next: never (no seasons)", { { "how", stability } })).c_str());
		else {
			const int sec = std::max(0, (int)(left + 0.999f));
			char in[16];
			snprintf(in, sizeof(in), "%d:%02d", sec / 60, sec % 60);
			ImGui::TextUnformatted(Tr("dev.env.next", "changes: {how}  next in {time}", { { "how", stability }, { "time", in } }).c_str());
		}
		if (es.weatherStability == 4) {
			std::string types;
			for (int w = 0; w < WEATHER_CLASSIC_COUNT; w++)
				if (es.weatherAllowed(w))
					types += (types.empty() ? "" : ", ") + WeatherText(w);
			ImGui::TextWrapped("%s", (types.empty() ? Tr("dev.env.none-allowed", "allowed: none (clear)") : Tr("dev.env.allowed", "allowed: {weathers}", { { "weathers", types } })).c_str());
		}
	}
	else
		ImGui::TextUnformatted(Tr("dev.day-and-night-and-the-seasons-are-off-the-maps", "Day and night and the seasons are off: the map's own look.").c_str());
	ImGui::Separator();

	// day and night
	bool dayNight = es.dayNight;
	if (ImGui::Checkbox(TrId("dev.day-and-night", "Day and night").c_str(), &dayNight))
		send("dayNight", dayNight ? 1.0f : 0.0f);
	static int dayLength = 20;
	if (!ImGui::IsAnyItemActive())
		dayLength = es.dayLengthMin;
	ImGui::SetNextItemWidth(200);
	ImGui::SliderInt(TrId("dev.day-length-min", "Day length (min)").c_str(), &dayLength, 1, 240);
	if (ImGui::IsItemDeactivatedAfterEdit())
		send("dayLength", (float)dayLength);
	static float hour = 12.0f;
	if (!ImGui::IsAnyItemActive())
		hour = g_environment.active ? g_environment.dayFraction * 24.0f : 12.0f;
	ImGui::BeginDisabled(!es.dayNight);
	ImGui::SetNextItemWidth(200);
	ImGui::SliderFloat(TrId("dev.time-of-day-h", "Time of day (h)").c_str(), &hour, 0.0f, 24.0f, "%.2f");
	if (ImGui::IsItemDeactivatedAfterEdit())
		send("hour", hour);
	const std::pair<std::string, float> hours[] = { { TrId("dev.midnight", "Midnight"), 0.0f }, { TrId("dev.dawn", "Dawn"), 6.0f }, { TrId("dev.noon", "Noon"), 12.0f }, { TrId("dev.dusk", "Dusk"), 18.5f } };
	for (size_t i = 0; i < std::size(hours); i++) {
		if (i)
			ImGui::SameLine();
		if (ImGui::Button(hours[i].first.c_str()))
			send("hour", hours[i].second);
	}
	ImGui::EndDisabled();
	ImGui::Separator();

	// the seasons
	bool seasons = es.seasons;
	if (ImGui::Checkbox(TrId("dev.seasons-and-weather", "Seasons and weather").c_str(), &seasons))
		send("seasons", seasons ? 1.0f : 0.0f);
	static int seasonLength = 30;
	if (!ImGui::IsAnyItemActive())
		seasonLength = es.seasonLengthMin;
	ImGui::SetNextItemWidth(200);
	ImGui::SliderInt(TrId("dev.season-length-min", "Season length (min)").c_str(), &seasonLength, 1, 240);
	if (ImGui::IsItemDeactivatedAfterEdit())
		send("seasonLength", (float)seasonLength);
	ImGui::BeginDisabled(!es.seasons);
	static float season = 0.5f;
	if (!ImGui::IsAnyItemActive())
		season = g_environment.active ? g_environment.yearFraction * 4.0f : 0.5f;
	ImGui::SetNextItemWidth(200);
	ImGui::SliderFloat(TrId("dev.season-0-spring-4", "Season (0 spring - 4)").c_str(), &season, 0.0f, 3.999f, "%.2f");
	if (ImGui::IsItemDeactivatedAfterEdit())
		send("season", season);
	for (int s = 0; s < 4; s++) {
		if (s)
			ImGui::SameLine();
		if (ImGui::Button((SeasonText(es.climateClass, s) + "###" + ClimateSeasonName(es.climateClass, s)).c_str()))
			send("season", s + 0.05f); // the season's start
	}
	const std::string severities[] = { Tr("dev.gentle", "gentle"), Tr("dev.normal-2", "normal"), Tr("dev.harsh", "harsh"), Tr("dev.severity-random", "random") };
	static const char* severityNames[] = { "weatherSpring", "weatherSummer", "weatherAutumn", "weatherWinter" };
	for (int s = 0; s < 4; s++) {
		int v = std::clamp(es.severity[s], 0, 3);
		ImGui::SetNextItemWidth(90);
		if (s % 2)
			ImGui::SameLine(190);
		// (an ID of its own: the season buttons above carry the same names)
		const std::string label = SeasonText(CLIMATE_CLASSIC, s) + "###" + SeasonName(s) + " severity";
		if (TrCombo(label.c_str(), &v, severities, 4))
			send(severityNames[s], (float)v);
	}
	// the kinds of fog, and each held at a strength (-1: as the weather has it)
	bool fogKinds = es.fogKinds;
	if (ImGui::Checkbox(TrId("dev.kinds-of-fog", "Kinds of fog").c_str(), &fogKinds))
		send("fogKinds", fogKinds ? 1.0f : 0.0f);
	if (es.kindsOfFog()) {
		const std::pair<std::string, const char*> holds[] = { { TrId("dev.fog-weathers-strength", "Fog weather's strength"), "fogStrength" }, { TrId("dev.morning-fog", "Morning fog"), "fogMorning" },
			{ TrId("dev.sea-fog", "Sea fog"), "fogSea" }, { TrId("dev.cloud-on-the-hills", "Cloud on the hills"), "fogHills" } };
		const int now[] = { es.fogStrength, es.fogMorning, es.fogSea, es.fogHills };
		static int held[4] = { -1, -1, -1, -1 };
		for (int i = 0; i < 4; i++) {
			if (!ImGui::IsAnyItemActive())
				held[i] = now[i];
			ImGui::SetNextItemWidth(200);
			ImGui::SliderInt(holds[i].first.c_str(), &held[i], -1, 100, held[i] < 0 ? Tr("dev.as-the-weather", "as the weather").c_str() : "%d%%");
			if (ImGui::IsItemDeactivatedAfterEdit())
				send(holds[i].second, (float)held[i]);
		}
	}
	ImGui::EndDisabled();
	ImGui::Separator();

	// the weather: held (also without the seasons), or chosen as usual
	int held = client->environmentWeatherHeld + 1;
	std::vector<std::string> weathers = { Tr("dev.weather-auto", "Auto (as the season brings it)") };
	for (int w = 0; w < WEATHER_COUNT; w++)
		weathers.push_back(WeatherText(w));
	ImGui::BeginDisabled(!on);
	ImGui::SetNextItemWidth(220);
	if (TrCombo(TrId("dev.weather", "Weather").c_str(), &held, weathers.data(), (int)weathers.size()))
		send("weather", (float)(held - 1));
	// the weather's cloud cover: random for each spell of weather (around its kind's), or held
	// at the slider's (moving it holds it; Random lets it vary again). Saved with the game.
	static int cover = 50;
	if (!ImGui::IsAnyItemActive())
		cover = (int)std::lround(std::max(g_environment.weatherCover, 0.0f) * 100.0f);
	ImGui::BeginDisabled(!es.seasons);
	ImGui::SetNextItemWidth(200);
	ImGui::SliderInt(((es.weatherCover < 0 ? Tr("dev.cover-random", "Cloud cover (random)") : Tr("dev.cover-held", "Cloud cover (held)")) + "###cover").c_str(), &cover, 0, 100, "%d%%");
	if (ImGui::IsItemDeactivatedAfterEdit())
		send("weatherCover", (float)cover);
	ImGui::SameLine();
	ImGui::BeginDisabled(es.weatherCover < 0);
	if (ImGui::Button(TrId("dev.random", "Random").c_str()))
		send("weatherCover", -1.0f);
	ImGui::EndDisabled();
	// how uneven that cover is (banks and gaps): random for each spell, or held (100 %: the plain strength)
	static int banks = 100;
	if (!ImGui::IsAnyItemActive())
		banks = (int)std::lround(g_environment.weatherBanks * 100.0f);
	ImGui::SetNextItemWidth(200);
	ImGui::SliderInt(((es.weatherBanks < 0 ? Tr("dev.banks-random", "Cloud banks (random)") : Tr("dev.banks-held", "Cloud banks (held)")) + "###banks").c_str(), &banks, 0, 200, "%d%%");
	if (ImGui::IsItemDeactivatedAfterEdit())
		send("weatherBanks", (float)banks);
	ImGui::SameLine();
	ImGui::BeginDisabled(es.weatherBanks < 0);
	if (ImGui::Button((Tr("dev.random", "Random") + "###banks-random").c_str()))
		send("weatherBanks", -1.0f);
	ImGui::EndDisabled();
	// the low clouds' base and growth: by the air and the hour, or held
	static int cloudBase = 230, cloudGrowth = 100;
	if (!ImGui::IsAnyItemActive()) {
		cloudBase = (int)std::lround(g_environment.cloudBase);
		cloudGrowth = (int)std::lround(g_environment.cloudGrowth * 100.0f);
	}
	ImGui::SetNextItemWidth(200);
	ImGui::SliderInt(((es.weatherBase < 0 ? Tr("dev.cloud-base-air", "Cloud base (by the air)") : Tr("dev.cloud-base-held", "Cloud base (held)")) + "###base").c_str(), &cloudBase, 100, 400, Tr("unit.metres-whole", "%d m").c_str());
	if (ImGui::IsItemDeactivatedAfterEdit())
		send("weatherBase", (float)cloudBase);
	ImGui::SameLine();
	ImGui::BeginDisabled(es.weatherBase < 0);
	if (ImGui::Button((Tr("dev.by-the-air", "By the air") + "###base-air").c_str()))
		send("weatherBase", -1.0f);
	ImGui::EndDisabled();
	ImGui::SetNextItemWidth(200);
	ImGui::SliderInt(((es.weatherGrowth < 0 ? Tr("dev.cloud-growth-hour", "Cloud growth (by the hour)") : Tr("dev.cloud-growth-held", "Cloud growth (held)")) + "###growth").c_str(), &cloudGrowth, 25, 200, "%d%%");
	if (ImGui::IsItemDeactivatedAfterEdit())
		send("weatherGrowth", (float)cloudGrowth);
	ImGui::SameLine();
	ImGui::BeginDisabled(es.weatherGrowth < 0);
	if (ImGui::Button((Tr("dev.by-the-hour", "By the hour") + "###growth-hour").c_str()))
		send("weatherGrowth", -1.0f);
	ImGui::EndDisabled();
	// the weather after this spell (the climate's draw, known a spell ahead; picked here: that one
	// comes next), and the high veils that come ahead of it: by the weather to come, or held
	{
		int next = client->environmentWeatherNext + 1;
		std::vector<std::string> nexts = { Tr("dev.next-weather-open", "Not drawn yet") };
		for (int w = 0; w < WEATHER_COUNT; w++)
			nexts.push_back(WeatherText(w));
		// (not with the classic weather, climateClass 0: it draws its weather when the time comes and takes no pick)
		ImGui::BeginDisabled(client->environmentWeatherHeld >= 0 || es.climateClass == 0);
		ImGui::SetNextItemWidth(220);
		if (TrCombo(TrId("dev.next-weather", "Next weather").c_str(), &next, nexts.data(), (int)nexts.size()))
			send("weatherNext", (float)(next - 1));
		ImGui::EndDisabled();
		static int veils = 0;
		if (!ImGui::IsAnyItemActive())
			veils = (int)std::lround(g_environment.veils * 100.0f);
		ImGui::SetNextItemWidth(200);
		ImGui::SliderInt(((es.weatherVeils < 0 ? Tr("dev.veils-weather", "Veils ahead (by the next weather)") : Tr("dev.veils-held", "Veils ahead (held)")) + "###veils").c_str(), &veils, 0, 100, "%d%%");
		if (ImGui::IsItemDeactivatedAfterEdit())
			send("weatherVeils", (float)veils);
		ImGui::SameLine();
		ImGui::BeginDisabled(es.weatherVeils < 0);
		if (ImGui::Button((Tr("dev.by-the-weather", "By the weather") + "###veils-weather").c_str()))
			send("weatherVeils", -1.0f);
		ImGui::EndDisabled();
	}
	ImGui::EndDisabled();
	ImGui::EndDisabled();
	// how often it changes (custom's limits and weathers: the lobby's)
	const std::string stabilityNames[] = { Tr("dev.frequent", "Frequent"), Tr("dev.normal", "Normal"), Tr("dev.seldom", "Seldom"), Tr("dev.random", "Random"), Tr("dev.custom", "Custom") };
	int stabilityChoice = std::clamp(es.weatherStability, 0, 4);
	ImGui::BeginDisabled(!es.seasons);
	ImGui::SetNextItemWidth(120);
	if (TrCombo(TrId("dev.weather-changes", "Weather changes").c_str(), &stabilityChoice, stabilityNames, 5))
		send("weatherStability", (float)stabilityChoice);
	ImGui::EndDisabled();
	// the wind (Wind.h): the server's now and as drawn (with its gust), its settings
	{
		ImGui::Separator();
		if (client->windActive)
			ImGui::TextUnformatted(Tr("dev.env.wind", "wind from {from} at {speed} m/s ({name}), gusts {gusts}; drawn {drawn} m/s",
				{ { "from", CompassText(WindCompass(client->wind.dirX, client->wind.dirZ)) }, { "speed", LocalNumber(client->wind.speed, 1) }, { "name", WindSpeedText(client->wind.speed) },
				{ "gusts", LocalNumber(client->wind.gustiness, 2) }, { "drawn", LocalNumber(g_wind.now(), 1) } }).c_str());
		else
			ImGui::TextDisabled("%s", Tr("dev.wind-off-the-fixed-look-from-before", "wind off (the fixed look from before)").c_str());
		bool windOn = client->windActive;
		if (ImGui::Checkbox(TrId("dev.wind", "Wind").c_str(), &windOn))
			send("wind", windOn ? 1.0f : 0.0f);
		ImGui::BeginDisabled(!client->windActive);
		// (round the compass; the settings' numbers: 1-8 the main points, 9-16 between them)
		std::string froms[] = { Tr("dev.random", "Random"), "N", "NNE", "NE", "ENE", "E", "ESE", "SE", "SSE", "S", "SSW", "SW", "WSW", "W", "WNW", "NW", "NNW" };
		for (size_t k = 1; k < std::size(froms); k++)
			froms[k] = CompassText(froms[k]);
		static const int fromSetting[17] = { 0, 1, 9, 2, 10, 3, 11, 4, 12, 5, 13, 6, 14, 7, 15, 8, 16 };
		const std::string strengths[] = { Tr("dev.by-the-weather", "By the weather"), Tr("dev.wind-calm", "Calm"), Tr("dev.wind-light", "Light"), Tr("dev.wind-breeze", "Breeze"), Tr("dev.wind-strong", "Strong"), Tr("dev.wind-gale", "Gale") };
		int from = 0, strength = std::clamp(es.windStrength, 0, 5);
		for (int k = 0; k < 17; k++)
			if (fromSetting[k] == es.windFrom)
				from = k;
		ImGui::SetNextItemWidth(110);
		if (TrCombo(TrId("dev.from", "From").c_str(), &from, froms, 17))
			send("windFrom", (float)fromSetting[from]);
		ImGui::SameLine();
		ImGui::SetNextItemWidth(130);
		if (TrCombo(TrId("dev.strength", "Strength").c_str(), &strength, strengths, 6))
			send("windStrength", (float)strength);
		bool veers = es.windVeers, effects = es.windEffects;
		if (ImGui::Checkbox(TrId("dev.veers", "Veers").c_str(), &veers))
			send("windVeers", veers ? 1.0f : 0.0f);
		ImGui::SameLine();
		if (ImGui::Checkbox(TrId("dev.effects-on-the-game", "Effects on the game").c_str(), &effects))
			send("windEffects", effects ? 1.0f : 0.0f);
		ImGui::EndDisabled();
	}
	// ebb and tide (Tide.h): on and off, the open coast's range, the level now and its turns
	{
		ImGui::Separator();
		if (g_tide.on)
			ImGui::TextUnformatted(Tr("dev.env.tide", "tide {level} m ({way}), springs {springs}; high in {high} h, low in {low} h", { { "level", LocalNumber(g_tide.level[0], 2, true) },
				{ "way", g_tide.rate[0] > 0.0f ? Tr("dev.env.rising", "rising") : Tr("dev.env.falling", "falling") }, { "springs", LocalNumber(g_tide.spring, 2) },
				{ "high", LocalNumber(g_tide.nextHigh, 1) }, { "low", LocalNumber(g_tide.nextLow, 1) } }).c_str());
		else
			ImGui::TextDisabled("%s", (client->tideActive ? Tr("dev.env.no-sea", "tides on, but no open sea on this map") : Tr("dev.env.tides-off", "tides off (the sea at the map's level)")).c_str());
		bool tidesOn = client->tideActive;
		if (ImGui::Checkbox(TrId("dev.tides", "Tides").c_str(), &tidesOn))
			send("tides", tidesOn ? 1.0f : 0.0f);
		ImGui::BeginDisabled(!client->tideActive);
		ImGui::SameLine();
		// (sent once let go: each change works the tide's map out again)
		static float range = -1.0f;
		if (!ImGui::IsAnyItemActive() || range < 0.0f)
			range = es.tideRange < 0.0f ? TIDE_OPEN_RANGE : es.tideRange;
		ImGui::SetNextItemWidth(160);
		ImGui::SliderFloat(TrId("dev.open-coasts-range", "Open coast's range").c_str(), &range, 0.0f, TIDE_MOST_RANGE, Tr("unit.metres", "%.2f m").c_str());
		if (ImGui::IsItemDeactivatedAfterEdit())
			send("tideRange", range);
		ImGui::EndDisabled();
	}
	int scale = es.tempScale;
	ImGui::SetNextItemWidth(120);
	const std::string scales = Tr("temperature.celsius", "Celsius") + '\0' + Tr("temperature.fahrenheit", "Fahrenheit") + '\0' + Tr("temperature.kelvin", "Kelvin") + '\0';
	if (ImGui::Combo(TrId("dev.temperature", "Temperature").c_str(), &scale, scales.c_str()))
		send("tempScale", (float)scale);
	ImGui::TextDisabled("%s", Tr("dev.changes-are-recorded-and-replay-the-same", "Changes are recorded and replay the same.").c_str());
	ImGui::PopTextWrapPos();
	ImGui::End();
}

// The lower left panel's stained-glass window as glass (enhanced graphics): each pane bulges
// a little between the dark lead lines, so the painted pattern is refracted by its normal and
// a light sweeping slowly across glints on it. Precomputed on the CPU as GLASS_FRAMES frames
// of the panel (a cheap stand-in for a shader: the HUD is drawn through ImGui), cycled at 4 fps.
static constexpr int GLASS_FRAMES = 32;
void ClientInterface::drawStainedGlassPanel(int x, int y, int w, int h)
{
	static const char* path = "Interface\\InGame\\Bottom_Left_Panel.tga";
	if (!UseEnhancedRenderers(gfx) || !g_renderSettings.stainedGlass) {
		ImGui::GetBackgroundDrawList()->AddImage(uiTexCache.getTexture(path, false), ImVec2((float)x, (float)y), ImVec2((float)(x + w), (float)(y + h)));
		return;
	}
	if (glassFrames.empty()) {
		const Bitmap src = Bitmap::loadBitmap(path).convertToR8G8B8A8();
		const int W = src.width, H = src.height;
		if (W <= 0 || H <= 0)
			return;
		const unsigned char* px = src.pixels.data();
		// the window's glass: inside its circle and not the dark lead
		constexpr float CX = 128.0f, CY = 195.0f, R = 100.0f;
		std::vector<float> mask(W * H, 0.0f), tmp(W * H);
		for (int j = 0; j < H; j++)
			for (int i = 0; i < W; i++) {
				const unsigned char* p = px + (j * W + i) * 4;
				const float lum = 0.3f * p[0] + 0.59f * p[1] + 0.11f * p[2];
				const float dx = i - CX, dy = j - CY;
				if (dx * dx + dy * dy < R * R && lum >= 45.0f)
					mask[j * W + i] = 1.0f;
			}
		// the panes' height: the mask blurred (raised in the middle of each pane)
		std::vector<float> height = mask;
		for (int pass = 0; pass < 4; pass++) {
			for (int j = 0; j < H; j++)
				for (int i = 0; i < W; i++) {
					float s = 0; int n = 0;
					for (int k = -2; k <= 2; k++) { const int ii = std::clamp(i + k, 0, W - 1); s += height[j * W + ii]; n++; }
					tmp[j * W + i] = s / n;
				}
			for (int j = 0; j < H; j++)
				for (int i = 0; i < W; i++) {
					float s = 0; int n = 0;
					for (int k = -2; k <= 2; k++) { const int jj = std::clamp(j + k, 0, H - 1); s += tmp[jj * W + i]; n++; }
					height[j * W + i] = s / n * mask[j * W + i];
				}
		}
		auto sample = [&](float fx, float fy, int c) {
			fx = std::clamp(fx, 0.0f, (float)W - 1.001f); fy = std::clamp(fy, 0.0f, (float)H - 1.001f);
			const int i0 = (int)fx, j0 = (int)fy; const float ax = fx - i0, ay = fy - j0;
			auto at = [&](int i, int j) { return (float)px[(j * W + i) * 4 + c]; };
			return (at(i0, j0) * (1 - ax) + at(i0 + 1, j0) * ax) * (1 - ay) + (at(i0, j0 + 1) * (1 - ax) + at(i0 + 1, j0 + 1) * ax) * ay;
		};
		for (int f = 0; f < GLASS_FRAMES; f++) {
			// the light sweeps from the upper left to the upper right and back
			const float t = 0.5f - 0.5f * std::cos(f * 6.2831853f / GLASS_FRAMES);
			Vector3 light(-0.8f + 1.6f * t, -0.6f, 0.9f);
			light = light.normal();
			Bitmap out;
			out.width = W; out.height = H; out.format = BMFORMAT_R8G8B8A8;
			out.pixels.resize((size_t)W * H * 4);
			memcpy(out.pixels.data(), px, (size_t)W * H * 4);
			for (int j = 1; j < H - 1; j++)
				for (int i = 1; i < W - 1; i++) {
					if (mask[j * W + i] <= 0.0f)
						continue;
					const float gx = (height[j * W + i + 1] - height[j * W + i - 1]) * 0.5f;
					const float gy = (height[(j + 1) * W + i] - height[(j - 1) * W + i]) * 0.5f;
					Vector3 n(-gx * 6.0f, -gy * 6.0f, 1.0f);
					n = n.normal();
					// refraction: the pattern seen through the bulge
					const float rx = i + n.x * 2.2f, ry = j + n.y * 2.2f;
					const float diffuse = 0.88f + 0.22f * std::max(0.0f, n.dot(light));
					// the glint: the light reflected towards the viewer (0, 0, 1)
					const Vector3 refl = n * (2.0f * n.dot(light)) - light;
					const float spec = std::pow(std::max(0.0f, refl.z), 24.0f) * 110.0f;
					unsigned char* o = &out.pixels[((size_t)j * W + i) * 4];
					for (int c = 0; c < 3; c++)
						o[c] = (unsigned char)std::clamp(sample(rx, ry, c) * diffuse + spec, 0.0f, 255.0f);
				}
			glassFrames.push_back(gfx->CreateTexture(out, 1));
		}
	}
	const int f = (int)(SDL_GetTicks() / 250) % GLASS_FRAMES;
	ImGui::GetBackgroundDrawList()->AddImage(glassFrames[f], ImVec2((float)x, (float)y), ImVec2((float)(x + w), (float)(y + h)));
}

std::vector<const CommonGameObject*> PanelSubjects(const CommonGameObject* obj)
{
	if (!obj || obj->blueprint->bpClass != Tags::GAMEOBJCLASS_FORMATION)
		return obj ? std::vector<const CommonGameObject*>{ obj } : std::vector<const CommonGameObject*>{};
	std::map<const GameObjBlueprint*, const CommonGameObject*> first;
	for (const auto& [type, members] : obj->children)
		for (const CommonGameObject* m : members)
			if (m && m->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && !(m->flags & CommonGameObject::fTerminated)) {
				const CommonGameObject*& f = first[m->blueprint];
				if (!f || m->id < f->id)
					f = m;
			}
	std::vector<const CommonGameObject*> out;
	for (const auto& [bp, m] : first)
		out.push_back(m);
	std::sort(out.begin(), out.end(), [](const CommonGameObject* a, const CommonGameObject* b) { return a->id < b->id; });
	return out;
}

const CommonGameObject* PanelSubject(const CommonGameObject* obj)
{
	const std::vector<const CommonGameObject*> subjects = PanelSubjects(obj);
	return subjects.size() == 1 ? subjects[0] : obj;
}

// The selected (else the hovered) character standing in the middle of the lower left panel's
// stained-glass window, slowly turning, as the original's selection window shows it: its model
// with its current animation, drawn after the HUD into a square there (Diligent only).
// The formation pad in the lower left panel's window: a formation of the player's selected, orders
// possible (a replay, or another player's formation, shows its figures)
bool ClientInterface::formationPadShown() const
{
	if (replayMode || selection.empty())
		return false;
	ClientGameObject* sel = selection.begin()->get();
	return sel && sel->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION && client->clientPlayer
		&& sel->getPlayer() == client->clientPlayer.get();
}

void ClientInterface::drawSelectionPortrait()
{
	DiligentGfx* dgfx = dynamic_cast<DiligentGfx*>(gfx);
	FrontEnd* frontEnd = FrontEnd::get();
	if (!dgfx || !sceneRenderer || !scene || !client->getLevel() || !loadingDone || editorOn || (frontEnd && frontEnd->isOpen()))
		return;
	ClientGameObject* sel = selection.empty() ? nullptr : selection.begin()->get();
	// a selected formation: the window holds the formation pad (ClientUIScript.lua), as the
	// original's, not its figures
	if (formationPadShown())
		return;
	if (!sel)
		sel = nextSelectedObject.get();
	// the figures: the object, or a formation's member of each type (PanelSubjects); characters and
	// buildings (a selected building stands in the window too; with the HD models its model is the
	// glTF replacement, larger and with its own centre)
	struct Figure { ClientGameObject* obj; Model* model; Vector3 centre, half; };
	std::vector<Figure> figures;
	for (const CommonGameObject* c : PanelSubjects(sel)) {
		auto* o = (ClientGameObject*)c;
		if (o->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER && o->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
			continue;
		if (Model* m = o->getModel())
			figures.push_back({ o, m, Vector3(), Vector3() });
	}
	if (figures.empty())
		return;
	// the window's middle in the panel (330 x 326 at the bottom left), in points: where the rose's
	// petals meet in Bottom_Left_Panel.tga
	constexpr float CX = 130.0f, CY = 197.0f, SIZE = 120.0f;
	const float s = g_uiScale;
	const float panelY = g_windowHeight / s - 326.0f;
	const int px = (int)((CX - SIZE / 2) * s), py = (int)((panelY + CY - SIZE / 2) * s), size = (int)(SIZE * s);

	const float angle = (float)(SDL_GetTicks() % 12000) / 12000.0f * 6.2831853f;
	// each figure fitted to its model's bounding box, as the hover pick tests it (its bounding sphere
	// is loose: a building filled a third of the square); at frame 0, so a walking figure doesn't
	// zoom in and out
	for (Figure& f : figures) {
		const auto box = f.model->interpolateBoundingBox(0);
		f.centre = (box[0] + box[1]) * 0.5f;
		f.half = (box[1] - box[0]) * 0.5f;
		// a character: centred on its body, not on the box of all it holds (a spear's tip or a
		// banner pulled the figure off the window's middle; the user saw it left of and below it).
		// Its middle is its median vertex at frame 0 on each axis (most vertices are the body's);
		// the square fits the 3rd to the 97th percentile around it. Once per model.
		if (f.obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
			static std::map<Model*, std::pair<Vector3, Vector3>> bodies; // middle, half extent
			auto it = bodies.find(f.model);
			if (it == bodies.end()) {
				std::pair<Vector3, Vector3> body{ f.centre, f.half };
				StaticModel* sm = f.model->getStaticModel();
				const size_t n = sm ? sm->getMesh().vertices.size() / 3 : 0;
				const float* v = n ? f.model->interpolate(0) : nullptr;
				if (v && n >= 20) {
					std::vector<float> axis(n);
					for (int a = 0; a < 3; a++) {
						for (size_t i = 0; i < n; i++)
							axis[i] = v[i * 3 + a];
						std::sort(axis.begin(), axis.end());
						const float lo = axis[n * 3 / 100], mid = axis[n / 2], hi = axis[n * 97 / 100];
						(a == 0 ? body.first.x : a == 1 ? body.first.y : body.first.z) = mid;
						(a == 0 ? body.second.x : a == 1 ? body.second.y : body.second.z) = std::max(hi - mid, mid - lo);
					}
				}
				it = bodies.emplace(f.model, body).first;
			}
			f.centre = it->second.first;
			f.half = it->second.second;
		}
	}
	// A formation of several types (the user's wish: all its types in the window, overlapping as
	// they may): one figure of each in a row across the window, every other one a step back, each
	// turning about its own middle. One figure stands at the middle as before.
	const size_t count = figures.size();
	float widest = 0.3f;
	for (const Figure& f : figures)
		widest = std::max(widest, std::sqrt(f.half.x * f.half.x + f.half.z * f.half.z));
	// (closer than their turning width: they overlap, and the figures stay large; at 1.3 times it
	// three types stood small in the window)
	const float spacing = widest * 0.9f;
	static std::vector<SceneEntity> portraits;
	portraits.assign(count, SceneEntity());
	float low = 1e9f, high = -1e9f, nearZ = 0.0f, farZ = 0.0f;
	for (size_t i = 0; i < count; i++) {
		const Figure& f = figures[i];
		const float x = ((float)i - (float)(count - 1) * 0.5f) * spacing;
		const float z = count > 1 && (i % 2) ? widest * 0.8f : 0.0f;
		SceneEntity& p = portraits[i];
		p = f.obj->sceneEntity;
		p.model = f.model;
		// turning about its centre's vertical (a building's centre is often off its origin: it
		// swung out of the square), then set at its place in the row
		const Vector3 axis(f.centre.x, 0.0f, f.centre.z);
		p.transform = Matrix::getTranslationMatrix(-axis) * Matrix::getRotationYMatrix(angle) * Matrix::getTranslationMatrix(Vector3(x, 0.0f, z));
		// lit normally (a selected unit is drawn unlit as its highlight; a placed building red or green)
		p.flags &= ~(SceneEntity::SEFLAG_STATIC_SHADOW | SceneEntity::SEFLAG_DYNAMIC_SHADOW | SceneEntity::SEFLAG_NOLIGHTING | SceneEntity::SEFLAG_BLOCKED | SceneEntity::SEFLAG_PLACEABLE);
		low = std::min(low, f.centre.y - f.half.y);
		high = std::max(high, f.centre.y + f.half.y);
		farZ = std::max(farZ, z);
	}
	// the group's middle and extent (one figure: its own, as before)
	const Vector3 centre = count == 1 ? Vector3(0.0f, figures[0].centre.y, 0.0f) : Vector3(0.0f, (low + high) * 0.5f, (nearZ + farZ) * 0.5f);
	// the footprint's radius as it turns (across the row), and the half height
	const float footprint = std::max(0.3f, (float)(count - 1) * 0.5f * spacing + widest);
	const float halfHeight = std::max(0.3f, count == 1 ? figures[0].half.y : (high - low) * 0.5f);
	const float radius = std::sqrt(footprint * footprint + halfHeight * halfHeight);
	// the camera a little above, the figures filling the square
	Camera cam;
	cam.fovY = 0.6f;
	cam.aspect = 1.0f;
	// far enough that the turning footprint fits across and the box's top and bottom fit at its
	// nearest corner
	const float halfFov = cam.fovY * 0.5f;
	const float dist = std::max(footprint / std::sin(halfFov), halfHeight / std::tan(halfFov) + footprint) * 1.05f;
	// the clip planes around the box (a building reaches tens of metres: the fixed 100 m far
	// plane cut it off)
	cam.nearDist = std::max(0.1f, dist - radius * 1.5f);
	cam.farDist = dist + radius * 1.5f;
	cam.position = centre + Vector3(0.0f, halfHeight * 0.25f, -dist);
	cam.direction = (centre - cam.position).normal();
	cam.orientation = Vector3(std::asin(cam.direction.y), 0.0f, 0.0f);
	cam.viewMatrix = Matrix::getLHLookAtViewMatrix(cam.position, centre, Vector3(0, 1, 0));
	cam.projMatrix = Matrix::getLHPerspectiveMatrix(cam.fovY, 1.0f, cam.nearDist, cam.farDist);
	cam.sceneMatrix = cam.viewMatrix * cam.projMatrix;

	scene->clear();
	for (SceneEntity& p : portraits)
		scene->add(&p);
	Camera* mainCamera = sceneRenderer->camera;
	sceneRenderer->camera = &cam;
	// ImGui leaves its last clip rectangle as the scissor
	gfx->DisableScissor();
	gfx->DisableFog();
	// ImGui draws without the depth target: the colour and depth targets bound again
	dgfx->RestoreRenderTargets();
	dgfx->ClearDepthOnly();
	dgfx->SetViewportPixels(px, py, size, size);
	// the scene renderers draw with the transform set (the client sets the camera's for the world)
	gfx->SetTransformMatrix(&cam.sceneMatrix);
	// not the static shadow pass: it would draw the terrain's shadow map from the portrait alone
	// (and reset the viewport)
	auto& sh = dgfx->shadows;
	const bool staticShadows = sh.staticShadows, skyOcc = sh.skyOccOn, rayShadows = sh.rayShadowsOn, rayReflections = sh.rayReflectionsOn,
		modelRtReflections = sh.modelRtReflectionsOn;
	sh.staticShadows = false;
	// nor the world view's sky light map and ray-traced passes (they reset the viewport to the
	// whole screen: the figure filled it)
	// (all three: with Ultra's model reflections left on, the ray-tracing structures were made from
	// the figure alone, without the terrain and the forest, and the world's again the next frame:
	// no ray-traced shadows and 6 fps instead of 102 while anything was selected or hovered, 0.9.0)
	sh.skyOccOn = sh.rayShadowsOn = sh.rayReflectionsOn = sh.modelRtReflectionsOn = false;
	// its own camera for the fog and the light too, without fog (writeFogBuffer): the figure stands at
	// the map's corner, and seen from the main camera it was all fog, a white shape (0.9.0)
	sh.portraitPass = true;
	dgfx->SetFogCamera(cam.position);
	sceneRenderer->render();
	sh.portraitPass = false;
	dgfx->SetFogCamera(client->camera.position);
	sh.staticShadows = staticShadows;
	sh.skyOccOn = skyOcc;
	sh.rayShadowsOn = rayShadows;
	sh.rayReflectionsOn = rayReflections;
	sh.modelRtReflectionsOn = modelRtReflections;
	dgfx->RestoreRenderTargets();
	sceneRenderer->camera = mainCamera;
	scene->clear();
}

void ClientInterface::drawObject(ClientGameObject *obj, bool remembered)
{
	using namespace Tags;
	obj->drawnFrame = forestFrame;

	for (auto& [index, group] : obj->children) {
		// a group of still trees: their slots seen, this frame's due share drawn (forestStill)
		if (ForestGroup* g = forestGroupStill(group)) {
			g->skippedFrame = forestFrame;
			forestPassedGroups++;
			forestPassedTrees += group.size();
			for (ClientGameObject* o : g->loose)
				drawObject(o);
			for (size_t k = 0; k < g->slots.size(); k++) {
				const uint32_t slot = g->slots[k];
				// (and a burning tree every frame, Client::treeBurnStart: its flames and charring are
				// worked out in drawObject; on its share's turn only, the flames had come and gone,
				// the user's play test 17, heat 3)
				if ((slot & forestDueMask) == forestDuePhase || (!client->treeBurnStart.empty() && client->treeBurnStart.count(g->objs[k]->id))) {
					drawObject(g->objs[k]);
					forestGroupCheck(g->objs[k]);
				}
				else {
					forestSeen[slot] = forestFrame;
					numObjectsDrawn++;
				}
			}
			continue;
		}
		for (CommonGameObject* child : group) {
			drawObject((ClientGameObject*)child);
		}
		forestGroupLearn(group);
	}

	// the forest (gfx/Forest.h): a tree whose look is known and unchanged is drawn by the renderer
	// from its slot; here only its picking. A tree that may be one (its blueprint a tree's) skips
	// the culling below: the GPU culls the forest per pass.
	// (the fog of war's tree ghosts too: the trees out of sight are drawn as last seen)
	const bool inForest = forestHas(obj);
	if (inForest && forestStill(obj, remembered))
		return;
	const bool forestCandidate = forestOn && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CONTAINER && IsWindTree(obj->blueprint);

	if (!devMode && !(obj->flags & ClientGameObject::fRenderable)) {
		if (inForest) forestRelease(obj);
		return;
	}
	if (!stampdownHidden.empty() && std::find(stampdownHidden.begin(), stampdownHidden.end(), obj->id) != stampdownHidden.end()) {
		if (inForest) forestRelease(obj);
		return;
	}
	// the fog of war hides enemy characters no unit of the player's sees, and their missiles
	// (arrows, bolts, a siege engine's shots: flying through the fog they showed what fired there)
	if ((obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER || obj->blueprint->bpClass == Tags::GAMEOBJCLASS_MISSILE)
		&& fogOfWarOn() && !fogOfWar.isSeen(obj->position) && !fogOfWar.isFriendly(client, obj))
		return;
	// and enemy buildings out of sight: drawn as last seen (FogOfWar::remembered) instead
	if (!remembered && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && fogOfWarOn() && !fogOfWar.isBuildingSeen(obj->position) && fogOfWar.isRemembered(client, obj))
		return;
	// and trees changed out of sight: drawn as last seen (FogOfWar::treeGhosts), new ones not at all
	if (!remembered && fogOfWar.treeHidden(obj) && fogOfWarOn()) {
		if (inForest) forestRelease(obj);
		return;
	}

	static const float tolerance = 25.0f;
	// (with the ray-traced shadows at a low sun an object off the view may cast its shadow into
	// it: the rough tests here widen by the longest such shadow, of an object 15 units high; the
	// sphere test further down decides. Without, the trees just off the screen still cast none.)
	// (the settings, not shadows.rayShadowsOn: the renderer clears that each frame until it is set
	// again after the objects are drawn, so here it was always off and the trees just off the
	// screen cast no shadow, the play test of 2026-11-11; the sun the scene's, as last set)
	auto* rtGfx = dynamic_cast<DiligentGfx*>(gfx);
	const bool rtCasters = rtGfx && g_renderSettings.staticShadows && g_renderSettings.rtShadows && rtGfx->shadows.rayShadowsSupported
		&& scene && scene->sunDirection.sqlen3() > 1e-6f;
	const Vector3 rtSun = rtCasters ? scene->sunDirection.normal() : Vector3(0, 1, 0);
	float shadowReach = 0.0f;
	if (rtCasters) {
		const Vector3 sn = rtSun;
		const float fl = std::sqrt(sn.x * sn.x + sn.z * sn.z);
		if (sn.y > 0.02f && fl > 1e-3f)
			shadowReach = std::min(30.0f * fl / sn.y, 600.0f);
	}
	const float dirDist = client->camera.direction.dot(obj->position - client->camera.position);
	const float nearBound = client->camera.nearDist - tolerance - shadowReach;
	const float farBound = client->camera.farDist + tolerance;
	if (!forestCandidate && (dirDist < nearBound || dirDist > farBound))
		return;

	const Vector3 side = client->camera.direction.cross(Vector3(0, 1, 0));
	// the same for all objects of a frame
	static float lastFovX = -1.0f, tanFov = 0.0f, cosFov = 1.0f;
	const float fovX = client->camera.fovY * client->camera.aspect;
	if (fovX != lastFovX) {
		lastFovX = fovX;
		tanFov = std::tan(fovX / 2.0f);
		cosFov = std::cos(fovX / 2.0f);
	}
	const float sideDist = std::abs(side.dot(obj->position - client->camera.position));
	const float sideBound = std::max(0.0f, dirDist) * tanFov + tolerance / cosFov + shadowReach;
	if (!forestCandidate && sideDist > sideBound)
		return;

	Model* model = nullptr;
	// a disguised enemy (ADOPT_APPEARANCE_FOR): drawn as what it pretends to be, in this player's
	// colour (a spy among the player's own peasants)
	const Client::Disguise* disguise = remembered ? nullptr : client->disguiseFor(obj);
	const auto* appear = disguise ? disguise->blueprint->getAppearance(disguise->subtype, disguise->appearance) : nullptr;
	if (!appear)
		appear = obj->blueprint->getAppearance(obj->subtype, obj->appearance);
	if (appear) {
		const auto& ap = *appear;
		auto it = ap.animations.find(obj->animationIndex);
		if (it == ap.animations.end())
			it = ap.animations.find(0);
		if (it != ap.animations.end()) {
			const auto& anim = it->second;
			// a variant beyond the list (an original save's "Marjoria's Keep (5)") read past it
			if (!anim.empty())
				model = anim[obj->animationVariant < anim.size() ? obj->animationVariant : 0];
		}
	}
	// a standing tree's default animation is its shake under the woodcutter's axe (the oaks' crowns
	// bounce): only while someone works at it ("I'm Being Worked at"), still otherwise
	if (model && obj->animationIndex == 0 && obj->blueprint->name.find("Tree") != std::string::npos
		&& dynamic_cast<AnimatedModel*>(model)) {
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static int worked = -1;
		if (of != client->gameSet->serial) {
			of = client->gameSet->serial;
			worked = client->gameSet->items.names.getIndex("I'm Being Worked at");
		}
		if (worked < 0 || obj->getItem(worked) <= 0.0f)
			model = model->getStaticModel();
	}
	if (!model && devMode)
		model = obj->blueprint->representAs;
	if (!model) {
		if (inForest) forestRelease(obj);
		return;
	}

	const Matrix transformMatrix = obj->getWorldMatrix();

	Vector3 sphereCenter = model->getSphereCenter().transform(transformMatrix);
	float sphereRadius = model->getSphereRadius() * std::max({ obj->scale.x, obj->scale.y, obj->scale.z });
	Vector3 ttpp = sphereCenter.transformScreenCoords(client->camera.sceneMatrix);
	bool onCam = (client->camera.position - sphereCenter).len3() < sphereRadius;
	if (!onCam)
		onCam = !(ttpp.x < -1 || ttpp.x > 1 || ttpp.y < -1 || ttpp.y > 1 || ttpp.z < -1 || ttpp.z > 1);
	if (!onCam) {
		Vector3 camdir = client->camera.direction.normal();
		Vector3 H = client->camera.position + camdir * camdir.dot(sphereCenter - client->camera.position);
		Vector3 sphereEnd = sphereCenter + (H - sphereCenter).normal() * sphereRadius;
		ttpp = sphereEnd.transformScreenCoords(client->camera.sceneMatrix);
		onCam = !(ttpp.x < -1 || ttpp.x > 1 || ttpp.y < -1 || ttpp.y > 1 || ttpp.z < -1 || ttpp.z > 1);
	}
	// With the ray-traced shadows, an object off the view whose shadow reaches into it: its
	// shadow on the ground along the sun, at a third, two thirds and its end, tested as the
	// object itself (at a low sun the trees just off the screen cast no shadow, theirs ended at
	// the screen's edge, the play test of 2026-11-11)
	// (a tree for the forest: a static model without attachment points or a blob shadow; the GPU
	// culls the forest per pass)
	// (a unit's shadow: the sun's shadow map's with the real character shadows, else a blob sprite
	// each frame, which the forest doesn't draw)
	const bool shapeShadow = HasUnitShadow(obj->blueprint) && g_renderSettings.characterShadows && gpuBlobShadows
		&& g_renderSettings.realCharacterShadows && g_renderSettings.staticShadows;
	const bool forestModel = forestCandidate && model == model->getStaticModel() && ForestModelOk(model)
		&& (!(HasUnitShadow(obj->blueprint) && g_renderSettings.characterShadows) || shapeShadow);
	if (!onCam && forestModel)
		onCam = true;
	// a building just off the view whose windows, lamps or fires light the ground in it (Ultra's
	// emitter lights reach 24 units at most): drawn, so that its light is there (it came on as the
	// building entered the view, a pop at the screen's edge)
	if (!onCam && obj->blueprint->bpClass == GAMEOBJCLASS_BUILDING && g_renderSettings.skyGI && g_renderSettings.dynamicGI >= 3) {
		Vector3 camdir = client->camera.direction.normal();
		Vector3 H = client->camera.position + camdir * camdir.dot(sphereCenter - client->camera.position);
		Vector3 sphereEnd = sphereCenter + (H - sphereCenter).normal() * std::min(sphereRadius + 24.0f, (H - sphereCenter).len3());
		ttpp = sphereEnd.transformScreenCoords(client->camera.sceneMatrix);
		onCam = !(ttpp.x < -1 || ttpp.x > 1 || ttpp.y < -1 || ttpp.y > 1 || ttpp.z < -1 || ttpp.z > 1);
	}
	if (!onCam) {
		const Vector3 sun = rtSun;
		const float flat = std::sqrt(sun.x * sun.x + sun.z * sun.z);
		if (rtCasters && sun.y > 0.02f && flat > 1e-3f) {
			const float len = std::min(2.0f * sphereRadius * flat / sun.y, 600.0f);
			const Vector3 away(-sun.x / flat, 0, -sun.z / flat);
			for (float f : { 0.33f, 0.66f, 1.0f }) {
				const Vector3 p = sphereCenter + away * (len * f);
				const Vector3 sp = p.transformScreenCoords(client->camera.sceneMatrix);
				const float m = 1.0f + sphereRadius / std::max((p - client->camera.position).len3(), 1.0f);
				if (sp.x >= -m && sp.x <= m && sp.y >= -m && sp.y <= m && sp.z >= -1 && sp.z <= 1) {
					onCam = true;
					break;
				}
			}
		}
	}
	// the burning land (wildfires, the Firestorm): its own "Fire" system lets out a flame only once
	// in a while, the fire lighting up, going out and lighting up again (the user's play test 18:
	// "forest fires still do not burn continuously like buildings"). The burning buildings' steady
	// flames (Fire_Building) under it, at three places of the patch (by its id). Off the view too:
	// its flames and smoke reach far over the patch, and are there when the camera turns back.
	if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CONTAINER && obj->blueprint->name.find("Burning Object") != std::string::npos) {
		static ParticleSystem* steady = nullptr;
		static const PSCache* steadyOf = nullptr;
		if (steadyOf != psCache) {
			steadyOf = psCache;
			steady = psCache ? psCache->getPS("Fire_Building") : nullptr;
		}
		if (steady) {
			const uint32_t h = obj->id * 2654435761u;
			const float now = client->timeManager.currentTime;
			// twice a building's under burning trees, low on open ground (a wildfire's patch, "Big
			// Burning Object"; the spells' and the trebuchets' fires, "Burning Object", twice as
			// before). The trees it lit come a moment after the patch: looked for over its first 4 s
			auto [fs, first] = client->groundFireScales.try_emplace(obj->id, 2.0f, now);
			if (obj->blueprint->name == "Big Burning Object" && (first || (fs->second.first < 2.0f && now - fs->second.second < 4.0f))) {
				fs->second.first = 0.6f;
				for (const auto& [id, start] : client->treeBurnStart)
					if (const ClientGameObject* t = client->findObject(id); t && (t->position - obj->position).sqlen2xz() < 7.0f * 7.0f) {
						fs->second.first = 2.0f;
						break;
					}
			}
			FireFx::SetScale(obj->id, fs->second.first);
			AddBurntGround(client, obj->id, obj->position, 4.5f);
			for (uint32_t k = 0; k < 3; k++) {
				const uint32_t hk = h ^ (k * 0x9E3779B9u);
				const float a = (hk >> 8 & 1023) / 1023.0f * 6.2832f, d = k == 0 ? 0.0f : 1.2f + 1.0f * ((hk >> 20) & 255) / 255.0f;
				const Vector3 at(obj->position.x + std::cos(a) * d, obj->position.y + 1.5f * std::min(fs->second.first, 1.0f), obj->position.z + std::sin(a) * d);
				particlesContainer->generate(steady, at, obj->id, client->timeManager.previousTime, client->timeManager.currentTime);
			}
		}
	}
	if (!onCam) {
		if (inForest) forestRelease(obj);
		return;
	}
	// wkbai's unit history: a hero on screen gets its name over its head
	if (obj->blueprint->bpClass == GAMEOBJCLASS_CHARACTER && !remembered && !client->unitInfo.empty()) {
		auto hit = client->unitInfo.find(obj->id);
		if (hit != client->unitInfo.end() && (hit->second.flags & 9) == 1 && !(obj->flags & ClientGameObject::fTerminated))
			heroLabels.push_back({ obj->id, sphereCenter + Vector3(0.0f, sphereRadius * 0.7f, 0.0f) });
	}

	obj->sceneEntity.model = model;
	obj->sceneEntity.transform = transformMatrix;
	// with the terrain tessellated, an object standing on the ground is drawn on its smooth
	// surface: lifted or lowered by the difference to the game's height there (the game itself
	// keeps its heights: placement, movement and multiplayer are unchanged)
	if (g_terrainTessellationActive && client->terrain && !obj->blueprint->shearModel) {
		const float ground = client->terrain->getHeight(obj->position.x, obj->position.z);
		if (std::abs(obj->position.y - ground) < 0.25f)
			obj->sceneEntity.transform._42 += client->terrain->getSmoothHeight(obj->position.x, obj->position.z) - ground;
	}
	if (obj->blueprint->shearModel && client->terrain)
		obj->sceneEntity.transform *= GetShearToGroundMatrix(client->terrain, model, transformMatrix, obj->position);
	// a swimmer (the river currents play its "Swim": SwimAnim.h, the Scout's own) is drawn at the
	// water's surface, its swim's origin there, instead of on the bed; eased up as it starts and
	// down to its feet as it stops (the game keeps its height: the server and multiplayer as before)
	if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && !remembered) {
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static int swimTag = -1;
		static std::unordered_map<uint32_t, std::pair<float, float>> lifts; // id -> (lift, time)
		if (of != client->gameSet->serial) {
			of = client->gameSet->serial;
			swimTag = client->gameSet->animations.names.getIndex("Swim");
			lifts.clear();
		}
		const bool swimming = swimTag >= 0 && obj->animationIndex == swimTag;
		auto it = lifts.find(obj->id);
		if (swimming || it != lifts.end()) {
			float want = 0.0f;
			if (swimming) {
				const float surface = SwimSurface(client, obj->position);
				if (!std::isnan(surface))
					want = std::clamp(surface - obj->sceneEntity.transform._42, 0.0f, 25.0f);
			}
			const float now = (float)client->timeManager.currentTime;
			auto& [lift, last] = it != lifts.end() ? it->second : lifts[obj->id];
			if (it == lifts.end()) last = now;
			// (1.5 m a second; faster the farther off, so one fallen through a hole in the ice into
			// deep water, its feet on the bed metres down, comes up at once rather than sinking out
			// of sight: at most 25 m, the deepest lakes')
			const float step = std::clamp(now - last, 0.0f, 0.5f) * std::max(1.5f, std::abs(want - lift) * 4.0f);
			last = now;
			lift = want > lift ? std::min(want, lift + step) : std::max(want, lift - step);
			obj->sceneEntity.transform._42 += lift;
			if (!swimming && lift <= 0.0f)
				lifts.erase(obj->id);
		}
	}
	// a remembered building has no parent: its colour and frame are those it had when last seen
	obj->sceneEntity.color = remembered ? obj->color : obj->getPlayer()->color;
	if (disguise && client->clientPlayer)
		obj->sceneEntity.color = client->clientPlayer->color;
	if (obj->animSynchronizedTask != -1 && !remembered) {
		CliScriptContext ctx{ client, obj };
		float frac = client->gameSet->tasks[obj->animSynchronizedTask].synchAnimationToFraction->eval(&ctx);
		// as WKB.exe's 0x507ec0: clamped to 0..1, in steps of 1 %, and only forward (a site that takes
		// damage doesn't take its scaffold down)
		static std::unordered_map<uint32_t, std::pair<int, float>> shown;
		auto& [task, most] = shown[obj->id];
		if (task != obj->animSynchronizedTask) { task = obj->animSynchronizedTask; most = 0.0f; }
		most = std::max(most, std::floor(std::clamp(frac, 0.0f, 1.0f) * 100.0f) / 100.0f);
		obj->sceneEntity.animTime = (uint32_t)(model->getDuration() * most * 1000.0f);
	}
	else if (!remembered)
		obj->sceneEntity.animTime = WindAnimTime(model, (uint32_t)((client->timeManager.currentTime - obj->animStartTime) * obj->animSpeed * 1000.0f), obj->id, obj->animSpeed);
	obj->sceneEntity.flags = 0;
	// the trees and bushes bend in the wind (Wind.h; drawn by RenderSettings::windTrees)
	if (IsWindTree(obj->blueprint))
		obj->sceneEntity.flags |= SceneEntity::SEFLAG_WIND;
	if (obj->animClamped) obj->sceneEntity.flags |= SceneEntity::SEFLAG_ANIM_CLAMP_END;
	// walls (RenderSettings::wallShadows): the sheared wall segments and every other piece of a
	// wall line by its building type, as the corners aren't sheared and would leave holes
	auto isWallPiece = [](const GameObjBlueprint* bp) {
		if (bp->bpClass != Tags::GAMEOBJCLASS_BUILDING)
			return false;
		switch (bp->buildingType) {
		case Tags::BUILDINGTYPE_WALL: case Tags::BUILDINGTYPE_WALL_CORNER_IN: case Tags::BUILDINGTYPE_WALL_CORNER_OUT:
		case Tags::BUILDINGTYPE_WALL_CROSSROADS: case Tags::BUILDINGTYPE_TOWER: case Tags::BUILDINGTYPE_TOWER_CORNER_IN:
		case Tags::BUILDINGTYPE_TOWER_CORNER_OUT: case Tags::BUILDINGTYPE_GATEHOUSE:
			return true;
		default:
			return bp->shearModel;
		}
	};
	if (obj->shadowSwitch == 1 || (obj->shadowSwitch != 0 && (obj->blueprint->hasStaticShadow || (g_renderSettings.wallShadows && isWallPiece(obj->blueprint)) || CastsShadowAnyway(obj->blueprint))))
		obj->sceneEntity.flags |= SceneEntity::SEFLAG_STATIC_SHADOW;
	// the ruins and an abandoned city's buildings give off no light: the "Ruined <building>" props,
	// the " Destroyed" versions and the Neutral Player's buildings (a fallen city's standing walls and
	// towers). Their textures are the standing buildings', emissive maps and all (the user's play
	// test 18 of 17.9, 2026-12-14: "Why do ruins and buildings throw light?")
	{
		const std::string& name = obj->blueprint->name;
		const CommonGameObject* owner = remembered ? nullptr : obj->getPlayer();
		const bool ruin = name.rfind("Ruined ", 0) == 0 || (name.size() > 10 && name.compare(name.size() - 10, 10, " Destroyed") == 0);
		const bool abandoned = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && owner && owner->blueprint && owner->blueprint->name == "Neutral Player";
		if (ruin || abandoned)
			obj->sceneEntity.flags |= SceneEntity::SEFLAG_DARK;
	}
	// the fields in winter (wkbai's seasons; they give no food then): bare soil
	if (client->environmentActive && client->environmentSettings.seasons && client->environment.season == 3
		&& obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
		const std::string& name = obj->blueprint->name;
		if (name.size() > 5 && name.compare(name.size() - 5, 5, " Farm") == 0)
			obj->sceneEntity.flags |= SceneEntity::SEFLAG_FALLOW;
	}
	// broadleaf trees and bushes (not the conifers, cedars and snowy trees): autumn colours
	if (client->environmentActive && client->environmentSettings.seasons) {
		const std::string& name = obj->blueprint->name;
		if (name.find("Deciduous") != std::string::npos || name.find("Willow") != std::string::npos
			|| name.find("City Tree") != std::string::npos || name.find("Bush") != std::string::npos)
			obj->sceneEntity.flags |= SceneEntity::SEFLAG_LEAVES;
	}
	// bare trees (wkbai's seasons): the broadleaf trees in winter (not the bushes, firs and cedars),
	// and every tree a wildfire burned (charred too). Drawn as the game set's own leafless tree
	// (two of its models, by the tree's id; the oaks' bark is only their trunk, the branches are in
	// the leaves); without it only the bark. A bush that burned is gone.
	if (client->environmentActive) {
		const std::string& name = obj->blueprint->name;
		bool charred = !client->charredTrees.empty() && client->charredTrees.count(obj->id) != 0;
		// a tree the fire reached while watched burns first (the user's play test 16: "dont just turn
		// them into burned tree in an instant, they should burn the same way as buildings for a short
		// while, then turn/blend into burned tree while still burning, then the fire should abate"):
		// green and blackening in its flames, charred at TREE_CHAR_AT still burning, the fire dying
		// down to TREE_FIRE_END
		constexpr float TREE_CHAR_AT = 20.0f, TREE_FIRE_END = 90.0f; // (play test 17: "Trees should burn longer", "charred trees should burn a bit longer")
		float burnAge = -1.0f;
		if (charred && !client->treeBurnStart.empty())
			if (auto it = client->treeBurnStart.find(obj->id); it != client->treeBurnStart.end()) {
				// (sooner out in rain, snow and cold, as the ground's fires: ServerEnvironment::updateFires'
				// douse, from the weather the server sends)
				const EnvironmentState& es = client->environment;
				const float cold = std::clamp((5.0f - es.temperatureC) / 15.0f, 0.0f, 1.0f);
				const float douse = 1.0f + 1.5f * es.rain + 1.0f * es.snowfall + 0.8f * es.snowCover + 0.8f * cold;
				// (its age grown frame by frame at the weather's rate: the whole time multiplied by it,
				// a shower starting or stopping had thrown the fire years ahead or back, its flames
				// jumping, the user's play test 18)
				auto& fireAges = client->treeBurnAges; // (id: the time last seen, the age)
				const float now = client->timeManager.currentTime;
				const float caught = it->second; // (up to 6 s ahead: Client's delay)
				auto [fa, fresh] = fireAges.try_emplace(obj->id, caught, 0.0f);
				fa->second.second += std::max(now - fa->second.first, 0.0f) * douse;
				fa->second.first = std::max(now, caught);
				burnAge = fa->second.second;
				if (burnAge >= TREE_FIRE_END)
					fireAges.erase(fa);
				if (burnAge >= TREE_FIRE_END) {
					client->treeBurnStart.erase(it);
					burnAge = -1.0f;
				}
				else
					obj->markForest(); // (looked at again next frame: its flames, its colour)
				if (now < caught) { // (not caught yet)
					charred = false;
					burnAge = -1.0f;
				}
			}
		if (burnAge >= 0.0f && burnAge < TREE_CHAR_AT) {
			charred = false;
			const int scorch = std::clamp((int)(15.0f * (burnAge - 2.0f) / (TREE_CHAR_AT - 2.0f)), 0, 15);
			obj->sceneEntity.flags |= (uint32_t)scorch << SceneEntity::SEFLAG_SCORCH_SHIFT;
		}
		if (burnAge >= 0.0f)
			s_burningTrees.push_back({ obj->id, sphereCenter, sphereRadius, burnAge >= TREE_CHAR_AT, burnAge < TREE_CHAR_AT ? 0.85f - 0.7f * burnAge / TREE_CHAR_AT
				: burnAge < 60.0f ? 0.15f : 0.15f + 0.85f * (burnAge - 60.0f) / (TREE_FIRE_END - 60.0f), burnAge });
		const bool broadleaf = name.find("Deciduous") != std::string::npos || name.find("Willow") != std::string::npos;
		const bool tree = name.find("Tree") != std::string::npos && name.find("Bird") == std::string::npos;
		if (charred && tree)
			AddBurntGround(client, obj->id, obj->position, std::clamp(sphereRadius * 0.6f, 2.5f, 5.0f));
		if ((charred && tree) || (broadleaf && TreeBareInWinter(client, obj->id))) {
			// a leafless tree made in code (TreeModels.cpp; four of each, by the tree's id), as high
			// as the tree it stands for
			Model* m = LeaflessTreeModel(client->gameSet->modelCache, (int)(obj->id * 2654435761u >> 28), charred);
			const auto box = model->interpolateBoundingBox(0);
			const float k = std::clamp(box[1].y - std::max(box[0].y, 0.0f), 0.5f, 60.0f);
			obj->sceneEntity.transform = Matrix::getScaleMatrix(Vector3(k, k, k)) * obj->sceneEntity.transform;
			obj->sceneEntity.model = m;
			obj->sceneEntity.flags &= ~SceneEntity::SEFLAG_LEAVES;
		}
		else if (charred)
			obj->sceneEntity.flags |= SceneEntity::SEFLAG_BARE;
		else if (broadleaf)
			AddLeafTree(client, sphereCenter, sphereRadius, obj->id); // its leaves falling in autumn
		else if (Model* snowy = SnowyFirModel(client->gameSet->modelCache, model); snowy && TreeSnowLaden(client, obj->id))
			obj->sceneEntity.model = snowy; // the fir Pine04 under deep snow: the game set's snowy fir
		if (charred)
			obj->sceneEntity.flags |= SceneEntity::SEFLAG_CHARRED;
	}

	// highlight selected object
	bool highlighted = selection.count(obj) >= 1;
	if (!highlighted) {
		highlighted = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER
			&& obj->parent && obj->parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION
			&& selection.count(obj->getParent());
	}
	if (highlighted) {
		highlightedObjects.insert(obj);
	}

	// a still tree: into the forest (its slot gets this look; the renderer draws it from there),
	// not into this frame's scene
	Model* drawn = obj->sceneEntity.model;
	if (forestModel && !highlighted && drawn && drawn == drawn->getStaticModel() && ForestModelOk(drawn)) {
		int slot = inForest ? obj->forestSlot : -1;
		if (slot < 0) {
			slot = (int)forestAlloc(obj->id);
			obj->forestSlot = slot;
			obj->forestGen = forestGen;
		}
		ForestTree t;
		t.model = drawn;
		t.transform = obj->sceneEntity.transform;
		t.centre = sphereCenter;
		t.radius = sphereRadius;
		t.flags = obj->sceneEntity.flags | (shapeShadow ? SceneEntity::SEFLAG_DYNAMIC_SHADOW : 0);
		t.color = obj->sceneEntity.color;
		t.hidden = false;
		t.minimap = (uint16_t)((obj->blueprint->displayOnMinimap ? 0x8000 : 0) | obj->blueprint->minimapCategories);
		ForestTree& cur = forest.trees[slot];
		if (cur.hidden || cur.model != t.model || cur.flags != t.flags || cur.color != t.color || cur.minimap != t.minimap
			|| memcmp(&cur.transform, &t.transform, sizeof(Matrix)) != 0) {
			cur = t;
			forest.markChanged((uint32_t)slot);
		}
		forestSeen[slot] = forestFrame;
		obj->forestKey = forestKeyOf(obj);
		obj->forestDirty = false;
		forestGridPut((uint32_t)slot, obj);
	}
	else {
		if (inForest)
			forestRelease(obj);
		scene->add(&obj->sceneEntity);
	}
	numObjectsDrawn++;
	if (!remembered && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING)
		s_benchFireBuildings.push_back(obj);
	// Extend map: the level's trees counted, each once (its model and where it stands), to grow
	// the far trees with as the map grows its own nearest to them. (The far trees had taken the
	// first 12 models drawn, each as often: the map's rare bright ones as many as its common
	// ones, a far land of other trees than the map's, the play test of 2026-11-28.)
	if (!remembered && terrainRenderer && terrainRenderer->extendedTrees() && model && !extTreeCounted.count(obj->id)) {
		const std::string& name = obj->blueprint->name;
		if (name.find("Tree") != std::string::npos && name.find("Bird") == std::string::npos && name.find("Stump") == std::string::npos
			&& !(obj->sceneEntity.flags & (SceneEntity::SEFLAG_CHARRED | SceneEntity::SEFLAG_BARE))) {
			extTreeCounted.insert(obj->id);
			const bool broadleaf = name.find("Deciduous") != std::string::npos || name.find("Willow") != std::string::npos;
			size_t idx = 0;
			while (idx < extTreeModels.size() && extTreeModels[idx].model != model)
				idx++;
			if (idx == extTreeModels.size() && extTreeModels.size() < 64) {
				const Matrix& m = obj->sceneEntity.transform;
				float s = std::sqrt(m._11 * m._11 + m._12 * m._12 + m._13 * m._13);
				const auto box = model->interpolateBoundingBox(0);
				const float height = std::clamp(box[1].y - std::max(box[0].y, 0.0f), 0.5f, 60.0f);
				// (a broadleaf tree drawn bare in winter: its transform has the leafless one's size,
				// the tree's height times its own; a fir under snow keeps its own)
				if (obj->sceneEntity.model != model && broadleaf)
					s /= height;
				// (its autumn colours by its kind, as the map's own trees get them, set with the seasons
				// when drawn: taken from the first tree drawn, the flag had been missing for good when
				// that was before the environment was on, the far trees green in autumn)
				const bool leafKind = broadleaf || name.find("City Tree") != std::string::npos;
				extTreeModels.push_back({ model, s > 0.01f ? s : 1.0f, 0u, broadleaf, height, leafKind });
			}
			if (idx < extTreeModels.size())
				extTreeSamples.push_back({ obj->position.x, obj->position.z, (uint32_t)idx });
		}
	}
	// Attachment points
	drawAttachmentPoints(&obj->sceneEntity, obj->id);
	// chimney smoke and drips (drawn in the particle pass)
	if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
		ChimneySmoke::Add(obj->sceneEntity.model, obj->sceneEntity.transform, obj->id);
		BloodDrip::Add(obj->sceneEntity.model, obj->sceneEntity.transform, obj->id);
	}

	// shadow
	bool blobShadow = model && HasUnitShadow(obj->blueprint) && g_renderSettings.characterShadows;
	// the shadow of the unit's shape from the sun's shadow map, where the renderer draws one
	if (blobShadow && gpuBlobShadows && g_renderSettings.realCharacterShadows && g_renderSettings.staticShadows) {
		obj->sceneEntity.flags |= SceneEntity::SEFLAG_DYNAMIC_SHADOW;
		blobShadow = false;
	}
	if (blobShadow && gpuBlobShadows) {
		// A round blob as wide as the model's bounding sphere (see below), drawn by the terrain renderer
		const Vector3 centre = sphereCenter + Vector3(1, 0, 1) * (client->terrain->edge * 5.0f);
		const float radius = model->getSphereRadius() * std::max(obj->scale.x, obj->scale.z);
		gpuBlobShadows->insert(gpuBlobShadows->end(), { centre.x - radius, centre.z - radius,
			centre.x - radius, centre.z + radius, centre.x + radius, centre.z - radius });
	}
	else if (blobShadow) {
		static std::optional<texture> shadowTexture;
		if (!shadowTexture) {
			Bitmap bmp = Bitmap::loadBitmap("Warrior Kings Game Set\\Textures\\shadow.pcx").convertToR8G8B8A8();
			uint32_t* pix = reinterpret_cast<uint32_t*>(bmp.pixels.data());
			for (int i = 0; i < bmp.width * bmp.height; ++i) {
				pix[i] = (pix[i] & 255) << 24;
			}
			shadowTexture = gfx->CreateTexture(bmp, 1);
		}
		// A round blob as wide as the model's bounding sphere: the bounding box's footprint is no
		// wider than the unit itself, so the unit hid its whole shadow.
		const Vector3 centre = sphereCenter + Vector3(1, 0, 1) * (client->terrain->edge * 5.0f);
		const float radius = model->getSphereRadius() * std::max(obj->scale.x, obj->scale.z);
		const TerrainSpriteContainer::Point p1{ centre.x - radius, centre.z - radius };
		const TerrainSpriteContainer::Point p2{ centre.x - radius, centre.z + radius };
		const TerrainSpriteContainer::Point p3{ centre.x + radius, centre.z - radius };
		terrainSpriteContainer->addSprite(*shadowTexture, p1, p2, p3);
	}

	// (a tree drawn from the forest: picked from its grid, forestPick)
	if (!(forestOn && forestHas(obj)))
		pickObject(obj, model, &ttpp);
}

// The mouse ray's test of an object drawn (its bounding sphere, then its mesh's triangles: the
// nearest hit is hovered) and the selection box's (screen: its sphere's centre on the screen, or
// null: worked out here)
void ClientInterface::pickObject(ClientGameObject* obj, Model* model, const Vector3* screen)
{
	if (devMode || (obj->flags & (ClientGameObject::fSelectable | ClientGameObject::fTargetable))) {
		// Ray collision check
		if (auto spherePoint = RayIntersectsSphere(client->camera.position, rayDirection, obj->position + obj->sceneEntity.model->getSphereCenter() * obj->scale, obj->sceneEntity.model->getSphereRadius() * std::max({ obj->scale.x, obj->scale.y, obj->scale.z }))) {
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
				const float sphereDist = (client->camera.position - *spherePoint).sqlen3();
				if (sphereDist < nextSelObjDistanceBySphere) {
					nextSelectedObjectBySphere = obj;
					nextSelObjDistanceBySphere = sphereDist;
				}
			}

			const float* verts = model->interpolate(obj->sceneEntity.animTime);
			Mesh& mesh = model->getStaticModel()->getMesh();
			PolygonList& polylist = mesh.polyLists[0];
			for (size_t g = 0; g < polylist.groups.size(); g++) {
				PolyListGroup& group = polylist.groups[g];
				for (auto& tuple : group.tupleIndex) {
					Vector3 vec[3];
					for (int j = 0; j < 3; j++) {
						uint16_t i = tuple[j];
						IndexTuple& tind = mesh.groupIndices[g][i];
						const float* fl = &verts[tind.vertex * 3];
						Vector3 prever(fl[0], fl[1], fl[2]);
						vec[j] = prever.transform(obj->sceneEntity.transform);
					}
					const auto trianglePoint = getRayTriangleIntersection(client->camera.position, rayDirection, vec[0], vec[2], vec[1]);
					if (trianglePoint) {
						float dist = (client->camera.position - *trianglePoint).sqlen3();
						if (dist < nextSelObjDistanceByMesh) {
							nextSelectedObjectByMesh = obj;
							nextSelObjDistanceByMesh = dist;
						}
					}
				}
			}
		}
		// Box selection check
		if (selBoxOn) {
			const Vector3 ttpp = screen ? *screen : (obj->position + model->getSphereCenter() * obj->scale).transformScreenCoords(client->camera.sceneMatrix);
			int bx = static_cast<int>((ttpp.x + 1.0f) * g_windowWidth / 2.0f);
			int by = static_cast<int>((-ttpp.y + 1.0f) * g_windowHeight / 2.0f);
			bool inBox = ((selBoxStartX < bx) && (bx < selBoxEndX)) || ((selBoxEndX < bx) && (bx < selBoxStartX));
			inBox = inBox && (((selBoxStartY < by) && (by < selBoxEndY)) || ((selBoxEndY < by) && (by < selBoxStartY)));
			if (inBox) {
				nextSelFromBox.push_back(obj);
			}
		}
	}
}

// The forest (gfx/Forest.h)

ClientGameObject::ForestKey ClientInterface::forestKeyOf(ClientGameObject* obj)
{
	ClientGameObject::ForestKey k;
	memset(&k, 0, sizeof(k));
	k.position = obj->position;
	k.orientation = obj->orientation;
	k.scale = obj->scale;
	k.blueprint = obj->blueprint;
	k.subtype = obj->subtype;
	k.appearance = obj->appearance;
	k.animationIndex = obj->animationIndex;
	k.animationVariant = obj->animationVariant;
	k.flags = (uint32_t)obj->flags;
	CommonGameObject* player = obj->getPlayer();
	k.color = player ? player->color : 0;
	return k;
}

bool ClientInterface::forestStill(ClientGameObject* obj, bool remembered)
{
	const uint32_t slot = (uint32_t)obj->forestSlot;
	// every so often a slot's look is worked out in full again: the seasons, the snow and the
	// fires change the trees one by one over time (by their ids), with nothing of the tree itself
	// changing. A 1024th... of the forest a frame: 30,000 trees every 32 frames (forestBegin's
	// mask, a power of two).
	const bool due = forestAllDue || (slot & forestDueMask) == forestDuePhase;
	// a tree nothing changed (no message for it, ClientGameObject::forestDirty; not selected or
	// hidden by a building being placed, forestBegin marks those; not hidden by the fog of war's
	// tree memory, FogOfWar marks those): nothing more to look at. Its picking: the forest's grid
	// along the mouse's ray (forestPick).
	if (slot < forestObj.size())
		forestObj[slot] = obj; // (the object visited this frame: forestPick's)
	if (!due && !obj->forestDirty) {
		forestSeen[slot] = forestFrame;
		numObjectsDrawn++;
		return true;
	}
	// trees changed out of sight: drawn as last seen (FogOfWar::treeGhosts), not from the forest
	if (!remembered && fogOfWar.treeHidden(obj) && fogOfWarOn())
		return false;
	// its share's turn: its look worked out in full (drawObject), the seasons' and the fires' with
	// it. (Without, a tree that never got a message kept the look it first got: green all
	// winter, never bare, never snowy; the user's play test of 3 Player Fallen City, item 20.)
	if (due)
		return false;
	ClientGameObject::ForestKey k = forestKeyOf(obj);
	if (memcmp(&k, &obj->forestKey, sizeof(k)) != 0)
		return false;
	// worked at: it shakes (its animated model)
	if (forestWorkedItem >= 0 && obj->getItem(forestWorkedItem) > 0.0f)
		return false;
	if (!stampdownHidden.empty() && std::find(stampdownHidden.begin(), stampdownHidden.end(), obj->id) != stampdownHidden.end())
		return false;
	if (!selection.empty() && selection.count(obj))
		return false;
	// burning (Client::treeBurnStart): its flames, its blackening and its charring are worked out
	// in drawObject every frame. Passed as unchanged, the burn's look came only on the tree's share's
	// turn: the flames there one frame in 32, the charred tree green again in between (the user's
	// play test 17, heat 3, filmed at 2 s steps)
	if (!client->treeBurnStart.empty() && client->treeBurnStart.count(obj->id))
		return false;
	obj->forestDirty = false;
	forestSeen[slot] = forestFrame;
	numObjectsDrawn++;
	return true;
}

void ClientInterface::forestGridPut(uint32_t slot, ClientGameObject* obj)
{
	if (forestObj.size() < forest.trees.size()) {
		forestObj.resize(forest.trees.size(), nullptr);
		forestSlotCell.resize(forest.trees.size(), -1);
		forestPickStamp.resize(forest.trees.size(), 0);
	}
	forestObj[slot] = obj;
	const ForestTree& t = forest.trees[slot];
	int32_t cell = -1;
	if (t.radius <= FOREST_CELL - 4.0f) {
		const int cx = std::clamp((int)std::floor(t.centre.x / FOREST_CELL), 0, FOREST_GRID - 1);
		const int cz = std::clamp((int)std::floor(t.centre.z / FOREST_CELL), 0, FOREST_GRID - 1);
		cell = cz * FOREST_GRID + cx;
	}
	else
		cell = FOREST_GRID * FOREST_GRID; // (a big one: looked at with every ray)
	if (forestSlotCell[slot] == cell)
		return;
	forestSlotCell[slot] = cell;
	if (forestGrid.empty())
		forestGrid.resize((size_t)FOREST_GRID * FOREST_GRID + 1);
	forestGrid[cell].push_back(slot);
	// (a slot moved leaves its old entry behind: dropped when there are too many)
	if (++forestGridEntries > 2 * forest.trees.size() + 4096) {
		for (auto& c : forestGrid)
			c.clear();
		forestGridEntries = 0;
		for (uint32_t i = 0; i < (uint32_t)forestSlotCell.size(); i++)
			if (forestSlotCell[i] >= 0) {
				forestGrid[forestSlotCell[i]].push_back(i);
				forestGridEntries++;
			}
	}
}

void ClientInterface::forestPick()
{
	if (!forestOn || forestObj.empty() || forestGrid.empty())
		return;
	auto pick = [&](uint32_t slot) {
		if (slot >= forestObj.size() || slot >= forest.trees.size() || forestPickStamp[slot] == forestFrame)
			return;
		forestPickStamp[slot] = forestFrame;
		const uint32_t owner = forestOwner[slot];
		ClientGameObject* obj = forestObj[slot];
		const ForestTree& t = forest.trees[slot];
		// (a tree in the forest and visited this frame: those the drawing let go it picked itself)
		if (owner == 0 || owner >= EXT_TREE_ID_BASE || !obj || obj->id != owner || t.hidden || !t.model || forestSeen[slot] != forestFrame)
			return;
		pickObject(obj, t.model, nullptr);
	};
	// the selection box: every tree (only while it is dragged)
	if (selBoxOn) {
		for (uint32_t slot = 0; slot < (uint32_t)forestObj.size(); slot++)
			pick(slot);
		return;
	}
	// the cells along the ray, each with those round it (a tree's sphere reaches at most into
	// the next cell: its radius under a cell's less the steps' half)
	const Vector3 o = client->camera.position, d = rayDirection;
	if (forestCellStamp.size() != forestGrid.size())
		forestCellStamp.assign(forestGrid.size(), 0);
	auto visit = [&](int32_t cell) {
		if (forestCellStamp[cell] == forestFrame)
			return;
		forestCellStamp[cell] = forestFrame;
		for (uint32_t slot : forestGrid[cell])
			if (forestSlotCell[slot] == cell)
				pick(slot);
	};
	visit(FOREST_GRID * FOREST_GRID);
	const float reach = std::max(client->camera.farDist, 100.0f), step = 8.0f;
	int lastX = INT_MIN, lastZ = INT_MIN;
	for (float s = 0.0f; s <= reach; s += step) {
		const Vector3 p = o + d * s;
		if (p.y < -100.0f && d.y < 0.0f)
			break;
		const int cx = (int)std::floor(p.x / FOREST_CELL), cz = (int)std::floor(p.z / FOREST_CELL);
		if (cx == lastX && cz == lastZ)
			continue;
		lastX = cx;
		lastZ = cz;
		for (int dz = -1; dz <= 1; dz++)
			for (int dx = -1; dx <= 1; dx++) {
				const int x = std::clamp(cx + dx, 0, FOREST_GRID - 1), z = std::clamp(cz + dz, 0, FOREST_GRID - 1);
				visit(z * FOREST_GRID + x);
			}
	}
}

uint32_t ClientInterface::forestAlloc(uint32_t owner)
{
	uint32_t slot;
	if (!forestFree.empty()) {
		slot = forestFree.back();
		forestFree.pop_back();
	}
	else {
		slot = (uint32_t)forest.trees.size();
		forest.trees.emplace_back();
		forestSeen.push_back(0);
		forestOwner.push_back(0);
	}
	forestOwner[slot] = owner;
	if (slot < forestObj.size())
		forestObj[slot] = nullptr;
	return slot;
}

void ClientInterface::forestRelease(ClientGameObject* obj)
{
	if (!forestHas(obj)) {
		obj->forestSlot = -1;
		return;
	}
	const uint32_t slot = (uint32_t)obj->forestSlot;
	forest.trees[slot].hidden = true;
	forest.trees[slot].lifted = false;
	forest.markChanged(slot);
	forestOwner[slot] = 0;
	forestFree.push_back(slot);
	obj->forestSlot = -1;
	forestMembers++;
}

ClientInterface::ForestGroup* ClientInterface::forestGroupStill(const std::vector<CommonGameObject*>& group)
{
	if (!forestOn || forestAllDue || group.size() < 32)
		return nullptr;
	const GameObjBlueprint* bp = ((ClientGameObject*)group.front())->blueprint;
	auto it = forestGroups.find(&group);
	if (it == forestGroups.end())
		return nullptr;
	ForestGroup& g = it->second;
	if (!g.still || g.bp != bp || g.changes != bp->clientChanges || g.members != forestMembers || g.gen != forestGen
		|| g.size != group.size() || g.fog != fogOfWarOn())
		return nullptr;
	return &g;
}

void ClientInterface::forestGroupLearn(const std::vector<CommonGameObject*>& group)
{
	if (!forestOn || group.size() < 32) {
		if (!forestGroups.empty() && !forestOn)
			forestGroups.clear();
		return;
	}
	const GameObjBlueprint* bp = ((ClientGameObject*)group.front())->blueprint;
	ForestGroup& g = forestGroups[&group];
	g.bp = bp;
	g.changes = bp->clientChanges;
	g.members = forestMembers;
	g.gen = forestGen;
	g.size = group.size();
	g.fog = fogOfWarOn();
	g.still = true;
	g.slots.clear();
	g.objs.clear();
	g.loose.clear();
	const bool fogTrees = g.fog && !fogOfWar.tiles.empty();
	for (CommonGameObject* child : group) {
		ClientGameObject* c = (ClientGameObject*)child;
		if (!c->children.empty()) {
			g.still = false;
			break;
		}
		// in the forest, unchanged: forestStill's fast path
		if (forestHas(c) && !c->forestDirty) {
			g.slots.push_back((uint32_t)c->forestSlot);
			g.objs.push_back(c);
			continue;
		}
		// drawObject's early returns that do nothing else (devMode never has the forest)
		if (fogTrees && fogOfWar.treeHidden(c))
			continue; // (and the minimap's: as last seen)
		// the rest drawn one by one (a tree being cut, not in the forest; one not renderable,
		// with its dot on the minimap), a few of them
		if (g.loose.size() < LOOSE_MAX) {
			g.loose.push_back(c);
			continue;
		}
		g.still = false;
		break;
	}
	if (!g.still) {
		g.slots.clear();
		g.objs.clear();
		g.loose.clear();
	}
	else
		bp->clientStillGroups = true; // (its objects' changes listed from now on)
}

void ClientInterface::forestDrawMarked()
{
	std::vector<uint32_t> ids;
	ids.swap(client->forestMarks);
	if (!forestOn)
		return;
	for (uint32_t id : ids) {
		ClientGameObject* o = client->findObject(id);
		if (!o || o->drawnFrame == forestFrame || !o->parent || !o->blueprint)
			continue;
		auto c = o->parent->children.find(o->blueprint);
		if (c == o->parent->children.end())
			continue;
		auto it = forestGroups.find(&c->second);
		if (it == forestGroups.end() || it->second.skippedFrame != forestFrame)
			continue;
		drawObject(o);
		// (one of the loose ones stays drawn one by one: the group as it was)
		const std::vector<ClientGameObject*>& loose = it->second.loose;
		if (std::find(loose.begin(), loose.end(), o) == loose.end())
			forestGroupCheck(o);
	}
}

void ClientInterface::forestBegin()
{
	auto* dgfx = dynamic_cast<DiligentGfx*>(gfx);
	static const bool allowed = g_settings.value("forest", true);
	const bool on = allowed && dgfx && client->terrain && client->getLevel() && UseEnhancedRenderers(gfx) && !devMode;
	// what the trees' looks depend on beside the trees themselves: a change starts a new forest
	uint64_t h = 1469598103934665603ull;
	auto mix = [&](uint64_t v) { h = (h ^ v) * 1099511628211ull; };
	mix((uint64_t)(uintptr_t)client->getLevel());
	mix((uint64_t)(uintptr_t)client->gameSet.get());
	mix((uint64_t)(uintptr_t)client->terrain);
	mix(g_terrainTessellationActive);
	mix(fogOfWarOn());
	mix(client->environmentActive);
	mix(client->environmentSettings.seasons);
	mix(g_renderSettings.characterShadows);
	mix(g_renderSettings.realCharacterShadows);
	mix(g_renderSettings.staticShadows);
	mix(g_renderSettings.wallShadows);
	if (!on || h != forestSettings || !forestOn) {
		forest.clear();
		forestGen++;
		forestSeen.clear();
		forestOwner.clear();
		forestFree.clear();
		forestLifted.clear();
		forestSettings = h;
		forestGrid.clear();
		forestGridEntries = 0;
		forestObj.clear();
		forestSlotCell.clear();
		forestPickStamp.clear();
		forestCellStamp.clear();
		forestGroups.clear();
		forestMembers++;
	}
	forestOn = on;
	if (dgfx)
		dgfx->shadows.forest = on ? &forest : nullptr;
	if (!on)
		return;
	forestFrame++;
	// the trees lifted out last frame (hovered) back in, if still there
	for (uint32_t slot : forestLifted)
		if (slot < forest.trees.size() && forestOwner[slot] != 0 && forest.trees[slot].hidden) {
			forest.trees[slot].hidden = false;
			forest.trees[slot].lifted = false;
			forest.markChanged(slot);
		}
	forestLifted.clear();
	// what forestStill would otherwise look at per tree, by the trees it concerns: selected
	// (highlighted: not in the forest) and hidden under a building being placed, now or last frame
	auto mark = [&](uint32_t id) {
		if (ClientGameObject* o = client->findObject(id))
			o->markForest();
	};
	for (uint32_t id : forestMarked)
		mark(id);
	forestMarked.clear();
	for (const CliGORef& ref : selection)
		if (ClientGameObject* o = ref.get()) {
			o->markForest();
			forestMarked.push_back(o->id);
		}
	for (uint32_t id : stampdownHidden) {
		mark(id);
		forestMarked.push_back(id);
	}
	{
		uint32_t period = 1;
		while (period < forest.trees.size() / 1024 + 1)
			period <<= 1;
		forestDueMask = period - 1;
		forestDuePhase = (uint32_t)forestFrame & forestDueMask;
	}
	// a colour changed (a player's): every tree looked at again
	forestAllDue = forestEpochSeen != client->forestEpoch;
	forestEpochSeen = client->forestEpoch;
	if (forestWorkedOf != client->gameSet.get()) {
		forestWorkedOf = client->gameSet.get();
		forestWorkedItem = client->gameSet ? client->gameSet->items.names.getIndex("I'm Being Worked at") : -1;
	}
}

void ClientInterface::forestEnd()
{
	if (!forestOn)
		return;
	// test runs: how much of the level the drawing passed over (ForestGroup), every 500 frames
	if (BenchmarkEnabled() && ++forestPassFrames % 500 == 0) {
		printf("Benchmark forest groups: %.1f groups, %.0f objects a frame passed over (of %zu groups known)\n",
			forestPassedGroups / 500.0, forestPassedTrees / 500.0, forestGroups.size());
		forestPassedGroups = forestPassedTrees = 0;
	}
	// (its size in the log, as it grows or shrinks by a thousand)
	static size_t reported = 0;
	const size_t trees = forest.trees.size() - forestFree.size();
	if (trees > reported + 1000 || trees + 1000 < reported) {
		printf("Forest: %zu trees\n", trees);
		reported = trees;
	}
	// the trees not visited this frame are gone (not Extend map's: drawExtendedTrees keeps those)
	for (uint32_t slot = 0; slot < (uint32_t)forest.trees.size(); slot++)
		if (forestOwner[slot] != 0 && forestOwner[slot] < EXT_TREE_ID_BASE && forestSeen[slot] != forestFrame) {
			forest.trees[slot].hidden = true;
			forest.trees[slot].lifted = false;
			forest.markChanged(slot);
			forestOwner[slot] = 0;
			forestFree.push_back(slot);
			forestMembers++;
		}
}

// test runs: "benchmark": { "burnBuildings": n, "burnDamage": d } sets the n buildings drawn
// nearest the camera on fire, as the game set's "Building Fire" effects (Missiles\Fire
// Buildings\DEFAULT1-4.MESH3 and their PS_Fire_Building points) at one to three of their MI_
// points, more the more damaged (d: their integrity, 0..1; else each its own, 0.1 to 0.9): only
// drawn, nothing reaches the game, to see and time the fires (FireEffects.h)
void ClientInterface::drawBenchmarkFires()
{
	std::vector<ClientGameObject*> drawn;
	drawn.swap(s_benchFireBuildings);
	static const nlohmann::json bench = g_settings.value("benchmark", nlohmann::json::object());
	static const int wanted = bench.is_object() ? bench.value("burnBuildings", 0) : 0;
	static const float fixedDamage = bench.is_object() ? bench.value("burnDamage", -1.0f) : -1.0f;
	if (wanted <= 0 || !client->gameSet || !scene)
		return;
	const Vector3 eye = client->camera.position;
	std::sort(drawn.begin(), drawn.end(), [&](ClientGameObject* a, ClientGameObject* b) {
		return (a->position - eye).sqlen2xz() < (b->position - eye).sqlen2xz() || ((a->position - eye).sqlen2xz() == (b->position - eye).sqlen2xz() && a->id < b->id);
	});
	static const char* const fires[4] = { "Warrior Kings Game Set\\Missiles\\Fire Buildings\\DEFAULT1.MESH3",
		"Warrior Kings Game Set\\Missiles\\Fire Buildings\\DEFAULT2.MESH3", "Warrior Kings Game Set\\Missiles\\Fire Buildings\\DEFAULT3.MESH3",
		"Warrior Kings Game Set\\Missiles\\Fire Buildings\\DEFAULT4.MESH3" };
	int burning = 0;
	for (ClientGameObject* obj : drawn) {
		if (burning >= wanted)
			break;
		Model* model = obj->sceneEntity.model;
		if (!model)
			continue;
		std::vector<Vector3> points;
		for (size_t i = 0; i < model->getNumAPs(); i++)
			if (model->getAPInfo(i).tag.compare(0, 3, "MI_") == 0) {
				auto st = model->getAPState(i, obj->sceneEntity.animTime);
				points.push_back(st.position);
			}
		if (points.empty())
			continue;
		const uint32_t h = obj->id * 2654435761u;
		const float integrity = fixedDamage >= 0.0f ? std::clamp(fixedDamage, 0.0f, 1.0f) : 0.1f + 0.8f * ((h >> 8) & 255) / 255.0f;
		FireFx::SetDamage(obj->id, integrity);
		const int count = std::min((int)points.size(), integrity > 0.66f ? 1 : integrity > 0.33f ? 2 : 3);
		for (int k = 0; k < count; k++) {
			const Vector3& at = points[(h + (uint32_t)k * 7u) % points.size()];
			SceneEntity& e = attachSceneEntities.emplace_back();
			e.model = client->gameSet->modelCache.getModel(fires[(h + (uint32_t)k) % 4]);
			e.transform = Matrix::getTranslationMatrix(at) * obj->sceneEntity.transform;
			e.color = 0;
			e.flags = 0;
			e.animTime = (uint32_t)(client->timeManager.currentTime * 1000.0f);
			if (!e.model)
				continue;
			scene->add(&e);
			drawAttachmentPoints(&e, FireFx::Level() > FireFx::ORIGINAL ? obj->id : 0);
		}
		burning++;
	}
}

// the trees burning (drawObject listed them): the burning buildings' fire models in the crown,
// three of them while the fire is large, one as it dies down, each tree its own places (by its
// id); a charred tree's flames lower, as the burnt tree stands 0.7 as high. Their particles carry
// the tree's id, its fire's size FireFx::SetDamage (as a building's by its damage).
void ClientInterface::drawBurningTrees()
{
	std::vector<BurningTree> trees;
	trees.swap(s_burningTrees);
	if (trees.empty() || !client->gameSet || !scene)
		return;
	static const char* const fires[4] = { "Warrior Kings Game Set\\Missiles\\Fire Buildings\\DEFAULT1.MESH3",
		"Warrior Kings Game Set\\Missiles\\Fire Buildings\\DEFAULT2.MESH3", "Warrior Kings Game Set\\Missiles\\Fire Buildings\\DEFAULT3.MESH3",
		"Warrior Kings Game Set\\Missiles\\Fire Buildings\\DEFAULT4.MESH3" };
	for (const BurningTree& t : trees) {
		const uint32_t h = t.id * 2654435761u;
		FireFx::SetDamage(t.id, t.integrity);
		// (two at least, their animations apart: the building fire's flames come in bursts over its
		// loop, and one model alone had flames gone for seconds, the user's play test 17: "fire going
		// out, starting again, repeat for a few times then gone")
		const int count = t.integrity > 0.33f ? 2 : 3;
		const float r = std::clamp(t.radius, 1.0f, 15.0f);
		const float ground = client->terrain ? client->terrain->getHeight(t.centre.x, t.centre.z) : t.centre.y - r;
		// the flames' height through the fire (the user's play test 17: "Flames of burning trees
		// must be much higher! They must start small, then grow until they are higher than the tree,
		// then blend into the burnt tree while the flame is still higher, then the flame shall
		// shrink again and go out"): from a sixth of the tree to its peak (below), the tree blackening
		// and charred at 20 s in them, then down to nothing.
		// The building fire's sprites grown to it (FireFx::SetScale; its flames stand about
		// FLAME_H high), their emitters half the flames' height over the ground, so that they
		// stand on it.
		const float H = std::clamp(t.centre.y + r - ground, 3.0f, 30.0f);
		auto smooth = [](float a, float b, float x) { const float s = std::clamp((x - a) / (b - a), 0.0f, 1.0f); return s * s * (3 - 2 * s); };
		// (each tree its own height of flames, 1.2-1.4 times its own, grown by 12 s, held to 60 s,
		// out at 90 s: "Trees should burn longer with flames about 1,2-1,4 times the height of the
		// tree itself", the user's play test 17)
		const float peak = 1.2f + 0.2f * ((h >> 12) & 1023) / 1023.0f;
		const float tall = t.age < 12.0f ? 0.17f + (peak - 0.17f) * smooth(0.0f, 12.0f, t.age) : peak * (1.0f - smooth(60.0f, 90.0f, t.age));
		constexpr float FLAME_H = 4.0f;
		FireFx::SetScale(t.id, std::max(0.05f, tall * H / FLAME_H));
		const float y = ground + 0.5f * tall * H;
		for (int k = 0; k < count; k++) {
			const uint32_t hk = h ^ ((uint32_t)k * 0x9E3779B9u);
			const float a = (hk >> 8 & 1023) / 1023.0f * 6.2832f, d = k == 0 ? 0.0f : r * (0.25f + 0.2f * ((hk >> 20) & 255) / 255.0f);
			const Vector3 at(t.centre.x + std::cos(a) * d, y - (k == 0 ? 0.0f : r * 0.2f), t.centre.z + std::sin(a) * d);
			SceneEntity& e = attachSceneEntities.emplace_back();
			e.model = client->gameSet->modelCache.getModel(fires[(h + (uint32_t)k) % 4]);
			e.transform = Matrix::getTranslationMatrix(at);
			e.color = 0;
			e.flags = 0;
			e.animTime = (uint32_t)(client->timeManager.currentTime * 1000.0f) + (hk >> 4) % 7919u;
			if (!e.model)
				continue;
			scene->add(&e);
			// (its flames all through the fire: the building fire's model turns its flame points
			// on and off over its loop, and two or three of them at a tree had all been off at times,
			// the tree's fire going out and lighting up again, the user's play test 18: "Why cant
			// they just burn like buildings???", whose fires are many such models)
			drawAttachmentPoints(&e, FireFx::Level() > FireFx::ORIGINAL ? t.id : 0, true);
		}
	}
}

void ClientInterface::drawAttachmentPoints(SceneEntity* sceneEntity, uint32_t objid, bool emitAlways)
{
	Model* model = sceneEntity->model;
	size_t numAPs = model->getNumAPs();
	for (size_t i = 0; i < numAPs; i++) {
		const AttachmentPoint& ap = model->getAPInfo(i);
		auto state = model->getAPState(i, sceneEntity->animTime);
		if (state.on || (emitAlways && ap.path.empty() && std::string_view(ap.tag).substr(0, 3) == "PS_")) {
			// the chimneys' smoke is ChimneySmoke's (by its rules: night and winter, always, by day)
			if (StrCICompare(ap.tag, "PS_Chimney") == 0) {
			}
			else if (StrCICompare(ap.tag, "PS_Trail") == 0) {
				particlesContainer->generateTrail(state.position.transform(sceneEntity->transform), objid, client->timeManager.previousTime, client->timeManager.currentTime);
			}
			else if (std::string_view(ap.tag).substr(0, 3) == "PS_") {
				particlesContainer->generate(psCache->getPS(ap.tag.substr(3)), state.position.transform(sceneEntity->transform), objid, client->timeManager.previousTime, client->timeManager.currentTime);
			}
			if (!ap.path.empty()) {
				attachSceneEntities.emplace_back();
				auto& apse = attachSceneEntities.back();
				auto [cached, isNew] = attachmentModels.try_emplace(&ap, nullptr);
				if (isNew)
					cached->second = model->cache->getModel("Warrior Kings Game Set\\" + ap.path);
				apse.model = cached->second;
				apse.transform = Matrix::getTranslationMatrix(state.position) * sceneEntity->transform;
				apse.color = sceneEntity->color;
				apse.animTime = WindAnimTime(apse.model, (uint32_t)(client->timeManager.currentTime * 1000.0f), objid * 31u + (uint32_t)i, 1.0f);
				scene->add(&apse);
				// Recursively draw attach. points of the attach. point's model!
				drawAttachmentPoints(&apse, objid); // NOTE: Same objid kept, trail might be shared!!
			}
		}
	}
}

namespace {
	// The frame's input, set aside for the in-game menu while it is open
	struct MenuInput {
		bool keyDown[std::size(g_keyDown)], keyPressed[std::size(g_keyPressed)];
		bool mouseDown[std::size(g_mouseDown)], mousePressed[std::size(g_mousePressed)], mouseReleased[std::size(g_mouseReleased)];
		int mouseWheel = 0, mouseDoubleClicked = 0;

		template <typename T, size_t N> static void move(T (&to)[N], T (&from)[N]) {
			std::copy(std::begin(from), std::end(from), std::begin(to));
			std::fill(std::begin(from), std::end(from), T());
		}
		void take() {
			move(keyDown, g_keyDown); move(keyPressed, g_keyPressed);
			move(mouseDown, g_mouseDown); move(mousePressed, g_mousePressed); move(mouseReleased, g_mouseReleased);
			mouseWheel = std::exchange(g_mouseWheel, 0);
			mouseDoubleClicked = std::exchange(g_mouseDoubleClicked, 0);
		}
		void give() {
			move(g_keyDown, keyDown); move(g_keyPressed, keyPressed);
			move(g_mouseDown, mouseDown); move(g_mousePressed, mousePressed); move(g_mouseReleased, mouseReleased);
			g_mouseWheel = mouseWheel;
			g_mouseDoubleClicked = mouseDoubleClicked;
		}
		// the mouse only (a game text window under the cursor, or a modal one): the keys stay
		// with the game
		void takeMouse() {
			move(mouseDown, g_mouseDown); move(mousePressed, g_mousePressed); move(mouseReleased, g_mouseReleased);
			mouseWheel = std::exchange(g_mouseWheel, 0);
			mouseDoubleClicked = std::exchange(g_mouseDoubleClicked, 0);
		}
		void giveMouse() {
			move(g_mouseDown, mouseDown); move(g_mousePressed, mousePressed); move(g_mouseReleased, mouseReleased);
			g_mouseWheel = mouseWheel;
			g_mouseDoubleClicked = mouseDoubleClicked;
		}
	};
}

void ClientInterface::chatFrame()
{
	const uint32_t now = SDL_GetTicks();
	// (chatSeen counts every line, those the client let go too: chatTrimmed)
	const size_t trimmed = client->chatTrimmed;
	if (chatSeen == (size_t)-1)
		chatSeen = trimmed + client->chatMessages.size();
	chatSeen = std::max(chatSeen, trimmed);
	for (; chatSeen < trimmed + client->chatMessages.size(); chatSeen++) {
		const std::string& msg = client->chatMessages[chatSeen - trimmed];
		if (!msg.empty() && msg[0] != '!') // script lines (tests, the debugger)
			chatLines.push_back({ HostChatText(msg), now });
	}
	if (chatLines.size() > 50)
		chatLines.erase(chatLines.begin(), chatLines.end() - 50);
	// test runs: "lobbyTest": { ..., "gameChat": "<text>" } says it once the game has run 3 seconds
	// (one taking a spectator's place, "takeSeat": 0, once it watches: its line to the spectators)
	static bool said = false;
	const nlohmann::json lobbyTest = said ? nlohmann::json() : g_settings.value("lobbyTest", nlohmann::json::object());
	if (!said && client->timeManager.currentTime > 3.0f && client->serverLink && (lobbyTest.value("takeSeat", -1) != 0 || client->spectator)) {
		said = true;
		if (const std::string text = lobbyTest.value("gameChat", std::string()); !text.empty())
			client->sendMessage(g_settings.value("playerName", std::string("Player")) + (client->spectator ? " (spectators): " : ": ") + text);
		// "gameChatAllies": the same, to the allies only
		if (const std::string text = g_settings.value("lobbyTest", nlohmann::json::object()).value("gameChatAllies", std::string()); !text.empty())
			client->sendMessage("\x01" + g_settings.value("playerName", std::string("Player")) + " (to allies): " + text);
		// "gameChatFlood": n: n lines of 400 letters at once (the host takes 5 at once, 250 bytes each)
		for (int n = g_settings.value("lobbyTest", nlohmann::json::object()).value("gameChatFlood", 0), k = 0; k < n; k++)
			client->sendMessage(g_settings.value("playerName", std::string("Player")) + ": flood " + std::to_string(k) + " " + std::string(400, 'w'));
		// "gameMessageFlood": n: n harmless messages for the turns at once (a cancel of no command)
		// and one of 1000 bytes, as a changed client's (a lockstep host drops all past its burst)
		if (const int n = g_settings.value("lobbyTest", nlohmann::json::object()).value("gameMessageFlood", 0); n > 0 && client->serverLink) {
			for (int k = 0; k < n; k++) {
				NetPacketWriter msg(NETSRVMSG_CANCEL_COMMAND);
				msg.writeUint32(0);
				msg.writeUint32(0xffffffffu);
				client->serverLink->send(msg);
			}
			std::string big(1, (char)NETSRVMSG_CANCEL_COMMAND);
			big.append(999, '\0');
			client->serverLink->send(NetPacket(big));
		}
		// "gameCommand": "!<action>": a script action as is (the host's only: Server's NETSRVMSG_TEST)
		if (const std::string command = g_settings.value("lobbyTest", nlohmann::json::object()).value("gameCommand", std::string()); !command.empty())
			client->sendMessage(command);
	}
	// "gameFormation": true: the host makes 6 spearmen, 6 archers and 4 knights by its first units (4
	// s), then a formation of all its units (6 s) that walks off (12 s): test_lockstep's own options
	{
		static int stage = g_settings.value("lobbyTest", nlohmann::json::object()).value("gameFormation", false) ? 0 : 3;
		static const float at[3] = { 4.0f, 6.0f, 12.0f };
		if (stage < 3 && client->timeManager.currentTime > at[stage] && client->serverLink && client->clientPlayer) {
			std::vector<ClientGameObject*> units;
			ClientGameObject* formation = nullptr;
			std::set<const GameObjBlueprint*> kinds;
			Vector3 centre;
			for (const auto& [type, children] : client->clientPlayer->children)
				for (CommonGameObject* c : children) {
					if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
						formation = (ClientGameObject*)c;
					if (c->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER)
						continue;
					units.push_back((ClientGameObject*)c);
					kinds.insert(c->blueprint);
					centre += c->position;
				}
			if (!units.empty())
				centre = centre / (float)units.size();
			if (stage == 0) {
				const char* const made[3] = { "Spearman", "Archer", "Knight" };
				for (int k = 0; k < 16; k++) {
					char line[200];
					snprintf(line, sizeof(line), "!CREATE_OBJECT CHARACTER \"%s\" ABSOLUTE_POSITION %.1f %.1f %.1f 0 0", made[k < 6 ? 0 : k < 12 ? 1 : 2],
						centre.x + (k % 4) * 3.0f, centre.y, centre.z + (k / 4) * 3.0f);
					client->sendMessage(line);
				}
			}
			else if (stage == 1) {
				for (ClientGameObject* u : units)
					client->sendPutUnitIntoNewFormation(u);
				client->sendCreateNewFormation();
				printf("Lobby test: a formation of %zu units of %zu kinds\n", units.size(), kinds.size());
			}
			else if (const int move = client->gameSet->commands.names.getIndex("Move"); formation && move >= 0)
				client->sendCommand(formation, &client->gameSet->commands[move], Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, nullptr, formation->position + Vector3(30, 0, 30));
			stage++;
		}
	}
	// "gameScreenshot": "<path>": the screen 2 seconds after the chat shows "gameScreenshotLines"
	// lines (default 1), once (the chat lines' look on each computer)
	{
		static bool shot = false;
		const nlohmann::json test = shot ? nlohmann::json() : g_settings.value("lobbyTest", nlohmann::json::object());
		if (!shot && !test.value("gameScreenshot", std::string()).empty()
			&& chatLines.size() >= (size_t)std::max(1, test.value("gameScreenshotLines", 1))
			&& now - chatLines.back().second > 2000) {
			shot = true;
			chatScreenshot = test.value("gameScreenshot", std::string());
		}
	}

	// (while typing, Enter sends and Esc closes, whatever the chat key is)
	const bool enter = g_keyPressed[SDL_SCANCODE_RETURN] || g_keyPressed[SDL_SCANCODE_KP_ENTER];
	if (chatOpen) {
		if (g_keyPressed[SDL_SCANCODE_ESCAPE])
			chatOpen = false;
		else if (enter) {
			// to the allies: "\x01" first, which the server takes off (Server: NETSRVMSG_TEST)
			const std::string name = g_settings.value("playerName", std::string("Player"));
			// a spectator's: to the spectators only (the host relays it: Server::spectatorChat)
			if (chatInput[0] && client->serverLink)
				client->sendMessage(client->spectator ? name + " (spectators): " + chatInput
					: chatAllies ? "\x01" + name + " (to allies): " + chatInput : name + ": " + chatInput);
			chatOpen = false;
		}
		else if (g_keyPressed[SDL_SCANCODE_TAB] && !client->spectator) {
			chatAllies = !chatAllies;
			chatFocus = true; // (the typing line keeps the keys: Tab would move ImGui's focus on)
		}
		// while typing, the game gets no keys (Esc doesn't open the menu)
		std::fill(std::begin(g_keyDown), std::end(g_keyDown), false);
		std::fill(std::begin(g_keyPressed), std::end(g_keyPressed), false);
	}
	else if (KeyPressed(KeyAction::Chat) && !ImGui::GetIO().WantTextInput) {
		chatOpen = chatFocus = true;
		chatInput[0] = 0;
		for (int s = 0; s < KEY_SLOTS; s++)
			if (const KeyChord c = GetKeyBinding(KeyAction::Chat, s); !c.empty() && c.key < (int)std::size(g_keyPressed))
				g_keyPressed[c.key] = false;
	}

}

// The chat's messages and its typing line (in the ImGui frame)
void ClientInterface::chatDraw()
{
	const uint32_t now = SDL_GetTicks();
	// the last messages (all of the last ones while typing), fading out after 15 seconds
	const ImGuiIO& io = ImGui::GetIO();
	const float size = std::max(14.0f, std::round(io.DisplaySize.y / 48.0f));
	const float x = std::round(io.DisplaySize.x * 0.01f);
	// (under the game speed's line, the HUD script's at y 88: ClientUIScript.lua)
	float y = std::max(std::round(io.DisplaySize.y * 0.1f), std::round(88.0f + ImGui::GetFontSize() + 6.0f));
	ImDrawList* dl = ImGui::GetForegroundDrawList();
	const size_t first = chatLines.size() > 8 ? chatLines.size() - 8 : 0;
	for (size_t i = first; i < chatLines.size(); i++) {
		const uint32_t age = now - chatLines[i].second;
		if (!chatOpen && age > 15000)
			continue;
		const int alpha = chatOpen ? 255 : (int)(255 * std::clamp((15000 - age) / 2000.0f, 0.0f, 1.0f));
		// (a line to the allies only in pale blue, the spectators' in pale grey)
		const bool allies = chatLines[i].first.find(" (to allies): ") != std::string::npos;
		const bool spectators = chatLines[i].first.find(" (spectators): ") != std::string::npos;
		// (sent in English, as the host checks it: shown in this player's language)
		std::string line = chatLines[i].first;
		if (allies)
			line.replace(line.find(" (to allies): "), 14, Tr("chat.mark.allies", " (to allies): "));
		else if (spectators)
			line.replace(line.find(" (spectators): "), 15, Tr("chat.mark.spectators", " (spectators): "));
		const char* text = line.c_str();
		// (on a dim band, readable on the bright sky and snow)
		const float width = ImGui::GetFont()->CalcTextSizeA(size, FLT_MAX, 0.0f, text).x;
		dl->AddRectFilled(ImVec2(x - 4, y - 1), ImVec2(x + width + 5, y + size + 1), IM_COL32(0, 0, 0, alpha * 2 / 5), 3.0f);
		dl->AddText(ImGui::GetFont(), size, ImVec2(x + 1, y + 1), IM_COL32(0, 0, 0, alpha), text);
		dl->AddText(ImGui::GetFont(), size, ImVec2(x, y), allies ? IM_COL32(140, 215, 255, alpha)
			: spectators ? IM_COL32(200, 200, 210, alpha) : IM_COL32(255, 230, 150, alpha), text);
		y += std::round(size * 1.15f);
	}
	if (chatOpen) {
		ImGui::SetNextWindowPos(ImVec2(x, y + size * 0.3f));
		ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x * 0.4f, 0));
		ImGui::SetNextWindowBgAlpha(0.6f);
		ImGui::Begin("##chat", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove);
		if (client->spectator)
			ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.85f, 1.0f), "%s", Tr("chat.to-spectators", "To spectators:").c_str());
		else if (chatAllies)
			ImGui::TextColored(ImVec4(0.55f, 0.85f, 1.0f, 1.0f), "%s", Tr("chat.to-allies", "To allies:").c_str());
		else
			ImGui::TextUnformatted(Tr("chat.say", "Say:").c_str());
		ImGui::SameLine();
		if (chatFocus) {
			ImGui::SetKeyboardFocusHere();
			chatFocus = false;
		}
		ImGui::SetNextItemWidth(-1);
		ImGui::InputText("##say", chatInput, sizeof(chatInput));
		ImGui::End();
	}
}

// Control groups: Ctrl+0-9 (top row or keypad 1-9; keypad 0 turns the camera) stores the
// selection, the digit alone selects it again without the units lost since, and the same
// digit twice within 400 ms also centres the camera on them
void ClientInterface::controlGroupKeys()
{
	if (chatOpen || ImGui::GetIO().WantTextInput)
		return;
	// (the key bindings' groups 1-9 then 0; group numbers here 0-9 as the digits)
	int group = -1;
	bool store = false;
	for (int k = 0; k < 10 && group == -1; k++) {
		if (KeyPressed((KeyAction)((int)KeyAction::GroupStore1 + k)))
			group = (k + 1) % 10, store = true;
		else if (KeyPressed((KeyAction)((int)KeyAction::GroupSelect1 + k)))
			group = (k + 1) % 10;
	}
	if (group == -1)
		return;
	std::unordered_set<CliGORef>& stored = controlGroups[group];
	auto usable = [&](ClientGameObject* obj) {
		return obj && !(obj->flags & ClientGameObject::fTerminated) && (obj->flags & ClientGameObject::fSelectable)
			&& obj->getPlayer() == client->clientPlayer;
	};
	for (auto it = stored.begin(); it != stored.end();)
		it = usable(it->get()) ? std::next(it) : stored.erase(it);
	if (store) {
		stored.clear();
		for (const CliGORef& ref : selection)
			if (usable(ref.get()))
				stored.insert(ref);
		lastGroupRecalled = -1;
		if (BenchmarkEnabled())
			printf("CONTROLGROUP store %d: %zu\n", group, stored.size());
		return;
	}
	if (stored.empty())
		return;
	selection = stored;
	const uint64_t now = SDL_GetTicks();
	const bool twice = lastGroupRecalled == group && now - lastGroupRecallTicks < 400;
	lastGroupRecalled = twice ? -1 : group;
	lastGroupRecallTicks = now;
	if (BenchmarkEnabled())
		printf("CONTROLGROUP recall %d: %zu\n", group, selection.size());
	if (!twice || !client->terrain)
		return;
	// where the camera looks moved to the group's middle, as a minimap click does
	Vector3 centre(0, 0, 0);
	for (const CliGORef& ref : selection)
		centre += ref->position;
	centre = centre / (float)selection.size();
	Camera& cam = client->camera;
	Vector3 lookAt = cam.position;
	if (cam.direction.y < -0.01f) {
		const float groundY = client->terrain->getHeight(cam.position.x, cam.position.z);
		lookAt = cam.position + cam.direction * ((cam.position.y - groundY) / -cam.direction.y);
	}
	cam.position.x += centre.x - lookAt.x;
	cam.position.z += centre.z - lookAt.z;
	if (BenchmarkEnabled())
		printf("CONTROLGROUP centre %d: group at %.1f %.1f, camera looked at %.1f %.1f\n", group, centre.x, centre.z, lookAt.x, lookAt.z);
}

void ClientInterface::iter()
{
	setUpAgentWorld();
	// the help: the game's screen for F1 over nothing, the game set for its names and numbers
	Help::SetScreen("ui/hud");
	Help::SetGame(client->gameSet.get(), client->gameSet ? &lang : nullptr);
	Help::SetHovered({});
	ZoneScoped;
	static uint32_t oldCliTime = SDL_GetTicks();
	uint32_t cliTime = SDL_GetTicks();
	uint32_t cliDeltaTime = cliTime - oldCliTime;
	if (cliDeltaTime > 1000u) cliDeltaTime = 100u;
	oldCliTime = cliTime;

	static Vector3 peapos(0, 0, 0);
	static bool showTerrain = true;

	static WndCursor *arrowCursor;
	static WndCursor *currentCursor = nullptr;
	if (firstFrame) {
		firstFrame = false;
		//arrowCursor = WndCreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
		arrowCursor = WndCreateCursor("Interface\\C_DEFAULT.TGA");
		WndSetCursor(arrowCursor);
		currentCursor = arrowCursor;
		if (!languageLoaded)
			lang.load("Languages\\Language.txt");
		languageLoaded = true;
	}
	// the cheat keys of the key bindings (F1, F2, F9 by default) work as this says, whatever key
	// they are bound to
	SetKeyCheatGate([this]() { return cheatKeysAllowed(); });
	prepareLevelBeforeFrame();
	// (from here a frame is being built: LoadingTick draws none)
	LoadingSetInFrame(true);

	// The in-game menu (Esc): while it is open, it gets the frame's input and the game none
	FrontEnd* frontEnd = FrontEnd::get();
	if (!singlePlayer && client->getLevel() && !(frontEnd && frontEnd->isOpen()))
		chatFrame();
	// Esc, or the top bar's Settings button (openInGameMenu from the HUD script, the frame before)
	const bool menuRequested = openMenuRequested;
	openMenuRequested = false;
	// the window's close button (FrontEnd::askQuit): the menu opened as for Esc, the question over it
	const bool quitAsked = frontEnd && frontEnd->takeQuitPending();
	if (quitAsked && !client->getLevel())
		g_windowQuit = true;
	if (frontEnd && !frontEnd->isOpen() && (KeyPressed(KeyAction::OpenMenu) || menuRequested || quitAsked) && client->getLevel()) {
		frontEnd->setSinglePlayer(singlePlayer);
		frontEnd->setCanSave((bool)saveGame);
		frontEnd->open("ingame");
		if (singlePlayer && !client->timeManager.paused) {
			client->sendPauseRequest(true);
			menuPausedGame = true;
		}
		if (quitAsked && !frontEnd->askQuit(true))
			g_windowQuit = true;
	}
	// DISPLAY_SAVE_GAME_MENU (mods): the in-game menu's Save screen, pausing a single-player game
	if (client->saveMenuRequested) {
		client->saveMenuRequested = false;
		if (frontEnd && !frontEnd->isOpen() && saveGame && client->getLevel()) {
			frontEnd->setSinglePlayer(singlePlayer);
			frontEnd->setCanSave(true);
			frontEnd->open("ingame");
			frontEnd->open("save");
			if (singlePlayer && !client->timeManager.paused) {
				client->sendPauseRequest(true);
				menuPausedGame = true;
			}
		}
	}
	// PLAY_LOOPED_SOUND (mods): the latest looped sounds (up to four), at their targets, in the
	// sound player's last loop slots
	if (SoundPlayer* sp = SoundPlayer::getSoundPlayer()) {
		auto& loops = client->loopedSounds;
		loops.erase(std::remove_if(loops.begin(), loops.end(), [this](const Client::LoopedSound& l) {
			return !client->findObject(l.source) || !client->findObject(l.target); }), loops.end());
		for (int k = 0; k < SoundPlayer::MAX_LOOPS; k++) {
			const int slot = SoundPlayer::MAX_LOOPS - 1 - k;
			bool playing = false;
			if (k < (int)loops.size()) {
				const Client::LoopedSound& l = loops[loops.size() - 1 - k];
				ClientGameObject* from = client->findObject(l.source);
				ClientGameObject* to = client->findObject(l.target);
				const bool toPlayer = to->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER;
				const Vector3 at = toPlayer ? client->camera.position : to->position;
				const auto [path, refDist, maxDist] = from->blueprint->getSound(l.soundTag, from->subtype, (at - client->camera.position).len3());
				if (!path.empty()) {
					sp->setLoop(slot, "Warrior Kings Game Set\\Sounds\\" + path, at, toPlayer ? 1000.0f : refDist, 1.0f, 1.0f);
					playing = true;
				}
			}
			if (!playing)
				sp->setLoop(slot, "", Vector3(), 1.0f, 0.0f, 1.0f);
		}
	}
	// Test runs: "benchmark": { ..., "openMenu": [screens] } shows the in-game menu in the screenshot
	if (frontEnd && BenchmarkEnabled() && client->getLevel() && !frontEnd->isOpen()) {
		static bool opened = false;
		const auto screens = g_settings.value("benchmark", nlohmann::json::object()).value("openMenu", nlohmann::json::array());
		if (!opened && !screens.empty()) {
			opened = true;
			for (const auto& screen : screens)
				frontEnd->open(screen.get<std::string>());
		}
	}
	// Test runs: "benchmark": { ..., "saveAs": "<name>" } saves the game once it has run 2 seconds
	// ("saveAfter": <seconds> for another time; counted from the first frame's game time, so a
	// loaded save runs that long too and isn't saved at once)
	static float benchmarkStartTime = -1.0f;
	if (BenchmarkEnabled() && client->getLevel() && benchmarkStartTime < 0.0f)
		benchmarkStartTime = client->timeManager.currentTime;
	if (frontEnd && BenchmarkEnabled() && client->getLevel() && client->timeManager.currentTime - benchmarkStartTime
		> g_settings.value("benchmark", nlohmann::json::object()).value("saveAfter", 2.0f)) {
		static bool saved = false;
		const std::string name = g_settings.value("benchmark", nlohmann::json::object()).value("saveAs", std::string());
		if (!saved && !name.empty()) {
			saved = true;
			saveRequested(name);
		}
	}
	// Test runs: "benchmark": { ..., "script": [seconds, "<action>"] } runs a script action (on the
	// server, through the script chat) once the game has run that long
	// (or a list of such pairs)
	if (BenchmarkEnabled() && client->getLevel()) {
		static size_t ran = 0;
		nlohmann::json script = g_settings.value("benchmark", nlohmann::json::object()).value("script", nlohmann::json());
		if (script.is_array() && script.size() == 2 && script[0].is_number())
			script = nlohmann::json::array({ script });
		while (script.is_array() && ran < script.size() && script[ran].is_array() && script[ran].size() == 2
			&& client->timeManager.currentTime > script[ran][0].get<float>())
			client->sendMessage("!" + script[ran++][1].get<std::string>());
	}
	// the ground a building levelled, drawn anew
	if (waterDesignChanged && terrainRenderer) {
		waterDesignChanged = false;
		applyWaterDesign();
	}
	// Test runs: "benchmark": { ..., "extendMapAt": [[seconds, setting], ...] } switches Extend
	// map (0 Off ... 3 Horizon) in the running game, as the options do; each time, 2 s after, the
	// forest slots its trees hold (none with the extension off)
	if (BenchmarkEnabled()) {
		static size_t extAt = 0;
		static uint32_t countAt = 0, startAt = 0;
		const nlohmann::json at = g_settings.value("benchmark", nlohmann::json::object()).value("extendMapAt", nlohmann::json());
		const uint32_t now = SDL_GetTicks();
		if (!startAt)
			startAt = now;
		// (seconds of real time from the first frame: the renderer's rebuilds take their own)
		if (at.is_array() && extAt < at.size() && at[extAt].is_array() && at[extAt].size() == 2
			&& (now - startAt) / 1000.0f > at[extAt][0].get<float>()) {
			g_renderSettings.extendMap = std::clamp(at[extAt][1].get<int>(), 0, 3);
			g_renderSettings.applyExtendMap();
			printf("EXTENDMAPAT %zu: Extend map %d\n", extAt, g_renderSettings.extendMap);
			extAt++;
			countAt = now + 2000;
		}
		if (countAt && now > countAt) {
			countAt = 0;
			size_t owned = 0;
			for (size_t s = 0; s < forestOwner.size() && s < forest.trees.size(); s++)
				owned += forestOwner[s] >= EXT_TREE_ID_BASE && !forest.trees[s].hidden;
			size_t shown = 0;
			for (const ForestTree& t : forest.trees)
				shown += !t.hidden;
			printf("EXTENDMAPAT trees: %zu of the extension's in the forest (%zu entities), %zu shown in all, extension %d tiles %d rings\n",
				owned, extTreeEntities.size(), shown, terrainRenderer ? terrainRenderer->extendedTiles() : -1,
				terrainRenderer ? terrainRenderer->extendedFarRings() : -1);
		}
	}
	// Extend map switched on or off, or the map editor opened or closed (it has none): the
	// terrain renderer made again
	if (terrainRenderer && client->terrain && UseEnhancedRenderers(gfx)
		&& (terrainRenderer->extendedTiles() != wantedExtendTiles() || terrainRenderer->extendedFarRings() != wantedFarRings()
			|| (wantedFarRings() > 0 && (terrainRenderer->extendedDetail() != g_renderSettings.appliedExtendMapDetail
				|| terrainRenderer->extendedShadows() != g_renderSettings.appliedExtendMapShadows)))) {
		delete terrainRenderer;
		terrainRenderer = makeTerrainRenderer();
	}
	// Test runs: "benchmark": { ..., "levelGround": [x, z, tiles, raise, frame] } sets the ground round
	// (x, z) flat, that much higher than it was there, in that frame of the map (as a building placed
	// does; the picture alone: the server's ground stays)
	if (BenchmarkEnabled() && client->terrain && terrainRenderer) {
		static const nlohmann::json level = g_settings.value("benchmark", nlohmann::json()).value("levelGround", nlohmann::json());
		static int at = 0;
		if (level.is_array() && level.size() == 5 && at++ == level[4].get<int>()) {
			Terrain& t = *client->terrain;
			const int stride = t.width + 1, r = level[2].get<int>();
			const int cx = (int)(level[0].get<float>() / 5.0f) + t.edge, cz = (int)(level[1].get<float>() / 5.0f) + t.edge;
			if (cx - r >= 0 && cz - r >= 0 && cx + r <= t.width && cz + r <= t.height) {
				const float steps = t.heightSteps(cz * stride + cx) + level[3].get<float>() / t.scale;
				for (int z = cz - r; z <= cz + r; z++)
					for (int x = cx - r; x <= cx + r; x++) {
						t.setHeightSteps(z * stride + x, steps);
						heightChanged(x, z, stride, t.height + 1);
					}
				terrainHeightsChanged = true;
				printf("Benchmark: ground levelled at (%.0f, %.0f) to %.2f in frame %d (map edge %d tiles)\n", level[0].get<float>(), level[1].get<float>(), steps * t.scale, at - 1, t.edge);
			}
		}
	}
	if (terrainHeightsChanged && terrainRenderer && SDL_GetTicks() - terrainHeightsRefreshed >= 250) {
		terrainHeightsChanged = false;
		terrainHeightsRefreshed = SDL_GetTicks();
		// only the tiles around the vertices that changed (else the whole map: ~185 MB of vertices
		// on the Great Britain maps)
		const auto t0 = std::chrono::steady_clock::now();
		const int tiles = (int)heightBlocks.size();
		bool ok = true;
		if (heightBlocks.empty())
			ok = terrainRenderer->updateHeights();
		const int across = std::max(heightBlocksAcross, 1);
		for (uint32_t b : heightBlocks) {
			if (!ok)
				break;
			const int x0 = (int)(b % across) * HEIGHT_BLOCK, z0 = (int)(b / across) * HEIGHT_BLOCK;
			ok = terrainRenderer->updateHeightsIn(x0, z0, std::min(x0 + HEIGHT_BLOCK - 1, (int)client->terrain->width),
				std::min(z0 + HEIGHT_BLOCK - 1, (int)client->terrain->height));
		}
		for (uint32_t b : heightBlocks)
			heightBlockMarked[b] = 0;
		heightBlocks.clear();
		if (!ok) {
			delete terrainRenderer;
			terrainRenderer = makeTerrainRenderer();
		}
		if (BenchmarkEnabled()) {
			static int count = 0;
			static double totalMs = 0, maxMs = 0;
			const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
			count++;
			totalMs += ms;
			maxMs = std::max(maxMs, ms);
			if (count <= 3 || (count & (count - 1)) == 0)
				printf("Benchmark ground levelled: %d blocks of 16 x 16 vertices drawn anew in %.2f ms (%d updates, %.2f ms on average, %.2f ms at most)\n",
					tiles, ms, count, totalMs / count, maxMs);
		}
	}
	// Test runs: "benchmark": { ..., "peasantActivity": 0 or 1 } opens the peasant activity interface
	if (BenchmarkEnabled() && peasantActivityMode == -1) {
		static bool applied = false;
		if (!applied) {
			applied = true;
			peasantActivityMode = g_settings.value("benchmark", nlohmann::json::object()).value("peasantActivity", -1);
		}
	}
	// Test runs: "benchmark": { ..., "selectActivity": <row 1-5> } clicks that peasant activity
	// row's icon once the level has been drawn 120 frames (paused runs too), and prints how many
	// it selected
	static int framesForActivity = 0;
	if (BenchmarkEnabled() && client->getLevel() && ++framesForActivity > 120) {
		static bool clicked = false;
		const int row = g_settings.value("benchmark", nlohmann::json::object()).value("selectActivity", 0);
		if (!clicked && row > 0) {
			clicked = true;
			printf("ACTIVITY row %d selected %d\n", row, selectPeasantsByActivity(row));
			fflush(stdout);
		}
	}
	// Test runs: "benchmark": { ..., "select": "<blueprint>" } selects the player's first object of
	// that type (once it is found, so that the selection can be emptied again)
	static bool benchmarkSelected = false;
	if (BenchmarkEnabled() && client->getLevel() && selection.empty() && !benchmarkSelected) {
		const std::string name = g_settings.value("benchmark", nlohmann::json::object()).value("select", std::string());
		// (by type the client player's, so it needs one; "#<id>" any object)
		if (!name.empty() && (name[0] == '#' || client->clientPlayer)) {
			ClientGameObject* found = nullptr;
			auto search = [&](ClientGameObject* obj, auto& self) -> void {
				if (found)
					return;
				if (obj->blueprint->name == name) {
					found = obj;
					return;
				}
				for (const auto& [type, children] : obj->children)
					for (CommonGameObject* child : children)
						self(child->dyncast<ClientGameObject>(), self);
			};
			// ("#<id>": that object, any player's, e.g. test 115's formation in "Mixed Formation.sav")
			if (name[0] == '#')
				found = client->findObject((uint32_t)std::strtoul(name.c_str() + 1, nullptr, 10));
			else
				search(client->clientPlayer.get(), search);
			if (found) {
				selection.insert(found);
				benchmarkSelected = true;
				printf("BENCHMARK selected %s %u\n", found->blueprint->name.c_str(), found->id);
				fflush(stdout);
			}
		}
	}
	// Test runs: "benchmark": { ..., "moveQueue": [[x, z], ...] } sends the selection ("select")
	// to those points once: the first as a right-click, the others with Shift (queued)
	static bool benchmarkMoved = false;
	if (BenchmarkEnabled() && benchmarkSelected && !benchmarkMoved && client->gameSet && client->terrain) {
		benchmarkMoved = true;
		const auto points = g_settings.value("benchmark", nlohmann::json::object()).value("moveQueue", nlohmann::json::array());
		const int move = client->gameSet->commands.names.getIndex("Move");
		const bool shift = g_modShift;
		for (size_t i = 0; move >= 0 && i < points.size(); i++) {
			const float x = points[i].at(0).get<float>(), z = points[i].at(1).get<float>();
			g_modShift = i > 0;
			sendRightClickCommand(const_cast<Command*>(&client->gameSet->commands[move]), nullptr, Vector3(x, client->terrain->getHeight(x, z), z), Vector3(-1, 0, 0));
		}
		g_modShift = shift;
	}
	const bool menuOpen = frontEnd && frontEnd->isOpen();
	static MenuInput menuInput;
	// a game text window (or the objectives) under the mouse, or a modal one: it gets the
	// mouse, the game none
	const bool windowsTakeMouse = !menuOpen && frontEnd && frontEnd->gameWindowsWantMouse(UiMouseX(), UiMouseY());
	// DISABLE_GAME_INTERFACE (a campaign level's intro, its end): the game gets no keys and no
	// mouse, only Esc for the menu; the game's windows still get them (given back below)
	const bool interfaceLocked = !menuOpen && !replayMode && !client->gameInterfaceEnabled;
	if (menuOpen)
		menuInput.take();
	else if (interfaceLocked) {
		menuInput.take();
		std::swap(g_keyPressed[SDL_SCANCODE_ESCAPE], menuInput.keyPressed[SDL_SCANCODE_ESCAPE]);
		std::swap(g_keyDown[SDL_SCANCODE_ESCAPE], menuInput.keyDown[SDL_SCANCODE_ESCAPE]);
	}
	else if (windowsTakeMouse)
		menuInput.takeMouse();

	//----- Command cursors -----//
	TracyCZoneN(zoneInput, "Input and commands", 1);

	static Command* selectedCursorCommand = nullptr;
	WndCursor *nextCursor = nullptr;
	Command *rightClickCommand = nullptr;
	static std::vector<std::pair<WndCursor*, Command*>> availableCursorCommands;
	availableCursorCommands.clear();
	// The right-click's target: the object under the cursor, but not one of the selection's own, a
	// selected unit or a member of a selected formation: a right-click inside a formation is a
	// point on the ground, a Move there (it gave the formation "Follow" on its own member, and it
	// went round in circles after it, the play test's FormationBug1 save, 2026-11-19)
	ClientGameObject* cursorTarget = nextSelectedObject;
	if (cursorTarget)
		for (ClientGameObject* sel : selection)
			if (sel && (sel == cursorTarget || cursorTarget->getParent() == sel)) {
				cursorTarget = nullptr;
				break;
			}
	{
		static std::vector<ClientGameObject*> selected;
		selected.clear();
		for (ClientGameObject* sel : selection)
			if (sel)
				selected.push_back(sel);
		availableCursorCommands = FindCursorCommands(client, selected, cursorTarget);
		if (!availableCursorCommands.empty()) {
			nextCursor = availableCursorCommands[0].first;
			rightClickCommand = availableCursorCommands[0].second;
		}
	}
	if (selectedCursorCommand) {
		// if a specfic cursor command is selected, check that it is still valid, and use it instead
		auto it = std::find_if(availableCursorCommands.begin(), availableCursorCommands.end(), [](auto& pair) {return pair.second == selectedCursorCommand; });
		if (it != availableCursorCommands.end()) {
			nextCursor = it->first;
			rightClickCommand = it->second;
		}
	}
	// F or G held (WKB.exe's Hot Keys.cpp): the right-click follows or guards where it can
	for (const auto& [held, name] : { std::pair(KeyAction::Follow, "Follow"), std::pair(KeyAction::Guard, "Guard") })
		if (KeyDown(held) && !ImGui::GetIO().WantTextInput) {
			auto it = std::find_if(availableCursorCommands.begin(), availableCursorCommands.end(),
				[&](auto& pair) { return pair.second && client->gameSet->commands.getString(pair.second) == name; });
			if (it != availableCursorCommands.end()) {
				nextCursor = it->first;
				rightClickCommand = it->second;
			}
		}
	// R held: the patrol cursor (Shift: the waypoint one)
	const bool patrolHeld = KeyDown(KeyAction::Patrol) && !ImGui::GetIO().WantTextInput && !selection.empty() && !stampdownBlueprint;
	if (patrolHeld) {
		static WndCursor* patrolCursor = WndCreateCursor("interface\\C_Patrol.tga");
		static WndCursor* waypointCursor = WndCreateCursor("interface\\C_Waypoint.tga");
		if (WndCursor* c = g_modShift ? waypointCursor : patrolCursor)
			nextCursor = c;
	}
	if (!nextCursor)
		nextCursor = arrowCursor;
	if (nextCursor) {
		if (nextCursor != currentCursor) {
			currentCursor = nextCursor;
			WndSetCursor(currentCursor);
			shownCursor = currentCursor; // (agent control's "observe")
			// test runs: the hover cursor's command, each time it changes
			if (BenchmarkEnabled())
				printf("CURSOR %s %s over %s\n", rightClickCommand ? client->gameSet->commands.getString(rightClickCommand).c_str() : "-",
					WndCursorPath(currentCursor), nextSelectedObject ? nextSelectedObject->blueprint->name.c_str() : "the ground");
		}
	}

	//----- Input -----//

	Vector3 forward = client->camera.direction.normal2xz();
	Vector3 strafe = forward.cross(Vector3(0, 1, 0));
	// Test runs: "benchmark": { ..., "wheelTest": [ { "wheel": n, "shift": bool }, ... ] } turns
	// the wheel n notches (Shift held or not), one step every 10 frames after the first 120, and
	// prints how far each one moved the camera (or the fixed camera's zoom)
	static bool wheelTestShift = false;
	int wheelTestStep = -1;
	if (BenchmarkEnabled() && client->getLevel()) {
		static const nlohmann::json steps = g_settings.value("benchmark", nlohmann::json::object()).value("wheelTest", nlohmann::json::array());
		static size_t step = 0;
		static int frame = 0;
		if (wheelTestShift) {
			g_keyDown[SDL_SCANCODE_LSHIFT] = false;
			wheelTestShift = false;
		}
		if (++frame > 120 && step < steps.size() && frame % 10 == 0) {
			g_mouseWheel = steps[step].value("wheel", 1);
			wheelTestShift = steps[step].value("shift", false);
			if (wheelTestShift)
				g_keyDown[SDL_SCANCODE_LSHIFT] = true;
			wheelTestStep = (int)step++;
		}
	}
	const float wheelTestY = client->camera.position.y;

	// Shift moves faster (the keys, the window's edge and the wheel)
	const float fastFactor = KeyDown(KeyAction::CameraFast) ? g_renderSettings.shiftScrollFactor : 1.0f;
	const float wheelStep = g_renderSettings.wheelSpeed * fastFactor * (g_renderSettings.invertMouseWheel ? -1.0f : 1.0f);
	const float camSpeed = g_renderSettings.scrollSpeed * fastFactor * 2.0f * cliDeltaTime / (1000.0f / 60.0f);
	forward *= camSpeed;
	strafe *= camSpeed;

	if (KeyDown(KeyAction::CameraForward))
		client->camera.position += forward;
	if (KeyDown(KeyAction::CameraBack))
		client->camera.position -= forward;
	if (KeyDown(KeyAction::CameraRight))
		client->camera.position -= strafe;
	if (KeyDown(KeyAction::CameraLeft))
		client->camera.position += strafe;
	// the mouse at the window's edge (the Mouse page's option): not in test runs, which would
	// read the real mouse, nor over the menu or an ImGui window
	if (g_renderSettings.edgeScroll && !BenchmarkEnabled() && SDL_GetMouseFocus() && !ImGui::GetIO().WantCaptureMouse
		&& !(frontEnd && frontEnd->isOpen())) {
		constexpr int edge = 3;
		if (g_mouseY < edge) client->camera.position += forward;
		if (g_mouseY >= g_windowHeight - edge) client->camera.position -= forward;
		if (g_mouseX >= g_windowWidth - edge) client->camera.position -= strafe;
		if (g_mouseX < edge) client->camera.position += strafe;
	}

	// moves the camera over the ground, at its height and angle, so that the middle of the view
	// falls on target (looking level or up: straight over it)
	auto centreCameraOn = [this](const Vector3& target) {
		Camera& cam = client->camera;
		const float pitch = cam.orientation.x, yaw = cam.orientation.y;
		const Vector3 dir(-std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch));
		const float dist = dir.y < -0.01f ? std::max((target.y - cam.position.y) / dir.y, 0.0f) : 0.0f;
		cam.position.x = target.x - dir.x * dist;
		cam.position.z = target.z - dir.z * dist;
	};

	// Test runs: "benchmark": { ..., "spaceTest": [ { "select": "<blueprint>", "count": n,
	// "formation": true, "presses": k }, ... ] } selects the player's first n of that type that
	// are in no formation (put into a new one first if asked), presses Space k times, 10 frames
	// apart, and prints where each press took the camera
	bool spaceTestPrint = false, spaceTestPress = false;
	if (BenchmarkEnabled() && client->getLevel() && client->clientPlayer) {
		static const nlohmann::json steps = g_settings.value("benchmark", nlohmann::json::object()).value("spaceTest", nlohmann::json::array());
		static size_t step = 0;
		static int frame = 0, wait = 0, press = 0, phase = 0;
		static std::vector<CliGORef> picked;
		if (++frame > 120 && step < steps.size() && --wait <= 0) {
			const nlohmann::json& s = steps[step];
			if (phase == 0) {
				const std::string name = s.value("select", std::string());
				const size_t count = s.value("count", 1);
				picked.clear();
				auto search = [&](ClientGameObject* obj, auto& self) -> void {
					if (picked.size() >= count)
						return;
					if (obj->blueprint->name == name && (obj->flags & ClientGameObject::fSelectable)
						&& !(obj->parent && obj->getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)) {
						picked.push_back(obj);
						return;
					}
					for (const auto& [type, children] : obj->children)
						for (CommonGameObject* child : children)
							self(child->dyncast<ClientGameObject>(), self);
				};
				search(client->clientPlayer.get(), search);
				if (s.value("formation", false)) {
					for (ClientGameObject* obj : picked)
						client->sendPutUnitIntoNewFormation(obj);
					client->sendCreateNewFormation();
				}
				printf("SPACE step %zu: %zu of %s picked%s\n", step, picked.size(), name.c_str(), s.value("formation", false) ? ", put into a new formation" : "");
				phase = 1;
				wait = 30;
			}
			else if (phase == 1) {
				selection.clear();
				for (const CliGORef& ref : picked)
					if (ref)
						selection.insert(ref);
				phase = 2;
				press = 0;
				wait = 5;
			}
			else if (press < s.value("presses", 1)) {
				spaceTestPress = true;
				spaceTestPrint = true;
				press++;
				wait = 10;
			}
			else {
				step++;
				phase = 0;
				if (step == steps.size())
					printf("SPACE test done\n");
			}
			fflush(stdout);
		}
	}

	// Space: the camera jumps to the selection at once, keeping its height and angle; each
	// further press goes on to the next selected unit, in the order of their ids, a formation
	// being one stop at its members' centre. A selection with anything new in it starts over at
	// the first; one that only lost units (killed, or shift-clicked off) goes on from where it was.
	static std::unordered_set<CliGORef> spaceSelection;
	static uint32_t spaceLastStop = 0;
	const bool selectionGrew = std::any_of(selection.begin(), selection.end(), [](const CliGORef& ref) { return !spaceSelection.count(ref); });
	if (selectionGrew || selection.empty())
		spaceLastStop = 0;
	if (selectionGrew || selection.size() != spaceSelection.size())
		spaceSelection = selection;
	std::optional<Vector3> cameraJump;
	// a selection key's pick (hotKeySelect, the frame before): the camera goes there
	if (hotKeyCameraTarget) {
		cameraJump = *hotKeyCameraTarget;
		centreCameraOn(*hotKeyCameraTarget);
		hotKeyCameraTarget.reset();
	}
	size_t spaceStopCount = 0;
	ClientGameObject* spaceStop = nullptr;
	if ((KeyPressed(KeyAction::CameraToSelection) || spaceTestPress) && !ImGui::GetIO().WantTextInput) {
		std::map<uint32_t, ClientGameObject*> stops;
		for (ClientGameObject* sel : selection) {
			if (!sel)
				continue;
			ClientGameObject* stop = sel->parent && sel->getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION ? sel->getParent() : sel;
			stops.emplace(stop->id, stop);
		}
		if (!stops.empty()) {
			auto it = stops.upper_bound(spaceLastStop);
			if (it == stops.end())
				it = stops.begin();
			spaceLastStop = it->first;
			spaceStop = it->second;
			spaceStopCount = stops.size();
			Vector3 target = spaceStop->position;
			if (spaceStop->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
				Vector3 sum;
				int members = 0;
				for (const auto& [type, children] : spaceStop->children)
					if (type.bpClass() == Tags::GAMEOBJCLASS_CHARACTER)
						for (CommonGameObject* child : children) {
							sum += child->position;
							members++;
						}
				if (members)
					target = sum / (float)members;
			}
			cameraJump = target;
			centreCameraOn(target);
		}
	}

	// The fixed camera (the original's default, without free look): a zoom from 0 (near) to 1
	// (far) sets its height above the ground, 12 to 110 m, and its pitch, 35 to 62 degrees down;
	// scrolling keeps that height over hills and valleys (eased, so it doesn't jolt); the middle
	// mouse button turns it round only; the wheel zooms.
	if (g_renderSettings.fixedCamera && client->terrain) {
		static bool fixedInit = false;
		static float fixedZoom = 0.4f, fixedGround = 0.0f;
		const Vector3& cp = client->camera.position;
		const float ground = std::max(client->terrain->getHeight(cp.x, cp.z), 0.0f);
		if (!fixedInit) {
			fixedInit = true;
			fixedGround = ground;
			fixedZoom = std::clamp((cp.y - ground - 12.0f) / 98.0f, 0.0f, 1.0f);
		}
		if (g_mouseWheel)
			fixedZoom = std::clamp(fixedZoom - g_mouseWheel * 0.05f * wheelStep, 0.0f, 1.0f);
		const float ease = 1.0f - std::exp(-(float)cliDeltaTime / 250.0f);
		fixedGround += (ground - fixedGround) * ease;
		client->camera.position.y = fixedGround + 12.0f + 98.0f * fixedZoom;
		client->camera.orientation.x = -(0.61f + 0.47f * fixedZoom);
		if (cameraJump) {
			// a jump lands at once: the height over the new ground without easing, and the view
			// centred again for that height
			for (int i = 0; i < 2; i++) {
				fixedGround = std::max(client->terrain->getHeight(cp.x, cp.z), 0.0f);
				client->camera.position.y = fixedGround + 12.0f + 98.0f * fixedZoom;
				centreCameraOn(*cameraJump);
			}
		}
		if (getenv("WKB_TRACE_CAMERA")) printf("CAMERA pos (%.1f,%.1f,%.1f) pitch %.2f ground %.1f zoom %.2f\n", cp.x, cp.y, cp.z, client->camera.orientation.x, ground, fixedZoom);
		if (KeyDown(KeyAction::CameraRotate) || g_mouseDown[SDL_BUTTON_MIDDLE]) {
			if (!camroton) {
				camrotoffx = g_mouseX;
				camrotoriy = client->camera.orientation.y;
				camroton = true;
			}
			client->camera.orientation.y = camrotoriy - (g_mouseX - camrotoffx) * g_renderSettings.mouseLookSensitivity;
		}
		else
			camroton = false;
	}
	else if (KeyDown(KeyAction::CameraRotate) || g_mouseDown[SDL_BUTTON_MIDDLE]) {
		if (!camroton) {
			camrotoffx = g_mouseX;
			camrotoffy = g_mouseY;
			camrotorix = client->camera.orientation.x;
			camrotoriy = client->camera.orientation.y;
			camroton = true;
		}
		// Pitch stays within straight down and straight up, so the view never flips over;
		// yaw is unlimited.
		constexpr float maxPitch = 1.5707963f - 0.001f;
		const float sensitivity = g_renderSettings.mouseLookSensitivity;
		client->camera.orientation.x = std::clamp(camrotorix - (g_mouseY - camrotoffy) * sensitivity, -maxPitch, maxPitch);
		client->camera.orientation.y = camrotoriy - (g_mouseX - camrotoffx) * sensitivity;
	}
	else
		camroton = false;

	if (g_mouseWheel && !g_renderSettings.fixedCamera)
		client->camera.position.y += g_mouseWheel * 2.0f * wheelStep;
	if (wheelTestStep >= 0)
		printf("WHEELTEST step %d wheel %d shift %d wheelSpeed %.2f shiftFactor %.1f: camera y %.2f -> %.2f (%+.2f)\n", wheelTestStep, g_mouseWheel,
			KeyDown(KeyAction::CameraFast) ? 1 : 0, g_renderSettings.wheelSpeed, g_renderSettings.shiftScrollFactor, wheelTestY, client->camera.position.y,
			client->camera.position.y - wheelTestY);

	// the clock at the first frame played with it (a new game: its start hour, however long the
	// load took: Server::localLoadPending), once
	if (!clockReported && loadingDone && client->environmentActive && client->environmentSettings.dayNight && !client->timeManager.paused) {
		clockReported = true;
		const float hour = EnvDayFraction(client->environmentSettings, client->timeManager.currentTime) * 24.0f;
		printf("CLOCK first playing frame: game time %.2f, %02d:%02d (start hour %d)\n", (double)client->timeManager.currentTime,
			(int)hour, (int)((hour - (int)hour) * 60.0f), client->environmentSettings.startHour);
	}
	// the map editor (F8 in single player) takes the clicks it uses
	// test runs: "benchmark": { ..., "statistics": true, "timeline": true } opens them
	if (BenchmarkEnabled()) {
		static bool opened = false;
		if (!opened) {
			opened = true;
			const nlohmann::json bench = g_settings.value("benchmark", nlohmann::json::object());
			statisticsOpen = bench.value("statistics", false);
			timelineOpen = bench.value("timeline", false);
			environmentDebugOpen = bench.value("environmentDebug", false);
		}
		// "environmentSet": [[name, value], ...]: the debug panel's changes, sent once the level runs
		static bool envSent = false;
		if (!envSent && client && client->getLevel() && withServer) {
			envSent = true;
			const nlohmann::json bench = g_settings.value("benchmark", nlohmann::json::object());
			for (const auto& e : bench.value("environmentSet", nlohmann::json::array()))
				if (e.is_array() && e.size() == 2)
					client->sendEnvironmentDebug(e[0].get<std::string>(), e[1].get<float>());
		}
		// "environmentSetAt": [[frame, name, value], ...]: a debug panel change at that frame of the
		// level (counted from the first), as a click in the F9 panel; the longest frame of the 30
		// after each is printed (ENVSET), the hang the user saw after each change
		static int envFrame = 0;
		static int envWatch = 0;
		static double envLongest = 0.0;
		static uint64_t envLast = 0;
		static std::string envWhat;
		if (client && client->getLevel() && withServer) {
			const uint64_t now = SDL_GetPerformanceCounter();
			if (envWatch > 0 && envLast) {
				envLongest = std::max(envLongest, (now - envLast) * 1000.0 / SDL_GetPerformanceFrequency());
				if (--envWatch == 0)
					printf("ENVSET %s: longest frame of the 30 after it %.1f ms\n", envWhat.c_str(), envLongest);
			}
			envLast = now;
			envFrame++;
			const nlohmann::json bench = g_settings.value("benchmark", nlohmann::json::object());
			// "pauseAt": frame: the game paused there (after the warm-up brought the weather in: a
			// still sky, the clouds stopped (the rain's streaks and the water still move), for comparing
			// screenshots of the sky pixel by pixel)
			if (bench.value("pauseAt", 0) == envFrame)
				client->sendPauseRequest(true);
			for (const auto& e : bench.value("environmentSetAt", nlohmann::json::array()))
				if (e.is_array() && e.size() == 3 && e[0].get<int>() == envFrame) {
					client->sendEnvironmentDebug(e[1].get<std::string>(), e[2].get<float>());
					envWhat = e[1].get<std::string>() + " = " + std::to_string(e[2].get<float>());
					envWatch = 30;
					envLongest = 0.0;
				}
			// "environmentAt": [[frame, name, x, z], ...]: the F2 debugger's ambience tools at that
			// frame, at that place ("fire", "bigFire", "lightning": ServerEnvironment::debugAt)
			for (const auto& e : bench.value("environmentAt", nlohmann::json::array()))
				if (e.is_array() && e.size() == 4 && e[0].get<int>() == envFrame && client->terrain) {
					const float x = e[2].get<float>(), z = e[3].get<float>();
					client->sendEnvironmentDebugAt(e[1].get<std::string>(), Vector3(x, client->terrain->getHeight(x, z), z));
				}
		}
	}
	if (KeyPressed(KeyAction::Statistics) && !ImGui::GetIO().WantTextInput)
		statisticsOpen = !statisticsOpen;
	if (KeyPressed(KeyAction::Timeline) && !ImGui::GetIO().WantTextInput)
		timelineOpen = !timelineOpen;
	if (KeyPressed(KeyAction::FrameTimings) && !ImGui::GetIO().WantTextInput)
		frameTimingsOpen = !frameTimingsOpen;
	// test runs: "benchmark": { ..., "frameTimings": true } opens the frame-time window
	static const bool benchTimings = BenchmarkEnabled() && g_settings.value("benchmark", nlohmann::json::object()).value("frameTimings", false);
	if (benchTimings)
		frameTimingsOpen = true;
	if (KeyPressed(KeyAction::MapEditor) && withServer && singlePlayer && editorAllowed && !replayMode)
		editorOn = !editorOn;
	// the environment's debug panel: in a skirmish with cheat mode on only (the game setting)
	const bool cheats = cheatKeysAllowed();
	if (KeyPressed(KeyAction::EnvironmentPanel) && cheats && !ImGui::GetIO().WantTextInput)
		environmentDebugOpen = !environmentDebugOpen;
	if (!cheats)
		environmentDebugOpen = false;
	if (withServer && BenchmarkEnabled() && g_settings.value("benchmark", nlohmann::json::object()).value("editorTest", false)) {
		editorOn = true;
		editorTestStep(peapos);
	}
	else if (withServer && BenchmarkEnabled() && g_settings.value("benchmark", nlohmann::json::object()).contains("editorFolderTest")) {
		editorOn = true;
		editorFolderTestStep(peapos);
	}
	else if (withServer && BenchmarkEnabled() && g_settings.value("benchmark", nlohmann::json::object()).value("editorCheckTest", false)) {
		// a test run: the map editor's check printed once
		static int frame = 0;
		if (++frame == 30)
			for (const std::string& w : editorCheck())
				printf("EDITORCHECK %s\n", w.c_str());
	}
	else if (withServer && BenchmarkEnabled() && g_settings.value("benchmark", nlohmann::json::object()).value("editorBlankTest", false)) {
		// a test run: the map made blank, then saved as "Blank Test"
		editorOn = true;
		static int frame = 0;
		if (++frame == 30) {
			editorBlankMap();
			editorSave("Blank Test");
		}
	}
	else if (withServer && BenchmarkEnabled() && g_settings.value("benchmark", nlohmann::json()).contains("editorNewMapTest")) {
		// a test run: "editorNewMapTest": [width, height] makes a new map of that size, saved as
		// "Size Test", and opens it in the editor (once)
		static int frame = 0;
		static const Terrain* before = nullptr;
		static bool shown = false;
		if (++frame == 30) {
			const auto size = g_settings["benchmark"]["editorNewMapTest"];
			before = client->terrain;
			editorOn = true;
			editorNewMap("Size Test", size.at(0).get<int>(), size.at(1).get<int>());
		}
		else if (frame > 30 && client->terrain && client->terrain != before && client->getLevel() && !shown) {
			shown = true;
			const auto [w, h] = client->terrain->getNumPlayableTiles();
			printf("EDITORNEWMAP opened: %d x %d playable tiles, %d edge, editor %d\n", w, h, client->terrain->edge, (int)editorOn);
		}
	}
	else if (withServer && BenchmarkEnabled() && !g_settings.value("benchmark", nlohmann::json::object()).value("editorMode", std::string()).empty() && !editorOn) {
		editorOn = true;
		editorOpenMode(g_settings["benchmark"]["editorMode"].get<std::string>());
	}
	if (editorOn && withServer && editorInput(peapos)) {
		g_mousePressed[SDL_BUTTON_LEFT] = false;
		g_mouseDown[SDL_BUTTON_LEFT] = false;
	}

	// the F2 debugger's ambience tools: a click on the map starts a fire or strikes lightning there
	// (the server's ServerEnvironment::debugAt); a right click or Escape puts the tool down
	if (ambienceTool) {
		if (g_mousePressed[SDL_BUTTON_RIGHT] || ImGui::IsKeyPressed(ImGuiKey_Escape))
			ambienceTool = 0;
		else if (g_mousePressed[SDL_BUTTON_LEFT] && !ImGui::GetIO().WantCaptureMouse && client->terrain) {
			static const char* const tools[] = { "", "fire", "bigFire", "lightning" };
			client->sendEnvironmentDebugAt(tools[ambienceTool], peapos);
			printf("AMBIENCE debug: %s at (%.0f, %.0f)\n", tools[ambienceTool], peapos.x, peapos.z);
			g_mousePressed[SDL_BUTTON_LEFT] = false;
			g_mouseDown[SDL_BUTTON_LEFT] = false;
		}
		if (ambienceTool)
			g_mousePressed[SDL_BUTTON_RIGHT] = false;
	}

	static bool clickedScriptedUi = false;
	// the selection when the button went down (its voice when the click or box changed it)
	static decltype(selection) selectionBeforeClick;
	if (!clickedScriptedUi && g_mousePressed[SDL_BUTTON_LEFT]) {
		selectionBeforeClick = selection;
		debugger.selectObject(nextSelectedObject);
		if (!g_modShift)
			selection.clear();
		if (nextSelectedObject) {
			selection.insert(nextSelectedObject);
			const bool doubleClick = g_mouseDoubleClicked == SDL_BUTTON_LEFT;
			const int singleClickSelectAllItem = client->gameSet->items.names.getIndex("Single Click Selects All Units Of This Type");
			// (the options' "Single click selects all units" off: one unit for every type)
			const bool selectAllOnSingleClick = singleClickSelectAllItem >= 0 && nextSelectedObject->getItem(singleClickSelectAllItem) > 0.0f
				&& g_settings.value("singleClickSelectsAll", true);
			if (doubleClick ^ selectAllOnSingleClick) {
				// select nearby units of same type
				auto walkObj = [&](ClientGameObject* obj, const auto& rec) -> void {
					if (obj->blueprint == nextSelectedObject->blueprint) {
						if ((obj->position - nextSelectedObject->position).len2xz() < 25.0f) {
							selection.insert(obj);
						}
					}
					// not into a formation: its members are the formation's, not loose units of the
					// type (they selected the whole formation, and "Join Formation" on a member of it
					// then disbanded it, the play test of 2026-11-19); as the original
					if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
						return;
					for (const auto& [type, objList] : obj->children) {
						for (const auto& child : objList) {
							rec((ClientGameObject*)child, rec);
						}
					}
					};
				walkObj(nextSelectedObject->getPlayer(), walkObj);
			}
		}
		stampdownBlueprint = nullptr;
		selBoxStartX = selBoxEndX = g_mouseX;
		selBoxStartY = selBoxEndY = g_mouseY;
		selBoxOn = true;
		selectedCursorCommand = nullptr;
	}

	if (g_mouseDown[SDL_BUTTON_LEFT]) {
		selBoxEndX = g_mouseX;
		selBoxEndY = g_mouseY;
	}
	else {
		if (selBoxOn) {
			selBoxOn = false;
			//if (!g_modShift)
			//	selection.clear();
			// a release within 25 pixels of the press is a click, not a box (WKB.exe 0x6549ef)
			const int dx = selBoxEndX - selBoxStartX, dy = selBoxEndY - selBoxStartY;
			if (dx * dx + dy * dy > 25 * 25)
				selection.insert(nextSelFromBox.begin(), nextSelFromBox.end());
			// "Selected": the new selection answers
			if (selection != selectionBeforeClick && !selection.empty())
				PlaySelectionVoice(client, selection, "Selected");
		}
	}

	if (!clickedScriptedUi && g_mousePressed[SDL_BUTTON_RIGHT] && patrolHeld) {
		// R held: a patrol between where each unit stands and the point (Shift: one more point
		// of the patrol it walks), as the original's R; the order's flag at the point
		for (ClientGameObject* obj : selection)
			if (obj && (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER || obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
				&& obj->getPlayer() == client->clientPlayer.get()) {
				client->sendPatrol(obj, g_modShift, peapos);
				if (!g_modShift)
					unitWaypoints.erase(obj->id);
			}
		showOrderFlag(peapos, false);
	}
	else if (!clickedScriptedUi && g_mousePressed[SDL_BUTTON_RIGHT]) {
		const int sbType = stampdownBlueprint ? stampdownBlueprint->buildingType : -1;
		if (stampdownBlueprint && stampdownPlayer && stampdownFromCommand && (sbType == Tags::BUILDINGTYPE_WALL
			|| sbType == Tags::BUILDINGTYPE_WALL_CORNER_IN || sbType == Tags::BUILDINGTYPE_WALL_CORNER_OUT || sbType == Tags::BUILDINGTYPE_WALL_CROSSROADS)) {
			// a wall: laid on the button's release, along the drag
			wallDrag = { true, peapos };
		}
		else if (stampdownBlueprint && stampdownPlayer) {
			client->sendStampdown(stampdownBlueprint, stampdownPlayer, peapos, sendStampdownEvent, stampdownFromCommand, stampdownOrientation());
			if (stampdownFromCommand) {
				const Command* cmd = &client->gameSet->commands[client->gameSet->commands.names.getIndex("Build")];
				for (ClientGameObject* obj : selection) {
					if (obj) {
						if (std::find(obj->blueprint->offeredCommands.begin(), obj->blueprint->offeredCommands.end(), cmd) != obj->blueprint->offeredCommands.end()) {
							int assignmentMode = g_modCtrl ? Tags::ORDERASSIGNMODE_DO_FIRST : (g_modShift ? Tags::ORDERASSIGNMODE_DO_LAST : Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
							client->sendBuildLastStampdownedObject(obj, assignmentMode);
						}
					}
				}
				if (!g_modShift && !g_modCtrl)
					stampdownBlueprint = nullptr;
			}
		}
		else if (rightClickCommand && !cursorTarget && !formationDrag.active
			&& std::any_of(selection.begin(), selection.end(), [](const auto& s) {
				return s && (s->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION || s->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER); })) {
			// units, groups and formations sent to the ground: the move goes on releasing the
			// button, facing the way the mouse was dragged meanwhile. As in the original, the
			// order's flag stands at the destination from the press on, and a line shows the facing.
			formationDrag = { true, peapos, rightClickCommand };
			dragFlagId = showOrderFlag(peapos, false);
			for (OrderFlag& f : orderFlags)
				if (f.id == dragFlagId)
					f.held = true;
		}
		else if (rightClickCommand)
			sendRightClickCommand(rightClickCommand, cursorTarget, peapos, Vector3(-1, 0, 0));
	}
	if (wallDrag.active && !g_mouseDown[SDL_BUTTON_RIGHT] && !benchWallHeld) {
		wallDrag.active = false;
		if (stampdownBlueprint && stampdownPlayer) {
			const int buildIndex = client->gameSet->commands.names.getIndex("Build");
			const Command* build = buildIndex >= 0 ? &client->gameSet->commands[buildIndex] : nullptr;
			bool first = true;
			for (const WallPiece& piece : wallLine(wallDrag.start, peapos)) {
				client->sendStampdown(piece.blueprint, stampdownPlayer, piece.position, sendStampdownEvent, true, piece.orientation);
				// the builders take the pieces one after the other, in the line's order (the
				// corner between the runs)
				if (build)
					for (ClientGameObject* obj : selection)
						if (obj && std::find(obj->blueprint->offeredCommands.begin(), obj->blueprint->offeredCommands.end(), build) != obj->blueprint->offeredCommands.end()) {
							const int assignmentMode = !first ? Tags::ORDERASSIGNMODE_DO_LAST
								: g_modCtrl ? Tags::ORDERASSIGNMODE_DO_FIRST : (g_modShift ? Tags::ORDERASSIGNMODE_DO_LAST : Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
							client->sendBuildLastStampdownedObject(obj, assignmentMode);
						}
				first = false;
			}
			if (!g_modShift && !g_modCtrl)
				stampdownBlueprint = nullptr;
		}
	}
	if (formationDrag.active && !g_mouseDown[SDL_BUTTON_RIGHT]) {
		formationDrag.active = false;
		const bool dragged = (peapos - formationDrag.start).sqlen2xz() > FORMATION_DRAG_MIN * FORMATION_DRAG_MIN;
		sendRightClickCommand(formationDrag.command, nullptr, formationDrag.start, dragged ? peapos : Vector3(-1, 0, 0));
	}

	clickedScriptedUi = false;

	// Test runs: "benchmark": { ..., "keys": [[frame, "<key>"], ...] } presses each key (an SDL
	// name, "Ctrl+" in front for Ctrl held; "Deselect" empties the selection) that many frames
	// after the level is there
	static bool simulatedCtrl = false;
	if (BenchmarkEnabled() && client->getLevel()) {
		static int keyFrame = 0;
		keyFrame++;
		for (const auto& key : g_settings.value("benchmark", nlohmann::json::object()).value("keys", nlohmann::json::array())) {
			if (!key.is_array() || key.size() != 2 || key[0].get<int>() != keyFrame)
				continue;
			std::string name = key[1].get<std::string>();
			if (name == "Deselect") {
				selection.clear();
				continue;
			}
			if (name.rfind("Ctrl+", 0) == 0) {
				name = name.substr(5);
				simulatedCtrl = !g_modCtrl;
				g_modCtrl = true;
			}
			if (const SDL_Scancode sc = SDL_GetScancodeFromName(name.c_str()); sc != SDL_SCANCODE_UNKNOWN)
				g_keyPressed[sc] = true;
		}
	}
	// (a replay's controls have their own keys)
	// Test runs: "benchmark": { ..., "diplomacyWindow": [frame, window 1-3] } opens that diplomacy
	// window once, that many frames after the level is there
	if (BenchmarkEnabled() && client->getLevel()) {
		static int diplomacyFrame = 0;
		const nlohmann::json open = g_settings.value("benchmark", nlohmann::json::object()).value("diplomacyWindow", nlohmann::json());
		if (open.is_array() && open.size() == 2 && ++diplomacyFrame == open[0].get<int>())
			toggleDiplomacyRequested = std::clamp(open[1].get<int>() - 1, 0, 2);
	}
	// H: Halt for the selection (the game set's "Halt" command, as its knuckle button)
	if (KeyPressed(KeyAction::Halt) && !ImGui::GetIO().WantTextInput)
		if (const int halt = client->gameSet->commands.names.getIndex("Halt"); halt >= 0) {
			const Command* cmd = &client->gameSet->commands[halt];
			for (ClientGameObject* obj : selection)
				if (obj && std::find(obj->blueprint->offeredCommands.begin(), obj->blueprint->offeredCommands.end(), cmd) != obj->blueprint->offeredCommands.end())
					client->sendCommand(obj, cmd, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
		}
	// The selection keys (Hot Keys.cpp: "keys are bound to objects based on the names given in this
	// file"): the finder "Hot Key - '<key>'" of this player; the first press selects the nearest to
	// the camera and pings it on the minimap, the next ones go on to the next nearest
	static const std::pair<KeyAction, const char*> hotKeys[] = {
		{ KeyAction::SelectVillages, "Hot Key - 'V'" }, { KeyAction::SelectIdlePeasants, "Hot Key - 'I'" },
		{ KeyAction::SelectSpecialUnits, "Hot Key - 'X'" }, { KeyAction::SelectBarracks, "Hot Key - 'B'" },
		{ KeyAction::SelectStables, "Hot Key - 'L'" }, { KeyAction::SelectEconomicBuildings, "Hot Key - 'K'" },
		{ KeyAction::SelectPalace, "Hot Key - 'M'" }, { KeyAction::SelectBurningBuildings, "Hot Key - 'Z'" },
		{ KeyAction::SelectScouts, "Hot Key - 'N'" }, { KeyAction::SelectSupplyWagons, "Hot Key - 'C'" },
		{ KeyAction::SelectTradingPosts, "Hot Key - 'T'" }, { KeyAction::SelectTowers, "Hot Key - 'Y'" },
		{ KeyAction::SelectDocks, "Hot Key - 'U'" }, { KeyAction::SelectPlacesOfInterest, "Hot Key - 'J'" },
	};
	if (!ImGui::GetIO().WantTextInput && client->clientPlayer)
		for (const auto& [action, finderName] : hotKeys)
			if (KeyPressed(action))
				hotKeySelect(finderName);
	// O: the mission objectives window (the original's key, Hot Keys.cpp)
	if (KeyPressed(KeyAction::Objectives) && client->missionObjectives >= 0)
		toggleObjectivesRequested = true;
	// (a multiplayer game: the pause only while this player has pause time left, the speed fixed;
	// the host refuses them anyway, Server::clientMessageRefused)
	const Client::PauseInfo& pauseInfo = client->pauseInfo;
	if (KeyPressed(KeyAction::Pause) && !replayMode) {
		const bool pause = !client->timeManager.paused;
		const uint32_t me = client->clientPlayer ? client->clientPlayer->id : 0;
		if (pause && pauseInfo.limited && (!me || pauseInfo.leftMs(me) == 0)) {
			const uint32_t window = pauseInfo.windowMs ? pauseInfo.windowMs : 1;
			pauseNotice = !me ? Tr("pause.players-only", "Only the players can pause the game")
				: pauseInfo.allowanceMs == 0 ? Tr("pause.off", "Pausing is off in this game")
				: TrN("pause.used-up", "Your pause time is used up: {n} minute again in {time} of game time",
					"Your pause time is used up: {n} minutes again in {time} of game time", pauseInfo.allowanceMs / 60000,
					{ { "time", PauseClock(window - client->timeManager.psCurrentTime % window) } });
			pauseNoticeAt = (uint32_t)SDL_GetTicks();
		}
		else
			client->sendPauseRequest(pause);
	}
	if ((KeyPressed(KeyAction::SpeedUp) || KeyPressed(KeyAction::SlowDown)) && !replayMode && pauseInfo.limited) {
		pauseNotice = Tr("pause.speed-fixed", "The game speed can't be changed in a multiplayer game");
		pauseNoticeAt = (uint32_t)SDL_GetTicks();
	}
	else {
		if (KeyPressed(KeyAction::SpeedUp) && !replayMode) {
			client->sendGameSpeedChange(client->timeManager.timeSpeed * 2.0f);
		}
		if (KeyPressed(KeyAction::SlowDown) && !replayMode) {
			client->sendGameSpeedChange(client->timeManager.timeSpeed / 2.0f);
		}
	}
	// Home: the last four warnings' places in turn (Hot Keys.cpp), the latest first
	if (KeyPressed(KeyAction::LastWarning) && !ImGui::GetIO().WantTextInput)
		lastWarning();
	if (KeyPressed(KeyAction::DeleteSelected) && !ImGui::GetIO().WantTextInput) {
		// in the map editor, removed so that undo can place them again
		if (editorOn && withServer)
			editorDeleteSelection();
		else
			for (ClientGameObject* sel : selection)
				if (sel)
					client->sendTerminateObject(sel);
	}
	controlGroupKeys();
	if (simulatedCtrl)
		g_modCtrl = simulatedCtrl = false;

	static bool debuggerOn = false;
	static bool uiScriptOn = true;
	// F2: the client's debugger (every object, the dev mode, the sun): a cheat key
	if (KeyPressed(KeyAction::Debugger) && cheatKeysAllowed()) {
		debuggerOn = !debuggerOn;
	}
	if (debuggerOn && !cheatKeysAllowed())
		debuggerOn = false;
	if (KeyPressed(KeyAction::HideInterface) && !ImGui::GetIO().WantTextInput) {
		uiScriptOn = !uiScriptOn;
	}
	// Test runs: "benchmark": { ..., "hideInterface": true }: the shots without the interface, as F3
	// (the map-authoring previews: the panels and the minimap had covered a third of every shot)
	if (BenchmarkEnabled() && g_settings.value("benchmark", nlohmann::json::object()).value("hideInterface", false))
		uiScriptOn = false;

	static int elevatorMouseStart = 0;
	static float elevatorCamStart = 0.0f;
	if (g_mousePressed[SDL_BUTTON_X1]) {
		elevatorMouseStart = g_mouseY;
		elevatorCamStart = client->camera.position.y;
	}
	if (g_mouseDown[SDL_BUTTON_X1])
		client->camera.position.y = elevatorCamStart + (elevatorMouseStart - g_mouseY) * 0.1f;
	applyCameraLimits();
	if (cameraJump)
		centreCameraOn(*cameraJump); // the limits may have lifted it
	if (spaceTestPrint) {
		const Camera& cam = client->camera;
		const float pitch = cam.orientation.x, yaw = cam.orientation.y;
		const Vector3 dir(-std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch));
		if (cameraJump) {
			const Vector3& t = *cameraJump;
			const float dist = dir.y < -0.01f ? (t.y - cam.position.y) / dir.y : 0.0f;
			printf("SPACE press: stop %u (%s) of %zu, target (%.1f,%.1f,%.1f), camera (%.1f,%.1f,%.1f) pitch %.2f yaw %.2f, view centre (%.1f,%.1f)\n",
				spaceStop->id, spaceStop->blueprint->name.c_str(), spaceStopCount, t.x, t.y, t.z,
				cam.position.x, cam.position.y, cam.position.z, pitch, yaw, cam.position.x + dir.x * dist, cam.position.z + dir.z * dist);
		}
		else
			printf("SPACE press: nothing selected, camera stays at (%.1f,%.1f,%.1f)\n", cam.position.x, cam.position.y, cam.position.z);
		fflush(stdout);
	}

	// F10: the Options screen (the in-game menu's, over the game; Back goes to the in-game menu),
	// pausing a single-player game as Esc does
	static bool settingsOn = false;
	if (KeyPressed(KeyAction::OpenOptions) && frontEnd && !frontEnd->isOpen() && client->getLevel()) {
		frontEnd->setSinglePlayer(singlePlayer);
		frontEnd->setCanSave((bool)saveGame);
		frontEnd->open("ingame");
		frontEnd->open("options");
		if (singlePlayer && !client->timeManager.paused) {
			client->sendPauseRequest(true);
			menuPausedGame = true;
		}
	}

	// [ and ]: the building being placed turned by a quarter, as in WKB.exe (0x64ff22: the keys
	// by their place on the keyboard, scan codes 0x1A and 0x1B, the two right of P; [ from 0 to
	// pi/2, ] the other way). Back to unturned for another building.
	if (stampdownBlueprint != stampdownTurnedFor) {
		stampdownTurnedFor = stampdownBlueprint;
		stampdownQuarter = 0;
	}
	if (stampdownBlueprint && !ImGui::GetIO().WantTextInput) {
		if (KeyPressed(KeyAction::TurnBuildingLeft))
			stampdownQuarter = (stampdownQuarter + 1) % 4;
		if (KeyPressed(KeyAction::TurnBuildingRight))
			stampdownQuarter = (stampdownQuarter + 3) % 4;
	}

	if (KeyPressed(KeyAction::NextCommand) && !ImGui::GetIO().WantTextInput) {
		// select available cursor command next to the one currently shown
		auto it = std::find_if(availableCursorCommands.begin(), availableCursorCommands.end(), [&](auto& pair) { return pair.second == rightClickCommand; });
		if (it != availableCursorCommands.end()) {
			size_t index = it - availableCursorCommands.begin();
			if (index == availableCursorCommands.size() - 1)
				selectedCursorCommand = nullptr;
			else
				selectedCursorCommand = availableCursorCommands[index + 1].second;
		}
	}

	//----- Clean selection of unauthorized object -----//
	if (!devMode) {
		std::unordered_set<CliGORef> formationsSelected;
		bool hasCharacter = false;

		for (auto itSelect = selection.begin(); itSelect != selection.end();) {
			ClientGameObject* obj = itSelect->get();
			const bool ok = obj && (obj->flags & ClientGameObject::fSelectable) && (obj->getPlayer() == client->clientPlayer);
			if (!ok) {
				itSelect = selection.erase(itSelect);
				continue;
			}
			hasCharacter |= obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER;
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && obj->getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
				formationsSelected.insert(obj->getParent());
				itSelect = selection.erase(itSelect);
				continue;
			}
			++itSelect;
		}
		if (hasCharacter) {
			for (auto itSelect = selection.begin(); itSelect != selection.end();) {
				if (itSelect->get()->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER && itSelect->get()->blueprint->bpClass != Tags::GAMEOBJCLASS_FORMATION) {
					itSelect = selection.erase(itSelect);
					continue;
				}
				++itSelect;
			}
		}
		selection.merge(formationsSelected);
	}

	TracyCZoneEnd(zoneInput);

	//----- ImGui -----//
	TracyCZoneN(zoneUi, "UI (ImGui and UI script)", 1);

	ImGuiImpl_NewFrame();
	if (editorOn && withServer)
		editorWindow();
	if (!singlePlayer && client->getLevel() && !(frontEnd && frontEnd->isOpen()))
		chatDraw();
	if (lockstepWaiting && client->getLevel())
		if (const std::string text = HostReasonText(lockstepWaiting()); !text.empty()) {
			// under the top panel, in the middle
			ImDrawList* fg = HudLayer();
			const ImVec2 size = ImGui::CalcTextSize(text.c_str());
			const ImVec2 pos(std::floor((ImGui::GetIO().DisplaySize.x - size.x) * 0.5f), 120.0f);
			fg->AddRectFilled(ImVec2(pos.x - 10, pos.y - 6), ImVec2(pos.x + size.x + 10, pos.y + size.y + 6), IM_COL32(0, 0, 0, 190), 4.0f);
			fg->AddText(pos, IM_COL32(255, 230, 150, 255), text.c_str());
		}
	// a game started paused (Server::holdStart): how to begin; not over a menu, nor while a script
	// has the interface off (a province's opening until its OK), when the key does nothing. Over a
	// camera flight with the interface on (the tutorial's opening) it shows: the key works there
	if (client->startHeld && client->getLevel() && client->gameInterfaceEnabled && !(frontEnd && frontEnd->isOpen())) {
		std::string key;
		for (int s = 0; s < KEY_SLOTS && key.empty(); s++)
			key = GetKeyBinding(replayServer ? KeyAction::ReplayPause : KeyAction::Pause, s).text();
		const std::string text = key.empty() ? Tr("pause.start-no-key", "The game is paused. Set a pause key in the options to start.")
			: Tr("pause.start", "The game is paused. Press {key} to start.", { { "key", key } });
		ImDrawList* fg = HudLayer();
		const ImVec2 display = ImGui::GetIO().DisplaySize;
		const float size = std::max(18.0f, std::round(display.y / 36.0f));
		const ImVec2 box = ImGui::GetFont()->CalcTextSizeA(size, FLT_MAX, 0.0f, text.c_str());
		// (a replay's: below its controls and right of its Events window, as ReplayView places them)
		const ImVec2 pos(std::max(replayServer ? 476.0f : 0.0f, std::floor((display.x - box.x) * 0.5f)), std::max(replayServer ? 180.0f : 120.0f, std::floor(display.y * 0.2f)));
		fg->AddRectFilled(ImVec2(pos.x - 16, pos.y - 10), ImVec2(pos.x + box.x + 16, pos.y + box.y + 10), IM_COL32(0, 0, 0, 190), 4.0f);
		fg->AddText(ImGui::GetFont(), size, pos, IM_COL32(255, 230, 150, 255), text.c_str());
	}
	if (lockstepStopped && client->getLevel()) {
		bool rejoinable = false;
		std::string why = lockstepStopped(&rejoinable);
		if (!why.empty()) {
			// (the button says it; the host's older wording has a colon)
			for (const char* join : { "; join it again from the Multiplayer menu", ": join it again from the Multiplayer menu" })
				if (const size_t menu = why.find(join); rejoinable && menu != std::string::npos)
					why.erase(menu);
			why = HostReasonText(why);
			why[0] = (char)toupper((unsigned char)why[0]);
			const ImVec2 display = ImGui::GetIO().DisplaySize;
			ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.4f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
			ImGui::SetNextWindowSize(ImVec2(std::min(560.0f, display.x - 40.0f), 0.0f), ImGuiCond_Always);
			if (ImGui::Begin(((rejoinable ? Tr("stopped.left", "You left the game") : Tr("stopped.title", "The game stopped")) + "###lockstepStopped").c_str(), nullptr,
				ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings)) {
				ImGui::TextWrapped("%s.", why.c_str());
				ImGui::Spacing();
				if (rejoinable) {
					if (ImGui::Button((Tr("stopped.join-again", "Join again") + "###Join again").c_str()))
						leaveAction = "rejoin";
					ImGui::SameLine();
				}
				if (ImGui::Button((Tr("stopped.main-menu", "Main menu") + "###Main menu").c_str()))
					leaveAction = "exit_to_menu";
			}
			ImGui::End();
		}
	}
	if (settingsOn)
		drawSettingsWindow(&settingsOn);
	PlayerBenchmark::DrawUi(leaveAction);
	if (g_renderSettings.showFps) {
		const FrameStats::Summary ft = g_frameStats.summarize();
		char text[96];
		snprintf(text, sizeof(text), "%d FPS  %.2f ms (p99 %.2f)", framesPerSecond, ft.avgMs, ft.p99Ms);
		ImDrawList* fg = HudLayer();
		// below the top panel, under the game speed's line (ClientUIScript.lua: at y 88)
		const ImVec2 pos(12.0f, 88.0f + ImGui::GetFontSize() + 10.0f);
		const ImVec2 size = ImGui::CalcTextSize(text);
		fg->AddRectFilled(ImVec2(pos.x - 4, pos.y - 2), ImVec2(pos.x + size.x + 4, pos.y + size.y + 2), IM_COL32(0, 0, 0, 160));
		fg->AddText(pos, IM_COL32(255, 255, 255, 255), text);
	}
	if (debuggerOn) {
		debugger.draw();

		ImGui::Begin(TrId("dev.client-interface-debug", "Client Interface Debug").c_str());
		ImGui::TextUnformatted(Tr("dev.objects-drawn", "Objects drawn: {count}", { { "count", std::to_string(numObjectsDrawn) } }).c_str());
		ImGui::Text("FPS: %i", framesPerSecond);
		const FrameStats::Summary ft = g_frameStats.summarize();
		ImGui::TextUnformatted(Tr("dev.frame-ms", "Frame ms (last {count}): avg {average}  p50 {p50}  p99 {p99}  max {max}", { { "count", std::to_string(ft.frames) }, { "average", LocalNumber(ft.avgMs, 2) },
				{ "p50", LocalNumber(ft.p50Ms, 2) }, { "p99", LocalNumber(ft.p99Ms, 2) }, { "max", LocalNumber(ft.maxMs, 2) } }).c_str());
		ImGui::DragFloat3(TrId("dev.peapos", "peapos").c_str(), &peapos.x);
		ImGui::Checkbox(TrId("dev.dev-mode", "Dev mode").c_str(), &devMode);
		if (ImGui::Button(TrId("dev.start-level", "Start level").c_str()))
			client->sendStartLevelRequest();
		ImGui::Checkbox(TrId("dev.terrain", "Terrain").c_str(), &showTerrain);
		if (bool* bump = terrainRenderer ? terrainRenderer->bumpMapping() : nullptr) {
			if (client->terrain)
				ImGui::DragFloat3(TrId("dev.sun", "Sun").c_str(), &client->terrain->sunVector.x, 0.1f);
			ImGui::Checkbox(TrId("dev.bump", "Bump").c_str(), bump);
		}
		drawAmbienceDebug();
		ImGui::End();
	}

	// (the game text windows: updateGameWindows, drawn by the menu script)

	//----- Scriptable UI -----//
	static bool luaInitialized = false;
	static sol::state lua;
	static sol::load_result luaScript;
	static TextureCache csTextureCache(gfx);
	// The script's functions capture this ClientInterface: a new one (after going back to the
	// main menu) starts a new script
	static ClientInterface* luaOwner = nullptr;
	// hot reload (every second): changed textures in place, and the script in a new state when a
	// file of it was edited, added or removed
	static UIScriptFiles luaScriptFiles;
	static uint32_t hotReloadCheck = 0;
	bool reloadScript = false;
	if (HotReloadEnabled() && SDL_GetTicks() - hotReloadCheck >= 1000) {
		hotReloadCheck = SDL_GetTicks();
		TextureCache::ReloadChangedTextures();
		// also after a script error: fixing the file brings the UI back
		if (!luaScriptFiles.files.empty() && luaScriptFiles.changed()) {
			printf("Hot reload: in-game UI script\n");
			reloadScript = true;
			uiScriptOn = true;
		}
	}
	if (luaOwner != this || reloadScript) {
		luaOwner = this;
		luaInitialized = false;
		luaScript = {};
		lua = {};
	}
	if (uiScriptOn && !luaInitialized) {
		lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string);
		// UI functions
		lua.set_function("drawText", 
			[](int x, int y, const std::string& text) {
				ImGui::GetBackgroundDrawList()->AddText(ImVec2((float)x, (float)y), -1, text.c_str());
			});
		lua.set_function("drawRect",
			[](int x, int y, int width, int height, uint32_t color) {
				ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2((float)x, (float)y), ImVec2((float)(x + width), (float)(y + height)), color);
			});
		lua.set_function("drawImage",
			[](int x, int y, int width, int height, const std::string& path) {
				texture tex = csTextureCache.getTexture(path.c_str(), true);
				ImGui::GetBackgroundDrawList()->AddImage(tex, ImVec2((float)x, (float)y), ImVec2((float)(x + width), (float)(y + height)));
			});
		// the HUD lays out in points (window.h)
		lua.set_function("getWindowWidth", []() {return (int)(g_windowWidth / g_uiScale); });
		lua.set_function("getWindowHeight", []() {return (int)(g_windowHeight / g_uiScale); });
		// Client object
		lua.set_function("getPlayerID",
			[this]() { ClientGameObject* obj = client->clientPlayer.get(); return obj ? obj->id : 0u; }
		);
		lua.set_function("getItem",
			[this](uint32_t id, const std::string& item) {
				int itemId = client->gameSet->items.names.getIndex(item);
				ClientGameObject* obj = client->findObject(id);
				return (obj && itemId >= 0) ? obj->getItem(itemId) : 0.0f;
			});
		// the peasants asleep inside a building (wkbai's lodging; 0: none, or not the player's own)
		// and why (1 the night, 2 the winter), for the selection panel
		lua.set_function("getShelteredCount",
			[this](uint32_t id) -> int { return client->shelteredOf(client->findObject(id)); });
		lua.set_function("getShelteredWhy", [this]() -> int { return client->shelteredWhy; });
		// the object under the mouse (0: none), for the selection panel's stats on hover
		lua.set_function("getHoveredObject",
			[this]() -> uint32_t {
				ClientGameObject* obj = nextSelectedObject.get();
				return obj ? obj->id : 0u;
			});
		// a disguised enemy (ADOPT_APPEARANCE_FOR) to this player: its panel would give it away
		lua.set_function("isDisguised",
			[this](uint32_t id) -> bool {
				ClientGameObject* obj = client->findObject(id);
				return obj && client->disguiseFor(obj) != nullptr;
			});
		// wkbai's unit history (Client::unitInfo): the name shown ("" none), the birth name, a hero,
		// tracked at all, the age as the panel shows it, the kills and the buildings destroyed,
		// the kills to become a hero
		lua.set_function("getUnitName", [this](uint32_t id) -> std::string {
			auto it = client->unitInfo.find(id);
			return it != client->unitInfo.end() ? ChronicleNarrator::unitName(it->second.name) : std::string(); });
		lua.set_function("getUnitBirthName", [this](uint32_t id) -> std::string {
			auto it = client->unitInfo.find(id);
			return it != client->unitInfo.end() ? ChronicleNarrator::unitName(it->second.birthName) : std::string(); });
		lua.set_function("isUnitHero", [this](uint32_t id) {
			auto it = client->unitInfo.find(id);
			return it != client->unitInfo.end() && (it->second.flags & 1) != 0; });
		lua.set_function("isUnitTracked", [this](uint32_t id) { return client->unitInfo.count(id) != 0; });
		lua.set_function("getUnitAge", [this](uint32_t id) { return UnitAgeText(client, id); });
		lua.set_function("getUnitKills", [this](uint32_t id) {
			ClientGameObject* obj = client->findObject(id);
			return obj ? obj->kills : 0; });
		lua.set_function("getUnitBuildingsDestroyed", [this](uint32_t id) {
			ClientGameObject* obj = client->findObject(id);
			return obj ? obj->buildingsDestroyed : 0; });
		lua.set_function("getHeroThreshold", [this]() { return client->heroThreshold; });
		// a formation (or a member's formation): "Formation: 212 kills · heroes: Sigurd the
		// Valiant" ("" for none)
		lua.set_function("getFormationSummary", [this](uint32_t id) -> std::string {
			ClientGameObject* obj = client->findObject(id);
			if (obj && obj->blueprint->bpClass != Tags::GAMEOBJCLASS_FORMATION)
				obj = obj->getParent();
			if (!obj || obj->blueprint->bpClass != Tags::GAMEOBJCLASS_FORMATION)
				return std::string();
			std::string heroes;
			int count = 0;
			for (const auto& [type, members] : obj->children)
				for (CommonGameObject* m : members)
					if (auto it = client->unitInfo.find(m->id); it != client->unitInfo.end() && (it->second.flags & 1)) {
						heroes += (count++ ? ", " : "") + ChronicleNarrator::unitName(it->second.name);
					}
			std::string text = Tr("panel.formation", "Formation: {kills}", { { "kills", KillsText(obj->kills) } });
			if (count)
				text += " \xC2\xB7 " + TrN("panel.formation.heroes", "hero: {names}", "heroes: {names}", (uint64_t)count, { { "names", heroes } });
			return text;
		});
		// several selected: the one with the most kills ("Best: Sigurd the Valiant, 64 kills"; ""
		// with one selected or none with a kill)
		lua.set_function("getSelectionBest", [this]() -> std::string {
			if (selection.size() < 2)
				return std::string();
			ClientGameObject* best = nullptr;
			for (const auto& ref : selection)
				if (ClientGameObject* o = ref.get(); o && o->kills > 0 && (!best || o->kills > best->kills))
					best = o;
			if (!best)
				return std::string();
			auto it = client->unitInfo.find(best->id);
			const std::string name = it != client->unitInfo.end() && !it->second.name.empty() ? ChronicleNarrator::unitName(it->second.name) : UnitTypeText(best->blueprint->name);
			return Tr("panel.best", "Best: {name}, {kills}", { { "name", name }, { "kills", KillsText(best->kills) } });
		});
		// part of an image: its rectangle u0,v0 - u1,v1 (0..1) drawn into x, y, width, height
		lua.set_function("drawImagePart",
			[](int x, int y, int width, int height, const std::string& path, float u0, float v0, float u1, float v1) {
				texture tex = csTextureCache.getTexture(path.c_str(), true);
				ImGui::GetBackgroundDrawList()->AddImage(tex, ImVec2((float)x, (float)y), ImVec2((float)(x + width), (float)(y + height)), ImVec2(u0, v0), ImVec2(u1, v1));
			});
		lua.set_function("openInGameMenu", [this]() { openMenuRequested = true; });
		// the mission objectives (the top bar's button): whether the level has some, whether
		// there is news not seen yet (the button flashes), and the window opened or closed
		lua.set_function("hasObjectives", [this]() { return client->missionObjectives >= 0; });
		lua.set_function("objectivesNews", []() { FrontEnd* fe = FrontEnd::get(); return fe && fe->objectivesNews(); });
		lua.set_function("toggleObjectives", [this]() { toggleObjectivesRequested = true; });
		// the top bar's Statistics (1) and Timeline (2) buttons: whether the window is open, the
		// key that opens it too (F6, F7 unless changed; "" when none); and opening or closing it
		lua.set_function("statsWindowButton", [this](int i) {
			const KeyAction a = i == 2 ? KeyAction::Timeline : KeyAction::Statistics;
			return std::make_tuple(i == 2 ? timelineOpen : statisticsOpen, GetKeyBinding(a, 0).text());
		});
		lua.set_function("toggleStatsWindow", [this](int i) {
			bool& open = i == 2 ? timelineOpen : statisticsOpen;
			open = !open;
		});
		// the top bar's Diplomacy (1), Global Diplomacy (2) and Tributes (3) buttons: enabled, news
		// (it flashes), its tooltip; and its window opened or closed
		lua.set_function("diplomacyButton", [this](int i) {
			FrontEnd::Diplomacy d = diplomacyView();
			const int k = std::clamp(i - 1, 0, 2);
			return std::make_tuple(d.enabled[k], d.news[k], d.tooltips[k]);
		});
		lua.set_function("toggleDiplomacyWindow", [this](int i) { toggleDiplomacyRequested = std::clamp(i - 1, 0, 2); });
		// the lower left panel, its window as glass with enhanced graphics
		lua.set_function("drawStainedGlassPanel", [this](int x, int y, int w, int h) { drawStainedGlassPanel(x, y, w, h); });
		// text in a colour (0xAABBGGRR, as drawRect)
		lua.set_function("drawTextColor",
			[](int x, int y, const std::string& text, uint32_t color) {
				ImGui::GetBackgroundDrawList()->AddText(ImVec2((float)x, (float)y), color, text.c_str());
			});
		// the peasant activity interface: -1 closed, 0 the idle bar, 1 all five bars
		lua.set_function("getPeasantActivityMode", [this]() { return peasantActivityMode; });
		lua.set_function("selectPeasantsByActivity", [this](int row) { return selectPeasantsByActivity(row); });
		lua.set_function("getTextWidth",
			[](const std::string& text) { return (int)ImGui::CalcTextSize(text.c_str()).x; });
		// what the lower left panel shows for the first selected (a formation: a member, PanelSubject)
		lua.set_function("getPanelSubject",
			[this]() -> uint32_t {
				if (selection.empty()) return 0u;
				const CommonGameObject* obj = PanelSubject(selection.begin()->get());
				return obj ? obj->id : 0u;
			}
		);
		lua.set_function("getFirstSelection",
			[this]() -> uint32_t {
				if (selection.empty()) return 0u;
				ClientGameObject* obj = selection.begin()->get();
				return obj ? obj->id : 0u;
			}
		);
		lua.set_function("getColor",
			[this](uint32_t id) {
				ClientGameObject* obj = client->findObject(id);
				return obj ? obj->color : 0;
			});
		lua.set_function("getObjectClass",
			[this](uint32_t id) {
				ClientGameObject* obj = client->findObject(id);
				return obj ? obj->blueprint->bpClass : -1;
			}
		);
		// Client
		lua.set_function("getWKVersion",
			[this]() {return client->gameSet ? client->gameSet->version : 0; }
		);
		lua.set("GSVERSION_WKONE", GameSet::GSVERSION_WKONE);
		lua.set("GSVERSION_WKBATTLES", GameSet::GSVERSION_WKBATTLES);
		lua.set_function("getGameTime", [this]() {return client->timeManager.currentTime; });
		lua.set_function("getSystemTime", [this]() {return (float)SDL_GetTicks() / 1000.0f; });
		lua.set_function("getGameSpeed", [this]() { return client->timeManager.timeSpeed; });
		lua.set_function("isGamePaused", [this]() { return client->timeManager.paused; });
		// a multiplayer game's pause line ("Paused by Bob: 3:12 of their pause time left"), "" none
		lua.set_function("pauseLine", [this]() { return pauseLineText(); });
		// wkbai's day and night, seasons and weather, one short line ("" when off), drawn by the
		// HUD script under the resources
		lua.set_function("getEnvironmentLine", [this]() { return EnvironmentHudText(client); });
		// a recording played: no command panels (the server takes no orders), its own speed line
		lua.set_function("isReplay", [this]() { return replayMode; });
		// Game set
		lua.set_function("computeEquation",
			[this](const std::string& equationName, uint32_t objId) -> float {
				int equationIndex = client->gameSet->equations.names.getIndex(equationName);
				if (equationIndex == -1) return 0.0f;
				CliScriptContext ctx{ client, client->findObject(objId) };
				return client->gameSet->equations[equationIndex]->eval(&ctx);
			}
		);
		// Blueprint
		lua.set_function("getBlueprint",
			[this](uint32_t id) -> const GameObjBlueprint* {
				ClientGameObject* obj = client->findObject(id);
				return obj ? obj->blueprint : nullptr;
			}
		);
		lua.set_function("getCommand", [this](const std::string& name) -> const Command* {
			int commandIndex = client->gameSet->commands.names.getIndex(name);
			if (commandIndex == -1) return nullptr;
			return &client->gameSet->commands[commandIndex];
			});
		sol::usertype<GameObjBlueprint> blueprint_type = lua.new_usertype<GameObjBlueprint>("GameObjBlueprint");
		blueprint_type.set("name", sol::readonly(&GameObjBlueprint::name));
		blueprint_type.set("bpClass", sol::readonly(&GameObjBlueprint::bpClass));
		//AA lua.set_function("offeredCommands", &GameObjBlueprint::offeredCommands);
		lua.set_function("getOfferedCommandsCount", [](const GameObjBlueprint* bp) {return bp->offeredCommands.size(); });
		lua.set_function("getOfferedCommand", [](const GameObjBlueprint* bp, int index) -> Command* {return bp->offeredCommands.at(index); });
		// Command
		sol::usertype<Command> command_type = lua.new_usertype<Command>("Command");
		lua.set("buttonAvailable", sol::readonly(&Command::buttonAvailable));
		lua.set("buttonDepressed", sol::readonly(&Command::buttonDepressed));
		lua.set("buttonEnabled", sol::readonly(&Command::buttonEnabled));
		lua.set("buttonHighlighted", sol::readonly(&Command::buttonHighlighted));
		lua.set("buttonImpossible", sol::readonly(&Command::buttonImpossible));
		lua.set("buttonWait", sol::readonly(&Command::buttonWait));
		lua.set_function("getText", [this](const std::string& key) { return lang.getText(key); });
		BindLocalization(lua);
		// The build menu tab of a build command: its building's DISPLAY_CATEGORY ("" for none)
		lua.set_function("getCommandBuildCategory", [](const Command* cmd) -> std::string {
			return (cmd && cmd->stampdownObject) ? cmd->stampdownObject->displayCategory : std::string();
		});
		lua.set_function("getCommandHint",
			[this](const Command* cmd, uint32_t objid) -> std::string {
				ClientGameObject* obj = client->findObject(objid);
				if (!obj) return "No object, no hint";
				CliScriptContext ctx{ client, obj };
				auto _ = ctx.change(ctx.selectedObject, obj);
				auto condPred = [&ctx](GSCondition* cond) {return cond->test->booleval(&ctx); };
				auto it = std::find_if_not(cmd->conditionsImpossible.begin(), cmd->conditionsImpossible.end(), condPred);
				if (it != cmd->conditionsImpossible.end()) {
					return (*it)->getFormattedHint(lang, &ctx);
				}
				it = std::find_if_not(cmd->conditionsWait.begin(), cmd->conditionsWait.end(), condPred);
				if (it != cmd->conditionsWait.end()) {
					return (*it)->getFormattedHint(lang, &ctx);
				}
				it = std::find_if_not(cmd->conditionsWarning.begin(), cmd->conditionsWarning.end(), condPred);
				if (it != cmd->conditionsWarning.end()) {
					return (*it)->getFormattedHint(lang, &ctx);
				}
				// the attack-at-will button: the state it is in and what a click does (the button shows the
				// action, "Aggression" the red fist while the unit is passive, as WKB.exe's; its hints only
				// named the action, and the red fist read as "on", the play test of 2026-11-19)
				const std::string& name = client->gameSet->commands.getString(cmd);
				if (name == "Aggression")
					return Tr("panel.attack-at-will.off", "Attack at will: off - click to turn on");
				if (name == "Passivity")
					return Tr("panel.attack-at-will.on", "Attack at will: on - click to turn off");
				if (!cmd->defaultHint.empty())
					return GSCondition::getFormattedHint(cmd->defaultHint, cmd->defaultHintValues, lang, &ctx);
				return client->gameSet->commands.getString(cmd);
			}
		);
		lua.set_function("getBuildingSpawnedUnitCommand", [this](uint32_t objid) -> const Command* {
			ClientGameObject* obj = client->findObject(objid);
			return client->gameSet->commands.getPointer(obj->spawnedUnitCommand);
			});
		lua.set_function("getBuildingSpawnedUnitIcon", [this](uint32_t objid) -> std::string {
			ClientGameObject* obj = client->findObject(objid);
			if (!obj) return {};
			const Command* cmd = client->gameSet->commands.getPointer(obj->spawnedUnitCommand);
			if (!cmd) return {};
			return cmd->buttonEnabled;
			});
		// Command list
		enum class CSInfo {
			ENABLED = 0,
			IMPOSSIBLE = 1,
			WAIT = 2
		};
		lua.new_enum("CSInfo",
			"ENABLED", CSInfo::ENABLED,
			"IMPOSSIBLE", CSInfo::IMPOSSIBLE,
			"WAIT", CSInfo::WAIT);
		struct CommandState {
			const Command* command;
			const std::string* texpath;
			CSInfo info;
			int count = 0;
			bool isCurrentOrder = false;
		};
		sol::usertype<CommandState> cs_type = lua.new_usertype<CommandState>("CommandState");
		//cs_type.set("command", sol::readonly(&CommandState::command));
		//cs_type.set("texpath", sol::readonly(&CommandState::texpath));
		cs_type.set("command", sol::readonly_property([](CommandState* cs) {return cs->command; }));
		cs_type.set("texpath", sol::readonly_property([](CommandState* cs) {return *cs->texpath; }));
		cs_type.set("info", sol::readonly(&CommandState::info));
		cs_type.set("count", sol::readonly(&CommandState::count));
		cs_type.set("isCurrentOrder", sol::readonly(&CommandState::isCurrentOrder));
		cs_type.set("buttonAvailable", sol::readonly_property([](CommandState* cs) {return cs->command->buttonAvailable; }));
		cs_type.set("buttonDepressed", sol::readonly_property([](CommandState* cs) {return cs->command->buttonDepressed; }));
		cs_type.set("buttonEnabled", sol::readonly_property([](CommandState* cs) {return cs->command->buttonEnabled; }));
		cs_type.set("buttonHighlighted", sol::readonly_property([](CommandState* cs) {return cs->command->buttonHighlighted; }));
		cs_type.set("buttonImpossible", sol::readonly_property([](CommandState* cs) {return cs->command->buttonImpossible; }));
		cs_type.set("buttonWait", sol::readonly_property([](CommandState* cs) {return cs->command->buttonWait; }));
		
		lua.set_function("listSelectionCommands", [this](const std::function<bool(const std::string&)>& filter) {
			std::vector<CommandState> cmdStates;
			ClientGameObject* sel = nullptr; //selectedObject;
			if (!sel && !selection.empty()) sel = *selection.begin();
			if (sel) {
				CliScriptContext ctx{ client, sel };
				auto _tv = ctx.change(ctx.selectedObject, sel);
				for (Command* cmd : sel->blueprint->offeredCommands) {
					if (cmd->buttonAvailable.empty() && cmd->buttonEnabled.empty())
						continue;
					// a formation offers a command only if one of its members does (Formations.cpp:
					// "These commands will only be offered if the units offer them")
					if (sel->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION && !cmd->alwaysOfferedByFormation) {
						bool offered = false;
						for (const auto& [type, members] : sel->children)
							if (!members.empty()) {
								const auto& memberCommands = members[0]->blueprint->offeredCommands;
								offered = offered || std::find(memberCommands.begin(), memberCommands.end(), cmd) != memberCommands.end();
							}
						if (!offered)
							continue;
					}
					const std::string cmdname = client->gameSet->commands.names.getString(cmd->id);
					if (!filter(cmdname))
						continue;
					// Formation makes one only from 8 or more of the player's characters (the
					// server's rule, WKB.exe 0x54f0d0): with fewer the button did nothing, so none
					if (cmdname == "Formation") {
						int characters = 0;
						for (ClientGameObject* obj : selection)
							if (obj && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && obj->getPlayer() == client->clientPlayer.get())
								characters++;
						if (characters < 8)
							continue;
					}
					auto iconPred = [this, &ctx](int eq) {return client->gameSet->equations[eq]->booleval(&ctx); };
					auto condPred = [&ctx](GSCondition* cond) {return cond->test->booleval(&ctx); };
					if (std::all_of(cmd->iconConditions.begin(), cmd->iconConditions.end(), iconPred)) {
						// Icon is shown
						CommandState cs;
						cs.command = cmd;
						if (!std::all_of(cmd->conditionsImpossible.begin(), cmd->conditionsImpossible.end(), condPred)) {
							cs.texpath = &cmd->buttonImpossible;
							cs.info = CSInfo::IMPOSSIBLE;
						}
						else if (!std::all_of(cmd->conditionsWait.begin(), cmd->conditionsWait.end(), condPred)) {
							cs.texpath = &cmd->buttonWait;
							cs.info = CSInfo::WAIT;
						}
						else {
							cs.texpath = cmd->buttonEnabled.empty() ? &cmd->buttonAvailable : &cmd->buttonEnabled;
							cs.info = CSInfo::ENABLED;
						}
						if (!cs.texpath->empty()) {
							if (cmd->order) {
								cs.isCurrentOrder = cmd->order->bpid == sel->reportedCurrentOrder;
								if (auto it = sel->buildingOrderCountMap.find(cmd->order->bpid); it != sel->buildingOrderCountMap.end())
									cs.count = it->second;
								// an upgrade's spawn button counts the spawns of the order it replaces too
								if (const int old = cmd->order->replacesSpawnOrder; old >= 0) {
									cs.isCurrentOrder = cs.isCurrentOrder || old == sel->reportedCurrentOrder;
									if (auto it = sel->buildingOrderCountMap.find(old); it != sel->buildingOrderCountMap.end())
										cs.count += it->second;
								}
							}
							cmdStates.push_back(std::move(cs));
							//cmdStates.push_back(lua.create_table_with(
							//	"command", lua.wrapp cs.command,
							//	"texpath", *cs.texpath,
							//	"info", cs.info
							//));
						}
					}
				}
			}
			return sol::as_nested(cmdStates);
			});
		// Mouse
		lua.set_function("getMouseX", []() {return UiMouseX(); });
		lua.set_function("getMouseY", []() {return UiMouseY(); });
		lua.set_function("isMousePressed", [](int button) {return g_mousePressed[button % std::size(g_mousePressed)]; });
		lua.set_function("isMouseDown", [](int button) {return g_mouseDown[button % std::size(g_mouseDown)]; });
		// Keyboard
		lua.set_function("isCtrlHeld", []() {return g_modCtrl; });
		lua.set_function("isShiftHeld", []() {return g_modShift; });
		lua.set_function("isAltHeld", []() {return g_modAlt; });
		// ImGui
		lua.set_function("setTooltip",[](const std::string& str) { ImGui::SetTooltip("%s", str.c_str()); });
		// agent control: an interactive element drawn this frame (AgentUi's registry; nothing while it is off)
		lua.set_function("uiElement", [](const std::string& id, const std::string& label, float x, float y, float w, float h, sol::optional<bool> enabled, sol::optional<std::string> help) {
			AgentUi::Add(id, label, x, y, w, h, enabled.value_or(true), help.value_or(std::string()));
		});
		// the in-game help: a part of the screen that is no button (a panel, a read-out), with its help ids
		lua.set_function("helpZone", [](const std::string& help, float x, float y, float w, float h) {
			AgentUi::AddHelpZone(help, x, y, w, h);
		});
		lua.set_function("commandName", [this](const Command* cmd) { return cmd ? client->gameSet->commands.getString(cmd) : std::string(); });
		// Button
		// Minimap; a click on it is UI input, not a click into the world
		lua.set_function("drawMinimap",
			[this](int x, int y, int w, int h) {
				if (drawMinimap(x, y, w, h))
					clickedScriptedUi = true;
			});
		lua.set_function("drawMinimapButtons",
			[this](int panelX, int panelY) {
				if (drawMinimapButtons(panelX, panelY))
					clickedScriptedUi = true;
			});
		lua.set_function("handleButton",
			[]() -> int {
				clickedScriptedUi = true;
				if (g_mouseReleased[SDL_BUTTON_LEFT]) {
					return 1;
				}
				if (g_mouseReleased[SDL_BUTTON_RIGHT]) {
					return 3;
				}
				return 0;
			});
		lua.set_function("launchCommand",
			[this](const Command* cmd, int assignmentMode, int count) {
				if (cmd->stampdownObject) {
					stampdownBlueprint = cmd->stampdownObject;
					stampdownQuarter = 0; // a new pick starts unturned, even the same building (0x6535da)
					stampdownPlayer = (*selection.begin())->getPlayer();
					stampdownFromCommand = true;
				}
				else if (client->gameSet->commands.getString(cmd) == "Formation") {
					for (ClientGameObject* obj : selection) {
						client->sendPutUnitIntoNewFormation(obj);
					}
					client->sendCreateNewFormation();
				}
				else {
					for (ClientGameObject* obj : selection)
						if (obj)
							if (std::find(obj->blueprint->offeredCommands.begin(), obj->blueprint->offeredCommands.end(), cmd) != obj->blueprint->offeredCommands.end())
								for (int i = 0; i < count; i++)
									client->sendCommand(obj, cmd, assignmentMode);
				}
			});
		lua.set_function("forceLaunchCommand",
			[this](const Command* cmd, int assignmentMode) {
				for (ClientGameObject* obj : selection)
					if (obj)
						client->sendCommand(obj, cmd, assignmentMode);
			});
		// the formation pad: whether it fills the selection window, and a shape command's state for the
		// first selected (0 enabled, 1 impossible, 2 wait; 1 too when its ICON_CONDITION fails, as a
		// ghost army's "Subordinate not Ghost": the quarter is greyed, never missing)
		lua.set_function("isFormationPadShown", [this]() { return formationPadShown(); });
		lua.set_function("getCommandState",
			[this](const Command* cmd) -> int {
				if (!cmd || selection.empty() || !selection.begin()->get())
					return 1;
				ClientGameObject* sel = selection.begin()->get();
				CliScriptContext ctx{ client, sel };
				auto _tv = ctx.change(ctx.selectedObject, sel);
				auto iconPred = [this, &ctx](int eq) { return client->gameSet->equations[eq]->booleval(&ctx); };
				auto condPred = [&ctx](GSCondition* cond) { return cond->test->booleval(&ctx); };
				if (!std::all_of(cmd->iconConditions.begin(), cmd->iconConditions.end(), iconPred) ||
					!std::all_of(cmd->conditionsImpossible.begin(), cmd->conditionsImpossible.end(), condPred))
					return 1;
				if (!std::all_of(cmd->conditionsWait.begin(), cmd->conditionsWait.end(), condPred))
					return 2;
				return 0;
			});
		lua.set_function("cancelCommand",
			[this](const Command* cmd, int count) {
				for (ClientGameObject* obj : selection)
					if (obj)
						for (int i = 0; i < count; ++i)
							client->sendCancelCommand(obj, cmd);
			});
		// Tags
		auto addTags = [](auto& lua, auto& tagDict, const std::string& prefix) {
			for (size_t i = 0; i < tagDict.tags.size(); ++i) {
				lua.set(prefix + tagDict.tags[i], i);
			}
		};
		addTags(lua, Tags::GAMEOBJCLASS_tagDict, "GAMEOBJCLASS_");
		addTags(lua, Tags::ORDERASSIGNMODE_tagDict, "ORDERASSIGNMODE_");
		// Misc
		//lua.set_function("sin",static_cast<double(*)(double)>(&std::sin));
		//lua.set_function("round",static_cast<double(*)(double)>(&std::round));

		//luaScript = lua.load_file("redata/ClientUIScript.lua");
		luaInitialized = true;
		try {
			// ClientUIScript.lua (a mod's or redata's), then the mods' Lua\InGame\*.lua
			if (!RunUIScripts(lua, "ClientUIScript.lua", "Lua\\InGame", "In-game UI", &luaScriptFiles))
				uiScriptOn = false;
		}
		catch (const sol::error& err) {
			printf("Sol init error:\n%s\n", err.what());
			uiScriptOn = false;
		}
	}
	if (uiScriptOn) {
		try {
			// Test runs: "benchmark": { ..., "buildTab": "MILITARY" } opens that tab of the build menu
			if (BenchmarkEnabled()) {
				static bool tabSet = false;
				const std::string tab = g_settings.value("benchmark", nlohmann::json::object()).value("buildTab", std::string());
				if (!tabSet && !tab.empty()) {
					tabSet = true;
					lua["buildTab"] = tab;
				}
			}
			// wkbai's unit history: the heroes' names, under the interface's panels
			drawUnitHistoryOverlay();
			// (no HUD while the scripts have the interface off)
			if (client->gameInterfaceEnabled || replayMode)
				lua["CCUI_PerFrame"]();
		}
		catch (const sol::error& err) {
			printf("Sol error:\n%s\n", err.what());
			uiScriptOn = false;
		}
	}
	if (!uiScriptOn && luaInitialized) {
		luaInitialized = false;
		luaScript = {};
		lua = {};
	}

	if (frontEnd) {
		if (menuOpen || interfaceLocked)
			menuInput.give();
		else if (windowsTakeMouse)
			menuInput.giveMouse();
		updateGameWindows(frontEnd);
		frontEnd->frame(FrontEnd::Place::IN_GAME);
		for (const FrontEnd::Request& r : frontEnd->takeRequests()) {
			if (r.action == "quit")
				g_windowQuit = true;
			else if (r.action == "exit_to_menu" || r.action == "restart" || r.action == "start") {
				leaveAction = r.action;
				leaveArg = r.arg;
			}
			else if (r.action == "save")
				saveRequested(r.arg);
			else if (r.action == "diplomacy_status" || r.action == "diplomacy_offer" || r.action == "tribute" || r.action == "diplomacy_seen")
				diplomacyRequest(r.action, r.arg);
			else if (r.action == "gtw_button") {
				const size_t comma = r.arg.find(',');
				if (comma != std::string::npos)
					gameWindowButton(atoi(r.arg.c_str()), atoi(r.arg.c_str() + comma + 1));
			}
		}
		if (menuPausedGame && !frontEnd->isOpen()) {
			client->sendPauseRequest(false);
			menuPausedGame = false;
		}
	}

	TracyCZoneEnd(zoneUi);

	//----- Rendering -----//
	TracyCZoneN(zoneScene, "Scene building", 1);

	// Fog colour: the map's, or the settings window's override
	uint32_t fogColour = client->terrain ? client->terrain->fogColor : 0;
	if (g_renderSettings.fogColourOverride) {
		auto channel = [](float c) { return (uint32_t)std::clamp((int)std::lround(c * 255.0f), 0, 255); };
		fogColour = (channel(g_renderSettings.fogColour[0]) << 16) | (channel(g_renderSettings.fogColour[1]) << 8) | channel(g_renderSettings.fogColour[2]);
	}
	// the 3D scene post-processed (enhanced graphics on Diligent)
	DiligentGfx* postGfx = dynamic_cast<DiligentGfx*>(gfx);
	const bool fogOn = fogOfWarOn();
	// Test runs: "benchmark": { ..., "fogReveal": [x, z, radius, from, until] } lights that circle
	// (metres; seconds of game time) as a unit of the player's would, to fill the memory of the
	// enemy buildings there; the counts are printed once a second
	if (fogOn && BenchmarkEnabled()) {
		const nlohmann::json reveal = g_settings.value("benchmark", nlohmann::json::object()).value("fogReveal", nlohmann::json());
		fogOfWar.testViewers.clear();
		const float now = client->timeManager.currentTime;
		if (reveal.is_array() && reveal.size() == 5 && now >= reveal[3].get<float>() && now < reveal[4].get<float>())
			fogOfWar.testViewers.push_back({ Vector3(reveal[0].get<float>(), 0, reveal[1].get<float>()), reveal[2].get<float>() });
		static int lastPrinted = -1;
		if ((int)now != lastPrinted && client->getLevel()) {
			lastPrinted = (int)now;
			int enemy = 0, shown = 0;
			// and at the start, where each enemy's buildings stand (their mean)
			std::map<uint32_t, std::pair<Vector3, int>> towns;
			auto count = [&](CommonGameObject* obj, auto& self) -> void {
				for (const auto& [type, children] : obj->children)
					for (CommonGameObject* child : children) {
						self(child, self);
						if (fogOfWar.isRemembered(client, child) && !(child->flags & ClientGameObject::fTerminated)) {
							enemy++;
							shown += fogOfWar.isBuildingSeen(child->position);
							auto& town = towns[child->getPlayer()->id];
							town.first += child->position;
							town.second++;
						}
					}
			};
			count(client->getLevel(), count);
			if (lastPrinted == 0)
				printf("FOG camera at (%.0f, %.0f, %.0f)\n", client->camera.position.x, client->camera.position.y, client->camera.position.z);
			if (lastPrinted == 0)
				for (const auto& [player, town] : towns)
					printf("FOG player %u: %d buildings about (%.0f, %.0f)\n", player, town.second, town.first.x / town.second, town.first.z / town.second);
			int remembered = 0;
			for (const auto& [id, copy] : fogOfWar.remembered)
				remembered += !fogOfWar.isBuildingSeen(copy->position);
			printf("FOG t=%d enemy buildings %d, in sight %d, remembered out of sight %d\n", lastPrinted, enemy, shown, remembered);
			fflush(stdout);
		}
	}
	if (fogOn)
		// (with Extend map, drawn 40 tiles on over its land: further than any sight reaches past
		// the border, so the land beyond is unseen alike)
		fogOfWar.drawPad = terrainRenderer && terrainRenderer->extendedTiles() > 0 ? 40 : 0;
	// the trees as last seen (FogOfWar): told of the server's changes to them
	client->treeMemory = &fogOfWar;
	fogOfWar.memoryOn = fogOn;
	fogOfWar.update(client);
	if (postGfx) {
		// (always with a level: the world's renderers draw into the float target only)
		postGfx->BeginPostProcessing(client->getLevel() != nullptr, UseEnhancedRenderers(gfx));
	}
	gfx->ClearFrame(true, true, fogColour);
	gfx->BeginDrawing();

	Vector3 benchmarkPosition, benchmarkOrientation;
	bool benchmarkCamera = BenchmarkCamera(benchmarkPosition, benchmarkOrientation);
	// the player's graphics benchmark (PlayerBenchmark.h): turning round the level's start view
	if (!benchmarkCamera) {
		benchmarkPosition = client->camera.position;
		benchmarkOrientation = client->camera.orientation;
		benchmarkCamera = PlayerBenchmark::Camera(benchmarkPosition, benchmarkOrientation);
	}
	if (benchmarkCamera) {
		client->camera.position = benchmarkPosition;
		client->camera.orientation = benchmarkOrientation;
	}
	// an agent's view (author.view), held until it lets go
	else if (authorViewHeld) {
		client->camera.position = authorViewPosition;
		client->camera.orientation = authorViewOrientation;
	}
	// the camera's own position kept over the playable map, like a player's in a first-person
	// view: turning, tilting or raising it never moves it (not the benchmark's fixed views, nor
	// the map editor's)
	else if (client->terrain && client->getLevel() && !editorOn) {
		Camera& cam = client->camera;
		const auto [areaWidth, areaDepth] = client->terrain->getPlayableArea();
		cam.position.x = std::clamp(cam.position.x, 0.0f, areaWidth);
		cam.position.z = std::clamp(cam.position.z, 0.0f, areaDepth);
	}
	// View distance (the original's far_clip, default 350, slider 280-1000; it also sets the
	// fog) or the whole map, and the field of view, from the settings
	if (g_renderSettings.farClipWholeMap && client->terrain) {
		// (with Extend map, its land too)
		const int extra = terrainRenderer ? 2 * terrainRenderer->extendedTiles() : 0;
		const float farExtra = terrainRenderer ? 2.0f * terrainRenderer->extendedFarReach() : 0.0f;
		const float mapWidth = 5.0f * (client->terrain->width + extra) + farExtra, mapHeight = 5.0f * (client->terrain->height + extra) + farExtra;
		client->camera.farDist = std::sqrt(mapWidth * mapWidth + mapHeight * mapHeight) / 0.95f + 1.0f;
	}
	else
		client->camera.farDist = g_renderSettings.farClip;
	// Near plane: the original's near_clip of 1, pushed out for very long view distances to keep
	// the depth precision
	client->camera.nearDist = std::max(1.0f, client->camera.farDist / 10000.0f);
	// ... but never beyond a third of the camera's height over the ground (a low camera with the
	// Extend map's long view had its near plane at some 9 units and cut the ground off in front of
	// it, the play test of 2026-11-11); a low camera hides the far land anyway
	if (client->terrain && client->getLevel()) {
		const auto [areaWidth, areaDepth] = client->terrain->getPlayableArea();
		const float gx = std::clamp(client->camera.position.x, 0.0f, areaWidth), gz = std::clamp(client->camera.position.z, 0.0f, areaDepth);
		const float above = client->camera.position.y - client->terrain->getHeight(gx, gz);
		client->camera.nearDist = std::max(0.5f, std::min(client->camera.nearDist, 0.33f * above));
	}
	client->camera.fovY = g_renderSettings.fovY();
	client->camera.updateMatrix();
	gfx->SetTransformMatrix(&client->camera.sceneMatrix);

	gfx->SetFog(fogColour, client->camera.farDist);
	if (auto* dgfx = dynamic_cast<DiligentGfx*>(gfx)) {
		dgfx->SetFogCamera(client->camera.position);
		// Map-edge fog: opaque inside the band between the playable area and the mesh's edge
		if (client->terrain && g_renderSettings.edgeFog) {
			const auto [areaWidth, areaDepth] = client->terrain->getPlayableArea();
			const float band = 5.0f * client->terrain->edge;
			const int extended = terrainRenderer ? terrainRenderer->extendedTiles() : 0;
			// With the original's fog and view distance the distance fog hides the far terrain, and
			// the edge band keeps the original's distant mountains: a gentle edge fog. Longer views
			// (fog off, own fog distances, whole map, a view distance well beyond the original's)
			// use the settings' stronger edge fog.
			const RenderSettings& rs = g_renderSettings;
			const bool longView = rs.fogOff || rs.fogCustom || rs.farClipWholeMap || rs.farClip > 1.5f * 350.0f;
			float opaque = 0.95f, start = 0.0f;
			if (longView) {
				opaque = std::clamp(rs.edgeFogOpaque, 0.0f, 0.95f);
				start = std::min(std::clamp(rs.edgeFogStart, -1.0f, 0.95f), opaque - 0.001f);
			}
			if (extended > 0) {
				// Extend map: the edge fog only hides the end of the extension, fading in over its
				// outer half (the distance fog and the horizon's haze do the rest)
				const float reach = band + 5.0f * extended + (terrainRenderer ? terrainRenderer->extendedFarReach() : 0.0f);
				start = std::max(band * start, 0.5f * reach);
				opaque = 0.95f * reach;
				dgfx->SetFogEdge(areaWidth, areaDepth, start, opaque);
			}
			else
				dgfx->SetFogEdge(areaWidth, areaDepth, band * start, band * opaque);
		}
		else
			dgfx->SetFogEdge(1e9f, 1e9f, 1e9f, 2e9f);
		// Extend map's ground beyond its far rings, to the true horizon (drawn by the sky)
		const FarTerrain* far = terrainRenderer ? terrainRenderer->extendedFar() : nullptr;
		if (client->terrain && far) {
			const auto [areaWidth, areaDepth] = client->terrain->getPlayableArea();
			const float nearEnd = 5.0f * (client->terrain->edge + terrainRenderer->extendedTiles());
			dgfx->SetFarGround(far->outerLevel, nearEnd + far->reach, far->outerSea, far->outerColour, areaWidth, areaDepth, nearEnd, client->camera.farDist);
		}
		else {
			const float none[3] = {};
			dgfx->SetFarGround(0, 0, false, none, 0, 0, 0, 0);
		}
	}
	if (skyRenderer) {
		PROFILE_SCOPE("Sky and clouds");
		skyRenderer->render();
	}
	// (drawn after the depth pre-pass, just before the scene: DiligentSkyRenderer::draw)
	auto drawSky = [this]() {
		if (skyRenderer) {
			PROFILE_SCOPE("Sky and clouds");
			skyRenderer->draw();
		}
	};

	// Test runs: "benchmark": { ..., "mouse": [x, y] } holds the cursor there (window pixels);
	// "stampdown": "<blueprint>" places that building of the player's (its preview, tooltips)
	if (BenchmarkEnabled()) {
		const nlohmann::json bench = g_settings.value("benchmark", nlohmann::json());
		if (const nlohmann::json mouse = bench.value("mouse", nlohmann::json()); mouse.is_array() && mouse.size() == 2) {
			g_mouseX = mouse[0].get<int>();
			g_mouseY = mouse[1].get<int>();
		}
		// "hover": "<blueprint>": the camera over the first such object (the player's own first),
		// the mouse held on it
		if (const std::string name = bench.value("hover", std::string()); !name.empty() && client->getLevel() && client->terrain) {
			ClientGameObject* found = nullptr;
			auto search = [&](ClientGameObject* obj, auto& self) -> void {
				for (const auto& [type, children] : obj->children)
					for (CommonGameObject* c : children) {
						// ("hoverHero": true: a hero of that type, wkbai's unit history)
						if (!found && c->blueprint->name == name && (!bench.value("hoverHero", false)
							|| (client->unitInfo.count(c->id) && (client->unitInfo[c->id].flags & 9) == 1)))
							found = c->dyncast<ClientGameObject>();
						self(c->dyncast<ClientGameObject>(), self);
					}
			};
			if (ClientGameObject* own = client->clientPlayer)
				search(own, search);
			if (!found)
				search(client->getLevel(), search);
			if (found) {
				static uint32_t targetLogged = 0;
				if (targetLogged != found->id) {
					targetLogged = found->id;
					printf("Benchmark hover target: %s #%u\n", found->blueprint->name.c_str(), found->id);
				}
				Camera& cam = client->camera;
				// "hoverPitch": <radians> looks down that steeply (-1.5: from above, past trees)
				if (bench.contains("hoverPitch"))
					cam.orientation.x = bench.value("hoverPitch", -0.9f);
				if (cam.direction.y < -0.01f) {
					const float groundY = client->terrain->getHeight(cam.position.x, cam.position.z);
					const Vector3 lookAt = cam.position + cam.direction * ((cam.position.y - groundY) / -cam.direction.y);
					cam.position.x += found->position.x - lookAt.x;
					cam.position.z += found->position.z - lookAt.z;
				}
				Vector3 centre = found->position;
				if (found->sceneEntity.model)
					centre = found->position + found->sceneEntity.model->getSphereCenter() * found->scale;
				// "hoverOffset": [x, y, z] metres from the model's centre (a model with a gap there)
				if (const nlohmann::json off = bench.value("hoverOffset", nlohmann::json()); off.is_array() && off.size() == 3)
					centre += Vector3(off[0].get<float>(), off[1].get<float>(), off[2].get<float>());
				const Vector3 ndc = centre.transformScreenCoords(cam.sceneMatrix);
				g_mouseX = (int)((ndc.x + 1.0f) * g_windowWidth / 2.0f);
				g_mouseY = (int)((-ndc.y + 1.0f) * g_windowHeight / 2.0f);
			}
			// ("mouse" with "hover": the camera over the object, the cursor where "mouse" says, e.g.
			// on a HUD button)
			if (const nlohmann::json mouse = bench.value("mouse", nlohmann::json()); mouse.is_array() && mouse.size() == 2) {
				g_mouseX = mouse[0].get<int>();
				g_mouseY = mouse[1].get<int>();
			}
		}
		if (const std::string name = bench.value("stampdown", std::string()); !name.empty() && !stampdownBlueprint && client->clientPlayer) {
			stampdownBlueprint = client->gameSet->findBlueprint(Tags::GAMEOBJCLASS_BUILDING, name);
			stampdownPlayer = client->clientPlayer;
			static bool said = false;
			if (!said) {
				said = true;
				printf("BENCH stampdown \"%s\": %s\n", name.c_str(), stampdownBlueprint ? "placing it" : "no such building blueprint");
				fflush(stdout);
			}
		}
		// "wallDrag": { "from": [x, z], "to": [x, z], "releaseAt": <game seconds> } with "stampdown"
		// a wall: the right button held from the ground point "from" (metres), the cursor on "to",
		// let go at "releaseAt" (absent: held, the preview only); once
		benchWallHeld = false;
		if (const nlohmann::json drag = bench.value("wallDrag", nlohmann::json()); drag.is_object() && client->terrain) {
			static bool started = false, released = false;
			const nlohmann::json from = drag.value("from", nlohmann::json()), to = drag.value("to", nlohmann::json());
			// ("relative": true: metres from the ground point the camera looks at, taken once)
			static Vector3 origin(0.0f, 0.0f, 0.0f);
			static bool originTaken = false;
			if (drag.value("relative", false) && !originTaken && client->camera.direction.y < -0.01f) {
				const Camera& cam = client->camera;
				const float groundY = client->terrain->getHeight(cam.position.x, cam.position.z);
				origin = cam.position + cam.direction * ((cam.position.y - groundY) / -cam.direction.y);
				origin.y = 0.0f;
				originTaken = true;
				printf("BENCH wallDrag origin (%.2f, %.2f), camera [%.2f, %.2f, %.2f, %.3f, %.3f]\n", origin.x, origin.z,
					cam.position.x, cam.position.y, cam.position.z, cam.orientation.x, cam.orientation.y);
			}
			if (from.is_array() && from.size() == 2 && to.is_array() && to.size() == 2 && !released
				&& (originTaken || !drag.value("relative", false))) {
				const Vector3 a = origin + Vector3(from[0].get<float>(), 0.0f, from[1].get<float>());
				Vector3 b = origin + Vector3(to[0].get<float>(), 0.0f, to[1].get<float>());
				b.y = client->terrain->getHeightEx(b.x, b.z, false);
				const Vector3 ndc = b.transformScreenCoords(client->camera.sceneMatrix);
				g_mouseX = (int)((ndc.x + 1.0f) * g_windowWidth / 2.0f);
				g_mouseY = (int)((-ndc.y + 1.0f) * g_windowHeight / 2.0f);
				if (stampdownBlueprint) {
					stampdownFromCommand = true;
					if (!started) {
						started = true;
						wallDrag = { true, a };
						printf("BENCH wallDrag from (%.1f, %.1f) to (%.1f, %.1f)\n", a.x, a.z, b.x, b.z);
						fflush(stdout);
					}
					const bool hold = !drag.contains("releaseAt") || client->timeManager.currentTime < drag.value("releaseAt", 0.0f);
					benchWallHeld = hold;
					if (!hold) {
						released = true;
						const auto line = wallLine(a, peapos);
						int corners = 0;
						for (const WallPiece& wp : line)
							corners += wp.blueprint != stampdownBlueprint;
						printf("BENCH wallDrag released: %d pieces, %d corner\n", (int)line.size(), corners);
						fflush(stdout);
					}
				}
			}
		}
	}
	// Get ray
	rayDirection = getRay(client->camera).normal();
	nextSelectedObject = nullptr;
	nextSelectedObjectByMesh = nullptr;
	nextSelectedObjectBySphere = nullptr;
	nextSelObjDistanceByMesh = std::numeric_limits<float>::infinity();
	nextSelObjDistanceBySphere = std::numeric_limits<float>::infinity();
	nextSelFromBox.clear();

	if (client->gameSet) {
		if(!scene)
			scene = new Scene(gfx, &client->gameSet->modelCache);
		if (!particlesContainer)
			particlesContainer = new ParticleContainer;
		if (!psCache)
			psCache = new PSCache("Warrior Kings Game Set\\Particle_Systems");
		if (!particleRenderer)
			particleRenderer = new DefaultParticleRenderer(gfx, particlesContainer);
		// the fires' look this frame (RenderSettings::fireQuality: Low and High with the enhanced
		// renderers on Diligent)
		FireFx::BeginFrame(g_renderSettings.fireQuality, dynamic_cast<DiligentGfx*>(gfx) && client->terrain && UseEnhancedRenderers(gfx));
		FireFx::SetShares(&client->fireShares);
		s_benchFireBuildings.clear();

		numObjectsDrawn = 0;
		attachSceneEntities.clear();
		gpuBlobShadows = nullptr;
		if (auto* dgfx = dynamic_cast<DiligentGfx*>(gfx); dgfx && client->terrain && UseEnhancedRenderers(gfx)) {
			gpuBlobShadows = &dgfx->shadows.blobs;
			gpuBlobShadows->clear();
		}
		forestBegin();
		if (client->getLevel()) {
			PROFILE_SCOPE("Objects");
			drawObject(client->getLevel());
			forestDrawMarked();
		}
		drawExtendedTrees();
		if (fogOfWarOn()) {
			for (const auto& [id, copy] : fogOfWar.remembered)
				if (!fogOfWar.isBuildingSeen(copy->position))
					drawObject(copy.get(), true);
			for (const auto& [id, copy] : fogOfWar.treeGhosts)
				if (!fogOfWar.isSeen(copy->position))
					drawObject(copy.get(), true);
		}
		forestEnd();
		forestPick();
		// Mesh particles (wood planks, bricks, coins, shrapnel): their model at the particle,
		// spinning at the system's Rotations_Per_Second about an axis of its own, at its scale.
		// The particle renderer only draws sprites; these were blank squares before.
		if (particlesContainer) {
			const float now = client->timeManager.currentTime;
			for (auto& [key, list] : particlesContainer->particles)
				for (Particle& p : list) {
					PS_Particles& def = p.system->Particles;
					if (def.type != PSType::Mesh || def.Mesh.empty())
						continue;
					const float age = now - p.startTime;
					if (age < 0 || age > p.maxAge)
						continue;
					std::string path = def.Mesh;
					std::replace(path.begin(), path.end(), '/', '\\');
					const uint32_t seed = (uint32_t)(p.startTime * 7919.0f) ^ (uint32_t)(p.startPosition.x * 104729.0f);
					const float rps = def.Rotations_Per_Second[0] + (def.Rotations_Per_Second[1] - def.Rotations_Per_Second[0]) * ((seed & 255) / 255.0f);
					const float angle = age * rps * 6.2831853f;
					const auto [s1, s2, si] = def.Scale_Gradient.getAtTime(age, 1.0f);
					const float scale = s1 + (s2 - s1) * si;
					attachSceneEntities.emplace_back();
					SceneEntity& e = attachSceneEntities.back();
					e.model = client->gameSet->modelCache.getModel(path);
					e.transform = Matrix::getScaleMatrix(Vector3(scale, scale, scale)) * Matrix::getRotationXMatrix(angle + ((seed >> 8) & 255) * 0.0246f)
						* Matrix::getRotationYMatrix(angle * 0.7f + ((seed >> 16) & 255) * 0.0246f) * Matrix::getTranslationMatrix(p.getPosition(now));
					e.color = 0;
					e.animTime = 0;
					e.flags = 0;
					scene->add(&e);
				}
		}
		// Fire lights: one per fire (system and object), at its live particles' centre, its colour
		// their mean colour, stronger with more particles; the nearest to the camera are kept
		if (auto* dgfx = dynamic_cast<DiligentGfx*>(gfx); dgfx && particlesContainer && gpuBlobShadows) {
			std::vector<float>& lights = dgfx->shadows.fireLights;
			lights.clear();
			if (g_renderSettings.fireLights) {
				// the night light distance (RenderSettings::nightLightDistance) around the point the
				// camera looks at (as the shaders' LightFade): each light faded out over its last 30%
				const Vector3 target = client->camera.position + client->camera.direction.normal() * (DiligentGfx::ShadowEnvironment::SKY_OCC_RADIUS * 0.7f);
				const float reach = std::clamp(g_renderSettings.nightLightDistance, 100.0f, 600.0f);
				auto reachFade = [&](const Vector3& at) {
					const float dx = at.x - target.x, dz = at.z - target.z;
					const float t = std::clamp((std::sqrt(dx * dx + dz * dz) - reach * 0.7f) / (reach * 0.3f), 0.0f, 1.0f);
					return 1.0f - t * t * (3.0f - 2.0f * t);
				};
				struct Fire { Vector3 sum, emitters; float colour[3] = {}, alpha = 0, lowest = 1e9f; int count = 0; bool standing = false; };
				std::map<std::pair<void*, uint32_t>, Fire> fires;
				const float now = client->timeManager.currentTime;
				for (auto& [key, list] : particlesContainer->particles)
					for (Particle& p : list) {
						if (!p.system->emitsLight)
							continue;
						const float age = now - p.startTime;
						if (age < 0 || age > p.maxAge)
							continue;
						Fire& f = fires[{ key, p.objid }];
						const Vector3 at = p.getPosition(now);
						f.sum += at;
						f.emitters += p.startPosition;
						f.standing |= p.system->standingFire;
						f.lowest = std::min(f.lowest, at.y);
						const uint32_t c = p.getColor(now);
						const float a = (c >> 24) / 255.0f;
						for (int i = 0; i < 3; i++)
							f.colour[i] += ((c >> (16 - 8 * i)) & 255) / 255.0f * a;
						f.alpha += a;
						f.count++;
					}
				std::vector<std::pair<float, std::array<float, 7>>> list;
				// standing fires near one another are one light (the ground's 16 m squares): a wildfire's
				// or a burning town's dozens took every light, each a small pool, and the windows' too
				struct Pool { Vector3 sum; float weight = 0, reach = 0, most = 0, rgb[3] = {}; int count = 0; Vector3 at; float strength = 0, held = 1; };
				std::map<std::pair<int, int>, Pool> pools;
				for (auto& [key, f] : fires) {
					// at the fire's base (its particles rise), so that it lights the ground around it
					Vector3 at = f.sum / (float)f.count;
					at.y = f.lowest + 1.5f;
					const bool fireFx = FireFx::Level() > FireFx::ORIGINAL;
					const uint32_t seed = (uint32_t)(uintptr_t)key.first ^ (key.second * 0x9E3779B1U);
					// Low and High fire (FireEffects.h): a standing fire's light at its emitters (not
					// at its particles, jumping as they come and go), swaying with its flames
					if (fireFx && f.standing) {
						at = f.emitters / (float)f.count;
						at.y += 1.0f;
						at += FireFx::Sway(now, seed);
					}
					// the fire's hue at full brightness (the sprites' alpha-weighted colour, warmed:
					// their middles are near white), as strong as there are visible sprites
					if (f.alpha <= 0)
						continue;
					// (Low and High: more orange and a little dimmer, as their flames)
					float hue[3] = { f.colour[0] / f.alpha, f.colour[1] / f.alpha * (fireFx ? 0.55f : 0.7f), f.colour[2] / f.alpha * (fireFx ? 0.18f : 0.35f) };
					const float peak = std::max({ hue[0], hue[1], hue[2], 1e-3f });
					float strength = std::min(1.0f, f.alpha / 3.0f) * (fireFx ? 1.2f : 1.5f);
					float lightReach = 12.0f + 12.0f * std::min(1.0f, f.count / 24.0f);
					// Low and High fire: flickering with its flames; High: stronger and wider the more its
					// building is damaged
					// (a fire the weather is putting out: dimmer and nearer, as its flames shrink)
					if (const float share = FireFx::ShareOf(key.second); share < 1.0f) {
						strength *= 0.3f + 0.7f * share;
						lightReach *= 0.6f + 0.4f * share;
					}
					// (and its pool of light breathing with it)
					if (fireFx) {
						const float flicker = FireFx::Flicker(now, seed);
						strength *= flicker;
						lightReach *= 0.85f + 0.15f * flicker;
					}
					if (FireFx::Level() >= FireFx::HIGH) {
						const float damage = (FireFx::DamageOf(key.second) - 1.0f) / 0.6f;
						strength *= 1.0f + 0.2f * damage;
						lightReach *= 1.0f + 0.25f * damage;
					}
					// (a burning tree's flames, many times a building fire's: from higher up and further)
					const float grown = fireFx ? FireFx::ScaleOf(key.second) : 1.0f;
					lightReach *= std::clamp(0.7f + 0.3f * grown, 0.85f, 2.2f);
					at.y += std::clamp(grown - 1.0f, 0.0f, 6.0f);
					strength *= reachFade(at);
					if (strength <= 0.0f)
						continue;
					if (fireFx && f.standing) {
						Pool& p = pools[{ (int)std::floor(at.x / 16.0f), (int)std::floor(at.z / 16.0f) }];
						p.sum += at * strength;
						p.weight += strength;
						p.most = std::max(p.most, strength);
						p.reach = std::max(p.reach, lightReach);
						for (int i = 0; i < 3; i++)
							p.rgb[i] += hue[i] / peak * strength;
						p.count++;
						continue;
					}
					std::array<float, 7> l = { at.x, at.y, at.z, lightReach,
						hue[0] / peak * strength, hue[1] / peak * strength, hue[2] / peak * strength };
					list.push_back({ (at - client->camera.position).sqlen3(), l });
				}
				const float dark = g_environment.active ? 1.0f - g_environment.sun.daylight : 0.0f;
				for (auto& [square, p] : pools) {
					// (as bright as its brightest and a third of the others, twice at most; a little wider)
					p.at = p.sum * (1.0f / p.weight);
					p.strength = std::min(p.most + 0.33f * (p.weight - p.most), 2.0f * p.most) * (1.0f + 0.5f * dark);
					p.reach *= std::min(1.0f + 0.08f * (p.count - 1), 1.5f);
				}
				// Together no brighter anywhere than this: the shaders add the lights up and light the
				// land by the sum's 2.2nd power (linear light), so that a burning wood's in one another's
				// reach made the ground white at noon. By day the sun outshines them, at night they
				// are the light there is
				const float brightest = g_environment.active ? 0.8f + 4.2f * dark : 1.3f;
				for (auto& [square, p] : pools) {
					float sum = 0.0f;
					for (const auto& [other, q] : pools) {
						const float fade = std::max(1.0f - (q.at - p.at).len3() / q.reach, 0.0f);
						sum += q.strength * fade * fade;
					}
					p.held = sum > brightest ? brightest / sum : 1.0f;
				}
				for (const auto& [square, p] : pools) {
					const float strength = p.strength * p.held / p.weight;
					list.push_back({ (p.at - client->camera.position).sqlen3(), { p.at.x, p.at.y, p.at.z, p.reach, p.rgb[0] * strength, p.rgb[1] * strength, p.rgb[2] * strength } });
				}
				// at night (wkbai's day and night), the buildings' windows and torches, after the fires
				AddNightLights(client, client->camera.position, target, reach, list);
				std::sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
				// The nearest MAX_FIRE_LIGHTS are kept: those near the cut fade out towards the
				// distance of the first one left out (of the same kind: the fires come first), so
				// that none comes or goes at once as the camera moves and the order changes
				// Up to 5 lights are the windows' however many fires there are
				const size_t most = (size_t)DiligentGfx::ShadowEnvironment::MAX_FIRE_LIGHTS;
				const size_t numFires = (size_t)(std::find_if(list.begin(), list.end(), [](const auto& l) { return l.first >= 1e7f; }) - list.begin());
				const size_t numNight = list.size() - numFires;
				const size_t keepFires = std::min(numFires, most - std::min<size_t>(numNight, 5));
				const size_t keepNight = std::min(numNight, most - keepFires);
				const float cutFires = keepFires < numFires ? std::sqrt(list[keepFires].first) : -1.0f;
				const float cutNight = keepNight < numNight ? std::sqrt(list[numFires + keepNight].first - 1e7f) : -1.0f;
				for (size_t i = 0; i < list.size(); i++) {
					const bool night = i >= numFires;
					if (night ? i - numFires >= keepNight : i >= keepFires)
						continue;
					std::array<float, 7> l = list[i].second;
					if (const float cut = night ? cutNight : cutFires; cut > 0.0f) {
						const float d = std::sqrt(list[i].first - (night ? 1e7f : 0.0f));
						const float f = std::clamp((cut - d) / std::max(cut * 0.25f, 1.0f), 0.0f, 1.0f);
						for (int c = 4; c < 7; c++)
							l[c] *= f;
					}
					lights.insert(lights.end(), l.begin(), l.end());
				}
			}
		}
		// test runs: "benchmark": { ..., "particleTest": "<particle system>" } emits it 25 m in front
		// of the camera, to see a particle system on a screenshot
		static const std::string particleTest = g_settings.value("benchmark", nlohmann::json::object()).value("particleTest", std::string());
		if (!particleTest.empty() && particlesContainer && psCache && client->terrain) {
			Vector3 at = client->camera.position + Vector3(client->camera.direction.x, 0, client->camera.direction.z).normal() * 25.0f;
			at.y = client->terrain->getHeight(at.x, at.z) + 8.0f;
			particlesContainer->generate(psCache->getPS(particleTest), at, 0, client->timeManager.previousTime, client->timeManager.currentTime);
		}
		nextSelectedObject = nextSelectedObjectByMesh ? nextSelectedObjectByMesh : nextSelectedObjectBySphere;
		// test runs with "hover": what the mouse is over, in the log as it changes (the forest's
		// trees are picked from its grid, forestPick)
		if (BenchmarkEnabled()) {
			static const bool logHover = !g_settings.value("benchmark", nlohmann::json::object()).value("hover", std::string()).empty();
			static uint32_t lastHover = ~0u;
			const uint32_t now = nextSelectedObject ? nextSelectedObject->id : 0;
			if (logHover && now != lastHover) {
				lastHover = now;
				printf("Benchmark hover: %s #%u\n", nextSelectedObject ? nextSelectedObject->blueprint->name.c_str() : "nothing", now);
			}
		}
		// the help for what is under the cursor (F1, Alt+right-click): what it looks like to this
		// player, so a disguised spy opens the page of what it pretends to be
		if (nextSelectedObject && nextSelectedObject->blueprint) {
			const GameObjBlueprint* bp = nextSelectedObject->blueprint;
			if (const Client::Disguise* d = client->disguiseFor(nextSelectedObject); d && d->blueprint)
				bp = d->blueprint;
			if (bp->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
				Help::SetHovered("unit/" + bp->name);
			else if (bp->bpClass == Tags::GAMEOBJCLASS_BUILDING)
				Help::SetHovered("building/" + bp->name);
			else if (client->gameSet) {
				// a tree, a stone or gold outcrop, a sack (containers and props): its own page if it
				// has one, else the good it holds (the resources page's heading), else the screen
				std::string ids = "object/" + bp->name;
				if (bp->name.find("Sack") != std::string::npos)
					ids += "|mechanic/sacks";
				for (const char* good : { "Wood", "Stone", "Gold", "Food" }) {
					const int x = client->gameSet->items.names.getIndex(good);
					const auto it = x >= 0 ? bp->startItemValues.find(x) : bp->startItemValues.end();
					if (it != bp->startItemValues.end() && it->second > 0) {
						std::string lower = good;
						for (char& c : lower) c = (char)tolower((unsigned char)c);
						ids += "|mechanic/" + lower;
						break;
					}
				}
				Help::SetHovered(ids);
			}
		}

		// highlight hovered object; not in test runs ("benchmark"): they start detached but still read
		// the real cursor, and a building under it was drawn unshaded (SEFLAG_NOLIGHTING), so test
		// shots came out at random without its light (GI Ultra's lamps, 2026-11-11)
		if (nextSelectedObject && !BenchmarkEnabled()) {
			highlightedObjects.insert(nextSelectedObject);
			if (nextSelectedObject->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER
				&& nextSelectedObject->parent && nextSelectedObject->parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
				for (const auto& [chType, chList] : nextSelectedObject->parent->children) {
					if (chType.bpClass() == Tags::GAMEOBJCLASS_CHARACTER) {
						for (auto* child : chList) {
							highlightedObjects.insert(child->dyncast<ClientGameObject>());
						}
					}
				}
			}
		}
		static ClientInterface* healthTexOwner = nullptr; // from this ClientInterface's uiTexCache
		static texture healthTex[8];
		// the charge bar's arc around the feet, beside the health ring (WKB.exe 0x64D88F):
		// Power<n>.tga, n = 1 + 8 x Charge Bar / Charge Bar Capacity (at most 8), shown while it is
		// above 0. A peasant's is what it carries (the scripts add each load, delivery empties
		// it), an archer's its arrows, a cart's its load.
		static texture powerTex[8];
		static int chargeBar = -1, chargeBarCapacity = -1;
		if (healthTexOwner != this) {
			healthTexOwner = this;
			for (int i = 0; i < 8; ++i) {
				std::string name = "Interface\\InGame\\health" + std::to_string(i + 1) + ".tga";
				healthTex[i] = uiTexCache.getTexture(name.c_str(), false);
				name = "Interface\\InGame\\Power" + std::to_string(i + 1) + ".tga";
				powerTex[i] = uiTexCache.getTexture(name.c_str(), false);
			}
			chargeBar = client->gameSet->items.names.getIndex("Charge Bar");
			chargeBarCapacity = client->gameSet->items.names.getIndex("Charge Bar Capacity");
		}
		for (const auto& obj : highlightedObjects) {
			// a tree of the forest hovered: lifted out of it for this frame, drawn unshaded in the scene
			if (forestOn && forestHas(obj)) {
				const uint32_t slot = (uint32_t)obj->forestSlot;
				forest.trees[slot].hidden = true;
				forest.trees[slot].lifted = true;
				forest.markChanged(slot);
				forestLifted.push_back(slot);
				scene->add(&obj->sceneEntity);
			}
			obj->sceneEntity.flags |= SceneEntity::SEFLAG_NOLIGHTING;
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && terrainSpriteContainer && client->terrain) {
				float health = obj->getItem(Tags::PDITEM_HIT_POINTS);
				float capacity = obj->getItem(Tags::PDITEM_HIT_POINT_CAPACITY);
				Model* model = obj->getModel();
				if (model) {
					int healthIndex = (capacity > 0.0f) ? std::clamp(static_cast<int>(health * 8.0f / capacity), 0, 7) : 0;
					const float radius = model->getStaticModel()->getSphereRadius();
					const Vector3 pos = obj->position + Vector3(1, 0, 1) * (client->terrain->edge * 5.0f - radius);
					TerrainSpriteContainer::Point p1{ pos.x, pos.z };
					TerrainSpriteContainer::Point p2{ pos.x + 2.0f * radius, pos.z };
					TerrainSpriteContainer::Point p3{ pos.x, pos.z + 2.0f * radius };
					terrainSpriteContainer->addSprite(healthTex[healthIndex], p1, p2, p3);
					if (chargeBar >= 0 && chargeBarCapacity >= 0) {
						const float charge = obj->getItem(chargeBar), chargeCap = obj->getItem(chargeBarCapacity);
						if (chargeCap > 0.0f && charge > 0.0f && powerTex[0])
							terrainSpriteContainer->addSprite(powerTex[std::min(7, (int)(charge * 8.0f / chargeCap))], p1, p2, p3);
					}
				}
			}
		}
		highlightedObjects.clear();

		// The range circles of the selected objects (DISPLAY_SPRITE_WHEN_SELECTED, and those of the
		// objects that DISPLAY_SPRITE_WHEN_SELECTED_FOR finds), and later of the building being
		// placed: band textures on the ground, the value being the radius in metres
		rangeBands.clear();
		footprintTiles.clear();
		stampdownHidden.clear();
		stampdownRefusal.clear();
		auto addRangeBand = [this](const GameObjBlueprint::RangeSprite& band, const Vector3& centre, ScriptContext* ctx) {
			if (!band.radius || !client->terrain)
				return;
			const float r = band.radius->eval(ctx);
			if (!(r > 0.0f && r < 5000.0f))
				return;
			if (texture tex = uiTexCache.getTexture(band.texture.c_str(), false))
				rangeBands.push_back({ tex, centre, r });
		};
		auto addSelectedBands = [&](ClientGameObject* obj) {
			CliScriptContext ctx{ client, obj };
			for (const auto& band : obj->blueprint->spritesWhenSelected)
				addRangeBand(band, obj->position, &ctx);
		};
		for (ClientGameObject* sel : selection) {
			if (!sel)
				continue;
			addSelectedBands(sel);
			for (ObjectFinder* finder : sel->blueprint->spritesWhenSelectedFor) {
				CliScriptContext ctx{ client, sel };
				for (CommonGameObject* found : finder->eval(&ctx))
					if (found && !selection.count(found->dyncast<ClientGameObject>()))
						addSelectedBands(found->dyncast<ClientGameObject>());
			}
		}

		// test
		//Vector3 peapos = client->camera.position + getRay(client->camera).normal() * 16;
		peapos = Vector3(0, 0, 0);
		if(client->terrain)
			peapos = CalcStampdownPos(client->camera.position, rayDirection, *client->terrain, !editorOn);
		SceneEntity test;
		if (stampdownBlueprint && stampdownPlayer) {
			//test.model = client->gameSet->modelCache.getModel("Warrior Kings Game Set\\Characters\\Peasant\\Male\\Peasant1.MESH3");
			try {
				// The preview shows the building as it will be when finished, as WKB.exe's interface
				// does (0x64df2b): the foundation's MAP_TYPE_TAG "Fully Built Version" (the type it is
				// converted to when built); only the foundation itself is placed
				static int fullyBuiltTag = -1;
				static uint64_t tagOf = 0; // (the serial: another game set can be made at the same address)
				if (tagOf != client->gameSet->serial) {
					tagOf = client->gameSet->serial;
					fullyBuiltTag = client->gameSet->typeTags.names.getIndex("Fully Built Version");
				}
				auto finishedModel = [](const GameObjBlueprint* foundation) {
					if (auto it = foundation->mappedTypeTags.find(fullyBuiltTag); it != foundation->mappedTypeTags.end() && it->second) {
						try {
							return it->second->subtypes.at(0).appearances.at(0).animations.at(0).at(0);
						}
						catch (const std::out_of_range&) {
						}
					}
					return foundation->subtypes.at(0).appearances.at(0).animations.at(0).at(0);
				};
				test.model = finishedModel(stampdownBlueprint);
				// turned with [ and ]: the model, its footprint and its origin (WKB.exe 0x59a4d0 turns
				// the origin as the tiles), the city rectangle (StampdownPlan)
				Vector3 orientation = stampdownOrientation();
				const Vector3 cursorGround = peapos;
				if (auto* fp = stampdownBlueprint->footprint) {
					const auto rotOrigin = fp->rotateOrigin(orientation.y);
					peapos.x = std::floor(peapos.x / 5.0f) * 5.0f + 2.5f + rotOrigin.first;
					peapos.z = std::floor(peapos.z / 5.0f) * 5.0f + 2.5f + rotOrigin.second;
					if (client->terrain)
						peapos.y = client->terrain->getHeightEx(peapos.x, peapos.z, stampdownBlueprint->canWalkOnWater());
				}
				// A gatehouse pointed at a wall piece goes onto that wall (wkbai's own help; the play
				// test of 2026-11-18: "You cannot build a gatehouse on top of walls"): the cursor's
				// ground point lies behind a standing wall, a tile or more, so the gatehouse went
				// beside the wall, never onto it. The piece is the one the ray passes over (not the
				// hovered object: the preview hides the pieces it replaces, which then can't be
				// hovered, and the gatehouse flickered on and off the wall). It is turned along the
				// piece if it lay across (as ] would) and put where its four tiles take the piece's
				// tile (StampdownPlan); the click sends that spot.
				if (stampdownBlueprint->buildingType == Tags::BUILDINGTYPE_GATEHOUSE && client->terrain
					&& StampdownPlan::gatehouseOntoWall(client, client->clientPlayer.get(), stampdownBlueprint,
						StampdownPlan::wallOnRay(client, client->camera.position, cursorGround), cursorGround, stampdownQuarter, peapos))
					orientation = stampdownOrientation();
				// a wall being dragged: the line to the cursor (an L with its corner when the cursor
				// is off the press's row and column); the cursor's piece is the line's last, as it
				// will be placed
				const std::vector<WallPiece> line = wallDrag.active ? wallLine(wallDrag.start, peapos) : std::vector<WallPiece>();
				Vector3 at = peapos;
				if (!line.empty()) {
					at = line.back().position;
					orientation = line.back().orientation;
				}
				test.transform = Matrix::getRotationYMatrix(-orientation.y) * Matrix::getTranslationMatrix(at);
				test.color = stampdownPlayer->color;
				scene->add(&test);

				static std::vector<SceneEntity> planEntities;
				planEntities.clear();
				auto plan = StampdownPlan::getStampdownPlan(client, client->clientPlayer.get(), stampdownBlueprint, at, orientation);
				// a wall on the ring: the piece the server puts there (a corner where the ring turns)
				if (plan.placeBlueprint) {
					test.model = finishedModel(plan.placeBlueprint);
					const Vector3 ringAt((int)(at.x / 5.0f) * 5.0f + 2.5f, at.y, (int)(at.z / 5.0f) * 5.0f + 2.5f);
					test.transform = Matrix::getRotationYMatrix(-plan.placeOrientation.y) * Matrix::getTranslationMatrix(ringAt);
				}
				for (const auto& verdict : plan.tiles)
					footprintTiles.push_back({ verdict.x, verdict.z, verdict.ok });
				// the line's other pieces, the corner among them: each its finished model and its
				// tiles, green or red as each would be placed (the server checks each on its own)
				static std::vector<SceneEntity> lineEntities;
				lineEntities.clear();
				lineEntities.reserve(line.size());
				for (size_t i = 0; i + 1 < line.size(); i++) {
					const WallPiece& wp = line[i];
					const auto piece = StampdownPlan::getStampdownPlan(client, client->clientPlayer.get(), wp.blueprint, wp.position, wp.orientation);
					const bool valid = piece.status == StampdownPlan::Status::Valid;
					for (const auto& verdict : piece.tiles)
						footprintTiles.push_back({ verdict.x, verdict.z, verdict.ok && valid });
					SceneEntity& entity = lineEntities.emplace_back();
					entity.model = finishedModel(piece.placeBlueprint ? piece.placeBlueprint : wp.blueprint);
					Vector3 pieceAt = wp.position;
					Vector3 pieceTurn = wp.orientation;
					if (piece.placeBlueprint) {
						pieceAt = Vector3((int)(wp.position.x / 5.0f) * 5.0f + 2.5f, wp.position.y, (int)(wp.position.z / 5.0f) * 5.0f + 2.5f);
						pieceTurn = piece.placeOrientation;
					}
					entity.transform = Matrix::getRotationYMatrix(-pieceTurn.y) * Matrix::getTranslationMatrix(pieceAt);
					entity.color = stampdownPlayer->color;
					entity.flags |= valid ? SceneEntity::SEFLAG_PLACEABLE : SceneEntity::SEFLAG_BLOCKED;
					for (const auto& removal : piece.toRemove)
						stampdownHidden.push_back(removal.object.objid);
				}
				for (SceneEntity& entity : lineEntities)
					scene->add(&entity);				// red where it can't be placed (the server refuses it too), green where it can, as in
				// the original
				test.flags |= plan.status != StampdownPlan::Status::Valid ? SceneEntity::SEFLAG_BLOCKED : SceneEntity::SEFLAG_PLACEABLE;
				// its range circles, the values those of the player ("run on player!" in the game set)
				{
					CliScriptContext ctx{ client, stampdownPlayer.get() };
					for (const auto& band : stampdownBlueprint->spritesWhenStampingDown)
						addRangeBand(band, peapos, &ctx);
				}
				// a farm's soil, as WKB.exe's interface shows it while a "Standard Farm Foundation" is
				// placed (0x64d480): the "Fertility" of the terrain under it (Terrains.cpp: 0.5 to
				// 1.5) gives TOOLTIP_ARID_FARM up to 0.5, TOOLTIP_FERTILE_FARM from 1.5, else
				// TOOLTIP_FARM; here with the value as a percentage too. Where it is refused, why,
				// in WKB.exe's words (BUILDING_PLACEMENT_TOO_STEEP and the others)
				for (const auto& removal : plan.toRemove)
					stampdownHidden.push_back(removal.object.objid);
				// the new ring's tiles green under its poles, as the original's
				for (const auto& creation : plan.toCreate)
					footprintTiles.push_back({ (int)(creation.position.x / 5.0f), (int)(creation.position.z / 5.0f), true });
				// Test runs: "benchmark": { ..., "rangeBand": [radius, "<texture>"] } a range band around
				// the building being placed (the projected decals' screenshots)
				if (BenchmarkEnabled()) {
					const nlohmann::json rb = g_settings.value("benchmark", nlohmann::json::object()).value("rangeBand", nlohmann::json());
					if (rb.is_array() && rb.size() == 2)
						if (texture tex = uiTexCache.getTexture(rb[1].get<std::string>().c_str(), false))
							rangeBands.push_back({ tex, peapos, rb[0].get<float>() });
				}
				if (const char* refusal = StampdownPlan::statusTextKey(plan.status)) {
					stampdownRefusal = lang.getText(refusal);
					drawStampdownRefusal();
				}
				else if (stampdownBlueprint->name == "Standard Farm Foundation" && client->terrain) {
					static int fertilityItem = -1;
					static uint64_t itemsOf = 0; // (the serial: another game set can be made at the same address)
					if (itemsOf != client->gameSet->serial) {
						itemsOf = client->gameSet->serial;
						fertilityItem = client->gameSet->items.names.getIndex("Fertility");
					}
					if (const auto* tile = client->terrain->getPlayableTile((int)(peapos.x / 5.0f), (int)(peapos.z / 5.0f)); tile && fertilityItem >= 0) {
						float fertility = 0.0f;
						auto& groups = client->gameSet->associatedTileTexGroups;
						if (auto it = groups.find(tile->texture->grp->name); it != groups.end())
							if (auto vt = it->second->itemValues.find(fertilityItem); vt != it->second->itemValues.end())
								fertility = vt->second;
						const char* key = fertility <= 0.5f ? "TOOLTIP_ARID_FARM" : fertility >= 1.5f ? "TOOLTIP_FERTILE_FARM" : "TOOLTIP_FARM";
						ImGui::SetTooltip("%s\n%s", lang.getText(key).c_str(), Tr("tooltip.fertility", "Fertility {percent}%", { { "percent", std::to_string(std::lround(fertility * 100.0f)) } }).c_str());
					}
				}
				planEntities.reserve(plan.toCreate.size());
				// the ring's new pieces as the original shows them (the user's screenshots of WKB.exe):
				// the banner poles of their foundations only, untinted, refused or not, over the
				// ring's green tiles; the poles are the foundation model's attachments (a stockade's
				// Stockade\Construction\Default.MESH3: Flags\CON_FLAP), the model itself (the wall's
				// shape, which rises as it is built) is left out
				for (auto& creation : plan.toCreate) {
					auto& entity = planEntities.emplace_back();
					entity.transform = Matrix::getRotationYMatrix(-creation.orientation.y) * Matrix::getTranslationMatrix(creation.position);
					entity.model = creation.blueprint->subtypes.at(0).appearances.at(0).animations.at(0).at(0);
					entity.color = stampdownPlayer->color;
				}
				for (auto& entity : planEntities)
					drawAttachmentPoints(&entity);
			}
			catch (const std::out_of_range &) {
				// nop
			}
		}
		for (auto& sfx : client->specialEffects) {
			if (sfx.attachedObj)
				sfx.entity.transform = sfx.attachedObj->getWorldMatrix();
			Vector3 ttpp = sfx.entity.transform.getTranslationVector().transformScreenCoords(client->camera.sceneMatrix);
			if (ttpp.x >= -1 && ttpp.x <= 1 && ttpp.y >= -1 && ttpp.y <= 1 && ttpp.z >= -1 && ttpp.z <= 1) {
				sfx.entity.animTime = (uint32_t)((client->timeManager.currentTime - sfx.startTime) * 1000.0f);
				scene->add(&sfx.entity);
				drawAttachmentPoints(&sfx.entity);
			}
		}
		updateOrderFlags();
		for (OrderFlag& f : orderFlags)
			if (f.entity.model) {
				f.entity.animTime = (uint32_t)(SDL_GetTicks() - f.startTicks);
				scene->add(&f.entity);
			}
		// A right-drag's line, as WKB.exe (0x64db18): Schematics\White_Line (a thin prism 1 m long
		// down -z) stretched from the flag towards the point under the mouse, raised 0.5 m there and
		// at most 5 m long, so it shows the facing, not the distance; none within 2.5 m
		static const char* dragLinePath = "Warrior Kings Game Set\\Schematics\\White_Line.MESH3";
		if (formationDrag.active && client->terrain && client->gameSet && FileExists(dragLinePath)
			&& (peapos - formationDrag.start).sqlen2xz() > FORMATION_DRAG_MIN * FORMATION_DRAG_MIN) {
			const Vector3 start(formationDrag.start.x, client->terrain->getHeightEx(formationDrag.start.x, formationDrag.start.z, true), formationDrag.start.z);
			const Vector3 end(peapos.x, client->terrain->getHeightEx(peapos.x, peapos.z, true) + 0.5f, peapos.z);
			const Vector3 dir = (end - start).normal();
			const float shown = std::min((end - start).len3(), 5.0f);
			// (across and up: perpendicular to the line, 4 times the prism's 3 cm, as wide as the
			// original's line looks on screen)
			Vector3 across = Vector3(0, 1, 0).cross(dir);
			across = (across.sqlen3() < 1e-6f ? Vector3(1, 0, 0) : across.normal()) * 4.0f;
			const Vector3 up = dir.cross(across).normal() * 4.0f;
			Matrix m = Matrix::getIdentity();
			m._11 = across.x; m._12 = across.y; m._13 = across.z;
			m._21 = up.x; m._22 = up.y; m._23 = up.z;
			m._31 = -dir.x * shown; m._32 = -dir.y * shown; m._33 = -dir.z * shown;
			m._41 = start.x; m._42 = start.y; m._43 = start.z;
			dragLineEntity.model = client->gameSet->modelCache.getModel(dragLinePath);
			dragLineEntity.transform = m;
			dragLineEntity.color = 0;
			dragLineEntity.flags = SceneEntity::SEFLAG_NOLIGHTING;
			if (dragLineEntity.model)
				scene->add(&dragLineEntity);
		}
		// The rally points of the selected buildings (where their new units go), with the
		// original's rally flag
		rallyFlagEntities.clear();
		static const char* rallyFlagPath = "Warrior Kings Game Set\\Flags\\Land_Spawn_Rally_Point.ANIM3";
		for (ClientGameObject* sel : selection) {
			if (!sel || sel->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || sel->spawnedUnitCommand < 0
				|| sel->spawnedUnitDestination.x < 0.0f || !client->terrain || !FileExists(rallyFlagPath))
				continue;
			const Vector3& dest = sel->spawnedUnitDestination;
			SceneEntity& flag = rallyFlagEntities.emplace_back();
			flag.model = client->gameSet->modelCache.getModel(rallyFlagPath);
			flag.transform = Matrix::getTranslationMatrix(Vector3(dest.x, client->terrain->getHeightEx(dest.x, dest.z, true), dest.z));
			flag.color = sel->getPlayer()->color;
			flag.animTime = WindAnimTime(flag.model, (uint32_t)SDL_GetTicks(), sel->id, 1.0f);
			scene->add(&flag);
		}
		// (the fire levels: a looping effect's particles carry its object's id, a burning building's
		// fires burn by its damage, FireFx::SetDamage; Original: as before, no id)
		static uint64_t fireItemsOf = 0; // (the serial: another game set can be made at the same address)
		static int fireIntegrity = -1, fireCapacity = -1, fireEffect = -1;
		if (FireFx::Level() > FireFx::ORIGINAL && fireItemsOf != (client->gameSet ? client->gameSet->serial : 0)) {
			fireItemsOf = client->gameSet ? client->gameSet->serial : 0;
			fireIntegrity = client->gameSet ? client->gameSet->items.names.getIndex("Structural Integrity") : -1;
			fireCapacity = client->gameSet ? client->gameSet->items.names.getIndex("Structural Integrity Capacity") : -1;
			fireEffect = client->gameSet ? client->gameSet->specialEffectTags.names.getIndex("Building Fire") : -1;
		}
		// (a fire the weather is putting out carries its id at Original too: its sprites shrink)
		auto fireObject = [&](ClientGameObject* obj) -> uint32_t {
			if (!obj || (FireFx::Level() == FireFx::ORIGINAL && !FireFx::HasShare(obj->id)))
				return 0;
			if (FireFx::Level() == FireFx::ORIGINAL)
				return obj->id;
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && fireIntegrity >= 0 && fireCapacity >= 0) {
				const float capacity = obj->getItem(fireCapacity);
				if (capacity > 0.0f)
					FireFx::SetDamage(obj->id, obj->getItem(fireIntegrity) / capacity);
			}
			return obj->id;
		};
		for (auto& lsfx : client->loopingSpecialEffects) {
			Vector3 ttpp = lsfx.second.transform.getTranslationVector().transformScreenCoords(client->camera.sceneMatrix);
			if (ttpp.x >= -1 && ttpp.x <= 1 && ttpp.y >= -1 && ttpp.y <= 1 && ttpp.z >= -1 && ttpp.z <= 1) {
				lsfx.second.animTime = (uint32_t)(client->timeManager.currentTime * 1000.0f);
				scene->add(&lsfx.second);
				drawAttachmentPoints(&lsfx.second, fireObject(lsfx.first.first.get()));
			}
			// (a burning building off the view burns on: its smoke, its flames' tips and its light
			// reach into it, and died away as its middle left it, to build up again as it came back)
			else if (FireFx::Level() > FireFx::ORIGINAL && fireEffect >= 0 && lsfx.first.second == fireEffect) {
				lsfx.second.animTime = (uint32_t)(client->timeManager.currentTime * 1000.0f);
				drawAttachmentPoints(&lsfx.second, fireObject(lsfx.first.first.get()));
			}
		}
		drawBenchmarkFires();
		drawBurningTrees();
		if (client->terrain) {
			// a test run's sun ("benchmark": { "sunVector": [x, y, z] }), for comparing with the original
			if (BenchmarkEnabled()) {
				const auto& bench = g_settings.value("benchmark", nlohmann::json());
				if (bench.contains("sunVector") && bench["sunVector"].is_array() && bench["sunVector"].size() == 3)
					client->terrain->sunVector = Vector3(bench["sunVector"][0].get<float>(), bench["sunVector"][1].get<float>(), bench["sunVector"][2].get<float>());
			}
			scene->sunDirection = client->terrain->sunVector;
			scene->sunColor = client->terrain->sunColor;
		}
		// wkbai's day and night, seasons and weather: the sun, fog and grade (none: the map's)
		UpdateEnvironmentView(client, scene);
		UpdateAmbientAudio(client, &chronicle); // (the wind, the thunder, the water, the land ...: AmbientAudio.cpp)
		if (auto* dgfx = dynamic_cast<DiligentGfx*>(gfx)) {
			dgfx->shadows.time = client->timeManager.currentTime;
			dgfx->shadows.cloudShadows = g_renderSettings.cloudShadows;
			// ray-traced shadows instead of the shadow map, where the GPU can
			dgfx->shadows.rayShadowsOn = g_renderSettings.staticShadows && g_renderSettings.rtShadows && dgfx->shadows.rayShadowsSupported;
			dgfx->shadows.staticShadows = g_renderSettings.staticShadows && !dgfx->shadows.rayShadowsOn;
			dgfx->shadows.rayReflectionsOn = g_renderSettings.rtReflections && g_renderSettings.waterQuality >= RenderSettings::WATER_LOW && dgfx->shadows.rayShadowsSupported;
			// the reflections on buildings and units (with the models lit per pixel); Ultra's rays where
			// the GPU can, else as High
			dgfx->shadows.modelReflections = g_renderSettings.modelLighting ? g_renderSettings.modelReflections : 0;
			dgfx->shadows.modelRtReflectionsOn = dgfx->shadows.modelReflections >= 2 && dgfx->shadows.rayShadowsSupported;
		}
		if (!sceneRenderer) {
			if (UseEnhancedRenderers(gfx))
				sceneRenderer = new DiligentEnhancedSceneRenderer(gfx, scene, &client->camera);
			else
				sceneRenderer = new DefaultSceneRenderer(gfx, scene, &client->camera);
		}
		TracyCZoneEnd(zoneScene);
		// Once per level, then about once a second for objects that arrived since
		static const bool prewarm = g_settings.value<bool>("prewarmModels", true);
		if (prewarm && (prewarmedLevel != client->getLevel() || --prewarmCountdown <= 0))
			prewarmLevel();
		// the depth pre-pass (the ray-traced shadows or the ambient occlusion on): the models',
		// the ground's and the water's surfaces' depth into the lighting depth, the masks from it;
		// then the scene is drawn and shaded with them
		if (auto* dgfx = dynamic_cast<DiligentGfx*>(gfx); dgfx && dgfx->LightingPrepassWanted()) {
			auto* esr = dynamic_cast<DiligentEnhancedSceneRenderer*>(sceneRenderer);
			auto* etr = showTerrain ? dynamic_cast<DiligentEnhancedTerrainRenderer*>(terrainRenderer) : nullptr;
			if (esr) {
				PROFILE_SCOPE("Depth pre-pass");
				if (Diligent::ITextureView* dsv = dgfx->BeginLightingPrepass()) {
					// the models' frame prepared (shadow map, GI, ray-tracing structures), the ground's
					// and the water's depth, kept as the surface depth (the projected decals'), then
					// the models' depth
					esr->renderDepth(nullptr);
					if (etr) {
						if (bool* bump = etr->bumpMapping())
							*bump = g_renderSettings.bumpMapping;
						etr->renderDepth(dsv);
						etr->renderWaterDepth();
					}
					dgfx->SnapshotSurfaceDepth();
					esr->renderDepth(dsv);
					dgfx->FinishLightingPrepass(client->camera);
				}
			}
		}
		drawSky();
		{
			ZoneScopedN("Scene rendering");
			PROFILE_SCOPE("Scene");
			sceneRenderer->render();
		}
		scene->clear();
	}
	else {
		TracyCZoneEnd(zoneScene);
		drawSky();
	}

	if (terrainRenderer && showTerrain) {
		ZoneScopedN("Terrain rendering");
		PROFILE_SCOPE("Terrain");
		if (bool* bump = terrainRenderer->bumpMapping())
			*bump = g_renderSettings.bumpMapping;
		terrainRenderer->render();
	}

	if (terrainSpriteRenderer && showTerrain) {
		ZoneScopedN("Terrain sprites");
		PROFILE_SCOPE("Terrain sprites");
		terrainSpriteRenderer->render();
	}
	if (terrainSpriteContainer)
		terrainSpriteContainer->clear();
	if (showTerrain) {
		drawRangeBands();
		drawFootprintTiles();
		// wkbai's weather: flood water over the land, footprints in snow and mud
		PROFILE_SCOPE("Ground weather");
		DrawGroundWeather(gfx, client, client->camera);
	}
	// "Clouds from above": the clouds below the horizon, over the land (only with the camera above them)
	if (skyRenderer)
		skyRenderer->drawOver();

	if (particleRenderer && particlesContainer) {
		ZoneScopedN("Particles");
		PROFILE_SCOPE("Particles and weather");
		// soft: faded where they meet the ground, the water and the models (the depth pre-pass)
		auto* dgfx = dynamic_cast<DiligentGfx*>(gfx);
		if (dgfx)
			dgfx->SetSoftParticles(true);
		gfx->BeginParticles();
		gfx->BeginBatchDrawing();
		particleRenderer->render(client->timeManager.previousTime, client->timeManager.currentTime, client->camera);
		// the fires the particle renderer left to the fire shader (Low and High)
		FireFx::Draw(gfx, client->camera, client->timeManager.currentTime);
		particlesContainer->update(client->timeManager.currentTime);
		ChimneySmoke::Draw(gfx, client->camera, client->timeManager.currentTime);
		DrawWeather(gfx, client, client->camera);
		if (dgfx) {
			dgfx->SetSoftParticles(false);
			gfx->BeginParticles(); // (the state without them)
		}
		// the drips: centimetre drops, without the soft fade (over metres it would hide them)
		BloodDrip::Draw(gfx, client->camera, client->timeManager.currentTime);
	}

	if (postGfx) {
		if (fogOn && !fogOfWar.drawTiles.empty())
			postGfx->SetFogOfWar(fogOfWar.drawTiles.data(), fogOfWar.drawWidth, fogOfWar.drawHeight, fogOfWar.version,
				client->camera.viewMatrix.getInverse4x3(), g_renderSettings.fogOfWarBrightness, (uint32_t)fogOfWar.drawPad);
		PROFILE_SCOPE("Post-processing");
		postGfx->ApplyPostProcessing(client->camera);
	}

	if (selBoxOn) {
		gfx->InitRectDrawing();
		gfx->NoTexture(0);
		gfx->DrawFrame(selBoxStartX, selBoxStartY, selBoxEndX - selBoxStartX, selBoxEndY - selBoxStartY, -1);
	}

	drawLoadingScreen();
	if (loadingDone) {
		drawChronicle();
		drawWindGauge();
	}
	// agent control: every player and spectator sees who has it on (the host's list), all game long
	if (!client->agentPlayers.empty()) {
		std::string text = "[AGENT] Agent control on for: ";
		for (size_t i = 0; i < client->agentPlayers.size(); i++)
			text += (i ? ", " : "") + client->agentPlayers[i];
		ImDrawList* dl = ImGui::GetForegroundDrawList();
		const ImVec2 size = ImGui::CalcTextSize(text.c_str());
		const ImVec2 p((ImGui::GetIO().DisplaySize.x - size.x) * 0.5f, 28.0f);
		dl->AddRectFilled(ImVec2(p.x - 8, p.y - 2), ImVec2(p.x + size.x + 8, p.y + size.y + 2), IM_COL32(40, 25, 0, 220), 4.0f);
		dl->AddRect(ImVec2(p.x - 8, p.y - 2), ImVec2(p.x + size.x + 8, p.y + size.y + 2), IM_COL32(230, 150, 20, 255), 4.0f, 0, 1.5f);
		dl->AddText(p, IM_COL32(255, 190, 60, 255), text.c_str());
	}

	// Test runs: "benchmark": { ..., "drawCursor": true } draws the cursor into the frame (the
	// screenshots leave out the system's cursor)
	// The agent's cursor too, while it has the input (AgentInput): the system's cursor stays with
	// the person's mouse
	if (currentCursor && (AgentInput::HasInput()
		|| (BenchmarkEnabled() && g_settings.value("benchmark", nlohmann::json::object()).value("drawCursor", false)))) {
		int cw, ch;
		WndCursorSize(currentCursor, cw, ch);
		const ImVec2 at((float)UiMouseX(), (float)UiMouseY());
		ImGui::GetForegroundDrawList()->AddImage(uiTexCache.getTexture(WndCursorPath(currentCursor), false), at,
			ImVec2(at.x + cw / g_uiScale, at.y + ch / g_uiScale));
		AgentInput::MarkCursorDrawn();
	}
	{
		ZoneScopedN("ImGui rendering");
		PROFILE_SCOPE("UI");
		gfx->InitImGuiDrawing();
		ImGuiImpl_Render(gfx, false);
	}
	{
		PROFILE_SCOPE("Unit portrait");
		drawSelectionPortrait();
	}
	// the agent's screenshot with the portrait in it (it is drawn after the HUD)
	AgentServer::TakeScreenshotIfAsked(gfx);
	// Test runs: "benchmark": { ..., "loadingScreenshot": path } once the loading screen is at stage 4
	// (a guest: once the host has sent the rows of the players)
	const bool rowsIn = client->localServer || client->loadingRows.size() > 1;
	loadingScreenshots();
	if (BenchmarkEnabled() && !loadingDone && loadingStage >= 4 && rowsIn
		&& !g_settings.value("benchmark", nlohmann::json::object()).contains("loadingScreenshots")) {
		static bool shot = false;
		const std::string path = g_settings.value("benchmark", nlohmann::json::object()).value("loadingScreenshot", std::string());
		if (!shot && !path.empty()) {
			shot = true;
			printf("Loading screenshot %s: %s\n", path.c_str(), gfx->SaveScreenshot(path.c_str()) ? "saved" : "failed");
		}
	}

	{
		ZoneScopedN("Present");
		if (const char* screenshot = BenchmarkScreenshotDue())
			printf("Screenshot %s: %s\n", screenshot, gfx->SaveScreenshot(screenshot) ? "saved" : "failed");
		if (!chatScreenshot.empty()) {
			printf("Chat screenshot %s: %s\n", chatScreenshot.c_str(), gfx->SaveScreenshot(chatScreenshot.c_str()) ? "saved" : "failed");
			fflush(stdout);
			chatScreenshot.clear();
		}
		gfx->EndDrawing();
	}
	g_frameStats.frameEnd();
	// Test runs: "benchmark": { ..., "census": <seconds> } prints each player's characters and
	// buildings by type every that many seconds of game time ("CENSUS t=... player ...")
	if (BenchmarkEnabled() && client->getLevel()) {
		static float nextCensus = 0.0f;
		const float every = g_settings.value("benchmark", nlohmann::json::object()).value("census", 0.0f);
		if (every > 0.0f && client->timeManager.currentTime >= nextCensus) {
			nextCensus = client->timeManager.currentTime + every;
			for (const auto& [type, players] : client->getLevel()->children) {
				for (CommonGameObject* player : players) {
					if (player->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER)
						continue;
					std::map<std::string, int> counts;
					int characters = 0, buildings = 0;
					auto count = [&](CommonGameObject* obj, auto& self) -> void {
						for (const auto& [ctype, children] : obj->children)
							for (CommonGameObject* child : children) {
								const int cls = child->blueprint->bpClass;
								if (cls == Tags::GAMEOBJCLASS_CHARACTER) {
									characters++;
									counts[child->blueprint->name]++;
									// what they are doing (single player: the local server's objects)
									if (Server* server = Server::instance)
										if (ServerGameObject* sobj = server->findObject(child->id)) {
											const Order* order = sobj->orderConfig.getCurrentOrder();
											counts["order:" + (order ? server->gameSet->orders.getString(order->blueprint->bpid) : std::string("idle"))]++;
										}
								}
								else if (cls == Tags::GAMEOBJCLASS_BUILDING) {
									buildings++;
									counts[child->blueprint->name]++;
									// resources stored in buildings (villages, warehouses)
									for (int item : { Tags::PDITEM_FOOD, Tags::PDITEM_WOOD, Tags::PDITEM_GOLD })
										if (const float v = child->getItem(item); v != 0.0f)
											counts[std::string("stock:") + child->blueprint->name + ":" + Tags::PDITEM_tagDict.getStringFromID(item)] += (int)v;
								}
								self(child, self);
							}
					};
					count(player, count);
					printf("CENSUS t=%.0f player %u (%s): food %.0f wood %.0f gold %.0f, %d characters, %d buildings:", client->timeManager.currentTime,
						player->id, player->blueprint->name.c_str(), player->getItem(Tags::PDITEM_FOOD), player->getItem(Tags::PDITEM_WOOD),
						player->getItem(Tags::PDITEM_GOLD), characters, buildings);
					for (const auto& [name, n] : counts)
						printf(" %s=%d", name.c_str(), n);
					printf("\n");
				}
			}
			fflush(stdout);
		}
		// "traceOrder": "<order>": every 2 s of game time, the first unit doing that order (its
		// task, target and items), to follow a unit's work in a test run ("TRACE t=...")
		const std::string traceOrder = g_settings.value("benchmark", nlohmann::json::object()).value("traceOrder", std::string());
		static float nextTrace = 0.0f;
		static uint32_t tracedId = 0;
		if (!traceOrder.empty() && Server::instance && client->timeManager.currentTime >= nextTrace) {
			nextTrace = client->timeManager.currentTime + 2.0f;
			Server* server = Server::instance;
			const int orderIndex = server->gameSet->orders.names.getIndex(traceOrder);
			ServerGameObject* traced = tracedId ? server->findObject(tracedId) : nullptr;
			if (!traced && orderIndex >= 0) {
				for (const auto& [id, obj] : server->idmap) {
					auto* s = obj->dyncast<ServerGameObject>();
					const Order* o = s->orderConfig.getCurrentOrder();
					if (o && o->blueprint->bpid == orderIndex) { traced = s; tracedId = id; break; }
				}
			}
			if (traced) {
				std::string task = "-", target = "-";
				float distance = -1.0f;
				if (Order* o = traced->orderConfig.getCurrentOrder()) {
					task = server->gameSet->orders.getString(o->blueprint->bpid);
					if (Task* t = o->getCurrentTask()) {
						task += " / " + server->gameSet->tasks.getString(t->blueprint->bpid);
						if (ServerGameObject* tg = t->target.get()) {
							target = tg->blueprint->name + " #" + std::to_string(tg->id) + " at (" + std::to_string((int)tg->position.x) + ","
								+ std::to_string((int)tg->position.z) + ") footprint tiles " + std::to_string(tg->blueprint->footprint ? tg->blueprint->footprint->tiles.size() : 0);
							distance = (tg->position - traced->position).len2xz();
						}
					}
				}
				printf("TRACE t=%.0f unit %u at (%.0f,%.0f) moving %d anim %d: %s -> %s dist %.1f items:", client->timeManager.currentTime, traced->id,
					traced->position.x, traced->position.z, (int)traced->movement.isMoving(), traced->animationIndex, task.c_str(), target.c_str(), distance);
				for (const auto& [item, value] : traced->items)
					if (value != 0.0f)
						printf(" %s=%g", server->gameSet->items.names.getString(item).c_str(), value);
				printf("\n");
				fflush(stdout);
			}
		}
	}
	BenchmarkFrameEnd(client->terrain && client->gameSet);
	PlayerBenchmark::FrameEnd(client->terrain && client->gameSet && client->getLevel());
	// (test runs: the level restarted, as the menu's Restart does: BenchmarkRestartDue)
	if (leaveAction.empty() && BenchmarkRestartDue())
		leaveAction = "restart";
	LoadingSetInFrame(false);
	HandleWindow();

	nextFps++;
	time_t tim = time(NULL);
	if (tim >= lastfpscheck + 1) {
		framesPerSecond = nextFps;
		nextFps = 0;
		lastfpscheck = tim;
	}
}

// Extend map's trees' forest slots freed (hidden), if they are of the forest as it is
void ClientInterface::freeExtendedTreeSlots()
{
	if (extForestGen == forestGen)
		for (uint32_t slot : extForestSlots)
			if (slot < forest.trees.size() && slot < forestOwner.size() && forestOwner[slot] >= EXT_TREE_ID_BASE) {
				forest.trees[slot].hidden = true;
				forest.markChanged(slot);
				forestOwner[slot] = 0;
				forestFree.push_back(slot);
			}
	extForestSlots.clear();
}

// Extend map's trees gone (the extension switched off, or made again with the far rings or its
// detail changed): their entities and their forest slots. The slots had stayed, the trees
// standing in the air over the sea and the map's edge once the near land was switched off
// (the user's report, 2026-12-18)
void ClientInterface::dropExtendedTrees()
{
	freeExtendedTreeSlots();
	extTreeEntities.clear();
	extTreeLooks.clear();
	extTreesFor = nullptr;
}

// Extend map's trees: an entity per tree with one of the level's tree models (by the tree's
// number), drawn within the view distance and roughly in front of the camera
void ClientInterface::drawExtendedTrees()
{
	const std::vector<ExtendedTree>* trees = terrainRenderer ? terrainRenderer->extendedTrees() : nullptr;
	// (test runs: "WKB_NO_EXT_TREES": the extension without its trees)
	static const bool noExtTrees = getenv("WKB_NO_EXT_TREES") != nullptr;
	if (noExtTrees)
		trees = nullptr;
	if (!trees || trees->empty()) {
		dropExtendedTrees();
		if (!trees) {
			extTreeModels.clear();
			extTreeSamples.clear();
			extTreeCounted.clear();
			extTreesSamples = extTreesSamplesSeen = 0;
		}
		return;
	}
	// (the map's trees are counted as they are first drawn: the far ones made once that count has
	// stayed the same for 30 frames, and again when it grows later)
	if (extTreeSamples.size() != extTreesSamplesSeen) {
		extTreesSamplesSeen = extTreeSamples.size();
		extTreesQuiet = 0;
	}
	else if (extTreesQuiet < 1000)
		extTreesQuiet++;
	if (extTreeModels.empty() || extTreeSamples.empty() || (!extTreesFor && extTreesQuiet < 30))
		return;
	if (extTreesFor != trees || (extTreesSamples != extTreeSamples.size() && extTreesQuiet >= 30)) {
		extTreesFor = trees;
		extTreesModels = extTreeModels.size();
		extTreesSamples = extTreeSamples.size();
		extForestModels = ~(size_t)0; // (the forest's slots taken again)
		extTreeEntities.clear();
		extTreeEntities.reserve(trees->size());
		extTreeLooks.clear();
		extTreeLooks.reserve(trees->size());
		// the map's trees in cells of 40 units, each cell's count per model; a far tree takes its
		// model by the counts round the map's nearest place to it (the cells out to where there
		// are 24 trees at least), so a far wood has the trees of the map's woods beside it
		constexpr float CELL = 40.0f;
		float lx = 1e30f, lz = 1e30f, hx = -1e30f, hz = -1e30f;
		for (const ExtTreeSample& s : extTreeSamples) {
			lx = std::min(lx, s.x); lz = std::min(lz, s.z);
			hx = std::max(hx, s.x); hz = std::max(hz, s.z);
		}
		const size_t nm = extTreeModels.size();
		const int cw = (int)((hx - lx) / CELL) + 1, ch = (int)((hz - lz) / CELL) + 1;
		std::vector<uint32_t> cells((size_t)cw * ch * nm, 0);
		for (const ExtTreeSample& s : extTreeSamples)
			cells[((size_t)((int)((s.z - lz) / CELL)) * cw + (int)((s.x - lx) / CELL)) * nm + s.model]++;
		std::vector<uint32_t> mix(nm);
		auto pickModel = [&](const ExtendedTree& t) -> const ExtTreeModel& {
			const int cx = std::clamp((int)((t.x - lx) / CELL), 0, cw - 1), cz = std::clamp((int)((t.z - lz) / CELL), 0, ch - 1);
			uint32_t total = 0;
			for (int r = 1; ; r *= 2) {
				std::fill(mix.begin(), mix.end(), 0u);
				total = 0;
				for (int z = std::max(cz - r, 0); z <= std::min(cz + r, ch - 1); z++)
					for (int x = std::max(cx - r, 0); x <= std::min(cx + r, cw - 1); x++)
						for (size_t m = 0; m < nm; m++) {
							const uint32_t c = cells[((size_t)z * cw + x) * nm + m];
							mix[m] += c;
							total += c;
						}
				if (total >= 24 || (r > cw && r > ch))
					break;
			}
			uint32_t u = (uint32_t)(((uint64_t)(t.variant * 2654435761u) * total) >> 32);
			for (size_t m = 0; m < nm; m++) {
				if (u < mix[m])
					return extTreeModels[m];
				u -= mix[m];
			}
			return extTreeModels[t.variant % nm];
		};
		for (const ExtendedTree& t : *trees) {
			const ExtTreeModel& m = pickModel(t);
			SceneEntity e;
			e.model = m.model;
			const float s = m.scale * t.scale;
			e.transform = Matrix::getScaleMatrix(Vector3(s, s, s)) * Matrix::getRotationYMatrix(t.yaw) * Matrix::getTranslationMatrix(Vector3(t.x, t.y, t.z));
			e.flags = m.flags;
			e.animTime = (uint32_t)(t.variant & 0xFFFF);
			// a broadleaf tree's bare look: the leafless tree made in code, as the map's own get in
			// winter (they had kept their leaves, the play test of 2026-11-12)
			ExtTreeLook look{ e.model, e.transform, nullptr, e.transform, e.flags, 0x9E000000u + (uint32_t)extTreeLooks.size() };
			look.leafKind = m.leafKind;
			if (m.broadleaf && client->gameSet) {
				look.bare = LeaflessTreeModel(client->gameSet->modelCache, (int)(look.id * 2654435761u >> 28), false);
				look.bareTransform = Matrix::getScaleMatrix(Vector3(m.height, m.height, m.height)) * e.transform;
			}
			// the fir Pine04's under deep snow (SnowyFirModel)
			if (client->gameSet)
				look.snowy = SnowyFirModel(client->gameSet->modelCache, m.model);
			extTreeEntities.push_back(e);
			extTreeLooks.push_back(look);
		}
		// the far land's trees (FarTrees.h): the level's most grown tree models (up to 16) drawn
		// as pictures from 8 sides, each taking the share of the far trees the map's own trees
		// give it
		if (terrainRenderer->farTreeCount() > 0) {
			const uint32_t t0 = SDL_GetTicks();
			std::vector<uint32_t> counts(extTreeModels.size(), 0);
			for (const ExtTreeSample& s : extTreeSamples)
				counts[s.model]++;
			std::vector<size_t> order(extTreeModels.size());
			for (size_t i = 0; i < order.size(); i++)
				order[i] = i;
			std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return counts[a] > counts[b]; });
			order.resize(std::min<size_t>(order.size(), 16));
			std::vector<Model*> models;
			std::vector<float> scales, shares;
			for (size_t i : order)
				if (counts[i] > 0 && extTreeModels[i].model && extTreeModels[i].model->getStaticModel()) {
					models.push_back(extTreeModels[i].model);
					scales.push_back(extTreeModels[i].scale);
					shares.push_back((float)counts[i]);
				}
			FarTreePictures pictures = BakeFarTreePictures(models);
			if (pictures.layers == (int)models.size()) {
				for (int l = 0; l < pictures.layers; l++) {
					pictures.sizes[l].width *= scales[l];
					pictures.sizes[l].height *= scales[l];
					pictures.sizes[l].bottom *= scales[l];
				}
				terrainRenderer->setFarTreePictures(pictures, shares);
				printf("Extend map: far tree pictures of %d models drawn in %u ms\n", pictures.layers, (unsigned)(SDL_GetTicks() - t0));
			}
		}
	}
	const bool winterLooks = client->environmentActive && client->environmentSettings.seasons;
	auto lookOf = [&](size_t i) {
		SceneEntity& e = extTreeEntities[i];
		const ExtTreeLook& l = extTreeLooks[i];
		const bool bare = l.bare && winterLooks && TreeBareInWinter(client, l.id);
		e.model = bare ? l.bare : l.snowy && TreeSnowLaden(client, l.id) ? l.snowy : l.leafy;
		e.transform = bare ? l.bareTransform : l.leafyTransform;
		e.flags = l.flags | SceneEntity::SEFLAG_WIND; // (in the wind, Wind.h)
		if (!bare && l.leafKind && winterLooks)
			e.flags |= SceneEntity::SEFLAG_LEAVES;
	};
	const size_t n = std::min(extTreeEntities.size(), extTreeLooks.size());
	// With the forest (gfx/Forest.h): each tree a slot of it, kept as long as the forest, the GPU
	// culling and drawing them in every pass with the map's own trees. They were scene entities,
	// all of them gone through by every pass every frame: tens of thousands around the large
	// maps (Great Britain's), most of the frame's CPU time. Their looks (the seasons, the snow)
	// worked out again a share at a time, as the map's trees' (forestStill).
	if (forestOn && n > 0 && n < EXT_TREE_ID_LIMIT) {
		if (extForestGen != forestGen || extForestFor != extTreesFor || extForestModels != extTreesModels) {
			// (the old slots freed: a new list of trees in the same forest)
			freeExtendedTreeSlots();
			extForestGen = forestGen;
			extForestFor = extTreesFor;
			extForestModels = extTreesModels;
		}
		const bool assign = extForestSlots.size() != n;
		if (assign) {
			extForestSlots.resize(n);
			for (size_t i = 0; i < n; i++)
				extForestSlots[i] = forestAlloc(EXT_TREE_ID_BASE + (uint32_t)i);
			if (!extTreesCounted) {
				printf("Extend map: %zu trees in the forest\n", n);
				extTreesCounted = true;
			}
		}
		const size_t period = assign ? 1 : n / 1024 + 1;
		for (size_t i = assign ? 0 : (size_t)(forestFrame % period); i < n; i += period) {
			lookOf(i);
			const SceneEntity& e = extTreeEntities[i];
			if (!e.model || e.model != e.model->getStaticModel())
				continue;
			const Matrix& m = e.transform;
			const float s = std::sqrt(m._11 * m._11 + m._12 * m._12 + m._13 * m._13);
			ForestTree t;
			t.model = e.model;
			t.transform = e.transform;
			t.centre = e.model->getSphereCenter().transform(e.transform);
			t.radius = e.model->getSphereRadius() * s;
			t.flags = e.flags;
			t.color = 0;
			t.hidden = false;
			ForestTree& cur = forest.trees[extForestSlots[i]];
			if (cur.hidden || cur.model != t.model || cur.flags != t.flags || memcmp(&cur.transform, &t.transform, sizeof(Matrix)) != 0) {
				cur = t;
				forest.markChanged(extForestSlots[i]);
			}
		}
		return;
	}
	extForestSlots.clear();
	for (size_t i = 0; i < n; i++)
		lookOf(i);
	const Vector3 cam = client->camera.position;
	const Vector3 dir = client->camera.direction;
	const float far2 = client->camera.farDist * client->camera.farDist;
	for (SceneEntity& e : extTreeEntities) {
		const Vector3 p(e.transform._41, e.transform._42, e.transform._43);
		const Vector3 d = p - cam;
		const float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
		if (d2 > far2 || (d.x * dir.x + d.y * dir.y + d.z * dir.z) < -0.3f * std::sqrt(d2) - 20.0f)
			continue;
		scene->add(&e);
	}
}

void ClientInterface::render()
{
	if(this->terrainRenderer)
		this->terrainRenderer->render();
}

void ClientInterface::updateTerrain() {
	delete skyRenderer;
	skyRenderer = nullptr;
	if (UseEnhancedRenderers(gfx))
		skyRenderer = new DiligentSkyRenderer(gfx, client->terrain, &client->camera);
	this->terrainRenderer = makeTerrainRenderer();
	this->terrainSpriteContainer = new TerrainSpriteContainer;
	this->terrainSpriteRenderer = new TerrainSpriteRenderer(gfx, client->terrain, this->terrainSpriteContainer);
}

namespace {
	// A game text: "\n" a new line, "\c" (the advisor's lines) dropped, other escapes as the
	// character after the backslash
	std::string GameText(const std::string& text)
	{
		std::string out;
		out.reserve(text.size());
		for (size_t i = 0; i < text.size(); i++) {
			if (text[i] != '\\') {
				out.push_back(text[i]);
				continue;
			}
			if (i + 1 >= text.size())
				break;
			const char c = text[++i];
			if (c == 'n')
				out.push_back('\n');
			else if (c != 'c')
				out.push_back(c);
		}
		return out;
	}
}

namespace {
	// a player as the windows name it: an AI General by its blueprint ("Saint Jane Kingmaker" ->
	// "Saint Jane"), a human by its name
	std::string DiplomacyPlayerName(const CommonGameObject* p)
	{
		const std::string& general = p->blueprint->name;
		const bool isGeneral = general.size() > 10 && general.compare(general.size() - 10, 10, " Kingmaker") == 0;
		if (isGeneral)
			return GeneralNames::Display(general.substr(0, general.size() - 10));
		if (!p->name.empty())
			return p->name;
		return Tr("player.numbered", "Player {n}", { { "n", std::to_string(p->id) } });
	}
}

// An AI General's message (MAP_CHAT_MESSAGE's text): %d an amount, %r a resource (1 Food, 2
// Materials, 3 Gold: WKB.exe 0x6afbc0), each taking the next value; an unknown one, or one past
// the values, gives nothing (the original hung there)
std::string ClientInterface::chatDisplayText(const std::string& key, const std::vector<float>& values)
{
	if (!languageLoaded) {
		lang.load("Languages\\Language.txt");
		languageLoaded = true;
	}
	const std::string text = lang.getText(key);
	std::string out;
	size_t next = 0;
	for (size_t i = 0; i < text.size(); i++) {
		if (text[i] != '%' || i + 1 >= text.size()) {
			out.push_back(text[i]);
			continue;
		}
		const char c = text[++i];
		const bool have = next < values.size();
		const float v = have ? values[next] : 0.0f;
		next++;
		if (!have)
			continue;
		if (c == 'd')
			out += std::to_string((int)v);
		else if (c == 'r') {
			static const char* const keys[] = { "RESOURCE_FOOD", "RESOURCE_WOOD", "RESOURCE_GOLD" };
			const int r = (int)v;
			if (r >= 1 && r <= 3)
				out += lang.getText(keys[r - 1]);
		}
	}
	return out;
}

void ClientInterface::updateGameWindows(FrontEnd* frontEnd)
{
	// the AI Generals' messages, one at a time, in the game set's "AI General Chat Window"
	// (WKB.exe 0x531134: the sender's name as the title, then the text)
	const int chatWindow = client->gameSet->gameTextWindows.names.getIndex("AI General Chat Window");
	if (chatWindow < 0)
		client->chatDisplays.clear();
	else if (!client->chatDisplays.empty()) {
		auto st = client->gtwStates.find(chatWindow);
		if (st == client->gtwStates.end() || st->second < 0) {
			client->gtwOrder[chatWindow] = ++client->gtwSerial;
			client->gtwStates[chatWindow] = 0;
		}
	}
	std::vector<std::pair<uint32_t, FrontEnd::GameWindow>> shown;
	for (const auto& [index, page] : client->gtwStates) {
		if (page < 0 || index < 0 || index >= (int)client->gameSet->gameTextWindows.size())
			continue;
		const GameTextWindow& gtw = client->gameSet->gameTextWindows[index];
		if (page >= (int)gtw.pages.size())
			continue;
		FrontEnd::GameWindow w;
		w.id = index;
		w.text = GameText(lang.getText(gtw.pages[page].textBody));
		w.page = page;
		w.pages = (int)gtw.pages.size();
		w.x = gtw.x;
		w.y = gtw.y;
		w.width = gtw.width;
		w.atBottom = gtw.atBottom;
		w.modal = gtw.modal;
		if (index == chatWindow && !client->chatDisplays.empty()) {
			const Client::ChatDisplay& chat = client->chatDisplays.front();
			w.text = GameText(chatDisplayText(chat.key, chat.values));
			if (CommonGameObject* from = client->findObject(chat.from)) {
				w.title = DiplomacyPlayerName(from);
				w.titleColour = from->color;
				w.general = from->blueprint->name;
			}
		}
		const bool lastPage = page + 1 >= (int)gtw.pages.size();
		for (const GameTextWindow::Button& b : gtw.buttons) {
			FrontEnd::GameWindow::Button button;
			button.text = GameText(lang.getText(b.text));
			button.x = b.x;
			button.y = b.y;
			button.width = b.width;
			button.height = b.height;
			// greyed where it would do nothing: Back on the first page, Next on the last, and
			// with FORCE_READ_ALL_PAGES closing before the last page has been reached
			switch (b.onClickWindowAction) {
			case Tags::GTW_BUTTON_WINDOW_ACTION_MOVE_PREVIOUS_PAGE:
			case Tags::GTW_BUTTON_WINDOW_ACTION_MOVE_FIRST_PAGE:
				button.enabled = page > 0 || !b.onClickSequence.actionList.empty();
				break;
			case Tags::GTW_BUTTON_WINDOW_ACTION_MOVE_NEXT_PAGE:
				button.enabled = !lastPage || !b.onClickSequence.actionList.empty();
				break;
			case Tags::GTW_BUTTON_WINDOW_ACTION_CLOSE_WINDOW:
				// as WKB.exe's: a window of several pages closes once its last page has been shown
				button.enabled = gtw.pages.size() <= 1 || client->gtwReadAll.count(index) || !b.onClickSequence.actionList.empty();
				button.close = true;
				break;
			}
			w.buttons.push_back(std::move(button));
		}
		const auto order = client->gtwOrder.find(index);
		shown.emplace_back(order != client->gtwOrder.end() ? order->second : 0, std::move(w));
	}
	std::stable_sort(shown.begin(), shown.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
	std::vector<FrontEnd::GameWindow> windows;
	for (auto& [order, w] : shown)
		windows.push_back(std::move(w));
	frontEnd->setGameWindows(std::move(windows));

	FrontEnd::Objectives objectives;
	if (client->missionObjectives >= 0 && client->missionObjectives < (int)client->gameSet->missionObjectives.size()) {
		const MissionObjectives& mo = client->gameSet->missionObjectives[client->missionObjectives];
		objectives.title = GameText(lang.getText(mo.missionName.empty() ? client->gameSet->missionObjectives.getString(client->missionObjectives) : mo.missionName));
		for (const auto& [key, state] : client->objectiveEntries)
			if (state != MissionObjectives::HIDDEN)
				objectives.entries.push_back({ GameText(lang.getText(key)), state == MissionObjectives::INACTIVE });
		objectives.changed = client->objectivesChanged;
		objectives.map = client->objectivesMapGraphic;
	}
	frontEnd->setObjectives(std::move(objectives));
	if (toggleObjectivesRequested) {
		toggleObjectivesRequested = false;
		frontEnd->toggleObjectives();
	}
	frontEnd->setDiplomacy(diplomacyView());
	if (toggleDiplomacyRequested >= 0) {
		frontEnd->toggleDiplomacyWindow(toggleDiplomacyRequested);
		toggleDiplomacyRequested = -1;
	}
}

// What the top bar's Diplomacy, Global Diplomacy and Tributes windows show (FrontEnd::Diplomacy)
FrontEnd::Diplomacy ClientInterface::diplomacyView()
{
	FrontEnd::Diplomacy d;
	const GameSet* gs = client->gameSet.get();
	CommonGameObject* me = client->clientPlayer.get();
	CommonGameObject* level = client->getLevel();
	if (!gs || !me || !level)
		return d;
	for (size_t i = 0; i < gs->diplomaticStatuses.names.size(); i++)
		d.statuses.push_back(gs->diplomaticStatuses.names.getString((int)i));
	// the players still playing, this client's first (not the map's neutral and Baresark players)
	std::vector<CommonGameObject*> players{ me };
	for (const auto& [type, children] : level->children)
		for (CommonGameObject* p : children) {
			if (p == me || p->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER || p->blueprint->name == "Neutral Player"
				|| p->blueprint->name == "Baresark Player" || (p->flags & ClientGameObject::fTerminated) || client->finishedPlayers.count(p->id))
				continue;
			players.push_back(p);
		}
	std::sort(players.begin() + 1, players.end(), [](auto* a, auto* b) { return a->id < b->id; });
	auto offer = [&](CommonGameObject* from, CommonGameObject* to) {
		auto it = client->diplomaticOffers.find({ from->id, to->id });
		return it != client->diplomaticOffers.end() ? it->second : -1;
	};
	for (CommonGameObject* p : players) {
		FrontEnd::Diplomacy::Player row;
		row.id = p->id;
		row.name = DiplomacyPlayerName(p);
		row.general = p->blueprint->name;
		row.colour = p->color;
		if (p != me) {
			row.status = client->getDiplomaticStatus(me, p);
			row.myOffer = offer(me, p);
			row.theirOffer = offer(p, me);
		}
		d.players.push_back(std::move(row));
	}
	const size_t n = players.size();
	d.relations.assign(n * n, -1);
	for (size_t i = 0; i < n; i++)
		for (size_t j = 0; j < n; j++)
			if (i != j)
				d.relations[i * n + j] = client->getDiplomaticStatus(players[i], players[j]);
	for (int item : gs->tributeItems)
		d.tributes.push_back({ item, gs->items.names.getString(item), me->getItem(item) });
	auto itemOf = [&](CommonGameObject* obj, const char* name) {
		const int item = gs->items.names.getIndex(name);
		return item >= 0 ? obj->getItem(item) : 0.0f;
	};
	const bool diplomacyOn = itemOf(me, "Diplomacy Enabled") != 0.0f;
	d.canChange = itemOf(level, "Disallow Diplomacy") == 0.0f;
	// the Diplomacy button: with the lobby's Allow Diplomacy (or as a script sets it); Global
	// Diplomacy: a Tavern's script; Tributes: a Trading Post's, between players who may change
	// their relations or team mates (WKB.exe's client 0xb5)
	static const char* const tooltipOn[3] = { "INGAME_DIPLOMACY", "INGAME_DIPLOMATIC_REPORT", "INGAME_TRIBUTES" };
	static const char* const tooltipOff[3] = { "INGAME_DIPLOMACY_UNAVAILABLE_SINGLE", "INGAME_DIPLOMATIC_REPORT_UNAVAILABLE_SINGLE", "INGAME_TRIBUTES_UNAVAILABLE_SINGLE" };
	for (int i = 0; i < 3; i++) {
		const Client::DiplomacyButton& b = client->diplomacyButtons[i];
		bool on = b.set ? b.enabled : (i == 0 && diplomacyOn);
		if (i == 2)
			on = on && (diplomacyOn || itemOf(level, "Teams Selected") != 0.0f);
		d.enabled[i] = on && n > 1;
		d.news[i] = b.news && d.enabled[i];
		d.tooltips[i] = GameText(lang.getText(!b.tooltip.empty() ? b.tooltip : (d.enabled[i] ? tooltipOn[i] : tooltipOff[i])));
	}
	// the notices, 10 seconds each
	const uint32_t now = (uint32_t)SDL_GetTicks();
	auto& notices = client->notices;
	notices.erase(std::remove_if(notices.begin(), notices.end(), [now](const Client::Notice& x) { return now - x.time > 10000; }), notices.end());
	for (const Client::Notice& x : notices) {
		CommonGameObject* p = client->findObject(x.player);
		d.notices.push_back({ GameText(lang.getText(x.key)), p ? p->color : 0, (now - x.time) / 1000.0f });
	}
	return d;
}

// The diplomacy windows' requests (FrontEndUI.lua): "<player id>,<status>" and
// "<player id>,<item>,<amount>"; "diplomacy_seen" "<window>" (0-2)
void ClientInterface::diplomacyRequest(const std::string& action, const std::string& arg)
{
	if (action == "diplomacy_seen") {
		const int window = atoi(arg.c_str());
		if (window >= 0 && window < 3)
			client->diplomacyButtons[window].news = false;
		return;
	}
	const uint32_t player = (uint32_t)strtoul(arg.c_str(), nullptr, 10);
	const size_t comma = arg.find(',');
	if (!player || comma == std::string::npos)
		return;
	if (action == "diplomacy_status")
		client->sendDiplomaticStatus(player, atoi(arg.c_str() + comma + 1));
	else if (action == "diplomacy_offer")
		client->sendDiplomaticOffer(player, atoi(arg.c_str() + comma + 1));
	else if (action == "tribute") {
		const size_t comma2 = arg.find(',', comma + 1);
		if (comma2 != std::string::npos)
			client->sendTribute(player, atoi(arg.c_str() + comma + 1), (float)atof(arg.c_str() + comma2 + 1));
	}
}

void ClientInterface::gameWindowButton(int gtwIndex, int buttonIndex)
{
	auto it = client->gtwStates.find(gtwIndex);
	if (it == client->gtwStates.end() || it->second < 0 || gtwIndex >= (int)client->gameSet->gameTextWindows.size())
		return;
	const GameTextWindow& gtw = client->gameSet->gameTextWindows[gtwIndex];
	if (buttonIndex < 0 || buttonIndex >= (int)gtw.buttons.size())
		return;
	const GameTextWindow::Button& button = gtw.buttons[buttonIndex];
	const int page = it->second, pages = (int)gtw.pages.size();
	switch (button.onClickWindowAction) {
	case Tags::GTW_BUTTON_WINDOW_ACTION_CLOSE_WINDOW:
		if (pages > 1 && !client->gtwReadAll.count(gtwIndex) && button.onClickSequence.actionList.empty())
			return;
		client->setGameTextWindowPage(gtwIndex, -1);
		// the AI General's message read: the next one, if any, shows
		if (gtwIndex == client->gameSet->gameTextWindows.names.getIndex("AI General Chat Window") && !client->chatDisplays.empty())
			client->chatDisplays.pop_front();
		break;
	case Tags::GTW_BUTTON_WINDOW_ACTION_MOVE_FIRST_PAGE:
		if (page != 0)
			client->setGameTextWindowPage(gtwIndex, 0);
		break;
	case Tags::GTW_BUTTON_WINDOW_ACTION_MOVE_NEXT_PAGE:
		if (page + 1 < pages)
			client->setGameTextWindowPage(gtwIndex, page + 1);
		break;
	case Tags::GTW_BUTTON_WINDOW_ACTION_MOVE_PREVIOUS_PAGE:
		if (page > 0)
			client->setGameTextWindowPage(gtwIndex, page - 1);
		break;
	}
	if (!button.onClickSequence.actionList.empty())
		client->sendGameTextWindowButtonClicked(gtwIndex, buttonIndex);
}

// A selection key: the objects of this player's finder "Hot Key - '<key>'", nearest to the camera
// first; pressed again while its last pick is still the selection, the next one (WKB.exe's
// Hot Keys.cpp: "Repeated keypresses will cycle through all buildings, then loop back to the
// closest one. Pressing any keys inbetween will reset the cycle back to the beginning.")
void ClientInterface::hotKeySelect(const char* finderName)
{
	const int idx = client->gameSet->objectFinderDefinitions.names.getIndex(finderName);
	if (idx < 0)
		return;
	CliScriptContext ctx(client, client->clientPlayer.get());
	ObjectFinder* finder = client->gameSet->objectFinderDefinitions[idx];
	if (!finder)
		return;
	std::vector<ClientGameObject*> found;
	for (CommonGameObject* obj : finder->eval(&ctx))
		if (obj && !(obj->flags & ClientGameObject::fTerminated))
			found.push_back((ClientGameObject*)obj);
	if (found.empty())
		return;
	const Vector3 from = client->camera.position;
	std::sort(found.begin(), found.end(), [&](auto* a, auto* b) {
		const float da = (a->position - from).sqlen2xz(), db = (b->position - from).sqlen2xz();
		return da != db ? da < db : a->id < b->id;
	});
	static std::string lastFinder;
	static uint32_t lastPick = 0;
	static size_t lastIndex = 0;
	size_t index = 0;
	const bool again = lastFinder == finderName && selection.size() == 1 && *selection.begin() && (*selection.begin())->id == lastPick;
	if (again) {
		// on from the last pick (the order by distance changes as the camera follows)
		auto it = std::find_if(found.begin(), found.end(), [&](auto* o) { return o->id == lastPick; });
		index = it == found.end() ? 0 : ((it - found.begin()) + 1) % found.size();
	}
	ClientGameObject* pick = found[index];
	lastFinder = finderName;
	lastPick = pick->id;
	lastIndex = index;
	selection.clear();
	// (a place of interest is only shown, not selected)
	if (pick->blueprint->bpClass != Tags::GAMEOBJCLASS_CONTAINER)
		selection.insert(pick);
	hotKeyCameraTarget = pick->position;
	minimapPings.emplace_back(pick->position, (uint32_t)SDL_GetTicks());
}

void ClientInterface::lastWarning()
{
	if (client->warningPlaces.empty())
		return;
	const auto [x, z] = client->warningPlaces[client->warningCycle % client->warningPlaces.size()];
	client->warningCycle++;
	const Vector3 pos(x, client->terrain ? client->terrain->getHeight(x, z) : 0.0f, z);
	hotKeyCameraTarget = pos;
	minimapPings.emplace_back(pos, (uint32_t)SDL_GetTicks());
}

void ClientInterface::saveRequested(const std::string& name)
{
	const bool ok = saveGame && !name.empty() && saveGame(name);
	if (FrontEnd* frontEnd = FrontEnd::get()) {
		if (ok)
			frontEnd->setCurrentSave(name);
		frontEnd->saved(ok, name);
	}
}

// m:ss
static std::string PauseClock(uint32_t ms)
{
	const uint32_t s = (ms + 999) / 1000;
	char buf[32];
	snprintf(buf, sizeof(buf), "%u:%02u", s / 60, s % 60);
	return buf;
}

std::string ClientInterface::pauseLineText()
{
	const Client::PauseInfo& p = client->pauseInfo;
	if (!p.limited)
		return std::string();
	const uint32_t now = (uint32_t)SDL_GetTicks();
	if (client->timeManager.paused && p.owner) {
		const uint32_t since = now - p.at;
		const uint32_t left = p.leftMs(p.owner) > since ? p.leftMs(p.owner) - since : 0;
		const ClientGameObject* owner = client->findObject(p.owner);
		if (client->clientPlayer && client->clientPlayer->id == p.owner)
			return Tr("pause.yours", "Paused: {time} of your pause time left", { { "time", PauseClock(left) } });
		return Tr("pause.theirs", "Paused by {name}: {time} of their pause time left",
			{ { "name", owner ? DiplomacyPlayerName(owner) : Tr("pause.a-player", "a player") }, { "time", PauseClock(left) } });
	}
	if (!pauseNotice.empty() && now - pauseNoticeAt < 5000)
		return pauseNotice;
	return std::string();
}
