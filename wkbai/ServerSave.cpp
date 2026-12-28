// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

// Writing save games and levels. The world is the original's text format (the "FORMAT SCENARIO"
// files of Save_Games): what Server::loadSaveGame reads back, and what the original game loads
// (checked with its Load Game: it needs GAME_TYPE, PREDEC wrapped as it wraps it, the LANDSCAPE
// object and every pair's diplomacy). The client state's camera is the player's start camera.
//
// A save game is a wkbai save file (SaveFile.h): the world and wkbai's own state as sections. A
// level (the map editor's), or a save with saveOriginalFormat, is the world alone in the
// original's format, with wkbai's state in side files beside it as before 2026-11-13.

#include "server.h"
#include "SaveFile.h"
#include "settings.h"
#include <nlohmann/json.hpp>
#include "network.h"
#include <cmath>
#include "Order.h"
#include "AIController.h"
#include "Naval.h"
#include "gameset/gameset.h"
#include "Mission.h"
#include "gameset/OrderBlueprint.h"
#include "gameset/WorkOrder.h"
#include "file.h"
#include "terrain.h"
#include <cstdarg>
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>
#include <algorithm>
#include "util/SimRandom.h"
#include "util/NetJson.h"
#include <sstream>
#include "platform.h"

namespace {
	// The objects by id: the idmap's own order is the standard library's (MSVC's, libstdc++'s and
	// libc++'s hash their buckets apart) and a loaded game's differs from the saved one's, so a
	// section written in it came out in another order on another computer or saved again after
	// loading, the same game in another file
	std::vector<std::pair<uint32_t, CommonGameObject*>> ById(const std::unordered_map<uint32_t, CommonGameObject*>& idmap)
	{
		std::vector<std::pair<uint32_t, CommonGameObject*>> v(idmap.begin(), idmap.end());
		std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
		return v;
	}

	struct SaveWriter {
		std::string& out;
		const GameSet& gs;
		int depth = 0;

		void line(const char* fmt, ...) {
			out.append(depth, '\t');
			va_list args;
			va_start(args, fmt);
			char buf[2048];
			va_list copy;
			va_copy(copy, args);
			const int n = vsnprintf(buf, sizeof(buf), fmt, copy);
			va_end(copy);
			if (n >= 0 && n < (int)sizeof(buf))
				out.append(buf, n);
			else if (n > 0) {
				std::string big(n + 1, '\0');
				vsnprintf(big.data(), big.size(), fmt, args);
				out.append(big.data(), n);
			}
			va_end(args);
			out += '\n';
		}
	};

	// The sections of wkbai's settings text (Server::aiSettingsText's "name=value" lines) by
	// their names: the players' state, what is disguised or revealed, else the game's settings
	int settingsPart(const std::string& line)
	{
		auto starts = [&](const char* prefix) { return line.rfind(prefix, 0) == 0; };
		if (starts("finished.") || starts("aiScript.") || starts("chatPersonality.") || starts("diplomacyWindow.")
			|| starts("textWindows.") || starts("cameraPath.") || starts("objectiveMarker.") || starts("humanBlueprint."))
			return 1;
		if (starts("disguise.") || starts("fogReveal."))
			return 2;
		return 0;
	}
	const char* const SETTINGS_SECTIONS[3] = { "settings", "players", "visibility" };

	// a file's whole contents (empty if it isn't there)
	std::string readFile(const std::string& path)
	{
		if (!FileExists(path.c_str()))
			return std::string();
		char* text = nullptr;
		int size = 0;
		LoadFile(path.c_str(), &text, &size);
		std::string all(text, size);
		free(text);
		return all;
	}

	// written whole or not at all, on the disk itself (WriteFileWhole): a save written over an older
	// one keeps the older one should the game stop half way (a crash, a full disk, a power cut).
	// Text mode: the line breaks the original's text files have on Windows (as a text stream wrote them)
	bool writeFile(const std::filesystem::path& path, const std::string& text, bool textMode)
	{
#ifdef _WIN32
		if (textMode) {
			std::string crlf;
			crlf.reserve(text.size() + text.size() / 16);
			for (const char c : text) {
				if (c == '\n')
					crlf += '\r';
				crlf += c;
			}
			return WriteFileWhole(path, crlf.data(), crlf.size());
		}
#endif
		(void)textMode;
		return WriteFileWhole(path, text.data(), text.size());
	}

	// The side files of an original-format save, or of an older wkbai save
	const char* const SIDE_FILES[11] = { ".ai.txt", ".env.txt", ".paths.txt", ".history.txt", ".movement.txt", ".ministries.txt", ".discovered.txt", ".intensity.txt", ".trees.txt", ".naval.txt", ".associators.txt" };

	std::string inQuotes(const std::string& s) { return "\"" + s + "\""; }

	// "<count> <id>...", the ids sorted so that the same game gives the same file (they come from hash sets)
	std::string idList(std::vector<uint32_t>& ids)
	{
		std::sort(ids.begin(), ids.end());
		std::string out = std::to_string(ids.size());
		for (uint32_t id : ids)
			out += " " + std::to_string(id);
		return out;
	}

	void writeTrigger(SaveWriter& w, size_t index, const Trigger* trigger)
	{
		w.line("TRIGGER %zu", index);
		w.depth++;
		if (auto* t = dynamic_cast<const TimerTrigger*>(trigger)) {
			w.line("PERIOD %.9g", t->period);
			w.line("REFERENCE_TIME %.9g", t->referenceTime);
		}
		else if (auto* t = dynamic_cast<const AnimationLoopTrigger*>(trigger))
			w.line("REFERENCE_TIME %d", (int)(t->referenceTime * 1000.0f));
		else if (auto* t = dynamic_cast<const AttachmentPointTrigger*>(trigger))
			w.line("REFERENCE_TIME %d", (int)t->referenceTime); // read back as a signed int
		w.depth--;
		w.line("END_TRIGGER");
	}

	void writeOrders(SaveWriter& w, const ServerGameObject* obj)
	{
		const OrderConfiguration& oc = obj->orderConfig;
		if (oc.orders.empty() && oc.nextOrderId == 0)
			return;
		w.line("ORDER_CONFIGURATION");
		w.depth++;
		w.line("UNIQUE_ORDER_ID %d", oc.nextOrderId);
		for (const Order& order : oc.orders) {
			w.line("ORDER %s", inQuotes(w.gs.orders.getString(order.blueprint)).c_str());
			w.depth++;
			w.line("PROCESS_STATE %d", order.state);
			w.line("ORDER_ID %d", order.id);
			w.line("UNIQUE_TASK_ID %d", order.nextTaskId);
			w.line("CURRENT_TASK %d", order.currentTask);
			for (const auto& task : order.tasks) {
				w.line("TASK %s", inQuotes(w.gs.tasks.getString(task->blueprint)).c_str());
				w.depth++;
				w.line("TASK_ID %d", task->id);
				w.line("PROCESS_STATE %d", task->state);
				if (const ServerGameObject* target = task->target.get())
					w.line("TARGET %u", target->id);
				w.line("PROXIMITY %.9g", task->proximity);
				w.line("PROXIMITY_SATISFIED %d", (int)task->proximitySatisfied);
				w.line("TRIGGERS_STARTED %d", (int)task->triggersStarted);
				w.line("FIRST_EXECUTION %d", (int)task->firstExecution);
				w.line("START_SEQUENCE_EXECUTED %d", (int)task->startSequenceExecuted);
				w.line("DESTINATION %.9g %.9g", task->destination.x, task->destination.z);
				w.line("LAST_DESTINATION_VALID %d", (int)task->lastDestinationValid);
				if (auto* spawn = dynamic_cast<const SpawnTask*>(task.get()); spawn && spawn->toSpawn)
					w.line("SPAWN_BLUEPRINT %s", spawn->toSpawn->getFullName().c_str());
				for (size_t i = 0; i < task->triggers.size(); i++)
					writeTrigger(w, i, task->triggers[i].get());
				w.depth--;
				w.line("END_TASK");
			}
			w.depth--;
			w.line("END_ORDER");
		}
		w.depth--;
		w.line("END_ORDER_CONFIGURATION");
	}

	void writeObject(SaveWriter& w, Server& server, const ServerGameObject* obj)
	{
		const char* cls = Tags::GAMEOBJCLASS_tagDict.getStringFromID(obj->blueprint->bpClass);
		const bool isLevel = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_LEVEL;
		// the level without its type, as the original (PREDEC names it)
		if (isLevel)
			w.line("%s %u", cls, obj->id);
		else
			w.line("%s %u %s", cls, obj->id, inQuotes(obj->blueprint->name).c_str());
		w.depth++;
		// a building's order for the units it spawns (its rally point), first as in WKB.exe's saves:
		// the command's name (under PARAM_ORDER_BLUEPRINT_NAME, as WKB.exe writes it: its "Train" is
		// a command only) and the target's id or the place (not written before: a loaded game's new
		// peasants stood idle)
		if (obj->spawnedUnitCommand >= 0 && obj->spawnedUnitCommand < (int)w.gs.commands.size()) {
			const uint32_t target = obj->spawnedUnitTarget.objid;
			const bool hasTarget = target != 0 && target != 0xFFFFFFFFu;
			if (hasTarget || obj->spawnedUnitDestination.x >= 0.0f) {
				w.line("PARAM_BLOCK");
				w.depth++;
				w.line("PARAM_ORDER_BLUEPRINT_NAME %s", inQuotes(w.gs.commands.getString(obj->spawnedUnitCommand)).c_str());
				if (hasTarget)
					w.line("PARAM_OBJECT_ID %u", target);
				else
					w.line("PARAM_DESTINATION %.9g %.9g", obj->spawnedUnitDestination.x, obj->spawnedUnitDestination.z);
				w.depth--;
				w.line("END_OF_PARAM_BLOCK");
			}
		}
		if (obj->blueprint->subtypeNames.size() > 0) {
			const std::string& subtype = obj->blueprint->subtypeNames.getString(obj->subtype);
			if (obj->appearance >= 0 && obj->appearance < (int)w.gs.appearances.names.size())
				w.line("APPEARANCE %s %s", inQuotes(subtype).c_str(), inQuotes(w.gs.appearances.names.getString(obj->appearance)).c_str());
			else
				w.line("SUBTYPE %s", inQuotes(subtype).c_str());
		}
		const bool isPlayer = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER;
		if (!isLevel && !isPlayer) { // as the original: levels and players have no place
			w.line("POSITION %.9g %.9g %.9g", obj->position.x, obj->position.y, obj->position.z);
			w.line("ORIENTATION %.9g %.9g %.9g", obj->orientation.x, obj->orientation.y, obj->orientation.z);
			if (obj->animationIndex > 0 && obj->animationIndex < (int)w.gs.animations.names.size())
				w.line("ANIMATION_STATE %s %d %d %.9g 0", inQuotes(w.gs.animations.names.getString(obj->animationIndex)).c_str(),
					obj->animationVariant, (int)(obj->animStartTime * 1000.0f), obj->animSpeed);
		}
		if (isPlayer) {
			w.line("COLOUR_INDEX %d", obj->color);
			const Vector3& cp = obj->playerStartCameraPosition;
			const Vector3& co = obj->playerStartCameraOrientation;
			w.line("START_CAMERA_POS %.9g %.9g %.9g", cp.x, cp.y, cp.z);
			w.line("START_CAMERA_ORIENTATION %.9g %.9g", co.x, co.y);
		}
		if (!obj->name.empty()) {
			if (w.gs.version >= GameSet::GSVERSION_WKBATTLES && isPlayer) {
				// the Battles player name: its length and character codes (the name is UTF-8 here)
				// as UTF-16 code units on every system (wchar_t is 4 bytes on Linux and macOS: a
				// character past U+FFFF was one code there, two on Windows), at most 255 (the
				// count is read as a byte), a bad byte as U+FFFD
				std::vector<uint16_t> units;
				const std::string& s = obj->name;
				for (size_t i = 0; i < s.size();) {
					const uint8_t b = (uint8_t)s[i];
					const int n = b < 0x80 ? 1 : (b >> 5) == 6 ? 2 : (b >> 4) == 14 ? 3 : (b >> 3) == 30 ? 4 : 0;
					uint32_t c = n == 1 ? b : n == 2 ? (b & 31) : n == 3 ? (b & 15) : (b & 7);
					bool ok = n > 0 && i + n <= s.size();
					for (int k = 1; ok && k < n; k++) {
						const uint8_t t = (uint8_t)s[i + k];
						ok = (t >> 6) == 2;
						c = c << 6 | (t & 63);
					}
					if (!ok || c > 0x10FFFF || (c >= 0xD800 && c < 0xE000)) {
						c = 0xFFFD;
						i += 1;
					}
					else
						i += n;
					const size_t need = c >= 0x10000 ? 2 : 1;
					if (units.size() + need > 255)
						break;
					if (c >= 0x10000) {
						units.push_back((uint16_t)(0xD800 + ((c - 0x10000) >> 10)));
						units.push_back((uint16_t)(0xDC00 + ((c - 0x10000) & 1023)));
					}
					else
						units.push_back((uint16_t)c);
				}
				std::string codes;
				for (uint16_t u : units)
					codes += " " + std::to_string((int)u);
				w.line("NAME %zu%s", units.size(), codes.c_str());
			}
			else
				w.line("NAME %s", inQuotes(obj->name).c_str());
		}
		// every item the object holds, 0 or its start value included: a missing item reads as the
		// blueprint's start value, and a conversion (militia back to peasant) swaps the blueprint
		// but keeps the items, so a held 0 and a missing item read differently after one (a wkbai
		// save's timing section says "H" for the loader to keep them so)
		for (const auto& [item, value] : obj->items)
			w.line("ITEM %s %.9g", inQuotes(w.gs.items.names.getString(item)).c_str(), value);
		if (obj->disableCount > 0)
			w.line("DISABLE_COUNT %d", obj->disableCount);
		if (obj->flags & ServerGameObject::fTerminated)
			w.line("TERMINATED");
		if (obj->flags & ServerGameObject::fPlayerTerminated)
			w.line("PLAYER_TERMINATED");
		for (const auto& rect : obj->cityRectangles)
			w.line("RECTANGLE %d %d %d %d", rect.xStart, rect.yStart, rect.xEnd, rect.yEnd);
		if (!obj->zoneTiles.empty()) {
			std::string tiles;
			for (const auto& [x, z] : obj->zoneTiles)
				tiles += " " + std::to_string(x) + " " + std::to_string(z);
			w.line("TILES %zu%s", obj->zoneTiles.size(), tiles.c_str());
		}
		std::vector<std::string> reactions;
		for (const Reaction* r : obj->individualReactions)
			reactions.push_back(w.gs.reactions.getString(r));
		std::sort(reactions.begin(), reactions.end());
		for (const std::string& r : reactions)
			w.line("INDIVIDUAL_REACTION %s", inQuotes(r).c_str());
		std::vector<std::pair<std::string, std::string>> associates; // sorted by category, a hash map too
		for (const auto& [category, set] : obj->associates) {
			std::vector<uint32_t> ids;
			for (const SrvGORef& ref : set)
				if (const ServerGameObject* other = ref.get())
					ids.push_back(other->id);
			if (!ids.empty())
				associates.emplace_back(w.gs.associations.names.getString(category), idList(ids));
		}
		std::sort(associates.begin(), associates.end());
		for (const auto& [category, ids] : associates)
			w.line("ASSOCIATE %s %s", inQuotes(category).c_str(), ids.c_str());
		writeOrders(w, obj);

		// the level's terrain, as the original: a LANDSCAPE object holding the MAP, before the players
		if (isLevel && !server.mapFile.empty()) {
			w.line("LANDSCAPE %u", server.landscapeId);
			w.depth++;
			w.line("MAP %s", inQuotes(server.mapFile).c_str());
			w.depth--;
			w.line("END_LANDSCAPE");
		}
		for (const auto& [type, children] : obj->children)
			for (const CommonGameObject* child : children) {
				const ServerGameObject* c = child->dyncast<ServerGameObject>();
				if (!c->deleted)
					writeObject(w, server, c);
			}
		// after the children, as the original: the work orders name cities
		if (obj->aiController.planBlueprint || !obj->aiController.workOrderInstances.empty() || !obj->aiController.commissionInstances.empty()) {
			w.line("AI_CONTROLLER");
			w.depth++;
			if (obj->aiController.planBlueprint) {
				// (its progress: the aistate section's "plan", AIController::stateText)
				w.line("MASTER_PLAN %s", inQuotes(w.gs.plans.getString(obj->aiController.planBlueprint)).c_str());
				w.line("END_MASTER_PLAN");
			}
			// the running commissions, as the original: their requirements by name in the
			// blueprint's order, with the foundations under construction
			for (const auto& ci : obj->aiController.commissionInstances) {
				const ServerGameObject* handler = ci.handlerObject.get();
				if (!handler || !ci.blueprint)
					continue;
				w.line("COMMISSION %s %u", inQuotes(w.gs.commissions.getString(ci.blueprint)).c_str(), handler->id);
				w.depth++;
				if (ci.forceBalance)
					w.line("FORCE_BALANCE");
				for (const auto& req : ci.blueprint->characterRequirements) {
					w.line("REQUIREMENT CHARACTER_REQUIREMENT %s", inQuotes(w.gs.characterLadders.getString(req.ladder)).c_str());
					w.line("END_REQUIREMENT");
				}
				for (size_t r = 0; r < ci.blueprint->buildingRequirements.size(); r++) {
					const auto* bp = ci.blueprint->buildingRequirements[r].bpBuilding;
					w.line("REQUIREMENT BUILDING_REQUIREMENT %s", inQuotes(bp ? bp->name : std::string()).c_str());
					w.depth++;
					if (r < ci.buildingReqInsts.size())
						for (const SrvGORef& f : ci.buildingReqInsts[r].foundations)
							if (f.get())
								w.line("FOUNDATION %u", f.get()->id);
					w.depth--;
					w.line("END_REQUIREMENT");
				}
				w.depth--;
				w.line("END_COMMISSION");
			}
			for (const auto& woi : obj->aiController.workOrderInstances) {
				const ServerGameObject* city = woi.city.get();
				int finder = -1;
				for (size_t i = 0; i < w.gs.objectFinderDefinitions.size(); i++)
					if (w.gs.objectFinderDefinitions[i] == woi.unitFinder) { finder = (int)i; break; }
				if (city && finder >= 0 && woi.workOrder) {
					w.line("WORK_ORDER %u %s %s", city->id, inQuotes(w.gs.objectFinderDefinitions.getString(finder)).c_str(),
						inQuotes(w.gs.workOrders.getString(woi.workOrder)).c_str());
					w.line("END_WORK_ORDER");
				}
			}
			w.depth--;
			w.line("END_AI_CONTROLLER");
		}
		if (isLevel) {
			// the game state kept at the level: aliases and diplomacy, after the objects they name
			for (const auto& [alias, set] : server.aliases) {
				std::vector<uint32_t> ids;
				for (const CmnGORef& ref : set)
					if (const CommonGameObject* other = ref.getFrom(&server))
						ids.push_back(other->id);
				if (!ids.empty())
					w.line("ALIAS %s %s", inQuotes(w.gs.aliases.names.getString(alias)).c_str(), idList(ids).c_str());
			}
			// every pair of players, as the original writes them (the default status too: with
			// only the pairs set, its loader stayed on its loading screen)
			std::vector<const ServerGameObject*> players;
			for (const auto& [type, children] : obj->children)
				for (const CommonGameObject* child : children)
					if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && !child->dyncast<ServerGameObject>()->deleted)
						players.push_back(child->dyncast<ServerGameObject>());
			std::sort(players.begin(), players.end(), [](auto* a, auto* b) { return a->id < b->id; });
			for (size_t i = 0; i < players.size(); i++)
				for (size_t j = i + 1; j < players.size(); j++) {
					const int status = server.getDiplomaticStatus((CommonGameObject*)players[i], (CommonGameObject*)players[j]);
					w.line("DIPLOMATIC_STATUS_BETWEEN %u %u %s", players[i]->id, players[j]->id, inQuotes(w.gs.diplomaticStatuses.names.getString(status)).c_str());
				}
			// the offers standing (WKB.exe's keyword; from, to, the status offered)
			for (const auto& [pair, status] : server.diplomaticOffers)
				if (status >= 0 && status < (int)w.gs.diplomaticStatuses.names.size())
					w.line("DIPLOMATIC_OFFER %u %u %s", pair.first, pair.second, inQuotes(w.gs.diplomaticStatuses.names.getString(status)).c_str());
		}
		w.depth--;
		if (isLevel) // as the original: with its id
			w.line("END_%s %u", cls, obj->id);
		else
			w.line("END_%s", cls);
	}
}

bool Server::saveGame(const char* filename)
{
	return saveGameTo(filename, nullptr);
}

bool Server::saveGameToMemory(std::string& out)
{
	return saveGameTo(nullptr, &out);
}

bool Server::saveGameTo(const char* filename, std::string* memory)
{
	if (!level || !gameSet)
		return false;
	const std::filesystem::path path = filename ? PathFromUtf8(filename) : std::filesystem::path();
	std::error_code ec;
	if (filename)
		std::filesystem::create_directories(path.parent_path(), ec);
	std::string world;
	world.reserve(4 << 20);
	SaveWriter w{ world, *gameSet };
	w.line("FORMAT SCENARIO");
	w.line("VERSION 1.0");
	w.line("MODE TEXT");
	w.line("");
	w.line("GAME_SET %s", inQuotes(gameSetFile).c_str());
	w.line("");
	std::string humans;
	for (const SrvGORef& player : clientPlayerObjects)
		humans += " " + std::to_string(player.get() ? player.get()->id : 0);
	// a level lists every player a human can take (as read); a game, the ones playing
	if (savingLevel && !humanPlayerIds.empty()) {
		std::vector<uint32_t> listed;
		for (uint32_t id : humanPlayerIds)
			if (ServerGameObject* p = findObject(id); p && !p->deleted)
				listed.push_back(id);
		humans.clear();
		for (uint32_t id : listed)
			humans += " " + std::to_string(id);
		w.line("GAME_TYPE 4");
		w.line("NUM_HUMAN_PLAYERS %zu%s", listed.size(), humans.c_str());
	}
	else {
		w.line("GAME_TYPE %d", savingLevel ? 4 : (gameType == 4 ? 1 : gameType));
		w.line("NUM_HUMAN_PLAYERS %zu%s", clientPlayerObjects.size(), humans.c_str());
	}
	w.line("");
	// as the original's header (a level has 0 and 0.00)
	w.line("UPDATE_ID 0");
	w.line("NEXT_UPDATE_TIME_STAMP %.9g", savingLevel ? 0.0f : timeManager.currentTime);
	w.line("");
	w.line("RANDOM_SEED %u", g_simRandom.state);
	w.line("");
	w.line("TIME_MANAGER_STATE");
	w.depth++;
	w.line("CURRENT_TIME %.9g", timeManager.currentTime);
	w.line("PREVIOUS_TIME %.9g", timeManager.previousTime);
	w.line("ELAPSED_TIME %.9g", timeManager.elapsedTime);
	w.line("PAUSED %d", (int)timeManager.paused);
	w.line("LOCK_COUNT %u", timeManager.lockCount + timeManager.scriptLocks + 1); // as the original: saving holds a lock, which the loader releases
	w.depth--;
	w.line("END_TIME_MANAGER_STATE");
	w.line("");
	// (the landscape's id is given when the game is loaded, Server::loadSaveGame: given here, the first
	// save took an id, and every object made after it had another id than in the same game unsaved)
	if (!landscapeId)
		landscapeId = nextUniqueId++;
	w.line("NEXT_UNIQUE_ID %u", nextUniqueId);
	w.line("");
	// PREDEC: every object's type and id before the tree, as the original writes them (its loader
	// makes the objects from it; without it the original crashed loading a level). One line per
	// type, wrapped as the original's (at about 1800 characters, going on after two tabs)
	{
		std::map<std::pair<int, std::string>, std::vector<uint32_t>> byType;
		std::vector<const ServerGameObject*> todo{ level->dyncast<ServerGameObject>() };
		while (!todo.empty()) {
			const ServerGameObject* o = todo.back();
			todo.pop_back();
			if (o->blueprint->bpClass != Tags::GAMEOBJCLASS_LEVEL)
				byType[{ o->blueprint->bpClass, o->blueprint->name }].push_back(o->id);
			for (const auto& [type, children] : o->children)
				for (const CommonGameObject* child : children)
					if (const ServerGameObject* c = child->dyncast<ServerGameObject>(); !c->deleted)
						todo.push_back(c);
		}
		w.line("PREDEC");
		w.depth++;
		const ServerGameObject* lvl = level->dyncast<ServerGameObject>();
		w.line("LEVEL %s 1 %u", inQuotes(lvl->blueprint->name).c_str(), lvl->id);
		if (!mapFile.empty())
			w.line("LANDSCAPE \"Standard\" 1 %u", landscapeId);
		for (auto& [type, ids] : byType) {
			std::sort(ids.begin(), ids.end());
			// as the original: each id followed by a space, and a line broken after the id that
			// takes it (with its tab) past 1800 characters. Its reader tells a line that goes on by
			// that length: wrapped shorter, it stayed on its loading screen.
			std::string text = std::string(" ") + Tags::GAMEOBJCLASS_tagDict.getStringFromID(type.first) + " " + inQuotes(type.second) + " " + std::to_string(ids.size()) + " ";
			for (size_t k = 0; k < ids.size(); k++) {
				text += std::to_string(ids[k]) + " ";
				if (1 + text.size() > 1800 && k + 1 < ids.size()) {
					w.line("%s", text.c_str());
					text = "\t ";
				}
			}
			w.line("%s", text.c_str());
		}
		w.depth--;
		w.line("END_PREDEC");
		w.line("");
	}
	writeObject(w, *this, level->dyncast<ServerGameObject>());
	// the pending scripted sequences, as the original (after the level)
	w.line("");
	auto ids = [](const std::vector<SrvGORef>& objs) {
		std::string s;
		size_t n = 0;
		for (const SrvGORef& r : objs)
			if (r.get()) { s += " " + std::to_string(r.get()->id); n++; }
		return std::to_string(n) + s;
	};
	for (const auto& [at, ds] : delayedSequences) {
		const ServerGameObject* executor = ds.executor.get();
		if (!ds.actionSequence || !executor)
			continue;
		w.line("DELAYED_SEQUENCE_EXECUTION %.9g %s %u %s 1", at, inQuotes(w.gs.actionSequences.getString(ds.actionSequence)).c_str(),
			executor->id, ids(ds.selfs).c_str());
	}
	w.line("");
	for (int repeat = 0; repeat < 2; repeat++)
		for (const auto& ops : repeat ? repeatOverPeriodSequences : overPeriodSequences) {
			const ServerGameObject* executor = ops.executor.get();
			if (!ops.actionSequence || !executor)
				continue;
			w.line("%s %s %u %.9g %.9g %d %d %s", repeat ? "REPEAT_SEQUENCE_OVER_PERIOD" : "EXECUTE_SEQUENCE_OVER_PERIOD",
				inQuotes(w.gs.actionSequences.getString(ops.actionSequence)).c_str(), executor->id, ops.startTime, ops.period,
				ops.numTotalExecutions, ops.numExecutionsDone, ids(ops.remainingObjects).c_str());
		}
	// the human's client state, as the original ends every level and save: its camera, here the
	// player's start camera (the original's loader waited forever on its loading screen without it)
	{
		std::vector<uint32_t> clients;
		if (savingLevel && !humanPlayerIds.empty())
			clients.push_back(humanPlayerIds.front());
		else
			for (const SrvGORef& player : clientPlayerObjects)
				if (player.get())
					clients.push_back(player.get()->id);
		for (uint32_t id : clients)
			if (const ServerGameObject* player = findObject(id)) {
				const Vector3& cp = player->playerStartCameraPosition;
				const Vector3& co = player->playerStartCameraOrientation;
				w.line("");
				w.line("CLIENT_STATE %u", id);
				w.line("UPDATE_ID 0");
				w.line("CAMERA_POSITION %.9g %.9g %.9g %.9g %.9g", cp.x, cp.y, cp.z, co.x, co.y);
				w.line("END_CLIENT_STATE");
			}
	}
	// wkbai's own state, none in a level:
	// - the game's settings (the lobby's that the world doesn't hold, the AI's options, cheat
	//   mode), the players' state (Lua AIs, game over, chat personalities, diplomacy buttons) and
	//   the disguises and fog reveals: Server::aiSettingsText (before 2026-11-07 the scripts only;
	//   the play test: a loaded game lost its cheat mode);
	// - day and night, seasons and weather (or only the game's sky);
	// - the workers' attachment paths (RestoreAttachmentPath), a line "<object> <order id> <task
	//   id> <target> <path> <point> <tried>" each, then (since 2026-11-22) "<n> <x y z>..." the
	//   points as worked out when the path was chosen (the target may have changed since: a felled
	//   tree's points differ from the standing one's);
	// - the unit history (UnitHistory);
	// - since 2026-11-22, so that a loaded game plays as the saved one would have (a lockstep
	//   guest joining from a snapshot; test 129): the levelled ground, each AI controller's state
	//   with its plan's progress, the exact animation and loop times, what the TASK blocks leave
	//   out (the ground, aistate, timing and tasks sections, below).
	std::string settings, environmentText, paths, history, movements, government, discovered, intensity, trees, naval, associators, ground, aiStates, timing, tasksText, indexedText;
	if (!savingLevel) {
		const auto byId = ById(idmap); // (every section below in the objects' order by id)
		// what the world's TASK blocks leave out (wkbai's own): "<object> <JSON>" a line each,
		// the object's walks counted and per task (by order and task id) its retries, its attack
		// path, a move's stop, a reference task's walks seen and shore, a turn's point to face, a
		// missile's flight (without it a loaded unit didn't turn to its right-drag's end)
		for (const auto& [id, cobj] : byId) {
			const ServerGameObject* obj = (const ServerGameObject*)cobj;
			if (!obj || obj->deleted)
				continue;
			nlohmann::json j = nlohmann::json::object();
			if (obj->movementController.m_walksStarted)
				j["w"] = obj->movementController.m_walksStarted;
			nlohmann::json list = nlohmann::json::array();
			auto v3 = [](const Vector3& v) { return nlohmann::json::array({ v.x, v.y, v.z }); };
			for (const Order& order : obj->orderConfig.orders)
				for (const auto& task : order.tasks) {
					nlohmann::json t = nlohmann::json::object();
					if (task->resumedUnchecked) t["ru"] = true;
					if (task->shortWalks) t["sw"] = task->shortWalks;
					if (task->failedSearches) t["fs"] = task->failedSearches;
					// (loading takes it as PROXIMITY_SATISFIED: written where it isn't, either way; a
					// woodcutter there but not "arrived" came back arrived and chopped on where the
					// saved one walked to its next tree, test 130 seed 99 at step 24000)
					if (task->loadedArrived != task->proximitySatisfied) t["la"] = task->loadedArrived;
					if (task->nextMoveAttempt != 0.0f) t["nm"] = task->nextMoveAttempt;
					if (task->attackPath != -1 || task->attackPathOf) t["ap"] = nlohmann::json::array({ task->attackPath, task->attackPathOf });
					if (auto* m = dynamic_cast<const MoveTask*>(task.get()); m && m->stopChosen)
						t["stop"] = nlohmann::json::array({ v3(m->stopAt), v3(m->stopFor) });
					if (auto* r = dynamic_cast<const ObjectReferenceTask*>(task.get())) {
						if (r->wallCheckAt != 0.0f) t["wc"] = r->wallCheckAt;
						if (r->walksSeenSet) t["ws"] = r->walksSeen;
						if (r->shoreSet) t["shore"] = nlohmann::json::array({ v3(r->shoreGoal), v3(r->shoreFor) });
					}
					if (auto* f = dynamic_cast<const FaceTowardsTask*>(task.get()); f && f->hasFaceTo)
						t["face"] = v3(f->faceTo);
					if (auto* ms = dynamic_cast<const MissileTask*>(task.get())) {
						nlohmann::json passes = nlohmann::json::array();
						for (const auto& [o, through] : ms->msPassesThrough)
							passes.push_back({ o, through });
						t["ms"] = nlohmann::json::array({ ms->msStartTime, v3(ms->msInitialPosition), v3(ms->msInitialVelocity), v3(ms->msPrevPosition), ms->msLanded, passes });
					}
					if (auto* sp = dynamic_cast<const SpawnTask*>(task.get()); sp && (sp->isSpawned || sp->aiCommissioner.get()))
						t["sp"] = nlohmann::json::array({ sp->isSpawned, sp->aiCommissioner.objid });
					if (!t.empty())
						list.push_back({ order.id, task->id, t });
				}
			if (!list.empty())
				j["t"] = list;
			// the patrols walked (NETSRVMSG_PATROL): [order id, the point headed for, [points]]
			// each (without them a loaded patrol, a snapshot's guest's too, ended at its point)
			nlohmann::json patrols = nlohmann::json::array();
			for (const Order& order : obj->orderConfig.orders)
				if (!order.patrolPoints.empty()) {
					nlohmann::json points = nlohmann::json::array();
					for (const Vector3& pt : order.patrolPoints)
						points.push_back(v3(pt));
					patrols.push_back({ order.id, order.patrolNext, points });
				}
			if (!patrols.empty())
				j["p"] = patrols;
			// the orders that end with their running task, another order waiting behind an
			// uninterruptible loop (Order::finishAfterTask; a loaded one cycled on and the order
			// behind it never came)
			nlohmann::json finishing = nlohmann::json::array();
			for (const Order& order : obj->orderConfig.orders)
				if (order.finishAfterTask)
					finishing.push_back(order.id);
			if (!finishing.empty())
				j["fa"] = finishing;
			// had orders at its last step (OrderConfiguration::process): "On Idle" when the last
			// one is gone at the next (a loaded unit whose order ended at the saved step never
			// went idle); and the dummy it trained at, to step away from at the next step
			if (obj->orderConfig.busy)
				j["b"] = true;
			if (obj->orderConfig.stepAwayFrom)
				j["sa"] = obj->orderConfig.stepAwayFrom;
			// a building's rally target's place as last seen (SpawnTask::onUpdate): where a new
			// unit looks for another tree once the target is felled; the loading took the target's
			// place then, or the building's with the target gone (a snapshot's guest picked
			// another tree)
			if (obj->spawnedUnitCommand >= 0 && obj->spawnedUnitTargetPlace.x >= 0.0f)
				j["rp"] = v3(obj->spawnedUnitTargetPlace);
			// a formation's places and form-up (FormationController::saveText), a member's pace
			// to its place: a loaded formation formed up again from scratch, its members took
			// other places than the saved game's (a snapshot's guest went out of step)
			if (obj->blueprint && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
				if (const std::string fc = obj->formationController.saveText(); !fc.empty())
					j["fc"] = nlohmann::json::parse(fc);
			if (obj->formationPace != 1.0f)
				j["fp"] = obj->formationPace;
			// a search that found no way at the step's end (MovementController::runPathSearches):
			// the unit's task hears of it at the next step (Order.cpp, takeSearchFailed)
			if (obj->movementController.m_searchFailed)
				j["sf"] = true;
			// a walk stopped under half a second ago (ServerGameObject::stopMovement): a walk
			// starting again goes on from its phase, not from its first frame
			if (obj->lastWalkStop >= 0.0f && timeManager.currentTime - obj->lastWalkStop < 0.5f)
				j["lw"] = nlohmann::json::array({ obj->lastWalkAnim, obj->lastWalkAnimStart, obj->lastWalkAnimSpeed, obj->lastWalkStop });
			if (!j.empty())
				tasksText += std::to_string(obj->id) + " " + j.dump() + "\n";
		}
		// the indexed items (SET_INDEXED_ITEM: one player's "Relationship" to another, ...), which the
		// original's format has no place for: without them a loaded game forgot them all (a ministry
		// game saved 10 minutes in played another game from its first step, test 130 seed 1)
		{
			std::vector<uint32_t> ids;
			for (const auto& [id, cobj] : idmap)
				if (cobj && !((const ServerGameObject*)cobj)->deleted && !cobj->indexedItems.empty())
					ids.push_back(id);
			std::sort(ids.begin(), ids.end());
			for (uint32_t id : ids)
				for (const auto& [key, value] : idmap.at(id)->indexedItems)
					if (value != 0.0f && key.first >= 0 && (size_t)key.first < gameSet->items.names.size()) {
						char line[96];
						snprintf(line, sizeof(line), "%u %d %.9g ", id, key.second, value);
						indexedText += line + gameSet->items.names.getString(key.first) + "\n";
					}
		}
		// the times the world has in whole milliseconds (the original's format), exactly, and what
		// its ANIMATION_STATE leaves out: "A <object> <animation start> <clamped> <synchronised
		// task>" (a wall's construction plays to its task's progress: without it a loaded one
		// looped on its own and was built at another step) and "T <object> <order id> <task id>
		// <trigger> <reference time> <fired>" for the animation loops
		for (const auto& [id, cobj] : byId) {
			const ServerGameObject* obj = (const ServerGameObject*)cobj;
			if (!obj || obj->deleted)
				continue;
			char line[128];
			if (obj->animationIndex > 0) {
				snprintf(line, sizeof(line), "A %u %.9g %d %d\n", obj->id, obj->animStartTime, (int)obj->animClamped, obj->animSynchronizedTask);
				timing += line;
			}
			// "S <object> <scale>": its size, drawn at random when it was made (between the
			// blueprint's SCALE_VARY bounds) or set by SET_SCALE. The original's format has no
			// place for it: a loaded unit drew another, and its arrows left from another height
			// (test 130 seed 3 at 60000)
			if (const GameObjBlueprint* bp = obj->blueprint; bp && (bp->minScaleVary != bp->maxScaleVary
				|| obj->scale != bp->scaleAppearance * bp->minScaleVary)) {
				snprintf(line, sizeof(line), "S %u %.9g %.9g %.9g\n", obj->id, obj->scale.x, obj->scale.y, obj->scale.z);
				timing += line;
			}
			for (const Order& order : obj->orderConfig.orders)
				for (const auto& task : order.tasks)
					for (size_t i = 0; i < task->triggers.size(); i++)
						if (auto* t = dynamic_cast<const AnimationLoopTrigger*>(task->triggers[i].get())) {
							snprintf(line, sizeof(line), "T %u %d %d %zu %.9g %d\n", obj->id, order.id, task->id, i, t->referenceTime, (int)t->synchFired);
							timing += line;
						}
		}
		// the AI's chases and give-ups (Order.cpp, kiting): "C" and "G" lines
		timing += ChaseSaveText();
		// the path finding's group fields still in use: "F" lines
		timing += MovementController::groupFieldsSaveText();
		// "O <tile> <object>...": a tile's objects in the order they came onto it, where that isn't
		// by id (a loaded game's are by id, else). The radius searches walk them in that order, and
		// what they add up (THE_OTHER_SIDE_OF's centre) came out a bit apart: a loaded skirmish
		// marker faced another way (test 130 humans seed 64 at 70000)
		if (tiles && terrain) {
			const auto [tw, th] = terrain->getNumPlayableTiles();
			for (int ti = 0; ti < tw * th; ti++) {
				std::vector<uint32_t> ids;
				for (const CmnGORef& ref : tiles[ti].objList)
					if (CommonGameObject* o = findObject(ref.objid); o && !((ServerGameObject*)o)->deleted)
						ids.push_back(ref.objid);
				if (std::is_sorted(ids.begin(), ids.end()))
					continue;
				std::string line = "O " + std::to_string(ti);
				for (uint32_t id : ids)
					line += " " + std::to_string(id);
				timing += line + "\n";
			}
		}
		// the players' AI controllers' own state (AIController::stateText): "<player id> <JSON>" a line each
		for (const auto& [id, cobj] : byId) {
			const ServerGameObject* obj = (const ServerGameObject*)cobj;
			if (obj && !obj->deleted && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER) {
				const std::string state = obj->aiController.stateText();
				if (!state.empty())
					aiStates += std::to_string(id) + " " + state + "\n";
			}
		}
		// the ground levelled under the buildings placed (levelTerrainUnder): without it a loaded
		// game stood its units on the map as it was
		ground = levelledSaveText();
		movements = movementSaveText();
		// the players' memory of the trees under the fog of war (FogOfWar)
		trees = treeMemorySaveText();
		discovered = DiscoveredSaveText();
		intensity = intensityMaps.saveText();
		government = ministries.saveText();
		// the AIs' navies: ferries, colonies, route cogs (Naval::SaveText)
		naval = Naval::SaveText();
		associators = associatorsSaveText();
		settings = aiSettingsText();
		const EnvironmentSettings& es = environment.settings;
		if (environment.enabled() || environment.windOn() || environment.tidesOn() || es.skyWeather != 0 || es.skyCover != 45)
			environmentText = environment.saveText();
		// the night's sight as the last environment update left it (once a second): "nightsight
		// <factor> <width> <height> <lit blocks>". Without it a loaded game saw at full range until
		// the next update, and an AI army saw a peasant the saved game's didn't (test 130 seed 8)
		if (!environmentText.empty() && nightSight.active()) {
			char head[64];
			snprintf(head, sizeof(head), "nightsight %.9g %d %d", nightSight.factor, nightSight.width, nightSight.height);
			environmentText += head;
			for (size_t i = 0; i < nightSight.lit.size(); i++)
				if (nightSight.lit[i])
					environmentText += " " + std::to_string(i);
			environmentText += "\n";
		}
		for (const auto& [id, cobj] : byId) {
			const ServerGameObject* obj = (const ServerGameObject*)cobj;
			if (obj->deleted)
				continue;
			for (const Order& order : obj->orderConfig.orders)
				for (const auto& task : order.tasks)
					if (task->pathChosen) {
						char line[96];
						snprintf(line, sizeof(line), "%u %d %d %u %d %zu %d %zu", obj->id, order.id, task->id, task->pathTargetId,
							task->pathNo, task->pathStep, (int)task->pathStepTried, task->pathPoints.size());
						paths += line;
						for (const Vector3& p : task->pathPoints) {
							snprintf(line, sizeof(line), " %.9g %.9g %.9g", p.x, p.y, p.z);
							paths += line;
						}
						paths += "\n";
					}
		}
		history = UnitHistory::saveText(*this);
		// the intensity maps (IntensityMaps): what the players had seen, the maps on
		intensity = intensityMaps.saveText();
	}

	auto sidePath = [&](const char* ext) { std::filesystem::path side = path; side += ext; return side; };
	// (in memory: wkbai's file, everything in it, whatever the setting)
	const bool original = !memory && (savingLevel || saveOriginalFormat || g_settings.value("saveFormat", std::string()) == "original");
	if (original) {
		// the original's format (text mode: its line breaks), with wkbai's state beside it in
		// <save>.ai.txt, .env.txt, .paths.txt, .history.txt, .movement.txt, .ministries.txt,
		// .discovered.txt and .intensity.txt (none for a level)
		const bool ok = writeFile(path, world, true);
		const std::string* sides[11] = { &settings, &environmentText, &paths, &history, &movements, &government, &discovered, &intensity, &trees, &naval, &associators };
		for (int i = 0; i < 11; i++) {
			if (!sides[i]->empty())
				writeFile(sidePath(SIDE_FILES[i]), *sides[i], false);
			else
				std::filesystem::remove(sidePath(SIDE_FILES[i]), ec);
		}
		return ok;
	}
	// wkbai's save file: every part a section, in the order the loader applies them
	SaveFile file;
	file.add("world", 1, std::move(world));
	{
		std::string parts[3];
		size_t start = 0;
		while (start < settings.size()) {
			size_t end = settings.find('\n', start);
			if (end == std::string::npos)
				end = settings.size();
			const std::string line = settings.substr(start, end - start);
			start = end + 1;
			if (!line.empty())
				parts[settingsPart(line)] += line + "\n";
		}
		for (int i = 0; i < 3; i++)
			file.add(SETTINGS_SECTIONS[i], 1, std::move(parts[i]));
	}
	file.add("environment", 1, std::move(environmentText));
	file.add("paths", 1, std::move(paths));
	file.add("history", 1, std::move(history));
	file.add("movement", 1, std::move(movements));
	file.add("ai", 1, std::move(government));
	file.add("discovered", 1, std::move(discovered));
	file.add("intensity", 1, std::move(intensity));
	file.add("treeMemory", 1, std::move(trees));
	file.add("naval", 1, std::move(naval));
	file.add("associators", 1, std::move(associators));
	file.add("ground", 1, std::move(ground));
	file.add("aistate", 1, std::move(aiStates));
	// "H": the items as held, to be kept so on loading (server.cpp)
	file.add("timing", 1, "H\n" + timing);
	file.add("tasks", 1, std::move(tasksText));
	file.add("indexed", 1, std::move(indexedText));
	// the AI Generals the game set was read with (the AI General Editor's, a host's): the game
	// goes on with them when loaded, whatever this computer's folder has by then
	if (!savingLevel && !gameSet->aiGeneralFiles.empty())
		file.add("generals", 1, GeneralFilesText(gameSet->aiGeneralFiles));
	// the mission's script and text (mission.json compiled, Mission.h): the game goes on with them
	// when loaded (a saved campaign mission, a recording's start)
	if (!savingLevel && Missions::Active())
		file.add("mission", 1, Missions::SaveText());
	if (memory) {
		*memory = file.write();
		return true;
	}
	const bool ok = writeFile(path, file.write(), false);
	// an older save's side files of the same name would be stale: everything is in the file now
	if (ok)
		for (const char* ext : SIDE_FILES)
			std::filesystem::remove(sidePath(ext), ec);
	return ok;
}

std::string Server::GeneralFilesText(const std::map<std::string, std::string>& files)
{
	std::string out;
	for (const auto& [name, text] : files)
		out += std::to_string(text.size()) + " " + name + "\n" + text + "\n";
	return out;
}

std::map<std::string, std::string> Server::ReadGeneralFiles(const std::string& text)
{
	std::map<std::string, std::string> files;
	size_t at = 0;
	while (at < text.size()) {
		const size_t eol = text.find('\n', at);
		if (eol == std::string::npos)
			break;
		char* end = nullptr;
		const unsigned long long length = strtoull(text.c_str() + at, &end, 10);
		if (end == text.c_str() + at || *end != ' ' || eol + 1 + length > text.size())
			break;
		const std::string name = text.substr(end + 1 - text.c_str(), eol - (end + 1 - text.c_str()));
		files[name] = text.substr(eol + 1, (size_t)length);
		at = eol + 1 + (size_t)length + 1;
	}
	return files;
}

Server::SaveParts Server::ReadSaveParts(const char* filename)
{
	SaveParts parts;
	char* data = nullptr;
	int size = 0;
	LoadFile(filename, &data, &size);
	std::string all(data, size);
	free(data);
	// (an empty file, a save cut off before its first byte, loaded as an empty world without a word)
	if (all.find_first_not_of(" \t\r\n") == std::string::npos)
		printf("Save game %s is empty: there is nothing in it to load\n", filename);
	if (!SaveFile::IsSaveFile(all)) {
		// an original save game or level, or a save of wkbai before 2026-11-13 with its side files
		parts.world = std::move(all);
		std::string* sides[11] = { &parts.settings, &parts.environment, &parts.paths, &parts.history, &parts.movement, &parts.ai, &parts.discovered, &parts.intensity, &parts.treeMemory, &parts.naval, &parts.associators };
		for (int i = 0; i < 11; i++)
			*sides[i] = readFile(std::string(filename) + SIDE_FILES[i]);
		return parts;
	}
	parts.saveFile = true;
	SaveFile file;
	std::string error;
	if (!file.read(all, error))
		printf("Save game %s is damaged (%s); loading what could be read\n", filename, error.c_str());
	// the sections this build reads, with the newest version it knows
	struct Known { const char* name; std::string* text; };
	// a wkbai map folder's level (MapFolder.h): which rule made which object, read by the map
	// folder's compiler and editor, not by the game
	std::string authoring;
	const Known known[] = { { "authoring", &authoring }, { "world", &parts.world }, { "settings", &parts.settings }, { "players", &parts.settings },
		{ "visibility", &parts.settings }, { "environment", &parts.environment }, { "paths", &parts.paths }, { "history", &parts.history },
		{ "movement", &parts.movement }, { "ai", &parts.ai }, { "discovered", &parts.discovered }, { "intensity", &parts.intensity },
		{ "treeMemory", &parts.treeMemory }, { "naval", &parts.naval }, { "associators", &parts.associators },
		{ "ground", &parts.ground }, { "aistate", &parts.aiState }, { "timing", &parts.timing }, { "tasks", &parts.tasks },
		{ "generals", &parts.generals }, { "indexed", &parts.indexed }, { "mission", &parts.mission } };
	for (const SaveSection& s : file.sections) {
		const Known* k = nullptr;
		for (const Known& candidate : known)
			if (s.name == candidate.name)
				k = &candidate;
		if (!k) {
			printf("Save game %s: section %s (version %d) skipped: this build doesn't know it\n", filename, s.name.c_str(), s.version);
			continue;
		}
		if (s.version > 1) {
			printf("Save game %s: section %s is version %d, this build reads 1: skipped\n", filename, s.name.c_str(), s.version);
			continue;
		}
		*k->text += s.text;
	}
	return parts;
}

// The associators' order (the associators section, ServerGameObject::associatorSeq): a line per
// object and category with more than one associator, "<object> <count> <ids in registration
// order> <category>", objects and categories ascending. Applied after the world's ASSOCIATE lines,
// which register them in the objects' order instead.
std::string Server::associatorsSaveText() const
{
	std::string text;
	const auto byId = ById(idmap);
	for (const auto& [id, cobj] : byId) {
		const ServerGameObject* obj = (const ServerGameObject*)cobj;
		if (obj->deleted)
			continue;
		for (const auto& [category, set] : obj->associators) {
			if (set.size() < 2)
				continue;
			std::vector<std::pair<uint64_t, uint32_t>> order;
			for (const SrvGORef& ref : set) {
				auto it = obj->associatorSeq.find({ category, ref.objid });
				order.emplace_back(it != obj->associatorSeq.end() ? it->second : 0, ref.objid);
			}
			std::stable_sort(order.begin(), order.end());
			text += std::to_string(obj->id) + " " + std::to_string(order.size());
			for (const auto& o : order)
				text += " " + std::to_string(o.second);
			text += " " + gameSet->associations.names.getString(category) + "\n";
		}
	}
	return text;
}

void Server::associatorsLoadText(const std::string& text)
{
	size_t at = 0;
	while (at < text.size()) {
		size_t end = text.find('\n', at);
		if (end == std::string::npos)
			end = text.size();
		const std::string line = text.substr(at, end - at);
		at = end + 1;
		std::istringstream in(line);
		uint32_t objId = 0;
		size_t count = 0;
		if (!(in >> objId >> count) || count > 100000)
			continue;
		std::vector<uint32_t> ids(count);
		for (uint32_t& i : ids)
			in >> i;
		std::string name;
		std::getline(in >> std::ws, name);
		ServerGameObject* obj = findObject(objId);
		const int category = gameSet->associations.names.getIndex(name);
		if (!obj || category < 0)
			continue;
		auto it = obj->associators.find(category);
		if (it == obj->associators.end())
			continue;
		for (uint32_t i : ids)
			if (it->second.count(SrvGORef(i)))
				obj->associatorSeq[{ category, i }] = ++associationSeq;
	}
}

// The players' memory of the trees (the treeMemory section): "player <id>" and that player's
// lines (FogOfWar::treeMemoryText) up to "end", players ascending. None: every player knows
// every tree as it stands (an older save).
void Server::setTreeMemory(uint32_t player, std::string text)
{
	std::lock_guard<std::mutex> lock(treeMemoryMutex);
	treeMemory[player] = std::move(text);
}

std::string Server::getTreeMemory(uint32_t player)
{
	std::lock_guard<std::mutex> lock(treeMemoryMutex);
	auto it = treeMemory.find(player);
	return it == treeMemory.end() ? std::string() : it->second;
}

std::string Server::treeMemorySaveText()
{
	std::lock_guard<std::mutex> lock(treeMemoryMutex);
	std::string out;
	for (const auto& [player, text] : treeMemory) {
		if (text.empty() || !findObject(player))
			continue;
		out += "player " + std::to_string(player) + "\n" + text;
		if (text.back() != '\n')
			out += '\n';
		out += "end\n";
	}
	return out;
}

void Server::treeMemoryLoadText(const std::string& text)
{
	std::lock_guard<std::mutex> lock(treeMemoryMutex);
	treeMemory.clear();
	uint32_t player = 0;
	std::string body;
	size_t start = 0;
	while (start < text.size()) {
		size_t end = text.find('\n', start);
		if (end == std::string::npos)
			end = text.size();
		const std::string line = text.substr(start, end - start);
		start = end + 1;
		if (line.rfind("player ", 0) == 0) {
			player = (uint32_t)std::strtoul(line.c_str() + 7, nullptr, 10);
			body.clear();
		}
		else if (line == "end") {
			if (player)
				treeMemory[player] = body;
			player = 0;
			body.clear();
		}
		else if (player && !line.empty())
			body += line + "\n";
	}
}

// The walks going on (the movement section): "<id> <controller walking> <pending> <requested x y z>
// <path nodes n> <x y z>... <segment walking> <from x y z> <to x y z> <start time> <speed>
// <current speed>" a line each, ids ascending. Without it a loaded unit searched its path again a
// step late and walked another way (test 73: 3 of 8 woodcutters up to 5 m off after 30 s).
// AIController's own state as JSON (the floats as doubles: a float's value exactly)
namespace {
	nlohmann::json V3(const Vector3& v) { return nlohmann::json::array({ v.x, v.y, v.z }); }
	Vector3 V3(const nlohmann::json& j) { return j.is_array() && j.size() == 3 ? Vector3(j[0].get<float>(), j[1].get<float>(), j[2].get<float>()) : Vector3(); }
	// every plain member, by name (both ways)
	template <typename A, typename F> void AIScalars(A& a, F&& f)
	{
		f("nextRetreatCheck", a.nextRetreatCheck); f("retreated", a.retreated);
		f("nextWaveCheck", a.nextWaveCheck); f("waves", a.waves); f("waveUnits", a.waveUnits);
		f("nextFocusFireCheck", a.nextFocusFireCheck); f("focusOrders", a.focusOrders);
		f("nextBarracksCheck", a.nextBarracksCheck); f("firstBarracksDone", a.firstBarracksDone);
		for (int i = 0; i < 5; i++) f(("enemySeen" + std::to_string(i)).c_str(), a.enemySeen[i]);
		for (int i = 0; i < 4; i++) f(("baseMix" + std::to_string(i)).c_str(), a.baseMix[i]);
		f("grudgePlayer", a.grudgePlayer); f("grudgeTime", a.grudgeTime);
		f("nextAdaptScan", a.nextAdaptScan); f("nextAdaptMix", a.nextAdaptMix); f("mixChanges", a.mixChanges);
		f("formationsSent", a.formationsSent);
		f("advancedState", a.advancedState); f("nextAdvancedCheck", a.nextAdvancedCheck); f("nextAdvancedWaveCheck", a.nextAdvancedWaveCheck);
		f("nextLifelineCheck", a.nextLifelineCheck); f("nextGuardCheck", a.nextGuardCheck);
		f("guardTrained", a.guardTrained); f("surplusTrained", a.surplusTrained); f("trained", a.trained); f("lifelines", a.lifelines);
		f("nextFreePeasant", a.nextFreePeasant); f("freePeasants", a.freePeasants);
		f("winterReserve", a.winterReserve); f("nextWinterCheck", a.nextWinterCheck);
		f("weatherState", a.weatherState); f("nextWeatherCheck", a.nextWeatherCheck); f("waveHeldSince", a.waveHeldSince);
		f("weatherCurrentRetreats", a.weatherCurrentRetreats); f("weatherSheltered", a.weatherSheltered);
		f("weatherIceRetreats", a.weatherIceRetreats); f("weatherFloodRetreats", a.weatherFloodRetreats);
		f("weatherFireRetreats", a.weatherFireRetreats); f("weatherExtinguish", a.weatherExtinguish); f("weatherUngarrisons", a.weatherUngarrisons);
		f("weatherTideRetreats", a.weatherTideRetreats); f("wavesHeldTide", a.wavesHeldTide);
		f("wavesHeldCold", a.wavesHeldCold); f("wavesHeldIce", a.wavesHeldIce); f("wavesHeldNight", a.wavesHeldNight); f("nightWaves", a.nightWaves);
		f("threatsMet", a.threatsMet); f("defendersSent", a.defendersSent); f("peasantsFled", a.peasantsFled);
		f("wavesHeld", a.wavesHeld); f("wavesRecalled", a.wavesRecalled); f("wavesRetargeted", a.wavesRetargeted);
		f("nextWarCheck", a.nextWarCheck); f("lastWarWave", a.lastWarWave); f("lastWaveAtHuman", a.lastWaveAtHuman);
		f("counterPlayer", a.counterPlayer); f("counterUntil", a.counterUntil);
		f("warThreats", a.warThreats); f("warDefenders", a.warDefenders); f("warWavesSent", a.warWavesSent); f("warWaveUnits", a.warWaveUnits);
		f("warCounters", a.warCounters); f("warRetargets", a.warRetargets); f("warRetreats", a.warRetreats); f("warEngaged", a.warEngaged); f("warBreaches", a.warBreaches);
		f("ministryWaves", a.ministryWaves); f("ministryTraining", a.ministryTraining); f("ministryDefence", a.ministryDefence);
		f("ministryPeasantCap", a.ministryPeasantCap); f("ministryPeasants", a.ministryPeasants);
		f("nextLuaThink", a.nextLuaThink); f("luaErrors", a.luaErrors);
	}
}

std::string AIController::stateText() const
{
	nlohmann::json j = nlohmann::json::object();
	AIScalars(*this, [&j](const char* name, const auto& v) { j[name] = v; });
	const GameSet* gs = Server::instance ? Server::instance->gameSet.get() : nullptr;
	if (firstBarracks.get())
		j["firstBarracks"] = firstBarracks.objid;
	if (!unitWorkOrder.empty() && gs) {
		nlohmann::json list = nlohmann::json::array();
		for (const auto& [unit, cw] : unitWorkOrder)
			list.push_back({ unit, cw.first, cw.second ? gs->workOrders.getIndex(cw.second) : -1 });
		j["unitWorkOrder"] = list;
	}
	auto listOf = [&](const char* name, const auto& items, auto&& one) {
		if (items.empty())
			return;
		nlohmann::json list = nlohmann::json::array();
		for (const auto& item : items)
			list.push_back(one(item));
		j[name] = list;
	};
	listOf("gatheringWaves", gatheringWaves, [](const GatheringWave& w) { return nlohmann::json::array({ w.army, w.target, V3(w.rally), w.since, w.wait }); });
	listOf("marchingFormations", marchingFormations, [](const MarchingFormation& m) { return nlohmann::json::array({ m.formation, m.target, V3(m.point), m.since, m.lined }); });
	listOf("defenders", defenders, [](const auto& d) { return nlohmann::json::array({ d.first, V3(d.second.at), d.second.since }); });
	listOf("advancedWaves", advancedWaves, [](const AdvancedWave& w) { return nlohmann::json::array({ w.army, w.target, V3(w.targetAt), w.size }); });
	listOf("weatherHeld", weatherHeld, [gs](const auto& h) {
		return nlohmann::json::array({ h.first, h.second.until, h.second.sent, h.second.parent, h.second.target,
			h.second.order && gs ? gs->orders.getIndex(h.second.order) : -1, h.second.why });
	});
	listOf("weatherUngarrisoned", weatherUngarrisoned, [](const auto& u) { return nlohmann::json::array({ u.first, u.second }); });
	listOf("warDefences", warDefences, [](const WarDefence& d) { return nlohmann::json::array({ d.army, V3(d.at), d.radius, d.clearSince }); });
	listOf("warWaves", warWaves, [](const WarWave& w) { return nlohmann::json::array({ w.army, w.target, w.enemy, w.size, w.members }); });
	// a Lua AI's own (its saveState())
	if (const std::string lua = const_cast<AIController*>(this)->luaStateText(); !lua.empty())
		j["lua"] = nlohmann::json::parse(lua);
	// the plan's progress (PlanNodeSequence::saveState)
	if (planBlueprint) {
		std::vector<double> plan;
		planBlueprint->saveState(&planState, plan);
		j["plan"] = plan;
	}
	// the suspended commissions' since (a suspended building commission works 90 s in every 180 s
	// from it): "[<commission>, <handler>, <since>]". Without it a loaded one counted from the
	// load, and its farm came another time (test 130 seed 17 at 95000)
	if (gs) {
		nlohmann::json list = nlohmann::json::array();
		for (const CommissionInstance& ci : commissionInstances)
			if (ci.suspendedSince >= 0.0f && ci.blueprint && ci.handlerObject.get())
				list.push_back({ gs->commissions.getIndex(ci.blueprint), ci.handlerObject.objid, ci.suspendedSince });
		if (!list.empty())
			j["suspended"] = list;
	}
	if (!ministryArmies.empty()) j["ministryArmies"] = ministryArmies;
	if (!ministryUnits.empty()) j["ministryUnits"] = ministryUnits;
	if (!ministryHeld.empty()) j["ministryHeld"] = ministryHeld;
	return j.dump();
}

void AIController::loadState(const std::string& text)
{
	const nlohmann::json j = NetJson::Parse(text, NetJson::MAX_FILE_DEPTH);
	if (!j.is_object())
		return;
	AIScalars(*this, [&j](const char* name, auto& v) {
		if (auto it = j.find(name); it != j.end())
			v = it->get<std::remove_reference_t<decltype(v)>>();
	});
	const GameSet* gs = Server::instance ? Server::instance->gameSet.get() : nullptr;
	if (auto it = j.find("firstBarracks"); it != j.end())
		firstBarracks = Server::instance->findObject(it->get<uint32_t>());
	unitWorkOrder.clear();
	if (gs)
		for (const auto& e : j.value("unitWorkOrder", nlohmann::json::array()))
			unitWorkOrder[e[0].get<uint32_t>()] = { e[1].get<uint32_t>(), gs->workOrders.getPointer(e[2].get<int>()) };
	gatheringWaves.clear();
	for (const auto& e : j.value("gatheringWaves", nlohmann::json::array()))
		gatheringWaves.push_back({ e[0].get<uint32_t>(), e[1].get<uint32_t>(), V3(e[2]), e[3].get<float>(), e[4].get<float>() });
	marchingFormations.clear();
	for (const auto& e : j.value("marchingFormations", nlohmann::json::array()))
		marchingFormations.push_back({ e[0].get<uint32_t>(), e[1].get<uint32_t>(), V3(e[2]), e[3].get<float>(), e[4].get<float>() });
	defenders.clear();
	for (const auto& e : j.value("defenders", nlohmann::json::array()))
		defenders[e[0].get<uint32_t>()] = { V3(e[1]), e[2].get<float>() };
	advancedWaves.clear();
	for (const auto& e : j.value("advancedWaves", nlohmann::json::array()))
		advancedWaves.push_back({ e[0].get<uint32_t>(), e[1].get<uint32_t>(), V3(e[2]), e[3].get<size_t>() });
	weatherHeld.clear();
	for (const auto& e : j.value("weatherHeld", nlohmann::json::array())) {
		WeatherHold h;
		h.until = e[1].get<float>();
		h.sent = e[2].get<float>();
		h.parent = e[3].get<uint32_t>();
		h.target = e[4].get<uint32_t>();
		h.order = gs ? gs->orders.getPointer(e[5].get<int>()) : nullptr;
		h.why = e[6].get<uint8_t>();
		weatherHeld[e[0].get<uint32_t>()] = h;
	}
	weatherUngarrisoned.clear();
	for (const auto& e : j.value("weatherUngarrisoned", nlohmann::json::array()))
		weatherUngarrisoned[e[0].get<uint32_t>()] = e[1].get<float>();
	warDefences.clear();
	for (const auto& e : j.value("warDefences", nlohmann::json::array()))
		warDefences.push_back({ e[0].get<uint32_t>(), V3(e[1]), e[2].get<float>(), e[3].get<float>() });
	warWaves.clear();
	for (const auto& e : j.value("warWaves", nlohmann::json::array()))
		warWaves.push_back({ e[0].get<uint32_t>(), e[1].get<uint32_t>(), e[2].get<uint32_t>(), e[3].get<size_t>(), e[4].get<std::vector<uint32_t>>() });
	if (auto it = j.find("plan"); it != j.end() && planBlueprint && it->is_array()) {
		std::vector<double> plan;
		for (const auto& v : *it)
			plan.push_back(v.is_number() ? v.get<double>() : 0.0);
		size_t at = 0;
		if (!planBlueprint->loadState(&planState, plan, at))
			printf("AI state of player %u: its plan's progress doesn't fit the plan\n", gameObj ? gameObj->id : 0);
	}
	// (given to the script once it is started again: luaActive)
	luaPendingState = j.contains("lua") ? j["lua"].dump() : std::string();
	if (!luaPendingState.empty())
		luaAI.reset();
	if (gs)
		for (const auto& e : j.value("suspended", nlohmann::json::array()))
			for (CommissionInstance& ci : commissionInstances)
				if (ci.blueprint && gs->commissions.getIndex(ci.blueprint) == e[0].get<int>() && ci.handlerObject.objid == e[1].get<uint32_t>()) {
					ci.suspendedSince = e[2].get<float>();
					break;
				}
	ministryArmies = j.value("ministryArmies", std::set<uint32_t>());
	ministryUnits = j.value("ministryUnits", std::set<uint32_t>());
	ministryHeld = j.value("ministryHeld", std::set<uint32_t>());
}

std::string Server::levelledSaveText() const
{
	std::string text;
	if (!terrain)
		return text;
	char buf[48];
	for (int i : levelledVertices) {
		snprintf(buf, sizeof(buf), "%d %.9g\n", i, terrain->heightSteps(i));
		text += buf;
	}
	return text;
}

void Server::restoreLevelled(const std::string& text)
{
	if (!terrain)
		return;
	const int count = (terrain->width + 1) * (terrain->height + 1);
	size_t at = 0;
	while (at < text.size()) {
		size_t end = text.find('\n', at);
		if (end == std::string::npos)
			end = text.size();
		int i = -1;
		float steps = 0.0f;
		if (sscanf(text.c_str() + at, "%d %f", &i, &steps) == 2 && i >= 0 && i < count) {
			terrain->levelledFrom.try_emplace(i, terrain->heightSteps(i));
			terrain->setHeightSteps(i, steps);
			levelledVertices.insert(i);
		}
		at = end + 1;
	}
	sendLevelled(nullptr);
}

void Server::sendLevelled(NetLink* to)
{
	if (!terrain)
		return;
	// the vertices of each height together, 50 to a packet (a packet holds 256 bytes)
	std::map<float, std::vector<int>> byHeight;
	for (int i : levelledVertices)
		byHeight[terrain->heightSteps(i)].push_back(i);
	for (const auto& [steps, list] : byHeight)
		for (size_t first = 0; first < list.size(); first += 50) {
			const size_t n = std::min<size_t>(50, list.size() - first);
			NetPacketWriter packet(NETCLIMSG_TERRAIN_HEIGHTS);
			packet.writeUint32((uint32_t)n);
			packet.writeFloat(steps);
			for (size_t k = 0; k < n; k++)
				packet.writeUint32((uint32_t)list[first + k]);
			if (to)
				to->send(packet);
			else
				sendToAll(packet);
		}
}

std::string Server::movementSaveText() const
{
	std::vector<const ServerGameObject*> walking;
	for (const auto& [id, cobj] : idmap) {
		const ServerGameObject* obj = (const ServerGameObject*)cobj;
		// (and those standing with a walk asked for before: a formation member and a task compare
		// the place asked for with where they want to go, FormationController::update and
		// Order.cpp; without it a loaded member walked off again where the saved one stood)
		const Vector3& asked = obj ? obj->movementController.m_requested : Vector3();
		if (obj && !obj->deleted && (obj->movement.isMoving() || obj->movementController.m_started || obj->movementController.m_pending
			|| asked.x != 0.0f || asked.y != 0.0f || asked.z != 0.0f))
			walking.push_back(obj);
	}
	std::sort(walking.begin(), walking.end(), [](auto* a, auto* b) { return a->id < b->id; });
	std::string text;
	char buf[160];
	auto v3 = [&](const Vector3& v) { snprintf(buf, sizeof(buf), " %.9g %.9g %.9g", v.x, v.y, v.z); text += buf; };
	for (const ServerGameObject* obj : walking) {
		const MovementController& mc = obj->movementController;
		const Movement& m = obj->movement;
		snprintf(buf, sizeof(buf), "%u %d %d", obj->id, (int)mc.m_started, (int)mc.m_pending);
		text += buf;
		v3(mc.m_requested);
		text += " " + std::to_string(mc.m_pathNodes.size());
		for (const Vector3& node : mc.m_pathNodes)
			v3(node);
		text += m.isMoving() ? " 1" : " 0";
		// (a walk not going on: its ends are not read back, so none saved)
		v3(m.isMoving() ? m.getSource() : Vector3());
		v3(m.isMoving() ? m.getDestination() : Vector3());
		snprintf(buf, sizeof(buf), " %.9g %.9g %.9g\n", m.isMoving() ? m.getStartTime() : 0.0f, m.isMoving() ? m.getSpeed() : 0.0f, obj->currentSpeed);
		text += buf;
	}
	return text;
}

void Server::restoreMovements(const std::string& text)
{
	size_t at = 0;
	while (at < text.size()) {
		size_t end = text.find('\n', at);
		if (end == std::string::npos)
			end = text.size();
		const std::string line = text.substr(at, end - at);
		at = end + 1;
		const char* c = line.c_str();
		char* e = nullptr;
		auto num = [&]() { const double v = strtod(c, &e); const bool ok = e != c; c = e; return ok ? v : NAN; };
		auto vec = [&]() { const float x = (float)num(), y = (float)num(), z = (float)num(); return Vector3(x, y, z); };
		const uint32_t id = (uint32_t)num();
		ServerGameObject* obj = findObject(id);
		if (!obj || obj->deleted)
			continue;
		const bool started = num() != 0, pending = num() != 0;
		const Vector3 requested = vec();
		const double count = num();
		if (!(count >= 0 && count < 100000))
			continue;
		std::vector<Vector3> nodes((size_t)count);
		for (Vector3& node : nodes)
			node = vec();
		const bool moving = num() != 0;
		const Vector3 from = vec(), to = vec();
		const float startTime = (float)num(), speed = (float)num(), currentSpeed = (float)num();
		if (std::isnan(currentSpeed))
			continue; // a line cut short
		MovementController& mc = obj->movementController;
		mc.m_requested = requested;
		if (!started && !pending && !moving && nodes.empty())
			continue; // standing: only the place it asked for last
		if (pending) {
			// (saved between steps a search is never pending; asked again, as when it was)
			mc.startMovement(requested);
			continue;
		}
		mc.m_started = started;
		mc.m_pathNodes = std::move(nodes);
		mc.syncDestIndex(); // (FreeStandingSpot's index of the walking units)
		if (moving && speed > 0.0f) {
			obj->movement.startMovement(from, to, startTime, speed);
			obj->currentSpeed = currentSpeed;
			// the clients' walk, from where the unit stands now
			NetPacketWriter npw{ NETCLIMSG_OBJECT_MOVEMENT_STARTED };
			npw.writeUint32(obj->id);
			npw.writeVector3(obj->position);
			npw.writeVector3(to);
			npw.writeFloat(timeManager.currentTime);
			npw.writeFloat(speed);
			sendToAll(npw);
		}
	}
}
