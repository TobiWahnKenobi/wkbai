// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

// The map editor: terrain heights (raise, lower, smooth, flatten), placing objects of any type
// for any player, and saving the result as a map (.bcm, the original's format: everything but the
// heights stays as in the map it came from) and a level (.lvl) in the user folder, where the
// skirmish menu finds it. F8 switches it on and off in single player.

#include "ClientInterface.h"
#include "MapEditorState.h"
#include "KeyBindings.h"
#include "../MovementController.h"
#include "../client.h"
#include "../Localization.h"
#include "../HostText.h"
#include "../Climate.h"
#include "EnvironmentView.h"
#include "../server.h"
#include "../terrain.h"
#include "../NNSearch.h"
#include "../file.h"
#include "../platform.h"
#include "../window.h"
#include "../tags.h"
#include "../help/Help.h"
#include "../gameset/gameset.h"
#include "../gfx/renderer.h"
#include "../gfx/TerrainRenderer.h"
#include "../gfx/DefaultTerrainRenderer.h"
#include "../gfx/DiligentEnhancedTerrainRenderer.h"
#include "../gfx/EnhancedTerrainData.h"
#include "../gfx/RenderSettings.h"
#include "../util/FrameStats.h"
#include "../settings.h"
#include "../MapFolder.h"
#include "../Tide.h"
#include "../MapWater.h"
#include <nlohmann/json.hpp>
#include "../imgui/imgui.h"
#include "../util/StriCompare.h"
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include <fstream>
#include <cctype>

static void EditorTides(ClientInterface& ci); // (the map's tides, below)
nlohmann::json EditorTidesJson();

bool UseEnhancedRenderers(IRenderer* gfx);
std::string portablePath(std::string p);

namespace {
	// The next button (or, with a mark, radio button or box) beside the last item where its label
	// fits the window, else on a line of its own: labels are longer in some languages
	void SameLineIfFits(const std::string& label, bool mark)
	{
		const ImGuiStyle& style = ImGui::GetStyle();
		const float width = ImGui::CalcTextSize(label.c_str()).x + (mark ? ImGui::GetFrameHeight() + style.ItemInnerSpacing.x : style.FramePadding.x * 2.0f);
		if (ImGui::GetItemRectMax().x + style.ItemSpacing.x + width <= ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x)
			ImGui::SameLine();
	}

	// Test runs: "benchmark": { ..., "editorSection": "sun", "climate" or "tides" } opens that part
	ImGuiTreeNodeFlags SectionFlags(const char* section)
	{
		static const std::string open = BenchmarkEnabled() ? g_settings.value("benchmark", nlohmann::json::object()).value("editorSection", std::string()) : std::string();
		return open == section ? ImGuiTreeNodeFlags_DefaultOpen : 0;
	}

	// grey text, wrapped at the window's edge
	void HintText(const std::string& text)
	{
		ImGui::PushTextWrapPos(0.0f);
		ImGui::TextDisabled("%s", text.c_str());
		ImGui::PopTextWrapPos();
	}

	// a region's kind, as the window names it
	std::string KindText(MapRegions::Kind kind)
	{
		switch (kind) {
		case MapRegions::Plains: return Tr("editor.kind.plains", "plains");
		case MapRegions::Meadows: return Tr("editor.kind.meadows", "meadows");
		case MapRegions::Forest: return Tr("editor.kind.forest", "forest");
		case MapRegions::Hills: return Tr("editor.kind.hills", "hills");
		case MapRegions::Mountains: return Tr("editor.kind.mountains", "mountains");
		case MapRegions::Marsh: return Tr("editor.kind.marsh", "marsh");
		case MapRegions::Desert: return Tr("editor.kind.desert", "desert");
		case MapRegions::Shore: return Tr("editor.kind.shore", "shore");
		case MapRegions::Water: return Tr("editor.kind.water", "water");
		case MapRegions::Sea: return Tr("editor.kind.sea", "sea");
		default: return MapRegions::kindName(kind);
		}
	}

	// a climate's name (ClimateName is the files' and the log's)
	std::string ClimateText(int cls)
	{
		switch (cls) {
		case CLIMATE_CLASSIC: return Tr("editor.climate.classic", "Classic");
		case CLIMATE_OCEANIC: return Tr("climate.temperate-oceanic", "Temperate oceanic");
		case CLIMATE_CONTINENTAL: return Tr("climate.continental", "Continental");
		case CLIMATE_MEDITERRANEAN: return Tr("climate.mediterranean", "Mediterranean");
		case CLIMATE_STEPPE: return Tr("climate.steppe", "Steppe");
		case CLIMATE_DESERT: return Tr("climate.hot-desert", "Hot desert");
		case CLIMATE_RIVER_OASIS: return Tr("editor.climate.river-oasis", "River oasis");
		case CLIMATE_MONSOON: return Tr("editor.climate.monsoon", "Monsoon");
		case CLIMATE_RAINFOREST: return Tr("climate.tropical-rainforest", "Tropical rainforest");
		case CLIMATE_SUBARCTIC: return Tr("climate.subarctic", "Subarctic");
		case CLIMATE_MARITIME_SUBARCTIC: return Tr("climate.maritime-subarctic", "Maritime subarctic");
		}
		return ClimateName(cls);
	}

	// what the map's tiles say of its climate (ClimateProfile::describe's, in the player's language)
	std::string MapClimateText(const ClimateProfile& p)
	{
		const ClimateInputs& in = p.inputs;
		const std::string climate = p.mountain ? Tr("editor.climate-mountain", "{climate}, mountain", { { "climate", ClimateText(p.cls) } }) : ClimateText(p.cls);
		const Loc::Args args = { { "climate", climate },
			{ "latitude", LocalNumber(std::fabs(in.latitude), 1) + " " + (in.latitude < 0.0f ? Tr("editor.south", "S") : Tr("editor.north", "N")) },
			{ "sea", LocalNumber(in.seaShare * 100.0f, 0) }, { "forest", LocalNumber(std::min(in.forest, 9.99f) * 100.0f, 0) },
			{ "desert", LocalNumber(in.desertShare * 100.0f, 0) }, { "snow", LocalNumber(in.snowShare * 100.0f, 0) },
			{ "relief", LocalNumber(in.reliefM, 0) } };
		return in.riverFromEdge
			? Tr("editor.map-says-river", "The map says: {climate} ({latitude}: {sea}% sea, {forest}% forest, {desert}% desert, {snow}% snow, relief {relief} m, a river from beyond)", args)
			: Tr("editor.map-says", "The map says: {climate} ({latitude}: {sea}% sea, {forest}% forest, {desert}% desert, {snow}% snow, relief {relief} m)", args);
	}

	// case-insensitive "contains" (the type filter)
	bool ContainsNoCase(const std::string& text, const std::string& part)
	{
		auto lower = [](std::string s) { for (char& c : s) c = (char)tolower((unsigned char)c); return s; };
		return lower(text).find(lower(part)) != std::string::npos;
	}
// the tiles' terrain types are looked up again (MovementController::isTileBlocked) after painting
static void ResetTileTerrainTypes(Server& server)
{
	if (!server.terrain || !server.tiles)
		return;
	const auto area = server.terrain->getNumPlayableTiles();
	for (int i = 0; i < area.first * area.second; i++)
		server.tiles[i].terrainType = -2;
	server.terrain->revision++; // (the path finding's cached blocked tiles)
}


	// The texture of a group and id in this terrain's database (client and server each have one)
	TerrainTexture* FindTexture(Terrain* trn, const std::string& group, int id)
	{
		auto g = trn->texDb.groups.find(group);
		if (g == trn->texDb.groups.end() || !g->second)
			return nullptr;
		auto t = g->second->textures.find(id);
		return t != g->second->textures.end() ? t->second.get() : nullptr;
	}
}


void ClientInterface::setLakes(const std::vector<Vector3>& lakes, const std::vector<uint8_t>& bits)
{
	Terrain* trn = client->terrain;
	trn->lakes = lakes;
	trn->lakeExtraBits = bits;
	trn->refillWater();
	withServer([&](Server& server) {
		if (server.terrain && server.terrain != trn && server.terrain->width == trn->width && server.terrain->height == trn->height) {
			server.terrain->lakes = lakes;
			server.terrain->lakeExtraBits = bits;
			server.terrain->refillWater();
		}
	});
	if (!terrainRenderer || !terrainRenderer->updateWater())
		rebuildTerrainRenderer(true);
}

void ClientInterface::rebuildTerrainRenderer(bool tiles)
{
	if (terrainRenderer && (tiles ? terrainRenderer->updateTiles() : terrainRenderer->updateHeights()))
		return;
	delete terrainRenderer;
	terrainRenderer = makeTerrainRenderer();
}

int ClientInterface::wantedExtendTiles() const
{
	return editorOn ? 0 : ExtendMapTiles(g_renderSettings.appliedExtendMap, g_renderSettings.appliedExtendMapDetail);
}

int ClientInterface::wantedFarRings() const
{
	return editorOn ? 0 : ExtendMapFarRings(g_renderSettings.appliedExtendMap);
}

// test runs: a hash of the map's own terrain (heights, tiles, water, lakes), which Extend map
// must never change (it is the simulation's, shared with a local server)
static uint64_t MapTerrainHash(const Terrain* t)
{
	uint64_t h = 1469598103934665603ull;
	auto add = [&](const void* data, size_t size) {
		for (size_t i = 0; i < size; i++)
			h = (h ^ ((const uint8_t*)data)[i]) * 1099511628211ull;
	};
	add(t->vertices.data(), t->vertices.size());
	add(t->heightFraction.data(), t->heightFraction.size());
	for (int i = 0; i < t->width * t->height; i++) {
		const Terrain::Tile& tile = t->tiles[i];
		const uintptr_t tex = (uintptr_t)tile.texture;
		const uint32_t bits = tile.rot | (tile.xflip << 2) | (tile.zflip << 3) | (tile.fullOfWater << 4);
		add(&tex, sizeof(tex));
		add(&bits, sizeof(bits));
		add(&tile.waterLevel, sizeof(tile.waterLevel));
	}
	add(t->lakes.data(), t->lakes.size() * sizeof(Vector3));
	return h;
}

TerrainRenderer* ClientInterface::makeTerrainRenderer()
{
	// (the last renderer's Extend map trees gone with it, out of the forest too; a new list may
	// come at the old one's address)
	dropExtendedTrees();
	if (UseEnhancedRenderers(gfx)) {
		const bool check = BenchmarkEnabled() && client->terrain;
		const uint64_t before = check ? MapTerrainHash(client->terrain) : 0;
		TerrainRenderer* r = new DiligentEnhancedTerrainRenderer(gfx, client->terrain, &client->camera, wantedExtendTiles(), wantedFarRings(), g_renderSettings.appliedExtendMapDetail, g_renderSettings.appliedExtendMapShadows);
		if (check)
			printf("EXTENDMAP map terrain hash %016llx before, %016llx after the renderer (%d tiles added)\n",
				(unsigned long long)before, (unsigned long long)MapTerrainHash(client->terrain), r->extendedTiles());
		return r;
	}
	return new DefaultTerrainRenderer(gfx, client->terrain, &client->camera);
}

bool ClientInterface::editorInput(const Vector3& cursor)
{
	if (!editor)
		editor = std::make_shared<EditorState>();
	EditorState& ed = *editor;
	Terrain* trn = client->terrain;
	if (!trn || !withServer)
		return false;
	const bool overUi = ImGui::GetIO().WantCaptureMouse;
	const uint32_t now = SDL_GetTicks();
	if (KeyPressed(KeyAction::EditorUndo) && !ImGui::GetIO().WantTextInput)
		editorUndo();
	else if (KeyPressed(KeyAction::EditorRedo) && !ImGui::GetIO().WantTextInput)
		editorRedo();

	if (ed.mode == EditorState::OBJECTS && ed.objectTool == EditorState::SELECT) {
		const bool keys = !ImGui::GetIO().WantTextInput;
		if (!ed.grabbing && keys && KeyPressed(KeyAction::EditorGrab))
			editorGrab();
		if (!ed.grabbing && keys && KeyPressed(KeyAction::EditorTurn))
			editorTurn(15.0f);
		if (!ed.grabbing && keys && KeyPressed(KeyAction::EditorTurnBack))
			editorTurn(-15.0f);
		if (!ed.grabbing)
			return false; // the game's clicks select
		// the selection follows the cursor, each object keeping its offset from where the grab began
		const Vector3 shift = cursor - ed.grabFrom;
		if (now - ed.lastGrabMove > 30) {
			ed.lastGrabMove = now;
			const std::vector<EditorState::Moved> start = ed.grabStart;
			withServer([&](Server& server) {
				for (const auto& m : start)
					if (ServerGameObject* obj = server.findObject(m.id))
						obj->setPosition(Vector3(m.position.x + shift.x, 0, m.position.z + shift.z));
			});
		}
		if (g_mousePressed[SDL_BUTTON_LEFT]) {
			ed.grabbing = false;
			EditorState::Undo u;
			u.moved = ed.grabStart;
			ed.pushUndo(std::move(u));
			ed.status = TrN("editor.moved", "Moved {n} object", "Moved {n} objects", ed.grabStart.size());
		}
		else if (g_mousePressed[SDL_BUTTON_RIGHT]) {
			ed.grabbing = false;
			const std::vector<EditorState::Moved> start = ed.grabStart;
			withServer([&](Server& server) {
				for (const auto& m : start)
					if (ServerGameObject* obj = server.findObject(m.id))
						obj->setPosition(m.position);
			});
			ed.status = Tr("editor.move-cancelled", "Move cancelled");
		}
		return true;
	}

	if (ed.mode == EditorState::OBJECTS) {
		if (overUi || !g_mousePressed[SDL_BUTTON_LEFT] || ed.placeType < 0)
			return false;
		const GameObjBlueprint* type = &client->gameSet->objBlueprints[ed.placeClass][ed.placeType];
		const uint32_t playerId = ed.placePlayer;
		const Vector3 at = cursor;
		const float yaw = ed.placeYaw;
		uint32_t placed = 0;
		withServer([&](Server& server) {
			ServerGameObject* player = server.findObject(playerId);
			if (!player)
				return;
			Vector3 pos = at;
			pos.y = server.terrain->getHeight(pos.x, pos.z);
			if (ServerGameObject* obj = server.spawnObject(type, player, pos, Vector3(0, yaw, 0)))
				placed = obj->id;
		});
		if (placed) {
			EditorState::Undo u;
			u.placed.push_back(placed);
			ed.pushUndo(std::move(u));
		}
		ed.status = Tr("editor.placed", "Placed {type}", { { "type", type->name } });
		return true;
	}

	// the timeline's regions: their cells painted into the region chosen, or the region under the
	// cursor picked
	if (ed.mode == EditorState::REGIONS && chronicle.regions.ready()) {
		MapRegions& mr = chronicle.regions;
		const float cellSize = 5.0f * MapRegions::CELL;
		if (ed.regionTool == 1) {
			if (overUi || !g_mousePressed[SDL_BUTTON_LEFT])
				return false;
			const int r = mr.cellRegion((int)std::floor(cursor.x / cellSize), (int)std::floor(cursor.z / cellSize));
			if (r >= 0) {
				ed.regionId = r;
				ed.status = Tr("editor.region-picked", "Region: {name}", { { "name", mr.regions[r].name } });
			}
			return true;
		}
		const bool down = g_mouseDown[SDL_BUTTON_LEFT] && (ed.regionStroke || !overUi);
		if (down && ed.regionId >= 0 && ed.regionId < (int)mr.regions.size()) {
			if (!ed.regionStroke) {
				ed.regionStroke = true;
				EditorState::Undo u;
				u.hasRegions = true;
				u.regions = std::make_shared<MapRegions>(mr);
				ed.pushUndo(std::move(u));
			}
			const int reach = (int)std::ceil(ed.radius / cellSize);
			const int cx = (int)std::floor(cursor.x / cellSize), cz = (int)std::floor(cursor.z / cellSize);
			for (int z = cz - reach; z <= cz + reach; z++)
				for (int x = cx - reach; x <= cx + reach; x++)
					if (std::hypot((x + 0.5f) * cellSize - cursor.x, (z + 0.5f) * cellSize - cursor.z) <= std::max(ed.radius, cellSize * 0.5f))
						mr.setCell(x, z, ed.regionId);
			return true;
		}
		if (ed.regionStroke) {
			ed.regionStroke = false;
			ed.status = Tr("editor.painted-into", "Painted into {name} (save the regions to keep it)", { { "name", mr.regions[ed.regionId].name } });
		}
		return false;
	}

	// the water design (on the client's terrain: it only changes how the water is drawn)
	if (ed.mode == EditorState::WATER && ed.waterTool >= EditorState::PAINT_SURFACE) {
		auto design = [&]() -> WaterDesign& {
			if (!trn->waterDesign)
				trn->waterDesign = std::make_shared<WaterDesign>(WaterDesign::blank(trn->width, trn->height));
			return *trn->waterDesign;
		};
		auto snapshot = [&]() {
			EditorState::Undo u;
			u.hasDesign = true;
			if (trn->waterDesign)
				u.design = std::make_shared<WaterDesign>(*trn->waterDesign);
			ed.pushUndo(std::move(u));
		};
		const Vector3 at(cursor.x, 0, cursor.z);
		if (ed.waterTool == EditorState::PAINT_SURFACE) {
			// the brush: the tiles within the radius, while the button is held; the water drawn
			// again when it is let go
			const bool down = g_mouseDown[SDL_BUTTON_LEFT] && (ed.designStroke || !overUi);
			if (down) {
				if (!ed.designStroke) {
					ed.designStroke = true;
					snapshot();
				}
				WaterDesign& d = design();
				const char kinds[3] = { WaterDesign::AUTO, WaterDesign::RIVER, WaterDesign::LAKE };
				const char c = ed.surfaceKind < 3 ? kinds[ed.surfaceKind] : (char)('A' + std::clamp(ed.surfaceRegion, 0, (int)d.seas.size() - 1));
				const int r = (int)std::ceil(ed.radius / 5.0f);
				const int cx = (int)std::floor(cursor.x / 5.0f) + trn->edge, cz = (int)std::floor(cursor.z / 5.0f) + trn->edge;
				for (int z = cz - r; z <= cz + r; z++)
					for (int x = cx - r; x <= cx + r; x++) {
						const float wx = (x - trn->edge + 0.5f) * 5.0f, wz = (z - trn->edge + 0.5f) * 5.0f;
						if (x >= 0 && z >= 0 && x < d.width && z < d.height && std::hypot(wx - cursor.x, wz - cursor.z) <= ed.radius)
							d.surface[(size_t)z * d.width + x] = c;
					}
				return true;
			}
			if (ed.designStroke) {
				ed.designStroke = false;
				applyWaterDesign();
				ed.status = Tr("editor.painted", "Painted");
			}
			return false;
		}
		if (overUi)
			return false;
		if (ed.waterTool == EditorState::DRAW_WATERWAY) {
			// a left click adds a point to the waterway (a new one first), a right click takes its
			// last point away
			if (g_mousePressed[SDL_BUTTON_LEFT]) {
				snapshot();
				WaterDesign& d = design();
				if (ed.waterway < 0 || ed.waterway >= (int)d.waterways.size()) {
					d.waterways.emplace_back();
					ed.waterway = (int)d.waterways.size() - 1;
				}
				d.waterways[ed.waterway].points.push_back(at);
				if (d.waterways[ed.waterway].points.size() >= 2)
					applyWaterDesign();
				ed.status = TrN("editor.waterway-points", "Waterway {number}: {n} point", "Waterway {number}: {n} points", d.waterways[ed.waterway].points.size(), { { "number", std::to_string(ed.waterway + 1) } });
				return true;
			}
			if (g_mousePressed[SDL_BUTTON_RIGHT] && trn->waterDesign && ed.waterway >= 0 && ed.waterway < (int)trn->waterDesign->waterways.size()) {
				snapshot();
				auto& pts = trn->waterDesign->waterways[ed.waterway].points;
				if (!pts.empty())
					pts.pop_back();
				applyWaterDesign();
				ed.status = Tr("editor.point-removed", "Point removed");
				return true;
			}
			return false;
		}
		// waterfalls: two left clicks, the lip's ends; a right click removes the one nearest
		if (g_mousePressed[SDL_BUTTON_LEFT]) {
			if (!ed.fallStarted) {
				ed.fallStarted = true;
				ed.fallFrom = at;
				ed.status = Tr("editor.click-where-the-lip-ends", "Click where the lip ends");
				return true;
			}
			ed.fallStarted = false;
			snapshot();
			design().waterfalls.push_back({ ed.fallFrom, at });
			applyWaterDesign();
			ed.status = Tr("editor.waterfall-placed", "Waterfall placed");
			return true;
		}
		if (g_mousePressed[SDL_BUTTON_RIGHT] && trn->waterDesign) {
			ed.fallStarted = false;
			auto& falls = trn->waterDesign->waterfalls;
			int best = -1;
			float bestD = 20.0f;
			for (int i = 0; i < (int)falls.size(); i++) {
				const float d = ((falls[i].from + falls[i].to) * 0.5f - at).len2xz();
				if (std::sqrt(d) < bestD) {
					bestD = std::sqrt(d);
					best = i;
				}
			}
			if (best >= 0) {
				snapshot();
				falls.erase(falls.begin() + best);
				applyWaterDesign();
				ed.status = Tr("editor.waterfall-removed", "Waterfall removed");
			}
			return true;
		}
		return false;
	}

	// water: a click adds or removes a lake; the client's and the server's water filled again
	if (ed.mode == EditorState::WATER) {
		if (overUi || !g_mousePressed[SDL_BUTTON_LEFT])
			return false;
		std::vector<Vector3> lakes = trn->lakes;
		std::vector<uint8_t> bits = trn->lakeExtraBits;
		bits.resize(lakes.size(), 0);
		const int tx = (int)(cursor.x / 5.0f) + trn->edge, tz = (int)(cursor.z / 5.0f) + trn->edge;
		if (!trn->getTile(tx, tz))
			return false;
		if (ed.waterTool == EditorState::ADD_LAKE) {
			// the BCM holds 63; the others are kept in the map's .wkbmap (wkbai only)
			if (lakes.size() >= 1024) {
				ed.status = Tr("editor.a-map-has-at-most-1024-lakes", "A map has at most 1024 lakes");
				return true;
			}
			// the lake's point in the whole map's coordinates (with the edge), as the BCM keeps it
			lakes.emplace_back(cursor.x + trn->edge * 5.0f, trn->getHeight(cursor.x, cursor.z) + ed.waterDepth, cursor.z + trn->edge * 5.0f);
			bits.push_back(0);
			ed.status = Tr("editor.lake-added", "Lake added");
		}
		else {
			// a tile's water level is that of the highest lake reaching it: the nearest lake at
			// that level goes (where another lake's water stays, a second click removes that one)
			const TerrainTile* tile = trn->getTile(tx, tz);
			if (!tile->fullOfWater) {
				ed.status = Tr("editor.no-water-here", "No water here");
				return true;
			}
			const Vector3 at(cursor.x + trn->edge * 5.0f, 0, cursor.z + trn->edge * 5.0f);
			int best = -1;
			for (size_t i = 0; i < lakes.size(); i++)
				if (std::abs(lakes[i].y - tile->waterLevel) < 0.01f
					&& (best < 0 || (lakes[i] - at).len2xz() < (lakes[best] - at).len2xz()))
					best = (int)i;
			if (best < 0) {
				ed.status = Tr("editor.no-lake-found-for-this-water", "No lake found for this water");
				return true;
			}
			lakes.erase(lakes.begin() + best);
			bits.erase(bits.begin() + best);
			ed.status = Tr("editor.lake-removed", "Lake removed");
		}
		EditorState::Undo u;
		u.hasLakes = true;
		u.lakes = trn->lakes;
		u.lakeBits = trn->lakeExtraBits;
		ed.pushUndo(std::move(u));
		setLakes(lakes, bits);
		return true;
	}

	// texture brush: the tiles within the radius get the texture, on the client and the server
	if (ed.mode == EditorState::TEXTURES) {
		const bool down = g_mouseDown[SDL_BUTTON_LEFT] && (ed.stroke || !overUi);
		TerrainTexture* tex = FindTexture(trn, ed.paintGroup, ed.paintId);
		if (down && tex) {
			if (!ed.stroke) {
				ed.stroke = true;
				EditorState::Undo u;
				u.tiles.reserve((size_t)trn->width * trn->height);
				for (int i = 0; i < trn->width * trn->height; i++)
					u.tiles.push_back({ trn->tiles[i].texture, (uint8_t)trn->tiles[i].rot, (uint8_t)trn->tiles[i].xflip, (uint8_t)trn->tiles[i].zflip });
				ed.pushUndo(std::move(u));
			}
			const float r = std::max(0.5f, ed.radius / 5.0f); // in tiles
			const float cx = cursor.x / 5.0f + trn->edge, cz = cursor.z / 5.0f + trn->edge;
			struct Paint { int x, z, rot; };
			std::vector<Paint> painted;
			for (int z = (int)std::floor(cz - r); z <= (int)std::ceil(cz + r); z++)
				for (int x = (int)std::floor(cx - r); x <= (int)std::ceil(cx + r); x++) {
					const float dx = x + 0.5f - cx, dz = z + 0.5f - cz;
					TerrainTile* tile = trn->getTileMutable(x, z);
					if (!tile || dx * dx + dz * dz > r * r)
						continue;
					// a random turn per tile, the same while the stroke passes over it again
					const int rot = ed.paintRandomTurn ? (int)((x * 73856093u ^ z * 19349663u) >> 7) & 3 : ed.paintTurn;
					if (tile->texture == tex && tile->rot == (unsigned)rot && tile->xflip == (unsigned)ed.paintFlipX && tile->zflip == (unsigned)ed.paintFlipZ)
						continue;
					tile->texture = tex;
					tile->rot = rot;
					tile->xflip = ed.paintFlipX;
					tile->zflip = ed.paintFlipZ;
					painted.push_back({ x, z, rot });
				}
			if (!painted.empty()) {
				const std::string group = ed.paintGroup;
				const int id = ed.paintId;
				const bool fx = ed.paintFlipX, fz = ed.paintFlipZ;
				withServer([&](Server& server) {
					if (!server.terrain)
						return;
					TerrainTexture* stex = FindTexture(server.terrain, group, id);
					for (const Paint& p : painted)
						if (TerrainTile* tile = server.terrain->getTileMutable(p.x, p.z); tile && stex) {
							tile->texture = stex;
							tile->rot = p.rot;
							tile->xflip = fx;
							tile->zflip = fz;
						}
					ResetTileTerrainTypes(server);
				});
				ed.terrainChanged = true;
			}
			if (ed.terrainChanged && now - ed.lastRebuild > 200) {
				rebuildTerrainRenderer(true);
				ed.lastRebuild = now;
				ed.terrainChanged = false;
			}
			return true;
		}
		if (ed.stroke && !down) {
			ed.stroke = false;
			if (ed.terrainChanged)
				rebuildTerrainRenderer(true);
			ed.terrainChanged = false;
			return true;
		}
		return false;
	}
	// zone brush: the playable tiles within the radius join the zone (or leave it), on the server
	if (ed.mode == EditorState::ZONES) {
		const bool down = g_mouseDown[SDL_BUTTON_LEFT] && (ed.stroke || !overUi);
		ed.stroke = down;
		if (!down || !ed.zoneId)
			return down;
		const float r = std::max(0.5f, ed.radius / 5.0f);
		const float cx = cursor.x / 5.0f, cz = cursor.z / 5.0f;
		const uint32_t zoneId = ed.zoneId;
		const bool add = ed.zoneTool == EditorState::ADD_TILES;
		withServer([&](Server& server) {
			ServerGameObject* zone = server.findObject(zoneId);
			if (!zone || !server.terrain)
				return;
			const auto area = server.terrain->getNumPlayableTiles();
			for (int z = (int)std::floor(cz - r); z <= (int)std::ceil(cz + r); z++)
				for (int x = (int)std::floor(cx - r); x <= (int)std::ceil(cx + r); x++) {
					const float dx = x + 0.5f - cx, dz = z + 0.5f - cz;
					if (x < 0 || z < 0 || x >= area.first || z >= area.second || dx * dx + dz * dz > r * r)
						continue;
					if (add)
						zone->addZoneTile(x, z);
					else
						zone->removeZoneTile(x, z);
				}
		});
		return true;
	}

	if (ed.mode != EditorState::TERRAIN) // the Players mode has no clicks on the map
		return false;

	// terrain brush: while the left button is held
	const bool down = g_mouseDown[SDL_BUTTON_LEFT] && (ed.stroke || !overUi);
	if (down && !ed.stroke) {
		ed.stroke = true;
		ed.lastApply = now;
		ed.flattenTo = trn->getHeight(cursor.x, cursor.z) / trn->scale;
		ed.strokeMin = ed.strokeMax = cursor;
		ed.pending.assign(trn->vertices.size(), 0.0f);
		EditorState::Undo u;
		u.heights.assign(trn->vertices.begin(), trn->vertices.end());
		u.fractions = trn->heightFraction;
		ed.pushUndo(std::move(u));
	}
	if (ed.stroke && down) {
		const float dt = std::min(0.1f, (now - ed.lastApply) / 1000.0f);
		ed.lastApply = now;
		const float r = ed.radius / 5.0f; // in vertices
		const float cx = cursor.x / 5.0f + trn->edge, cz = cursor.z / 5.0f + trn->edge;
		const int x0 = std::max(1, (int)std::floor(cx - r)), x1 = std::min(trn->width - 1, (int)std::ceil(cx + r));
		const int z0 = std::max(1, (int)std::floor(cz - r)), z1 = std::min(trn->height - 1, (int)std::ceil(cz + r));
		ed.strokeMin = Vector3(std::min(ed.strokeMin.x, cursor.x - ed.radius), 0, std::min(ed.strokeMin.z, cursor.z - ed.radius));
		ed.strokeMax = Vector3(std::max(ed.strokeMax.x, cursor.x + ed.radius), 0, std::max(ed.strokeMax.z, cursor.z + ed.radius));
		std::vector<std::pair<int, uint8_t>> changes;
		std::vector<std::pair<int, float>> fineChanges; // fine heights: vertex, height in steps
		const int stride = trn->width + 1;
		for (int z = z0; z <= z1; z++)
			for (int x = x0; x <= x1; x++) {
				const float d = std::sqrt((x - cx) * (x - cx) + (z - cz) * (z - cz));
				if (d >= r)
					continue;
				float falloff = 1.0f - d / r;
				falloff = falloff * falloff * (3.0f - 2.0f * falloff); // smoothstep
				const int i = z * stride + x;
				const float h = trn->heightSteps(i);
				float delta = 0.0f;
				switch (ed.tool) {
				case EditorState::RAISE: delta = ed.strength * dt * falloff; break;
				case EditorState::LOWER: delta = -ed.strength * dt * falloff; break;
				case EditorState::SMOOTH: {
					const float avg = (trn->heightSteps(i - 1) + trn->heightSteps(i + 1) + trn->heightSteps(i - stride) + trn->heightSteps(i + stride)) / 4.0f;
					delta = (avg - h) * std::min(1.0f, ed.strength * dt * 0.25f) * falloff;
					break;
				}
				case EditorState::FLATTEN:
					delta = (ed.flattenTo - h) * std::min(1.0f, ed.strength * dt * 0.25f) * falloff;
					break;
				}
				// fine heights (the wkbai map file): any fraction of a step; else whole steps,
				// the parts of a step carried until they add up to one
				if (ed.fineHeights) {
					if (std::abs(delta) > 1e-4f)
						fineChanges.emplace_back(i, h + delta);
					continue;
				}
				ed.pending[i] += delta;
				const int step = (int)ed.pending[i]; // whole height steps
				if (step != 0) {
					ed.pending[i] -= step;
					const uint8_t nh = (uint8_t)std::clamp((int)trn->vertices[i] + step, 0, 255);
					if (nh != trn->vertices[i])
						changes.emplace_back(i, nh);
				}
			}
		if (!changes.empty() || !fineChanges.empty()) {
			for (const auto& [i, h] : changes)
				trn->vertices[i] = h;
			for (const auto& [i, h] : fineChanges)
				trn->setHeightSteps(i, h);
			withServer([&](Server& server) {
				if (server.terrain && server.terrain != trn && server.terrain->vertices.size() == trn->vertices.size()) {
					for (const auto& [i, h] : changes)
						server.terrain->vertices[i] = h;
					server.terrain->revision++; // (the path finding's cached blocked tiles)
					for (const auto& [i, h] : fineChanges)
						server.terrain->setHeightSteps(i, h);
				}
			});
			ed.terrainChanged = true;
		}
		// the terrain shown again now and then while painting (it is built in one go)
		if (ed.terrainChanged && now - ed.lastRebuild > 400) {
			rebuildTerrainRenderer();
			ed.lastRebuild = now;
			ed.terrainChanged = false;
		}
		return true;
	}
	if (ed.stroke && !down) {
		ed.stroke = false;
		if (ed.terrainChanged)
			rebuildTerrainRenderer();
		ed.terrainChanged = false;
		// the lakes fill the new ground
		if (!trn->lakes.empty())
			setLakes(trn->lakes, trn->lakeExtraBits);
		// the objects in the changed area stand on the new ground
		const Vector3 centre = (ed.strokeMin + ed.strokeMax) * 0.5f;
		const float reach = std::max(ed.strokeMax.x - ed.strokeMin.x, ed.strokeMax.z - ed.strokeMin.z) * 0.75f + 5.0f;
		withServer([&](Server& server) {
			NNSearch search;
			search.start(&server, centre, reach);
			while (ServerGameObject* obj = (ServerGameObject*)search.next())
				obj->setPosition(Vector3(obj->position.x, server.terrain->getHeight(obj->position.x, obj->position.z), obj->position.z));
		});
		return true;
	}
	return false;
}

// The Zones mode's panel: the level's terrain zones (a new one, its name, deleting it), the
// brush, and the chosen zone's tiles drawn over the map. Zones live on the server only.
void ClientInterface::editorZones()
{
	EditorState& ed = *editor;
	struct ZoneRow { uint32_t id; std::string type, name; size_t tiles; };
	std::vector<ZoneRow> zones;
	std::vector<std::pair<int, int>> selectedTiles;
	std::vector<std::string> zoneTypes;
	withServer([&](Server& server) {
		const auto& types = server.gameSet->objBlueprints[Tags::GAMEOBJCLASS_TERRAIN_ZONE];
		for (size_t i = 0; i < types.size(); i++)
			zoneTypes.push_back(types.names.getString((int)i));
		ServerGameObject* level = server.getLevel();
		if (!level)
			return;
		for (const auto& [type, children] : level->children)
			for (CommonGameObject* child : children)
				if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_TERRAIN_ZONE) {
					ServerGameObject* zone = (ServerGameObject*)child;
					zones.push_back({ zone->id, zone->blueprint->name, zone->name, zone->zoneTiles.size() });
					if (zone->id == ed.zoneId)
						selectedTiles.assign(zone->zoneTiles.begin(), zone->zoneTiles.end());
				}
	});
	if (zoneTypes.empty()) {
		ImGui::TextWrapped("%s", Tr("editor.the-game-set-has-no-terrain-zone-types", "The game set has no TERRAIN_ZONE types.").c_str());
		return;
	}
	ed.zoneType = std::clamp(ed.zoneType, 0, (int)zoneTypes.size() - 1);
	if (ImGui::BeginCombo(TrId("editor.type", "Type").c_str(), zoneTypes[ed.zoneType].c_str())) {
		for (int i = 0; i < (int)zoneTypes.size(); i++)
			if (ImGui::Selectable(zoneTypes[i].c_str(), i == ed.zoneType))
				ed.zoneType = i;
		ImGui::EndCombo();
	}
	SameLineIfFits(Tr("editor.new-zone", "New zone"), false);
	if (ImGui::Button(TrId("editor.new-zone", "New zone").c_str())) {
		const int type = ed.zoneType;
		const size_t count = zones.size();
		withServer([&](Server& server) {
			if (ServerGameObject* level = server.getLevel())
				if (ServerGameObject* zone = server.spawnObject(&server.gameSet->objBlueprints[Tags::GAMEOBJCLASS_TERRAIN_ZONE][type], level, Vector3(0, 0, 0), Vector3(0, 0, 0))) {
					zone->name = "Zone " + std::to_string(count + 1);
					ed.zoneId = zone->id;
				}
		});
		ed.status = Tr("editor.new-zone-paint-its-tiles", "New zone: paint its tiles");
	}
	if (ImGui::BeginListBox("##zones", ImVec2(-1, 120))) {
		for (const ZoneRow& z : zones) {
			const std::string label = TrN("editor.zone-row", "{name} - {type}, {n} tile", "{name} - {type}, {n} tiles", z.tiles, { { "name", z.name.empty() ? Tr("editor.no-name", "(no name)") : z.name }, { "type", z.type } }) + "###zone" + std::to_string(z.id);
			if (ImGui::Selectable(label.c_str(), z.id == ed.zoneId))
				ed.zoneId = z.id;
		}
		ImGui::EndListBox();
	}
	auto selected = std::find_if(zones.begin(), zones.end(), [&](const ZoneRow& z) { return z.id == ed.zoneId; });
	if (selected == zones.end()) {
		ed.zoneId = 0;
		ImGui::TextWrapped("%s", Tr("editor.make-a-zone-or-choose-one-then-paint-its-tiles-on-the-map", "Make a zone or choose one, then paint its tiles on the map. Triggers and finders find a zone by its name.").c_str());
		return;
	}
	char name[64];
	snprintf(name, sizeof(name), "%s", selected->name.c_str());
	if (ImGui::InputText(TrId("editor.name", "Name").c_str(), name, sizeof(name))) {
		const std::string newName = name;
		const uint32_t id = ed.zoneId;
		withServer([&](Server& server) {
			if (ServerGameObject* zone = server.findObject(id))
				zone->name = newName;
		});
	}
	ImGui::RadioButton(TrId("editor.add-tiles", "Add tiles").c_str(), &ed.zoneTool, EditorState::ADD_TILES);
	SameLineIfFits(Tr("editor.remove-tiles", "Remove tiles"), true);
	ImGui::RadioButton(TrId("editor.remove-tiles", "Remove tiles").c_str(), &ed.zoneTool, EditorState::REMOVE_TILES);
	ImGui::SliderFloat(TrId("editor.radius-m", "Radius (m)").c_str(), &ed.radius, 2.5f, 100.0f, "%.1f");
	if (ImGui::Button(TrId("editor.delete-zone", "Delete zone").c_str())) {
		const uint32_t id = ed.zoneId;
		withServer([&](Server& server) {
			if (ServerGameObject* zone = server.findObject(id)) {
				for (const auto& [x, z] : std::vector<std::pair<int, int>>(zone->zoneTiles.begin(), zone->zoneTiles.end()))
					zone->removeZoneTile(x, z);
				server.deleteObject(zone);
			}
		});
		ed.zoneId = 0;
		ed.status = Tr("editor.zone-deleted", "Zone deleted");
		return;
	}
	// the zone's tiles over the map (at most 20000; the tile corners at ground height)
	if (client->terrain) {
		ImDrawList* dl = ImGui::GetBackgroundDrawList();
		auto toScreen = [&](float x, float z, bool& visible) {
			const Vector3 t = Vector3(x, client->terrain->getHeight(x, z) + 0.3f, z).transformScreenCoords(client->camera.sceneMatrix);
			visible = visible && t.z > 0.0f && t.z < 1.0f;
			return ImVec2((t.x + 1) * 0.5f * g_windowWidth / g_uiScale, (1 - t.y) * 0.5f * g_windowHeight / g_uiScale);
		};
		const ImU32 fill = IM_COL32(80, 200, 255, 70), edge = IM_COL32(80, 200, 255, 200);
		for (size_t i = 0; i < selectedTiles.size() && i < 20000; i++) {
			const float x0 = selectedTiles[i].first * 5.0f, z0 = selectedTiles[i].second * 5.0f;
			bool visible = true;
			const ImVec2 a = toScreen(x0, z0, visible), b = toScreen(x0 + 5, z0, visible), c = toScreen(x0 + 5, z0 + 5, visible), d = toScreen(x0, z0 + 5, visible);
			if (!visible)
				continue;
			dl->AddQuadFilled(a, b, c, d, fill);
			dl->AddQuad(a, b, c, d, edge);
		}
	}
	ImGui::TextWrapped("%s", Tr("editor.hold-the-left-button-to-paint-a-tile-belongs-to-one-zone", "Hold the left button to paint. A tile belongs to one zone: adding it to this zone takes it from another. Zones are saved with the map.").c_str());
}

void ClientInterface::applyWaterDesign()
{
	// sloped rivers (WaterDesign::Waterway::levels) are water of the terrain's own: laid again,
	// the server's too (its units wade through them)
	if (Terrain* trn = client ? client->terrain : nullptr; trn && ((trn->waterDesign && trn->waterDesign->hasSlopedWater()) || !trn->slopedSurface.empty())) {
		trn->refillWater();
		withServer([&](Server& server) {
			if (server.terrain && server.terrain != trn && server.terrain->width == trn->width && server.terrain->height == trn->height) {
				server.terrain->waterDesign = trn->waterDesign ? std::make_shared<WaterDesign>(*trn->waterDesign) : nullptr;
				server.terrain->refillWater();
			}
		});
	}
	if (!terrainRenderer || !terrainRenderer->updateWater())
		rebuildTerrainRenderer(true);
}

void ClientInterface::editorWaterDesign()
{
	EditorState& ed = *editor;
	Terrain* trn = client->terrain;
	auto design = [&]() -> WaterDesign& {
		if (!trn->waterDesign)
			trn->waterDesign = std::make_shared<WaterDesign>(WaterDesign::blank(trn->width, trn->height));
		return *trn->waterDesign;
	};
	auto snapshot = [&]() {
		EditorState::Undo u;
		u.hasDesign = true;
		if (trn->waterDesign)
			u.design = std::make_shared<WaterDesign>(*trn->waterDesign);
		ed.pushUndo(std::move(u));
	};
	WaterDesign& d = design();
	// a widget's edit: undoable to the design as it was before the widget took the mouse (the
	// copy taken while none had it), the water drawn again when it ends
	static WaterDesign before;
	if (!ImGui::IsAnyItemActive())
		before = d;
	auto edited = [&]() {
		if (ImGui::IsItemActivated()) {
			EditorState::Undo u;
			u.hasDesign = true;
			u.design = std::make_shared<WaterDesign>(before);
			ed.pushUndo(std::move(u));
		}
		if (ImGui::IsItemDeactivatedAfterEdit())
			applyWaterDesign();
	};
	static const ImU32 regionColours[WaterDesign::MAX_SEA_REGIONS] = {
		IM_COL32(40, 90, 230, 255), IM_COL32(230, 60, 160, 255), IM_COL32(240, 170, 30, 255), IM_COL32(150, 70, 230, 255),
		IM_COL32(30, 200, 200, 255), IM_COL32(230, 230, 60, 255), IM_COL32(230, 90, 40, 255), IM_COL32(120, 200, 60, 255) };

	if (ed.waterTool == EditorState::PAINT_SURFACE) {
		ImGui::RadioButton(TrId("editor.automatic", "Automatic").c_str(), &ed.surfaceKind, 0);
		SameLineIfFits(Tr("editor.river", "River"), true);
		ImGui::RadioButton(TrId("editor.river", "River").c_str(), &ed.surfaceKind, 1);
		SameLineIfFits(Tr("editor.lake", "Lake"), true);
		ImGui::RadioButton(TrId("editor.lake", "Lake").c_str(), &ed.surfaceKind, 2);
		SameLineIfFits(Tr("editor.sea", "Sea"), true);
		ImGui::RadioButton(TrId("editor.sea", "Sea").c_str(), &ed.surfaceKind, 3);
		ed.surfaceRegion = std::clamp(ed.surfaceRegion, 0, (int)d.seas.size() - 1);
		if (ed.surfaceKind == 3 && ImGui::BeginCombo(TrId("editor.sea-region", "Sea region").c_str(), d.seas[ed.surfaceRegion].name.c_str())) {
			for (int r = 0; r < (int)d.seas.size(); r++)
				if (ImGui::Selectable((std::string(1, (char)('A' + r)) + ": " + d.seas[r].name + "##region" + std::to_string(r)).c_str(), r == ed.surfaceRegion))
					ed.surfaceRegion = r;
			ImGui::EndCombo();
		}
		ImGui::SliderFloat(TrId("editor.radius-m", "Radius (m)").c_str(), &ed.radius, 2.5f, 100.0f, "%.1f");
		ImGui::TextWrapped("%s", Tr("editor.paint-what-the-water-is-a-river-flowing-with-the-river-look", "Paint what the water is: a river (flowing, with the river look), a lake (calm, small waves) or a sea of a wind region (its waves). Automatic leaves it to what the map's water looks like. Land isn't changed: only water tiles use it.").c_str());
	}
	else if (ed.waterTool == EditorState::DRAW_WATERWAY) {
		if (ImGui::BeginListBox("##waterways", ImVec2(-1, 90))) {
			for (int w = 0; w < (int)d.waterways.size(); w++) {
				const std::string label = TrN("editor.waterway-points", "Waterway {number}: {n} point", "Waterway {number}: {n} points", d.waterways[w].points.size(), { { "number", std::to_string(w + 1) } }) + "###waterway" + std::to_string(w);
				if (ImGui::Selectable(label.c_str(), w == ed.waterway))
					ed.waterway = w;
			}
			ImGui::EndListBox();
		}
		if (ImGui::Button(TrId("editor.new-waterway", "New waterway").c_str())) {
			ed.waterway = -1;
			ed.status = Tr("editor.click-where-the-waterway-begins", "Click where the waterway begins");
		}
		if (ed.waterway >= 0 && ed.waterway < (int)d.waterways.size()) {
			SameLineIfFits(Tr("editor.delete-waterway", "Delete waterway"), false);
			if (ImGui::Button(TrId("editor.delete-waterway", "Delete waterway").c_str())) {
				snapshot();
				d.waterways.erase(d.waterways.begin() + ed.waterway);
				ed.waterway = -1;
				applyWaterDesign();
			}
			else {
				ImGui::SliderFloat(TrId("editor.width-m", "Width (m)").c_str(), &d.waterways[ed.waterway].width, 2.5f, 100.0f, "%.1f");
				edited();
			}
		}
		ImGui::TextWrapped("%s", Tr("editor.a-waterway-is-a-rivers-course-click-its-points-from-its", "A waterway is a river's course: click its points from its source to its mouth (right click: the last point away). The water within its width flows along it, and the river's mouth is its last point.").c_str());
	}
	else {
		ImGui::Checkbox(TrId("editor.also-the-waterfalls-found-in-the-map", "Also the waterfalls found in the map").c_str(), &d.autoWaterfalls);
		edited();
		ImGui::TextWrapped("%s", TrN("editor.waterfalls-placed", "{n} waterfall placed", "{n} waterfalls placed", d.waterfalls.size()).c_str());
		ImGui::TextWrapped("%s", Tr("editor.click-the-two-ends-of-the-lip-the-water-pours-over-it", "Click the two ends of the lip the water pours over (it follows the tile edges along the line), right click near one to remove it. It falls to the lower side: from the water above it, or a spring where there is none, into the water below or onto the ground at the foot of the slope.").c_str());
	}

	if (ImGui::CollapsingHeader(TrId("editor.sea-regions-wind", "Sea regions (wind)").c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
		for (int r = 0; r < (int)d.seas.size(); r++) {
			ImGui::PushID(r);
			ImGui::ColorButton("##colour", ImGui::ColorConvertU32ToFloat4(regionColours[r]), ImGuiColorEditFlags_NoTooltip, ImVec2(14, 14));
			ImGui::SameLine();
			char name[64];
			snprintf(name, sizeof(name), "%s", d.seas[r].name.c_str());
			ImGui::SetNextItemWidth(110);
			if (ImGui::InputText("##name", name, sizeof(name)))
				d.seas[r].name = name;
			ImGui::SameLine();
			ImGui::SetNextItemWidth(70);
			ImGui::SliderFloat("##wind", &d.seas[r].windDegrees, 0.0f, 360.0f, Tr("editor.degrees", "{value} deg", { { "value", "%.0f" } }).c_str());
			edited();
			ImGui::SameLine();
			ImGui::SetNextItemWidth(60);
			ImGui::SliderFloat("##waves", &d.seas[r].waves, 0.0f, 3.0f, "x%.1f");
			edited();
			if (r > 0) {
				ImGui::SameLine();
				if (ImGui::SmallButton("x")) {
					snapshot();
					// its sea tiles go to the first region, the later regions' letters move down
					for (char& c : d.surface) {
						const int k = WaterDesign::seaRegionOf(c);
						if (k == r)
							c = 'A';
						else if (k > r)
							c = (char)(c - 1);
					}
					d.seas.erase(d.seas.begin() + r);
					applyWaterDesign();
					ImGui::PopID();
					break;
				}
			}
			ImGui::PopID();
		}
		if ((int)d.seas.size() < WaterDesign::MAX_SEA_REGIONS && ImGui::Button(TrId("editor.add-a-region", "Add a region").c_str())) {
			snapshot();
			WaterDesign::SeaRegion s;
			s.name = "Region " + std::string(1, (char)('A' + d.seas.size()));
			d.seas.push_back(s);
			ed.surfaceKind = 3;
			ed.surfaceRegion = (int)d.seas.size() - 1;
		}
		ImGui::TextWrapped("%s", Tr("editor.sea-regions-about", "Each region's waves run the way of its arrow (degrees from east, the map's +x, turning south, +z), their height times the slider. Paint a region's sea with the Surface tool; where regions meet, their waves blend over {n} tiles. The first region is also the wind of the seas left automatic and of the lakes.", { { "n", std::to_string(WAVE_BLEND_TILES) } }).c_str());
	}

	// the file: <map>.water beside the map, in saved\ (also for the game's own maps)
	const std::string rel = WaterDesign::pathFor(trn->mapFile);
	if (ImGui::Button(TrId("editor.save-water-design", "Save water design").c_str())) {
		const auto path = g_userPath / "saved" / PathFromUtf8(portablePath(rel));
		std::error_code ec;
		if (d.isEmpty()) {
			std::filesystem::remove(path, ec);
			ed.status = Tr("editor.nothing-designed-no-water-file", "Nothing designed: no water file");
		}
		else
			ed.status = d.save(path) ? Tr("editor.saved-file", "Saved {file}", { { "file", rel } }) : Tr("editor.saving-file-failed", "Saving {file} failed", { { "file", rel } });
	}
	SameLineIfFits(Tr("editor.clear-design", "Clear design"), false);
	if (ImGui::Button(TrId("editor.clear-design", "Clear design").c_str())) {
		snapshot();
		trn->waterDesign.reset();
		applyWaterDesign();
		ed.status = Tr("editor.water-design-cleared-save-to-remove-the-file", "Water design cleared (save to remove the file)");
		return;
	}
	HintText(rel);

	// over the map: the painted tiles, the waterways with their flow, the waterfalls' lips and
	// the regions' winds
	ImDrawList* dl = ImGui::GetBackgroundDrawList();
	auto toScreen = [&](float x, float z, bool& visible, float above = 0.4f) {
		const Vector3 t = Vector3(x, trn->getHeight(x, z) + above, z).transformScreenCoords(client->camera.sceneMatrix);
		visible = visible && t.z > 0.0f && t.z < 1.0f;
		return ImVec2((t.x + 1) * 0.5f * g_windowWidth / g_uiScale, (1 - t.y) * 0.5f * g_windowHeight / g_uiScale);
	};
	const Vector3 look = client->camera.position + client->camera.direction.normal() * 150.0f;
	int drawn = 0;
	const int cx = (int)(look.x / 5.0f) + trn->edge, cz = (int)(look.z / 5.0f) + trn->edge;
	for (int z = std::max(0, cz - 70); z < std::min(d.height, cz + 70) && drawn < 20000; z++)
		for (int x = std::max(0, cx - 70); x < std::min(d.width, cx + 70) && drawn < 20000; x++) {
			const char c = d.at(x, z);
			if (c == WaterDesign::AUTO)
				continue;
			const ImU32 col = c == WaterDesign::RIVER ? IM_COL32(60, 200, 255, 255) : c == WaterDesign::LAKE ? IM_COL32(80, 230, 120, 255) : regionColours[WaterDesign::seaRegionOf(c)];
			const float x0 = (x - trn->edge) * 5.0f, z0 = (z - trn->edge) * 5.0f;
			bool visible = true;
			const ImVec2 a = toScreen(x0, z0, visible), b = toScreen(x0 + 5, z0, visible), e = toScreen(x0 + 5, z0 + 5, visible), f = toScreen(x0, z0 + 5, visible);
			if (!visible)
				continue;
			dl->AddQuadFilled(a, b, e, f, (col & 0x00FFFFFF) | (60u << 24));
			drawn++;
		}
	auto arrow = [&](float x, float z, float dx, float dz, float length, ImU32 col, float thickness) {
		bool visible = true;
		const ImVec2 a = toScreen(x, z, visible, 1.0f), b = toScreen(x + dx * length, z + dz * length, visible, 1.0f);
		const ImVec2 l = toScreen(x + dx * length * 0.7f - dz * length * 0.18f, z + dz * length * 0.7f + dx * length * 0.18f, visible, 1.0f);
		const ImVec2 r = toScreen(x + dx * length * 0.7f + dz * length * 0.18f, z + dz * length * 0.7f - dx * length * 0.18f, visible, 1.0f);
		if (!visible)
			return;
		dl->AddLine(a, b, col, thickness);
		dl->AddLine(b, l, col, thickness);
		dl->AddLine(b, r, col, thickness);
	};
	for (int w = 0; w < (int)d.waterways.size(); w++) {
		const auto& pts = d.waterways[w].points;
		const ImU32 col = w == ed.waterway ? IM_COL32(255, 255, 255, 255) : IM_COL32(60, 200, 255, 230);
		for (size_t i = 0; i < pts.size(); i++) {
			bool visible = true;
			const ImVec2 p = toScreen(pts[i].x, pts[i].z, visible, 1.0f);
			if (visible)
				dl->AddCircleFilled(p, i + 1 == pts.size() ? 6.0f : 4.0f, col);
			if (i + 1 < pts.size()) {
				const float sx = pts[i + 1].x - pts[i].x, sz = pts[i + 1].z - pts[i].z, len = std::hypot(sx, sz);
				const int steps = std::max(1, (int)(len / 5.0f));
				for (int s = 0; s < steps; s++) {
					bool v2 = true;
					const ImVec2 a = toScreen(pts[i].x + sx * s / steps, pts[i].z + sz * s / steps, v2, 1.0f);
					const ImVec2 b = toScreen(pts[i].x + sx * (s + 1) / steps, pts[i].z + sz * (s + 1) / steps, v2, 1.0f);
					if (v2)
						dl->AddLine(a, b, col, 2.5f);
				}
				if (len > 1e-3f)
					arrow(pts[i].x + sx * 0.4f, pts[i].z + sz * 0.4f, sx / len, sz / len, std::min(12.0f, len * 0.3f), col, 2.5f);
			}
		}
	}
	for (const auto& f : d.waterfalls) {
		bool visible = true;
		const ImVec2 a = toScreen(f.from.x, f.from.z, visible, 1.0f), b = toScreen(f.to.x, f.to.z, visible, 1.0f);
		if (visible)
			dl->AddLine(a, b, IM_COL32(255, 150, 40, 255), 4.0f);
	}
	if (ed.fallStarted) {
		bool visible = true;
		const ImVec2 p = toScreen(ed.fallFrom.x, ed.fallFrom.z, visible, 1.0f);
		if (visible)
			dl->AddCircleFilled(p, 6.0f, IM_COL32(255, 150, 40, 255));
	}
	// each region's wind: an arrow at the middle of its painted sea near the view (the first
	// region's at the view's centre when it has none there)
	for (int r = 0; r < (int)d.seas.size(); r++) {
		double sx = 0, sz = 0;
		int n = 0;
		for (int z = std::max(0, cz - 70); z < std::min(d.height, cz + 70); z++)
			for (int x = std::max(0, cx - 70); x < std::min(d.width, cx + 70); x++)
				if (WaterDesign::seaRegionOf(d.at(x, z)) == r) {
					sx += (x - trn->edge + 0.5) * 5.0;
					sz += (z - trn->edge + 0.5) * 5.0;
					n++;
				}
		if (!n && r > 0)
			continue;
		const float x = n ? (float)(sx / n) : look.x, z = n ? (float)(sz / n) : look.z;
		const float a = d.seas[r].windDegrees * 3.14159265f / 180.0f;
		arrow(x, z, std::cos(a), std::sin(a), 30.0f, regionColours[r], 4.0f);
	}
}

void ClientInterface::editorRegions()
{
	EditorState& ed = *editor;
	MapRegions& mr = chronicle.regions;
	if (!mr.ready() && !mr.build(client)) {
		ImGui::TextWrapped("%s", Tr("editor.the-regions-are-worked-out-once-the-level-is-loaded", "The regions are worked out once the level is loaded.").c_str());
		return;
	}
	// an edit through a widget: undoable to the regions as they were before it took the mouse
	static MapRegions before;
	if (!ImGui::IsAnyItemActive())
		before = mr;
	auto edited = [&]() {
		if (ImGui::IsItemActivated()) {
			EditorState::Undo u;
			u.hasRegions = true;
			u.regions = std::make_shared<MapRegions>(before);
			ed.pushUndo(std::move(u));
		}
	};
	auto snapshot = [&]() {
		EditorState::Undo u;
		u.hasRegions = true;
		u.regions = std::make_shared<MapRegions>(mr);
		ed.pushUndo(std::move(u));
	};
	ImGui::RadioButton(TrId("editor.paint-cells", "Paint cells").c_str(), &ed.regionTool, 0);
	SameLineIfFits(Tr("editor.pick-a-region", "Pick a region"), true);
	ImGui::RadioButton(TrId("editor.pick-a-region", "Pick a region").c_str(), &ed.regionTool, 1);
	if (ed.regionTool == 0)
		ImGui::SliderFloat(TrId("editor.radius-m", "Radius (m)").c_str(), &ed.radius, 2.5f, 150.0f, "%.1f");
	ed.regionId = std::clamp(ed.regionId, 0, (int)mr.regions.size() - 1);
	if (ImGui::BeginListBox("##regions", ImVec2(-1, 150))) {
		for (int r = 0; r < (int)mr.regions.size(); r++) {
			const auto& reg = mr.regions[r];
			const std::string label = TrN("editor.region-row", "{name} - {kind}, {n} cell", "{name} - {kind}, {n} cells", reg.cells, { { "name", reg.name }, { "kind", KindText(reg.kind) } }) + "###region" + std::to_string(r);
			if (ImGui::Selectable(label.c_str(), r == ed.regionId))
				ed.regionId = r;
		}
		ImGui::EndListBox();
	}
	MapRegions::Region& sel = mr.regions[ed.regionId];
	char name[96];
	snprintf(name, sizeof(name), "%s", sel.name.c_str());
	if (ImGui::InputText(TrId("editor.name", "Name").c_str(), name, sizeof(name))) {
		sel.name = name;
		mr.edited = true;
	}
	edited();
	int kind = sel.kind;
	if (ImGui::BeginCombo(TrId("editor.kind", "Kind").c_str(), KindText(sel.kind).c_str())) {
		for (int k = 0; k < MapRegions::KindCount; k++)
			if (ImGui::Selectable((KindText((MapRegions::Kind)k) + "###" + MapRegions::kindName((MapRegions::Kind)k)).c_str(), k == kind)) {
				snapshot();
				sel.kind = (MapRegions::Kind)k;
				mr.edited = true;
			}
		ImGui::EndCombo();
	}
	if (ImGui::Button(TrId("editor.delete-region", "Delete region").c_str()) && mr.regions.size() > 1) {
		snapshot();
		const std::string gone = sel.name;
		mr.removeRegion(ed.regionId);
		ed.regionId = std::min(ed.regionId, (int)mr.regions.size() - 1);
		ed.status = Tr("editor.region-deleted", "{name} deleted: its cells went to the region beside it", { { "name", gone } });
	}
	ImGui::SetNextItemWidth(110);
	if (ImGui::BeginCombo("##newkind", KindText((MapRegions::Kind)ed.newRegionKind).c_str())) {
		for (int k = 0; k < MapRegions::KindCount; k++)
			if (ImGui::Selectable((KindText((MapRegions::Kind)k) + "###" + MapRegions::kindName((MapRegions::Kind)k)).c_str(), k == ed.newRegionKind))
				ed.newRegionKind = k;
		ImGui::EndCombo();
	}
	SameLineIfFits(Tr("editor.new-region", "New region"), false);
	if (ImGui::Button(TrId("editor.new-region", "New region").c_str())) {
		snapshot();
		ed.regionId = mr.addRegion((MapRegions::Kind)ed.newRegionKind);
		ed.regionTool = 0;
		ed.status = Tr("editor.region-made", "New region {name}: paint its cells", { { "name", mr.regions[ed.regionId].name } });
	}
	if (ImGui::Button(TrId("editor.save-regions", "Save regions").c_str())) {
		mr.edited = true;
		ed.status = mr.save() ? Tr("editor.regions-saved", "Regions saved (kept when the map changes)") : Tr("editor.regions-not-saved", "Saving the regions failed");
	}
	ImGui::TextWrapped("%s", Tr("editor.regions-about", "The timeline (F7) names its events after the region they happen in (\"Battle of Ergor\"). A region is cells of {n} x {n} tiles; paint cells into the chosen region, or pick one by clicking it. Saved regions are kept when the map is edited, as long as it keeps its size; Save map keeps them under the new name.", { { "n", std::to_string(MapRegions::CELL) } }).c_str());

	// over the map: each cell's outline in its region's colour (the chosen one filled), and the
	// regions' names at their centres
	Terrain* trn = client->terrain;
	if (!trn)
		return;
	ImDrawList* dl = ImGui::GetBackgroundDrawList();
	auto toScreen = [&](float x, float z, bool& visible) {
		const Vector3 t = Vector3(x, trn->getHeight(x, z) + 0.5f, z).transformScreenCoords(client->camera.sceneMatrix);
		visible = visible && t.z > 0.0f && t.z < 1.0f;
		return ImVec2((t.x + 1) * 0.5f * g_windowWidth / g_uiScale, (1 - t.y) * 0.5f * g_windowHeight / g_uiScale);
	};
	auto colour = [](int r, int alpha) {
		const uint32_t h = (uint32_t)r * 2654435761u;
		return IM_COL32(80 + (h >> 8) % 176, 80 + (h >> 16) % 176, 80 + (h >> 24) % 176, alpha);
	};
	const float cs = 5.0f * MapRegions::CELL;
	for (int cz = 0; cz < mr.cellsHigh(); cz++)
		for (int cx = 0; cx < mr.cellsWide(); cx++) {
			const int r = mr.cellRegion(cx, cz);
			bool visible = true;
			const ImVec2 a = toScreen(cx * cs, cz * cs, visible), b = toScreen((cx + 1) * cs, cz * cs, visible);
			const ImVec2 c = toScreen((cx + 1) * cs, (cz + 1) * cs, visible), d = toScreen(cx * cs, (cz + 1) * cs, visible);
			if (!visible)
				continue;
			if (r == ed.regionId)
				dl->AddQuadFilled(a, b, c, d, colour(r, 90));
			// the borders between regions drawn strongly, within one faintly
			const bool east = mr.cellRegion(cx + 1, cz) != r, south = mr.cellRegion(cx, cz + 1) != r;
			dl->AddLine(b, c, east ? IM_COL32(255, 255, 255, 220) : colour(r, 60), east ? 2.5f : 1.0f);
			dl->AddLine(c, d, south ? IM_COL32(255, 255, 255, 220) : colour(r, 60), south ? 2.5f : 1.0f);
		}
	for (int r = 0; r < (int)mr.regions.size(); r++) {
		const auto& reg = mr.regions[r];
		if (reg.cells == 0)
			continue;
		bool visible = true;
		const ImVec2 p = toScreen(reg.centre.x, reg.centre.z, visible);
		if (!visible)
			continue;
		const ImVec2 size = ImGui::CalcTextSize(reg.name.c_str());
		const ImVec2 at(p.x - size.x * 0.5f, p.y - size.y * 0.5f);
		dl->AddRectFilled(ImVec2(at.x - 3, at.y - 1), ImVec2(at.x + size.x + 3, at.y + size.y + 1), r == ed.regionId ? colour(r, 230) : IM_COL32(0, 0, 0, 160), 3.0f);
		dl->AddText(at, r == ed.regionId ? IM_COL32(0, 0, 0, 255) : IM_COL32(255, 255, 255, 255), reg.name.c_str());
	}
}

void ClientInterface::editorWindow()
{
	if (!editor)
		editor = std::make_shared<EditorState>();
	EditorState& ed = *editor;
	ImGui::SetNextWindowPos(ImVec2(10, 120), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(360, 520), ImGuiCond_FirstUseEver);
	bool open = true;
	if (ImGui::Begin(TrId("editor.title", "Map editor (F8)").c_str(), &open)) {
		// the help: the mode's page (F1 over a control finds its heading there)
		static const char* const modePages[] = { "terrain", "textures", "water", "objects", "players", "zones", "scripts", "regions" };
		if (ed.mode >= 0 && ed.mode < (int)(sizeof(modePages) / sizeof(*modePages)))
			Help::SetWindowPart("Map editor (F8)", std::string("ui/editor/") + modePages[ed.mode]);
		ImGui::RadioButton(TrId("editor.terrain", "Terrain").c_str(), &ed.mode, EditorState::TERRAIN);
		SameLineIfFits(Tr("editor.textures", "Textures"), true);
		ImGui::RadioButton(TrId("editor.textures", "Textures").c_str(), &ed.mode, EditorState::TEXTURES);
		SameLineIfFits(Tr("editor.water", "Water"), true);
		ImGui::RadioButton(TrId("editor.water", "Water").c_str(), &ed.mode, EditorState::WATER);
		SameLineIfFits(Tr("editor.objects", "Objects"), true);
		ImGui::RadioButton(TrId("editor.objects", "Objects").c_str(), &ed.mode, EditorState::OBJECTS);
		ImGui::RadioButton(TrId("editor.players", "Players").c_str(), &ed.mode, EditorState::PLAYERS);
		SameLineIfFits(Tr("editor.zones", "Zones"), true);
		ImGui::RadioButton(TrId("editor.zones", "Zones").c_str(), &ed.mode, EditorState::ZONES);
		SameLineIfFits(Tr("editor.scripts", "Scripts"), true);
		ImGui::RadioButton(TrId("editor.scripts", "Scripts").c_str(), &ed.mode, EditorState::SCRIPTS);
		SameLineIfFits(Tr("editor.regions", "Regions"), true);
		ImGui::RadioButton(TrId("editor.regions", "Regions").c_str(), &ed.mode, EditorState::REGIONS);
		ImGui::Separator();
		if (ed.mode == EditorState::ZONES)
			editorZones();
		else if (ed.mode == EditorState::REGIONS)
			editorRegions();
		else if (ed.mode == EditorState::SCRIPTS)
			editorScripts();
		else if (ed.mode == EditorState::PLAYERS) {
			// each player's starting resources and its diplomacy towards the others, set on the
			// server: the level is saved from there
			std::vector<ClientGameObject*> players;
			if (ClientGameObject* level = client->getLevel())
				for (const auto& [type, children] : level->children)
					for (CommonGameObject* child : children)
						if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && child->blueprint->name != "Neutral Player")
							players.push_back((ClientGameObject*)child);
			static const char* resourceNames[] = { "Food", "Wood", "Gold", "Stone" };
			const std::string resourceTexts[] = { Tr("stats.food", "Food"), Tr("stats.wood", "Wood"), Tr("stats.gold", "Gold"), Tr("editor.stone", "Stone") };
			const std::string statusTexts[] = { Tr("editor.allied", "Allied"), Tr("editor.neutral", "Neutral"), Tr("editor.enemy", "Enemy") };
			const char* const statusNames[] = { statusTexts[0].c_str(), statusTexts[1].c_str(), statusTexts[2].c_str() };
			for (ClientGameObject* player : players) {
				const std::string label = std::to_string(player->id) + " " + player->blueprint->name;
				if (!ImGui::CollapsingHeader(label.c_str(), player == players.front() ? ImGuiTreeNodeFlags_DefaultOpen : 0))
					continue;
				ImGui::PushID((int)player->id);
				for (size_t k = 0; k < std::size(resourceNames); k++) {
					const char* const resource = resourceNames[k];
					const int item = client->gameSet->items.names.getIndex(resource);
					if (item < 0)
						continue;
					int value = (int)player->getItem(item);
					if (ImGui::InputInt((resourceTexts[k] + "###" + resource).c_str(), &value, 50, 500)) {
						const uint32_t id = player->id;
						withServer([&](Server& server) {
							if (ServerGameObject* sp = server.findObject(id))
								sp->setItem(item, (float)std::max(0, value));
						});
					}
				}
				for (ClientGameObject* other : players) {
					if (other == player)
						continue;
					int status = std::clamp(client->getDiplomaticStatus(player, other), 0, 2);
					const std::string otherLabel = Tr("editor.towards", "towards {player}", { { "player", std::to_string(other->id) + " " + other->blueprint->name } }) + "###towards" + std::to_string(other->id);
					ImGui::SetNextItemWidth(90);
					if (ImGui::Combo(otherLabel.c_str(), &status, statusNames, 3)) {
						const uint32_t a = player->id, b = other->id;
						withServer([&](Server& server) {
							ServerGameObject* sa = server.findObject(a);
							ServerGameObject* sb = server.findObject(b);
							if (sa && sb)
								server.setDiplomaticStatus(sa, sb, status);
						});
					}
				}
				ImGui::PopID();
			}
			ImGui::TextWrapped("%s", Tr("editor.the-resources-each-player-starts-with-and-how-it-stands-to", "The resources each player starts with, and how it stands to the others (both ways). A skirmish's settings replace the resources when the map is played as a skirmish.").c_str());
		}
		else if (ed.mode == EditorState::WATER && client->terrain) {
			ImGui::RadioButton(TrId("editor.add-a-lake", "Add a lake").c_str(), &ed.waterTool, EditorState::ADD_LAKE);
			SameLineIfFits(Tr("editor.remove-a-lake", "Remove a lake"), true);
			ImGui::RadioButton(TrId("editor.remove-a-lake", "Remove a lake").c_str(), &ed.waterTool, EditorState::REMOVE_LAKE);
			ImGui::RadioButton(TrId("editor.surface", "Surface").c_str(), &ed.waterTool, EditorState::PAINT_SURFACE);
			SameLineIfFits(Tr("editor.waterways", "Waterways"), true);
			ImGui::RadioButton(TrId("editor.waterways", "Waterways").c_str(), &ed.waterTool, EditorState::DRAW_WATERWAY);
			SameLineIfFits(Tr("editor.waterfalls", "Waterfalls"), true);
			ImGui::RadioButton(TrId("editor.waterfalls", "Waterfalls").c_str(), &ed.waterTool, EditorState::PLACE_WATERFALL);
			ImGui::Separator();
			if (ed.waterTool < EditorState::PAINT_SURFACE) {
				if (ed.waterTool == EditorState::ADD_LAKE)
					ImGui::SliderFloat(TrId("editor.depth-m", "Depth (m)").c_str(), &ed.waterDepth, 0.5f, 30.0f, "%.1f");
				ImGui::TextWrapped("%s", TrN("editor.lakes", "{n} lake (the original game sees the first 63)", "{n} lakes (the original game sees the first 63)", client->terrain->lakes.size()).c_str());
				ImGui::TextWrapped("%s", Tr("editor.a-lake-fills-the-ground-around-the-click-up-to-its-level", "A lake fills the ground around the click up to its level (the ground there plus the depth), as far as the ground stays lower. Remove takes away the lake whose water is under the cursor.").c_str());
			}
			else
				editorWaterDesign();
		}
		else if (ed.mode == EditorState::TEXTURES && client->terrain) {
			// the map's texture database: a group, then one of its textures
			const auto& groups = client->terrain->texDb.groups;
			if (ed.paintGroup.empty() || !groups.count(ed.paintGroup))
				for (const auto& [name, g] : groups)
					if (g && !g->textures.empty()) {
						ed.paintGroup = name;
						ed.paintId = g->textures.begin()->first;
						break;
					}
			if (ImGui::BeginCombo(TrId("editor.group", "Group").c_str(), ed.paintGroup.c_str())) {
				for (const auto& [name, g] : groups)
					if (g && !g->textures.empty() && ImGui::Selectable(name.c_str(), name == ed.paintGroup)) {
						ed.paintGroup = name;
						ed.paintId = g->textures.begin()->first;
					}
				ImGui::EndCombo();
			}
			if (auto g = groups.find(ed.paintGroup); g != groups.end() && g->second && ImGui::BeginListBox("##textures", ImVec2(-1, 180))) {
				for (const auto& [id, tex] : g->second->textures) {
					const std::string label = std::to_string(id) + ": " + tex->file + " (" + std::to_string(tex->startx) + ", " + std::to_string(tex->starty) + ")";
					if (ImGui::Selectable(label.c_str(), id == ed.paintId))
						ed.paintId = id;
				}
				ImGui::EndListBox();
			}
			ImGui::SliderFloat(TrId("editor.radius-m", "Radius (m)").c_str(), &ed.radius, 2.5f, 60.0f, "%.1f");
			ImGui::Checkbox(TrId("editor.random-turn", "Random turn").c_str(), &ed.paintRandomTurn);
			if (!ed.paintRandomTurn) {
				ImGui::SameLine();
				ImGui::SetNextItemWidth(90);
				ImGui::SliderInt(TrId("editor.turn", "Turn").c_str(), &ed.paintTurn, 0, 3, "%d x 90");
			}
			ImGui::Checkbox(TrId("editor.flip-x", "Flip x").c_str(), &ed.paintFlipX);
			SameLineIfFits(Tr("editor.flip-z", "Flip z"), true);
			ImGui::Checkbox(TrId("editor.flip-z", "Flip z").c_str(), &ed.paintFlipZ);
			ImGui::TextWrapped("%s", Tr("editor.hold-the-left-mouse-button-on-the-ground-to-paint-the-tiles", "Hold the left mouse button on the ground to paint the tiles within the radius.").c_str());
		}
		else if (ed.mode == EditorState::TERRAIN) {
			ImGui::RadioButton(TrId("editor.raise", "Raise").c_str(), &ed.tool, EditorState::RAISE); SameLineIfFits(Tr("editor.lower", "Lower"), true);
			ImGui::RadioButton(TrId("editor.lower", "Lower").c_str(), &ed.tool, EditorState::LOWER); SameLineIfFits(Tr("editor.smooth", "Smooth"), true);
			ImGui::RadioButton(TrId("editor.smooth", "Smooth").c_str(), &ed.tool, EditorState::SMOOTH); SameLineIfFits(Tr("editor.flatten", "Flatten"), true);
			ImGui::RadioButton(TrId("editor.flatten", "Flatten").c_str(), &ed.tool, EditorState::FLATTEN);
			ImGui::SliderFloat(TrId("editor.radius-m", "Radius (m)").c_str(), &ed.radius, 5.0f, 100.0f, "%.0f");
			ImGui::SliderFloat(TrId("editor.strength", "Strength").c_str(), &ed.strength, 1.0f, 100.0f, "%.0f");
			ImGui::Checkbox(TrId("editor.fine-heights", "Fine heights").c_str(), &ed.fineHeights);
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("%s", Tr("editor.heights-finer-than-the-maps-steps-kept-in-the-maps-wkbmap", "Heights finer than the map's steps, kept in the map's .wkbmap file. The original game sees them rounded down to whole steps.").c_str());
			ImGui::TextWrapped("%s", Tr("editor.hold-the-left-mouse-button-on-the-ground-to-paint-flatten", "Hold the left mouse button on the ground to paint. Flatten keeps the height where the stroke began.").c_str());
		}
		else {
			ImGui::RadioButton(TrId("editor.place", "Place").c_str(), &ed.objectTool, EditorState::PLACE);
			SameLineIfFits(Tr("editor.select-move-turn", "Select, move, turn"), true);
			ImGui::RadioButton(TrId("editor.select-move-turn", "Select, move, turn").c_str(), &ed.objectTool, EditorState::SELECT);
			if (ed.objectTool == EditorState::SELECT) {
				ImGui::TextUnformatted(Tr("editor.selected", "{n} selected", { { "n", std::to_string(selection.size()) } }).c_str());
				if (ImGui::Button(TrId("editor.move-g", "Move (G)").c_str()))
					editorGrab();
				SameLineIfFits(Tr("editor.turn-minus-15-shift-r", "Turn -15 (Shift+R)"), false);
				if (ImGui::Button(TrId("editor.turn-minus-15-shift-r", "Turn -15 (Shift+R)").c_str()))
					editorTurn(-15.0f);
				SameLineIfFits(Tr("editor.turn-plus-15-r", "Turn +15 (R)"), false);
				if (ImGui::Button(TrId("editor.turn-plus-15-r", "Turn +15 (R)").c_str()))
					editorTurn(15.0f);
				if (ImGui::Button(TrId("editor.turn-minus-90", "Turn -90").c_str()))
					editorTurn(-90.0f);
				SameLineIfFits(Tr("editor.turn-plus-90", "Turn +90"), false);
				if (ImGui::Button(TrId("editor.turn-plus-90", "Turn +90").c_str()))
					editorTurn(90.0f);
				SameLineIfFits(Tr("editor.remove-delete", "Remove (Delete)"), false);
				if (ImGui::Button(TrId("editor.remove-delete", "Remove (Delete)").c_str()))
					editorDeleteSelection();
				ImGui::TextWrapped("%s", Tr("editor.click-or-drag-a-box-to-select-as-in-the-game-move-the", "Click or drag a box to select, as in the game. Move: the selection follows the cursor; a left click puts it down, a right click puts it back.").c_str());
				editorProperties();
			}
			else {
			static const int classes[] = { Tags::GAMEOBJCLASS_BUILDING, Tags::GAMEOBJCLASS_CHARACTER, Tags::GAMEOBJCLASS_CONTAINER,
				Tags::GAMEOBJCLASS_PROP, Tags::GAMEOBJCLASS_MARKER };
			const std::string classTexts[] = { Tr("editor.buildings", "Buildings"), Tr("editor.characters", "Characters"), Tr("editor.containers", "Containers (trees, ...)"), Tr("editor.props", "Props"), Tr("editor.markers", "Markers") };
			const char* const classNames[] = { classTexts[0].c_str(), classTexts[1].c_str(), classTexts[2].c_str(), classTexts[3].c_str(), classTexts[4].c_str() };
			int ci = (int)(std::find(std::begin(classes), std::end(classes), ed.placeClass) - std::begin(classes));
			if (ImGui::Combo(TrId("editor.class", "Class").c_str(), &ci, classNames, (int)std::size(classNames))) {
				ed.placeClass = classes[ci];
				ed.placeType = -1;
			}
			// the players, for the new object's owner
			std::vector<std::pair<uint32_t, std::string>> players;
			if (ClientGameObject* level = client->getLevel())
				for (const auto& [type, children] : level->children)
					for (CommonGameObject* child : children)
						if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER)
							players.emplace_back(child->id, std::to_string(child->id) + " " + child->blueprint->name);
			if (!players.empty() && std::none_of(players.begin(), players.end(), [&](const auto& p) { return p.first == ed.placePlayer; }))
				ed.placePlayer = players.size() > 1 ? players[1].first : players[0].first;
			std::string current;
			for (const auto& p : players)
				if (p.first == ed.placePlayer)
					current = p.second;
			if (ImGui::BeginCombo(TrId("editor.player", "Player").c_str(), current.c_str())) {
				for (const auto& p : players)
					if (ImGui::Selectable(p.second.c_str(), p.first == ed.placePlayer))
						ed.placePlayer = p.first;
				ImGui::EndCombo();
			}
			ImGui::SliderAngle(TrId("editor.facing", "Facing").c_str(), &ed.placeYaw, -180.0f, 180.0f, Tr("editor.degrees", "{value} deg", { { "value", "%.0f" } }).c_str());
			ImGui::InputText(TrId("editor.filter", "Filter").c_str(), ed.filter, sizeof(ed.filter));
			auto& list = client->gameSet->objBlueprints[ed.placeClass];
			if (ImGui::BeginListBox("##types", ImVec2(-1, 220))) {
				for (size_t i = 0; i < list.size(); i++) {
					const std::string& name = list.names.getString((int)i);
					if (ed.filter[0] && !ContainsNoCase(name, ed.filter))
						continue;
					if (ImGui::Selectable(name.c_str(), (int)i == ed.placeType))
						ed.placeType = (int)i;
				}
				ImGui::EndListBox();
			}
			ImGui::TextWrapped("%s", Tr("editor.click-the-ground-to-place-one-select-objects-and-press", "Click the ground to place one. Select objects and press Delete to remove them.").c_str());
			}
		}
		ImGui::Separator();
		editorLatitude();
		editorClimate();
		EditorTides(*this);
		ImGui::Separator();
		ImGui::InputText(TrId("editor.map-name", "Map name").c_str(), ed.saveName, sizeof(ed.saveName));
		if (ImGui::Button(TrId("editor.undo-ctrl-z", "Undo (Ctrl+Z)").c_str()))
			editorUndo();
		SameLineIfFits(Tr("editor.redo-ctrl-y", "Redo (Ctrl+Y)"), false);
		if (ImGui::Button(TrId("editor.redo-ctrl-y", "Redo (Ctrl+Y)").c_str()))
			editorRedo();
		{
			const std::string steps = Tr("editor.steps", "{undo} / {redo} steps", { { "undo", std::to_string(ed.undo.size()) }, { "redo", std::to_string(ed.redo.size()) } });
			SameLineIfFits(steps, false);
			ImGui::TextDisabled("%s", steps.c_str());
		}
		if (ImGui::Button(TrId("editor.save-map", "Save map").c_str()))
			editorSave(ed.saveName);
		SameLineIfFits(Tr("editor.save-and-play", "Save and play"), false);
		// the saved level started as a game
		if (ImGui::Button(TrId("editor.save-and-play", "Save and play").c_str())) {
			if (editorSave(ed.saveName)) {
				leaveAction = "start";
				leaveArg = std::string(ed.saveName) + (g_settings.value("editorSaveFormat", std::string()) == "original" ? ".lvl" : ".wkbai");
			}
		}
		SameLineIfFits(Tr("editor.check", "Check"), false);
		if (ImGui::Button(TrId("editor.check", "Check").c_str()))
			ed.warnings = editorCheck();
		// a new map from this one: its size, sky and texture database, nothing else
		if (ImGui::Button(TrId("editor.new-blank-map-open", "New blank map...").c_str()))
			ImGui::OpenPopup(TrId("editor.new-blank-map", "New blank map").c_str());
		if (ImGui::BeginPopupModal(TrId("editor.new-blank-map", "New blank map").c_str(), nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
			ImGui::TextWrapped("%s", Tr("editor.flat-ground-of-one-texture-the-textures-modes-no-lakes-and", "Flat ground of one texture (the Textures mode's), no lakes, and no objects but the players. The map keeps its size, sky and textures. Undo can't bring the old map back; it stays as it was saved.").c_str());
			if (ImGui::Button(TrId("editor.make-it-blank", "Make it blank").c_str())) {
				editorBlankMap();
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button(TrId("editor.cancel", "Cancel").c_str()))
				ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
		}
		// the map and level packed for the original game
		SameLineIfFits(Tr("editor.export-for-the-original-open", "Export for the original..."), false);
		if (ImGui::Button(TrId("editor.export-for-the-original-open", "Export for the original...").c_str())) {
			ed.builtinLevels.clear();
			std::unique_ptr<std::vector<std::string>> files(ListFiles("Save_Games"));
			if (files)
				for (const std::string& f : *files)
					if (f.size() > 13 && std::isdigit((unsigned char)f[0]) && f.compare(1, 8, " Player ") == 0 && f.compare(f.size() - 4, 4, ".lvl") == 0)
						ed.builtinLevels.push_back(f);
			std::sort(ed.builtinLevels.begin(), ed.builtinLevels.end());
			ImGui::OpenPopup(TrId("editor.export-for-the-original-game", "Export for the original game").c_str());
		}
		if (ImGui::BeginPopupModal(TrId("editor.export-for-the-original-game", "Export for the original game").c_str(), nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
			ImGui::TextWrapped("%s", Tr("editor.export-about", "The original reads maps only from .bcp archives in its folder, and its Skirmish screen lists only its own levels. The export writes \"{name}.bcp\" (the map) and \"{name}.sav\" (the level, for Load Game) to {folder}.", { { "name", ed.saveName }, { "folder", "saved\\Export" } }).c_str());
			const std::string current = ed.exportReplace > 0 && ed.exportReplace <= (int)ed.builtinLevels.size() ? ed.builtinLevels[ed.exportReplace - 1] : Tr("editor.none-load-game-only", "None (Load Game only)");
			if (ImGui::BeginCombo(TrId("editor.also-replace-in-skirmish", "Also replace in Skirmish").c_str(), current.c_str())) {
				if (ImGui::Selectable(TrId("editor.none-load-game-only", "None (Load Game only)").c_str(), ed.exportReplace == 0))
					ed.exportReplace = 0;
				for (size_t i = 0; i < ed.builtinLevels.size(); i++)
					if (ImGui::Selectable(ed.builtinLevels[i].c_str(), ed.exportReplace == (int)i + 1))
						ed.exportReplace = (int)i + 1;
				ImGui::EndCombo();
			}
			ImGui::TextWrapped("%s", Tr("editor.a-replaced-level-shows-under-its-own-name-in-the-originals", "A replaced level shows under its own name in the original's Skirmish list until the .bcp is removed. Take one with the same number of players.").c_str());
			if (ImGui::Button(TrId("editor.export", "Export").c_str())) {
				editorExport(ed.saveName, ed.exportReplace > 0 && ed.exportReplace <= (int)ed.builtinLevels.size() ? ed.builtinLevels[ed.exportReplace - 1] : std::string());
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button(TrId("editor.cancel", "Cancel").c_str()))
				ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
		}
		// a new map of another size: written, saved under the map name, and opened in the editor
		SameLineIfFits(Tr("editor.new-map-of-another-size-open", "New map of another size..."), false);
		if (ImGui::Button(TrId("editor.new-map-of-another-size-open", "New map of another size...").c_str()))
			ImGui::OpenPopup(TrId("editor.new-map-of-another-size", "New map of another size").c_str());
		if (ImGui::BeginPopupModal(TrId("editor.new-map-of-another-size", "New map of another size").c_str(), nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
			if (client->terrain && !ed.newSizeSet) {
				const auto [w, h] = client->terrain->getNumPlayableTiles();
				ed.newWidth = w;
				ed.newHeight = h;
				ed.newSizeSet = true;
			}
			ImGui::InputInt(TrId("editor.width-tiles-of-5-m", "Width (tiles of 5 m)").c_str(), &ed.newWidth, 16, 64);
			ImGui::InputInt(TrId("editor.height-tiles-of-5-m", "Height (tiles of 5 m)").c_str(), &ed.newHeight, 16, 64);
			ed.newWidth = std::clamp(ed.newWidth, 16, 1024);
			ed.newHeight = std::clamp(ed.newHeight, 16, 1024);
			ImGui::TextWrapped("%s", Tr("editor.new-size-about", "Flat ground of one texture, no lakes, and the players with their start cameras kept inside the new area. It's saved as \"{name}\" (the map name) and opened in the editor. The open map stays as it was saved.", { { "name", ed.saveName } }).c_str());
			if (ImGui::Button(TrId("editor.make-it", "Make it").c_str())) {
				editorNewMap(ed.saveName, ed.newWidth, ed.newHeight);
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button(TrId("editor.cancel", "Cancel").c_str()))
				ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
		}
		for (const std::string& w : ed.warnings)
			{
			ImGui::PushTextWrapPos(0.0f);
			ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.3f, 1.0f), "%s", w.c_str());
			ImGui::PopTextWrapPos();
		}
		if (!ed.status.empty())
			ImGui::TextWrapped("%s", ed.status.c_str());
	}
	ImGui::End();
	if (!open)
		editorOn = false;
}

// "New blank map": the heights flat, every tile the chosen texture (turned 0, no flips), no
// lakes, and every object removed but the players (their start cameras and resources stay), on
// the client and the server. The size, the sky and the texture database are the open map's.
void ClientInterface::editorBlankMap()
{
	if (!editor)
		editor = std::make_shared<EditorState>();
	if (!client->terrain)
		return;
	EditorState& ed = *editor;
	Terrain* trn = client->terrain;
	std::string group = ed.paintGroup;
	int id = ed.paintId;
	// no texture chosen: a plain grass group's first texture (GRASS..., not a blend), else any grass, else the first
	if (!FindTexture(trn, group, id))
		for (int pass = 0; pass < 3 && !FindTexture(trn, group, id); pass++)
			for (const auto& [name, g] : trn->texDb.groups)
				if (g && !g->textures.empty() && (pass == 2 || (pass == 1 && name.find("GRASS") != std::string::npos)
					|| (name.rfind("GRASS", 0) == 0 && name.find('-') == std::string::npos))) {
					group = name;
					id = g->textures.begin()->first;
					break;
				}
	const uint8_t flatHeight = 20;
	auto blank = [&](Terrain* t, TerrainTexture* tex) {
		std::fill(t->vertices.begin(), t->vertices.end(), flatHeight);
		t->heightFraction.clear();
		for (int i = 0; i < t->width * t->height; i++) {
			if (tex)
				t->tiles[i].texture = tex;
			t->tiles[i].rot = 0;
			t->tiles[i].xflip = 0;
			t->tiles[i].zflip = 0;
		}
	};
	blank(trn, FindTexture(trn, group, id));
	size_t removed = 0;
	withServer([&](Server& server) {
		if (server.terrain && server.terrain != trn)
			blank(server.terrain, FindTexture(server.terrain, group, id));
		ResetTileTerrainTypes(server);
		std::vector<ServerGameObject*> gone;
		if (ServerGameObject* level = server.getLevel())
			for (const auto& [type, children] : level->children)
				for (CommonGameObject* child : children) {
					if (child->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER) {
						gone.push_back((ServerGameObject*)child);
						continue;
					}
					for (const auto& [subType, subs] : child->children)
						for (CommonGameObject* sub : subs)
							gone.push_back((ServerGameObject*)sub);
				}
		for (ServerGameObject* obj : gone)
			server.deleteObject(obj);
		removed = gone.size();
	});
	ed.undo.clear();
	ed.zoneId = 0;
	setLakes({}, {});
	rebuildTerrainRenderer(false);
	rebuildTerrainRenderer(true);
	// the HUD's minimap drawn again from the blank ground (as the save writes it into the BCM)
	const std::vector<uint8_t> rgb = trn->drawMinimap();
	trn->minimapWidth = trn->minimapHeight = 128;
	trn->minimapRGBA.resize(128 * 128 * 4);
	for (size_t i = 0; i < 128 * 128; i++) {
		for (int c = 0; c < 3; c++)
			trn->minimapRGBA[i * 4 + c] = rgb[i * 3 + c];
		trn->minimapRGBA[i * 4 + 3] = 255;
	}
	minimapTerrain = nullptr;
	ed.status = TrN("editor.blank-made", "Blank map: {n} object removed, the ground flat with {texture}. Save it under a new name.", "Blank map: {n} objects removed, the ground flat with {texture}. Save it under a new name.", removed, { { "texture", group + " " + std::to_string(id) } });
	printf("EDITORBLANK %s\n", ed.status.c_str());
}

// an object the server still has (one removed this frame is only marked, and goes at its end)
static ServerGameObject* FindLive(Server& server, uint32_t id)
{
	ServerGameObject* obj = server.findObject(id);
	return obj && !obj->deleted ? obj : nullptr;
}

ClientInterface::EditorState::Props ClientInterface::EditorState::readProps(ServerGameObject* obj)
{
	Props p;
	p.id = obj->id;
	p.parent = obj->parent ? obj->parent->id : 0;
	p.name = obj->name;
	p.items = obj->items;
	return p;
}

// an object's name, owner and items set to the ones kept (an item it has now but didn't then
// goes)
void ClientInterface::EditorState::applyProps(Server& server, ServerGameObject* obj, const Props& p) const
{
	if (obj->name != p.name)
		obj->setName(p.name);
	if (ServerGameObject* parent = FindLive(server, resolve(p.parent)); parent && obj->parent && parent != obj->parent)
		obj->setParent(parent);
	std::vector<int> gone;
	for (const auto& [item, value] : obj->items)
		if (!p.items.count(item))
			gone.push_back(item);
	for (int item : gone) {
		obj->setItem(item, 0.0f);
		obj->items.erase(item);
	}
	for (const auto& [item, value] : p.items)
		obj->setItem(item, value);
}

// A new map of another size: the open level is made blank (no objects but the players), its
// terrain written again at the new size (flat, its one texture, no lakes) under the name, the
// players' start cameras kept inside the new area, and the level saved with that map. It is then
// opened in the editor (the client's and the server's terrain can't change size in place).
bool ClientInterface::editorNewMap(const std::string& name, int width, int height)
{
	if (!editor)
		editor = std::make_shared<EditorState>();
	EditorState& ed = *editor;
	if (name.empty() || name.find_first_of("\\/:*?\"<>|") != std::string::npos) {
		ed.status = Tr("editor.not-a-valid-name", "Not a valid name");
		return false;
	}
	editorBlankMap();
	bool ok = false;
	withServer([&](Server& server) {
		Terrain* trn = server.terrain;
		if (!trn || !trn->tiles)
			return;
		const std::string bcm = "Maps\\" + name + "\\" + name + ".bcm";
		const auto saved = g_userPath / "saved";
		ok = trn->writeBlankBCM(saved / PathFromUtf8(portablePath(bcm)), width, height, trn->tiles[0].texture, trn->vertices.size() ? trn->vertices[0] : (uint8_t)20);
		// the map's texture translation, under the new name
		const std::string oldLttt = trn->texDb.getLTTTPath(server.mapFile);
		if (ok && FileExists(oldLttt.c_str())) {
			char* data; int size;
			LoadFile(oldLttt.c_str(), &data, &size);
			const auto to = saved / PathFromUtf8(portablePath(trn->texDb.getLTTTPath(bcm)));
			std::error_code ec;
			std::filesystem::create_directories(to.parent_path(), ec);
			ok = WriteFileWhole(to, data, (size_t)size);
			free(data);
		}
		if (!ok)
			return;
		// the start cameras inside the new area
		const float maxX = 5.0f * width, maxZ = 5.0f * height;
		if (ServerGameObject* level = server.getLevel())
			for (const auto& [type, children] : level->children)
				for (CommonGameObject* child : children)
					if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER) {
						Vector3& cam = ((ServerGameObject*)child)->playerStartCameraPosition;
						cam.x = std::clamp(cam.x, 0.0f, maxX);
						cam.z = std::clamp(cam.z, 0.0f, maxZ);
					}
		server.mapFile = bcm;
		server.savingLevel = true;
		ok = server.saveGame(PathToUtf8(saved / "Save_Games" / PathFromUtf8(name + ".lvl")).c_str());
		server.savingLevel = false;
	});
	if (!ok) {
		ed.status = Tr("editor.making-the-new-map-failed", "Making the new map failed");
		return false;
	}
	ed.status = Tr("editor.new-map-made", "New map {name}: {width} x {height} tiles, opening it", { { "name", name }, { "width", std::to_string(width) }, { "height", std::to_string(height) } });
	printf("EDITORNEWMAP %s\n", ed.status.c_str());
	leaveAction = "edit";
	leaveArg = name + ".lvl";
	return true;
}

void ClientInterface::editorUndo() { editorStep(false); }
void ClientInterface::editorRedo() { editorStep(true); }

void ClientInterface::editorGrab()
{
	if (!editor)
		return;
	EditorState& ed = *editor;
	std::vector<uint32_t> ids;
	for (const auto& ref : selection)
		if (ClientGameObject* obj = ref.get())
			ids.push_back(obj->id);
	ed.grabStart.clear();
	withServer([&](Server& server) {
		for (uint32_t id : ids)
			if (ServerGameObject* obj = FindLive(server, id))
				ed.grabStart.push_back({ id, obj->position, obj->orientation });
	});
	if (ed.grabStart.empty()) {
		ed.status = Tr("editor.select-objects-first", "Select objects first");
		return;
	}
	ed.grabbing = true;
	ed.grabFrom = Vector3(0, 0, 0);
	// from where the grab began: the selection's centre, so the objects stay under the cursor
	for (const auto& m : ed.grabStart)
		ed.grabFrom += m.position;
	ed.grabFrom = ed.grabFrom * (1.0f / ed.grabStart.size());
	ed.status = Tr("editor.moving-left-click-to-put-them-down-right-click-to-cancel", "Moving: left click to put them down, right click to cancel");
}

void ClientInterface::editorTurn(float degrees)
{
	if (!editor)
		return;
	EditorState& ed = *editor;
	std::vector<uint32_t> ids;
	for (const auto& ref : selection)
		if (ClientGameObject* obj = ref.get())
			ids.push_back(obj->id);
	EditorState::Undo u;
	withServer([&](Server& server) {
		for (uint32_t id : ids)
			if (ServerGameObject* obj = FindLive(server, id)) {
				u.moved.push_back({ id, obj->position, obj->orientation });
				obj->setOrientation(Vector3(obj->orientation.x, obj->orientation.y + degrees * 3.14159265f / 180.0f, obj->orientation.z));
			}
	});
	if (u.moved.empty()) {
		ed.status = Tr("editor.select-objects-first", "Select objects first");
		return;
	}
	ed.status = TrN("editor.turned", "Turned {n} object", "Turned {n} objects", u.moved.size());
	ed.pushUndo(std::move(u));
}

// the selection removed on the server; undo places each again (its type, owner, place and
// facing, not its items or orders)
void ClientInterface::editorDeleteSelection()
{
	if (!editor)
		editor = std::make_shared<EditorState>();
	EditorState& ed = *editor;
	std::vector<uint32_t> ids;
	for (const auto& ref : selection)
		if (ClientGameObject* obj = ref.get())
			ids.push_back(obj->id);
	EditorState::Undo u;
	withServer([&](Server& server) {
		for (uint32_t id : ids)
			if (ServerGameObject* obj = FindLive(server, id); obj && obj->parent && obj->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER) {
				u.removed.push_back({ obj->blueprint, id, obj->parent->id, obj->position, obj->orientation });
				server.deleteObject(obj);
			}
	});
	if (u.removed.empty())
		return;
	ed.status = TrN("editor.removed", "Removed {n} object", "Removed {n} objects", u.removed.size());
	ed.pushUndo(std::move(u));
}

void ClientInterface::editorScripts()
{
	if (!editor || !client->gameSet) // (the first frames of a game, before its game set came)
		return;
	EditorState& ed = *editor;
	// the level's game set file: its scripts (a mission's file holds its triggers). Saved with the
	// level; the game set in use is the one loaded with it
	std::string gameSetFile;
	withServer([&](Server& server) { gameSetFile = server.gameSetFile; });
	if (!ed.gameSetRead) {
		ed.gameSetRead = true;
		snprintf(ed.gameSetBuf, sizeof(ed.gameSetBuf), "%s", gameSetFile.c_str());
	}
	ImGui::TextWrapped("%s", Tr("editor.a-levels-scripts-are-its-game-set-file-a-missions-file", "A level's scripts are its game set file: a mission's file holds its triggers, which find the level's objects through aliases.").c_str());
	ImGui::SetNextItemWidth(200);
	ImGui::InputText(TrId("editor.game-set-file", "Game set file").c_str(), ed.gameSetBuf, sizeof(ed.gameSetBuf));
	if (gameSetFile != ed.gameSetBuf && ImGui::Button(TrId("editor.use-for-the-saved-level", "Use for the saved level").c_str())) {
		const std::string file = ed.gameSetBuf;
		withServer([&](Server& server) { server.gameSetFile = file; });
		ed.status = Tr("editor.game-set-file-set", "The level is saved with {file}; it takes effect when the level is loaded", { { "file", file } });
	}

	// the aliases the game set declares, each with its objects
	const auto& names = client->gameSet->aliases.names;
	std::map<int, std::vector<uint32_t>> members;
	withServer([&](Server& server) {
		for (const auto& [alias, set] : server.aliases)
			for (const auto& ref : set)
				if (FindLive(server, ref.objid))
					members[alias].push_back(ref.objid);
	});
	ImGui::Separator();
	ImGui::TextUnformatted(Tr("editor.aliases", "Aliases ({n} declared by the game set)", { { "n", std::to_string(names.size()) } }).c_str());
	ImGui::InputText(TrId("editor.alias-filter", "Alias filter").c_str(), ed.aliasFilter, sizeof(ed.aliasFilter));
	if (ImGui::BeginListBox("##aliases", ImVec2(-1, 200))) {
		for (size_t i = 0; i < names.size(); i++) {
			const std::string& name = names.getString((int)i);
			if (ed.aliasFilter[0] && !ContainsNoCase(name, ed.aliasFilter))
				continue;
			const auto m = members.find((int)i);
			const std::string label = name + " (" + std::to_string(m != members.end() ? m->second.size() : 0) + ")";
			if (ImGui::Selectable(label.c_str(), (int)i == ed.alias))
				ed.alias = (int)i;
		}
		ImGui::EndListBox();
	}
	if (ed.alias < 0 || ed.alias >= (int)names.size()) {
		ImGui::TextWrapped("%s", Tr("editor.choose-an-alias-to-put-the-selected-objects-in-it", "Choose an alias to put the selected objects in it.").c_str());
		return;
	}
	const int alias = ed.alias;
	const std::vector<uint32_t> before = members[alias];
	std::vector<uint32_t> chosen;
	for (const auto& ref : selection)
		if (ClientGameObject* obj = ref.get())
			chosen.push_back(obj->id);
	// a change to the alias, its members before it kept for undo
	auto change = [&](const std::string& done, auto&& f) {
		EditorState::Undo u;
		u.aliasMembers.emplace_back(alias, before);
		withServer([&](Server& server) { f(server); });
		ed.pushUndo(std::move(u));
		ed.status = done;
	};
	ImGui::TextWrapped("%s", TrN("editor.alias-objects", "{alias}: {n} object; {chosen} selected", "{alias}: {n} objects; {chosen} selected", before.size(), { { "alias", names.getString(alias) }, { "chosen", std::to_string(chosen.size()) } }).c_str());
	if (ImGui::Button(TrId("editor.add-the-selection", "Add the selection").c_str()) && !chosen.empty())
		change(Tr("editor.alias-added", "Selection added to \"{alias}\"", { { "alias", names.getString(alias) } }), [&](Server& server) {
			for (uint32_t id : chosen)
				if (ServerGameObject* obj = FindLive(server, id))
					server.assignAlias(alias, obj);
		});
	SameLineIfFits(Tr("editor.take-the-selection-out", "Take the selection out"), false);
	if (ImGui::Button(TrId("editor.take-the-selection-out", "Take the selection out").c_str()) && !chosen.empty())
		change(Tr("editor.alias-taken-out", "Selection taken out of \"{alias}\"", { { "alias", names.getString(alias) } }), [&](Server& server) {
			for (uint32_t id : chosen)
				if (ServerGameObject* obj = FindLive(server, id))
					server.unassignAlias(alias, obj);
		});
	if (ImGui::Button(TrId("editor.select-its-objects", "Select its objects").c_str())) {
		selection.clear();
		for (uint32_t id : before)
			if (ClientGameObject* obj = client->findObject(id))
				selection.insert(obj);
	}
	SameLineIfFits(Tr("editor.empty-it", "Empty it"), false);
	if (ImGui::Button(TrId("editor.empty-it", "Empty it").c_str()) && !before.empty())
		change(Tr("editor.alias-emptied", "Emptied \"{alias}\"", { { "alias", names.getString(alias) } }), [&](Server& server) { server.clearAlias(alias); });
}

void ClientInterface::editorProperties()
{
	if (!editor || selection.size() != 1)
		return;
	EditorState& ed = *editor;
	ClientGameObject* sel = selection.begin()->get();
	if (!sel)
		return;
	const uint32_t id = sel->id;
	EditorState::Props cur;
	std::string typeName;
	std::vector<std::pair<uint32_t, std::string>> players;
	bool found = false;
	withServer([&](Server& server) {
		ServerGameObject* obj = FindLive(server, id);
		if (!obj)
			return;
		found = true;
		cur = EditorState::readProps(obj);
		typeName = obj->blueprint->name;
		if (ServerGameObject* level = server.getLevel())
			for (const auto& [type, children] : level->children)
				for (CommonGameObject* child : children)
					if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER)
						players.emplace_back(child->id, std::to_string(child->id) + " " + child->blueprint->name);
	});
	if (!found)
		return;
	const auto& itemNames = client->gameSet->items.names;
	// each edit applies at once; a field keeps the state from when it was entered, and its
	// undo step goes in when it's left
	auto change = [&](auto&& f) {
		withServer([&](Server& server) {
			if (ServerGameObject* obj = FindLive(server, id))
				f(server, obj);
		});
	};
	auto began = [&] {
		if (ImGui::IsItemActivated())
			ed.editStart = cur;
	};
	auto ended = [&] {
		if (ImGui::IsItemDeactivatedAfterEdit()) {
			EditorState::Undo u;
			u.props.push_back(ed.editStart);
			ed.pushUndo(std::move(u));
		}
	};
	auto undoNow = [&] {
		EditorState::Undo u;
		u.props.push_back(cur);
		ed.pushUndo(std::move(u));
	};

	ImGui::Separator();
	ImGui::Text("%u %s", id, typeName.c_str());
	if (ed.nameOf != id) {
		ed.nameOf = id;
		snprintf(ed.nameBuf, sizeof(ed.nameBuf), "%s", cur.name.c_str());
	}
	if (ImGui::InputText(TrId("editor.name", "Name").c_str(), ed.nameBuf, sizeof(ed.nameBuf))) {
		const std::string name = ed.nameBuf;
		change([&](Server&, ServerGameObject* obj) { obj->setName(name); });
	}
	began();
	ended();
	std::string owner;
	for (const auto& p : players)
		if (p.first == cur.parent)
			owner = p.second;
	if (!owner.empty() && ImGui::BeginCombo(TrId("editor.owner", "Owner").c_str(), owner.c_str())) {
		for (const auto& p : players)
			if (ImGui::Selectable(p.second.c_str(), p.first == cur.parent) && p.first != cur.parent) {
				undoNow();
				const uint32_t to = p.first;
				change([&](Server& server, ServerGameObject* obj) {
					if (ServerGameObject* player = FindLive(server, to))
						obj->setParent(player);
				});
			}
		ImGui::EndCombo();
	}
	ImGui::TextUnformatted(Tr("editor.items", "Items ({n})", { { "n", std::to_string(cur.items.size()) } }).c_str());
	int removeItem = -1;
	for (const auto& [item, value] : cur.items) {
		ImGui::PushID(item);
		float v = value;
		if (ImGui::SmallButton("x"))
			removeItem = item;
		ImGui::SameLine();
		if (ImGui::InputFloat(itemNames.getString(item).c_str(), &v, 0.0f, 0.0f, "%.2f")) {
			const int it = item;
			change([&](Server&, ServerGameObject* obj) { obj->setItem(it, v); });
		}
		began();
		ended();
		ImGui::PopID();
	}
	if (removeItem >= 0) {
		undoNow();
		change([&](Server&, ServerGameObject* obj) {
			obj->setItem(removeItem, 0.0f);
			obj->items.erase(removeItem);
		});
	}
	// a new item, from the game set's list (with a filter), set to 1
	ImGui::SetNextItemWidth(150);
	ImGui::InputText(TrId("editor.item-filter", "Item filter").c_str(), ed.itemFilter, sizeof(ed.itemFilter));
	const std::string addName = ed.addItem >= 0 ? itemNames.getString(ed.addItem) : std::string();
	ImGui::SetNextItemWidth(150);
	if (ImGui::BeginCombo(TrId("editor.new-item", "New item").c_str(), addName.c_str())) {
		for (size_t i = 0; i < itemNames.size(); i++) {
			const std::string& name = itemNames.getString((int)i);
			if ((ed.itemFilter[0] && !ContainsNoCase(name, ed.itemFilter)) || cur.items.count((int)i))
				continue;
			if (ImGui::Selectable(name.c_str(), (int)i == ed.addItem))
				ed.addItem = (int)i;
		}
		ImGui::EndCombo();
	}
	SameLineIfFits(Tr("editor.add", "Add"), false);
	if (ImGui::Button(TrId("editor.add", "Add").c_str()) && ed.addItem >= 0 && !cur.items.count(ed.addItem)) {
		undoNow();
		const int it = ed.addItem;
		change([&](Server&, ServerGameObject* obj) { obj->setItem(it, 1.0f); });
	}
}

void ClientInterface::editorStep(bool redoing)
{
	if (!editor)
		return;
	EditorState& ed = *editor;
	auto& from = redoing ? ed.redo : ed.undo;
	auto& to = redoing ? ed.undo : ed.redo;
	if (from.empty() || ed.grabbing)
		return;
	EditorState::Undo u = std::move(from.back());
	from.pop_back();
	// the state this step replaces, for the other list
	EditorState::Undo back;
	std::string what;
	if (!u.heights.empty() && client->terrain)
	{
		back.heights.assign(client->terrain->vertices.begin(), client->terrain->vertices.end());
		back.fractions = client->terrain->heightFraction;
	}
	else if (u.hasLakes && client->terrain) {
		back.hasLakes = true;
		back.lakes = client->terrain->lakes;
		back.lakeBits = client->terrain->lakeExtraBits;
	}
	else if (u.hasRegions) {
		back.hasRegions = true;
		back.regions = std::make_shared<MapRegions>(chronicle.regions);
	}
	else if (u.hasDesign && client->terrain) {
		back.hasDesign = true;
		if (client->terrain->waterDesign)
			back.design = std::make_shared<WaterDesign>(*client->terrain->waterDesign);
	}
	else if (!u.tiles.empty() && client->terrain) {
		Terrain* trn = client->terrain;
		for (int i = 0; i < trn->width * trn->height; i++)
			back.tiles.push_back({ trn->tiles[i].texture, (uint8_t)trn->tiles[i].rot, (uint8_t)trn->tiles[i].xflip, (uint8_t)trn->tiles[i].zflip });
	}
	if (!u.placed.empty() || !u.removed.empty() || !u.moved.empty() || !u.props.empty() || !u.aliasMembers.empty()) {
		withServer([&](Server& server) {
			// an alias's members: as they were
			for (const auto& [alias, ids] : u.aliasMembers) {
				std::vector<uint32_t> now;
				for (const auto& ref : server.aliases[alias])
					now.push_back(ref.objid);
				back.aliasMembers.emplace_back(alias, std::move(now));
				server.clearAlias(alias);
				for (uint32_t id : ids)
					if (ServerGameObject* obj = FindLive(server, ed.resolve(id)))
						server.assignAlias(alias, obj);
			}
			// name, owner, items: as they were
			for (const auto& p : u.props)
				if (ServerGameObject* obj = FindLive(server, ed.resolve(p.id))) {
					back.props.push_back(EditorState::readProps(obj));
					back.props.back().id = p.id;
					ed.applyProps(server, obj, p);
				}
			// placed: removed again
			for (uint32_t pid : u.placed)
				if (ServerGameObject* obj = FindLive(server, ed.resolve(pid)); obj && obj->parent) {
					back.removed.push_back({ obj->blueprint, obj->id, obj->parent->id, obj->position, obj->orientation });
					server.deleteObject(obj);
				}
			// removed: placed again (a new id, which steps naming the old one follow)
			for (const auto& r : u.removed)
				if (ServerGameObject* parent = FindLive(server, ed.resolve(r.parent)))
					if (ServerGameObject* obj = server.spawnObject(r.type, parent, r.position, r.orientation)) {
						if (obj->id != r.id)
							ed.respawned[r.id] = obj->id;
						back.placed.push_back(obj->id);
					}
			// moved or turned: back where it was
			for (const auto& m : u.moved)
				if (ServerGameObject* obj = FindLive(server, ed.resolve(m.id))) {
					back.moved.push_back({ obj->id, obj->position, obj->orientation });
					obj->setPosition(m.position);
					obj->setOrientation(m.orientation);
				}
		});
		what = !u.aliasMembers.empty() ? Tr("editor.step.alias", "an alias's objects") : !u.props.empty() ? Tr("editor.step.props", "an object's properties")
			: !u.moved.empty() ? Tr("editor.step.moved", "objects moved or turned") : !u.placed.empty() ? Tr("editor.step.placed", "objects placed") : Tr("editor.step.removed", "objects removed");
	}
	to.push_back(std::move(back));
	if (to.size() > EditorState::MAX_UNDO)
		to.erase(to.begin());
	auto done = [&](const std::string& step) {
		return redoing ? Tr("editor.redone", "Redone: {step}", { { "step", step } }) : Tr("editor.undone", "Undone: {step}", { { "step", step } });
	};
	if (!what.empty()) {
		ed.status = done(what);
		return;
	}
	if (!u.heights.empty() && client->terrain && u.heights.size() == client->terrain->vertices.size()) {
		std::copy(u.heights.begin(), u.heights.end(), client->terrain->vertices.begin());
		client->terrain->heightFraction = u.fractions;
		withServer([&](Server& server) {
			if (server.terrain && server.terrain->vertices.size() == u.heights.size()) {
				std::copy(u.heights.begin(), u.heights.end(), server.terrain->vertices.begin());
				server.terrain->heightFraction = u.fractions;
			}
			// the objects on the ground as it was
			NNSearch search;
			const auto area = server.terrain->getPlayableArea();
			search.start(&server, Vector3(area.first / 2, 0, area.second / 2), std::max(area.first, area.second));
			while (ServerGameObject* obj = (ServerGameObject*)search.next())
				obj->setPosition(Vector3(obj->position.x, server.terrain->getHeight(obj->position.x, obj->position.z), obj->position.z));
		});
		rebuildTerrainRenderer();
		if (!client->terrain->lakes.empty())
			setLakes(client->terrain->lakes, client->terrain->lakeExtraBits);
		ed.status = done(Tr("editor.step.stroke", "a brush stroke"));
	}
	else if (u.hasLakes && client->terrain) {
		setLakes(u.lakes, u.lakeBits);
		ed.status = done(Tr("editor.step.lake", "a lake change"));
	}
	else if (u.hasRegions && u.regions) {
		chronicle.regions = *u.regions;
		ed.status = done(Tr("editor.step.region", "a region change"));
	}
	else if (u.hasDesign && client->terrain) {
		client->terrain->waterDesign = u.design ? std::make_shared<WaterDesign>(*u.design) : nullptr;
		applyWaterDesign();
		ed.status = done(Tr("editor.step.water-design", "a water design change"));
	}
	else if (!u.tiles.empty() && client->terrain && u.tiles.size() == (size_t)client->terrain->width * client->terrain->height) {
		Terrain* trn = client->terrain;
		for (size_t i = 0; i < u.tiles.size(); i++) {
			trn->tiles[i].texture = u.tiles[i].texture;
			trn->tiles[i].rot = u.tiles[i].rot;
			trn->tiles[i].xflip = u.tiles[i].xflip;
			trn->tiles[i].zflip = u.tiles[i].zflip;
		}
		withServer([&](Server& server) {
			Terrain* st = server.terrain;
			if (!st || st == trn || (size_t)st->width * st->height != u.tiles.size())
				return;
			for (size_t i = 0; i < u.tiles.size(); i++) {
				TerrainTexture* tex = u.tiles[i].texture;
				if (TerrainTexture* stex = tex ? FindTexture(st, tex->grp->name, tex->id) : nullptr)
					st->tiles[i].texture = stex;
				st->tiles[i].rot = u.tiles[i].rot;
				st->tiles[i].xflip = u.tiles[i].xflip;
				st->tiles[i].zflip = u.tiles[i].zflip;
			}
			ResetTileTerrainTypes(server);
		});
		rebuildTerrainRenderer(true);
		ed.status = done(Tr("editor.step.textures", "a texture stroke"));
	}
}

std::vector<std::string> ClientInterface::editorCheck()
{
	std::vector<std::string> warnings;
	withServer([&](Server& server) {
		ServerGameObject* level = server.getLevel();
		if (!level)
			return;
		for (const auto& [type, children] : level->children)
			for (CommonGameObject* child : children) {
				ServerGameObject* player = (ServerGameObject*)child;
				// the neutral and the barbarians' (Baresark) players start empty
				if (player->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER || player->blueprint->name == "Neutral Player" || player->blueprint->name == "Baresark Player")
					continue;
				size_t objects = 0;
				for (const auto& [t, c] : player->children)
					objects += c.size();
				const std::string who = std::to_string(player->id) + " " + player->blueprint->name;
				if (player->playerStartCameraPosition == Vector3(0, 0, 0))
					warnings.push_back(Tr("editor.check.no-camera", "{player}: no start camera (the player starts at the map's corner)", { { "player", who } }));
				if (objects == 0)
					warnings.push_back(Tr("editor.check.nothing", "{player}: no units or buildings", { { "player", who } }));
			}
		// reachability by land: from the first player's start, over the ground a Peasant can
		// stand on (buildings and walls left out: they open), every other player's start
		const GameObjBlueprint* peasant = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, "Peasant");
		if (!peasant || !server.terrain)
			return;
		const auto area = server.terrain->getNumPlayableTiles();
		struct Start { std::string who; int x, z; };
		std::vector<Start> starts;
		for (const auto& [type, children] : level->children)
			for (CommonGameObject* child : children) {
				ServerGameObject* player = (ServerGameObject*)child;
				if (player->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER || player->blueprint->name == "Neutral Player" || player->blueprint->name == "Baresark Player")
					continue;
				// its first building, else its first unit
				CommonGameObject* home = nullptr;
				for (const auto& [t, c] : player->children)
					for (CommonGameObject* o : c)
						if (!home || (o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && home->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING))
							home = o;
				if (!home)
					continue;
				// the nearest tile a Peasant can stand on, within 10 tiles
				const int hx = (int)(home->position.x / 5), hz = (int)(home->position.z / 5);
				int bx = -1, bz = -1;
				for (int r = 0; r <= 10 && bx < 0; r++)
					for (int dz = -r; dz <= r && bx < 0; dz++)
						for (int dx = -r; dx <= r; dx++)
							if ((std::abs(dx) == r || std::abs(dz) == r) && !MovementController::isTerrainBlocked(peasant, hx + dx, hz + dz)) {
								bx = hx + dx;
								bz = hz + dz;
								break;
							}
				if (bx >= 0)
					starts.push_back({ std::to_string(player->id) + " " + player->blueprint->name, bx, bz });
			}
		if (starts.size() < 2)
			return;
		std::vector<uint8_t> reached((size_t)area.first * area.second, 0);
		std::vector<std::pair<int, int>> open{ { starts[0].x, starts[0].z } };
		reached[(size_t)starts[0].z * area.first + starts[0].x] = 1;
		while (!open.empty()) {
			const auto [x, z] = open.back();
			open.pop_back();
			static const int dirs[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
			for (const auto& d : dirs) {
				const int nx = x + d[0], nz = z + d[1];
				if (nx < 0 || nz < 0 || nx >= area.first || nz >= area.second || reached[(size_t)nz * area.first + nx])
					continue;
				if (MovementController::isTerrainBlocked(peasant, nx, nz))
					continue;
				reached[(size_t)nz * area.first + nx] = 1;
				open.push_back({ nx, nz });
			}
		}
		for (size_t i = 1; i < starts.size(); i++)
			if (!reached[(size_t)starts[i].z * area.first + starts[i].x])
				warnings.push_back(Tr("editor.check.unreachable", "{player}: can't be reached by land from {other}", { { "player", starts[i].who }, { "other", starts[0].who } }));
	});
	if (warnings.empty())
		warnings.push_back(Tr("editor.check.fine", "No problems found"));
	return warnings;
}

// Save map: wkbai's map folder, saved\Maps\<name>.wkbai (MapFolder::SaveFromEditor: the strokes
// into heights.hand.png, painted tiles into tiles.hand.json, the objects into level.txt as
// hand-made, the water into water.json), compiled again; "editorSaveFormat": "original" saves the
// original's files instead
// The map's tides (Tide.h; map.json environment.tides): the open coast's spring range (or the
// automatic one), the time of high water, each sea region's own range; the report of what the
// spring low water does (MapWater::TideReport) on the editor's terrain; "Preview" turns the tides
// on on the server at springs and jumps to high or low water. Saved with the map (EditorTidesJson).
namespace {
	struct TideEdit {
		std::string map;           // the server's map it was read for
		bool autoRange = true;
		float range = TIDE_OPEN_RANGE, lag = 0.0f;
		bool regionOn[TIDE_REGIONS] = {};
		float regionRange[TIDE_REGIONS] = { 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f };
		bool touched = false;
		nlohmann::json report;
		bool reportDirty = true;
	};
	TideEdit g_tideEdit;
}

nlohmann::json EditorTidesJson()
{
	const TideEdit& e = g_tideEdit;
	if (!e.touched)
		return nlohmann::json(); // (null: untouched, map.json's kept as it is)
	nlohmann::json t = nlohmann::json::object();
	if (!e.autoRange)
		t["range"] = std::round(e.range * 100.0f) / 100.0f;
	if (e.lag != 0.0f)
		t["lag"] = std::round(e.lag * 100.0f) / 100.0f;
	nlohmann::json regions = nlohmann::json::array();
	for (int r = 0; r < TIDE_REGIONS; r++)
		if (e.regionOn[r])
			regions.push_back({ { "region", std::string(1, (char)('A' + r)) }, { "range", std::round(e.regionRange[r] * 100.0f) / 100.0f } });
	if (!regions.empty())
		t["regions"] = regions;
	return t;
}

static void EditorTides(ClientInterface& ci)
{
	TideEdit& e = g_tideEdit;
	auto setOnServer = [&](const char* name, float value) {
		ci.withServer([&](Server& server) { server.environment.debugSet(server, name, value); });
	};
	std::string map;
	ci.withServer([&](Server& server) { map = server.mapFile; });
	if (e.map != map) {
		e = TideEdit();
		e.map = map;
		ci.withServer([&](Server& server) {
			EnvironmentSettings s;
			for (const auto& [name, value] : MapFolder::EnvironmentDefaults(server.mapFile))
				s.apply(name, value);
			e.autoRange = s.tideRange < 0.0f;
			e.range = s.tideRange < 0.0f ? TIDE_OPEN_RANGE : s.tideRange;
			e.lag = s.tideLag;
			for (int r = 0; r < TIDE_REGIONS; r++) {
				e.regionOn[r] = s.tideRegionRange[r] >= 0.0f;
				if (e.regionOn[r])
					e.regionRange[r] = s.tideRegionRange[r];
			}
		});
	}
	if (!ImGui::CollapsingHeader(TrId("editor.tides", "Tides").c_str(), SectionFlags("tides")))
		return;
	Help::SetWindowPart("Map editor (F8)", "ui/editor/tides");
	ImGui::TextWrapped("%s", Tr("editor.the-open-sea-falls-and-rises-twice-a-game-day-with-the", "The open sea falls and rises twice a game day (with the lobby's \"Ebb and tide\"): the map's sea level is the spring high water; at spring low the sea falls by the range, at neaps by 37 % of it.").c_str());
	bool changed = false;
	changed |= ImGui::Checkbox(TrId("editor.automatic-range", "Automatic range").c_str(), &e.autoRange);
	ImGui::BeginDisabled(e.autoRange);
	ImGui::SetNextItemWidth(140);
	ImGui::SliderFloat(TrId("editor.open-coasts-spring-range", "Open coast's spring range").c_str(), &e.range, 0.0f, TIDE_MOST_RANGE, Tr("unit.metres", "%.2f m").c_str());
	changed |= ImGui::IsItemDeactivatedAfterEdit();
	ImGui::EndDisabled();
	ImGui::SetNextItemWidth(140);
	ImGui::SliderFloat(TrId("editor.time-of-high-water", "Time of high water").c_str(), &e.lag, 0.0f, 0.99f, Tr("editor.of-a-half-day", "{value} of a half day", { { "value", "%.2f" } }).c_str());
	changed |= ImGui::IsItemDeactivatedAfterEdit();
	// the water design's sea regions
	int regions = 1;
	std::vector<std::string> names = { Tr("editor.sea", "Sea") };
	ci.withServer([&](Server& server) {
		if (server.terrain && server.terrain->waterDesign) {
			regions = std::clamp((int)server.terrain->waterDesign->seas.size(), 1, TIDE_REGIONS);
			names.clear();
			for (int r = 0; r < regions; r++)
				names.push_back(server.terrain->waterDesign->seas[r].name);
		}
	});
	if (regions > 1)
		for (int r = 0; r < regions; r++) {
			ImGui::PushID(r);
			const std::string label = Tr("editor.own-range", "{region}: own range", { { "region", std::string(1, (char)('A' + r)) + " " + names[r] } }) + "###ownRange";
			changed |= ImGui::Checkbox(label.c_str(), &e.regionOn[r]);
			if (e.regionOn[r]) {
				ImGui::SameLine();
				ImGui::SetNextItemWidth(120);
				ImGui::SliderFloat("##range", &e.regionRange[r], 0.0f, TIDE_MOST_RANGE, Tr("unit.metres", "%.2f m").c_str());
				changed |= ImGui::IsItemDeactivatedAfterEdit();
			}
			ImGui::PopID();
		}
	if (changed) {
		e.touched = true;
		e.reportDirty = true;
		setOnServer("tideRange", e.autoRange ? -1.0f : e.range);
		setOnServer("tideLag", e.lag);
		for (int r = 0; r < TIDE_REGIONS; r++) {
			char n[16];
			snprintf(n, sizeof(n), "tideRange%d", r);
			setOnServer(n, e.regionOn[r] ? e.regionRange[r] : -1.0f);
		}
	}
	// the preview: springs, high or low water now
	if (ImGui::Button(TrId("editor.preview-high-water", "Preview high water").c_str())) {
		setOnServer("moonPhase", 1.0f);
		setOnServer("tides", 1.0f);
		setOnServer("hour", 12.0f + 6.0f * e.lag * 2.0f);
	}
	SameLineIfFits(Tr("editor.preview-low-water", "Preview low water"), false);
	if (ImGui::Button(TrId("editor.preview-low-water", "Preview low water").c_str())) {
		setOnServer("moonPhase", 1.0f);
		setOnServer("tides", 1.0f);
		setOnServer("hour", std::fmod(18.0f + 6.0f * e.lag * 2.0f, 24.0f));
	}
	SameLineIfFits(Tr("editor.tides-off", "Tides off"), false);
	if (ImGui::Button(TrId("editor.tides-off", "Tides off").c_str()))
		setOnServer("tides", 0.0f);
	// what the spring low water does
	if (e.reportDirty) {
		e.reportDirty = false;
		ci.withServer([&](Server& server) {
			if (!server.terrain)
				return;
			EnvironmentSettings s;
			s.tideRange = e.autoRange ? -1.0f : e.range;
			s.tideLag = e.lag;
			for (int r = 0; r < TIDE_REGIONS; r++)
				s.tideRegionRange[r] = e.regionOn[r] ? e.regionRange[r] : -1.0f;
			e.report = MapWater::TideReport(*server.terrain, s);
		});
	}
	if (!e.report.value("tidal", false))
		HintText(Tr("editor.no-open-sea-on-this-map-no-tides-lakes-and-rivers-have-none", "No open sea on this map: no tides (lakes and rivers have none)."));
	else {
		for (const auto& g : e.report["regions"])
			ImGui::TextWrapped("%s", (Tr("editor.tide-ranges", "{region}: spring range {spring} m, neaps {neap} m", { { "region", g.value("letter", "?") }, { "spring", LocalNumber(g.value("springRangeM", 0.0f), 2) }, { "neap", LocalNumber(g.value("neapRangeM", 0.0f), 2) } })
				+ (g.value("enclosed", false) ? " " + Tr("editor.enclosed", "(enclosed)") : std::string())).c_str());
		const auto& low = e.report["springLow"];
		ImGui::TextWrapped("%s", Tr("editor.spring-low", "At spring low: {flats} tiles of flats open, {dry} of sea bed dry, {boats} of boats' water lost", { { "flats", std::to_string(low.value("flatsTiles", 0)) }, { "dry", std::to_string(low.value("driesTiles", 0)) }, { "boats", std::to_string(low.value("boatWaterLostTiles", 0)) } }).c_str());
	}
}

// The map's latitude: a slider (south to north), the sun's path over the day at midsummer, at the
// equinoxes and at midwinter drawn under it with the horizon, and the day's length and the noon
// sun's height for each. Set on the server as it moves (the sun of a game with day and night or
// the seasons follows it at once); "Preview the day" turns them on while the editor is open, with
// the hour and the season to look at.
void ClientInterface::editorLatitude()
{
	EditorState& ed = *editor;
	auto setOnServer = [&](const char* name, float value) {
		withServer([&](Server& server) { server.environment.debugSet(server, name, value); });
	};
	if (!ed.latitudeRead) {
		ed.latitudeRead = true;
		withServer([&](Server& server) {
			bool set = false;
			for (const auto& [name, value] : MapFolder::EnvironmentDefaults(server.mapFile))
				if (name == "latitude")
					ed.latitude = value, set = true;
			// (an original map, or its import by name: the table's, as its games get, Climate.h)
			float lat = 0.0f;
			if (!set && OriginalMapLatitude(server.mapFile, lat))
				ed.latitude = lat;
		});
		setOnServer("latitude", ed.latitude);
	}
	if (!ImGui::CollapsingHeader(TrId("editor.sun-and-latitude", "Sun and latitude").c_str(), SectionFlags("sun")))
		return;
	Help::SetWindowPart("Map editor (F8)", "ui/editor/latitude");
	const bool north = ed.latitude >= 0.0f;
	const std::string label = LocalNumber(std::abs(ed.latitude), 1) + "\xC2\xB0 " + (north ? Tr("editor.north", "N") : Tr("editor.south", "S"));
	if (ImGui::SliderFloat(TrId("editor.latitude", "Latitude").c_str(), &ed.latitude, -75.0f, 75.0f, label.c_str(), ImGuiSliderFlags_AlwaysClamp))
		setOnServer("latitude", ed.latitude);
	SameLineIfFits(Tr("editor.britain", "Britain"), false);
	if (ImGui::SmallButton(TrId("editor.britain", "Britain").c_str())) {
		ed.latitude = MapLatitudeBritain;
		setOnServer("latitude", ed.latitude);
	}
	// a few places to start from
	const struct { std::string name; float lat; } places[] = {
		{ Tr("editor.place.equator", "Equator"), 0.0f }, { Tr("editor.place.sahara", "Sahara"), 23.0f }, { Tr("editor.place.rome", "Rome"), 41.9f }, { Tr("editor.place.central-europe", "Central Europe"), 47.0f },
		{ Tr("editor.place.london", "London"), 51.5f }, { Tr("editor.place.edinburgh", "Edinburgh"), 56.0f }, { Tr("editor.place.oslo", "Oslo"), 59.9f }, { Tr("editor.place.arctic-circle", "Arctic Circle"), 66.6f } };
	if (ImGui::BeginCombo("##places", Tr("editor.like", "Like...").c_str())) {
		for (const auto& p : places)
			if (ImGui::Selectable(p.name.c_str())) {
				ed.latitude = p.lat;
				setOnServer("latitude", ed.latitude);
			}
		ImGui::EndCombo();
	}
	ImGui::TextWrapped("%s", Tr("editor.the-suns-path-and-the-length-of-the-day-by-the-season-in", "The sun's path and the length of the day by the season, in games with day and night or the seasons. The further from the equator, the lower the sun and the longer the summer days and winter nights.").c_str());

	// the sun's height over a 24-hour day: midsummer, the equinoxes, midwinter
	const SunDay days[3] = { SunDayAt(ed.latitude, 23.4f), SunDayAt(ed.latitude, 0.0f), SunDayAt(ed.latitude, -23.4f) };
	const ImU32 colours[3] = { IM_COL32(255, 196, 64, 255), IM_COL32(140, 210, 120, 255), IM_COL32(120, 170, 255, 255) };
	const std::string names[3] = { Tr("editor.midsummer", "Midsummer"), Tr("editor.equinox", "Equinox"), Tr("editor.midwinter", "Midwinter") };
	const float w = std::max(ImGui::GetContentRegionAvail().x, 120.0f), h = 110.0f;
	const ImVec2 p0 = ImGui::GetCursorScreenPos();
	ImDrawList* dl = ImGui::GetWindowDrawList();
	auto yOf = [&](float deg) { return p0.y + h * 0.5f - deg / 90.0f * (h * 0.5f - 4.0f); };
	dl->AddRectFilled(p0, ImVec2(p0.x + w, yOf(0.0f)), IM_COL32(40, 60, 90, 120));
	dl->AddRectFilled(ImVec2(p0.x, yOf(0.0f)), ImVec2(p0.x + w, p0.y + h), IM_COL32(50, 40, 30, 120));
	dl->AddLine(ImVec2(p0.x, yOf(0.0f)), ImVec2(p0.x + w, yOf(0.0f)), IM_COL32(200, 200, 200, 160));
	for (int hr = 6; hr < 24; hr += 6) {
		const float x = p0.x + w * hr / 24.0f;
		dl->AddLine(ImVec2(x, p0.y), ImVec2(x, p0.y + h), IM_COL32(200, 200, 200, 50));
		char t[8];
		snprintf(t, sizeof(t), "%d", hr);
		dl->AddText(ImVec2(x + 2, p0.y + h - 14), IM_COL32(200, 200, 200, 140), t);
	}
	for (int k = 0; k < 3; k++)
		for (int i = 0; i < 24; i++)
			dl->AddLine(ImVec2(p0.x + w * i / 24.0f, yOf(days[k].heightDeg[i])), ImVec2(p0.x + w * (i + 1) / 24.0f, yOf(days[k].heightDeg[i + 1])), colours[k], 2.0f);
	// the preview's sun on the picture
	if (ed.sunPreview) {
		const float decl = ed.previewSeason == 1 ? 23.4f : ed.previewSeason == 3 ? -23.4f : 0.0f;
		const SunDay d = SunDayAt(ed.latitude, decl);
		const float f = ed.previewHour / 24.0f * 24.0f;
		const int i = std::clamp((int)f, 0, 23);
		const float deg = d.heightDeg[i] + (d.heightDeg[i + 1] - d.heightDeg[i]) * (f - i);
		dl->AddCircleFilled(ImVec2(p0.x + w * ed.previewHour / 24.0f, yOf(deg)), 5.0f, IM_COL32(255, 255, 200, 255));
	}
	ImGui::Dummy(ImVec2(w, h));
	if (ImGui::BeginTable("##days", 3, ImGuiTableFlags_SizingStretchProp)) {
		for (int k = 0; k < 3; k++) {
			ImGui::TableNextRow();
			ImGui::TableNextColumn();
			ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(colours[k]), "%s", names[k].c_str());
			ImGui::TableNextColumn();
			if (days[k].dayHours >= 23.99f)
				ImGui::TextUnformatted(Tr("editor.midnight-sun", "midnight sun").c_str());
			else if (days[k].dayHours <= 0.01f)
				ImGui::TextUnformatted(Tr("editor.polar-night", "polar night").c_str());
			else
				{
				const int minutes = (int)((days[k].dayHours - (int)days[k].dayHours) * 60.0f);
				ImGui::TextUnformatted(Tr("editor.day-length", "day {hours}h {minutes}m", { { "hours", std::to_string((int)days[k].dayHours) }, { "minutes", (minutes < 10 ? "0" : "") + std::to_string(minutes) } }).c_str());
			}
			ImGui::TableNextColumn();
			ImGui::TextUnformatted(Tr("editor.noon-sun", "noon sun {degrees}", { { "degrees", LocalNumber(std::max(days[k].noonDeg, -90.0f), 0) + "\xC2\xB0" } }).c_str());
		}
		ImGui::EndTable();
	}
	// the day's length in the game: hours of a 24-hour day, the game's day as long as the lobby sets
	int dayMin = 20;
	withServer([&](Server& server) { dayMin = server.environment.settings.dayLengthMin; });
	HintText(Tr("editor.game-day", "A game day of {minutes} minutes: {summer} min of daylight at midsummer, {winter} at midwinter.", { { "minutes", std::to_string(dayMin) }, { "summer", LocalNumber(dayMin * days[0].dayHours / 24.0f, 1) }, { "winter", LocalNumber(dayMin * days[2].dayHours / 24.0f, 1) } }));

	// the preview: day and night and the seasons on while it lasts, clear weather
	if (ImGui::Checkbox(TrId("editor.preview-the-day-here", "Preview the day here").c_str(), &ed.sunPreview)) {
		withServer([&](Server& server) {
			EnvironmentSettings& es = server.environment.settings;
			if (ed.sunPreview) {
				ed.previewDayNight = es.dayNight;
				ed.previewSeasons = es.seasons;
				server.environment.debugSet(server, "dayNight", 1.0f);
				server.environment.debugSet(server, "seasons", 1.0f);
				server.environment.debugSet(server, "weather", 0.0f);
				server.environment.debugSet(server, "season", ed.previewSeason + 0.5f);
				server.environment.debugSet(server, "hour", ed.previewHour);
			}
			else {
				server.environment.debugSet(server, "weather", -1.0f);
				server.environment.debugSet(server, "dayNight", ed.previewDayNight ? 1.0f : 0.0f);
				server.environment.debugSet(server, "seasons", ed.previewSeasons ? 1.0f : 0.0f);
			}
		});
	}
	if (ed.sunPreview) {
		const std::string seasonTexts[4] = { Tr("season.spring", "Spring"), Tr("editor.summer-midsummer", "Summer (midsummer)"), Tr("season.autumn", "Autumn"), Tr("editor.winter-midwinter", "Winter (midwinter)") };
		const char* const seasonNames[4] = { seasonTexts[0].c_str(), seasonTexts[1].c_str(), seasonTexts[2].c_str(), seasonTexts[3].c_str() };
		if (ImGui::Combo(TrId("editor.season", "Season").c_str(), &ed.previewSeason, seasonNames, 4))
			setOnServer("season", ed.previewSeason + 0.5f);
		if (ImGui::SliderFloat(TrId("editor.hour", "Hour").c_str(), &ed.previewHour, 0.0f, 24.0f, Tr("unit.hours", "%.1f h").c_str()))
			setOnServer("hour", ed.previewHour);
		HintText(Tr("editor.the-clock-runs-on-from-here-the-map-is-saved-without-the", "The clock runs on from here; the map is saved without the preview."));
	}
}

void ClientInterface::editorClimate()
{
	EditorState& ed = *editor;
	if (!ed.climateRead) {
		ed.climateRead = true;
		withServer([&](Server& server) {
			int cls = -1;
			for (const auto& [name, value] : MapFolder::EnvironmentDefaults(server.mapFile))
				if (name == "climate")
					cls = (int)value;
			// (a map without one: from the latitude and the map, the editor's default)
			ed.climate = cls >= 0 ? cls : CLIMATE_AUTO;
		});
	}
	// what the tiles make of it, again when the latitude or the setting moved (and on the button)
	bool measure = ed.climateLatitude != ed.latitude || ed.climateFor != ed.climate;
	// (closed: measured all the same while the preview shows the seasons)
	const bool open = ImGui::CollapsingHeader(TrId("editor.climate", "Climate").c_str(), SectionFlags("climate"));
	if (!open && !(measure && ed.sunPreview))
		return;
	if (open) {
		Help::SetWindowPart("Map editor (F8)", "ui/editor/climate");
		const std::string current = ed.climate == CLIMATE_AUTO ? Tr("editor.from-the-latitude-and-the-map", "From the latitude and the map") : ClimateText(ed.climate);
		// (its own id: the section's header is "Climate" too)
		if (ImGui::BeginCombo((Tr("editor.class", "Class") + "###climateClass").c_str(), current.c_str())) {
			if (ImGui::Selectable(TrId("editor.from-the-latitude-and-the-map", "From the latitude and the map").c_str(), ed.climate == CLIMATE_AUTO))
				ed.climate = CLIMATE_AUTO;
			for (int c = 0; c < CLIMATE_COUNT; c++)
				if (ClimateIsClass(c) && ImGui::Selectable(((c == CLIMATE_CLASSIC ? Tr("editor.classic-own-seasons", "Classic (the game's own seasons)") : ClimateText(c)) + "###" + ClimateName(c)).c_str(), ed.climate == c))
					ed.climate = c;
			ImGui::EndCombo();
		}
		SameLineIfFits(Tr("editor.measure-again", "Measure again"), false);
		if (ImGui::SmallButton(TrId("editor.measure-again", "Measure again").c_str()))
			measure = true;
	}
	if (measure) {
		ed.climateLatitude = ed.latitude;
		ed.climateFor = ed.climate;
		withServer([&](Server& server) {
			ed.climateShown = ed.climate == CLIMATE_CLASSIC ? ClimateBase(CLIMATE_CLASSIC) : ServerEnvironment::MapClimate(server, ed.latitude, ed.climate);
			ed.climateShown.inputs = ServerEnvironment::MapClimate(server, ed.latitude, CLIMATE_AUTO).inputs;
			// (the preview's seasons and weather by it)
			if (ed.sunPreview || server.environment.settings.seasons)
				server.environment.setClimate(server, ed.climate == CLIMATE_CLASSIC ? ClimateProfile() : ed.climateShown);
		});
	}
	if (!open)
		return;
	const ClimateProfile& p = ed.climateShown;
	{
		ClimateProfile derived = p;
		derived.cls = ClimateClassFor(p.inputs, &derived.mountain);
		ImGui::TextWrapped("%s", MapClimateText(derived).c_str());
	}
	if (ed.climate == CLIMATE_CLASSIC) {
		ImGui::TextWrapped("%s", Tr("editor.classic-about", "Classic: the game's own four even seasons (12, 24, 11 and -3 {unit}) and its weather, as the original game played; saved as \"classic\" in the map.", { { "unit", "\xC2\xB0" "C" } }).c_str());
		return;
	}
	ImGui::TextWrapped("%s", Tr("editor.the-seasons-lengths-temperatures-and-weather-follow-the", "The seasons' lengths, temperatures and weather follow the climate in games with the seasons on. The lobby can choose another.").c_str());
	// the year as a bar: each season its share, its mean temperature
	static const ImU32 seasonColours[4] = { IM_COL32(120, 200, 110, 255), IM_COL32(240, 190, 70, 255), IM_COL32(200, 120, 60, 255), IM_COL32(150, 180, 240, 255) };
	const float w = std::max(ImGui::GetContentRegionAvail().x, 120.0f), barH = 34.0f;
	ImVec2 p0 = ImGui::GetCursorScreenPos();
	ImDrawList* dl = ImGui::GetWindowDrawList();
	float x = p0.x;
	for (int s = 0; s < 4; s++) {
		if (p.share[s] <= 0.0f)
			continue;
		const float sw = w * p.share[s];
		dl->AddRectFilled(ImVec2(x, p0.y), ImVec2(x + sw - 1, p0.y + barH), seasonColours[s]);
		// (where both don't fit: the name, for a short season its share; the text kept inside its part of the bar)
		char t[64];
		snprintf(t, sizeof(t), "%s %.0f%%", SeasonText(p.cls, s).c_str(), p.share[s] * 100.0f);
		if (ImGui::CalcTextSize(t).x > sw - 6) {
			snprintf(t, sizeof(t), "%s", SeasonText(p.cls, s).c_str());
			if (ImGui::CalcTextSize(t).x > sw - 6)
				snprintf(t, sizeof(t), "%.0f%%", p.share[s] * 100.0f);
		}
		dl->PushClipRect(ImVec2(x, p0.y), ImVec2(x + sw - 1, p0.y + barH), true);
		dl->AddText(ImVec2(x + 3, p0.y + 2), IM_COL32(20, 20, 20, 255), t);
		snprintf(t, sizeof(t), "%.0f\xC2\xB0" "C", p.meanC[s]);
		dl->AddText(ImVec2(x + 3, p0.y + 17), IM_COL32(20, 20, 20, 255), t);
		dl->PopClipRect();
		x += sw;
	}
	ImGui::Dummy(ImVec2(w, barH + 4));
	// the temperature over the year (from midwinter's month on the left: the calendar's 0 is the
	// even year's spring), and the rain as bars, each season's share of wet weathers
	const float h = 80.0f;
	p0 = ImGui::GetCursorScreenPos();
	dl->AddRectFilled(p0, ImVec2(p0.x + w, p0.y + h), IM_COL32(30, 30, 40, 140));
	auto yOf = [&](float c) { return p0.y + h - (std::clamp(c, -30.0f, 45.0f) + 30.0f) / 75.0f * h; };
	dl->AddLine(ImVec2(p0.x, yOf(0.0f)), ImVec2(p0.x + w, yOf(0.0f)), IM_COL32(150, 180, 240, 120));
	const int N = 48;
	for (int i = 0; i < N; i++) {
		const float yf = (float)i / N, yf2 = (float)(i + 1) / N;
		const int s = ClimateSeasonAt(p.share, p.anchor, yf);
		const float* wt = p.weights[s];
		float total = 0.0f;
		for (int k = 0; k < WEATHER_COUNT; k++)
			total += wt[k];
		const float wet = total > 0.0f ? (wt[WEATHER_RAIN] + wt[WEATHER_HEAVY_RAIN] * 1.5f + wt[WEATHER_THUNDERSTORM] + wt[WEATHER_SNOW] + wt[WEATHER_BLIZZARD]
			+ wt[WEATHER_SHOWERS] * 0.6f + wt[WEATHER_SLEET]) / total : 0.0f;
		dl->AddRectFilled(ImVec2(p0.x + w * yf, p0.y + h - std::min(wet, 1.0f) * h * 0.6f), ImVec2(p0.x + w * yf2 - 1, p0.y + h), IM_COL32(80, 130, 230, 120));
		dl->AddLine(ImVec2(p0.x + w * yf, yOf(ClimateCurve(p.share, p.anchor, yf, p.meanC))), ImVec2(p0.x + w * yf2, yOf(ClimateCurve(p.share, p.anchor, yf2, p.meanC))),
			IM_COL32(255, 140, 80, 255), 2.0f);
		if (p.annualRiseM > 0.0f)
			dl->AddLine(ImVec2(p0.x + w * yf, p0.y + h - ClimateAnnualRise(p, yf) / 4.0f * h), ImVec2(p0.x + w * yf2, p0.y + h - ClimateAnnualRise(p, yf2) / 4.0f * h),
				IM_COL32(90, 220, 220, 255), 2.0f);
	}
	// midsummer and midwinter marks
	for (float m : { 0.375f, 0.875f })
		dl->AddLine(ImVec2(p0.x + w * m, p0.y), ImVec2(p0.x + w * m, p0.y + h), IM_COL32(220, 220, 220, 80));
	ImGui::Dummy(ImVec2(w, h));
	HintText((p.annualRiseM > 0.0f
		? Tr("editor.climate-lines-flood", "Orange: the mean temperature; blue: how wet each season is; cyan: the annual flood. Lines: midsummer, midwinter.")
		: Tr("editor.climate-lines", "Orange: the mean temperature; blue: how wet each season is. Lines: midsummer, midwinter.")));
	if (p.annualRiseM > 0.0f)
		ImGui::TextWrapped("%s", Tr("editor.annual-flood", "The annual flood: the river rises {rise} m from upstream every year, whatever the weather here; the farmland it covered yields {more}% more for a year.", { { "rise", LocalNumber(p.annualRiseM, 1) }, { "more", LocalNumber((ServerEnvironment::FERTILE_HARVEST - 1.0f) * 100.0f, 0) } }).c_str());
	if (p.snowmeltM > 0.0f)
		ImGui::TextWrapped("%s", Tr("editor.snowmelt", "Snowmelt: up to {rise} m of high water in spring after a snowy winter.", { { "rise", LocalNumber(p.snowmeltM * p.floodDamp, 1) } }).c_str());
	if (p.floodDamp < 0.99f)
		ImGui::TextWrapped("%s", Tr("editor.forest-holds-rain", "The forest holds the rain: floods {less}% lower and slower.", { { "less", LocalNumber((1.0f - p.floodDamp) * 100.0f, 0) } }).c_str());
}

bool ClientInterface::editorSave(const std::string& name)
{
	if (g_settings.value("editorSaveFormat", std::string()) == "original")
		return editorSaveOriginal(name);
	EditorState& ed = *editor;
	if (name.empty() || name.find_first_of("\\/:*?\"<>|") != std::string::npos) {
		ed.status = Tr("editor.not-a-valid-name", "Not a valid name");
		return false;
	}
	bool savedOk = false;
	const std::filesystem::path folder = g_userPath / "saved" / "Maps" / PathFromUtf8(name + ".wkbai");
	withServer([&](Server& server) {
		if (!server.terrain) {
			ed.status = Tr("editor.no-terrain", "No terrain");
			return;
		}
		// regions edited by hand: under the map's name
		const bool regionsOk = !chronicle.regions.ready() || !chronicle.regions.edited || chronicle.regions.save(name);
		MapFolder::Result r = MapFolder::SaveFromEditor(server, client->terrain, folder);
		if (!regionsOk)
			r.warnings.push_back(Tr("editor.regions-unwritten", "the regions edited by hand could not be written"));
		// the map's latitude (the sun's path, the day's length) into its map.json
		if (r.ok && !MapFolder::SetLatitude(folder, ed.latitude))
			r.warnings.push_back(Tr("editor.latitude-unwritten", "the latitude could not be written into map.json"));
		// and its climate (Climate.h)
		if (r.ok && !MapFolder::SetClimate(folder, ed.climate))
			r.warnings.push_back(Tr("editor.climate-unwritten", "the climate could not be written into map.json"));
		// the tides as edited (untouched: map.json's kept)
		if (const nlohmann::json tides = EditorTidesJson(); r.ok && !tides.is_null() && !MapFolder::SetTides(folder, tides))
			r.warnings.push_back(Tr("editor.tides-unwritten", "the tides could not be written into map.json"));
		savedOk = r.ok;
		ed.status = r.ok ? Tr("editor.saved-in-skirmish", "Saved {file} (in Skirmish)", { { "file", "Maps\\" + name + ".wkbai" } }) : Tr("editor.saving-failed-why", "Saving failed: {reason}", { { "reason", MapCompilerText(r.error) } });
		for (const std::string& w : r.warnings)
			ed.warnings.push_back(MapCompilerText(w));
		printf("Map editor: %s %s\n", PathToUtf8(folder).c_str(), r.ok ? "saved" : ("failed: " + r.error).c_str());
	});
	return savedOk;
}

bool ClientInterface::editorSaveOriginal(const std::string& name)
{
	EditorState& ed = *editor;
	bool savedOk = false;
		if (name.empty() || name.find_first_of("\\/:*?\"<>|") != std::string::npos)
			ed.status = Tr("editor.not-a-valid-name", "Not a valid name");
		else
			withServer([&](Server& server) {
				if (!server.terrain) {
					ed.status = Tr("editor.no-terrain", "No terrain");
					return;
				}
				// the map: Maps\<name>\<name>.bcm, and its texture translation under the new name
				const std::string bcm = "Maps\\" + name + "\\" + name + ".bcm";
				const std::string oldLttt = server.terrain->texDb.getLTTTPath(server.mapFile);
				const std::string newLttt = server.terrain->texDb.getLTTTPath(bcm);
				const auto saved = g_userPath / "saved";
				bool ok = server.terrain->writeBCM(saved / PathFromUtf8(portablePath(bcm)), true);
				// what the BCM can't hold (finer heights, lakes past 63) in Maps\<name>\<name>.wkbmap
				const auto extras = saved / PathFromUtf8(portablePath("Maps\\" + name + "\\" + name + ".wkbmap"));
				std::error_code rmEc;
				if (ok && server.terrain->needsMapExtras())
					ok = server.terrain->writeMapExtras(extras);
				else if (ok) // (a failed save keeps the older map's)
					std::filesystem::remove(extras, rmEc);
				// the water design (the client's, which the editor changes) as Maps\<name>\<name>.water
				const auto water = saved / PathFromUtf8(portablePath(WaterDesign::pathFor(bcm)));
				if (ok && client->terrain && client->terrain->waterDesign && !client->terrain->waterDesign->isEmpty())
					ok = client->terrain->waterDesign->save(water);
				else if (ok)
					std::filesystem::remove(water, rmEc);
				// regions edited by hand: under the new map's name too
				if (ok && chronicle.regions.ready() && chronicle.regions.edited)
					ok = chronicle.regions.save(name);
				if (ok && FileExists(oldLttt.c_str())) {
					char* data; int size;
					LoadFile(oldLttt.c_str(), &data, &size);
					const auto to = saved / PathFromUtf8(portablePath(newLttt));
					std::error_code ec;
					std::filesystem::create_directories(to.parent_path(), ec);
					ok = WriteFileWhole(to, data, (size_t)size);
					free(data);
				}
				// the level, with the new map
				const std::string lvl = PathToUtf8(saved / "Save_Games" / PathFromUtf8(name + ".lvl"));
				if (ok) {
					server.mapFile = bcm;
					server.savingLevel = true; // GAME_TYPE 4, as the shipped levels
					ok = server.saveGame(lvl.c_str());
					server.savingLevel = false;
				}
				ed.status = ok ? Tr("editor.saved-in-skirmish", "Saved {file} (in Skirmish)", { { "file", name + ".lvl" } }) : Tr("editor.saving-failed", "Saving failed");
				savedOk = ok;
				printf("Map editor: %s %s\n", lvl.c_str(), ok ? "saved" : "failed");
			});
	return savedOk;
}

// For the original game, which reads game data only from the .bcp archives in its folder (the
// newest copy of a file wins) and lists in Skirmish only the levels its exe names:
// - <name>.bcp: Maps\<name>\<name>.bcm (and the map's texture translation), and the level under
//   replaceLevel's name (a built-in skirmish level, which it then replaces) unless that is empty;
// - <name>.sav: the level as a save (GAME_TYPE 1), which the original's Load Game lists and starts.
bool ClientInterface::editorExport(const std::string& name, const std::string& replaceLevel)
{
	EditorState& ed = *editor;
	if (!editorSaveOriginal(name))
		return false;
	const auto saved = g_userPath / "saved";
	const std::string bcmRel = "Maps\\" + name + "\\" + name + ".bcm";
	std::string ltttRel;
	withServer([&](Server& server) {
		if (server.terrain)
			ltttRel = server.terrain->texDb.getLTTTPath(bcmRel);
	});
	auto readAll = [](const std::filesystem::path& p, std::string& out) {
		std::ifstream f(p, std::ios::binary);
		if (!f)
			return false;
		out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
		return true;
	};
	std::string bcm, lvl, lttt;
	if (!readAll(saved / PathFromUtf8(portablePath(bcmRel)), bcm) || !readAll(saved / "Save_Games" / PathFromUtf8(name + ".lvl"), lvl)) {
		ed.status = Tr("editor.export-failed-the-saved-map-or-level-cant-be-read", "Export failed: the saved map or level can't be read");
		return false;
	}
	const bool hasLttt = !ltttRel.empty() && readAll(saved / PathFromUtf8(portablePath(ltttRel)), lttt);
	const auto dir = saved / "Export";
	std::error_code ec;
	std::filesystem::create_directories(dir, ec);
	{
		BCPWriter w(PathToUtf8(dir / PathFromUtf8(name + ".bcp")).c_str());
		BCPWriter::WDirectory* maps = w.root.addDir("Maps");
		maps->addDir(name.c_str())->insertFile(w.createFile(bcm.data(), (uint32_t)bcm.size()), (name + ".bcm").c_str());
		if (hasLttt) {
			const std::string file = ltttRel.substr(ltttRel.find_last_of("\\/") + 1);
			maps->addDir("Map_Textures")->insertFile(w.createFile(lttt.data(), (uint32_t)lttt.size()), file.c_str());
		}
		if (!replaceLevel.empty())
			w.root.addDir("Save_Games")->insertFile(w.createFile(lvl.data(), (uint32_t)lvl.size()), replaceLevel.c_str());
		w.finalize();
	}
	std::string sav = lvl;
	if (const size_t at = sav.find("GAME_TYPE 4"); at != std::string::npos)
		sav.replace(at, 11, "GAME_TYPE 1");
	if (!WriteFileWhole(dir / PathFromUtf8(name + ".sav"), sav.data(), sav.size())) {
		ed.status = Tr("editor.export-failed-the-save-cant-be-written", "Export failed: the save can't be written");
		return false;
	}
	ed.status = Tr("editor.exported", "Exported to {folder}: put {name}.bcp in the original's folder (next to data.bcp) and {name}.sav in its {saves}; Load Game lists it.", { { "folder", PathToUtf8(dir) }, { "name", name }, { "saves", "saved\\Save_Games" } })
		+ (replaceLevel.empty() ? std::string() : " " + Tr("editor.exported-skirmish", "Skirmish shows it as {level}.", { { "level", replaceLevel } }));
	printf("EDITOREXPORT %s\n", ed.status.c_str());
	return true;
}

// Test runs ("benchmark": { ..., "editorTest": true }): a raise stroke where the camera looks,
// then a building beside it, then the map saved as "Editor Test", by the same input as a player's
void ClientInterface::editorOpenMode(const std::string& mode)
{
	if (!editor)
		editor = std::make_shared<EditorState>();
	static const std::pair<const char*, int> modes[] = { { "terrain", EditorState::TERRAIN }, { "textures", EditorState::TEXTURES },
		{ "water", EditorState::WATER }, { "objects", EditorState::OBJECTS }, { "players", EditorState::PLAYERS }, { "zones", EditorState::ZONES },
		{ "scripts", EditorState::SCRIPTS }, { "regions", EditorState::REGIONS } };
	for (const auto& [name, m] : modes)
		if (mode == name)
			editor->mode = m;
}

void ClientInterface::editorFolderTestStep(Vector3& cursor)
{
	if (!editor)
		editor = std::make_shared<EditorState>();
	EditorState& ed = *editor;
	static int frame = 0;
	static Vector3 target;
	static int before = -1;
	if (!client->getLevel() || !client->terrain)
		return;
	frame++;
	const nlohmann::json cfg = g_settings["benchmark"]["editorFolderTest"];
	const std::string name = cfg.value("save", std::string("Folder Test"));
	Terrain* trn = client->terrain;
	auto height256 = [&](Terrain* t) {
		const int x = (int)std::lround(target.x / 5.0f) + t->edge, z = (int)std::lround(target.z / 5.0f) + t->edge;
		const int i = z * (t->width + 1) + x;
		return t->vertices[i] * 256 + (t->heightFraction.empty() ? 0 : t->heightFraction[i]);
	};
	if (frame == 30) {
		target = Vector3(cfg["at"][0].get<float>(), 0, cfg["at"][1].get<float>());
		before = height256(trn);
		printf("EDITORFOLDER map %s, height before %d/256 at (%.0f, %.0f)\n", trn->mapFile.c_str(), before, target.x, target.z);
		ed.mode = EditorState::TERRAIN;
		ed.tool = EditorState::RAISE;
		ed.radius = 25.0f;
		ed.strength = 40.0f;
	}
	if (frame >= 30 && frame < 90) {
		cursor = target;
		g_mouseDown[SDL_BUTTON_LEFT] = true;
	}
	if (frame == 95) {
		const int after = height256(trn);
		int serverAfter = -1;
		withServer([&](Server& server) { serverAfter = height256(server.terrain); });
		const bool saved = editorSave(name);
		printf("EDITORFOLDER height after %d/256 (server %d); saved %d: %s\n", after, serverAfter, (int)saved, ed.status.c_str());
		fflush(stdout);
		// (the original's files: no folder; a save meant to fail: nothing to read back)
		if (!saved || g_settings.value("editorSaveFormat", std::string()) == "original")
			return;
		// the hand layer read back, and the folder compiled again from scratch
		const std::filesystem::path folder = g_userPath / "saved" / "Maps" / PathFromUtf8(name + ".wkbai");
		int w = 0, h = 0;
		std::vector<uint16_t> hand;
		int handValue = -1, handVertices = 0;
		if (MapFolder::ReadPng16(folder / "heights.hand.png", w, h, hand) && w == trn->width + 1 && h == trn->height + 1) {
			const int x = (int)std::lround(target.x / 5.0f) + trn->edge, z = (int)std::lround(target.z / 5.0f) + trn->edge;
			handValue = (int)hand[(size_t)(trn->height - z) * w + x] - MapFolder::HAND_ZERO;
			for (uint16_t v : hand)
				handVertices += v != MapFolder::HAND_ZERO;
		}
		std::error_code ec;
		std::filesystem::remove_all(folder / "build", ec);
		const MapFolder::Result r = MapFolder::Compile(folder, true);
		Terrain again;
		again.readFromFile(MapFolder::GamePathOf(folder).c_str());
		const int compiled = height256(&again);
		printf("EDITORFOLDER hand layer at the stroke %+d/256, %d vertices in it; recompiled %d, height there %d/256 (edited %d, before %d): %s\n",
			handValue, handVertices, (int)r.ok, compiled, after, before,
			(handValue == after - before && compiled == after && after != before) ? "kept" : "LOST");
		fflush(stdout);
	}
}

void ClientInterface::editorTestStep(Vector3& cursor)
{
	if (!editor)
		editor = std::make_shared<EditorState>();
	EditorState& ed = *editor;
	static int frame = 0;
	static Vector3 target;
	if (!client->getLevel() || !client->terrain)
		return;
	frame++;
	// "editorWaterTest": [x, z] as well: the water design's tools around that point (on a lake):
	// its water painted as a second sea region, a waterway across it, a waterfall placed on the
	// first slope east of it, and the design saved
	const nlohmann::json bm = g_settings.value("benchmark", nlohmann::json::object());
	// "editorRegionTest": [x, z]: the region there renamed "Test Hollow" and grown east, a new
	// forest region painted west of it, the regions saved
	if (bm.contains("editorRegionTest")) {
		MapRegions& mr = chronicle.regions;
		const Vector3 at(bm["editorRegionTest"][0].get<float>(), 0, bm["editorRegionTest"][1].get<float>());
		ed.mode = EditorState::REGIONS;
		if (frame == 30) {
			if (!mr.ready())
				mr.build(client);
			ed.regionTool = 1;
			cursor = at;
			g_mousePressed[SDL_BUTTON_LEFT] = true;
		}
		if (frame == 32 && mr.ready()) {
			printf("EDITORTEST region at (%.0f, %.0f): %s, %d cells\n", at.x, at.z, mr.regions[ed.regionId].name.c_str(), mr.regions[ed.regionId].cells);
			mr.regions[ed.regionId].name = "Test Hollow";
			mr.edited = true;
			ed.regionTool = 0;
			ed.radius = 60.0f;
		}
		if (frame >= 33 && frame < 38) {
			cursor = at + Vector3(80, 0, 0);
			g_mouseDown[SDL_BUTTON_LEFT] = true;
		}
		if (frame == 40) {
			ed.regionId = mr.addRegion(MapRegions::Forest);
			ed.radius = 40.0f;
		}
		if (frame >= 41 && frame < 46) {
			cursor = at - Vector3(80, 0, 0);
			g_mouseDown[SDL_BUTTON_LEFT] = true;
		}
		if (frame == 50) {
			const bool saved = mr.save();
			const MapRegions::Region* r = mr.at(at + Vector3(80, 0, 0));
			const MapRegions::Region* w = mr.at(at - Vector3(80, 0, 0));
			printf("EDITORTEST regions: %zu; east of the point %s, west %s (%d cells); saved %s\n", mr.regions.size(),
				r ? r->name.c_str() : "-", w ? w->name.c_str() : "-", w ? w->cells : 0, saved ? "yes" : "no");
		}
		return;
	}
	if (bm.contains("editorWaterTest")) {
		Terrain* trn = client->terrain;
		const Vector3 centre(bm["editorWaterTest"][0].get<float>(), 0, bm["editorWaterTest"][1].get<float>());
		ed.mode = EditorState::WATER;
		if (frame == 30) {
			ed.waterTool = EditorState::PAINT_SURFACE;
			if (!trn->waterDesign)
				trn->waterDesign = std::make_shared<WaterDesign>(WaterDesign::blank(trn->width, trn->height));
			trn->waterDesign->seas.push_back({ "Lake region", 270.0f, 2.0f });
			ed.surfaceKind = 3;
			ed.surfaceRegion = 1;
			ed.radius = 60.0f;
		}
		if (frame >= 30 && frame < 40) {
			cursor = centre;
			g_mouseDown[SDL_BUTTON_LEFT] = true;
		}
		if (frame == 41)
			ed.waterTool = EditorState::DRAW_WATERWAY;
		for (int i = 0; i < 3; i++)
			if (frame == 45 + i * 5) {
				cursor = centre + Vector3(-20.0f + 20 * i, 0, -90.0f + 90 * i);
				g_mousePressed[SDL_BUTTON_LEFT] = true;
			}
		if (frame == 70) {
			ed.waterTool = EditorState::PLACE_WATERFALL;
			// east of the centre: the first ground 6 units above the water there
			const TerrainTile* c = trn->getTile((int)(centre.x / 5) + trn->edge, (int)(centre.z / 5) + trn->edge);
			const float level = c && c->fullOfWater ? c->waterLevel : trn->getHeight(centre.x, centre.z);
			target = centre;
			for (float d = 0; d < 400; d += 5)
				if (trn->getHeight(centre.x + d, centre.z) > level + 6.0f) {
					target = centre + Vector3(d, 0, 0);
					break;
				}
			printf("EDITORTEST waterfall lip at (%.0f, %.0f), %.1f above the water\n", target.x, target.z, trn->getHeight(target.x, target.z) - level);
		}
		if (frame == 72 || frame == 76) {
			cursor = target + Vector3(0, 0, frame == 72 ? -12.0f : 12.0f);
			g_mousePressed[SDL_BUTTON_LEFT] = true;
		}
		if (frame == 90 && trn->waterDesign) {
			const WaterDesign& d = *trn->waterDesign;
			const auto path = g_userPath / "saved" / PathFromUtf8(portablePath(WaterDesign::pathFor(trn->mapFile)));
			const bool saved = d.save(path);
			size_t painted = std::count_if(d.surface.begin(), d.surface.end(), [](char ch) { return ch != WaterDesign::AUTO; });
			printf("EDITORTEST water design: %zu tiles painted, %zu regions, %zu waterways (%zu points), %zu waterfalls; saved %s: %s\n",
				painted, d.seas.size(), d.waterways.size(), d.waterways.empty() ? (size_t)0 : d.waterways[0].points.size(), d.waterfalls.size(),
				PathToUtf8(path).c_str(), saved ? "yes" : "no");
			ed.waterTool = EditorState::DRAW_WATERWAY;
		}
		return;
	}
	if (frame == 30) {
		// 60 m ahead of the camera, on the ground
		const Vector3 ahead = Vector3(client->camera.direction.x, 0, client->camera.direction.z).normal();
		target = client->camera.position + ahead * 60.0f;
		target.y = client->terrain->getHeight(target.x, target.z);
		const int x = (int)(target.x / 5.0f) + client->terrain->edge, z = (int)(target.z / 5.0f) + client->terrain->edge;
		printf("EDITORTEST height before %d at (%.0f, %.0f)\n", client->terrain->vertices[z * (client->terrain->width + 1) + x], target.x, target.z);
		ed.mode = EditorState::TERRAIN;
		ed.tool = EditorState::RAISE;
		ed.radius = 30.0f;
		ed.strength = 60.0f;
	}
	if (frame >= 30 && frame < 120) {
		cursor = target;
		g_mouseDown[SDL_BUTTON_LEFT] = true;
	}
	if (frame == 121) {
		const int x = (int)(target.x / 5.0f) + client->terrain->edge, z = (int)(target.z / 5.0f) + client->terrain->edge;
		int serverHeight = -1;
		withServer([&](Server& server) { serverHeight = server.terrain->vertices[z * (server.terrain->width + 1) + x]; });
		printf("EDITORTEST height after %d (server %d)\n", client->terrain->vertices[z * (client->terrain->width + 1) + x], serverHeight);
		// then a texture stroke there: the first texture of another group than the tile's
		ed.mode = EditorState::TEXTURES;
		ed.radius = 10.0f;
		const TerrainTile* tile = client->terrain->getTile(x, z);
		for (const auto& [name, g] : client->terrain->texDb.groups)
			if (g && !g->textures.empty() && g.get() != tile->texture->grp) {
				ed.paintGroup = name;
				ed.paintId = g->textures.begin()->first;
				break;
			}
		printf("EDITORTEST tile before %s %d, painting %s %d\n", tile->texture->grp->name.c_str(), tile->texture->id, ed.paintGroup.c_str(), ed.paintId);
	}
	if (frame >= 122 && frame < 126) {
		cursor = target;
		g_mouseDown[SDL_BUTTON_LEFT] = true;
	}
	if (frame == 127) {
		const int x = (int)(target.x / 5.0f) + client->terrain->edge, z = (int)(target.z / 5.0f) + client->terrain->edge;
		const TerrainTile* tile = client->terrain->getTile(x, z);
		std::string serverTile;
		withServer([&](Server& server) {
			if (const TerrainTile* st = server.terrain->getTile(x, z))
				serverTile = st->texture->grp->name + " " + std::to_string(st->texture->id);
		});
		printf("EDITORTEST tile after %s %d (server %s)\n", tile->texture->grp->name.c_str(), tile->texture->id, serverTile.c_str());
		// then a lake 1 m deep, 50 m to the side
		ed.mode = EditorState::WATER;
		ed.waterTool = EditorState::ADD_LAKE;
		ed.waterDepth = 1.0f;
		cursor = target + Vector3(-50, 0, 0);
		g_mousePressed[SDL_BUTTON_LEFT] = true;
	}
	if (frame == 128) {
		const Vector3 lake = target + Vector3(-50, 0, 0);
		const int x = (int)(lake.x / 5.0f) + client->terrain->edge, z = (int)(lake.z / 5.0f) + client->terrain->edge;
		int flooded = 0, serverFlooded = 0;
		for (int i = 0; i < client->terrain->width * client->terrain->height; i++)
			flooded += client->terrain->tiles[i].fullOfWater;
		bool serverWater = false;
		withServer([&](Server& server) {
			serverWater = server.terrain->getTile(x, z)->fullOfWater;
			for (int i = 0; i < server.terrain->width * server.terrain->height; i++)
				serverFlooded += server.terrain->tiles[i].fullOfWater;
		});
		printf("EDITORTEST lake: %zu lakes, water at the click %d (server %d), %d tiles under water (server %d)\n", client->terrain->lakes.size(),
			(int)client->terrain->getTile(x, z)->fullOfWater, (int)serverWater, flooded, serverFlooded);
	}
	if (frame == 130) {
		ed.mode = EditorState::OBJECTS;
		ed.placeClass = Tags::GAMEOBJCLASS_BUILDING;
		ed.placeType = client->gameSet->objBlueprints[ed.placeClass].names.getIndex("Windmill");
		if (ClientGameObject* level = client->getLevel())
			for (const auto& [type, children] : level->children)
				for (CommonGameObject* child : children)
					if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && child->blueprint->name != "Neutral Player" && !ed.placePlayer)
						ed.placePlayer = child->id;
		cursor = target + Vector3(40, 0, 0);
		g_mousePressed[SDL_BUTTON_LEFT] = true;
		printf("EDITORTEST placing a Windmill (type %d) for player %u\n", ed.placeType, ed.placePlayer);
	}
	if (frame == 140) {
		// then a zone, painted 10 m around the hill's top
		ed.mode = EditorState::ZONES;
		ed.zoneTool = EditorState::ADD_TILES;
		ed.radius = 10.0f;
		withServer([&](Server& server) {
			const auto& types = server.gameSet->objBlueprints[Tags::GAMEOBJCLASS_TERRAIN_ZONE];
			if (ServerGameObject* level = server.getLevel(); level && types.size())
				if (ServerGameObject* zone = server.spawnObject(&types[0], level, Vector3(0, 0, 0), Vector3(0, 0, 0))) {
					zone->name = "Editor Test Zone";
					ed.zoneId = zone->id;
				}
		});
	}
	if (frame >= 141 && frame < 145) {
		cursor = target;
		g_mouseDown[SDL_BUTTON_LEFT] = true;
	}
	if (frame == 146) {
		size_t tiles = 0;
		bool tileInZone = false;
		withServer([&](Server& server) {
			if (ServerGameObject* zone = server.findObject(ed.zoneId)) {
				tiles = zone->zoneTiles.size();
				const auto area = server.terrain->getNumPlayableTiles();
				tileInZone = server.tiles[(int)(target.z / 5.0f) * area.first + (int)(target.x / 5.0f)].zone.getFrom<Server>() == zone;
			}
		});
		printf("EDITORTEST zone: %zu tiles, the hill's tile in it %d\n", tiles, (int)tileInZone);
	}
	// the windmill selected, moved 20 m, turned 90 degrees and removed; the three undone, done
	// again and undone again: it stands where it was placed
	static uint32_t windmill = 0;
	auto showWindmill = [&](const char* when) {
		const uint32_t id = ed.resolve(windmill);
		bool there = false;
		Vector3 p, o;
		withServer([&](Server& server) {
			if (ServerGameObject* obj = FindLive(server, id)) {
				there = true;
				p = obj->position;
				o = obj->orientation;
			}
		});
		if (there)
			printf("EDITORTEST windmill %s: %u at (%.1f, %.1f), facing %.0f; %zu undo, %zu redo\n", when, id, p.x, p.z, o.y * 180.0f / 3.14159265f, ed.undo.size(), ed.redo.size());
		else
			printf("EDITORTEST windmill %s: gone; %zu undo, %zu redo\n", when, ed.undo.size(), ed.redo.size());
	};
	if (frame == 147 && !ed.undo.empty() && !ed.undo.back().placed.empty()) {
		windmill = ed.undo.back().placed[0];
		showWindmill("placed");
		ed.mode = EditorState::OBJECTS;
		ed.objectTool = EditorState::SELECT;
		selection.clear();
		if (ClientGameObject* obj = client->findObject(windmill))
			selection.insert(obj);
		editorGrab();
	}
	if (windmill && (frame == 148 || frame == 149)) {
		cursor = ed.grabFrom + Vector3(20, 0, 0);
		if (frame == 149)
			g_mousePressed[SDL_BUTTON_LEFT] = true;
	}
	if (windmill && frame == 150) {
		showWindmill("moved");
		editorTurn(90.0f);
		showWindmill("turned");
		editorDeleteSelection();
		showWindmill("removed");
		for (int i = 0; i < 3; i++)
			editorUndo();
		showWindmill("after 3 undos");
		for (int i = 0; i < 3; i++)
			editorRedo();
		showWindmill("after 3 redos");
		for (int i = 0; i < 3; i++)
			editorUndo();
		showWindmill("after 3 more undos");
		ed.objectTool = EditorState::PLACE;
	}
	// its name, owner and an item changed as the properties panel does (the state before kept
	// for undo), then undone and done again
	if (windmill && frame == 151) {
		auto showProps = [&](const char* when) {
			withServer([&](Server& server) {
				if (ServerGameObject* obj = FindLive(server, ed.resolve(windmill)))
					printf("EDITORTEST windmill %s: name \"%s\", owner %u, %zu items, \"Food Production\" %.1f\n", when, obj->name.c_str(),
						obj->parent ? obj->parent->id : 0, obj->items.size(), obj->getItem(server.gameSet->items.names.getIndex("Food Production")));
			});
		};
		showProps("before");
		EditorState::Undo u;
		withServer([&](Server& server) {
			ServerGameObject* obj = FindLive(server, ed.resolve(windmill));
			ServerGameObject* other = nullptr;
			if (ServerGameObject* level = server.getLevel())
				for (const auto& [type, children] : level->children)
					for (CommonGameObject* child : children)
						if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && child != obj->parent && child->blueprint->name != "Neutral Player" && !other)
							other = (ServerGameObject*)child;
			u.props.push_back(EditorState::readProps(obj));
			obj->setName("Test Mill");
			obj->setItem(server.gameSet->items.names.getIndex("Food Production"), 7.0f);
			if (other)
				obj->setParent(other);
		});
		ed.pushUndo(std::move(u));
		showProps("edited");
		editorUndo();
		showProps("undone");
		editorRedo();
		showProps("redone");
		editorUndo();
		showProps("undone again");
	}
	// the windmill put in the game set's first alias (as the Scripts mode does), undone and done
	// again: it is in the alias when the level is saved
	static bool aliasStep = false;
	if (windmill && frame == 152) {
		const auto& names = client->gameSet->aliases.names;
		auto members = [&] {
			size_t n = 0;
			withServer([&](Server& server) { n = server.aliases[0].count(GameObjectRef(ed.resolve(windmill))); });
			return n;
		};
		printf("EDITORTEST aliases: %zu declared, game set %s\n", names.size(), [&] { std::string f; withServer([&](Server& s) { f = s.gameSetFile; }); return f; }().c_str());
		if (names.size()) {
			ed.mode = EditorState::SCRIPTS;
			ed.alias = 0;
			selection.clear();
			if (ClientGameObject* obj = client->findObject(ed.resolve(windmill)))
				selection.insert(obj);
			EditorState::Undo u;
			u.aliasMembers.emplace_back(0, std::vector<uint32_t>());
			withServer([&](Server& server) {
				for (const auto& ref : server.aliases[0])
					u.aliasMembers[0].second.push_back(ref.objid);
				if (ServerGameObject* obj = FindLive(server, ed.resolve(windmill)))
					server.assignAlias(0, obj);
			});
			ed.pushUndo(std::move(u));
			const size_t added = members();
			editorUndo();
			const size_t undone = members();
			editorRedo();
			printf("EDITORTEST alias \"%s\": windmill in it %zu, after undo %zu, after redo %zu\n", names.getString(0).c_str(), added, undone, members());
			aliasStep = true;
		}
	}
	if (frame == 160) {
		editorSave("Editor Test");
		printf("EDITORTEST %s\n", ed.status.c_str());
		// and exported for the original, in place of 4 Peaks in its Skirmish list
		editorExport("Editor Test", "2 Player 4 Peaks.lvl");
	}
	if (frame == 170) {
		// undo the alias, the windmill, the lake, the texture stroke, then the height stroke: the ground as before
		const size_t steps = ed.undo.size();
		for (int i = 0; i < (aliasStep ? 5 : 4); i++)
			editorUndo();
		const int x = (int)(target.x / 5.0f) + client->terrain->edge, z = (int)(target.z / 5.0f) + client->terrain->edge;
		const TerrainTile* tile = client->terrain->getTile(x, z);
		printf("EDITORTEST undo: %zu steps before, height now %d, tile %s %d, %zu lakes\n", steps, client->terrain->vertices[z * (client->terrain->width + 1) + x],
			tile->texture->grp->name.c_str(), tile->texture->id, client->terrain->lakes.size());
	}
	if (frame == 180)
		for (const std::string& w : editorCheck())
			printf("EDITORTEST check: %s\n", w.c_str());
}
