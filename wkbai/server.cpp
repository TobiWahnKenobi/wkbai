// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "BuildIdentity.h"
#include <lua.h>
#include "TrnTextureDb.h"
#include "util/DetMath.h"
#include <random>
#include <fstream>
#include <algorithm>
#include <cmath>
#include "server.h"
#include "RelayProtocol.h"
#include "MapFolder.h"
#include "Mission.h"
#include "Naval.h"
#include "util/util.h"
#include "util/LoadingProgress.h"
#include <set>
#include "file.h"
#include "util/GSFileParser.h"
#include "tags.h"
#include "gameset/gameset.h"
#include "network.h"
#include "terrain.h"
#include "gameset/ScriptContext.h"
#include "NNSearch.h"
#include "settings.h"
#include <nlohmann/json.hpp>
#include "util/NetJson.h"
#include <atomic>
#include <locale>
#include "gameset/finder.h"
#include "StampdownPlan.h"
#include <tracy/Tracy.hpp>
#include "util/SimRandom.h"
#include "platform.h"
#include "util/FrameStats.h"
#include <SDL3/SDL_timer.h>
#if defined(_MSC_VER) && defined(_M_X64)
#include <intrin.h>
#elif defined(__x86_64__)
#include <x86intrin.h>
#endif
#include <optional>
#include <functional>
#include "util/StriCompare.h"
#include "WaterDesign.h"
#include "AIController.h"
#include "interface/MapRegions.h"

Server *Server::instance = nullptr;

std::atomic_int g_diag_serverTicks{ 0 };
// where the simulation is (tests: a watchdog prints it when a step doesn't end, WKB_WATCHDOG)
std::atomic<const char*> g_simPhase{ "" };
std::atomic<uint32_t> g_simPhaseObject{ 0 };
std::atomic<uint64_t> g_simSteps{ 0 };

SimRandom g_simRandom;
void (*g_simRandomTrace)() = nullptr;

Server::Server()
{
	instance = this;
	// (each server its own number: a server made where the one before was, at the same address,
	// is told apart by it: MovementController's index of the walking units)
	static uint64_t made = 0;
	serial = ++made;
	// the simulation's time step in ms ("simStepMs", 0: as long as each frame took)
	timeManager.stepMs = g_settings.value("simStepMs", 20u);
	commandsPerStep = g_settings.value("commandsPerStep", 500u);
	commandWorkPerStep = g_settings.value("commandWorkPerStep", (uint64_t)50000);
	stateHashEvery = g_settings.value("stateHashEvery", 10u);
	parallelSight = g_settings.value("parallelSight", false);
	readPlayOptions();
}

void Server::readPlayOptions()
{
	improvedFormations = g_settings.value("improvedFormations", true);
	formationsFaceAttacks = g_settings.value("formationsFaceAttacks", false);
	threatAvoidance = g_settings.value("threatAvoidance", false);
}

// a wkbai save's items held exactly (its timing section's "H" line): an item held at the value
// it reads anyway is kept (a conversion keeps the items, and a missing one reads as the new
// blueprint's start value); a level's or an original save's items are set as before
static bool s_holdLoadedItems = false;

void Server::loadSaveGame(const char * filename)
{
	// a save game's settings and players' Lua AIs (its settings sections, wkbai's own); cheat mode only
	// when it was saved on (older saves have the scripts only)
	aiScripts.clear();
	readPlayOptions(); // (a save's own below, where it has them)
	landscapeId = 0; // (the file's, or one given once it's read)
	cheatMode = false;
	// the ministry AI as saved (its "ai" section), else none; on only when the save had it on
	aiMinistries = false;
	aiVision = 0;
	aiGenerals = 4;
	aiReaction = 100;
	aiMinistriesSlots = 0;
	ministries.clear();
	settingsFromSave = false;
	// the fog of war unless the save game was a skirmish's with Clear Fog Of War (the campaign has it)
	clearFogOfWar = false;
	// nobody's game over, unless the save says so ("finished.<id>")
	finishedPlayers.clear();
	// nobody's pause counted, unless the save says so ("pauseUsed.<id>", "pauseOwner")
	pauseState = PauseState();
	// diplomacy: the offers (DIPLOMATIC_OFFER in the save), the chat personalities and the
	// diplomacy buttons (<save>.ai.txt "chatPersonality.<id>", "diplomacyWindow.<id>.<window>")
	diplomaticOffers.clear();
	chatPersonalities.clear();
	diplomacyWindows.clear();
	// the text windows shown and camera paths played (<save>.ai.txt "textWindows.<id>", "cameraPath.<id>.<path>")
	textWindowsShown.clear();
	cameraPathsPlaying.clear();
	// the disguises and fog reveals (<save>.ai.txt "disguise.<id>", "fogReveal.<n>")
	disguises.clear();
	fogReveals.clear();
	// the interface switches (not saved: a loaded game starts with the interface on, whatever
	// window would have switched it on again), the objectives' markers and the human blueprints
	// of the places AI Generals took over (<save>.ai.txt "objectiveMarker.<id>", "humanBlueprint.<id>")
	interfaceDisabled.clear();
	objectiveMarkers.clear();
	humanBlueprints.clear();
	humanBlueprintIds.clear();
	// the save's parts: a wkbai save file's sections, or an original save game or level (and an
	// older wkbai save's side files)
	// a wkbai map folder (MapFolder.h, "Save_Games\<name>.wkbai" as the skirmish list names it): the
	// level of its cache, compiled first when stale
	std::string levelFile = filename;
	if (MapFolder::IsMapPath(levelFile)) {
		levelFile = MapFolder::LevelFileOf(levelFile);
		if (levelFile.empty())
			ferr("The map folder \"%s\" could not be found or compiled (its build\\report.json says why).", filename);
	}
	const SaveParts parts = ReadSaveParts(levelFile.c_str());
	// the AI Generals the game was saved with (its generals section): the game set takes them
	// instead of this computer's folder, until the game ends (QuickStartMenu::afterGame); the
	// client's game set the same
	// the mission the game was saved in (its mission section, Mission.h): its script and text again
	// (a level of a campaign's node has none: the node's mission is given before loading)
	if (!parts.mission.empty())
		Missions::ActivateSaveText(parts.mission);
	// the campaign's flags and the outcome: none, unless the save says so or the campaign gives
	// them (QuickSkirmishMenu::applySettings)
	campaignFlags.clear();
	levelOutcome.clear();
	if (!parts.generals.empty()) {
		auto& folder = g_gameSetFolderOverrides["Warrior Kings Game Set\\AI Generals"];
		folder.clear();
		for (auto& [name, text] : ReadGeneralFiles(parts.generals))
			folder[name] = std::move(text);
		printf("Save game: %zu AI General files as saved\n", folder.size());
	}
	// (the game's time before the world's TIME_MANAGER_STATE: the fog reveals' seconds left are
	// counted from it below, and moved to the saved time once the world has set it)
	const float timeBeforeWorld = timeManager.currentTime;
	if (!parts.settings.empty()) {
		applyAiSettingsText(parts.settings, false);
		// the game's settings, not the Lua AIs only (aiSettingsText writes aggressiveAI first;
		// before 2026-11-07 the file had the scripts only): the lobby's applySettings keeps them
		settingsFromSave = parts.settings.find("aggressiveAI=") != std::string::npos;
	}
	// wkbai's day and night, seasons and weather as saved, else off
	environment.reset();
	nightSight = NightSight();
	if (!parts.environment.empty()) {
		environment.loadText(parts.environment);
		environment.trace = g_settings.value("environmentTrace", false); // (tests, as a new game's)
		// the night's sight as saved (ServerSave.cpp): the lit blocks of the last update
		if (const size_t at = parts.environment.find("\nnightsight "); at != std::string::npos) {
			const char* p = parts.environment.c_str() + at + 12;
			NightSight ns;
			int used = 0;
			if (sscanf(p, "%f %d %d%n", &ns.factor, &ns.width, &ns.height, &used) == 3
				&& ns.width > 0 && ns.height > 0 && ns.width <= 4096 && ns.height <= 4096) {
				ns.lit.assign((size_t)ns.width * ns.height, 0);
				p += used;
				for (unsigned long i; *p == ' ';) {
					char* next = nullptr;
					i = strtoul(p, &next, 10);
					if (next == p)
						break;
					if (i < ns.lit.size())
						ns.lit[i] = 1;
					p = next;
				}
				nightSight = std::move(ns);
			}
		}
	}
	// the ground levelled in the game saved: on the map once it is read (GAMEOBJ_MAP)
	levelledVertices.clear();
	groundToLoad = parts.ground;
	s_holdLoadedItems = parts.timing.rfind("H\n", 0) == 0;
	GSFileParser gsf(parts.world.c_str());
	// the random state as saved, set once everything is loaded (creating the objects draws numbers)
	std::optional<uint32_t> randomSeed;

	while (!gsf.eof)
	{
		std::string strtag = gsf.nextTag();
		int tag = Tags::SAVEGAME_tagDict.getTagID(strtag.c_str());

		switch (tag) {
		case Tags::SAVEGAME_GAME_SET: {
			std::string gsFileName = gsf.nextString(true);
			gameSetFile = gsFileName;
			int version = g_settings.at("gameVersion").get<int>();
			LoadingEnterStep(LOADING_GAME_SET);
			auto loaded = std::make_shared<GameSet>(gsFileName.c_str(), version);
			InstallAIAggressionOverrides(*loaded);
			gameSet = loaded;
			LoadingEnterStep(LOADING_LEVEL);
			sendToAll(NetStringPacket(NETCLIMSG_GAME_SET, gsFileName, std::string(1, (char)(uint8_t)version)));
			break;
		}
		case Tags::SAVEGAME_NEXT_UNIQUE_ID:
			nextUniqueId = gsf.nextInt();
			break;
		case Tags::SAVEGAME_GAME_TYPE:
			gameType = gsf.nextInt();
			break;
		case Tags::SAVEGAME_RANDOM_SEED:
			// the simulation's random state (util/SimRandom.h)
			randomSeed = (uint32_t)std::strtoul(gsf.nextString().c_str(), nullptr, 10);
			break;
		case Tags::SAVEGAME_PREDEC:
			loadSavePredec(gsf); break;
		case Tags::SAVEGAME_LEVEL:
			level = loadObject(gsf, strtag);
			break;
		case Tags::SAVEGAME_TIME_MANAGER_STATE:
			timeManager.load(gsf);
			break;
		// The pending scripted sequences, after the level (they name its objects). The original's
		// saves have hundreds (corpses' "Sink And Remove", "Pecked by Crow", ambient sounds); a
		// loaded game had lost them all, so dead units never sank and no crows came.
		// DELAYED_SEQUENCE_EXECUTION <time> "<sequence>" <executor> <count> <ids...> <1>
		case Tags::SAVEGAME_DELAYED_SEQUENCE_EXECUTION: {
			const game_time_t at = (game_time_t)gsf.nextFloat();
			DelayedSequence ds;
			ds.actionSequence = gameSet->actionSequences.readPtr(gsf);
			ds.executor = findObject(gsf.nextInt());
			const int count = gsf.nextInt();
			for (int i = 0; i < count; i++)
				if (ServerGameObject* obj = findObject(gsf.nextInt()))
					ds.selfs.emplace_back(obj);
			if (ds.actionSequence)
				delayedSequences.insert({ at, ds });
			break;
		}
		// EXECUTE_SEQUENCE_OVER_PERIOD / REPEAT_SEQUENCE_OVER_PERIOD "<sequence>" <executor>
		// <start time> <period> <executions in all> <done> <count> <remaining ids...>
		case Tags::SAVEGAME_EXECUTE_SEQUENCE_OVER_PERIOD:
		case Tags::SAVEGAME_REPEAT_SEQUENCE_OVER_PERIOD: {
			OverPeriodSequence ops;
			ops.actionSequence = gameSet->actionSequences.readPtr(gsf);
			ops.executor = findObject(gsf.nextInt());
			ops.startTime = gsf.nextFloat();
			ops.period = gsf.nextFloat();
			ops.numTotalExecutions = gsf.nextInt();
			ops.numExecutionsDone = gsf.nextInt();
			const int count = gsf.nextInt();
			for (int i = 0; i < count; i++)
				if (ServerGameObject* obj = findObject(gsf.nextInt()))
					ops.remainingObjects.emplace_back(obj);
			if (ops.actionSequence)
				(tag == Tags::SAVEGAME_REPEAT_SEQUENCE_OVER_PERIOD ? repeatOverPeriodSequences : overPeriodSequences).push_back(std::move(ops));
			break;
		}
		case Tags::SAVEGAME_NUM_HUMAN_PLAYERS: {
			// the players humans can take, all kept (a level saved again lists them all)
			// (a damaged save's negative count was 2^64 players)
			const int listed = gsf.nextInt();
			humanPlayerIds.clear();
			for (int i = 0; i < listed && !gsf.eof; i++)
				humanPlayerIds.push_back((uint32_t)gsf.nextInt());
			for (size_t i = 0; i < clientLinks.size(); i++)
				setClientPlayerControl(i, i < humanPlayerIds.size() ? humanPlayerIds[i] : 0);
			break;
		}
		}
		gsf.advanceLine();
	}
	// (a damaged file, or no save game at all: refused as the game's other unreadable files are,
	// not played as an empty world)
	if (!gameSet)
		ferr("The save game \"%s\" is damaged or not a save game: it has no game set.", filename);
	if (!level)
		ferr("The save game \"%s\" is damaged or not a save game: it has no level.", filename);
	// the landscape's id, if the file had none (a level, a scenario): given now, once, so that saving
	// later doesn't take an id from the game (Server::saveGame)
	if (!landscapeId && !mapFile.empty())
		landscapeId = nextUniqueId++;
	if (randomSeed)
		g_simRandom.seed(*randomSeed);

	s_holdLoadedItems = false;
	// the fog reveals' ends from the game's time as saved (read with the settings, before the
	// world set it: a loaded game's reveals of a few seconds more had ended at its first step)
	for (FogReveal& r : fogReveals)
		if (r.until >= 0.0f)
			r.until += timeManager.currentTime - timeBeforeWorld;
	// (one with an object that isn't there, a damaged save's: left out)
	for (auto &t : postAssociations)
		if (ServerGameObject* associated = findObject(std::get<2>(t)))
			std::get<0>(t)->associateObject(std::get<1>(t), associated);
	postAssociations.clear();
	// the environment's ice, holes, tide and currents on the terrain, as when it was saved, before
	// anything walks or looks for its way
	environment.restoreOnTerrain(*this);
	// the associators' order as saved (wkbai's save file), else as loaded
	if (!parts.associators.empty())
		associatorsLoadText(parts.associators);
	for (auto& [task, id] : postTaskTargets)
		task->setTarget(findObject(id));
	postTaskTargets.clear();
	// the workers' attachment paths as saved (wkbai's own)
	if (!parts.paths.empty()) {
		const std::string& all = parts.paths;
		size_t at = 0;
		while (at < all.size()) {
			size_t end = all.find('\n', at);
			if (end == std::string::npos)
				end = all.size();
			const std::string line = all.substr(at, end - at);
			at = end + 1;
			unsigned objId = 0, targetId = 0;
			int orderId = 0, taskId = 0, pathNo = -1, tried = 0, used = 0;
			size_t step = 0, count = 0;
			if (sscanf(line.c_str(), "%u %d %d %u %d %zu %d%n", &objId, &orderId, &taskId, &targetId, &pathNo, &step, &tried, &used) != 7)
				continue;
			// the points as saved (a save from before 2026-11-22: none, worked out again)
			std::vector<Vector3> points;
			const char* c = line.c_str() + used;
			char* e = nullptr;
			count = (size_t)strtoul(c, &e, 10);
			if (e != c && count < 10000) {
				c = e;
				for (size_t k = 0; k < count; k++) {
					float xyz[3];
					bool ok = true;
					for (float& v : xyz) {
						v = strtof(c, &e);
						ok &= e != c;
						c = e;
					}
					if (!ok)
						break;
					points.emplace_back(xyz[0], xyz[1], xyz[2]);
				}
				if (points.size() != count)
					points.clear();
			}
			ServerGameObject* obj = findObject(objId);
			if (!obj)
				continue;
			for (Order& order : obj->orderConfig.orders)
				if (order.id == orderId)
					for (auto& task : order.tasks)
						if (task->id == taskId)
							RestoreAttachmentPath(task.get(), targetId, pathNo, step, tried != 0, points.empty() ? nullptr : &points);
		}
	}
	// the walks going on as saved (after the attachment paths, which may start one)
	if (!parts.movement.empty())
		restoreMovements(parts.movement);
	// the ministry AI's governments as saved
	if (!parts.ai.empty())
		ministries.loadText(*this, parts.ai);
	// the AIs' navies as saved (ferries, colonies, route cogs), else none: taken up again by the
	// naval layer as it finds them
	Naval::LoadText(parts.naval);
	// the exact times (the world's are in whole milliseconds): animations' starts, animation loops
	for (size_t at = 0; at < parts.timing.size();) {
		size_t end = parts.timing.find('\n', at);
		if (end == std::string::npos)
			end = parts.timing.size();
		const std::string line = parts.timing.substr(at, end - at);
		at = end + 1;
		unsigned id = 0;
		float t = 0.0f;
		int orderId = 0, taskId = 0, fired = 0;
		size_t index = 0;
		int clamped = 0, synchronised = -1;
		if (line.size() > 2 && line[0] == 'A' && sscanf(line.c_str() + 2, "%u %f %d %d", &id, &t, &clamped, &synchronised) >= 2) {
			if (ServerGameObject* obj = findObject(id)) {
				obj->animStartTime = t;
				obj->animClamped = clamped != 0;
				obj->animSynchronizedTask = synchronised;
			}
		}
		else if (Vector3 s; line.size() > 2 && line[0] == 'S' && sscanf(line.c_str() + 2, "%u %f %f %f", &id, &s.x, &s.y, &s.z) == 4) {
			if (ServerGameObject* obj = findObject(id))
				obj->scale = s; // (the clients have it from the world's sync)
		}
		else if (line.size() > 2 && line[0] == 'T' && sscanf(line.c_str() + 2, "%u %d %d %zu %f %d", &id, &orderId, &taskId, &index, &t, &fired) == 6) {
			if (ServerGameObject* obj = findObject(id))
				for (Order& order : obj->orderConfig.orders)
					if (order.id == orderId)
						for (auto& task : order.tasks)
							if (task->id == taskId && index < task->triggers.size())
								if (auto* trigger = dynamic_cast<AnimationLoopTrigger*>(task->triggers[index].get())) {
									trigger->referenceTime = t;
									trigger->synchFired = fired != 0;
								}
		}
	}
	// the tiles' objects in the order they came onto them (a wkbai save's "O" lines): by id, but
	// for the tiles saved otherwise. A level's or an original save's stay as they were loaded.
	if (parts.timing.rfind("H\n", 0) == 0 && tiles && terrain) {
		const auto [tw, th] = terrain->getNumPlayableTiles();
		for (int ti = 0; ti < tw * th; ti++) {
			std::sort(tiles[ti].objList.begin(), tiles[ti].objList.end());
			std::sort(tiles[ti].objects.begin(), tiles[ti].objects.end(), [](CommonGameObject* a, CommonGameObject* b) { return a->id < b->id; });
		}
		for (size_t at = 0; at < parts.timing.size();) {
			size_t end = parts.timing.find('\n', at);
			if (end == std::string::npos)
				end = parts.timing.size();
			const std::string line = parts.timing.substr(at, end - at);
			at = end + 1;
			if (line.size() < 3 || line[0] != 'O' || line[1] != ' ')
				continue;
			const char* c = line.c_str() + 2;
			char* e = nullptr;
			const long ti = strtol(c, &e, 10);
			if (e == c || ti < 0 || ti >= (long)tw * th)
				continue;
			Tile& tile = tiles[ti];
			std::vector<CmnGORef> list;
			std::vector<CommonGameObject*> objects;
			for (c = e;;) {
				const unsigned long id = strtoul(c, &e, 10);
				if (e == c)
					break;
				c = e;
				if (auto it = std::find(tile.objList.begin(), tile.objList.end(), CmnGORef((uint32_t)id)); it != tile.objList.end()) {
					list.push_back(*it);
					tile.objList.erase(it);
				}
				if (auto it = std::find_if(tile.objects.begin(), tile.objects.end(), [id](CommonGameObject* o) { return o->id == id; }); it != tile.objects.end()) {
					objects.push_back(*it);
					tile.objects.erase(it);
				}
			}
			// any not in the line after them, by id
			list.insert(list.end(), tile.objList.begin(), tile.objList.end());
			objects.insert(objects.end(), tile.objects.begin(), tile.objects.end());
			tile.objList = std::move(list);
			tile.objects = std::move(objects);
		}
	}
	// the AI's chases and give-ups as saved (Order.cpp; none in a save from before them)
	ChaseLoadText(parts.timing);
	// the group fields the next second's searches walk down (none in a save from before them)
	MovementController::groupFieldsLoadText(parts.timing);
	// the indexed items (the "indexed" section, ServerSave.cpp): "<object> <index> <value> <item name>"
	for (size_t at = 0; at < parts.indexed.size();) {
		size_t end = parts.indexed.find('\n', at);
		if (end == std::string::npos)
			end = parts.indexed.size();
		const std::string line = parts.indexed.substr(at, end - at);
		at = end + 1;
		unsigned id = 0;
		int index = 0, nameAt = 0;
		float value = 0.0f;
		if (sscanf(line.c_str(), "%u %d %f %n", &id, &index, &value, &nameAt) < 3 || nameAt <= 0)
			continue;
		std::string name = line.substr(nameAt);
		if (!name.empty() && name.back() == '\r')
			name.pop_back();
		const int item = gameSet->items.names.getIndex(name);
		if (ServerGameObject* obj = findObject(id); obj && item >= 0)
			obj->setIndexedItem(item, index, value);
	}
	// what the TASK blocks leave out (the "tasks" section, ServerSave.cpp)
	for (size_t at = 0; at < parts.tasks.size();) {
		size_t end = parts.tasks.find('\n', at);
		if (end == std::string::npos)
			end = parts.tasks.size();
		const std::string line = parts.tasks.substr(at, end - at);
		at = end + 1;
		const size_t space = line.find(' ');
		ServerGameObject* obj = space == std::string::npos ? nullptr : findObject((uint32_t)strtoul(line.c_str(), nullptr, 10));
		if (!obj)
			continue;
		// (a host's snapshot too, nested at most so deep: copies recurse)
		const nlohmann::json j = NetJson::Parse(std::string_view(line).substr(space + 1), NetJson::MAX_FILE_DEPTH);
		if (!j.is_object())
			continue;
		auto v3 = [](const nlohmann::json& a) { return a.is_array() && a.size() == 3 ? Vector3(a[0].get<float>(), a[1].get<float>(), a[2].get<float>()) : Vector3(); };
		obj->movementController.m_walksStarted = j.value("w", 0u);
		if (auto rp = j.find("rp"); rp != j.end())
			obj->spawnedUnitTargetPlace = v3(*rp);
		if (auto fc = j.find("fc"); fc != j.end())
			obj->formationController.loadText(fc->dump());
		obj->formationPace = j.value("fp", 1.0f);
		obj->movementController.m_searchFailed = j.value("sf", false);
		obj->orderConfig.busy = j.value("b", false);
		obj->orderConfig.stepAwayFrom = j.value("sa", 0u);
		for (const auto& e : j.value("fa", nlohmann::json::array()))
			for (Order& order : obj->orderConfig.orders)
				if (e.is_number_integer() && order.id == e.get<int>())
					order.finishAfterTask = true;
		if (auto lw = j.find("lw"); lw != j.end() && lw->is_array() && lw->size() == 4) {
			obj->lastWalkAnim = (*lw)[0].get<int>();
			obj->lastWalkAnimStart = (*lw)[1].get<float>();
			obj->lastWalkAnimSpeed = (*lw)[2].get<float>();
			obj->lastWalkStop = (*lw)[3].get<float>();
		}
		for (const auto& e : j.value("p", nlohmann::json::array())) {
			if (!e.is_array() || e.size() != 3 || !e[2].is_array())
				continue;
			for (Order& order : obj->orderConfig.orders)
				if (order.id == e[0].get<int>()) {
					order.patrolPoints.clear();
					for (const auto& pt : e[2])
						order.patrolPoints.push_back(v3(pt));
					const size_t next = e[1].get<size_t>();
					order.patrolNext = next < order.patrolPoints.size() ? next : 0;
				}
		}
		for (const auto& e : j.value("t", nlohmann::json::array())) {
			if (!e.is_array() || e.size() != 3)
				continue;
			const int orderId = e[0].get<int>(), taskId = e[1].get<int>();
			const nlohmann::json& t = e[2];
			for (Order& order : obj->orderConfig.orders) {
				if (order.id != orderId)
					continue;
				for (auto& task : order.tasks) {
					if (task->id != taskId)
						continue;
					task->resumedUnchecked = t.value("ru", false);
					task->shortWalks = t.value("sw", 0);
					task->failedSearches = t.value("fs", 0);
					task->loadedArrived = t.value("la", task->loadedArrived);
					task->nextMoveAttempt = t.value("nm", 0.0f);
					if (auto ap = t.find("ap"); ap != t.end())
						RestoreAttackPath(task.get(), (*ap)[0].get<int>(), (*ap)[1].get<uint32_t>());
					if (auto* m = dynamic_cast<MoveTask*>(task.get()))
						if (auto st = t.find("stop"); st != t.end()) {
							m->stopAt = v3((*st)[0]);
							m->stopFor = v3((*st)[1]);
							m->stopChosen = true;
						}
					if (auto* r = dynamic_cast<ObjectReferenceTask*>(task.get())) {
						r->wallCheckAt = t.value("wc", 0.0f);
						if (auto ws = t.find("ws"); ws != t.end()) {
							r->walksSeen = ws->get<uint32_t>();
							r->walksSeenSet = true;
						}
						if (auto sh = t.find("shore"); sh != t.end()) {
							r->shoreGoal = v3((*sh)[0]);
							r->shoreFor = v3((*sh)[1]);
							r->shoreSet = true;
						}
					}
					if (auto* f = dynamic_cast<FaceTowardsTask*>(task.get()))
						if (auto face = t.find("face"); face != t.end()) {
							f->faceTo = v3(*face);
							f->hasFaceTo = true;
						}
					if (auto* ms = dynamic_cast<MissileTask*>(task.get()))
						if (auto m = t.find("ms"); m != t.end() && m->is_array() && m->size() == 6) {
							ms->msStartTime = (*m)[0].get<float>();
							ms->msInitialPosition = v3((*m)[1]);
							ms->msInitialVelocity = v3((*m)[2]);
							ms->msPrevPosition = v3((*m)[3]);
							ms->msLanded = (*m)[4].get<bool>();
							ms->msPassesThrough.clear();
							for (const auto& p : (*m)[5])
								ms->msPassesThrough[p[0].get<uint32_t>()] = p[1].get<bool>();
							// in flight: on along its path (the object's trajectory isn't saved;
							// without it a missile in the air at the save hung there)
							if (!ms->msLanded && ms->state == OTS_PROCESSING)
								obj->trajectory.start(ms->msInitialPosition, ms->msInitialVelocity, ms->msStartTime);
						}
					if (auto* sp = dynamic_cast<SpawnTask*>(task.get()))
						if (auto s = t.find("sp"); s != t.end()) {
							sp->isSpawned = (*s)[0].get<bool>();
							sp->aiCommissioner = findObject((*s)[1].get<uint32_t>());
						}
				}
			}
		}
	}
	// the AI controllers' own state as saved (after the governments, which set some of it)
	for (size_t at = 0; at < parts.aiState.size();) {
		size_t end = parts.aiState.find('\n', at);
		if (end == std::string::npos)
			end = parts.aiState.size();
		const std::string line = parts.aiState.substr(at, end - at);
		at = end + 1;
		const size_t space = line.find(' ');
		if (space == std::string::npos)
			continue;
		if (ServerGameObject* player = findObject((uint32_t)strtoul(line.c_str(), nullptr, 10)))
			player->aiController.loadState(line.substr(space + 1));
	}
	// the peasants in for the night or the winter (PeasantLodging): their states on the units
	environment.afterWorldLoaded(*this);
	// what each player had discovered (IS_DISCOVERED): as saved, else nothing (and not the last game's)
	DiscoveredLoadText(parts.discovered);
	// the players' memory of the trees under the fog of war as saved (FogOfWar), else none: all
	// trees known as they stand
	treeMemoryLoadText(parts.treeMemory);
	// wkbai's unit history as saved: kills, creators, the last hits
	if (!parts.history.empty())
		UnitHistory::loadText(*this, parts.history);
	// the intensity maps as saved (the intensity section): what the players had seen, the maps on
	intensityMaps.clear();
	if (!parts.intensity.empty())
		intensityMaps.loadText(this, parts.intensity);
	unitHistory.loaded(*this);
	// the players whose game was over at the save (the clients had the game set's message: their
	// lists are empty)
	if (!finishedPlayers.empty())
		sendFinishedPlayers();
	// the work orders as saved, before any the scripts register again: their order decides which
	// takes a unit listed by several (a replay played another game when they came in another)
	for (auto& [player, cityId, finder, workOrder] : postWorkOrders)
		if (ServerGameObject* city = findObject(cityId))
			player->aiController.registerWorkOrder(city, finder, workOrder);
	postWorkOrders.clear();

	// wkbai's own: an object saved below -1000 m is put on the ground (generated saves, such as the
	// HD model showcase, need not know the terrain's heights). No saved game has such a height.
	// (by id: each goes onto its tile's list as it is put down, and the idmap's order is the
	// standard library's, another on Linux or a Mac)
	{
		std::vector<ServerGameObject*> low;
		for (auto& [id, obj] : idmap)
			if (obj && obj->position.y < -1000.0f)
				low.push_back((ServerGameObject*)obj);
		std::sort(low.begin(), low.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
		for (ServerGameObject* so : low)
			so->updatePosition(Vector3(so->position.x, terrain->getHeight(so->position.x, so->position.z), so->position.z));
	}

	// what can be built upon (tree stumps) goes from under every building, as WKB.exe does on
	// loading: its Marjoria's Keep save loaded and saved again at once had lost the 5 stumps
	// under three Barren Farms and a farm foundation, and nothing else had changed. Props only:
	// the food sacks, grain piles, birds and stones (containers, also CAN_BE_BUILT_UPON) stayed
	{
		std::vector<ServerGameObject*> buildings;
		for (auto& [id, obj] : idmap)
			if (obj && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && obj->blueprint->footprint)
				buildings.push_back((ServerGameObject*)obj);
		std::sort(buildings.begin(), buildings.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
		for (ServerGameObject* b : buildings)
			b->removeBuiltUponUnderFootprint(true);
	}

	// a save with fewer human players than clients (none: one saved headless) leaves some empty
	for (size_t i = 0; i < clientPlayerObjects.size(); i++)
		if (clientPlayerObjects[i])
			clientPlayerObjects[i]->clientIndex = i;
	// the human blueprints of the places AI Generals took over, now that the game set is loaded
	for (const auto& [id, full] : humanBlueprintIds)
		if (const GameObjBlueprint* bp = gameSet ? gameSet->getBlueprint(full) : nullptr)
			humanBlueprints[id] = bp;
	humanBlueprintIds.clear();
	// the buildings' orders for their spawned units (PARAM_BLOCK): their targets' places, and to
	// their owners (the rally flag)
	{
		std::vector<ServerGameObject*> rallying;
		for (auto& [id, obj] : idmap)
			if (obj && obj->spawnedUnitCommand >= 0)
				rallying.push_back((ServerGameObject*)obj);
		std::sort(rallying.begin(), rallying.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
		for (ServerGameObject* b : rallying) {
			// (unless saved: the target may have moved since, or be gone)
			if (ServerGameObject* target = b->spawnedUnitTarget.getFrom<Server>(); target && b->spawnedUnitTargetPlace.x < 0.0f)
				b->spawnedUnitTargetPlace = target->position;
			b->sendSpawnedUnitOrder();
		}
	}

	timeManager.unlock();
	// the save's locks beyond the one saving holds are LOCK_TIMEs of its scripts (an intro)
	timeManager.scriptLocks = timeManager.lockCount;
	timeManager.lockCount = 0;
	timeManager.unpause();
	lastSync = time(nullptr);
}

ServerGameObject* Server::createObject(const GameObjBlueprint * blueprint, uint32_t id)
{
	if (!id) {
		while (idmap.count(++nextUniqueId) != 0);
		id = nextUniqueId;
	}
	ServerGameObject *obj = new ServerGameObject(id, blueprint);
	idmapSet(id, obj);

	obj->subtype = SimRand() % blueprint->subtypeNames.size();
	auto bpSubtype = blueprint->subtypes.find(obj->subtype);
	if (bpSubtype != blueprint->subtypes.end()) {
		auto& stappearances = bpSubtype->second.appearances;
		if (stappearances.count(0))
			obj->appearance = 0;
		else if (!stappearances.empty())
			obj->appearance = std::next(stappearances.begin(), SimRand() % stappearances.size())->first;
	}

	NetPacketWriter msg(NETCLIMSG_OBJECT_CREATED);
	msg.writeUint32(id);
	msg.writeUint32(blueprint->getFullId());
	msg.writeUint32(obj->subtype);
	msg.writeUint32(obj->appearance);
	sendToAll(msg);

	obj->updateSightRange();

	Vector3 randVec{ (float)SimRand() / (float)(SIM_RAND_MAX), (float)SimRand() / (float)(SIM_RAND_MAX), (float)SimRand() / (float)(SIM_RAND_MAX) };
	Vector3 varyScale = blueprint->minScaleVary + randVec * (blueprint->maxScaleVary - blueprint->minScaleVary);
	obj->setScale(blueprint->scaleAppearance * varyScale);

	return obj;
}

ServerGameObject* Server::spawnObject(const GameObjBlueprint* blueprint, ServerGameObject* parent, const Vector3& initialPosition, const Vector3& initialOrientation, ServerGameObject* spawner)
{
	if (blueprint->buildingType == Tags::BUILDINGTYPE_RURAL_CENTRE) {
		ServerGameObject* town = createObject(&gameSet->objBlueprints[Tags::GAMEOBJCLASS_TOWN][0]);
		town->setParent(parent);
		parent = town;
	}
	ServerGameObject* obj = createObject(blueprint);
	obj->setParent(parent);
	obj->setPosition(initialPosition);
	obj->setOrientation(initialOrientation);
	// wkbai's unit history: a soldier made gets its name and its birth
	unitHistory.spawned(*this, obj);

	// TODO: "On Stampdown" event, etc.
	if (blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING)
		obj->sendEvent(Tags::PDEVENT_ON_STAMPDOWN);
	else if (blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
		// a trained one's "On Spawn" comes from its building (the scripts read it as FINDER_PACKAGE_SENDER:
		// the Monk's "Associate With My Monk Army" joins the monastery's Healing Monk Army, a farm's
		// "Should I be Farming?"). With no sender no Monk ever joined, the army's commission saw none and
		// trained three more each time: a Celestial AI had 89 Monks and 1 Spearman at 30 minutes, its gold
		// gone. WKB_SPAWN_NOSENDER: none, as before.
		static const bool noSender = getenv("WKB_SPAWN_NOSENDER") != nullptr;
		obj->sendEvent(Tags::PDEVENT_ON_SPAWN, noSender ? nullptr : spawner);
	}
	parent->sendEvent(Tags::PDEVENT_ON_SUBORDINATE_RECEIVED, obj);

	return obj;
}

// A player's stampdown from a build command (the client's build menu): allowed when one of the
// player's objects offers a command that stamps this blueprint down, shows its button (the icon
// conditions: the Gatehouse Battlements after the walls' research) and none of that command's
// impossible conditions fails for it (the research, e.g. "Can Build Fort Wood"; the Observation
// Point's Observatory charge bar, FINDER_SELECTED_OBJECT). The wait conditions (the cost) don't
// count here: the client stamps down first and the foundation's build pays. A blueprint that no
// command stamps down is allowed as before.
bool StampdownAllowedByCommand(Server* server, const GameObjBlueprint* blueprint, ServerGameObject* player)
{
	std::vector<const Command*> commands;
	for (const Command& cmd : server->gameSet->commands.blueprints)
		if (cmd.stampdownObject == blueprint)
			commands.push_back(&cmd);
	if (commands.empty())
		return true;
	// the player's objects by id (the idmap's order is the standard library's, another on Linux
	// or a Mac: the first that offers it ends the search, and its conditions may draw at random)
	std::vector<ServerGameObject*> own;
	for (const auto& [id, cobj] : server->idmap)
		if (ServerGameObject* obj = (ServerGameObject*)cobj; obj && !obj->deleted && obj->getPlayer() == player)
			own.push_back(obj);
	std::sort(own.begin(), own.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
	for (ServerGameObject* obj : own) {
		const auto& offered = obj->blueprint->offeredCommands;
		for (const Command* cmd : commands) {
			if (std::find(offered.begin(), offered.end(), cmd) == offered.end())
				continue;
			SrvScriptContext ctx(server, obj);
			auto _ = ctx.selectedObject.change(obj);
			if (std::all_of(cmd->iconConditions.begin(), cmd->iconConditions.end(),
					[&](int eq) { return eq < 0 || server->gameSet->equations[eq]->booleval(&ctx); })
				&& std::all_of(cmd->conditionsImpossible.begin(), cmd->conditionsImpossible.end(),
					[&](GSCondition* cond) { return cond->test->booleval(&ctx); }))
				return true;
		}
	}
	return false;
}

ServerGameObject* Server::stampdownObject(const GameObjBlueprint* blueprint, ServerGameObject* player, const Vector3& position, const Vector3& orientation, bool sendEvent, bool inGameplay)
{
	ServerGameObject* parent = player;
	std::vector<ServerGameObject*> walls;
	// a quarter turn about y (WKB.exe turns footprints by quarters only, 0x59a420)
	Vector3 turned = StampdownPlan::quarterTurn(orientation);
	Vector3 placedAt = position;

	if (inGameplay) {
		if (!player->canAffordObject(blueprint))
			return nullptr;

		StampdownPlan plan = StampdownPlan::getStampdownPlan(this, player, blueprint, position, turned);
		if (plan.status != StampdownPlan::Status::Valid)
			return nullptr;
		// a wall on a city's ring: the piece that tile takes (a corner where it turns)
		if (plan.placeBlueprint) {
			blueprint = plan.placeBlueprint;
			turned = plan.placeOrientation;
			placedAt = Vector3((int)(position.x / 5.0f) * 5.0f + 2.5f, position.y, (int)(position.z / 5.0f) * 5.0f + 2.5f);
		}

		if (auto* pparent = plan.ownerObject.getFrom<Server>())
			parent = pparent;
		else if (plan.newOwnerBlueprint)
			parent = spawnObject(plan.newOwnerBlueprint, player, Vector3(0, 0, 0), Vector3(0, 0, 0));

		// sent to the clients too: wkbre2 kept the new rectangle on the server only, so a
		// client's placement preview knew a city as its Manor's rectangle (and those of a
		// loaded game) and refused a civic building far from the Manor, along walls it had
		// grown since, as not "built near a Manor"
		if (parent->blueprint->bpClass == Tags::GAMEOBJCLASS_CITY)
			parent->addCityRectangle(plan.cityRectangle);

		for (const auto& removal : plan.toRemove) {
			destroyObject(removal.object.getFrom<Server>());
		}
		// the city's walls (the stockade foundations around the new civic building), for AI players
		// too: wkbre2 left them out for AIs, so their towns had no walls. They are stamped down,
		// which is how the Kingmaker AI takes them into its settlement's work order ("Build Wall").
		for (const auto& creation : plan.toCreate)
			walls.push_back(spawnObject(creation.blueprint, parent, creation.position, creation.orientation));
	}

	ServerGameObject* obj = spawnObject(blueprint, parent, placedAt, turned);
	if (inGameplay) {
		player->payObjectCost(obj->blueprint);
		levelTerrainUnder(obj);
	}
	if (sendEvent)
		obj->sendEvent(Tags::PDEVENT_ON_STAMPDOWN);
	if (sendEvent)
		for (ServerGameObject* wall : walls)
			if (wall)
				wall->sendEvent(Tags::PDEVENT_ON_STAMPDOWN);

	return obj;
}

// Placing a building levels the ground as WKB.exe does (0x5149e7, 0x514a20): every footprint
// tile that is FLATTEN (the default, 0x53f1f0: all but those saying DEFORM_TERRAIN LEAVE_AS_IS,
// so farms are levelled too) has its four corners set to the building's own height, the ground
// where it was placed (0x60f200); MAX_FOUNDATION_HEIGHT_DIFFERENTIAL keeps that a small change.
// Then whatever stands on those tiles and their 8 neighbours, on tiles without a building, is
// put back on the new ground (0x59c990 collects them, 0x51f8f0), and the building too.
void Server::levelTerrainUnder(ServerGameObject* building)
{
	if (!building)
		return;
	const Footprint* fp = building->blueprint->footprint;
	if (!terrain || !fp || building->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
		return;
	const auto rotOrigin = fp->rotateOrigin(building->orientation.y);
	const int ox = (int)((building->position.x - rotOrigin.first) / 5.0f), oz = (int)((building->position.z - rotOrigin.second) / 5.0f);
	const int stride = terrain->width + 1;
	std::set<int> vertices;
	std::set<std::pair<int, int>> touched; // playable tiles
	for (const auto& to : fp->tiles) {
		if (!to.flatten)
			continue;
		const auto [rx, rz] = to.rotate(building->orientation.y);
		const int tx = ox + rx + terrain->edge, tz = oz + rz + terrain->edge;
		if (tx < 0 || tz < 0 || tx >= terrain->width || tz >= terrain->height)
			continue;
		for (int dz = 0; dz <= 1; dz++)
			for (int dx = 0; dx <= 1; dx++)
				vertices.insert((tz + dz) * stride + tx + dx);
		for (int nz = -1; nz <= 1; nz++)
			for (int nx = -1; nx <= 1; nx++)
				touched.emplace(ox + rx + nx, oz + rz + nz);
	}
	if (vertices.empty())
		return;
	const float target = building->position.y / terrain->scale;
	std::vector<int> list(vertices.begin(), vertices.end());
	float lowBefore = 1e9f, highBefore = -1e9f;
	for (int i : list) {
		lowBefore = std::min(lowBefore, terrain->heightSteps(i) * terrain->scale);
		highBefore = std::max(highBefore, terrain->heightSteps(i) * terrain->scale);
		terrain->levelledFrom.try_emplace(i, terrain->heightSteps(i));
		terrain->setHeightSteps(i, target);
	}
	levelledVertices.insert(list.begin(), list.end());
	{
		const float steps = terrain->heightSteps(list[0]);
		// in packets of up to 50 vertices (a packet holds 256 bytes)
		for (size_t first = 0; first < list.size(); first += 50) {
			const size_t n = std::min<size_t>(50, list.size() - first);
			NetPacketWriter packet(NETCLIMSG_TERRAIN_HEIGHTS);
			packet.writeUint32((uint32_t)n);
			packet.writeFloat(steps);
			for (size_t k = 0; k < n; k++)
				packet.writeUint32((uint32_t)list[first + k]);
			sendToAll(packet);
		}
		if (getenv("WKB_TRACE_LEVEL"))
			printf("LEVEL t=%.1f player %u %s at (%.0f,%.0f): %zu vertices from %.2f-%.2f to %.2f\n", timeManager.currentTime, building->getPlayer() ? building->getPlayer()->id : 0,
				building->blueprint->name.c_str(), building->position.x, building->position.z, list.size(), lowBefore, highBefore, steps * terrain->scale);
	}
	if (tiles) {
		const auto [tileWidth, tileHeight] = terrain->getNumPlayableTiles();
		for (const auto& [px, pz] : touched) {
			if (px < 0 || pz < 0 || px >= tileWidth || pz >= tileHeight)
				continue;
			const auto& tile = tiles[pz * tileWidth + px];
			if (tile.building.getFrom<Server>())
				continue;
			// a copy: moving an object may change the tile's list
			const std::vector<CmnGORef> objects = tile.objList;
			for (const auto& ref : objects)
				if (ServerGameObject* obj = ref.getFrom<Server>(); obj && obj != building)
					obj->updatePosition(Vector3(obj->position.x, terrain->getHeight(obj->position.x, obj->position.z), obj->position.z));
		}
	}
	building->updatePosition(Vector3(building->position.x, terrain->getHeight(building->position.x, building->position.z), building->position.z));
}

// The original's loading screen shows a row per human player in that player's colour, with its
// stage (WKB.exe 0x638890 sends each player's stage and percentage to the others).
void Server::sendLoadingStages()
{
	for (size_t to = 0; to < clientLinks.size(); to++) {
		NetPacketWriter packet(NETCLIMSG_LOADING_STAGES);
		const size_t count = std::min<size_t>(clientLinks.size(), 8);
		packet.writeUint8((uint8_t)count | (waitingForLoads ? 0x80 : 0));
		for (size_t i = 0; i < count; i++) {
			const ServerGameObject* player = i < clientPlayerObjects.size() ? clientPlayerObjects[i].get() : nullptr;
			std::string name = i < clientInfos.size() ? clientInfos[i].name : std::string();
			if (name.empty() && player)
				name = player->name;
			if (name.size() > 18)
				name.resize(18);
			packet.writeUint8((uint8_t)(i < clientInfos.size() ? clientInfos[i].loadingStage : 0));
			packet.writeUint8((uint8_t)(player ? player->color : 0));
			packet.writeUint8(i == to ? 1 : 0);
			packet.writeStringZ(name);
		}
		clientLinks[to]->send(packet);
	}
}

void Server::waitForLoads()
{
	waitingForLoads = true;
	waitingForLoadsSince = SDL_GetTicks();
	pauseAfterLoads = false;
	timeManager.pause();
	syncTime();
	printf("Loading: the game starts when every player has loaded it\n");
}

bool Server::holdStart()
{
	// (a recorded multiplayer game too: its replay has one viewer)
	if ((!replay && multiplayerGame()) || clientLinks.size() > 1)
		return false;
	startHeld = true;
	startShown = false;
	if (replay)
		replayPaused = true;
	else if (waitingForLoads)
		pauseAfterLoads = true;
	else
		timeManager.pause();
	syncTime();
	printf("Start paused: the game stands at game time %.2f until the player unpauses\n", (double)timeManager.currentTime);
	return true;
}

bool Server::isLocalClient(int clientIndex) const
{
	// the host's own screen is client 0 (a single-player game's too), a lockstep guest's its local link
	if (clientIndex < 0 || (size_t)clientIndex >= clientLinks.size() || !clientLinks[clientIndex])
		return false;
	const NetLink* local = lockNet && !lockNet->host ? lockNet->localLink : clientLinks[0];
	return clientLinks[clientIndex] == local;
}

void Server::checkLoadsDone()
{
	if (!waitingForLoads)
		return;
	// this computer's own screen, however long it takes (no time-out: the game is seen from here)
	if (localLoadPending)
		return;
	// the clients that play (a spectator's load isn't waited for)
	std::string loading;
	for (size_t i = 0; i < clientLinks.size(); i++)
		if (clientLinks[i] && i < clientPlayerObjects.size() && clientPlayerObjects[i] && i < clientInfos.size()
			&& !clientInfos[i].refused && clientInfos[i].loadingStage < 100)
			loading += " " + std::to_string(i) + " (" + std::to_string(clientInfos[i].loadingStage) + "%)";
	const bool timedOut = SDL_GetTicks() - std::max<uint64_t>(waitingForLoadsSince, localLoadedAt) > LOAD_WAIT_MS;
	if (!loading.empty() && !timedOut)
		return;
	waitingForLoads = false;
	if (timedOut && !loading.empty())
		printf("Multiplayer: started after %llu s without the loads of client%s\n", (unsigned long long)(LOAD_WAIT_MS / 1000), loading.c_str());
	else
		printf("Loading: every player has loaded the game after %llu ms: it starts at game time %.2f\n", (unsigned long long)(SDL_GetTicks() - waitingForLoadsSince), (double)timeManager.currentTime);
	fflush(stdout);
	if (!pauseAfterLoads)
		timeManager.unpause();
	syncTime();
	sendLoadingStages();
}

void Server::Recording::flushRun()
{
	if (!file || !runCount)
		return;
	fputc('S', file);
	const uint8_t paused = runPaused ? 1 : 0;
	fwrite(&runMs, 4, 1, file);
	fwrite(&paused, 1, 1, file);
	fwrite(&runCount, 4, 1, file);
	runCount = 0;
}

bool Server::Recording::flush()
{
	if (fflush(file) != 0 || ferror(file))
		return false;
	if (const long at = ftell(file); at > 0)
		wholeSize = (uintmax_t)at;
	return true;
}

Server::Recording::~Recording()
{
	if (!file)
		return;
	flushRun();
	const bool failed = ferror(file) != 0;
	if (fclose(file) == 0 && !failed)
		return;
	// a full disk: the events up to the last flush that worked (a write lost and later ones kept
	// would leave a gap, which a replay reads as other events)
	std::error_code ec;
	std::filesystem::resize_file(path, wholeSize, ec);
	printf("Can't write %s: the recording ends at its last %llu whole bytes\n", PathToUtf8(path).c_str(), (unsigned long long)wholeSize);
}

uint64_t Server::stateHash()
{
	// WKB_STATE_DUMP=<file>: each object's hashed state appended as text (to find what differs)
	static const char* dumpPath = getenv("WKB_STATE_DUMP");
	FILE* dump = !stateDumpTo.empty() ? fopen(stateDumpTo.c_str(), "w") : dumpPath ? fopen(dumpPath, "a") : nullptr;
	if (dump)
		fprintf(dump, "STATE random %u\n", g_simRandom.state);
	// a word at a time (a multiply and a rotate each): about 30 words an object
	uint64_t h = 0x9E3779B97F4A7C15ull;
	auto add = [&h](uint64_t v) { h = (h ^ v) * 0xFF51AFD7ED558CCDull; h ^= h >> 29; };
	auto addFloat = [&add](float f) { uint32_t u; memcpy(&u, &f, 4); add(u); };
	auto addObject = [&](CommonGameObject* c) {
		ServerGameObject* obj = (ServerGameObject*)c;
		add(obj->id);
		add(obj->blueprint ? obj->blueprint->getFullId() : 0);
		add((uint64_t)obj->deleted << 32 | (uint32_t)obj->subtype);
		addFloat(obj->position.x); addFloat(obj->position.y); addFloat(obj->position.z);
		addFloat(obj->orientation.x); addFloat(obj->orientation.y); addFloat(obj->orientation.z);
		// (an item at its blueprint's start value, or 0 without one, left out: getItem reads the
		// same without it, and a save loaded doesn't set it)
		for (const auto& [item, value] : obj->items) {
			float start = 0.0f;
			if (obj->blueprint)
				if (auto bt = obj->blueprint->startItemValues.find(item); bt != obj->blueprint->startItemValues.end())
					start = bt->second;
			if (value != start) { add((uint32_t)item); addFloat(value); }
		}
		for (const auto& [key, value] : obj->indexedItems)
			if (value != 0.0f) { add((uint64_t)(uint32_t)key.first << 32 | (uint32_t)key.second); addFloat(value); }
		if (dump) {
			fprintf(dump, "%u bp %u del %d sub %d pos %a %a %a ori %a %a %a", obj->id, obj->blueprint ? obj->blueprint->getFullId() : 0, (int)obj->deleted, obj->subtype,
				obj->position.x, obj->position.y, obj->position.z, obj->orientation.x, obj->orientation.y, obj->orientation.z);
			for (const auto& [item, value] : obj->items) fprintf(dump, " i%d%s=%a", item, gameSet && item >= 0 && (size_t)item < gameSet->items.names.size() ? ("(" + gameSet->items.names.getString(item) + ")").c_str() : "", value);
			for (const auto& [key, value] : obj->indexedItems) fprintf(dump, " x%d.%d=%a", key.first, key.second, value);
			if (Order* o = obj->orderConfig.getCurrentOrder()) fprintf(dump, " order %d st %d task %d", o->blueprint ? o->blueprint->bpid : -1, o->state, o->currentTask);
			// (not hashed: the walk, to find what differs before the hash does)
			const Movement& m = obj->movement;
			const MovementController& mc = obj->movementController;
			if (m.isMoving() || mc.m_started || mc.m_pending)
				fprintf(dump, " | walk %d src %a %a dst %a %a t0 %a v %a cur %a req %a %a nodes %zu started %d pending %d", (int)m.isMoving(),
					m.getSource().x, m.getSource().z, m.getDestination().x, m.getDestination().z, m.isMoving() ? m.getStartTime() : 0.0f, m.isMoving() ? m.getSpeed() : 0.0f,
					obj->currentSpeed, mc.m_requested.x, mc.m_requested.z, mc.m_pathNodes.size(), (int)mc.m_started, (int)mc.m_pending);
			fprintf(dump, "\n");
		}
		if (Order* order = obj->orderConfig.getCurrentOrder()) {
			add(order->blueprint ? order->blueprint->bpid : 0xFFFFFFFFu);
			add((uint64_t)(uint32_t)order->state << 32 | (uint32_t)order->currentTask);
		}
		else
			add(0xFFFFFFFFFFFFFFFFull);
	};
	// every object by id: the array, then any id past it (as findObject has them)
	for (CommonGameObject* c : idArray)
		if (c)
			addObject(c);
	if (idmap.size() > 0) {
		std::vector<uint32_t> high;
		for (const auto& [id, obj] : idmap)
			if (id >= idArray.size() && obj)
				high.push_back(id);
		std::sort(high.begin(), high.end());
		for (uint32_t id : high)
			addObject(idmap[id]);
	}
	add(g_simRandom.state);
	if (dump)
		fclose(dump);
	return h;
}

// the map as read (Server::mapHash): its size, every vertex's height, every tile's texture (its
// group's name and id), turn and water, the lakes
static uint64_t TerrainHash(const Terrain& t)
{
	uint64_t h = 0x9E3779B97F4A7C15ull;
	auto add = [&h](uint64_t v) { h = (h ^ v) * 0xFF51AFD7ED558CCDull; h ^= h >> 29; };
	auto addFloat = [&add](float f) { uint32_t u; memcpy(&u, &f, 4); add(u); };
	add((uint64_t)(uint32_t)t.width << 32 | (uint32_t)t.height);
	add((uint32_t)t.edge);
	addFloat(t.scale);
	const int vertices = (t.width + 1) * (t.height + 1);
	if ((int)t.vertices.size() >= vertices)
		for (int i = 0; i < vertices; i++)
			addFloat(t.heightSteps(i));
	if (t.tiles)
		for (int i = 0; i < t.width * t.height; i++) {
			const TerrainTile& tile = t.tiles[i];
			if (tile.texture) {
				add((uint32_t)tile.texture->id);
				if (tile.texture->grp)
					for (unsigned char c : tile.texture->grp->name)
						add(c);
			}
			else
				add(0xFFFFFFFFu);
			add(tile.rot | tile.xflip << 2 | tile.zflip << 3 | (uint32_t)tile.fullOfWater << 4);
			addFloat(tile.waterLevel);
		}
	for (const Vector3& lake : t.lakes) {
		addFloat(lake.x); addFloat(lake.y); addFloat(lake.z);
	}
	return h;
}

std::string Server::simFingerprint() const
{
	std::string s = "build " + BuildIdentity::Describe() + "\n";
	s += std::string("lua ") + LUA_RELEASE + "\n";
	char buf[256];
	snprintf(buf, sizeof(buf), "settings simStepMs=%u commandsPerStep=%u commandWorkPerStep=%llu parallelSight=%d\n",
		timeManager.stepMs, commandsPerStep, (unsigned long long)commandWorkPerStep, (int)parallelSight);
	s += buf;
	// (the path finding's and the free spots' switches for comparisons; the traces and checks change nothing)
	std::string switches;
	for (const char* name : { "WKB_PATH_NOCACHE", "WKB_PATH_NOFIELDS", "WKB_PATH_NOSLOPE", "WKB_PATH_NOSTRAIGHT", "WKB_NO_SLOPE_LIMIT",
			"WKB_NO_ATTACHMENT_PATHS", "WKB_FREESPOT_OLD" })
		if (getenv(name))
			switches += (switches.empty() ? "" : " ") + std::string(name);
	s += "switches " + (switches.empty() ? std::string("none") : switches) + "\n";
	snprintf(buf, sizeof(buf), "gameset %016llx\nmap %016llx\n", (unsigned long long)(gameSet ? gameSet->sourceHash : 0), (unsigned long long)mapHash);
	s += buf;
	return s;
}

void Server::applySimSettings(const std::string& list)
{
	size_t at = 0;
	while (at < list.size()) {
		size_t end = list.find(' ', at);
		if (end == std::string::npos)
			end = list.size();
		const std::string item = list.substr(at, end - at);
		at = end + 1;
		const size_t eq = item.find('=');
		if (eq == std::string::npos)
			continue;
		const std::string name = item.substr(0, eq);
		const unsigned long long v = strtoull(item.c_str() + eq + 1, nullptr, 10);
		if (name == "simStepMs") timeManager.stepMs = (uint32_t)v;
		else if (name == "commandsPerStep") commandsPerStep = (uint32_t)v;
		else if (name == "commandWorkPerStep") commandWorkPerStep = v;
		else if (name == "parallelSight") parallelSight = v != 0;
	}
}

// "<part> <value>" lines into part -> value
std::map<std::string, std::string> FingerprintParts(const std::string& text)
{
	std::map<std::string, std::string> parts;
	size_t at = 0;
	while (at < text.size()) {
		size_t end = text.find('\n', at);
		if (end == std::string::npos)
			end = text.size();
		std::string line = text.substr(at, end - at);
		if (!line.empty() && line.back() == '\r')
			line.pop_back();
		if (const size_t space = line.find(' '); space != std::string::npos)
			parts[line.substr(0, space)] = line.substr(space + 1);
		at = end + 1;
	}
	return parts;
}

bool Server::clearFogOfWar = false, Server::teamReconnaissance = false;

std::string Server::aiSettingsText() const
{
	char buf[512];
	snprintf(buf, sizeof(buf), "aggressiveAI=%d\naiGoldExpansion=%d\naiFocusAttacks=%d\naiEarlyFarms=%d\naiFirstBarracks=%d\naiAdapt=%d\n"
		"aiMinPeasants=%d\naiSurplusBuildings=%d\naiSurplusPerBuilding=%g\naiLendFarmers=%d\naiRetreatHealth=%g\naiAttackWave=%d\n"
		"aiWaveGather=%d\naiWaveSiege=%d\naiWaveFormations=%d\naiFocusFire=%d\n",
		(int)aggressiveAI, (int)aiGoldExpansion, (int)aiFocusAttacks, aiEarlyFarms, aiFirstBarracks, (int)aiAdapt,
		aiMinPeasants, aiSurplusBuildings, aiSurplusPerBuilding, (int)aiLendFarmers, aiRetreatHealth, aiAttackWave,
		(int)aiWaveGather, (int)aiWaveSiege, (int)aiWaveFormations, (int)aiFocusFire);
	std::string text = buf;
	text += "aiAdvanced=" + std::to_string(aiAdvanced) + "\n";
	// agent control: the players an agent played (they stay agent games after loading)
	for (const auto& [id, who] : agentPlayersEver)
		text += "agentPlayer." + std::to_string(id) + "=" + who + "\n";
	text += "aiLifeline=" + std::to_string((int)aiLifeline) + "\n";
	text += "aiFreePeasants=" + std::to_string((int)aiFreePeasants) + "\n";
	text += "aiHomeGuard=" + std::to_string((int)aiHomeGuard) + "\n";
	text += "aiWar=" + std::to_string((int)aiWar) + "\n";
	text += "aiNaval=" + std::to_string((int)aiNaval) + "\n";
	text += "aiHumanFocus=" + std::to_string(aiHumanFocus) + "\n";
	// (the rest of the lobby's that the save game itself doesn't hold: starting resources,
	// population limit, king piece, diplomacy, barbarians are the players' and the level's items)
	text += "aiWeather=" + std::to_string(aiWeather) + "\n";
	text += "aiTakeOver=" + std::to_string((int)aiTakeOver) + "\n";
	text += "modPolicy=" + std::to_string(modPolicy) + "\n";
	// the campaign's named flags (step 17.11): "campaignFlag.<name>=<value>", only when there are any
	for (const auto& [name, value] : campaignFlags) {
		char buf[48];
		snprintf(buf, sizeof(buf), "%.9g", value);
		text += "campaignFlag." + name + "=" + buf + "\n";
	}
	text += "buildPolicy=" + std::to_string(buildPolicy) + "\n";
	text += "allowAgents=" + std::to_string((int)allowAgents) + "\n";
	text += "allowSpectators=" + std::to_string((int)allowSpectators) + "\n";
	text += "maxSpectators=" + std::to_string(maxSpectators) + "\n";
	text += "spectatorMode=" + std::to_string(spectatorMode) + "\n";
	text += "spectatorDelay=" + std::to_string(spectatorDelay) + "\n";
	text += "relaySnapshotEvery=" + std::to_string(relaySnapshotEvery) + "\n";
	text += "clearFogOfWar=" + std::to_string((int)clearFogOfWar) + "\n";
	text += "teamReconnaissance=" + std::to_string((int)teamReconnaissance) + "\n";
	// (always: a guest whose own option differs must hear of the default too)
	text += "improvedFormations=" + std::to_string((int)improvedFormations) + "\n";
	text += "formationsFaceAttacks=" + std::to_string((int)formationsFaceAttacks) + "\n";
	text += "threatAvoidance=" + std::to_string((int)threatAvoidance) + "\n";
	if (cheatMode) // (only when on: the text of other games stays as it was)
		text += "cheatMode=1\n";
	if (aiMinistries) // (the same)
		text += "aiMinistries=1\n";
	if (aiVision) // (the same)
		text += "aiVision=" + std::to_string(aiVision) + "\n";
	if (aiGenerals != 4) // (the same)
		text += "aiGenerals=" + std::to_string(aiGenerals) + "\n";
	if (aiReaction != 100) // (the same)
		text += "aiReaction=" + std::to_string(aiReaction) + "\n";
	if (aiMinistriesSlots != 0) // (the same)
		text += "aiMinistriesSlots=" + std::to_string(aiMinistriesSlots) + "\n";
	// the simulation's step count: each player's AI and each viewer's sight run on their own steps
	// of 10 and 4 (by step and id), so a loaded game goes on with them on the same steps
	if (simStepIndex)
		text += "simStepIndex=" + std::to_string(simStepIndex) + "\n";
	if (gameStart >= 0.0f) {
		char buf[48];
		snprintf(buf, sizeof(buf), "gameStart=%.9g\n", gameStart);
		text += buf;
	}
	// (the peasant counts' next update: a loaded game updated them at once, another moment's counts)
	if (nextPeasantActivityUpdate != 0.0f) {
		char buf[64];
		snprintf(buf, sizeof(buf), "nextPeasantActivityUpdate=%.9g\n", nextPeasantActivityUpdate);
		text += buf;
	}
	// the pause allowance and the times used (only off the defaults, or when used: the text of
	// other games stays as it was)
	if (pauseMinutes != 5)
		text += "pauseMinutes=" + std::to_string(pauseMinutes) + "\n";
	if (pauseWindowMinutes != 30)
		text += "pauseWindowMinutes=" + std::to_string(pauseWindowMinutes) + "\n";
	if (pauseState.owner)
		text += "pauseOwner=" + std::to_string(pauseState.owner) + "\n";
	if (!pauseState.usedMs.empty()) {
		text += "pauseWindow=" + std::to_string(pauseState.window) + "\n";
		for (const auto& [id, ms] : pauseState.usedMs)
			text += "pauseUsed." + std::to_string(id) + "=" + std::to_string(ms) + "\n";
	}
	// the players whose game is over (only when there are: the text of other games stays as it was)
	for (const auto& [id, outcome] : finishedPlayers)
		text += "finished." + std::to_string(id) + "=" + std::to_string((int)outcome) + "\n";
	// diplomacy the save game itself doesn't hold: the chat personalities (SET_CHAT_PERSONALITY)
	// and the diplomacy buttons (ENABLE_/DISABLE_..._WINDOW: on or off, then the tooltip key)
	for (const auto& [id, personality] : chatPersonalities)
		text += "chatPersonality." + std::to_string(id) + "=" + personality + "\n";
	// what a guest may answer: "textWindows.<player id>=<window>..." and "cameraPath.<player id>.<path>=<ends owed>"
	for (const auto& [id, windows] : textWindowsShown) {
		text += "textWindows." + std::to_string(id) + "=";
		for (int w : windows)
			text += std::to_string(w) + " ";
		text += "\n";
	}
	for (const auto& [key, owed] : cameraPathsPlaying)
		text += "cameraPath." + std::to_string(key.first) + "." + std::to_string(key.second) + "=" + std::to_string(owed) + "\n";
	// the objectives' markers on the players' minimaps: "objectiveMarker.<player id>=<kind> <x> <z>
	// <object> <entry>" (the entry last: its name may have spaces), and the human blueprints of the
	// players an AI General took over: "humanBlueprint.<player id>=<blueprint full id>" (a human
	// taking the place back plays the blueprint it had; a loaded game, a snapshot's guest too,
	// knew none and gave it "Human Player")
	for (const auto& [key, m] : objectiveMarkers) {
		char buf[160];
		snprintf(buf, sizeof(buf), "objectiveMarker.%u=%u %.9g %.9g %u ", key.first, (unsigned)m.kind, m.x, m.z, m.object);
		text += buf + key.second + "\n";
	}
	for (const auto& [id, bp] : humanBlueprints)
		if (bp)
			text += "humanBlueprint." + std::to_string(id) + "=" + std::to_string(bp->getFullId()) + "\n";
	for (const auto& [key, state] : diplomacyWindows)
		text += "diplomacyWindow." + std::to_string(key.first) + "." + std::to_string(key.second) + "=" + (state.first ? "1 " : "0 ") + state.second + "\n";
	// the disguises: "disguise.<object id>=<blueprint full id> <subtype> <appearance> <unmasked for ids...>"
	for (const auto& [id, d] : disguises) {
		text += "disguise." + std::to_string(id) + "=" + std::to_string(d.blueprint) + " " + std::to_string(d.subtype) + " " + std::to_string(d.appearance);
		for (uint32_t p : d.unmaskedFor)
			text += " " + std::to_string(p);
		text += "\n";
	}
	// the fog reveals still going: "fogReveal.<n>=<object> <player> <seconds left, -1 for good> <radius>"
	{
		int n = 0;
		for (const FogReveal& r : fogReveals)
			if (r.until < 0.0f || r.until > timeManager.currentTime)
				text += "fogReveal." + std::to_string(n++) + "=" + std::to_string(r.object) + " " + std::to_string(r.player) + " "
					+ std::to_string(r.until < 0.0f ? -1.0f : r.until - timeManager.currentTime) + " " + std::to_string(r.radius) + "\n";
	}
	// "aiScript.<player id>=<Lua AI>"
	for (const auto& [id, name] : aiScripts)
		if (!name.empty())
			text += "aiScript." + std::to_string(id) + "=" + name + "\n";
	// wkbai's day and night, seasons and weather (only when on: older builds read the same file)
	if (environment.enabled()) {
		text += environment.settings.text();
		text += "aiWeather=" + std::to_string(aiWeather) + "\n";
	}
	return text;
}

void Server::applyAiSettingsText(const std::string& text, bool scriptsOnly)
{
	// (a game from before the option: when it began isn't known, so none of the opening's gifts)
	if (!scriptsOnly && text.find("aggressiveAI=") != std::string::npos && text.find("aiFreePeasants=") == std::string::npos)
		aiFreePeasants = false;
	size_t start = 0;
	while (start < text.size()) {
		size_t end = text.find('\n', start);
		if (end == std::string::npos)
			end = text.size();
		const std::string line = text.substr(start, end - start);
		start = end + 1;
		// (a campaign flag's name can hold a '='; its value, a number, can't)
		const size_t eq = line.rfind("campaignFlag.", 0) == 0 ? line.rfind('=') : line.find('=');
		if (eq == std::string::npos)
			continue;
		const std::string name = line.substr(0, eq);
		const float v = (float)atof(line.c_str() + eq + 1);
		if (name.rfind("agentPlayer.", 0) == 0) {
			agentPlayersEver[(uint32_t)atoi(name.c_str() + 12)] = line.substr(eq + 1);
			continue;
		}
		if (name.rfind("aiScript.", 0) == 0) {
			aiScripts[(uint32_t)atoi(name.c_str() + 9)] = line.substr(eq + 1);
			continue;
		}
		if (scriptsOnly)
			continue;
		if (name.rfind("campaignFlag.", 0) == 0) {
			campaignFlags[name.substr(13)] = v;
			continue;
		}
		if (name.rfind("chatPersonality.", 0) == 0) {
			chatPersonalities[(uint32_t)strtoul(name.c_str() + 16, nullptr, 10)] = line.substr(eq + 1);
			continue;
		}
		if (name.rfind("disguise.", 0) == 0) {
			Disguise d;
			const uint32_t id = (uint32_t)strtoul(name.c_str() + 9, nullptr, 10);
			const char* c = line.c_str() + eq + 1;
			char* e = nullptr;
			d.blueprint = (uint32_t)strtoul(c, &e, 10); c = e;
			d.subtype = (int)strtol(c, &e, 10); c = e;
			d.appearance = (int)strtol(c, &e, 10); c = e;
			for (;;) {
				const uint32_t p = (uint32_t)strtoul(c, &e, 10);
				if (e == c)
					break;
				d.unmaskedFor.insert(p);
				c = e;
			}
			if (id && d.blueprint)
				disguises[id] = std::move(d);
			continue;
		}
		if (name.rfind("fogReveal.", 0) == 0) {
			FogReveal r{};
			float left = 0.0f;
			if (sscanf(line.c_str() + eq + 1, "%u %u %f %f", &r.object, &r.player, &left, &r.radius) == 4) {
				r.until = left < 0.0f ? -1.0f : timeManager.currentTime + left;
				fogReveals.push_back(r);
			}
			continue;
		}
		if (name.rfind("textWindows.", 0) == 0) {
			const uint32_t id = (uint32_t)strtoul(name.c_str() + 12, nullptr, 10);
			const char* c = line.c_str() + eq + 1;
			char* e = nullptr;
			for (;;) {
				const long w = strtol(c, &e, 10);
				if (e == c)
					break;
				textWindowsShown[id].insert((int)w);
				c = e;
			}
			continue;
		}
		if (name.rfind("cameraPath.", 0) == 0) {
			const uint32_t id = (uint32_t)strtoul(name.c_str() + 11, nullptr, 10);
			const size_t dot = name.find('.', 11);
			const int owed = atoi(line.c_str() + eq + 1);
			if (dot != std::string::npos && owed > 0)
				cameraPathsPlaying[{ id, atoi(name.c_str() + dot + 1) }] = std::min(owed, 64);
			continue;
		}
		if (name.rfind("objectiveMarker.", 0) == 0) {
			const uint32_t id = (uint32_t)strtoul(name.c_str() + 16, nullptr, 10);
			unsigned kind = 0, object = 0;
			float x = 0.0f, z = 0.0f;
			int used = 0;
			if (id && sscanf(line.c_str() + eq + 1, "%u %f %f %u %n", &kind, &x, &z, &object, &used) >= 4 && kind && used > 0) {
				ObjectiveMarker m;
				m.kind = (uint8_t)kind;
				m.x = x;
				m.z = z;
				m.object = object;
				objectiveMarkers[{ id, line.substr(eq + 1 + used) }] = m;
			}
			continue;
		}
		if (name.rfind("humanBlueprint.", 0) == 0) {
			// (by its full id until the game set is there: a save's settings come before it)
			const uint32_t id = (uint32_t)strtoul(name.c_str() + 15, nullptr, 10);
			if (id)
				humanBlueprintIds[id] = (uint32_t)strtoul(line.c_str() + eq + 1, nullptr, 10);
			continue;
		}
		if (name.rfind("diplomacyWindow.", 0) == 0) {
			const uint32_t id = (uint32_t)strtoul(name.c_str() + 16, nullptr, 10);
			const size_t dot = name.find('.', 16);
			const std::string value = line.substr(eq + 1);
			if (dot != std::string::npos && !value.empty())
				diplomacyWindows[{ id, atoi(name.c_str() + dot + 1) }] = { value[0] == '1', value.size() > 2 ? value.substr(2) : std::string() };
			continue;
		}
		if (name.rfind("pauseUsed.", 0) == 0) {
			if (const uint32_t id = (uint32_t)strtoul(name.c_str() + 10, nullptr, 10); id)
				pauseState.usedMs[id] = (uint32_t)strtoul(line.c_str() + eq + 1, nullptr, 10);
			continue;
		}
		if (name == "pauseOwner") { pauseState.owner = (uint32_t)strtoul(line.c_str() + eq + 1, nullptr, 10); continue; }
		if (name == "pauseWindow") { pauseState.window = (uint32_t)strtoul(line.c_str() + eq + 1, nullptr, 10); continue; }
		if (name == "pauseMinutes") { pauseMinutes = std::max(0, (int)v); continue; }
		if (name == "pauseWindowMinutes") { pauseWindowMinutes = std::max(1, (int)v); continue; }
		if (name.rfind("finished.", 0) == 0) {
			if (const uint32_t id = (uint32_t)strtoul(name.c_str() + 9, nullptr, 10); id && (v == 1 || v == 2))
				finishedPlayers[id] = (uint8_t)v;
			continue;
		}
		if (environment.settings.apply(name, v)) continue;
		if (name == "aggressiveAI") aggressiveAI = v != 0;
		else if (name == "improvedFormations") improvedFormations = v != 0;
		else if (name == "formationsFaceAttacks") formationsFaceAttacks = v != 0;
		else if (name == "threatAvoidance") threatAvoidance = v != 0;
		else if (name == "cheatMode") cheatMode = v != 0;
		else if (name == "aiTakeOver") aiTakeOver = v != 0;
		else if (name == "modPolicy") modPolicy = (int)v;
		else if (name == "buildPolicy") buildPolicy = (int)v;
		else if (name == "allowAgents") allowAgents = v != 0;
		else if (name == "allowSpectators") allowSpectators = v != 0;
		else if (name == "maxSpectators") maxSpectators = (int)v;
		else if (name == "spectatorMode") spectatorMode = std::clamp((int)v, 0, 1);
		else if (name == "spectatorDelay") spectatorDelay = std::clamp((int)v, 0, (int)MAX_SPECTATOR_DELAY);
		else if (name == "relaySnapshotEvery") relaySnapshotEvery = std::clamp((int)v, 1, 60);
		else if (name == "clearFogOfWar") clearFogOfWar = v != 0;
		else if (name == "teamReconnaissance") teamReconnaissance = v != 0;
		else if (name == "aiAdvanced") aiAdvanced = (int)v;
		else if (name == "aiLifeline") aiLifeline = v != 0;
		else if (name == "aiFreePeasants") aiFreePeasants = v != 0;
		else if (name == "aiHomeGuard") aiHomeGuard = v != 0;
		else if (name == "aiWar") aiWar = v != 0;
		else if (name == "aiNaval") aiNaval = v != 0;
		else if (name == "aiMinistries") aiMinistries = v != 0;
		else if (name == "aiVision") aiVision = (int)v;
		else if (name == "aiGenerals") aiGenerals = (int)v;
		else if (name == "aiReaction") aiReaction = std::clamp((int)v, 25, 400);
		else if (name == "aiMinistriesSlots") aiMinistriesSlots = (int)v;
		else if (name == "gameStart") gameStart = strtof(line.c_str() + eq + 1, nullptr);
		else if (name == "simStepIndex") simStepIndex = (uint64_t)atoll(line.c_str() + eq + 1);
		else if (name == "nextPeasantActivityUpdate") nextPeasantActivityUpdate = strtof(line.c_str() + eq + 1, nullptr);
		else if (name == "aiHumanFocus") aiHumanFocus = (int)v;
		else if (name == "aiWeather") aiWeather = (int)v;
		else if (name == "aiGoldExpansion") aiGoldExpansion = v != 0;
		else if (name == "aiFocusAttacks") aiFocusAttacks = v != 0;
		else if (name == "aiEarlyFarms") aiEarlyFarms = (int)v;
		else if (name == "aiFirstBarracks") aiFirstBarracks = (int)v;
		else if (name == "aiAdapt") aiAdapt = v != 0;
		else if (name == "aiMinPeasants") aiMinPeasants = (int)v;
		else if (name == "aiSurplusBuildings") aiSurplusBuildings = (int)v;
		else if (name == "aiSurplusPerBuilding") aiSurplusPerBuilding = v;
		else if (name == "aiLendFarmers") aiLendFarmers = v != 0;
		else if (name == "aiRetreatHealth") aiRetreatHealth = v;
		else if (name == "aiAttackWave") aiAttackWave = (int)v;
		else if (name == "aiWaveGather") aiWaveGather = v != 0;
		else if (name == "aiWaveSiege") aiWaveSiege = v != 0;
		else if (name == "aiWaveFormations") aiWaveFormations = v != 0;
		else if (name == "aiFocusFire") aiFocusFire = v != 0;
	}
}

std::string Server::luaAIKey(std::string name)
{
	for (char& c : name)
		if (c >= 'A' && c <= 'Z')
			c += 'a' - 'A';
	return name;
}

bool Server::luaAICode(const std::string& name, std::string& code) const
{
	if (replay || lockNet)
		if (auto it = keptScripts.find(luaAIKey(name)); it != keptScripts.end()) {
			code = it->second;
			return true;
		}
	const std::string path = LuaAIPath(name);
	if ((lockNet && !lockNet->host) || !FileExists(path.c_str()))
		return false;
	char* text = nullptr;
	int size = 0;
	LoadFile(path.c_str(), &text, &size);
	if (!text)
		return false;
	code.assign(text, size);
	free(text);
	return true;
}

bool Server::startRecording(const std::filesystem::path& folder, const std::string& setupJson)
{
	stopRecording();
	std::error_code ec;
	const bool newFolder = std::filesystem::create_directories(folder, ec);
	// (no half recording left in the list of them)
	auto refuse = [&]() {
		if (newFolder)
			std::filesystem::remove_all(folder, ec);
		return false;
	};
	if (!saveGame(PathToUtf8(folder / "start.sav").c_str()))
		return refuse();
	// The files the replay sets its game up from, each written whole or the recording not started
	// (a full disk: no recording, not one whose replay goes its own way from a cut-off ai.txt).
	auto writeWhole = [&](const std::filesystem::path& path, const std::string& text) {
		if (WriteFileWhole(path, text.data(), text.size()))
			return true;
		printf("Can't write %s\n", PathToUtf8(path).c_str());
		return false;
	};
	// a replay from start.sav (no new level's setup) loads it as it was saved (the heights as
	// saved, the clock to the millisecond: a lockstep guest who joined the running game records
	// from the game as the host's snapshot gave it)
	if (!writeWhole(folder / "start.json", nlohmann::json{ { "exact", true }, { "psTime", timeManager.psCurrentTime } }.dump()))
		return refuse();
	if (!setupJson.empty() && !writeWhole(folder / "setup.json", setupJson))
		return refuse();
	if (!writeWhole(folder / "ai.txt", aiSettingsText()))
		return refuse();
	// a host's map this computer plays its copy of (NetMaps.h): the replay uses it again
	if (!NetMaps::WriteInUse(folder)) {
		printf("Can't write %s\n", PathToUtf8(folder / "netmaps.txt").c_str());
		return refuse();
	}
	if (!writeWhole(folder / "fingerprint.txt", simFingerprint()))
		return refuse();
	// the Lua AIs as they are now, so that the replay plays them though they change later
	// (a lockstep guest's: the host's, which it plays, not its own of the same name)
	for (const auto& [id, name] : aiScripts) {
		std::string script;
		if (name.empty() || !luaAICode(name, script))
			continue;
		std::filesystem::create_directories(folder / "LuaAI", ec);
		if (!writeWhole(folder / "LuaAI" / PathFromUtf8(name + ".lua"), script))
			return refuse();
	}
	FILE* f = _wfopen((folder / "events.bin").wstring().c_str(), L"wb");
	if (!f)
		return refuse();
	recording = std::make_unique<Recording>();
	recording->file = f;
	recording->path = folder / "events.bin";
	recording->lastTime = timeManager.psCurrentTime;
	// the header: "WKBREC1", which client controls which player
	fwrite("WKBREC1", 1, 7, f);
	const uint8_t clients = (uint8_t)clientPlayerObjects.size();
	fwrite(&clients, 1, 1, f);
	for (const SrvGORef& ref : clientPlayerObjects) {
		const uint32_t id = ref ? ref->id : 0;
		fwrite(&id, 4, 1, f);
	}
	// agent control: whoever has it on as the game starts, as recorded messages (they told the
	// server in the lobby, before the recording), so a replay shows it from the first step
	for (size_t i = 0; i < clientInfos.size(); i++)
		if (clientInfos[i].agent) {
			fputc('M', f);
			const uint8_t client = (uint8_t)i;
			const uint8_t msg[2] = { (uint8_t)NETSRVMSG_AGENT_STATE, 1 };
			const uint16_t length = 2;
			fwrite(&client, 1, 1, f);
			fwrite(&length, 2, 1, f);
			fwrite(msg, 1, 2, f);
		}
	if (!recording->flush()) {
		recording.reset();
		return refuse();
	}
	printf("Recording the game to %s\n", PathToUtf8(folder).c_str());
	return true;
}

void Server::stopRecording()
{
	recording.reset();
}

bool Server::startReplay(const std::filesystem::path& folder)
{
	keptScripts.clear();
	{
		std::error_code ec;
		for (std::filesystem::directory_iterator it(folder / "LuaAI", ec), end; !ec && it != end; it.increment(ec)) {
			std::error_code fec;
			if (!it->is_regular_file(fec) || it->path().extension() != ".lua")
				continue;
			std::ifstream in(it->path(), std::ios::binary);
			keptScripts[luaAIKey(PathToUtf8(it->path().stem()))].assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
		}
	}
	if (FILE* ai = _wfopen((folder / "ai.txt").wstring().c_str(), L"rb")) {
		std::string text;
		char buf[256];
		size_t n;
		while ((n = fread(buf, 1, sizeof(buf), ai)) > 0)
			text.append(buf, n);
		fclose(ai);
		applyAiSettingsText(text);
	}
	// the recording's simulation settings, and what else differs (an older recording has none)
	std::vector<std::string> fingerprintDiffs;
	if (FILE* fp = _wfopen((folder / "fingerprint.txt").wstring().c_str(), L"rb")) {
		std::string text;
		char buf[256];
		size_t n;
		while ((n = fread(buf, 1, sizeof(buf), fp)) > 0)
			text.append(buf, n);
		fclose(fp);
		const std::map<std::string, std::string> recorded = FingerprintParts(text);
		if (auto it = recorded.find("settings"); it != recorded.end())
			applySimSettings(it->second);
		const std::map<std::string, std::string> here = FingerprintParts(simFingerprint());
		for (const auto& [part, value] : recorded) {
			auto it = here.find(part);
			const std::string mine = it != here.end() ? it->second : std::string("(none)");
			if (mine != value) {
				fingerprintDiffs.push_back(part + ": recorded " + value + ", here " + mine);
				printf("REPLAY fingerprint differs, %s\n", fingerprintDiffs.back().c_str());
			}
		}
	}
	FILE* f = _wfopen((folder / "events.bin").wstring().c_str(), L"rb");
	if (!f)
		return false;
	auto r = std::make_unique<Replay>();
	r->fingerprintDiffs = std::move(fingerprintDiffs);
	char magic[7] = {};
	uint8_t clients = 0;
	if (fread(magic, 1, 7, f) != 7 || memcmp(magic, "WKBREC1", 7) != 0 || fread(&clients, 1, 1, f) != 1) {
		fclose(f);
		return false;
	}
	for (uint8_t i = 0; i < clients; i++) {
		uint32_t id = 0;
		fread(&id, 4, 1, f);
		r->clientPlayers.push_back(id);
	}
	int type;
	while ((type = fgetc(f)) != EOF) {
		Replay::Event e;
		e.type = (char)type;
		if (type == 'S') {
			uint8_t paused = 0;
			if (fread(&e.ms, 4, 1, f) != 1 || fread(&paused, 1, 1, f) != 1 || fread(&e.count, 4, 1, f) != 1)
				break;
			e.paused = paused != 0;
			// (none written; a damaged file's: replayEvent's run count would wrap to 4 billion steps)
			if (e.count == 0)
				continue;
		}
		else if (type == 'M') {
			uint8_t client = 0;
			uint16_t length = 0;
			if (fread(&client, 1, 1, f) != 1 || fread(&length, 2, 1, f) != 1)
				break;
			e.client = client;
			e.data.resize(length);
			if (length && fread(e.data.data(), 1, length, f) != length)
				break;
		}
		else if (type == 'R') {
			// a client left: its index, whether an AI took over, the player, the AI General
			uint8_t client = 0, took = 0;
			uint32_t ids[2] = {};
			if (fread(&client, 1, 1, f) != 1 || fread(&took, 1, 1, f) != 1 || fread(ids, 4, 2, f) != 2)
				break;
			e.client = client;
			e.takeOver = took != 0;
			e.count = ids[0];
			e.ms = ids[1];
		}
		else if (type == 'H') {
			// the state's hash before simulate() call number e.count
			if (fread(&e.count, 4, 1, f) != 1 || fread(&e.hash, 8, 1, f) != 1)
				break;
		}
		else
			break;
		r->events.push_back(std::move(e));
	}
	fclose(f);
	uint64_t total = 0;
	for (const Replay::Event& e : r->events)
		if (e.type == 'S')
			total += (uint64_t)e.ms * e.count;
	replayTotalMs = (uint32_t)std::min<uint64_t>(total, UINT32_MAX);
	replayPlayedMs = 0;
	replaySeekMs = 0;
	replay = std::move(r);
	// agent control: the recorded players' states only (the viewer's own isn't the game's)
	for (ClientInfo& info : clientInfos)
		info.agent = false;
	// the recorded clients' players (the header), for those not connected now: a client with no
	// player places and orders nothing (handlePacket, since lockstep), so a replay without them
	// dropped every recorded order of a guest, or of the host when none watches
	for (size_t i = 0; i < replay->clientPlayers.size(); i++)
		if (replay->clientPlayers[i] && (i >= clientPlayerObjects.size() || !clientPlayerObjects[i]))
			setClientPlayerControl((int)i, replay->clientPlayers[i]);
	sendAgentPlayers();
	printf("Replaying %s: %zu events\n", PathToUtf8(folder).c_str(), replay->events.size());
	return true;
}

bool Server::replayEvent()
{
	if (!replay || replay->next >= replay->events.size())
		return false;
	Replay::Event& e = replay->events[replay->next];
	if (e.type == 'H') {
		// lockstep's check: the same state as the recorded game at this step
		replay->next++;
		if (e.count != replay->steps) {
			if (replay->desyncStep == UINT32_MAX)
				printf("REPLAY DESYNC the recording's hash is for step %u, the replay is at step %u\n", e.count, replay->steps);
			replay->desyncStep = std::min(replay->desyncStep, replay->steps);
			return true;
		}
		// (as the recording's hash: after the removed objects are freed, Server::simulate)
		freeDeletedObjects();
		const uint64_t hash = stateHash();
		replay->hashesChecked++;
		if (hash != e.hash && replay->desyncStep == UINT32_MAX) {
			replay->desyncStep = e.count;
			replay->desyncRecorded = e.hash;
			replay->desyncReplayed = hash;
			printf("REPLAY DESYNC at step %u (%.2f s into the recording): recorded %016llx, replayed %016llx\n", e.count,
				replayPlayedMs / 1000.0, (unsigned long long)e.hash, (unsigned long long)hash);
		}
		return true;
	}
	if (e.type == 'M') {
		// the recorded game speed doesn't change the game (its steps are as recorded): the
		// replay goes at the viewer's
		if (e.data.empty() || (uint8_t)e.data[0] != NETSRVMSG_CHANGE_GAME_SPEED)
			handlePacket(e.client, e.data);
		replay->next++;
		return true;
	}
	if (e.type == 'R') {
		// as recorded: the client's place goes, the same AI General takes its player over
		// (e.count: the player id, e.ms: the AI General's blueprint)
		replay->next++;
		if (e.client <= 0)
			return true;
		ServerGameObject* player = findObject(e.count);
		if ((size_t)e.client < clientPlayerObjects.size()) {
			if (ServerGameObject* p = clientPlayerObjects[e.client])
				p->clientIndex = -1;
			clientPlayerObjects.erase(clientPlayerObjects.begin() + e.client);
			if ((size_t)e.client < clientInfos.size())
				clientInfos.erase(clientInfos.begin() + e.client);
			for (size_t i = 0; i < clientPlayerObjects.size(); i++)
				if (ServerGameObject* p = clientPlayerObjects[i])
					p->clientIndex = (int)i;
		}
		if (e.takeOver && player)
			if (const GameObjBlueprint* general = gameSet->getBlueprint(e.ms))
				takeOverByAI(player, general);
		return true;
	}
	if (!replay->leftInRun)
		replay->leftInRun = e.count;
	// one simulate() as recorded: the clock moved by e.ms, paused or not
	timeManager.paused = e.paused;
	timeManager.previousTime = timeManager.currentTime;
	timeManager.psCurrentTime += e.ms;
	timeManager.currentTime = (float)timeManager.psCurrentTime / 1000.0f;
	timeManager.elapsedTime = timeManager.currentTime - timeManager.previousTime;
	simulate();
	replay->steps++;
	replayPlayedMs += e.ms;
	if (--replay->leftInRun == 0)
		replay->next++;
	return true;
}

void Server::deleteObject(ServerGameObject * obj)
{
	if (obj->deleted) return;
	obj->deleted = true;
	// (the unit history: a tracked unit's kills kept in its record)
	unitHistory.deleted(obj);
	// a building removed with no hit points left was destroyed (upgrades and finished foundations
	// are removed with theirs): counted for its player, for the AI tests
	if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && gameSet) {
		static uint64_t itemsOf = 0; // (the serial: another game set can be made at the same address)
		static int hp = -1, hpCap = -1, isFoundation = -1;
		if (itemsOf != gameSet->serial) {
			itemsOf = gameSet->serial;
			hp = gameSet->items.names.getIndex("Hit Points");
			hpCap = gameSet->items.names.getIndex("Hit Point Capacity");
			isFoundation = gameSet->items.names.getIndex("Is a Foundation");
		}
		if (hp >= 0 && obj->getItem(hp) <= 0.0f && !(isFoundation >= 0 && obj->getItem(isFoundation) > 0.0f))
			if (ServerGameObject* player = obj->getPlayer()) {
				buildingsDestroyed[player->id]++;
				if (hpCap >= 0)
					buildingHpDestroyed[player->id] += obj->getItem(hpCap);
			}
	}
	// A settlement removed with peasants asleep in it (wkbai's lodging): they go to another settlement
	// of the player instead of with it. The scripts' "Settlement UnAssociate With Resources Near Me On
	// Death" hands its subordinates to the nearest settlement (TRANSFER_CONTROL) before the REMOVE, but
	// FINDER_SUBORDINATES skips the disabled, and a lodger is disabled: Heavy Forest seed 4, Elinor's
	// Village Wood fell at night and its 47 sleepers went with its town. The lodging lets them out
	// at its next tick (their shelter gone). WKB_LODGERS_WITH_TOWN: as before.
	static const bool lodgersWithTown = getenv("WKB_LODGERS_WITH_TOWN") != nullptr;
	if (!lodgersWithTown && (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_TOWN || obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CITY)) {
		std::vector<ServerGameObject*> lodgers;
		for (auto& st : obj->children)
			for (CommonGameObject* child : st.second) {
				auto* c = (ServerGameObject*)child;
				if (!c->deleted && c->lodging != 0 && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
					lodgers.push_back(c);
			}
		if (ServerGameObject* player = obj->getPlayer(); player && !lodgers.empty()) {
			// the heir: the player's city, else its town with the lowest id, else the player
			ServerGameObject* heir = nullptr;
			for (auto& st : player->children)
				for (CommonGameObject* child : st.second) {
					auto* c = (ServerGameObject*)child;
					if (c == obj || c->deleted || (c->flags & CommonGameObject::fTerminated)
						|| (c->blueprint->bpClass != Tags::GAMEOBJCLASS_CITY && c->blueprint->bpClass != Tags::GAMEOBJCLASS_TOWN))
						continue;
					const bool city = c->blueprint->bpClass == Tags::GAMEOBJCLASS_CITY;
					const bool heirCity = heir && heir->blueprint->bpClass == Tags::GAMEOBJCLASS_CITY;
					if (!heir || (city && !heirCity) || (city == heirCity && c->id < heir->id))
						heir = c;
				}
			std::sort(lodgers.begin(), lodgers.end(), [](const ServerGameObject* x, const ServerGameObject* y) { return x->id < y->id; });
			for (ServerGameObject* c : lodgers)
				c->setParent(heir ? heir : player);
		}
	}
	// An army removed hands its formations and units to its player instead of taking them along: an
	// army only commands them. Valhalla's "Form up my company" forms the mustered company into a Column
	// (CREATE_FORMATION, run by the army, puts the formation under it) and then REMOVEs the army; the
	// 48 Mounted Spearmen of two League Of Knights went with it 8 s into the game.
	if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_ARMY) {
		if (ServerGameObject* player = obj->getPlayer(); player && player != obj) {
			std::vector<ServerGameObject*> kept;
			for (auto& st : obj->children)
				for (CommonGameObject* child : st.second) {
					auto* c = (ServerGameObject*)child;
					if (!c->deleted && (c->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION || c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER))
						kept.push_back(c);
				}
			for (ServerGameObject* c : kept)
				c->setParent(player);
		}
	}
	// delete subordinates first
	for (auto& st : obj->children) {
		for (CommonGameObject* child : st.second) {
			deleteObject((ServerGameObject*)child);
		}
	}
	if (objToDeleteLast) {
		objToDeleteLast->nextDeleted = obj;
		objToDeleteLast = obj;
	}
	else {
		objToDelete = obj;
		objToDeleteLast = obj;
	}

	if (obj->parent) {
		obj->parent->dyncast<ServerGameObject>()->notifySubordinateRemoved();
	}
}

void Server::destroyObject(ServerGameObject* obj)
{
	// remove associations from/to this object
	for (auto& ref : obj->associates)
		for (const SrvGORef& ass : ref.second) {
			assert(ass.get());
			ass->associators[ref.first].erase(obj);
			ass->associatorSeq.erase({ ref.first, obj->id });
		}
	for (auto& ref : obj->associators)
		for (const SrvGORef& ass : ref.second) {
			assert(ass.get());
			ass->associates[ref.first].erase(obj);
		}

	// remove from parent's children
	auto& vec = obj->parent->children.at(obj->blueprint);
	vec.erase(std::find(vec.begin(), vec.end(), obj));
	//std::swap(*std::find(vec.begin(), vec.end(), obj), vec.back());
	//vec.pop_back();

	if (obj->sightBlock >= 0)
		updateSightBlock(obj, true);

	// off its tile's pointers (objList keeps the id, which no longer finds it)
	if (obj->tileIndex >= 0 && tiles) {
		auto& ptrs = tiles[obj->tileIndex].objects;
		if (auto it = std::find(ptrs.begin(), ptrs.end(), (CommonGameObject*)obj); it != ptrs.end())
			ptrs.erase(it);
	}

	// remove from ID map
	idmapErase(obj->id);

	// delete the object, bye!
	int id = obj->id;
	delete obj;

	// report removal to the clients
	NetPacketWriter msg(NETCLIMSG_OBJECT_REMOVED);
	msg.writeUint32(id);
	sendToAll(msg);
}

ServerGameObject* Server::loadObject(GSFileParser & gsf, const std::string &clsname)
{
	int cls = Tags::GAMEOBJCLASS_tagDict.getTagID(clsname.c_str());
	int goid = gsf.nextInt();
	std::string bpname = gsf.nextString(true);

	const GameObjBlueprint *blueprint;
	if (bpname.empty())
		blueprint = predec[goid];
	else
		blueprint = gameSet->findBlueprint(cls, bpname);
	if (!blueprint) {
		// left out, up to its END_ tag: an object without a blueprint crashed the load (a map
		// compiled by an older compiler wrote props as containers of the same name; step 17.9)
		printf("Save: object %d \"%s\" (%s): no such blueprint in the game set, left out\n", goid, bpname.c_str(), clsname.c_str());
		const std::string endtag = "END_" + clsname;
		int depth = 1;
		gsf.advanceLine();
		while (!gsf.eof) {
			const std::string tag = gsf.nextTag();
			if (tag == clsname) depth++;
			else if (tag == endtag && --depth == 0) return nullptr; // (on its END_ line, as a loaded object returns)
			gsf.advanceLine();
		}
		return nullptr;
	}

	ServerGameObject *obj = createObject(blueprint, goid);
	obj->sightFromSave = true;

	gsf.advanceLine();
	std::string endtag = "END_" + clsname;
	// A building's POSITION waits for its ORIENTATION (the next line in saves), so that its
	// footprint goes straight onto its turned tiles. Put down unturned first, a building could
	// take another's shared (passable) tile and leave it empty as it turned: a turned Manor
	// lost a tile to its gatehouse loaded after it.
	const bool footprinted = blueprint && blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && blueprint->footprint;
	std::optional<Vector3> pendingPosition;
	auto placePending = [&]() {
		if (pendingPosition) {
			obj->setPosition(*pendingPosition);
			if (exactPositions)
				obj->position.y = pendingPosition->y;
			pendingPosition.reset();
		}
	};
	while (!gsf.eof) {
		std::string strtag = gsf.nextTag();
		// ANIMATION_STATE "<animation>" <variant> <start, ms> <rate> <0>: what the
		// object is playing, as the original saves it (its rate from PLAY_ANIMATION_TO_FIT).
		// Without it, loaded units had no animation and their animation triggers ran on the
		// wrong length.
		// LANDSCAPE <id> (the level's terrain, holding its MAP): not an object here, its id kept
		// for saving
		if (strtag == "LANDSCAPE") {
			landscapeId = (uint32_t)gsf.nextInt();
			gsf.advanceLine();
			continue;
		}
		if (strtag == "ANIMATION_STATE") {
			const int anim = gameSet->animations.names.getIndex(gsf.nextString(true));
			const int variant = gsf.nextInt();
			const float start = gsf.nextInt() / 1000.0f;
			const float rate = gsf.nextFloat();
			if (anim > 0) {
				obj->animationVariant = std::max(0, variant);
				obj->setAnimation(anim, false, -1, start, rate);
			}
			gsf.advanceLine();
			continue;
		}
		// PARAM_BLOCK ... END_OF_PARAM_BLOCK: a building's order for the units it spawns (its rally
		// point), as WKB.exe saves it: PARAM_ORDER_BLUEPRINT_NAME "<command>" and PARAM_OBJECT_ID
		// <target> or PARAM_DESTINATION <x> <z>. Not read before: a loaded game's new peasants
		// stood idle at their Manor instead of going to the tree or farm their rally point named.
		if (strtag == "PARAM_BLOCK") {
			gsf.advanceLine();
			std::string orderName;
			uint32_t targetId = 0;
			bool hasDestination = false;
			Vector3 destination(-1.0f, 0.0f, 0.0f);
			while (!gsf.eof) {
				const std::string ptag = gsf.nextTag();
				if (ptag == "PARAM_ORDER_BLUEPRINT_NAME")
					orderName = gsf.nextString(true);
				else if (ptag == "PARAM_OBJECT_ID")
					targetId = (uint32_t)gsf.nextInt();
				else if (ptag == "PARAM_DESTINATION") {
					destination.x = gsf.nextFloat();
					destination.z = gsf.nextFloat();
					hasDestination = true;
				}
				else if (ptag == "END_OF_PARAM_BLOCK")
					break;
				gsf.advanceLine();
			}
			// the command, by its name (despite the tag: WKB.exe's Marjoria's Keep save has "Train",
			// a command with no order of that name); else the command giving that order, one for
			// spawned units first
			const int order = gameSet->orders.names.getIndex(orderName);
			int command = gameSet->commands.names.getIndex(orderName);
			for (size_t i = 0; command < 0 && order >= 0 && i < gameSet->commands.size(); i++)
				if (gameSet->commands[i].order == &gameSet->orders[order] && gameSet->commands[i].canBeAssignedToSpawnedUnits)
					command = (int)i;
			if (command >= 0 && (targetId || hasDestination)) {
				obj->spawnedUnitCommand = command;
				obj->spawnedUnitFaceTo = Vector3(-1.0f, 0.0f, 0.0f);
				if (targetId) {
					obj->spawnedUnitTarget = targetId; // (by id: found when it is needed)
					obj->spawnedUnitDestination = Vector3(-1.0f, 0.0f, 0.0f);
				}
				else {
					obj->spawnedUnitTarget = nullptr;
					if (terrain)
						destination.y = terrain->getHeightEx(destination.x, destination.z, false);
					obj->spawnedUnitDestination = destination;
				}
			}
			else if (!orderName.empty())
				printf("WARNING: object %u's spawned unit order \"%s\" not known\n", obj->id, orderName.c_str());
			gsf.advanceLine();
			continue;
		}
		int tag = Tags::GAMEOBJ_tagDict.getTagID(strtag.c_str());
		switch (tag) {
		case Tags::GAMEOBJ_ITEM: {
			std::string itemstr = gsf.nextString(true);
			int item = gameSet->items.names.getIndex(itemstr);
			if (item != -1) {
				// a wkbai save's held even at the value it reads anyway (setItem would skip it)
				const float value = gsf.nextFloat();
				if (s_holdLoadedItems && obj->getItem(item) == value)
					obj->items[item] = value;
				else
					obj->setItem(item, value);
			}
			else
				printf("WARNING: Item \"%s\" doesn't exist!\n", itemstr.c_str());
			break;
		}
		case Tags::GAMEOBJ_POSITION: {
			float x = gsf.nextFloat();
			float y = gsf.nextFloat();
			float z = gsf.nextFloat();
			if (footprinted)
				pendingPosition = Vector3(x, y, z);
			else {
				obj->setPosition(Vector3(x, y, z));
				if (exactPositions)
					obj->position.y = y;
			}
			break;
		}
		case Tags::GAMEOBJ_ORIENTATION: {
			float x = gsf.nextFloat();
			float y = gsf.nextFloat();
			float z = gsf.nextFloat();
			if (pendingPosition) {
				// turned where it is not yet (no tiles), then put down turned
				obj->orientation = Vector3(x, y, z);
				placePending();
			}
			obj->setOrientation(Vector3(x, y, z));
			break;
		}
		case Tags::GAMEOBJ_MAP: {
			std::string mapfp = gsf.nextString(true);
			mapFile = mapfp;
			LoadingDetail("the map");
			this->terrain = new Terrain();
			this->terrain->readFromFile(mapfp.c_str());
			mapHash = TerrainHash(*this->terrain);
			LoadingDetail("the level's objects");
			sendToAll(NetStringPacket(NETCLIMSG_TERRAIN_SET, mapfp));
			// (the map's hash is the map's as read: the fingerprint's, the same on every peer)
			if (!groundToLoad.empty()) {
				restoreLevelled(groundToLoad);
				groundToLoad.clear();
			}
			// the host's water design for the map (a client's own could differ, or be missing)
			sendHostData(2, this->terrain->waterDesign ? this->terrain->waterDesign->toText() : std::string());
			auto area = this->terrain->getNumPlayableTiles();
			this->tiles = std::make_unique<Tile[]>(area.first * area.second);
			sightBlocksWidth = (area.first + SIGHT_BLOCK - 1) / SIGHT_BLOCK;
			sightBlocksHeight = (area.second + SIGHT_BLOCK - 1) / SIGHT_BLOCK;
			sightBlocks.assign(sightBlocksWidth * sightBlocksHeight, {});
			break;
		}
		case Tags::GAMEOBJ_COLOUR_INDEX: {
			obj->setColor(gsf.nextInt());
			break;
		}
		case Tags::GAMEOBJ_SUBTYPE: {
			obj->setSubtypeAndAppearance(obj->blueprint->subtypeNames.getIndex(gsf.nextString(true)), obj->appearance);
			break;
		}
		case Tags::GAMEOBJ_APPEARANCE: {
			std::string subtype = gsf.nextString(true);
			std::string appear = gsf.nextString(true);
			obj->setSubtypeAndAppearance(obj->blueprint->subtypeNames.getIndex(subtype), gameSet->appearances.names.getIndex(appear));
			break;
		}
		case Tags::GAMEOBJ_ORDER_CONFIGURATION: {
			gsf.advanceLine();
			while(!gsf.eof) {
				std::string strtag = gsf.nextTag();
				if (strtag == "UNIQUE_ORDER_ID") {
					obj->orderConfig.nextOrderId = gsf.nextInt();
				}
				else if (strtag == "ORDER") {
					auto orderName = gsf.nextString(true);
					int orderType = gameSet->orders.names.getIndex(orderName);
					gsf.advanceLine();
					// an order the game set doesn't have: skipped to its END_ORDER (an index of -1
					// read memory before the list)
					if (orderType == -1) {
						printf("WARNING: object %u: order \"%s\" isn't in the game set, left out\n", obj->id, orderName.c_str());
						while (!gsf.eof && gsf.nextTag() != "END_ORDER")
							gsf.advanceLine();
						gsf.advanceLine();
						continue;
					}
					const OrderBlueprint &orderBp = gameSet->orders[orderType];
					obj->orderConfig.orders.emplace_back(0, &orderBp, obj);
					Order &order = obj->orderConfig.orders.back();
					while(!gsf.eof) {
						std::string ordtag = gsf.nextTag();
						if (ordtag == "PROCESS_STATE") {
							order.state = gsf.nextInt();
						}
						else if (ordtag == "ORDER_ID") {
							order.id = gsf.nextInt();
						}
						else if (ordtag == "UNIQUE_TASK_ID") {
							order.nextTaskId = gsf.nextInt();
						}
						else if (ordtag == "CURRENT_TASK") {
							order.currentTask = gsf.nextInt();
						}
						else if (ordtag == "TASK") {
							const std::string taskName = gsf.nextString(true);
							int taskType = gameSet->tasks.names.getIndex(taskName);
							gsf.advanceLine();
							// a task the game set doesn't have (2 Player Lakes.lvl's "Play Ambient Sound"
							// orders name a task "Play Ambient Sound" that isn't there): the order's own
							// task in that place, else the task is left out. Its index of -1 had read
							// memory before the list: "bad allocation" or not, by the memory's layout
							// (test 97, 2026-11-19).
							const TaskBlueprint* knownBp = taskType != -1 ? &gameSet->tasks[taskType]
								: order.tasks.size() < orderBp.tasks.size() ? orderBp.tasks[order.tasks.size()] : nullptr;
							if (taskType == -1)
								printf("WARNING: object %u: task \"%s\" isn't in the game set: %s\n", obj->id, taskName.c_str(),
									knownBp ? ("the order's own, \"" + gameSet->tasks.names.getString(knownBp->bpid) + "\"").c_str() : "left out");
							if (!knownBp) {
								while (!gsf.eof && gsf.nextTag() != "END_TASK")
									gsf.advanceLine();
								gsf.advanceLine();
								continue;
							}
							const TaskBlueprint &taskBp = *knownBp;
							auto taskptr = Task::create(0, &taskBp, &order);
							Task &task = *taskptr;
							while (!gsf.eof) {
								std::string tsktag = gsf.nextTag();
								if (tsktag == "TARGET") {
									postTaskTargets.emplace_back(&task, gsf.nextInt());
								}
								else if (tsktag == "PROXIMITY") {
									task.proximity = gsf.nextFloat();
								}
								else if (tsktag == "PROXIMITY_SATISFIED") {
									task.proximitySatisfied = gsf.nextInt();
									task.loadedArrived = task.proximitySatisfied;
								}
								else if (tsktag == "TRIGGERS_STARTED") {
									task.triggersStarted = gsf.nextInt();
								}
								else if (tsktag == "TRIGGER") {
									// (a trigger the task doesn't have, as a substituted task's: left out)
									const int t = gsf.nextInt();
									if (t >= 0 && t < (int)task.triggers.size())
										task.triggers[t]->parse(gsf, *gameSet);
								}
								else if (tsktag == "FIRST_EXECUTION") {
									task.firstExecution = gsf.nextInt();
								}
								else if (tsktag == "PROCESS_STATE") {
									task.state = gsf.nextInt();
								}
								else if (tsktag == "TASK_ID") {
									task.id = gsf.nextInt();
								}
								else if (tsktag == "START_SEQUENCE_EXECUTED") {
									task.startSequenceExecuted = gsf.nextInt();
								}
								else if (tsktag == "DESTINATION") {
									float x = gsf.nextFloat();
									float z = gsf.nextFloat();
									task.destination = Vector3(x, 0.0f, z);
								}
								else if (tsktag == "LAST_DESTINATION_VALID") {
									task.lastDestinationValid = gsf.nextInt();
								}
								else if (tsktag == "SPAWN_BLUEPRINT") {
									if (SpawnTask* spawnTask = dynamic_cast<SpawnTask*>(taskptr.get())) {
										spawnTask->toSpawn = gameSet->readObjBlueprintPtr(gsf);
									}
								}
								else if (tsktag == "END_TASK") {
									break;
								}
								gsf.advanceLine();
							}
							order.tasks.push_back(std::move(taskptr));
						}
						else if (ordtag == "END_ORDER") {
							break;
						}
						gsf.advanceLine();
					}
					// (a damaged save's: an order with no task left out, a task index it hasn't the first)
					if (order.tasks.empty())
						obj->orderConfig.orders.pop_back();
					else if (order.currentTask < -1 || order.currentTask >= (int)order.tasks.size()
						|| (order.currentTask == -1 && (order.state == OTS_PROCESSING || order.state == OTS_SUSPENDED)))
						order.currentTask = 0;
				}
				else if (strtag == "END_ORDER_CONFIGURATION")
					break;
				gsf.advanceLine();
			}
			break;
		}
		case Tags::GAMEOBJ_ALIAS: {
			int aliasIndex = gameSet->aliases.readIndex(gsf);
			int count = gsf.nextInt();
			// (an alias the game set hasn't, or an object that isn't there, a damaged save's: left out)
			for (int i = 0; i < count; i++)
				if (ServerGameObject* aliased = findObject(gsf.nextInt()); aliased && aliasIndex >= 0)
					assignAlias(aliasIndex, aliased);
			break;
		}
		case Tags::GAMEOBJ_INDIVIDUAL_REACTION: {
			if (const Reaction* r = gameSet->reactions.readPtr(gsf))
				obj->individualReactions.insert(r);
			break;
		}
		case Tags::GAMEOBJ_ASSOCIATE: {
			int category = gameSet->associations.readIndex(gsf);
			int count = gsf.nextInt();
			for (int i = 0; i < count; i++)
				postAssociations.emplace_back(obj, category, gsf.nextInt());
				//obj->associateObject(category, findObject(gsf.nextInt()));
			break;
		}
		case Tags::GAMEOBJ_DIPLOMATIC_OFFER: {
			const uint32_t from = (uint32_t)gsf.nextInt();
			const uint32_t to = (uint32_t)gsf.nextInt();
			const int status = gameSet->diplomaticStatuses.readIndex(gsf);
			if (status >= 0)
				diplomaticOffers[{ from, to }] = status;
			break;
		}
		case Tags::GAMEOBJ_DIPLOMATIC_STATUS_BETWEEN: {
			int id1 = gsf.nextInt();
			int id2 = gsf.nextInt();
			int status = gameSet->diplomaticStatuses.readIndex(gsf);
			setDiplomaticStatus(findObject(id1), findObject(id2), status, nullptr, false);
			break;
		}
		case Tags::GAMEOBJ_NEXT_UNIQUE_ID: {
			this->nextUniqueId = gsf.nextInt();
			break;
		}
		case Tags::GAMEOBJ_TILES: {
			int len = gsf.nextInt();
			for (int i = 0; i < len; i++) {
				int x = gsf.nextInt();
				int z = gsf.nextInt();
				obj->addZoneTile(x, z);
			}
			break;
		}
		case Tags::GAMEOBJ_NAME: {
			if (gameSet->version >= gameSet->GSVERSION_WKBATTLES && blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER) {
				// UTF-16 code units, made UTF-8 here (not by wchar_t, 4 bytes on Linux and macOS; a
				// lone surrogate as U+FFFD, where std::wstring_convert threw and the load stopped)
				int numChars = gsf.nextInt() & 255;
				std::vector<uint16_t> units(numChars);
				for (int i = 0; i < numChars; i++)
					units[i] = (uint16_t)gsf.nextInt();
				std::string name;
				auto put = [&name](uint32_t c) {
					if (c < 0x80) name += (char)c;
					else if (c < 0x800) { name += (char)(0xC0 | c >> 6); name += (char)(0x80 | (c & 63)); }
					else if (c < 0x10000) { name += (char)(0xE0 | c >> 12); name += (char)(0x80 | (c >> 6 & 63)); name += (char)(0x80 | (c & 63)); }
					else { name += (char)(0xF0 | c >> 18); name += (char)(0x80 | (c >> 12 & 63)); name += (char)(0x80 | (c >> 6 & 63)); name += (char)(0x80 | (c & 63)); }
				};
				for (int i = 0; i < numChars; i++) {
					const uint32_t u = units[i];
					if (u >= 0xD800 && u < 0xDC00 && i + 1 < numChars && units[i + 1] >= 0xDC00 && units[i + 1] < 0xE000) {
						put(0x10000 + ((u - 0xD800) << 10) + (units[i + 1] - 0xDC00));
						i++;
					}
					else
						put(u >= 0xD800 && u < 0xE000 ? 0xFFFD : u);
				}
				obj->setName(name);
			}
			else {
				obj->setName(gsf.nextString(true));
			}
			break;
		}
		case Tags::GAMEOBJ_AI_CONTROLLER: {
			obj->aiController.parse(gsf, *gameSet);
			break;
		}
		case Tags::GAMEOBJ_DISABLE_COUNT: {
			const int disableCount = gsf.nextInt();
			if (disableCount > 0) {
				obj->disable();
				obj->disableCount = disableCount;
			}
			break;
		}
		case Tags::GAMEOBJ_TERMINATED: {
			obj->updateFlags(obj->flags | ServerGameObject::fTerminated);
			break;
		}
		case Tags::GAMEOBJ_PLAYER_TERMINATED: {
			obj->updateFlags(obj->flags | ServerGameObject::fPlayerTerminated);
			break;
		}
		case Tags::GAMEOBJ_RECTANGLE: {
			ServerGameObject::CityRectangle rect;
			rect.xStart = gsf.nextInt();
			rect.yStart = gsf.nextInt();
			rect.xEnd = gsf.nextInt();
			rect.yEnd = gsf.nextInt();
			obj->addCityRectangle(rect);
			break;
		}
		case Tags::GAMEOBJ_START_CAMERA_POS: {
			float x = gsf.nextFloat();
			float y = gsf.nextFloat();
			float z = gsf.nextFloat();
			obj->playerStartCameraPosition = Vector3{ x,y,z };
			break;
		}
		case Tags::GAMEOBJ_START_CAMERA_ORIENTATION: {
			float x = gsf.nextFloat();
			float y = gsf.nextFloat();
			obj->playerStartCameraOrientation = Vector3{ x,y, 0.0f };
			break;
		}
		case Tags::GAMEOBJ_PLAYER:
		case Tags::GAMEOBJ_CHARACTER:
		case Tags::GAMEOBJ_BUILDING:
		case Tags::GAMEOBJ_MARKER:
		case Tags::GAMEOBJ_CONTAINER:
		case Tags::GAMEOBJ_PROP:
		case Tags::GAMEOBJ_CITY:
		case Tags::GAMEOBJ_TOWN:
		case Tags::GAMEOBJ_FORMATION:
		case Tags::GAMEOBJ_ARMY:
		case Tags::GAMEOBJ_MISSILE:
		case Tags::GAMEOBJ_TERRAIN_ZONE:
		//case Tags::GAMEOBJ_USER:
		{
			ServerGameObject *child = loadObject(gsf, strtag);
			if (child) child->setParent(obj);
			break;
		}
		}
		if (strtag == endtag) {
			placePending();
			return obj;
		}
		gsf.advanceLine();
	}

	placePending();
	return obj;
}

void Server::loadSavePredec(GSFileParser & gsf)
{
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string strtag = gsf.nextTag();
		int cls = Tags::GAMEOBJCLASS_tagDict.getTagID(strtag.c_str());
		if (cls != -1) {
			std::string bpname = gsf.nextString(true);
			const GameObjBlueprint *bp = gameSet->findBlueprint(cls, bpname);
			int numObjs = gsf.nextInt();
			int i = 0;
			// (to the file's end at most: a damaged save's id read as 0 went on there for ever)
			while (i < numObjs && !gsf.eof) {
				int soi = gsf.nextInt();
				if (!soi) {
					gsf.advanceLine(); continue;
				}
				predec[soi] = bp;
				i++;
			}
		}
		else if (strtag == "END_PREDEC")
			break;
		gsf.advanceLine();
	}
}

extern int g_simulating;

void ServerGameObject::setItem(int index, float value)
{
	assert(index != -1);
	if (getItem(index) == value) return;
	// a member of a formation hit for more than 4: the formation shares it out (WKB.exe 0x554c00);
	// only for the simulation's writes, not a save being loaded
	if (index == Tags::PDITEM_HIT_POINTS && g_simulating > 0 && parent
		&& parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION
		&& FormationController::shareDamage(this, getItem(index) - value))
		return;
	// "Invulnerable": no hit points or structural integrity lost while it isn't 0 (WKB.exe 0x554c00;
	// Valhalla's palaces)
	if (g_simulating > 0 && value < getItem(index) && Server::instance->gameSet) {
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static int invulnerable = -1, integrity = -1;
		if (of != Server::instance->gameSet->serial) {
			of = Server::instance->gameSet->serial;
			invulnerable = Server::instance->gameSet->items.names.getIndex("Invulnerable");
			integrity = Server::instance->gameSet->items.names.getIndex("Structural Integrity");
		}
		if (invulnerable >= 0 && (index == Tags::PDITEM_HIT_POINTS || index == integrity) && getItem(invulnerable) != 0.0f)
			return;
	}
	// debugging: "WKB_TRACE_ITEM=<object id>:<item name>" prints every change of that item (id 0: on any object)
	static const char* traceItem = getenv("WKB_TRACE_ITEM");
	if (traceItem) {
		static const unsigned traceId = (unsigned)strtoul(traceItem, nullptr, 10);
		static const char* traceName = strchr(traceItem, ':');
		if ((traceId == 0 || id == traceId) && traceName && Server::instance->gameSet && StrCICompare(Server::instance->gameSet->items.names.getString(index), traceName + 1) == 0)
			printf("ITEM t=%.2f %u \"%s\": %.3f -> %.3f\n", Server::instance->timeManager.currentTime, id, traceName + 1, getItem(index), value);
	}
	items[index] = value;

	NetPacketWriter msg(NETCLIMSG_OBJECT_ITEM_SET);
	msg.writeUint32(this->id);
	msg.writeUint32(index);
	msg.writeFloat(value);
	Server::instance->sendToAll(msg);

}

void ServerGameObject::setParent(ServerGameObject * newParent)
{
	assert(!this->deleted);
	// debugging: WKB_TRACE_PARENT prints every change of controller of a formation's member
	static const bool traceParent = getenv("WKB_TRACE_PARENT") != nullptr;
	if (traceParent && ((parent && parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
		|| (newParent && newParent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)))
		printf("PARENT t=%.2f %u %s: %s %u -> %s %u\n", Server::instance->timeManager.currentTime, id, blueprint->name.c_str(),
			parent ? parent->blueprint->name.c_str() : "-", parent ? parent->id : 0, newParent ? newParent->blueprint->name.c_str() : "-", newParent ? newParent->id : 0);
	// a parent deleted in this tick (an army whose script terminated it, say) is freed at the end
	// of it: a unit put under it was left with a dangling parent, and crashed the next transfer
	// (a 22-minute AI test with formation waves). Its first live ancestor takes the unit instead.
	while (newParent && newParent->deleted)
		newParent = newParent->parent ? newParent->parent->dyncast<ServerGameObject>() : nullptr;
	if (!newParent)
		return;
	// a unit training at a dummy that joins a formation (Join Formation, a script's transfer) stops
	// training: it went on, out of its place, and pulled the formation about (the play test of
	// 2026-11-20). (A command runs outside the simulation's step: not only then.)
	if (blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && newParent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION
		&& Server::instance && Server::instance->gameSet)
		if (Order* o = orderConfig.getCurrentOrder()) {
			const std::string& name = Server::instance->gameSet->orders.getString(o->blueprint);
			if (name == "Train" || name == "Train near Selected Dummy")
				orderConfig.cancelAllOrders();
		}

	if (this->parent == newParent)
		return;

	if (this->parent) {
		auto &vec = this->parent->children[this->blueprint];
		vec.erase(std::remove(vec.begin(), vec.end(), this), vec.end()); // is order important?
	}
	auto* oldParent = this->parent;
	this->parent = newParent;
	if(newParent)
		newParent->children[this->blueprint].push_back(this);

	NetPacketWriter msg(NETCLIMSG_OBJECT_PARENT_SET);
	msg.writeUint32(this->id);
	msg.writeUint32(newParent->id);
	Server::instance->sendToAll(msg);
	// wkbai's unit history: joining or leaving a formation, another player
	Server::instance->unitHistory.parentChanged(*Server::instance, this, oldParent ? oldParent->dyncast<ServerGameObject>() : nullptr, newParent);
	
	if (oldParent) {
		oldParent->dyncast<ServerGameObject>()->notifySubordinateRemoved();
	}
}

void ServerGameObject::setPosition(const Vector3 & position)
{
	updatePosition(position);
	if (Server::instance->terrain)
		if (blueprint->bpClass != Tags::GAMEOBJCLASS_MISSILE)
			// (at the place kept: a NaN given is refused, updatePosition)
			this->position.y = Server::instance->terrain->getHeightEx(this->position.x, this->position.z, blueprint->canWalkOnWater());

	NetPacketWriter msg(NETCLIMSG_OBJECT_POSITION_SET);
	msg.writeUint32(this->id);
	msg.writeVector3(this->position);
	Server::instance->sendToAll(msg);
}

void ServerGameObject::setOrientation(const Vector3 & orientation)
{
	updateOccupiedTiles(position, this->orientation, position, orientation);
	this->orientation = orientation;

	NetPacketWriter msg(NETCLIMSG_OBJECT_ORIENTATION_SET);
	msg.writeUint32(this->id);
	msg.writeVector3(orientation);
	Server::instance->sendToAll(msg);
}

void ServerGameObject::removeBuiltUponUnderFootprint(bool propsOnly)
{
	if (blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || !blueprint->footprint || !Server::instance->terrain)
		return;
	const auto rotOrigin = blueprint->footprint->rotateOrigin(orientation.y);
	const int ox = (int)((position.x - rotOrigin.first) / 5.0f), oz = (int)((position.z - rotOrigin.second) / 5.0f);
	std::vector<ServerGameObject*> doomed;
	for (const auto& to : blueprint->footprint->tiles) {
		const auto [rx, rz] = to.rotate(orientation.y);
		const float x0 = (ox + rx) * 5.0f, z0 = (oz + rz) * 5.0f;
		NNSearch search;
		search.start(Server::instance, Vector3(x0 + 2.5f, 0, z0 + 2.5f), 4.0f);
		while (ServerGameObject* o = (ServerGameObject*)search.next())
			if (o != this && o->blueprint->canBeBuiltUpon && (!propsOnly || o->blueprint->bpClass == Tags::GAMEOBJCLASS_PROP)
				&& o->position.x >= x0 && o->position.x < x0 + 5.0f && o->position.z >= z0 && o->position.z < z0 + 5.0f)
				doomed.push_back(o);
	}
	for (ServerGameObject* o : doomed)
		Server::instance->deleteObject(o);
}

void ServerGameObject::setSubtypeAndAppearance(int new_subtype, int new_appearance)
{
	// (a subtype the type hasn't, a damaged save's name: its first)
	if (new_subtype < 0 || (size_t)new_subtype >= std::max<size_t>(1, blueprint->subtypeNames.size()))
		new_subtype = 0;
	auto bpSubtype = blueprint->subtypes.find(new_subtype);
	if (bpSubtype == blueprint->subtypes.end()) {
		// To keep pre-refactor behavior, but might not really make sense
		new_appearance = 0;
	}
	else if (bpSubtype->second.appearances.count(new_appearance) == 0) {
		if (new_appearance != 0)
			new_appearance = this->appearance;
		// If default or original appearance does not exist, use random one (needed for Death animations)
		auto& stappearances = bpSubtype->second.appearances;
		if (stappearances.count(new_appearance) == 0) {
			if (!stappearances.empty())
				new_appearance = std::next(stappearances.begin(), SimRand() % stappearances.size())->first;
			else
				new_appearance = 0;
		}
	}

	if (new_subtype == this->subtype && new_appearance == this->appearance)
		return;

	this->subtype = new_subtype;
	this->appearance = new_appearance;

	NetPacketWriter msg(NETCLIMSG_OBJECT_SUBTYPE_APPEARANCE_SET);
	msg.writeUint32(this->id);
	msg.writeUint32(new_subtype);
	msg.writeUint32(new_appearance);
	Server::instance->sendToAll(msg);
}

void ServerGameObject::setColor(int color)
{
	this->color = color;
	NetPacketWriter msg(NETCLIMSG_OBJECT_COLOR_SET);
	msg.writeUint32(this->id);
	msg.writeUint8(color);
	Server::instance->sendToAll(msg);
}

void ServerGameObject::setAnimation(int animationIndex, bool isClamped, int synchronizedTask, float startTime, float speed)
{
	this->animSpeed = speed > 0.0f ? speed : 1.0f;
	this->animationIndex = animationIndex;
	this->animationVariant = animationVariant;
	this->animStartTime = startTime >= 0.0f ? startTime : Server::instance->timeManager.currentTime;
	this->animClamped = isClamped;
	this->animSynchronizedTask = synchronizedTask;
	NetPacketWriter msg(NETCLIMSG_OBJECT_ANIM_SET);
	msg.writeUint32(this->id);
	msg.writeUint32(this->animationIndex);
	msg.writeUint32(this->animationVariant);
	msg.writeFloat(this->animStartTime);
	msg.writeUint8(this->animClamped);
	msg.writeUint32(this->animSynchronizedTask);
	msg.writeFloat(this->animSpeed);
	Server::instance->sendToAll(msg);
}

void ServerGameObject::startMovement(const Vector3 & destination)
{
	const bool wasMoving = movement.isMoving();
	float speed = computeSpeed();
	// nowhere to walk (already there, or no speed): no walk starts (Movement), so no walking
	// animation either; a walk going on stops
	if ((destination - position).len2xz() <= 0.01f || !(speed > 0.0f)) {
		if (wasMoving)
			stopMovement();
		return;
	}
	// boats: faster before the wind, slower into it, for this leg (Wind.h; 1 without the wind's effects)
	if (blueprint->canWalkOnWater())
		speed *= Server::instance->environment.windBoatFactor(destination - position);
	movement.startMovement(position, destination, Server::instance->timeManager.currentTime, speed);
	currentSpeed = speed;
	NetPacketWriter npw{ NETCLIMSG_OBJECT_MOVEMENT_STARTED };
	npw.writeUint32(this->id);
	npw.writeVector3(position);
	npw.writeVector3(destination);
	npw.writeFloat(Server::instance->timeManager.currentTime);
	npw.writeFloat(speed);
	Server::instance->sendToAll(npw);

	// Find and play movement animation
	int anim = -1;
	// the walk played at the speed over the band's NATURAL_MOVEMENT_SPEED (WKB.exe 0x515cd0,
	// 0x620620: a Knight charging at 8.5 m/s plays Move_Charge at 1.42x); 1 without bands
	float rate = 1.0f;
	if (!blueprint->movementBands.empty()) {
		// take movement band with nearest natural speed
		auto mbcmp = [speed](const GameObjBlueprint::MovementBand& mb1, const GameObjBlueprint::MovementBand& mb2) {
			return std::abs(mb1.naturalMovementSpeed - speed) < std::abs(mb2.naturalMovementSpeed - speed);
		};
		auto it = std::min_element(blueprint->movementBands.begin(), blueprint->movementBands.end(), mbcmp);
		auto& mb = *it;
		anim = mb.defaultAnim;
		if (mb.naturalMovementSpeed > 0.01f)
			rate = std::clamp(speed / mb.naturalMovementSpeed, 0.1f, 10.0f);
		auto& gs = Server::instance->gameSet;
		SrvScriptContext ctx{ Server::instance, this };
		for (auto& p : mb.onEquAnims) {
			if (gs->equations[p.first]->booleval(&ctx)) {
				anim = p.second;
			}
		}
	}
	auto* currentAppearance = blueprint->getAppearance(subtype, appearance);
	if (anim == -1 || !currentAppearance || currentAppearance->animations.count(anim) == 0)
		anim = Server::instance->gameSet->animations.names["Move"];
	// already walking with it (the next path segment, a formation member following its place),
	// or stopped just now after walking with it: the walk goes on, not from its first frame again
	const float now = Server::instance->timeManager.currentTime;
	if (wasMoving && anim == animationIndex) {
		// the same walk at another rate: on from the same phase
		if (std::abs(rate - animSpeed) > 1e-3f)
			setAnimation(anim, false, -1, now - (now - animStartTime) * animSpeed / rate, rate);
		return;
	}
	if (anim == lastWalkAnim && lastWalkStop >= 0.0f && now - lastWalkStop < 0.5f)
		setAnimation(anim, false, -1, now - (now - lastWalkAnimStart) * lastWalkAnimSpeed / rate, rate);
	else
		setAnimation(anim, false, -1, -1.0f, rate);
}

void ServerGameObject::stopMovement()
{
	if (movement.isMoving()) {
		lastWalkAnim = animationIndex;
		lastWalkAnimStart = animStartTime;
		lastWalkAnimSpeed = animSpeed;
		lastWalkStop = Server::instance->timeManager.currentTime;
	}
	movement.stopMovement();
	currentSpeed = 0.0f;
	NetPacketWriter npw{ NETCLIMSG_OBJECT_MOVEMENT_STOPPED };
	npw.writeUint32(this->id);
	Server::instance->sendToAll(npw);
	setAnimation(0); // default animation
}

void ServerGameObject::sendEvent(int evt, ServerGameObject * sender)
{
	// Problem: reaction can be executed twice if it is in both intrinsics and individuals, but is it worth checking that?
	// wkbai's unit history: an attack package notes who sent it, before the reactions (the
	// "Being Killed" one terminates this object)
	if (sender)
		Server::instance->unitHistory.onEvent(*Server::instance, this, evt, sender);
	SrvScriptContext ctx(Server::instance, this);
	auto _ = ctx.change(ctx.packageSender, sender);
	// (getenv once: it takes a lock and walks the environment, and events go out by thousands)
	static const char* const traceId = getenv("WKB_TRACE_EVENTS_ID");
	if (traceId && (uint32_t)atoi(traceId) == this->id)
		printf("EVENT t=%.2f to %u: %s from %s %u\n", Server::instance->timeManager.currentTime, this->id, Server::instance->gameSet->events.names.getString(evt).c_str(),
			sender ? sender->blueprint->name.c_str() : "-", sender ? sender->id : 0);
	// (a copy: a reaction may change the set. Most objects have none to copy, and copying the
	// empty hash set allocated for every event.) The reactions run in the game set's order
	// (they are one array, so by address): a hash set's order is each standard library's own,
	// and lockstep peers must run them alike.
	if (!individualReactions.empty()) {
		std::vector<const Reaction*> ircopy(individualReactions.begin(), individualReactions.end());
		std::sort(ircopy.begin(), ircopy.end());
		for (const Reaction* r : ircopy)
			if (r->canBeTriggeredBy(evt, this, sender))
				r->actions.run(&ctx);
	}
	for (const Reaction *r : blueprint->intrinsicReactions)
		if (r->canBeTriggeredBy(evt, this, sender))
			r->actions.run(&ctx);
}

// A new formation of the player's selected units (NETSRVMSG_CREATE_NEW_FORMATION): its characters,
// and the members of a formation among them (a selection of loose units and a formation: the
// formation was left out and went on as one block beside the new one, keeping its spacing, the
// play test of 2026-11-19; it is disbanded into the new one). A formation needs more than 7
// characters (WKB.exe 0x54f0d0); fewer stay as they are. Returns the formation, or none.
ServerGameObject* CreateFormationFrom(Server& server, ServerGameObject* player, const std::vector<ServerGameObject*>& units)
{
	std::vector<ServerGameObject*> subs, oldFormations;
	auto add = [&](ServerGameObject* sub) {
		if (sub && !sub->deleted && !(sub->flags & CommonGameObject::fTerminated) && sub->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER
			&& std::find(subs.begin(), subs.end(), sub) == subs.end())
			subs.push_back(sub);
	};
	for (ServerGameObject* unit : units) {
		if (!unit || unit->deleted)
			continue;
		if (unit->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
			if (std::find(oldFormations.begin(), oldFormations.end(), unit) == oldFormations.end())
				oldFormations.push_back(unit);
			for (const auto& [type, children] : unit->children)
				for (CommonGameObject* c : children)
					add((ServerGameObject*)c);
		}
		else
			add(unit);
	}
	if (subs.size() < 8 || !player)
		return nullptr;
	for (ServerGameObject* old : oldFormations)
		FormationController::disband(old);
	const GameObjBlueprint* blueprint = &server.gameSet->objBlueprints[Tags::GAMEOBJCLASS_FORMATION][0];
	ServerGameObject* formation = server.spawnObject(blueprint, player, {}, {});
	if (!formation)
		return nullptr;
	Vector3 positionSum;
	for (ServerGameObject* sub : subs) {
		positionSum += sub->position;
		// what the unit did on its own ends (training at a dummy went on in the formation, the
		// formation never placing it): the formation leads it now
		sub->orderConfig.cancelAllOrders();
		sub->setParent(formation);
	}
	formation->setPosition(positionSum / (float)subs.size());
	FormationController::faceMembersWay(formation);
	formation->sendEvent(Tags::PDEVENT_ON_SPAWN);
	return formation;
}

// (NETCLIMSG_OBJECT_ASSOCIATION) an association change, to the clients: not a missile's (an
// arrow's firer and target, many a second in a battle; no button asks for them)
static bool AssociationPacket(NetPacketWriter& msg, uint8_t change, const ServerGameObject* obj, int category, const ServerGameObject* other)
{
	if (!Server::instance || obj->blueprint->bpClass == Tags::GAMEOBJCLASS_MISSILE
		|| (other && other->blueprint->bpClass == Tags::GAMEOBJCLASS_MISSILE))
		return false;
	msg.writeUint8(change);
	msg.writeUint32(obj->id);
	msg.writeUint32((uint32_t)category);
	msg.writeUint32(other ? other->id : 0);
	return true;
}

void ServerGameObject::associateObject(int category, ServerGameObject * associated)
{
	assert(this && associated);
	if (this->associates[category].insert(associated).second)
		{ NetPacketWriter msg(NETCLIMSG_OBJECT_ASSOCIATION); if (AssociationPacket(msg, 1, this, category, associated)) Server::instance->sendToAll(msg); }
	if (associated->associators[category].insert(this).second && Server::instance)
		associated->associatorSeq[{ category, id }] = ++Server::instance->associationSeq;
	// the AI tests: a missile's firer is registered after its target (Mechanics\fort attack.cpp,
	// Fire Arrow.cpp): a building's shot counts for its player against the target's
	if (Server::instance && associated->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && blueprint->bpClass == Tags::GAMEOBJCLASS_MISSILE) {
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static int firer = -1, arrowTarget = -1;
		if (of != Server::instance->gameSet->serial) {
			of = Server::instance->gameSet->serial;
			firer = Server::instance->gameSet->associations.names.getIndex("My Firer");
			arrowTarget = Server::instance->gameSet->associations.names.getIndex("Arrow Target");
		}
		if (category == firer && arrowTarget >= 0 && associates.count(arrowTarget))
			for (const SrvGORef& t : associates.at(arrowTarget))
				if (ServerGameObject* target = t.get(); target && target->getPlayer() && associated->getPlayer())
					Server::instance->buildingShots[{ associated->getPlayer()->id, target->getPlayer()->id }]++;
	}
}

void ServerGameObject::dissociateObject(int category, ServerGameObject * associated)
{
	assert(this && associated);
	if (this->associates[category].erase(associated))
		{ NetPacketWriter msg(NETCLIMSG_OBJECT_ASSOCIATION); if (AssociationPacket(msg, 2, this, category, associated)) Server::instance->sendToAll(msg); }
	associated->associators[category].erase(this);
	associated->associatorSeq.erase({ category, id });
}

void ServerGameObject::clearAssociates(int category)
{
	assert(this);
	auto& set = associates[category];
	if (set.empty())
		return;
	for (auto &obj : set) {
		obj->associators[category].erase(this);
		obj->associatorSeq.erase({ category, id });
	}
	set.clear();
	{ NetPacketWriter msg(NETCLIMSG_OBJECT_ASSOCIATION); if (AssociationPacket(msg, 3, this, category, nullptr)) Server::instance->sendToAll(msg); }
}

void ServerGameObject::convertTo(const GameObjBlueprint * postbp)
{
	// remove from parent's children
	auto &vec = parent->children.at(blueprint);
	vec.erase(std::find(vec.begin(), vec.end(), this));
	// add it back at the correct blueprint key
	parent->children[postbp].push_back(this);
	// backup of previous blueprint
	const GameObjBlueprint* prevbp = blueprint;
	const std::string prevSubtype = prevbp->subtypeNames.getString(this->subtype);
	// now converted!
	blueprint = postbp;
	// a foundation become its building, and the like, may start or stop being seen
	if (prevbp->generateSightRangeEvents != postbp->generateSightRangeEvents)
		Server::instance->updateSightBlock(this, !postbp->generateSightRangeEvents);
	// inform the clients
	NetPacketWriter npw{ NETCLIMSG_OBJECT_CONVERTED };
	npw.writeUint32(this->id);
	npw.writeUint32(postbp->getFullId());
	Server::instance->sendToAll(npw);
	// change subtype to matching one
	int postsubtype = postbp->subtypeNames.getIndex(prevbp->subtypeNames.getString(this->subtype));
	// the appearance is kept where the new type has it (WKB.exe's conversion swaps only the
	// blueprint, 0x542b60 / 0x547190)
	{
		const int st = (postsubtype != -1) ? postsubtype : 0;
		auto sit = postbp->subtypes.find(st);
		const int app = (sit != postbp->subtypes.end() && sit->second.appearances.count(this->appearance)) ? this->appearance : 0;
		this->setSubtypeAndAppearance(st, app);
	}
	// update sight range
	this->updateSightRange();
	// update footprint
	Server::instance->updateOccupiedTiles(this, this->position, this->orientation, this->position, this->orientation, prevbp);
	// what can be built upon (tree stumps, props) goes from the footprint's tiles. (Seen first as
	// the stump under a finished foundation; WKB.exe's saves show it gone on loading instead, so
	// this only matters for a building converted onto new ground.)
	removeBuiltUponUnderFootprint(true);
	// reset flags
	this->updateFlags((this->flags & ~(fRenderable | fSelectable | fTargetable)) | postbp->getStartingFlags());
	// wkbai's unit history: conscripted, back to the fields, upgraded
	Server::instance->unitHistory.converted(*Server::instance, this, prevbp, prevSubtype);
	// A command given during an uninterruptible loop waits behind it (OrderConfiguration::
	// assignOrder); when that loop converts the unit, an order the new type offers no command
	// for is dropped: the Rocket Launcher unlimbering ("Unlimber" converts it to the deployed
	// "Rocket Launcher", which offers no Move and has no movement band) with a Move clicked
	// meanwhile finished deploying and then drove off. Limbering keeps its Move ("Rocket
	// Launcher Limbered" offers it). Orders no command uses (the scripts' own) are kept.
	if (const Order* front = orderConfig.getCurrentOrder(); front && front->finishAfterTask) {
		const GameSet* gs = Server::instance->gameSet.get();
		for (Order& order : orderConfig.orders) {
			if (&order == front || order.isDone())
				continue;
			bool fromCommand = false, offered = false;
			for (size_t c = 0; c < gs->commands.size(); c++) {
				const Command* cmd = &gs->commands[c];
				if (cmd->order != order.blueprint)
					continue;
				fromCommand = true;
				if (std::find(postbp->offeredCommands.begin(), postbp->offeredCommands.end(), cmd) != postbp->offeredCommands.end())
					offered = true;
			}
			if (fromCommand && !offered)
				order.cancel();
		}
	}
}

void ServerGameObject::setScale(const Vector3& scale)
{
	this->scale = scale;
	NetPacketWriter npw{ NETCLIMSG_OBJECT_SCALE_SET };
	npw.writeUint32(this->id);
	npw.writeVector3(scale);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::terminate()
{
	// Termination depends on the object class
	if (deleted || (flags & fTerminated)) return;
	// wkbai's unit history: a death with no hit points left is the last attacker's kill
	Server::instance->unitHistory.terminated(*Server::instance, this);
	flags |= fTerminated;
	sendEvent(Tags::PDEVENT_ON_TERMINATION);
	if (blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER)
		destroy();
}

void ServerGameObject::destroy()
{
	if (deleted) return;
	sendEvent(Tags::PDEVENT_ON_DESTRUCTION);
	Server::instance->deleteObject(this);
}

void ServerGameObject::updateFlags(int value)
{
	flags = value;
	NetPacketWriter npw{ NETCLIMSG_OBJECT_FLAGS_SET };
	npw.writeUint32(this->id);
	npw.writeUint8(flags);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::disable()
{
	if (disableCount == 0) {
		orderConfig.cancelAllOrders();
		updateFlags(flags & ~(fRenderable | fSelectable | fTargetable));
	}
	disableCount++;
}

void ServerGameObject::enable()
{
	if (disableCount > 0) {
		disableCount--;
		if (disableCount == 0) {
			updateFlags(flags | (fRenderable | fSelectable | fTargetable));
		}
	}
}

void ServerGameObject::setIndexedItem(int item, int index, float value)
{
	indexedItems[{item, index}] = value;
	// I don't think there is use by the client for indexed items, so no need to send a packet for now
}

void ServerGameObject::startTrajectory(const Vector3& initPos, const Vector3& initVel, float startTime)
{
	trajectory.start(initPos, initVel, startTime);
	NetPacketWriter npw{ NETCLIMSG_OBJECT_TRAJECTORY_STARTED };
	npw.writeValues(this->id, initPos, initVel, startTime);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::playSoundAtObject(int soundTag, ServerGameObject* target)
{
	NetPacketWriter npw{ NETCLIMSG_SOUND_AT_OBJECT };
	uint8_t randval = (uint8_t)rand() & 255;
	npw.writeValues(this->id, soundTag, target->id, randval);
	if (target->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER)
		Server::instance->sendTo(target, npw);
	else
		Server::instance->sendToAll(npw);
}

void ServerGameObject::playSoundAtPosition(int soundTag, const Vector3& target)
{
	NetPacketWriter npw{ NETCLIMSG_SOUND_AT_POSITION };
	uint8_t randval = (uint8_t)rand() & 255;
	npw.writeValues(this->id, soundTag, target, randval);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::playSpecialEffectAt(int sfxTag, const Vector3& position)
{
	NetPacketWriter npw{ NETCLIMSG_SPECIAL_EFFECT_PLAYED_AT_POS };
	npw.writeValues(this->id, sfxTag, position);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::playSpecialEffectBetween(int sfxTag, const Vector3& position1, const Vector3& position2)
{
	NetPacketWriter npw{ NETCLIMSG_SPECIAL_EFFECT_PLAYED_BETWEEN };
	npw.writeValues(this->id, sfxTag, position1, position2);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::playAttachedSpecialEffect(int sfxTag, ServerGameObject* target)
{
	NetPacketWriter npw{ NETCLIMSG_ATTACHED_SPECIAL_EFFECT_PLAYED };
	npw.writeValues(this->id, sfxTag, target->id);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::setName(const std::string& name)
{
	this->name = name;
	NetPacketWriter npw{ NETCLIMSG_OBJECT_NAME_SET };
	npw.writeUint32(this->id);
	npw.writeUint8((uint8_t)name.size());
	npw.writeString(name);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::reportCurrentOrder(const OrderBlueprint* orderBp)
{
	int orderIndex = orderBp ? Server::instance->gameSet->orders.getIndex(orderBp) : -1;
	if (reportedCurrentOrder == orderIndex)
		return;
	reportedCurrentOrder = orderIndex;
	NetPacketWriter npw{ NETCLIMSG_CURRENT_ORDER_REPORT };
	npw.writeUint32(id);
	npw.writeUint32(reportedCurrentOrder);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::attachLoopingSpecialEffect(int sfxTag, const Vector3& position)
{
	NetPacketWriter npw{ NETCLIMSG_LOOPING_SPECIAL_EFFECT_ATTACHED };
	npw.writeValues(this->id, sfxTag, position);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::detachLoopingSpecialEffect(int sfxTag)
{
	NetPacketWriter npw{ NETCLIMSG_LOOPING_SPECIAL_EFFECT_DETACHED };
	npw.writeValues(this->id, sfxTag);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::updateBuildingOrderCount(const OrderBlueprint* orderBp)
{
	if (this->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
		return;

	int count = 0;
	for (const Order& order : orderConfig.orders) {
		if (order.blueprint == orderBp && !order.isDone())
			count += 1;
	}

	NetPacketWriter npw{ NETCLIMSG_UPDATE_BUILDING_ORDER_COUNT_MAP };
	npw.writeValues(this->id, orderBp->bpid, count);
	Server::instance->sendTo(this->getPlayer(), npw);
}

void ServerGameObject::addCityRectangle(const CityRectangle& rectangle)
{
	cityRectangles.push_back(rectangle);

	NetPacketWriter npw{ NETCLIMSG_CITY_RECTANGLE_ADDED };
	npw.writeValues(this->id, rectangle.xStart, rectangle.yStart, rectangle.xEnd, rectangle.yEnd);
	Server::instance->sendToAll(npw);
}

void ServerGameObject::setBuildingSpawnedUnitOrderToTarget(int commandIndex, ServerGameObject* target)
{
	if (!target)
		return;
	this->spawnedUnitCommand = commandIndex;
	this->spawnedUnitTarget = target->id;
	this->spawnedUnitTargetPlace = target->position;
	this->spawnedUnitDestination = Vector3(-1.0, 0.0, 0.0);
	this->spawnedUnitFaceTo = Vector3(-1.0, 0.0, 0.0);
	sendSpawnedUnitOrder();
}

void ServerGameObject::sendSpawnedUnitOrder(NetLink* link) const
{
	NetPacketWriter npw{ NETCLIMSG_BUILDING_SPAWNED_UNIT_ORDER_CHANGED };
	npw.writeValues(this->id, this->spawnedUnitCommand, this->spawnedUnitTarget.objid, this->spawnedUnitDestination, this->spawnedUnitFaceTo);
	if (link)
		link->send(npw);
	else
		Server::instance->sendTo(const_cast<ServerGameObject*>(this)->getPlayer(), npw);
}

void ServerGameObject::setBuildingSpawnedUnitOrderToDestination(int commandIndex, Vector3 destination, Vector3 positionToFace)
{
	this->spawnedUnitCommand = commandIndex;
	this->spawnedUnitTarget = nullptr;
	this->spawnedUnitTargetPlace = Vector3(-1.0f, 0.0f, 0.0f);
	this->spawnedUnitDestination = destination;
	this->spawnedUnitFaceTo = positionToFace;
	sendSpawnedUnitOrder();
}

void ServerGameObject::updatePosition(const Vector3 & newposition, bool events)
{
	// a place that isn't finite (a script's value divided by zero, a mod's Lua AI): the object
	// stays. Cast to a tile it was off the map on x86 and on tile 0 on ARM, the peers apart, and
	// every search and path after it read it so
	if (!std::isfinite(newposition.x) || !std::isfinite(newposition.y) || !std::isfinite(newposition.z)) {
		static bool told = false;
		if (!told) {
			told = true;
			printf("object %u (%s): a place that isn't a number refused (%f %f %f)\n", id, blueprint ? blueprint->name.c_str() : "-",
				newposition.x, newposition.y, newposition.z);
		}
		return;
	}
	Server *server = Server::instance;
	Vector3 oldposition = position;
	position = newposition;
	if (server->tiles) {
		int trnNumX, trnNumZ;
		std::tie(trnNumX, trnNumZ) = server->terrain->getNumPlayableTiles();
		int tx = static_cast<int>(position.x / 5.0f), tz = static_cast<int>(position.z / 5.0f);
		int newtileIndex;
		if (tx >= 0 && tx < trnNumX && tz >= 0 && tz < trnNumZ)
			newtileIndex = tz * trnNumX + tx;
		else
			newtileIndex = -1;
		if (newtileIndex != tileIndex) {
			int prevtileIndex = tileIndex;
			tileIndex = newtileIndex;
			if (prevtileIndex != -1) {
				auto &vec = server->tiles[prevtileIndex].objList;
				vec.erase(std::find(vec.begin(), vec.end(), this->id));
				auto& ptrs = server->tiles[prevtileIndex].objects;
				if (auto it = std::find(ptrs.begin(), ptrs.end(), (CommonGameObject*)this); it != ptrs.end())
					ptrs.erase(it);
			}
			if (newtileIndex != -1) {
				server->tiles[newtileIndex].objList.push_back(this->id);
				server->tiles[newtileIndex].objects.push_back(this);
				// On Share Tile (WKB.exe 0x568de0, after joining the tile at 0x568ee5): the mover and
				// each occupant of another player, neither a missile (message 0x7e2) nor terminated,
				// both get it, each with the other as sender, the mover first. Only the occupants
				// got it before, the mover's own side and the mover itself too: riders that rode
				// into Javelineers never heard of them, the game set's "H2H Unit : Attack Enemy On
				// Share Tile" never ran for them, and they stood among them (test 100).
				if (events && blueprint->bpClass != Tags::GAMEOBJCLASS_MISSILE && !(flags & fTerminated)) {
					const auto occupants = server->tiles[newtileIndex].objList;
					for (auto& no : occupants) {
						ServerGameObject* nobj = no.getFrom<Server>();
						if (!nobj || nobj == this || nobj->getPlayer() == getPlayer() || (nobj->flags & fTerminated)
							|| nobj->blueprint->bpClass == Tags::GAMEOBJCLASS_MISSILE)
							continue;
						sendEvent(Tags::PDEVENT_ON_SHARE_TILE, nobj);
						nobj->sendEvent(Tags::PDEVENT_ON_SHARE_TILE, this);
					}
				}
			}
			if (events && prevtileIndex != -1 && newtileIndex != -1 && blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
				if (server->tiles[prevtileIndex].zone != server->tiles[newtileIndex].zone) {
					if (ServerGameObject* leavingZone = server->tiles[prevtileIndex].zone.getFrom<Server>())
						leavingZone->sendEvent(Tags::PDEVENT_ON_OBJECT_EXITS, this);
					if (ServerGameObject* enteringZone = server->tiles[newtileIndex].zone.getFrom<Server>())
						enteringZone->sendEvent(Tags::PDEVENT_ON_OBJECT_ENTERS, this);
				}
			}
			updateOccupiedTiles(oldposition, orientation, newposition, orientation);
		}
	}
	if (blueprint->generateSightRangeEvents)
		server->updateSightBlock(this);
}

void Server::updateSightBlock(ServerGameObject* obj, bool removed)
{
	int block = -1;
	if (!removed && sightBlocksWidth > 0) {
		const int bx = (int)(obj->position.x / (5.0f * SIGHT_BLOCK)), bz = (int)(obj->position.z / (5.0f * SIGHT_BLOCK));
		if (obj->position.x >= 0.0f && obj->position.z >= 0.0f && bx < sightBlocksWidth && bz < sightBlocksHeight)
			block = bz * sightBlocksWidth + bx;
	}
	if (block == obj->sightBlock) {
		if (block >= 0) {
			SightEntry& e = sightBlocks[block][obj->sightSlot];
			e.x = obj->position.x; e.y = obj->position.y; e.z = obj->position.z;
		}
		return;
	}
	if (obj->sightBlock >= 0) {
		auto& list = sightBlocks[obj->sightBlock];
		assert(obj->sightSlot >= 0 && obj->sightSlot < (int)list.size() && list[obj->sightSlot].obj == obj);
		list[obj->sightSlot] = list.back();
		list[obj->sightSlot].obj->sightSlot = obj->sightSlot;
		list.pop_back();
	}
	obj->sightBlock = block;
	obj->sightSlot = -1;
	if (block >= 0) {
		obj->sightSlot = (int)sightBlocks[block].size();
		sightBlocks[block].push_back({ obj->position.x, obj->position.y, obj->position.z, obj->id, obj });
	}
}

uint64_t g_sightCalls = 0, g_sightCandidates = 0, g_sightInRange = 0, g_sightChanged = 0;
double g_sightScanMs = 0, g_sightSortMs = 0, g_sightEventMs = 0;
// (the clock with profileSim only)
static double SightNow()
{
	static const bool profile = g_settings.value("profileSim", false);
	return profile ? (double)SDL_GetPerformanceCounter() * 1000.0 / (double)SDL_GetPerformanceFrequency() : 0.0;
}

// Sorts ids as std::sort does (ascending), by their bytes (radix, 3 passes of 11 bits): the
// sight's lists of hundreds or thousands of ids sorted in a fraction of std::sort's time
static void SortIds(std::vector<uint32_t>& ids)
{
	const size_t n = ids.size();
	if (n < 128) {
		std::sort(ids.begin(), ids.end());
		return;
	}
	static thread_local std::vector<uint32_t> tmp;
	tmp.resize(n);
	uint32_t* src = ids.data();
	uint32_t* dst = tmp.data();
	for (int pass = 0; pass < 3; pass++) {
		const int shift = pass * 11;
		size_t count[2049] = {};
		for (size_t i = 0; i < n; i++)
			count[((src[i] >> shift) & 2047) + 1]++;
		for (int b = 0; b < 2048; b++)
			count[b + 1] += count[b];
		for (size_t i = 0; i < n; i++)
			dst[count[(src[i] >> shift) & 2047]++] = src[i];
		std::swap(src, dst);
	}
	// (3 passes: the result is in tmp)
	std::copy(src, src + n, ids.data());
}

// found (in any order) sorted, from seen (the same viewer's list before, sorted): the ids still
// seen kept in seen's order, the new ones sorted (a few, as a unit moves), the two merged. The
// same list as SortIds(found), in about a third of its time when most stay. A mark per id
// (the objects' array's size) tells which of found were seen.
static void SortIdsFromSeen(std::vector<uint32_t>& found, const std::vector<uint32_t>& seen)
{
	const size_t limit = Server::instance->idArray.size();
	if (seen.size() < 64 || found.size() < 128) {
		SortIds(found);
		return;
	}
	// (per thread: the sight may scan on several, "parallelSight")
	static thread_local std::vector<uint32_t> mark;
	static thread_local uint32_t generation = 0;
	static thread_local std::vector<uint32_t> fresh, merged;
	if (mark.size() < limit)
		mark.resize(limit, 0);
	if (generation > 0xFFFFFFF0u) {
		std::fill(mark.begin(), mark.end(), 0);
		generation = 0;
	}
	const uint32_t wasSeen = ++generation, stillSeen = ++generation;
	for (const uint32_t id : seen)
		if (id < limit)
			mark[id] = wasSeen;
	fresh.clear();
	for (const uint32_t id : found) {
		if (id >= limit) {
			SortIds(found);
			return;
		}
		if (mark[id] == wasSeen)
			mark[id] = stillSeen;
		else
			fresh.push_back(id);
	}
	SortIds(fresh);
	merged.resize(found.size());
	size_t n = 0, f = 0;
	for (const uint32_t id : seen) {
		if (id >= limit || mark[id] != stillSeen)
			continue;
		while (f < fresh.size() && fresh[f] < id)
			merged[n++] = fresh[f++];
		merged[n++] = id;
	}
	while (f < fresh.size())
		merged[n++] = fresh[f++];
	std::copy(merged.begin(), merged.begin() + n, found.begin());
}
std::atomic<uint64_t> g_sightSortsFromSeen{ 0 }, g_sightSortMismatches{ 0 };

float ServerGameObject::sightRange()
{
	if (!blueprint->receiveSightRangeEvents)
		return 0.0f;
	if (blueprint->sightRangeEquation == -1) {
		printf("receiveSightRangeEvents==true but sightRangeEquation not defined\n%s\n", blueprint->getFullName().c_str());
		return 0.0f;
	}
	SrvScriptContext ctx{ Server::instance, this };
	if (blueprint->shouldProcessSightRange && !blueprint->shouldProcessSightRange->booleval(&ctx))
		return 0.0f;
	return Server::instance->gameSet->equations[blueprint->sightRangeEquation]->eval(&ctx);
}

// the objects in range now, by id, and their fingerprint; sorted when not the same as before
void ServerGameObject::sightScan(float dist, SightScan& out) const
{
	std::vector<uint32_t>& found = out.found;
	found.clear();
	// as WKB.exe (0x566D70): the range rounded to whole 5 m tiles, and a sphere around the viewer
	// (3D distance: no height bonus). The tile search alone took a square.
	const float radius = std::floor(dist + 0.5f) * 5.0f;
	const float radius2 = radius * radius;
	// (the blocks of objects that generate the events, Server::sightBlocks)
	const Server* server = Server::instance;
	const float blockSize = 5.0f * Server::SIGHT_BLOCK;
	const int bx0 = std::max(0, (int)std::floor((position.x - radius) / blockSize)), bx1 = std::min(server->sightBlocksWidth - 1, (int)std::floor((position.x + radius) / blockSize));
	const int bz0 = std::max(0, (int)std::floor((position.z - radius) / blockSize)), bz1 = std::min(server->sightBlocksHeight - 1, (int)std::floor((position.z + radius) / blockSize));
	const float mx = position.x, my = position.y, mz = position.z;
	const uint8_t viewerFog = server->nightSight.fogAt(position); // (the local fog it stands in, FogKinds.h)
	// a fingerprint of the objects found, in any order: two sums of the ids, each mixed its own
	// way (splitmix64). The same count and fingerprint as last time is taken for the same
	// objects (a chance of 2^-128 to be wrong), and then the list isn't sorted: an army walking
	// together sees the same hundreds of its own every time, and sorting them was most of the
	// sight's time
	uint64_t hashA = 0, hashB = 0;
	auto mix = [](uint64_t z) { z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull; z = (z ^ (z >> 27)) * 0x94d049bb133111ebull; return z ^ (z >> 31); };
	size_t n = 0;
	for (int bz = bz0; bz <= bz1; bz++) {
		// (blocks wholly outside the circle left out)
		const float cz = std::clamp(mz, bz * blockSize, (bz + 1) * blockSize) - mz;
		for (int bx = bx0; bx <= bx1; bx++) {
			const float cx = std::clamp(mx, bx * blockSize, (bx + 1) * blockSize) - mx;
			if (cx * cx + cz * cz > radius2)
				continue;
			const auto& list = server->sightBlocks[bz * server->sightBlocksWidth + bx];
			out.candidates += list.size();
			// (without branches: in range or not is a coin toss in an army)
			// at night (wkbai's day and night) only lit targets are seen at the full range
			if (server->nightSight.active()) {
				for (const Server::SightEntry& e : list) {
					const float dx = e.x - mx, dy = e.y - my, dz = e.z - mz;
					const float d2 = dx * dx + dy * dy + dz * dz;
					if (d2 > radius2)
						continue;
					const float r = server->nightSight.radiusFor(radius, viewerFog, Vector3(e.x, e.y, e.z));
					if (d2 <= r * r)
						found.resize(std::max(found.size(), n + 1)), found[n++] = e.id;
				}
				continue;
			}
			if (found.size() < n + list.size())
				found.resize(n + list.size() + 256);
			uint32_t* o = found.data();
			for (const Server::SightEntry& e : list) {
				const float dx = e.x - mx, dy = e.y - my, dz = e.z - mz;
				o[n] = e.id;
				n += (dx * dx + dy * dy + dz * dz <= radius2) ? 1 : 0;
			}
		}
	}
	found.resize(n);
	for (const uint32_t id : found) {
		hashA += mix(id + 0x9e3779b97f4a7c15ull);
		hashB += mix((uint64_t)id * 0x632be59bd9b4e019ull + 0x2545f4914f6cdd1dull);
	}
	out.hashA = hashA;
	out.hashB = hashB;
	out.same = found.size() == seenObjects.size() && hashA == seenHashA && hashB == seenHashB;
	if (sightFromSave)
		SortIds(found);
	else if (!out.same) {
		// WKB_SIGHTSORT_CHECK: each list also sorted the first way, the two compared
		static const bool checkSort = getenv("WKB_SIGHTSORT_CHECK") != nullptr;
		std::vector<uint32_t> reference;
		if (checkSort) {
			reference = found;
			SortIds(reference);
		}
		SortIdsFromSeen(found, seenObjects);
		g_sightSortsFromSeen++;
		if (checkSort && reference != found)
			g_sightSortMismatches++;
	}
}

// the events of a scan: the new ones seen, the ones gone no longer seen (both lists sorted)
void ServerGameObject::sightEvents(SightScan& scan)
{
	std::vector<uint32_t>& found = scan.found;
	g_sightInRange += found.size();
	g_sightCandidates += scan.candidates;
	seenHashA = scan.hashA;
	seenHashB = scan.hashB;
	if (scan.same && !sightFromSave)
		return;
	if (sightFromSave) {
		sightFromSave = false;
		seenObjects.assign(found.begin(), found.end());
		return;
	}
	g_sightChanged++;
	struct EventTime { double s = SightNow(); ~EventTime() { g_sightEventMs += SightNow() - s; } } eventTime;
	// (copies: an event's script may look again, and the lists change under it)
	const std::vector<uint32_t> before = std::move(seenObjects);
	seenObjects.assign(found.begin(), found.end());
	const std::vector<uint32_t> now = seenObjects;
	SrvGORef self = this;
	size_t b = 0;
	for (const uint32_t id : now) {
		while (b < before.size() && before[b] < id) {
			if (ServerGameObject* gone = Server::instance->findObject(before[b]))
				this->sendEvent(Tags::PDEVENT_ON_STOP_SEEING_OBJECT, gone);
			b++;
		}
		if (b < before.size() && before[b] == id)
			b++;
		else if (ServerGameObject* seen = Server::instance->findObject(id)) // by id: an event may have removed it
			this->sendEvent(Tags::PDEVENT_ON_SEEING_OBJECT, seen);
		if (!self)
			return;
	}
	for (; b < before.size(); b++)
		if (ServerGameObject* gone = Server::instance->findObject(before[b]))
			this->sendEvent(Tags::PDEVENT_ON_STOP_SEEING_OBJECT, gone);
}

void ServerGameObject::lookForSightRangeEvents()
{
	const float dist = sightRange();
	if (dist <= 0.0f)
		return;
	g_sightCalls++;
	// (one scan's lists kept from call to call)
	static SightScan scan;
	scan.candidates = 0;
	const double t0 = SightNow();
	sightScan(dist, scan);
	g_sightScanMs += SightNow() - t0;
	sightEvents(scan);
}

// Attack at will: the scripts' "Aggression" sets "Become Aggressive" and sends "On Idle" once;
// their idle reaction looks for a target near the unit then, and later only a hit, a missile
// or an enemy on its own tile woke it (the play test: such units waited to be attacked). Once a
// second, with the sight scan, an idle aggressive unit out of formations that sees an enemy
// character gets "On Idle" again, so its idle reaction looks again.
void ServerGameObject::wakeAggressiveIdle()
{
	static uint64_t itemsOf = 0; // (the serial: another game set can be made at the same address)
	static int aggressive = -1, enemy = -1;
	const GameSet* gs = Server::instance->gameSet.get();
	if (itemsOf != gs->serial) {
		itemsOf = gs->serial;
		aggressive = gs->items.names.getIndex("Become Aggressive");
		enemy = gs->diplomaticStatuses.names.getIndex("Enemy");
	}
	if (aggressive < 0 || enemy < 0 || blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER || (flags & fTerminated)
		|| orderConfig.getCurrentOrder() || getItem(aggressive) <= 0.0f)
		return;
	if (const CommonGameObject* p = getParent(); p && p->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
		return;
	ServerGameObject* me = getPlayer();
	for (const uint32_t id : seenObjects)
		if (ServerGameObject* seen = Server::instance->findObject(id); seen && seen->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER
			&& !(seen->flags & fTerminated) && seen->getPlayer() && Server::instance->getDiplomaticStatus(seen->getPlayer(), me) == enemy) {
			sendEvent(Tags::PDEVENT_ON_IDLE);
			return;
		}
	// A melee unit (not one in an army either): the scripts' idle reaction looks only 1.25 "Actual
	// Sight Range" metres round it ("Most Appropriate Target In Idle Range for Heavy Infantry": 5.5 m
	// for a Spearman, whose sight is 4.4 tiles), and it has no sight events, so it let enemies walk
	// past 12 m away (the play test of 2026-11-19). wkbai's: the nearest enemy character within its
	// sight (the item's tiles x 5 m, 10 to 30 m) that it can get at is attacked with its own attack
	// command, as a right-click on it would.
	extern bool IsRangedUnit(const ServerGameObject* unit);
	extern bool OutOfReach(ServerGameObject* unit, const Vector3& point, float reach);
	if (IsRangedUnit(this) || !me || (getParent() && getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_ARMY))
		return;
	// (a melee type has no DEFAULT_ATTACK_COMMAND: the "Attack" command, a right-click's)
	const Command* cmd = gs->commands.getPointer(blueprint->defaultAttackCommand);
	if (!cmd)
		cmd = gs->commands.getPointer(gs->commands.names.getIndex("Attack"));
	if (!cmd)
		return;
	static uint64_t sightOf = 0; // (the serial: another game set can be made at the same address)
	static int sightItem = -1;
	if (sightOf != gs->serial) {
		sightOf = gs->serial;
		sightItem = gs->items.names.getIndex("Actual Sight Range");
	}
	const float radius = std::clamp(sightItem >= 0 ? getItem(sightItem) * 5.0f : 20.0f, 10.0f, 30.0f);
	NNSearch search;
	search.start(Server::instance, position, radius);
	ServerGameObject* best = nullptr;
	float bestD = 0.0f;
	while (CommonGameObject* c = search.next()) {
		ServerGameObject* o = (ServerGameObject*)c;
		if (o == this || o->deleted || (o->flags & fTerminated) || o->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER || !o->getPlayer()
			|| Server::instance->getDiplomaticStatus(o->getPlayer(), me) != enemy)
			continue;
		const float d = (o->position - position).sqlen2xz();
		if (d > radius * radius || (best && (d > bestD || (d == bestD && o->id > best->id))))
			continue;
		if (OutOfReach(this, o->position, 3.0f))
			continue;
		best = o;
		bestD = d;
	}
	if (best)
		cmd->execute(this, best, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE);
}

void ServerGameObject::addZoneTile(int tx, int tz)
{
	Server* server = Server::instance;
	auto areaSize = server->terrain->getNumPlayableTiles();
	int tileIndex = tz * areaSize.first + tx;
	// a tile is in one zone: the one it was in loses it
	if (ServerGameObject* previous = server->tiles[tileIndex].zone.getFrom<Server>(); previous && previous != this)
		previous->zoneTiles.erase({ tx, tz });
	this->zoneTiles.emplace(tx, tz);
	server->tiles[tileIndex].zone = this->id;
	//auto& zl = server->tiles[tileIndex].zoneList;
	//if (std::find(zl.begin(), zl.end(), this) == zl.end())
	//	zl.emplace_back(this);
}

void ServerGameObject::removeZoneTile(int tx, int tz)
{
	if (!this->zoneTiles.erase({ tx, tz }))
		return;
	Server* server = Server::instance;
	auto areaSize = server->terrain->getNumPlayableTiles();
	auto& tile = server->tiles[tz * areaSize.first + tx];
	if (tile.zone.getFrom<Server>() == this)
		tile.zone = CmnGORef();
}

void ServerGameObject::updateSightRange()
{
	if (blueprint->sightRangeEquation != -1) {
		SrvScriptContext ctx{ Server::instance, this };
		setItem(Tags::PDITEM_ACTUAL_SIGHT_RANGE, Server::instance->gameSet->equations[blueprint->sightRangeEquation]->eval(&ctx));
	}
}

void ServerGameObject::updateOccupiedTiles(const Vector3& oldposition, const Vector3& oldorientation, const Vector3& newposition, const Vector3& neworientation)
{
	Server::instance->updateOccupiedTiles(this, oldposition, oldorientation, newposition, neworientation);
}

void ServerGameObject::removeIfNotReferenced()
{
	if (blueprint->removeWhenNotReferenced) {
		bool cond = std::all_of(referencers.begin(), referencers.end(), [this](const SrvGORef& ref) {
			if (ref)
				for (auto& order : ref->orderConfig.orders)
					if (order.getCurrentTask()->target == this)
						return false;
			return true;
		});
		cond = cond && std::all_of(associators.begin(), associators.end(), [](const auto& set) {return set.second.empty(); });
		if (cond)
			Server::instance->deleteObject(this);
	}
}

float ServerGameObject::baseSpeed()
{
	float speed = 5.0f;
	int equation = blueprint->movementSpeedEquation;
	// In a formation, a character's speed is the game set's "Formation " + its movement equation's
	// name when there is one (WKB.exe's blueprint loader, 0x594e0b: "Formation Standard Footman
	// Speed Equation" scales by the formation's "Subordinate Footman Movement Scale Factor")
	if (equation != -1 && blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && parent
		&& parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static std::map<int, int> formationEquation;
		if (of != Server::instance->gameSet->serial) {
			of = Server::instance->gameSet->serial;
			formationEquation.clear();
		}
		auto it = formationEquation.find(equation);
		if (it == formationEquation.end())
			it = formationEquation.emplace(equation, Server::instance->gameSet->equations.names.getIndex("Formation " + Server::instance->gameSet->equations.getString(equation))).first;
		if (it->second != -1)
			equation = it->second;
	}
	if (equation != -1) {
		SrvScriptContext ctx{ Server::instance, this };
		// not under 0.75 m/s (WKB.exe 0x595910 / 0x595980: max(equation, 0.75))
		speed = std::max(Server::instance->gameSet->equations[equation]->eval(&ctx), 0.75f);
	}
	// wet or snowy ground (wkbai's weather; 1 when off)
	if (Server::instance->environment.enabled())
		speed *= Server::instance->environment.speedFactorFor(this);
	return speed;
}

float ServerGameObject::computeSpeed()
{
	// A formation marches at "Lead Unit Relative Speed" of its slowest member (FormationController)
	if (blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
		float slowest = -1.0f;
		for (const auto& [type, members] : children)
			if (type.bpClass() == Tags::GAMEOBJCLASS_CHARACTER)
				for (CommonGameObject* member : members)
					if (!(member->flags & fTerminated)) {
						const float s = member->dyncast<ServerGameObject>()->baseSpeed();
						slowest = slowest < 0.0f ? s : std::min(slowest, s);
					}
		return formationController.marchSpeed(slowest < 0.0f ? baseSpeed() : slowest);
	}
	float speed = baseSpeed();
	if (formationPace != 1.0f && parent && parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
		speed *= formationPace;
	return speed;
}

void ServerGameObject::notifySubordinateRemoved()
{
	size_t count = 0;
	for (auto& [_, vec] : children)
		for (const auto* sub : vec)
			if (!sub->dyncast<ServerGameObject>()->deleted)
				count += 1;

	if (count == 0) {
		this->sendEvent(Tags::PDEVENT_ON_LAST_SUBORDINATE_RELEASED);
		if (this->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
			Server::instance->deleteObject(this);
		}
	}
}

static const std::pair<int, int> objectCostResourceItems[3] = {
	{Tags::PDITEM_FOOD, Tags::PDITEM_FOOD_COST},
	{Tags::PDITEM_WOOD, Tags::PDITEM_WOOD_COST},
	{Tags::PDITEM_GOLD, Tags::PDITEM_GOLD_COST},
};

bool ServerGameObject::canAffordObject(const GameObjBlueprint* blueprint)
{
	// an AI player's food kept back for the winter (wkbai's seasons; 0 otherwise)
	const float foodReserve = aiController.winterReserve;
	for (auto [resItem, costItem] : objectCostResourceItems) {
		float cost = blueprint->getStartingItemValue(costItem);
		const int r = resItem == Tags::PDITEM_FOOD ? 0 : resItem == Tags::PDITEM_WOOD ? 1 : 2;
		if (cost > 0.0f && this->getItem(resItem) < cost + (resItem == Tags::PDITEM_FOOD ? foodReserve : 0.0f) + aiController.ministryReserve(r))
			return false;
	}
	return true;
}

void ServerGameObject::payObjectCost(const GameObjBlueprint* blueprint)
{
	// debugging: "WKB_TRACE_PAY=<player id>" prints what that player pays for (0: any player)
	if (const char* e = getenv("WKB_TRACE_PAY"); e && ((uint32_t)atoi(e) == 0 || (uint32_t)atoi(e) == this->id))
		printf("PAY t=%.2f %u %s\n", Server::instance->timeManager.currentTime, this->id, blueprint->getFullName().c_str());
	for (auto [resItem, costItem] : objectCostResourceItems) {
		this->setItem(resItem, this->getItem(resItem) - blueprint->getStartingItemValue(costItem));
	}
}

void ServerGameObject::reclaimObjectCost(const GameObjBlueprint* blueprint)
{
	for (auto [resItem, costItem] : objectCostResourceItems) {
		this->setItem(resItem, this->getItem(resItem) + blueprint->getStartingItemValue(costItem));
	}
}

void Server::sendToAll(const NetPacket & packet)
{
	// not to a guest who joined the running game before it has the game's state
	for (size_t i = 0; i < clientLinks.size(); i++)
		if (i >= clientInfos.size() || !clientInfos[i].awaitingState)
			clientLinks[i]->send(packet);
}

void Server::sendToAll(const NetPacketWriter & packet)
{
	// not to a guest who joined the running game before it has the game's state
	for (size_t i = 0; i < clientLinks.size(); i++)
		if (i >= clientInfos.size() || !clientInfos[i].awaitingState)
			clientLinks[i]->send(packet);
}

void Server::sendTo(ServerGameObject* player, const NetPacket& packet)
{
	assert(player->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER);
	if (player->clientIndex == -1) {
		// AI players have no client: once per player (it printed thousands of lines a game)
		static std::set<uint32_t> warned;
		if (warned.insert(player->id).second)
			printf("WARNING: Sending packet to player %i that has no assigned client! (not repeated)\n", player->id);
		return;
	}
	sendToClient(player->clientIndex, packet);
}

void Server::syncTime()
{
	NetPacketWriter msg(NETCLIMSG_TIME_SYNC);
	msg.writeUint32(timeManager.psCurrentTime);
	// a replay's viewer paused: its clock stands still too
	msg.writeUint8(timeManager.paused || (replay && replayPaused));
	// (2: started paused, not begun yet; single player only)
	msg.writeUint8((timeManager.scriptLocks ? 1 : 0) | (startHeld ? 2 : 0));
	// the pause allowance (Client::PauseInfo): a multiplayer game's, the window's used times
	const bool limited = !replay && getLevel() && multiplayerGame();
	// (the used times of an earlier window: none; pauseWindowCheck clears them when next needed)
	const bool thisWindow = pauseState.window == timeManager.psCurrentTime / pauseWindowMs();
	msg.writeUint8(limited ? 1 : 0);
	msg.writeUint32(limited ? pauseState.owner : 0);
	msg.writeUint32(pauseAllowanceMs());
	msg.writeUint32(pauseWindowMs());
	const uint8_t count = limited && thisWindow ? (uint8_t)std::min<size_t>(pauseState.usedMs.size(), 32) : 0;
	msg.writeUint8(count);
	uint8_t n = 0;
	for (const auto& [id, ms] : pauseState.usedMs) {
		if (n++ >= count)
			break;
		msg.writeUint32(id);
		msg.writeUint32(ms);
	}
	sendToAll(msg);
}

void Server::showGameTextWindow(ServerGameObject* player, int gtwIndex)
{
	textWindowsShown[player->id].insert(gtwIndex);
	NetPacketWriter msg{ NETCLIMSG_SHOW_GAME_TEXT_WINDOW };
	msg.writeUint32(gtwIndex);
	sendTo(player, msg);
}

void Server::setMissionObjectives(ServerGameObject* player, int objectivesIndex)
{
	NetPacketWriter msg{ NETCLIMSG_MISSION_OBJECTIVES_SET };
	msg.writeUint32((uint32_t)objectivesIndex);
	sendTo(player, msg);
}

void Server::setMissionObjectivesEntry(ServerGameObject* player, const std::string& key, int state)
{
	NetPacketWriter msg{ NETCLIMSG_MISSION_OBJECTIVES_ENTRY };
	msg.writeStringZ(key);
	msg.writeUint8((uint8_t)state);
	sendTo(player, msg);
}

void Server::hideGameTextWindow(ServerGameObject* player, int gtwIndex)
{
	if (auto shown = textWindowsShown.find(player->id); shown != textWindowsShown.end()) {
		shown->second.erase(gtwIndex);
		if (shown->second.empty())
			textWindowsShown.erase(shown);
	}
	NetPacketWriter msg{ NETCLIMSG_HIDE_GAME_TEXT_WINDOW };
	msg.writeUint32(gtwIndex);
	sendTo(player, msg);
}

void Server::hideCurrentGameTextWindow(ServerGameObject* player)
{
	// (the client closes all it shows)
	textWindowsShown.erase(player->id);
	NetPacketWriter msg{ NETCLIMSG_HIDE_CURRENT_GAME_TEXT_WINDOW };
	sendTo(player, msg);
}

void Server::snapCameraPosition(ServerGameObject* player, const Vector3& position, const Vector3& orientation)
{
	NetPacketWriter msg{ NETCLIMSG_SNAP_CAMERA_POSITION };
	msg.writeValues(position, orientation);
	sendTo(player, msg);
}

void Server::storeCameraPosition(ServerGameObject* player)
{
	NetPacketWriter msg{ NETCLIMSG_STORE_CAMERA_POSITION };
	sendTo(player, msg);
}

void Server::restoreCameraPosition(ServerGameObject* player)
{
	NetPacketWriter msg{ NETCLIMSG_RESTORE_CAMERA_POSITION };
	sendTo(player, msg);
}

void Server::playCameraPath(ServerGameObject* player, int camPathIndex)
{
	// one end owed for each (a path played over another ends the other, Client::tick's
	// resetCameraMode; one stopped skipping its actions never ends: an end owed that stays)
	int& owed = cameraPathsPlaying[{ player->id, camPathIndex }];
	owed = std::min(owed + 1, 64);
	NetPacketWriter msg{ NETCLIMSG_PLAY_CAMERA_PATH };
	msg.writeUint32(camPathIndex);
	sendTo(player, msg);
}

void Server::stopCameraPath(ServerGameObject* player, bool skipActions)
{
	NetPacketWriter msg{ NETCLIMSG_STOP_CAMERA_PATH };
	msg.writeUint8(skipActions);
	sendTo(player, msg);
}

void Server::skipCameraPath(ServerGameObject* player, bool skipActions)
{
	NetPacketWriter msg{ NETCLIMSG_SKIP_CAMERA_PATH };
	msg.writeUint8(skipActions ? 1 : 0);
	sendTo(player, msg);
}

void Server::interpolateCameraToPosition(ServerGameObject* player, const Vector3& position, const Vector3& orientation, float duration)
{
	NetPacketWriter msg{ NETCLIMSG_INTERPOLATE_CAMERA_TO_POSITION };
	msg.writeValues(position, orientation, duration);
	sendTo(player, msg);
}

void Server::interpolateCameraToStoredPosition(ServerGameObject* player, float duration)
{
	NetPacketWriter msg{ NETCLIMSG_INTERPOLATE_CAMERA_TO_STORED_POSITION };
	msg.writeValues(duration);
	sendTo(player, msg);
}

void Server::setGameSpeed(float nextSpeed)
{
	timeManager.setSpeed(nextSpeed);
	NetPacketWriter msg{ NETCLIMSG_GAME_SPEED_CHANGED };
	msg.writeFloat(nextSpeed);
	sendToAll(msg);
	syncTime();
}

void Server::setClientPlayerControl(int clientIndex, uint32_t playerObjId)
{
	// the players know which client controls them (not yet while a save game is loading)
	while ((size_t)clientIndex >= clientPlayerObjects.size()) {
		clientPlayerObjects.emplace_back();
		clientInfos.emplace_back();
	}
	if (ServerGameObject* old = clientPlayerObjects[clientIndex])
		old->clientIndex = -1;
	clientPlayerObjects[clientIndex] = playerObjId;
	noteAgentPlayer(clientIndex);
	if (ServerGameObject* player = clientPlayerObjects[clientIndex])
		player->clientIndex = clientIndex;
	NetPacketWriter msg{ NETCLIMSG_CONTROL_PLAYER };
	msg.writeUint32(playerObjId);
	sendToClient(clientIndex, msg);
	// a guest's player: a multiplayer game goes at the normal speed (one the host played alone faster)
	if (clientIndex > 0 && playerObjId && !replay && getLevel() && timeManager.timeSpeed != 1.0f)
		setGameSpeed(1.0f);
}

void Server::playMusic(ServerGameObject* player, int musicTag)
{
	NetPacketWriter msg{ NETCLIMSG_MUSIC_CHANGED };
	msg.writeValues(musicTag);
	sendTo(player, msg);
	player->isMusicPlaying = true;
}

void Server::setGameInterface(ServerGameObject* player, bool enabled)
{
	if (!player)
		return;
	if (enabled)
		interfaceDisabled.erase(player->id);
	else
		interfaceDisabled.insert(player->id);
	NetPacketWriter msg{ NETCLIMSG_GAME_INTERFACE };
	msg.writeUint8(enabled ? 1 : 0);
	sendTo(player, msg);
}

void Server::sendShadowSwitch(ServerGameObject* obj, bool on)
{
	NetPacketWriter msg{ NETCLIMSG_SHADOW_SWITCH };
	msg.writeUint32(obj->id);
	msg.writeUint8(on ? 1 : 0);
	sendToAll(msg);
}

void Server::resetFogOfWar(ServerGameObject* obj, ServerGameObject* player)
{
	if (!obj || !player)
		return;
	fogReveals.erase(std::remove_if(fogReveals.begin(), fogReveals.end(),
		[&](const FogReveal& r) { return r.object == obj->id && r.player == player->id; }), fogReveals.end());
	NetPacketWriter msg{ NETCLIMSG_FOG_RESET };
	msg.writeUint32(obj->id);
	sendTo(player, msg);
}

void Server::openSaveGameMenu(ServerGameObject* player)
{
	if (!player)
		return;
	NetPacketWriter msg{ NETCLIMSG_SAVE_GAME_MENU };
	sendTo(player, msg);
}

void Server::setObjectivesMapGraphic(ServerGameObject* player, const std::string& path)
{
	if (!player)
		return;
	sendTo(player, NetStringPacket(NETCLIMSG_OBJECTIVES_MAP_GRAPHIC, path));
}

void Server::playLoopedSound(ServerGameObject* from, int soundTag, ServerGameObject* to)
{
	NetPacketWriter msg{ NETCLIMSG_LOOPED_SOUND };
	msg.writeUint32(from->id);
	msg.writeUint32((uint32_t)soundTag);
	msg.writeUint32(to->id);
	if (to->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER)
		sendTo(to, msg);
	else
		sendToAll(msg);
}

void Server::setTileStatus(int tx, int tz, int status)
{
	if (!tiles || !terrain)
		return;
	const auto [w, h] = terrain->getNumPlayableTiles();
	if (tx < 0 || tz < 0 || tx >= w || tz >= h)
		return;
	// as WKB.exe's: only a tile that is passable now changes, so a tile is never unblocked
	auto& tile = tiles[(size_t)tz * w + tx];
	if (tile.scriptStatus != 5)
		return;
	tile.scriptStatus = (uint8_t)status;
	NetPacketWriter msg{ NETCLIMSG_TILE_STATUS };
	msg.writeUint16((uint16_t)tx);
	msg.writeUint16((uint16_t)tz);
	msg.writeUint8((uint8_t)status);
	sendToAll(msg);
}

void Server::setObjectiveMarker(ServerGameObject* player, const std::string& key, const ObjectiveMarker& marker)
{
	if (!player)
		return;
	if (marker.kind)
		objectiveMarkers[{ player->id, key }] = marker;
	else
		objectiveMarkers.erase({ player->id, key });
	NetPacketWriter msg{ NETCLIMSG_OBJECTIVE_MARKER };
	msg.writeStringZ(key);
	msg.writeUint8(marker.kind);
	msg.writeFloat(marker.x);
	msg.writeFloat(marker.z);
	msg.writeUint32(marker.object);
	sendTo(player, msg);
}

void Server::unlockLevel(const std::string& level)
{
	NetPacketWriter msg{ NETCLIMSG_LEVEL_UNLOCKED };
	msg.writeStringZ(level);
	sendToAll(msg);
}

void Server::stopMusic(ServerGameObject* player, bool fade)
{
	NetPacketWriter msg{ NETCLIMSG_MUSIC_STOP };
	msg.writeUint8(fade ? 1 : 0);
	sendTo(player, msg);
	player->isMusicPlaying = false;
}

void Server::assignAlias(int aliasIndex, ServerGameObject* object)
{
	aliases[aliasIndex].insert(object->id);

	NetPacketWriter msg{ NETCLIMSG_ALIAS_ASSIGNED };
	msg.writeValues(aliasIndex, object->id);
	sendToAll(msg);
}

void Server::unassignAlias(int aliasIndex, ServerGameObject* object)
{
	aliases[aliasIndex].erase(object->id);

	NetPacketWriter msg{ NETCLIMSG_ALIAS_UNASSIGNED };
	msg.writeValues(aliasIndex, object->id);
	sendToAll(msg);
}

void Server::clearAlias(int aliasIndex)
{
	aliases[aliasIndex].clear();

	NetPacketWriter msg{ NETCLIMSG_ALIAS_CLEARED };
	msg.writeValues(aliasIndex);
	sendToAll(msg);
}

void Server::startLevel()
{
	// a new game: new random numbers, or the same ones every time with "simSeed" (tests)
	lastSeed = g_settings.value("simSeed", (uint32_t)SDL_GetTicks() ^ (uint32_t)time(nullptr));
	g_simRandom.seed(lastSeed);
	// wkbai's unit history: the characters on the map get their names, born now
	unitHistory.levelStarted(*this);

	for (const auto& player : this->clientPlayerObjects) {
		if (player) {
			this->snapCameraPosition(player, player->playerStartCameraPosition, player->playerStartCameraOrientation);
		}
	}

	auto walk = [this](ServerGameObject* obj, auto rec) -> void {
		obj->sendEvent(Tags::PDEVENT_ON_LEVEL_START);
		for (auto& t : obj->children) {
			for (CommonGameObject* child : t.second)
				rec((ServerGameObject*)child, rec);
		}
		};
	walk(getLevel(), walk);
	// a mission (mission.json compiled, Mission.h): its players' aliases, then its start sequence
	Missions::StartLevel(*this);
}

ServerGameObject* Server::findUser()
{
	if (ServerGameObject* first = findObject(1027))
		for (auto& [type, children] : first->children)
			if (type.bpClass() == Tags::GAMEOBJCLASS_USER && !children.empty())
				return children[0]->dyncast<ServerGameObject>();
	return nullptr;
}

void Server::addClient(NetLink* link)
{
	// a lockstep game's host: the guest comes in its turn ('J'), on every peer at the same step
	if (lockNet && lockNet->host) {
		LockNet::Peer p;
		p.link = link;
		p.id = lockNet->nextPeerId++;
		p.heardAt = SDL_GetTicks();
		lockNet->peers.push_back(p);
		lockNet->pending.push_back({ p.id, 'J', std::string() });
		return;
	}
	addClientNow(link);
}

void Server::addClientNow(NetLink* link)
{
	clientLinks.push_back(link);
	clientPlayerObjects.emplace_back();
	clientInfos.emplace_back();
	// the game runs: it gets nothing of it until sendStateTo
	clientInfos.back().awaitingState = gameSet && getLevel() && !replay;
	// the lobby's Lock Server: no new guests (the host itself is client 0)
	clientInfos.back().cameWhileLocked = lockServer && clientLinks.size() > 1;
	// the build check's challenge, to every guest: random, never the same twice
	if (clientLinks.size() > 1) {
		std::random_device rd;
		char hex[33];
		snprintf(hex, sizeof(hex), "%08x%08x%08x%08x", rd(), rd(), rd(), rd());
		clientInfos.back().buildChallenge = hex;
		NetPacketWriter msg(NETCLIMSG_BUILD_CHALLENGE);
		msg.writeStringZ(hex);
		link->send(msg);
	}
}

void Server::removeClient(NetLink* link)
{
	// a lockstep game's host: the guest goes in its turn ('L'); its link (gone with it) is
	// a NetNullLink until then
	if (lockNet && lockNet->host) {
		for (LockNet::Peer& p : lockNet->peers)
			if (p.link == link && !p.gone) {
				// (a spectator's has no player to take over)
				const int index = clientIndexOf(link);
				const bool spectator = index >= 0 && (size_t)index < clientInfos.size() && clientInfos[index].spectator;
				p.gone = true;
				p.link = nullptr;
				for (NetLink*& l : clientLinks)
					if (l == link)
						l = lockNet->nullLink();
				const bool inGame = gameSet && getLevel();
				lockNet->pending.push_back({ p.id, 'L', std::string(), inGame && aiTakeOver && !spectator });
			}
		return;
	}
	auto it = std::find(clientLinks.begin(), clientLinks.end(), link);
	assert(it != clientLinks.end());
	size_t clientIndex = it - clientLinks.begin();
	// a guest leaving the running game: an AI General may take its player over (not a spectator's
	// or a refused guest's: they have none)
	const bool inGame = gameSet && getLevel() && !replay && clientIndex > 0;
	const bool takeOver = inGame && aiTakeOver && !clientInfos[clientIndex].spectator;
	clientLinks.erase(it);
	clientLeftGame(clientIndex, takeOver);
	sendAgentPlayers(); // (one who left plays no more)
}

std::string Server::clientDisplayName(int clientIndex)
{
	if (clientIndex < 0 || (size_t)clientIndex >= clientInfos.size())
		return "?";
	if (!clientInfos[clientIndex].name.empty())
		return clientInfos[clientIndex].name;
	if ((size_t)clientIndex < clientPlayerObjects.size())
		if (ServerGameObject* player = clientPlayerObjects[clientIndex]; player && !player->name.empty())
			return player->name;
	if (clientIndex == 0 && !replay)
		return g_settings.value("playerName", std::string("Host"));
	return "Player " + std::to_string(clientIndex + 1);
}

void Server::noteAgentPlayer(int clientIndex)
{
	if (clientIndex < 0 || (size_t)clientIndex >= clientInfos.size() || !clientInfos[clientIndex].agent)
		return;
	if ((size_t)clientIndex < clientPlayerObjects.size())
		if (ServerGameObject* player = clientPlayerObjects[clientIndex])
			agentPlayersEver[player->id] = clientDisplayName(clientIndex);
}

void Server::sendAgentPlayers()
{
	std::string text;
	// (a replay's recorded players have no connection here)
	for (size_t i = 0; i < clientInfos.size() && (replay || i < clientLinks.size()); i++)
		if (clientInfos[i].agent && !clientInfos[i].refused)
			text += clientDisplayName((int)i).substr(0, 40) + "\n";
	NetPacketWriter msg(NETCLIMSG_AGENT_PLAYERS);
	msg.writeStringZ(text.substr(0, 240));
	sendToAll(msg);
}

void Server::clientLeftGame(size_t clientIndex, bool takeOver)
{
	ServerGameObject* player = clientIndex < clientPlayerObjects.size() ? clientPlayerObjects[clientIndex].get() : nullptr;
	if (player)
		player->clientIndex = -1;
	if (clientIndex < clientPlayerObjects.size())
		clientPlayerObjects.erase(clientPlayerObjects.begin() + clientIndex);
	if (clientIndex < clientInfos.size())
		clientInfos.erase(clientInfos.begin() + clientIndex);
	// the clients after it moved down by one
	for (size_t i = 0; i < clientPlayerObjects.size(); i++)
		if (ServerGameObject* p = clientPlayerObjects[i])
			p->clientIndex = (int)i;
	// the player who paused the game left: the game goes on, as when its pause time is used up
	// (recorded; a lockstep game's every computer at this step, the leave being in its turn)
	if (player && !replay && timeManager.paused && pauseState.owner == player->id) {
		printf("Multiplayer: player %u left while the game was paused for it, the game goes on\n", player->id);
		pauseEnd(player->id, " left while the game was paused: the game goes on");
	}
	const GameObjBlueprint* general = nullptr;
	if (takeOver && player && !(player->flags & (CommonGameObject::fTerminated | CommonGameObject::fPlayerTerminated)))
		general = takeOverByAI(player);
	// recorded: 'R' <client> <AI took over> <player id> <the AI General's blueprint>
	if (recording && recording->file && gameSet && getLevel()) {
		recording->flushRun();
		fputc('R', recording->file);
		const uint8_t client = (uint8_t)clientIndex, took = general ? 1 : 0;
		const uint32_t playerId = player ? player->id : 0, generalId = general ? general->getFullId() : 0;
		fwrite(&client, 1, 1, recording->file);
		fwrite(&took, 1, 1, recording->file);
		fwrite(&playerId, 4, 1, recording->file);
		fwrite(&generalId, 4, 1, recording->file);
	}
}

void Server::sendHostData(int kind, const std::string& text, NetLink* only)
{
	// in parts of 240 bytes (a packet holds 256)
	const size_t PART = 240;
	const size_t parts = std::max<size_t>(1, (text.size() + PART - 1) / PART);
	if (parts > 65535)
		return;
	for (size_t i = 0; i < parts; i++) {
		const std::string piece = text.substr(i * PART, PART);
		NetPacketWriter msg(NETCLIMSG_HOST_DATA);
		msg.writeUint8((uint8_t)kind);
		msg.writeUint16((uint16_t)i);
		msg.writeUint16((uint16_t)parts);
		msg.writeUint8((uint8_t)piece.size());
		msg.writeString(piece);
		if (only)
			only->send(msg);
		else
			sendToAll(msg);
	}
}

void Server::prepareHostData()
{
	MapRegions regions;
	if (terrain && gameSet && getLevel() && regions.build(terrain, *gameSet, getLevel())) {
		hostRegionsText = regions.toText();
		sendHostData(1, hostRegionsText);
		printf("Host data: %zu map regions (%zu bytes) sent to the clients\n", regions.regions.size(), hostRegionsText.size());
	}
}

std::string Server::checkGuestMods(int clientIndex)
{
	// (the guest's: anyone who has the address sends it, of any shape: NetJson)
	const std::string& guestText = clientInfos[clientIndex].modManifest;
	const nlohmann::json guest = NetJson::Parse(guestText);
	const std::string hostText = ModManifest();
	const nlohmann::json host = NetJson::Parse(hostText);
	auto modName = [](const nlohmann::json& m) { return NetJson::Text(m, "name", NetJson::Text(m, "id")); };
	auto names = [](const std::vector<std::string>& list) {
		std::string text;
		for (const std::string& n : list)
			text += (text.empty() ? "" : ", ") + n;
		return text;
	};
	if (guest.is_object()) {
		std::vector<std::string> guestMods, notAllowed;
		for (const auto& m : NetJson::Array(guest, "mods"))
			guestMods.push_back(modName(m));
		if (modPolicy == MODS_NONE && !guestMods.empty())
			return "This game allows no mods; disable " + names(guestMods);
		if (modPolicy == MODS_ALLOWED) {
			std::set<std::string> allowed;
			for (const auto& m : NetJson::Array(host, "mods")) {
				allowed.insert(NetJson::Text(m, "id"));
				allowed.insert(NetJson::Text(m, "modId"));
			}
			for (const auto& id : g_settings.value("modAllowList", nlohmann::json::array()))
				if (id.is_string())
					allowed.insert(id.get<std::string>());
			for (const auto& m : NetJson::Array(guest, "mods"))
				if (!allowed.count(NetJson::Text(m, "id")) && !allowed.count(NetJson::Text(m, "modId")))
					notAllowed.push_back(modName(m));
			if (!notAllowed.empty())
				return "This game allows only the host's mods; disable " + names(notAllowed);
		}
	}
	const std::string why = CompareModLogic(hostText, guestText);
	if (why.empty())
		return std::string();
	// the host's mods sent, once (if they still differ after that, it is turned away)
	if (modPolicy == MODS_SEND && guest.is_object() && why.find("data.bcp") == std::string::npos && !clientInfos[clientIndex].name.size()) {
		static std::set<std::pair<NetLink*, std::string>> sent;
		if (sent.insert({ clientLinks[clientIndex], guestText }).second) {
			sendModsTo(clientIndex);
			return "sent";
		}
	}
	return "Your mods differ from the host's: " + why;
}

std::string Server::checkGuestBuild(int clientIndex)
{
	ClientInfo& info = clientInfos[clientIndex];
	const nlohmann::json guest = NetJson::Parse(info.modManifest);
	const bool answerOk = info.buildAnswered && !info.buildChallenge.empty()
		&& info.buildAnswer == BuildIdentity::ChallengeAnswer(info.buildChallenge) && !info.buildAnswer.empty();
	return BuildIdentity::Compare(buildPolicy, BuildIdentity::Json(),
		NetJson::Object(guest, "build"), answerOk);
}

void Server::sendModsTo(int clientIndex)
{
	const nlohmann::json guest = NetJson::Parse(clientInfos[clientIndex].modManifest);
	nlohmann::json session;
	session["customOrder"] = IsCustomModLoadOrder();
	nlohmann::json list = nlohmann::json::array();
	size_t files = 0, bytes = 0;
	int index = 0;
	NetLink* link = clientLinks[clientIndex];
	for (const ModInfo& m : GetMods()) {
		if (!m.enabled || m.logicFiles == 0)
			continue;
		// the guest's own copy of it (the same logic files), else the files
		std::string local;
		for (const auto& g : NetJson::Array(guest, "mods"))
			if (NetJson::Number(g, "files", 0, 0, INT32_MAX) > 0 && NetJson::Text(g, "logic") == m.logicHash)
				local = NetJson::Text(g, "id");
		if (!local.empty()) {
			list.push_back({ { "local", local } });
			continue;
		}
		for (const auto& [path, time] : ModLogicFileList(m.id)) {
			std::string data;
			if (!LoadModFile(m.id, path, data))
				continue;
			sendHostData(4, std::to_string(index) + "\n" + path + "\n" + std::to_string(time) + "\n" + data, link);
			files++;
			bytes += data.size();
		}
		list.push_back({ { "sent", index }, { "name", m.name } });
		index++;
	}
	session["mods"] = list;
	sendHostData(3, session.dump(), link);
	printf("Mods: sent client %d the host's mods (%zu files, %zu bytes)\n", clientIndex, files, bytes);
}

void Server::sendToClient(int clientIndex, const NetPacket& packet)
{
	if (clientIndex >= 0 && (size_t)clientIndex < clientLinks.size() && !(replay && clientIndex > 0))
		clientLinks[clientIndex]->send(packet);
}

const GameObjBlueprint* Server::takeOverByAI(ServerGameObject* player, const GameObjBlueprint* general)
{
	if (!general) {
		// the AI Generals: the PLAYER blueprints "... Kingmaker" (AI_Personalities.gsf)
		std::vector<const GameObjBlueprint*> generals;
		const auto& playerTypes = gameSet->objBlueprints[Tags::GAMEOBJCLASS_PLAYER];
		for (size_t i = 0; i < playerTypes.size(); i++) {
			const std::string& name = playerTypes.names.getString(i);
			if (name.size() > 10 && StrCICompare(std::string_view(name).substr(name.size() - 10), " Kingmaker") == 0)
				generals.push_back(&playerTypes[i]);
		}
		if (generals.empty())
			return nullptr;
		general = generals[SimRand() % generals.size()];
	}
	humanBlueprints.try_emplace(player->id, player->blueprint);
	player->convertTo(general);
	if (const int setupAi = gameSet->events.names.getIndex("Setup My AI Player Stuff"); setupAi != -1)
		player->sendEvent(setupAi);
	if (!player->name.empty() && player->name.find(" (AI)") == std::string::npos)
		player->setName(player->name + " (AI)");
	printf("Multiplayer: player %u's human left, %s plays it\n", player->id, general->name.c_str());
	NetPacketWriter chat(NETCLIMSG_TEST);
	chat.writeStringZ(player->name.substr(0, 150) + ": an AI General took over");
	sendToAll(chat);
	return general;
}

std::vector<ServerGameObject*> Server::freeSeats()
{
	std::vector<ServerGameObject*> seats;
	if (!getLevel())
		return seats;
	for (const auto& [type, children] : getLevel()->children) {
		if (type.bpClass() != Tags::GAMEOBJCLASS_PLAYER)
			continue;
		for (CommonGameObject* child : children) {
			ServerGameObject* p = child->dyncast<ServerGameObject>();
			if (p->clientIndex != -1 || p->deleted || (p->flags & (CommonGameObject::fTerminated | CommonGameObject::fPlayerTerminated)))
				continue;
			const std::string& name = p->blueprint->name;
			const bool ai = name.size() > 10 && StrCICompare(std::string_view(name).substr(name.size() - 10), " Kingmaker") == 0;
			if (ai || name == "Human Player" || humanBlueprints.count(p->id))
				seats.push_back(p);
		}
	}
	std::sort(seats.begin(), seats.end(), [](auto* a, auto* b) { return a->id < b->id; });
	return seats;
}

void Server::playerFinished(ServerGameObject* player)
{
	if (!player || player->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER || finishedPlayers.count(player->id))
		return;
	// Game Endings.cpp sets "Alive Multiplayer Player" 0 on the beaten one first; the winners keep it
	const int alive = gameSet ? gameSet->items.names.getIndex("Alive Multiplayer Player") : -1;
	const uint8_t outcome = (alive >= 0 && player->getItem(alive) > 0.0f && !(player->flags & (ServerGameObject::fTerminated | ServerGameObject::fPlayerTerminated))) ? 1 : 2;
	finishedPlayers[player->id] = outcome;
	printf("FINISHED t=%.2f player %u %s\n", (float)timeManager.currentTime, player->id, outcome == 1 ? "won" : "lost");
	// as WKB.exe's REMOVE_MULTIPLAYER_PLAYER (0x5778C0): PLAYER_TERMINATED (saved, sent to every
	// client) and its AI deleted, the winners' too (its update and the ministries skip it; the plan,
	// commissions, work orders, a Lua AI and the ministries' government dropped); no AI takes the
	// place of a guest leaving
	player->updateFlags(player->flags | ServerGameObject::fPlayerTerminated);
	AIController& ai = player->aiController;
	ai.abandonPlan();
	ai.commissionInstances.clear();
	ai.workOrderInstances.clear();
	ai.luaAI.reset();
	ministries.governments.erase(player->id);
	NetPacketWriter msg(NETCLIMSG_PLAYER_FINISHED);
	msg.writeUint32(player->id);
	msg.writeUint8(outcome);
	sendToAll(msg);
}

void Server::sendFinishedPlayers(NetLink* link)
{
	auto send = [&](uint32_t id, uint8_t outcome) {
		NetPacketWriter msg(NETCLIMSG_PLAYER_FINISHED);
		msg.writeUint32(id);
		msg.writeUint8(outcome);
		if (link)
			link->send(msg);
		else
			sendToAll(msg);
	};
	send(0, 0);
	for (const auto& [id, outcome] : finishedPlayers)
		send(id, outcome);
}

bool Server::watchesOnly(int clientIndex) const
{
	if (clientIndex < 0 || (size_t)clientIndex >= clientPlayerObjects.size())
		return false;
	const ServerGameObject* own = clientPlayerObjects[clientIndex].get();
	if (!own || !finishedPlayers.count(own->id))
		return false;
	// a client whose player still plays
	for (size_t i = 0; i < clientPlayerObjects.size(); i++)
		if ((int)i != clientIndex && !(i < clientInfos.size() && clientInfos[i].spectator))
			if (const ServerGameObject* p = clientPlayerObjects[i].get(); p && !finishedPlayers.count(p->id))
				return true;
	return false;
}

int Server::spectatorCount() const
{
	return (int)std::count_if(clientInfos.begin(), clientInfos.end(), [](const ClientInfo& i) { return i.spectator; });
}

void Server::offerSeats(int clientIndex)
{
	// (a guest who gave the spectators' password may only watch)
	const bool watchOnly = clientIndex > 0 && (size_t)clientIndex < clientInfos.size() && clientInfos[clientIndex].watchOnly;
	const std::vector<ServerGameObject*> seats = watchOnly ? std::vector<ServerGameObject*>() : freeSeats();
	// the host's own spectator places (direct mode), or the spectator relay's address and game
	const int watchers = directSpectatorPlace() ? std::max(0, std::min(maxSpectators, (int)MAX_DIRECT_SPECTATORS) - spectatorCount()) : 0;
	const RelayInfo relay = relayInfo();
	const bool viaRelay = allowSpectators && spectatorMode == 1 && relay.registered;
	if (seats.empty() && watchers == 0 && !viaRelay) {
		refuseClient(clientIndex, "The game is running and has no free place");
		return;
	}
	std::string text = "Game in progress";
	for (ServerGameObject* p : seats) {
		const std::string& bp = p->blueprint->name;
		const bool ai = bp.size() > 10 && StrCICompare(std::string_view(bp).substr(bp.size() - 10), " Kingmaker") == 0;
		std::string name = p->name.empty() ? bp : p->name;
		std::replace(name.begin(), name.end(), '|', ' ');
		std::replace(name.begin(), name.end(), '\n', ' ');
		text += std::string("\n") + (ai ? "A" : "D") + "|" + name + "|" + std::to_string(p->color) + "|0|" + std::to_string(p->id);
	}
	text += "\nS|" + std::to_string(watchers);
	// "R|<relay address>|<game id>|<host key's fingerprint>": watch through the spectator relay
	if (viaRelay && Relay::ValidGameId(relay.game))
		text += "\nR|" + relay.address + "|" + relay.game + "|" + relay.fingerprint;
	const size_t PART = 200;
	const size_t parts = std::min<size_t>(255, (text.size() + PART - 1) / PART);
	for (size_t i = 0; i < parts; i++) {
		NetPacketWriter msg(NETCLIMSG_SEATS);
		msg.writeUint8((uint8_t)i);
		msg.writeUint8((uint8_t)parts);
		msg.writeStringZ(text.substr(i * PART, PART));
		sendToClient(clientIndex, msg);
	}
	printf("Multiplayer: offered client %d %zu places and %d spectator places\n", clientIndex, seats.size(), watchers);
}

void Server::refuseClient(int clientIndex, const std::string& reason)
{
	if (clientIndex <= 0 || (size_t)clientIndex >= clientInfos.size())
		return;
	clientInfos[clientIndex].refused = true;
	NetPacketWriter msg(NETCLIMSG_JOIN_REFUSED);
	msg.writeStringZ(reason.substr(0, 200));
	sendToClient(clientIndex, msg);
	printf("Multiplayer: client %d turned away: %s\n", clientIndex, reason.c_str());
}

void Server::makeSpectator(int clientIndex)
{
	if (clientIndex <= 0 || (size_t)clientIndex >= clientInfos.size())
		return;
	clientInfos[clientIndex].spectator = true;
	NetPacketWriter msg(NETCLIMSG_SPECTATOR);
	msg.writeUint8(1);
	sendToClient(clientIndex, msg);
	// it sees through the host's player's eyes (without controlling it)
	if (!clientPlayerObjects.empty())
		if (ServerGameObject* host = clientPlayerObjects[0]) {
			NetPacketWriter control{ NETCLIMSG_CONTROL_PLAYER };
			control.writeUint32(host->id);
			sendToClient(clientIndex, control);
			NetPacketWriter cam{ NETCLIMSG_SNAP_CAMERA_POSITION };
			cam.writeVector3(host->playerStartCameraPosition);
			cam.writeVector3(host->playerStartCameraOrientation);
			sendToClient(clientIndex, cam);
		}
	printf("Multiplayer: client %d watches\n", clientIndex);
	if (!clientInfos[clientIndex].name.empty()) {
		NetPacketWriter chat(NETCLIMSG_TEST);
		chat.writeStringZ(clientInfos[clientIndex].name.substr(0, 150) + " watches the game");
		sendToAll(chat);
	}
}

void Server::sendStateTo(NetLink* link)
{
	if (!gameSet || !getLevel())
		return;
	size_t count = 0;
	auto send = [&](const auto& p) { link->send(p); count++; };
	{
		send(NetStringPacket(NETCLIMSG_GAME_SET, gameSetFile, std::string(1, (char)(uint8_t)g_settings.at("gameVersion").get<int>())));
	}
	if (terrain) {
		send(NetStringPacket(NETCLIMSG_TERRAIN_SET, PathToUtf8(std::filesystem::path(terrain->filePath))));
		sendHostData(2, terrain->waterDesign ? terrain->waterDesign->toText() : std::string(), link);
	}
	// the objects, each after its parent, with what the clients were told of it
	// the player of this link's client (its buildings' spawned unit orders are sent to it)
	ServerGameObject* linkPlayer = nullptr;
	if (auto it = std::find(clientLinks.begin(), clientLinks.end(), link); it != clientLinks.end() && (size_t)(it - clientLinks.begin()) < clientPlayerObjects.size())
		linkPlayer = clientPlayerObjects[it - clientLinks.begin()].get();
	std::function<void(ServerGameObject*)> sendObject = [&](ServerGameObject* obj) {
		if (obj->deleted)
			return;
		{
			NetPacketWriter msg(NETCLIMSG_OBJECT_CREATED);
			msg.writeUint32(obj->id);
			msg.writeUint32(obj->blueprint->getFullId());
			msg.writeUint32(obj->subtype);
			msg.writeUint32(obj->appearance);
			send(msg);
		}
		if (obj->parent) {
			NetPacketWriter msg(NETCLIMSG_OBJECT_PARENT_SET);
			msg.writeUint32(obj->id);
			msg.writeUint32(obj->parent->id);
			send(msg);
		}
		for (const auto& [item, value] : obj->items) {
			NetPacketWriter msg(NETCLIMSG_OBJECT_ITEM_SET);
			msg.writeUint32(obj->id);
			msg.writeUint32(item);
			msg.writeFloat(value);
			send(msg);
		}
		{
			NetPacketWriter msg(NETCLIMSG_OBJECT_POSITION_SET);
			msg.writeUint32(obj->id);
			msg.writeVector3(obj->position);
			send(msg);
		}
		{
			NetPacketWriter msg(NETCLIMSG_OBJECT_ORIENTATION_SET);
			msg.writeUint32(obj->id);
			msg.writeVector3(obj->orientation);
			send(msg);
		}
		{
			NetPacketWriter msg(NETCLIMSG_OBJECT_SCALE_SET);
			msg.writeUint32(obj->id);
			msg.writeVector3(obj->scale);
			send(msg);
		}
		{
			NetPacketWriter msg(NETCLIMSG_OBJECT_COLOR_SET);
			msg.writeUint32(obj->id);
			msg.writeUint8((uint8_t)obj->color);
			send(msg);
		}
		{
			NetPacketWriter msg(NETCLIMSG_OBJECT_FLAGS_SET);
			msg.writeUint32(obj->id);
			msg.writeUint8((uint8_t)obj->flags);
			send(msg);
		}
		if (!obj->name.empty()) {
			const std::string name = obj->name.substr(0, 200);
			NetPacketWriter msg(NETCLIMSG_OBJECT_NAME_SET);
			msg.writeUint32(obj->id);
			msg.writeUint8((uint8_t)name.size());
			msg.writeString(name);
			send(msg);
		}
		{
			NetPacketWriter msg(NETCLIMSG_OBJECT_ANIM_SET);
			msg.writeUint32(obj->id);
			msg.writeUint32(obj->animationIndex);
			msg.writeUint32(obj->animationVariant);
			msg.writeFloat(obj->animStartTime);
			msg.writeUint8(obj->animClamped);
			msg.writeUint32(obj->animSynchronizedTask);
			msg.writeFloat(obj->animSpeed);
			send(msg);
		}
		if (obj->movement.isMoving()) {
			NetPacketWriter msg(NETCLIMSG_OBJECT_MOVEMENT_STARTED);
			msg.writeUint32(obj->id);
			msg.writeVector3(obj->movement.getSource());
			msg.writeVector3(obj->movement.getDestination());
			msg.writeFloat(obj->movement.getStartTime());
			msg.writeFloat(obj->movement.getSpeed());
			send(msg);
		}
		if (obj->trajectory.isMoving()) {
			NetPacketWriter msg(NETCLIMSG_OBJECT_TRAJECTORY_STARTED);
			msg.writeValues(obj->id, obj->trajectory.initialPosition(), obj->trajectory.initialVelocity(), obj->trajectory.startTime());
			send(msg);
		}
		if (obj->kills || obj->buildingsDestroyed) {
			NetPacketWriter msg(NETCLIMSG_UNIT_KILLS);
			msg.writeUint32(obj->id);
			msg.writeUint32(0);
			msg.writeUint32((uint32_t)obj->kills);
			msg.writeUint32((uint32_t)obj->buildingsDestroyed);
			send(msg);
		}
		if (obj->reportedCurrentOrder != -1) {
			NetPacketWriter msg(NETCLIMSG_CURRENT_ORDER_REPORT);
			msg.writeUint32(obj->id);
			msg.writeUint32(obj->reportedCurrentOrder);
			send(msg);
		}
		for (const auto& r : obj->cityRectangles) {
			NetPacketWriter msg(NETCLIMSG_CITY_RECTANGLE_ADDED);
			msg.writeValues(obj->id, r.xStart, r.yStart, r.xEnd, r.yEnd);
			send(msg);
		}
		// a building's order for its spawned units, to its owner only (as when it is set)
		if (obj->spawnedUnitCommand >= 0 && linkPlayer && obj->getPlayer() == linkPlayer) {
			obj->sendSpawnedUnitOrder(link);
			count++;
		}
		for (const auto& [type, children] : obj->children)
			for (CommonGameObject* child : children)
				sendObject(child->dyncast<ServerGameObject>());
	};
	sendObject(getLevel()->dyncast<ServerGameObject>());
	// the associations, once every object is there (NETCLIMSG_OBJECT_ASSOCIATION)
	for (const auto& [id, co] : idmap) {
		const ServerGameObject* obj = (const ServerGameObject*)co;
		if (!obj || obj->deleted || obj->blueprint->bpClass == Tags::GAMEOBJCLASS_MISSILE)
			continue;
		for (const auto& [category, set] : obj->associates)
			for (const SrvGORef& ref : set)
				if (const ServerGameObject* other = ref.get(); other && other->blueprint->bpClass != Tags::GAMEOBJCLASS_MISSILE) {
					NetPacketWriter msg(NETCLIMSG_OBJECT_ASSOCIATION);
					msg.writeUint8(1);
					msg.writeUint32(obj->id);
					msg.writeUint32((uint32_t)category);
					msg.writeUint32(other->id);
					send(msg);
				}
	}
	for (const auto& [pair, status] : diplomaticStatuses) {
		NetPacketWriter msg(NETCLIMSG_DIPLOMATIC_STATUS_SET);
		msg.writeUint32(pair.first);
		msg.writeUint32(pair.second);
		msg.writeUint8((uint8_t)status);
		msg.writeUint32(0);
		send(msg);
	}
	// the offers, and this client's diplomacy buttons
	if (auto it = std::find(clientLinks.begin(), clientLinks.end(), link); it != clientLinks.end())
	{
		sendDiplomacyState((int)(it - clientLinks.begin()));
		sendDisguiseState((int)(it - clientLinks.begin()));
	}
	for (const auto& [alias, objects] : aliases)
		for (const auto& ref : objects) {
			NetPacketWriter msg(NETCLIMSG_ALIAS_ASSIGNED);
			msg.writeValues(alias, ref.objid);
			send(msg);
		}
	// the levelled ground
	sendLevelled(link);
	{
		NetPacketWriter msg{ NETCLIMSG_GAME_SPEED_CHANGED };
		msg.writeFloat(timeManager.timeSpeed);
		send(msg);
	}
	{
		NetPacketWriter msg(NETCLIMSG_TIME_SYNC);
		msg.writeUint32(timeManager.psCurrentTime);
		msg.writeUint8(timeManager.paused);
		msg.writeUint8(timeManager.scriptLocks ? 1 : 0);
		send(msg);
	}
	if (!hostRegionsText.empty())
		sendHostData(1, hostRegionsText, link);
	environment.send(*this, link); // (without the seasons, for the game's sky)
	unitHistory.sendAllTo(*this, link);
	sendFinishedPlayers(link);
	printf("Multiplayer: sent the running game's state to a guest (%zu messages)\n", count);
	if (auto it = std::find(clientLinks.begin(), clientLinks.end(), link); it != clientLinks.end())
		clientInfos[it - clientLinks.begin()].awaitingState = false;
}

void Server::tick()
{
	ZoneScoped;
	if (replay) {
		// started paused (holdStart): until the viewer plays it or jumps ahead
		if (startHeld) {
			if (!startShown) {
				startShown = true;
				environment.sendStart(*this);
			}
			if (!replayPaused || replaySeekMs) {
				startHeld = false;
				syncTime();
			}
		}
		// the recorded calls at the viewer's speed: as many stepped ones as the time since the
		// last frame (times the game speed) holds; the paused ones and the messages as they come
		const uint32_t now = SDL_GetTicks();
		// a jump forward: the events as fast as they go, 50 ms of them per tick (the viewer's
		// frames go on meanwhile), paused or not
		if (const uint32_t seek = replaySeekMs; seek) {
			while (replay->next < replay->events.size() && replayPlayedMs < seek && SDL_GetTicks() - now < 50)
				replayEvent();
			if (replayPlayedMs >= seek || replay->next >= replay->events.size())
				replaySeekMs = 0;
			syncTime();
			replay->budgetMs = 0;
			replay->lastSDLTime = SDL_GetTicks();
			network();
			return;
		}
		const uint32_t elapsed = replay->lastSDLTime ? std::min(now - replay->lastSDLTime, 100u) : 0u;
		replay->lastSDLTime = now;
		if (!replayPaused)
			replay->budgetMs = std::min(replay->budgetMs + (uint32_t)std::lround(elapsed * timeManager.timeSpeed), 2000u);
		while (!replayPaused && replay->next < replay->events.size()) {
			// at most 50 ms of it per tick: a long pause in the game (thousands of paused steps,
			// no game time, hashes checked) goes by in a few frames, not in one frozen one
			if (SDL_GetTicks() - now >= 50)
				break;
			const Replay::Event& e = replay->events[replay->next];
			if (e.type == 'S' && e.ms > 0 && replay->budgetMs < e.ms)
				break;
			if (e.type == 'S' && e.ms > 0)
				replay->budgetMs -= e.ms;
			replayEvent();
		}
		// the viewer's clock every tick: at a speed the simulation can't keep up with, it runs
		// ahead and a sync a second later puts it back by seconds
		if (!replayPaused)
			syncTime();
		network();
		return;
	}
	// a lockstep game: the turns' steps, not the clock's
	if (lockNet) {
		lockstepTick();
		network();
		return;
	}
	// (a player that left or never reports: checked again, and the time-out)
	checkLoadsDone();
	timeManager.tick();
	// agent control's lockstep: only the steps asked for, whatever the clock
	if (lockstep && timeManager.stepMs) {
		timeManager.pendingMs = 0;
		while (lockstepSteps > 0) {
			startHeld = false; // (the agent's steps start it)
			timeManager.pendingMs = timeManager.stepMs;
			const bool wasPaused = timeManager.paused;
			timeManager.paused = false;
			timeManager.step();
			timeManager.paused = wasPaused;
			simulate();
			lockstepSteps--;
			lockstepDone++;
		}
		network();
		return;
	}
	// a game started paused: no step at all before the player unpauses (holdStart)
	if (startHeld) {
		if (waitingForLoads || timeManager.paused) {
			if (!waitingForLoads && !startShown) {
				startShown = true;
				environment.sendStart(*this);
			}
			network();
			return;
		}
		startHeld = false;
		syncTime();
		printf("Start paused: unpaused, the game starts at game time %.2f\n", (double)timeManager.currentTime);
	}
	// a multiplayer game paused: the time counts against the player who paused (the host's clock)
	if (timeManager.paused && pauseState.owner) {
		const uint32_t now = (uint32_t)SDL_GetTicks();
		if (pauseState.lastTicks)
			pauseElapsed(std::min(now - pauseState.lastTicks, 250u));
		pauseState.lastTicks = now;
	}
	else
		pauseState.lastTicks = 0;
	// the simulation in fixed steps ("simStepMs"), so that it goes the same at any frame rate;
	// while paused (or without steps) once, without moving the clock
	if (timeManager.stepMs == 0 || timeManager.paused)
		simulate();
	else
		while (timeManager.step())
			simulate();
	network();
}

void Server::updatePeasantActivity()
{
	if (!gameSet || !getLevel())
		return;
	const GameSet& gs = *gameSet;
	enum { IDLE, FARMING, WOOD, SHOP, STONE, GOLD, BUILD, COUNT };
	static const char* items[COUNT] = { "Idle Peasant Count", "Number of Farmers", "Wood Chopper Count", "Shop Keeper Count",
		"Stone Miner Count", "Gold Miner Count", "Builder Count" };
	static const char* categories[][2] = { { "Order Farming", nullptr }, { "Order Wood Chopping", nullptr }, { "Order Shop Keeping", nullptr },
		{ "Order Mining", nullptr }, { "Order Gold Mining", nullptr }, { "Order Build", "Order Repair" } };
	int itemIndex[COUNT];
	for (int i = 0; i < COUNT; i++)
		itemIndex[i] = gs.items.names.getIndex(items[i]);
	// order category -> activity
	std::map<int, int> byCategory;
	for (int a = 0; a < COUNT - 1; a++)
		for (const char* name : categories[a])
			if (name)
				if (int c = gs.orderCategories.names.getIndex(name); c >= 0)
					byCategory[c] = a + 1;
	const int isPeasant = gs.items.names.getIndex("I Am A Peasant");
	if (isPeasant < 0)
		return;
	for (const auto& [type, children] : getLevel()->children)
		for (CommonGameObject* c : children) {
			ServerGameObject* player = (ServerGameObject*)c;
			if (player->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER)
				continue;
			int counts[COUNT] = {};
			auto walk = [&](ServerGameObject* obj, auto& self) -> void {
				for (const auto& [t, ch] : obj->children)
					for (CommonGameObject* o : ch) {
						auto* so = (ServerGameObject*)o;
						if (so->deleted)
							continue;
						// (a peasant in for the night or the winter, PeasantLodging, is not idle: the
						// scripts would hand it work or train more)
						if (so->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && so->getItem(isPeasant) > 0.0f
							&& (so->lodging == 0 || so->lodging == 4)) {
							Order* order = so->orderConfig.getCurrentOrder();
							if (!order)
								counts[IDLE]++;
							else if (auto it = byCategory.find(order->blueprint->category); it != byCategory.end())
								counts[it->second]++;
							else if (getenv("WKB_TRACE_ACTIVITY"))
								printf("ACTIVITY player %u peasant %u: order %s (category %d)\n", player->id, so->id,
									gs.orders.getString(order->blueprint->bpid).c_str(), order->blueprint->category);
						}
						self(so, self);
					}
			};
			walk(player, walk);
			// "Number of Farmers" is the scripts' finder of the same name, kept with the AI update
			// (the food support depends on it): not overwritten here
			for (int i = 0; i < COUNT; i++)
				if (i != FARMING && itemIndex[i] >= 0 && player->getItem(itemIndex[i]) != (float)counts[i])
					player->setItem(itemIndex[i], (float)counts[i]);
		}
}

// "profileSim": true prints where the simulation's time goes, every 10 s (per step, in ms)
namespace {
	struct SimProfile {
		double total = 0, sequences = 0, tree = 0, ai = 0, orders = 0, movement = 0, sight = 0;
		// the movement's parts (walking objects): the new position and its height, updatePosition,
		// the speed (and restarting the walk when it changed), the path's next node
		double mvPosition = 0, mvUpdate = 0, mvSpeed = 0, mvController = 0;
		uint64_t movers = 0;
		std::map<std::string, double> byOrder; // orders time per order (with profileSim)
		uint64_t steps = 0, lastPrint = 0, objects = 0;
		// ms. Read twice for every object in every step (orders, movement, sight: 60,000 times a
		// step with 10,000 units): on x86 the processor's time stamp counter, a few ns, its rate
		// measured against the performance counter once (5 ms); QueryPerformanceCounter took 25-30.
		static double now() {
#if defined(_M_X64) || defined(__x86_64__)
			static const double msPerTick = []() {
				const uint64_t q0 = SDL_GetPerformanceCounter(), t0 = __rdtsc();
				const uint64_t wait = SDL_GetPerformanceFrequency() / 200;
				uint64_t q1;
				while ((q1 = SDL_GetPerformanceCounter()) - q0 < wait) {}
				const uint64_t t1 = __rdtsc();
				return (double)(q1 - q0) * 1000.0 / (double)SDL_GetPerformanceFrequency() / (double)std::max<uint64_t>(1, t1 - t0);
			}();
			return (double)__rdtsc() * msPerTick;
#else
			return (double)SDL_GetPerformanceCounter() * 1000.0 / (double)SDL_GetPerformanceFrequency();
#endif
		}
	} g_simProfile;
	struct SimTimer {
		double* into; double start;
		SimTimer(double& d) : into(&d), start(SimProfile::now()) {}
		~SimTimer() { *into += SimProfile::now() - start; }
	};
}

bool g_simProfileQuiet = false;

SimProfileTotals GetSimProfileTotals()
{
	const SimProfile& p = g_simProfile;
	SimProfileTotals t;
	t.total = p.total; t.sequences = p.sequences; t.tree = p.tree; t.ai = p.ai;
	t.orders = p.orders; t.movement = p.movement; t.sight = p.sight;
	t.steps = p.steps; t.objects = p.objects; t.movers = p.movers;
	t.byOrder = p.byOrder;
	t.mvPosition = p.mvPosition; t.mvUpdate = p.mvUpdate; t.mvSpeed = p.mvSpeed; t.mvController = p.mvController;
	return t;
}

void SimParallelFor(size_t n, const std::function<void(size_t)>& f); // MovementController.cpp

int g_simulating = 0;

void Server::simulate()
{
	ZoneScoped;
	struct Simulating { Simulating() { g_simulating++; } ~Simulating() { g_simulating--; } } simulating;
	static const bool profile = g_settings.value("profileSim", false);
	// with profileSim, a step over 50 ms printed with its parts (a step that long loses game
	// time: the server catches up 10 steps at most)
	struct SpikeReport {
		struct Parts { double sequences, tree, ai, orders, movement, sight; uint64_t steps; };
		bool on; double start; Parts before; double pathBefore, planBefore, luaBefore; float time;
		~SpikeReport() {
			extern double g_pathfindingMs, g_aiPlanMs, g_aiLuaMs;
			const double took = SimProfile::now() - start;
			const SimProfile& p = g_simProfile;
			if (on && took > 50.0 && p.steps > before.steps)
				printf("SIMSPIKE t=%.2f %.1f ms: sequences %.1f, object tree %.1f (AI %.1f: plans %.1f, Lua %.1f), orders %.1f (pathfinding %.1f), movement %.1f, sight %.1f\n",
					time, took, p.sequences - before.sequences, p.tree - before.tree - (p.ai - before.ai), p.ai - before.ai, g_aiPlanMs - planBefore, g_aiLuaMs - luaBefore,
					p.orders - before.orders, g_pathfindingMs - pathBefore, p.movement - before.movement, p.sight - before.sight);
		}
	};
	extern double g_pathfindingMs, g_aiPlanMs, g_aiLuaMs;
	const SimProfile& sp = g_simProfile;
	SpikeReport spike{ profile, SimProfile::now(), { sp.sequences, sp.tree, sp.ai, sp.orders, sp.movement, sp.sight, sp.steps },
		g_pathfindingMs, g_aiPlanMs, g_aiLuaMs, timeManager.currentTime };
	SimTimer totalTimer(g_simProfile.total);
	g_simProfile.steps++;
	simStepIndex++;
	if (gameStart < 0.0f)
		gameStart = timeManager.currentTime;
	g_simSteps++;
	// the objects removed since the last step (the level's setup, a command between steps) gone
	// before this one, however the step is driven: a network tick frees them too, but whether one
	// ran first depended on the timing (a replay's first step began with an object its setup had
	// removed, which a lockstep guest's had freed: the hashes differed at step 0)
	freeDeletedObjects();
	g_simPhase = "sequences";
	// a write that failed (a full disk) ends the recording, the game goes on
	if (recording && recording->file && ferror(recording->file))
		stopRecording();
	if (recording && recording->file) {
		// the state as this step starts, every stateHashEvery steps (a replay checks it at the
		// same place: after the events before this step)
		if (stateHashEvery && recording->steps % stateHashEvery == 0) {
			recording->flushRun();
			const uint64_t hash = stateHash();
			fputc('H', recording->file);
			fwrite(&recording->steps, 4, 1, recording->file);
			fwrite(&hash, 8, 1, recording->file);
		}
		// on the disk every 5 s of the game: a game that ends without stopping the recording (the
		// program killed, a crash) keeps all but its last seconds (the events end at a whole one)
		// (a failed one ends the recording at the next step)
		if (recording->steps % 250 == 0)
			recording->flush();
		recording->steps++;
		const uint32_t ms = timeManager.psCurrentTime - recording->lastTime;
		recording->lastTime = timeManager.psCurrentTime;
		if (recording->runCount && (ms != recording->runMs || timeManager.paused != recording->runPaused))
			recording->flushRun();
		recording->runMs = ms;
		recording->runPaused = timeManager.paused;
		recording->runCount++;
	}
	// the commands that waited for this step (issueCommand)
	g_simPhase = "commands";
	runPendingCommands();
	g_simPhase = "sequences";
	// once a game second (while paused, every 30 steps: the clock stands)
	if (timeManager.currentTime >= nextPeasantActivityUpdate || (timeManager.paused && simStepIndex % 30 == 0)) {
		nextPeasantActivityUpdate = timeManager.currentTime + 1.0f;
		updatePeasantActivity();
	}
	// wkbai's day and night, seasons and weather: once a game second, only when a setting is on
	// (else once, for the game's sky); the wind (Wind.h) also alone
	if (environment.enabled() || environment.windOn() || environment.tidesOn() ? !timeManager.paused : environment.skyToSend())
		environment.update(*this);
	else if (timeManager.paused)
		environment.sendPending(*this);
	// wkbai's unit history: the hero threshold once the game runs
	unitHistory.update(*this);
	if (profile && !g_simProfileQuiet && SDL_GetTicks() - g_simProfile.lastPrint >= 10000) {
		auto& p = g_simProfile;
		if (p.lastPrint)
			printf("SIMPROFILE t=%.0f steps %llu, per step ms: total %.2f, sequences %.2f, object tree %.2f (AI %.2f), orders %.2f, movement %.2f, sight %.2f; %llu objects processed per step\n",
				timeManager.currentTime, (unsigned long long)p.steps, p.total / p.steps, p.sequences / p.steps, (p.tree - p.ai) / p.steps, p.ai / p.steps,
				p.orders / p.steps, p.movement / p.steps, p.sight / p.steps, (unsigned long long)(p.objects / p.steps));
		if (p.lastPrint)
			printf("SIMPROFILE   movement %.0f walking per step, ms per step: position %.2f, updatePosition %.2f, speed %.2f, path nodes %.2f\n",
				(double)p.movers / p.steps, p.mvPosition / p.steps, p.mvUpdate / p.steps, p.mvSpeed / p.steps, p.mvController / p.steps);
		extern double g_pathfindingMs;
		extern uint64_t g_pathfindingSearches;
		extern uint64_t g_pathBatchRequests, g_pathBatchSearches, g_pathPoolRuns;
		static uint64_t lastRequests = 0, lastSearches = 0, lastPoolRuns = 0;
		if (p.lastPrint)
			printf("SIMPROFILE   pathfinding %.2f ms per step, %llu requests, %.2f ms per request; end of step: %llu requests, %llu searches, %llu parts on the threads\n", g_pathfindingMs / p.steps,
				(unsigned long long)g_pathfindingSearches, g_pathfindingSearches ? g_pathfindingMs / g_pathfindingSearches : 0.0,
				(unsigned long long)(g_pathBatchRequests - lastRequests), (unsigned long long)(g_pathBatchSearches - lastSearches), (unsigned long long)(g_pathPoolRuns - lastPoolRuns));
		lastRequests = g_pathBatchRequests;
		lastSearches = g_pathBatchSearches;
		lastPoolRuns = g_pathPoolRuns;
		if (p.lastPrint) {
			std::vector<std::pair<double, std::string>> top;
			for (const auto& [name, ms] : p.byOrder)
				top.emplace_back(ms, name);
			std::sort(top.rbegin(), top.rend());
			std::string line;
			for (size_t i = 0; i < top.size() && i < 5; i++)
				line += " " + top[i].second + " " + std::to_string(top[i].first / p.steps).substr(0, 5);
			printf("SIMPROFILE   orders, ms per step:%s\n", line.c_str());
		}
		extern uint64_t g_astarSearches, g_astarTiles, g_sightCalls, g_sightCandidates, g_sightInRange, g_sightChanged, g_fieldPaths, g_fieldBuilds, g_unreachableGoals;
		if (p.lastPrint)
			printf("SIMPROFILE   group fields %llu made, %llu paths from them; %llu goals no search could reach\n",
				(unsigned long long)g_fieldBuilds, (unsigned long long)g_fieldPaths, (unsigned long long)g_unreachableGoals);
		g_fieldPaths = g_fieldBuilds = g_unreachableGoals = 0;
		extern double g_astarMs;
		if (p.lastPrint)
			printf("SIMPROFILE   astar %.2f ms per step, %.2f searches per step, %.0f tiles per search, %.3f ms per search; sight %.1f viewers (%.1f saw a change), %.0f candidates, %.0f in range per step\n",
				g_astarMs / p.steps, (double)g_astarSearches / p.steps, g_astarSearches ? (double)g_astarTiles / g_astarSearches : 0.0, g_astarSearches ? g_astarMs / g_astarSearches : 0.0,
				(double)g_sightCalls / p.steps, (double)g_sightChanged / p.steps, (double)g_sightCandidates / p.steps, (double)g_sightInRange / p.steps);
		extern double g_sightScanMs, g_sightSortMs, g_sightEventMs;
		if (p.lastPrint)
			printf("SIMPROFILE   sight ms per step: scan %.2f, sort %.2f, events %.2f\n", g_sightScanMs / p.steps, g_sightSortMs / p.steps, g_sightEventMs / p.steps);
		g_sightScanMs = g_sightSortMs = g_sightEventMs = 0.0;
		g_astarSearches = g_astarTiles = g_sightCalls = g_sightCandidates = g_sightInRange = g_sightChanged = 0;
		g_astarMs = 0.0;
		extern uint64_t g_nnTiles, g_nnObjects;
		extern double g_aiPlanMs, g_aiLuaMs, g_aiLuaMaxMs, g_aiWorkMs, g_aiCommissionMs;
		if (p.lastPrint)
			printf("SIMPROFILE   AI plans %.2f ms, Lua AIs %.2f ms (longest think %.1f ms), work orders %.2f ms, commissions %.2f ms per step; searches %.0f tiles, %.0f objects per step\n",
				g_aiPlanMs / p.steps, g_aiLuaMs / p.steps, g_aiLuaMaxMs, g_aiWorkMs / p.steps, g_aiCommissionMs / p.steps, (double)g_nnTiles / p.steps, (double)g_nnObjects / p.steps);
		g_nnTiles = g_nnObjects = 0;
		if (p.lastPrint && aiMinistries)
			printf("SIMPROFILE   ministries %s\n", Ministry::Ministries::profileText(p.steps).c_str());
		g_aiPlanMs = g_aiLuaMs = g_aiLuaMaxMs = g_aiWorkMs = g_aiCommissionMs = 0.0;
		g_pathfindingMs = 0.0;
		g_pathfindingSearches = 0;
		p = SimProfile();
		p.lastPrint = SDL_GetTicks();
	}
	if (static const char* dumpDir = getenv("WKB_PATHDUMP"); dumpDir) {
		static bool dumped = false;
		static const float from = getenv("WKB_PATHDUMP_FROM") ? (float)atof(getenv("WKB_PATHDUMP_FROM")) : 0.0f;
		if (!dumped && timeManager.currentTime >= from) {
			dumped = true;
			if (FILE* f = fopen((std::string(dumpDir) + "/viewers.txt").c_str(), "w")) {
				for (auto& [id, cobj] : idmap) {
					ServerGameObject* o = (ServerGameObject*)cobj;
					const int cls = o->blueprint->bpClass;
					if ((cls != Tags::GAMEOBJCLASS_CHARACTER && cls != Tags::GAMEOBJCLASS_BUILDING) || !o->getPlayer()) continue;
					fprintf(f, "%u %u %d %.2f %.2f %.2f %.3f %d\n", id, o->getPlayer()->id, cls == Tags::GAMEOBJCLASS_BUILDING ? 1 : 0, o->position.x, o->position.y, o->position.z,
						o->getItem(Tags::PDITEM_ACTUAL_SIGHT_RANGE), o->blueprint->receiveSightRangeEvents ? 1 : 0);
				}
				fclose(f);
			}
		}
	}
	std::optional<SimTimer> seqTimer(std::in_place, g_simProfile.sequences);
	auto it = delayedSequences.begin();
	for (; it != delayedSequences.end(); it++) {
		if (it->first > timeManager.currentTime) {
			break;
		}
		DelayedSequence &ds = it->second;
		for (SrvGORef &obj : ds.selfs) {
			if (obj) {
				SrvScriptContext ctx(this, obj);
				ds.actionSequence->run(&ctx);
			}
		}
	}
	delayedSequences.erase(delayedSequences.begin(), it);

	for (size_t i = 0; i < overPeriodSequences.size(); i++) {
		OverPeriodSequence& ops = overPeriodSequences[i];
		int predictedExec = static_cast<int>((timeManager.currentTime - ops.startTime) * ops.numTotalExecutions / ops.period);
		if (predictedExec > ops.numTotalExecutions) predictedExec = ops.numTotalExecutions;
		SrvScriptContext ctx(this);
		auto _ = ctx.change(ctx.sequenceExecutor, ops.executor);
		for (; ops.numExecutionsDone < predictedExec; ops.numExecutionsDone++) {
			if (ServerGameObject* obj = ops.remainingObjects.back().get()) {
				auto _2 = ctx.changeSelf(obj);
				ops.actionSequence->run(&ctx);
			}
			ops.remainingObjects.pop_back();
		}
		if (ops.numExecutionsDone >= ops.numTotalExecutions) {
			std::swap(ops, overPeriodSequences.back());
			overPeriodSequences.pop_back();
			i--;
		}
	}
	for (size_t i = 0; i < repeatOverPeriodSequences.size(); i++) {
		OverPeriodSequence& ops = repeatOverPeriodSequences[i];
		int predictedExec = static_cast<int>((timeManager.currentTime - ops.startTime) * ops.numTotalExecutions / ops.period);
		if (predictedExec > ops.numTotalExecutions) predictedExec = ops.numTotalExecutions;
		SrvScriptContext ctx(this);
		auto _ = ctx.change(ctx.sequenceExecutor, ops.executor);
		for (; ops.numExecutionsDone < predictedExec; ops.numExecutionsDone++) {
			for (auto& ref : ops.remainingObjects) {
				if (ServerGameObject* obj = ref.get()) {
					auto _2 = ctx.changeSelf(obj);
					ops.actionSequence->run(&ctx);
				}
			}
		}
		if (ops.numExecutionsDone >= ops.numTotalExecutions) {
			std::swap(ops, repeatOverPeriodSequences.back());
			repeatOverPeriodSequences.pop_back();
			i--;
		}
	}

	static std::vector<SrvGORef> toprocess;
	toprocess.clear();
	const auto processObjOrders = [this](ServerGameObject *obj, auto &func) -> void {
		if (obj->disableCount > 0)
			return;
		// moving without an order too: formation members walking to their places
		// (and a character set to attack at will: its look for enemies once a second, wakeAggressiveIdle)
		static uint64_t aggressiveOf = 0; // (the serial: another game set can be made at the same address)
		static int aggressiveItem = -1;
		if (aggressiveOf != gameSet->serial) {
			aggressiveOf = gameSet->serial;
			aggressiveItem = gameSet->items.names.getIndex("Become Aggressive");
		}
		if (!obj->orderConfig.orders.empty() || obj->blueprint->receiveSightRangeEvents || obj->blueprint->removeWhenNotReferenced
			|| obj->movement.isMoving()
			|| (aggressiveItem >= 0 && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && obj->getItem(aggressiveItem) > 0.0f))
			toprocess.emplace_back(obj);
		if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_ARMY) {
			Vector3 avg(0,0,0);
			size_t cnt = 0;
			for (auto& childtype : obj->children) {
				for (CommonGameObject* child : childtype.second) {
					avg += ((ServerGameObject*)child)->position;
					cnt += 1;
				}
			}
			if (cnt > 0u) {
				avg /= (float)cnt;
				obj->updatePosition(avg, false);
			}
		}
		// a player's AI and farmer count every 10th step (5 times a second), the players on
		// different steps: every step took 3 ms with 8 AI players
		if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && (simStepIndex + obj->id) % 10 == 0) {
			SimTimer aiTimer(g_simProfile.ai);
			g_simPhase = "AI"; g_simPhaseObject = obj->id;
			// (a finished player's AI is gone, as in WKB.exe: Server::playerFinished)
			if (!(obj->flags & ServerGameObject::fPlayerTerminated))
				obj->aiController.update();
			g_simPhase = "object tree";
			// Update "Number of Farmers" item (important for Food Consumption to work properly)
			static const std::string numFarmersName = "Number of Farmers";
			int numFarmersFinder = gameSet->objectFinderDefinitions.names.getIndex(numFarmersName);
			if (numFarmersFinder != -1) {
				SrvScriptContext ctx(this, obj);
				// (with the farmers in for the night or the winter, PeasantLodging: their support goes on)
				obj->setItem(Tags::PDITEM_NUMBER_OF_FARMERS, (float)(gameSet->objectFinderDefinitions[numFarmersFinder]->eval(&ctx).size()
					+ environment.lodging.farmersOf(obj->id)));
			}
		}
		if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
			obj->formationController.update();
		}
		for (auto &childtype : obj->children) {
			for (CommonGameObject* child : childtype.second)
				func((ServerGameObject*)child, func);
		}
	};
	seqTimer.reset();
	if (getLevel()) {
		SimTimer treeTimer(g_simProfile.tree);
		processObjOrders(getLevel(), processObjOrders);
	}
	// formations left with too few members, disbanded now that the tree isn't being walked
	FormationController::flushDisbands();
	// wkbai's: once a game second, a "Victims" or "Original Victim" its holder's soldiers can't
	// get within reach of is dropped (gameset/actions.cpp registers no new ones; these are from
	// before, a game saved with them: three Formation Armies of the AI play test's PERFORMANCE3
	// save stood in their attack on a hilltop scout, their formations in "Wait", for good)
	if (getLevel() && (int)timeManager.currentTime != (int)timeManager.previousTime) {
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static int victims = -1, original = -1;
		if (of != gameSet->serial) {
			of = gameSet->serial;
			victims = gameSet->associations.names.getIndex("Victims");
			original = gameSet->associations.names.getIndex("Original Victim");
		}
		extern bool ArmyCannotReach(ServerGameObject* army, ServerGameObject* target);
		for (const auto& [id, co] : idmap) {
			ServerGameObject* o = (ServerGameObject*)co;
			if (!o || o->deleted || o->associates.empty())
				continue;
			for (int cat : { victims, original }) {
				auto it = cat >= 0 ? o->associates.find(cat) : o->associates.end();
				if (it == o->associates.end())
					continue;
				std::vector<ServerGameObject*> drop;
				for (const SrvGORef& r : it->second)
					if (ServerGameObject* t = r.get(); t && ArmyCannotReach(o, t))
						drop.push_back(t);
				for (ServerGameObject* t : drop)
					o->dissociateObject(cat, t);
			}
		}
	}
	// the ministry AI: its departments due at this step, the players by id (not in the object
	// tree's order, which a loaded game has in the save's order)
	if (aiMinistries && getLevel()) {
		SimTimer aiTimer(g_simProfile.ai);
		g_simPhase = "ministries";
		ministries.update(*this);
	}
	g_simProfile.objects += toprocess.size();
	// The sight scan as WKB.exe's (0x566c10): every object about once a second, round-robin, the
	// objects spread evenly over the steps (here by a phase from the id: scanned when the second
	// counted from its phase turns over)
	// (the first step: as if a step had gone before it, so the objects whose turn it is, not all
	// of them at once: 10,000 units scanned in one step took 3-10 s)
	const double sightNow = timeManager.currentTime, sightBefore = sightScanTime < 0.0 ? sightNow - std::max(0.001, (double)timeManager.stepMs / 1000.0) : sightScanTime;
	sightScanTime = sightNow;
	// the intensity maps once a second too
	if (std::floor(sightNow) != std::floor(sightBefore))
		intensityMaps.update(this);
	auto sightDue = [&](uint32_t id) {
		const double phase = std::fmod((double)id * 0.6180339887498949, 1.0);
		return std::floor(sightNow + phase) != std::floor(sightBefore + phase);
	};
	for (const SrvGORef& ref : toprocess) {
		ServerGameObject* obj = ref.get();
		if (!obj) continue;
		if (profile) {
			Order* current = obj->orderConfig.getCurrentOrder();
			const std::string name = current ? gameSet->orders.getString(current->blueprint->bpid) : std::string("(none)");
			const double start = SimProfile::now();
			g_simPhase = "orders"; g_simPhaseObject = obj->id;
			obj->orderConfig.process();
			const double took = SimProfile::now() - start;
			g_simProfile.orders += took;
			g_simProfile.byOrder[name] += took;
		}
		else {
			SimTimer ordersTimer(g_simProfile.orders);
			g_simPhase = "orders"; g_simPhaseObject = obj->id;
			obj->orderConfig.process();
		}
		g_simPhase = "movement";
		if (!ref) continue;
		std::optional<SimTimer> moveTimer(std::in_place, g_simProfile.movement);
		const bool isFormation = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION;
		if (obj->movement.isMoving() && isFormation && obj->formationController.steer(obj->movement.getDirection(), timeManager.elapsedTime)) {
			// a formation setting off the other way waits where it is while its members form up
			// facing along its path: its walk starts again from here every step
			obj->movement.startMovement(obj->position, obj->movement.getDestination(), timeManager.currentTime, obj->currentSpeed);
		}
		else if (obj->movement.isMoving()) {
			if (isFormation && obj->formationController.takeReleased())
				obj->startMovement(obj->movement.getDestination());
			// (with profileSim, the parts' times: SIMPROFILE   movement)
			double t0 = profile ? SimProfile::now() : 0.0, t1 = 0.0, t2 = 0.0, t3 = 0.0;
			auto newpos = obj->movement.getNewPosition(timeManager.currentTime);
			newpos.y = terrain->getHeightEx(obj->position.x, obj->position.z, obj->blueprint->canWalkOnWater());
			if (profile) t1 = SimProfile::now();
			obj->updatePosition(newpos, true);
			if (!ref) continue;
			if (profile) t2 = SimProfile::now();
			// facing the way it walks; a formation turns there at its own rate (steer, above)
			if (!isFormation) {
				Vector3 dir = obj->movement.getDirection();
				obj->orientation.y = dm::atan2(dir.x, -dir.z);
			}
			// The speed is set once per leg, as WKB.exe's (0x547800 when a leg starts; items and the
			// ground under the unit count from the next one). Only a formation and its members go on
			// at a new speed at once: the formation's pace keeps them in their places.
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION
				|| (obj->parent && obj->parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)) {
				float speed = obj->computeSpeed();
				if (speed != obj->currentSpeed)
					obj->startMovement(obj->movement.getDestination());
			}
			if (profile) t3 = SimProfile::now();
			// pf
			obj->movementController.updateMovement();
			if (profile) {
				const double t4 = SimProfile::now();
				g_simProfile.mvPosition += t1 - t0;
				g_simProfile.mvUpdate += t2 - t1;
				g_simProfile.mvSpeed += t3 - t2;
				g_simProfile.mvController += t4 - t3;
				g_simProfile.movers++;
			}
		}
		else if (obj->trajectory.isMoving()) {
			obj->updatePosition(obj->trajectory.getPosition(timeManager.currentTime));
			obj->orientation = obj->trajectory.getRotationAngles(timeManager.currentTime);
		}
		moveTimer.reset();
		// sight range events once a second (above)
		if (obj->blueprint->receiveSightRangeEvents && sightDue(obj->id)) {
			// ("parallelSight": scanned after the loop, below)
			if (parallelSight)
				sightQueue.push_back(ref);
			else {
				SimTimer sightTimer(g_simProfile.sight);
				g_simPhase = "sight"; g_simPhaseObject = obj->id;
				obj->lookForSightRangeEvents();
				if (!ref) continue;
				obj->wakeAggressiveIdle();
				if (!ref) continue;
			}
		}
		// (a character without sight events, a Spearman: its attack at will once a second too)
		else if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && sightDue(obj->id)) {
			obj->wakeAggressiveIdle();
			if (!ref) continue;
		}
		if (obj->blueprint->removeWhenNotReferenced)
			obj->removeIfNotReferenced();
	}
	// "parallelSight" (wkconfig.json, off by default): the sight scans due this step after every
	// object has moved, all from where the objects stand at the end of the loop, on the worker
	// threads (the range's scripts first, here), then their events here in the loop's order. Not
	// as the scans one by one in the loop, each seeing the objects before it moved and those
	// after it not yet: another game (the same on every computer and with any thread count).
	if (parallelSight && !sightQueue.empty()) {
		SimTimer sightTimer(g_simProfile.sight);
		g_simPhase = "sight";
		const size_t n = sightQueue.size();
		std::vector<float> ranges(n, 0.0f);
		std::vector<ServerGameObject*> viewers(n, nullptr);
		for (size_t i = 0; i < n; i++)
			if (ServerGameObject* v = sightQueue[i].get()) {
				viewers[i] = v;
				ranges[i] = v->sightRange();
			}
		static std::vector<ServerGameObject::SightScan> scans;
		if (scans.size() < n)
			scans.resize(n);
		SimParallelFor(n, [&](size_t i) {
			if (viewers[i] && ranges[i] > 0.0f) {
				scans[i].candidates = 0;
				viewers[i]->sightScan(ranges[i], scans[i]);
			}
		});
		for (size_t i = 0; i < n; i++) {
			// (gone meanwhile: an earlier one's event)
			if (!viewers[i] || ranges[i] <= 0.0f || !sightQueue[i])
				continue;
			g_sightCalls++;
			g_simPhaseObject = viewers[i]->id;
			viewers[i]->sightEvents(scans[i]);
			if (!sightQueue[i]) continue;
			viewers[i]->wakeAggressiveIdle();
		}
		sightQueue.clear();
	}
	// the step's path searches, on worker threads, their paths applied in the order asked for
	{
		SimTimer ordersTimer(g_simProfile.orders);
		g_simPhase = "path searches";
		MovementController::runPathSearches();
	}
	g_simPhase = "delete";
	freeDeletedObjects();
	g_simPhase = "between steps";
}

void Server::issueCommand(int command, uint32_t object, int mode, uint32_t target, const Vector3& destination, const Vector3& faceTo)
{
	if (command < 0 || (size_t)command >= gameSet->commands.size())
		return;
	if (!pendingCommands.empty() || !commandMayStart()) {
		pendingCommands.push_back({ command, object, target, mode, destination, faceTo });
		return;
	}
	runCommand(command, object, target, mode, destination, faceTo);
}

void Server::runCommand(int command, uint32_t object, uint32_t target, int mode, const Vector3& destination, const Vector3& faceTo)
{
	extern uint64_t g_scriptWork;
	const uint64_t work = g_scriptWork;
	commandsThisStep++;
	commandsRun++;
	// (a unit gone meanwhile, or none such: a changed client's or a damaged recording's id. The
	// commands' scripts take their object as there (a "controller" finder of none crashed); every
	// peer skips it alike)
	if (ServerGameObject* self = findObject(object))
		gameSet->commands[command].execute(self, findObject(target), mode, destination, faceTo);
	commandWorkThisStep += g_scriptWork - work;
	commandWorkTotal += g_scriptWork - work;
}

void Server::runPendingCommands()
{
	commandsThisStep = 0;
	commandWorkThisStep = 0;
	while (!pendingCommands.empty() && commandMayStart()) {
		const PendingCommand c = pendingCommands.front();
		pendingCommands.pop_front();
		runCommand(c.command, c.object, c.target, c.mode, c.destination, c.faceTo);
	}
}

void Server::network()
{
	serveMaps();
	time_t curtime = time(NULL);
	if (curtime - lastSync >= 1) {
		lastSync = curtime;
		syncTime();
	}

	int clientIndex = -1;
	for (NetLink *cli : clientLinks) {
		++clientIndex;
		int pcnt = 20;
		while (cli->available() && (pcnt--)) { // DDoS !!!
			NetPacket packet = cli->receive();
			const uint8_t type = packet.data.empty() ? 0 : (uint8_t)packet.data[0];
			// a replay takes no orders from its viewer: only the joining, the loading stages and
			// the pause and speed, which steer the playback
			if (replay) {
				if (type == NETSRVMSG_PAUSE) {
					replayPaused = packet.data.size() > 1 && packet.data[1] != 0;
					syncTime();
					continue;
				}
				if (type == NETSRVMSG_CHANGE_GAME_SPEED) {
					handlePacket(clientIndex, packet.data);
					continue;
				}
				if (type != NETSRVMSG_HELLO && type != NETSRVMSG_LOADING_STAGE)
					continue;
			}
			if (!acceptsMessage(clientIndex, type))
				continue;
			// (a lockstep guest's goes on to the host, which counts it)
			if (type == NETSRVMSG_TEST && !(lockNet && !lockNet->host) && !chatAllowed(clientIndex, packet.data))
				continue;
			if (IsLocalMessage(type)) {
				handlePacket(clientIndex, packet.data);
				continue;
			}
			// a lockstep game: for a turn (the host's own client's, a guest's before it has the game)
			if (lockNet) {
				if (lockNet->host) {
					uint32_t peer = 0;
					for (const LockNet::Peer& p : lockNet->peers)
						if (p.link == cli)
							peer = p.id;
					if (!lockNet->stopped)
						lockNet->pending.push_back({ peer, 0, packet.data });
				}
				else if (lockNet->hostLink && !lockNet->stopped)
					lockNet->hostLink->send(NetPacket(std::string(1, (char)NETSRVMSG_LOCKSTEP) + "C" + packet.data));
				continue;
			}
			applyClientMessage(clientIndex, packet.data);
		}
	}

	freeDeletedObjects();

	++g_diag_serverTicks;
}

bool Server::IsLocalMessage(uint8_t type)
{
	return type == NETSRVMSG_HELLO || type == NETSRVMSG_LOBBY_HELLO || type == NETSRVMSG_LOBBY_REQUEST || type == NETSRVMSG_LOADING_STAGE
		|| type == NETSRVMSG_MOD_MANIFEST || type == NETSRVMSG_BUILD_ANSWER || type == NETSRVMSG_LOCKSTEP || type == NETSRVMSG_MAP_STATE;
}

bool Server::spectatorInGame(int clientIndex) const
{
	return clientIndex > 0 && gameSet && getLevel() && (size_t)clientIndex < clientInfos.size() && clientInfos[clientIndex].spectator;
}

// The spectators' own chat: the host passes a spectator's line to every spectator (the sender's
// own screen too) and to nobody else. In lockstep it never goes into a turn: no player's computer
// gets it, no recording keeps it; the host sends it to each spectator's computer ('X'), whose
// server shows it on its own screen. (The one place it is relayed: a spectator server could take
// this over.)
void Server::spectatorChat(const std::string& text)
{
	int sent = 0;
	for (size_t i = 1; i < clientLinks.size() && i < clientInfos.size(); i++)
		if (clientInfos[i].spectator && (!lockNet || lockNet->host)) {
			tellClient((int)i, text);
			sent++;
		}
	printf("Multiplayer: spectators' chat (to %d): %s\n", sent, text.c_str());
}

void Server::tellClient(int clientIndex, const std::string& text)
{
	if (clientIndex < 0 || (size_t)clientIndex >= clientLinks.size())
		return;
	if (lockNet && lockNet->host && clientIndex > 0) {
		// (a client's peer by its index: the host's client links of begun peers are null ones; one
		// not begun yet, as the host's own client, has its link)
		const uint32_t peer = (size_t)clientIndex < lockNet->applied.size() ? lockNet->applied[clientIndex] : 0;
		for (const LockNet::Peer& p : lockNet->peers)
			if (peer && p.id == peer && p.link && p.begun && !p.gone) {
				p.link->send(NetPacket(std::string(1, (char)NETCLIMSG_LOCKSTEP) + "X" + text));
				return;
			}
	}
	NetPacketWriter echo(NETCLIMSG_TEST);
	echo.writeStringZ(text);
	sendToClient(clientIndex, echo);
}

bool Server::chatAllowed(int clientIndex, const std::string& data)
{
	if (clientIndex < 0 || (size_t)clientIndex >= clientInfos.size() || data.size() < 2)
		return true;
	// (the host's script lines, "!<action>": tests, the debugger)
	if (clientIndex == 0 && data[1] == '!')
		return true;
	ClientInfo& info = clientInfos[clientIndex];
	const uint64_t now = SDL_GetTicks(); // det: the host's intake, before a turn (all play what it took)
	if (info.chatCountedAt)
		info.chatLines = std::min(5.0f, info.chatLines + (float)(now - info.chatCountedAt) / 1000.0f);
	info.chatCountedAt = now;
	if (info.chatLines >= 1.0f) {
		info.chatLines -= 1.0f;
		return true;
	}
	printf("Multiplayer: client %d's chat line dropped (too many at once)\n", clientIndex);
	tellClient(clientIndex, "(Too many lines at once: wait a moment.)");
	return false;
}

bool Server::acceptsMessage(int clientIndex, uint8_t type) const
{
	// in a running game, a guest with no player (a spectator, one choosing its place, one
	// turned away) only joins, talks and reports its loading
	const bool joiningOrTalking = type == NETSRVMSG_HELLO || type == NETSRVMSG_LOBBY_HELLO || type == NETSRVMSG_LOBBY_REQUEST
		|| type == NETSRVMSG_LOADING_STAGE || type == NETSRVMSG_TEST || type == NETSRVMSG_TAKE_SEAT
		|| type == NETSRVMSG_MOD_MANIFEST || type == NETSRVMSG_BUILD_ANSWER || type == NETSRVMSG_AGENT_STATE || type == NETSRVMSG_MAP_STATE;
	if (clientIndex < 0 || (size_t)clientIndex >= clientPlayerObjects.size())
		return false;
	if (clientIndex > 0 && gameSet && getLevel() && !clientPlayerObjects[clientIndex] && !joiningOrTalking)
		return false;
	if (clientIndex > 0 && (size_t)clientIndex < clientInfos.size() && clientInfos[clientIndex].refused)
		return false;
	// while the players load, nobody plays (the host neither): joining, talking and the loads
	// (a single-player game: no one to get a head start on, its messages taken, the clock stands)
	if (waitingForLoads && !joiningOrTalking && clientLinks.size() > 1)
		return false;
	return true;
}

// A place from a client's message (a move's destination and the point to face, a building's
// place, a patrol point, a rally point): a click on the map, so finite and on its terrain (its
// edge included, 50 m more; (-1, 0, 0) is the client's "face nowhere"). A NaN, an infinity or
// 1e30 from a changed client went into the pathfinding and the tiles' indices ((int)NaN) on every
// peer at once. Every peer decides it alike: the same message, the same map.
bool Server::clientPlaceOk(const Vector3& v) const
{
	if (!std::isfinite(v.x) || !std::isfinite(v.y) || !std::isfinite(v.z) || std::fabs(v.y) > 100000.0f)
		return false;
	if (!terrain)
		return std::fabs(v.x) < 100000.0f && std::fabs(v.z) < 100000.0f;
	const float lo = -5.0f * terrain->edge - 50.0f;
	const float hiX = 5.0f * (terrain->width - terrain->edge) + 50.0f, hiZ = 5.0f * (terrain->height - terrain->edge) + 50.0f;
	return v.x >= lo && v.z >= lo && v.x <= hiX && v.z <= hiZ;
}

// A guest's orders reach only its own player's objects (the interface offers no others; a changed
// client or a guest in the developer mode sent any, an opponent's units ordered or deleted): an
// object of another player, or of none, is refused; one gone meanwhile is left to the handler (as
// before). The host (client 0: its debugger and cheat windows, single player) is not limited.
bool Server::clientControls(int clientIndex, uint32_t objectId)
{
	if (clientIndex <= 0)
		return true;
	ServerGameObject* obj = findObject(objectId);
	if (!obj)
		return true;
	ServerGameObject* me = (size_t)clientIndex < clientPlayerObjects.size() ? clientPlayerObjects[clientIndex].get() : nullptr;
	return me && obj->getPlayer() == me;
}

bool Server::multiplayerGame() const
{
	if (lockNet)
		return true;
	for (size_t i = 1; i < clientPlayerObjects.size(); i++)
		if (clientPlayerObjects[i])
			return true;
	return false;
}

bool Server::clientMessageRefused(int clientIndex, const std::string& data)
{
	const uint8_t type = data.empty() ? 0 : (uint8_t)data[0];
	if (replay || (type != NETSRVMSG_PAUSE && type != NETSRVMSG_CHANGE_GAME_SPEED) || !getLevel() || !multiplayerGame())
		return false;
	if (type == NETSRVMSG_CHANGE_GAME_SPEED)
		return true;
	// going on: anyone, any time
	if (data.size() < 2 || data[1] == 0)
		return false;
	ServerGameObject* player = (size_t)clientIndex < clientPlayerObjects.size() ? clientPlayerObjects[clientIndex].get() : nullptr;
	if (!player || timeManager.paused)
		return true;
	pauseWindowCheck();
	return pauseLeftMs(player->id) == 0;
}

void Server::pauseWindowCheck()
{
	const uint32_t window = timeManager.psCurrentTime / pauseWindowMs();
	if (window != pauseState.window) {
		pauseState.window = window;
		pauseState.usedMs.clear();
	}
}

uint32_t Server::pauseLeftMs(uint32_t playerId) const
{
	const auto it = pauseState.usedMs.find(playerId);
	const uint32_t used = it != pauseState.usedMs.end() ? it->second : 0;
	return used < pauseAllowanceMs() ? pauseAllowanceMs() - used : 0;
}

void Server::pauseElapsed(uint32_t ms)
{
	if (replay || !timeManager.paused || !pauseState.owner || !multiplayerGame())
		return;
	pauseWindowCheck();
	const uint32_t owner = pauseState.owner;
	uint32_t& used = pauseState.usedMs[owner];
	used = std::min(used + ms, pauseAllowanceMs());
	if (used < pauseAllowanceMs())
		return;
	// used up: the game goes on, as if the host had pressed the key (recorded, so a replay goes
	// on there too; a lockstep game's every computer at this step)
	printf("Multiplayer: player %u's pause time is used up (%d minutes in %d), the game goes on\n", owner, pauseMinutes, pauseWindowMinutes);
	pauseEnd(owner, "'s pause time is used up (" + std::to_string(pauseMinutes) + " min in every " + std::to_string(pauseWindowMinutes) + "): the game goes on");
}

void Server::pauseEnd(uint32_t owner, const std::string& why)
{
	pauseState.owner = 0;
	NetPacketWriter msg(NETSRVMSG_PAUSE);
	msg.writeUint8(0);
	applyClientMessage(0, std::string((const char*)msg.data, msg.size()));
	// (in lockstep every computer's server says it to its own screen, at the same step)
	const ServerGameObject* player = findObject(owner);
	NetPacketWriter chat(NETCLIMSG_TEST);
	chat.writeStringZ((player && !player->name.empty() ? player->name.substr(0, 150) : "A player") + why);
	sendToAll(chat);
}

void Server::applyClientMessage(int clientIndex, const std::string& data)
{
	const uint8_t type = data.empty() ? 0 : (uint8_t)data[0];
	// (refused ones are neither recorded nor played)
	if (clientMessageRefused(clientIndex, data))
		return;
	// the messages that change the game are recorded (not the joining, the lobby, the
	// loading stages)
	// (a message longer than the recording's 16-bit length: the recording ends before it)
	if (recording && recording->file && !IsLocalMessage(type) && data.size() > UINT16_MAX) {
		printf("The recording ends: a message of %zu bytes\n", data.size());
		stopRecording();
	}
	if (recording && recording->file && !IsLocalMessage(type)) {
		recording->flushRun();
		fputc('M', recording->file);
		const uint8_t client = (uint8_t)clientIndex;
		const uint16_t length = (uint16_t)data.size();
		fwrite(&client, 1, 1, recording->file);
		fwrite(&length, 2, 1, recording->file);
		fwrite(data.data(), 1, length, recording->file);
	}
	// test runs: "commandLog": "<file>" writes every message that gives orders or changes the
	// game (as recorded, but not the agent state, chat, pause or speed), one hex line each, to
	// compare the commands of two runs (a person's clicks against the agent's aimed actions)
	if (static const std::string logPath = g_settings.value("commandLog", std::string()); !logPath.empty()
		&& !IsLocalMessage(type) && type != NETSRVMSG_AGENT_STATE && type != NETSRVMSG_TEST
		&& type != NETSRVMSG_PAUSE && type != NETSRVMSG_CHANGE_GAME_SPEED
		&& type != NETSRVMSG_MUSIC_COMPLETED && type != NETSRVMSG_CAMERA_PATH_ENDED) { // (timing, not input)
		static FILE* log = fopen(logPath.c_str(), "w");
		if (log) {
			fprintf(log, "client %d type %d:", clientIndex, (int)type);
			for (unsigned char c : data)
				fprintf(log, " %02x", c);
			fputc('\n', log);
			fflush(log);
		}
	}
	handlePacket(clientIndex, data);
}

// A guest's name as the host keeps it (and every peer in a lockstep game): its menu takes 24
// letters, so 72 bytes (cut where a letter begins), no control characters (a newline, the chat's
// allies mark \x01), no spaces around; a changed client's sent a megabyte or lines of its own.
// A byte that isn't UTF-8 becomes '?': the name goes into the game's start (JSON), whose dump()
// threw on it and ended the host's game
static std::string CleanClientName(const std::string& sent)
{
	std::string name;
	for (char c : sent)
		if ((unsigned char)c >= 0x20 && c != 0x7f)
			name.push_back(c);
	const size_t first = name.find_first_not_of(' '), last = name.find_last_not_of(' ');
	name = first == std::string::npos ? std::string() : name.substr(first, last - first + 1);
	return NetPacketWriter::cutUtf8(NetPacketWriter::validUtf8(name), 72);
}

// A guest's hello: the password, its mods, its build (BuildIdentity), then it is in the lobby
void Server::lobbyHello(int clientIndex, const std::string& data)
{
	BinaryReader br(data, 1);
	// the name, then the password (a guest without one sends only its name)
	const std::string name = br.readStringZ();
	const size_t at = 2 + name.size();
	const std::string given = data.size() > at ? std::string(data.c_str() + at) : std::string();
	if (clientIndex > 0 && clientInfos[clientIndex].cameWhileLocked) {
		refuseClient(clientIndex, "The server is locked");
		return;
	}
	// the players' password, or the spectators' (spectators allowed): that guest may only watch
	if (clientIndex > 0) {
		const bool player = password.empty() || given == password;
		const bool spectator = allowSpectators && (spectatorPassword.empty() ? player : given == spectatorPassword);
		if (!player && !spectator) {
			refuseClient(clientIndex, "Wrong password");
			return;
		}
		clientInfos[clientIndex].watchOnly = !player;
		if (!player)
			printf("Multiplayer: client %d gave the spectators' password: it may only watch\n", clientIndex);
	}
	// its mods: the host's game logic, and what the host's mod policy allows
	if (clientIndex > 0) {
		const std::string why = checkGuestMods(clientIndex);
		if (why == "sent")
			return;
		if (!why.empty()) {
			refuseClient(clientIndex, why);
			return;
		}
	}
	// its build: the host's network version always, and what the host's build policy asks
	if (clientIndex > 0) {
		ClientInfo& info = clientInfos[clientIndex];
		// an identical build: the hello waits for the challenge's answer
		if (buildPolicy >= BuildIdentity::IDENTICAL && !info.buildAnswered) {
			info.pendingHello = data;
			return;
		}
		const std::string why = checkGuestBuild(clientIndex);
		if (!why.empty()) {
			refuseClient(clientIndex, why);
			return;
		}
	}
	const std::string clean = CleanClientName(name);
	clientInfos[clientIndex].name = clean;
	// a running lockstep game: on every peer, in its turn
	if (lockNet && lockNet->host && clientIndex > 0)
		for (const LockNet::Peer& p : lockNet->peers)
			if (p.link == clientLinks[clientIndex])
				lockNet->pending.push_back({ p.id, 'N', clean });
	printf("Lobby: %s joined\n", clean.c_str());
	if (clientInfos[clientIndex].agent) {
		NetPacketWriter chat(NETCLIMSG_TEST);
		chat.writeStringZ(("[AGENT] " + clientDisplayName(clientIndex)).substr(0, 150) + ": agent control ON");
		sendToAll(chat);
	}
	sendAgentPlayers();
	// a running game: the host sends it the game's state and its places
	// (QuickStartMenu::joinRunningGame)
	if (clientIndex > 0 && gameSet && getLevel() && !replay)
		clientInfos[clientIndex].joinedRunning = true;
}

// what a client's packets may pile up (handlePacket): commands waiting for their step, orders
// queued last on one object, points of one patrol
static constexpr size_t CLIENT_MAX_PENDING_COMMANDS = 10000;
static constexpr size_t CLIENT_MAX_QUEUED_ORDERS = 100;

void Server::handlePacket(int clientIndex, const std::string& data)
{
	if (clientIndex < 0)
		return;
	// a replay's clients beyond those connected now
	while ((size_t)clientIndex >= clientPlayerObjects.size()) {
		clientPlayerObjects.emplace_back();
		clientInfos.emplace_back();
	}
	ServerGameObject* player = clientPlayerObjects[clientIndex];
	// (a packet that throws, as a guest's JSON or numbers of the wrong kind: dropped, its guest
	// turned away, the game goes on; before, nothing caught it and the host's game ended)
	try {
		{
			BinaryReader br(data);
			uint8_t type = br.readUint8();
			// a client with no player (a spectator, a replay's client that had none) only talks,
			// joins and loads, as acceptsMessage lets a live one (a recording a spectator made
			// holds its own client's messages)
			if (!player && !IsLocalMessage(type) && type != NETSRVMSG_TEST && type != NETSRVMSG_AGENT_STATE
				&& type != NETSRVMSG_TAKE_SEAT && type != NETSRVMSG_CHANGE_GAME_SPEED && type != NETSRVMSG_PAUSE)
				return;

			switch (type) {
			case NETSRVMSG_TEST: {
				std::string msg = br.readStringZ();
				// "\x01" first: to the sender's allies only (the chat line's Tab)
				const bool toAllies = !msg.empty() && msg[0] == '\x01';
				if (toAllies)
					msg.erase(0, 1);
				// (at most 250 bytes, not in a character's middle, so that its echo fits a packet: a changed
				// client's could fill the screens and the recordings; the chat line takes 199 and the name)
				msg = NetPacketWriter::cutUtf8(NetPacketWriter::validUtf8(msg), 250);
				// a guest's line starts with its own name as the host has it ("Name: ", "Name (to
				// allies): ", "Name (spectators): ", as its client writes it); a changed client's spoke
				// as another player ("Host: ..."): its own name is put first. (Every lockstep peer has
				// the names from the turns ('N'), so each screen shows the same line.)
				if (clientIndex > 0 && (size_t)clientIndex < clientInfos.size() && !clientInfos[clientIndex].name.empty()) {
					const std::string& own = clientInfos[clientIndex].name;
					bool signedOwn = false;
					for (const char* after : { ": ", " (to allies): ", " (spectators): " })
						signedOwn = signedOwn || msg.compare(0, own.size() + strlen(after), own + after) == 0;
					if (!signedOwn)
						msg = NetPacketWriter::cutUtf8(own + ": " + msg, 250);
				}
				chatMessages.push_back(msg);
				printf("Server got message: %s\n", msg.c_str());

				// "!<action>": a script action, from the host's own client only (tests, the debugger),
				// not from a guest
				if (msg.size() >= 2 && msg[0] == '!' && clientIndex == 0) {
					GSFileParser gsf = GSFileParser(msg.c_str() + 1);
					Action* act = ReadAction(gsf, *gameSet);
					SrvScriptContext ctx(this, player);
					act->run(&ctx);
					delete act;
				}

				// a spectator's: to the spectators only, relayed by the host (spectatorChat)
				if (spectatorInGame(clientIndex)) {
					spectatorChat(msg);
					break;
				}
				NetPacketWriter echo(NETCLIMSG_TEST);
				echo.writeStringZ(msg);
				// one whose game is over while others still play: to the other watchers only (the
				// spectators, the finished), so that it tells the players nothing it sees now
				if (watchesOnly(clientIndex)) {
					for (size_t i = 0; i < clientLinks.size(); i++)
						if ((int)i == clientIndex || (i < clientInfos.size() && clientInfos[i].spectator)
							|| (i < clientPlayerObjects.size() && !clientPlayerObjects[i]) || watchesOnly((int)i))
							sendToClient((int)i, echo);
				}
				// to the allies: the clients whose player is the sender's or allied with it (not the
				// spectators, nor the beaten watching; a replay shows it). In lockstep every computer's
				// server sends it to its own screen only, so each decides with the same diplomacy, at
				// the same step.
				else if (toAllies && !replay) {
					ServerGameObject* own = clientIndex >= 0 && (size_t)clientIndex < clientPlayerObjects.size() ? clientPlayerObjects[clientIndex].get() : nullptr;
					for (size_t i = 0; i < clientLinks.size(); i++) {
						ServerGameObject* other = i < clientPlayerObjects.size() ? clientPlayerObjects[i].get() : nullptr;
						if ((int)i == clientIndex || (own && other && !(i < clientInfos.size() && clientInfos[i].spectator)
							&& !watchesOnly((int)i) && getDiplomaticStatus(own, other) == 0))
							sendToClient((int)i, echo);
					}
				}
				else
					sendToAll(echo);
				break;
			}
			case NETSRVMSG_LOADING_STAGE: {
				clientInfos[clientIndex].loadingStage = br.readUint8();
				if (localLoadPending && clientInfos[clientIndex].loadingStage >= 100 && isLocalClient(clientIndex)) {
					localLoadPending = false;
					printf("Loading: this computer's screen has loaded the game (game time %.2f)\n", (double)timeManager.currentTime);
					// (the guests' time-out from here: the host's own load may take minutes)
					localLoadedAt = SDL_GetTicks();
				}
				sendLoadingStages();
				checkLoadsDone();
				break;
			}
			case NETSRVMSG_LOBBY_HELLO:
				lobbyHello(clientIndex, data);
				break;
			case NETSRVMSG_AGENT_STATE: {
				ClientInfo& info = clientInfos[clientIndex];
				const bool on = br.readUint8() != 0;
				if (on && clientIndex > 0 && !allowAgents && !replay) {
					refuseClient(clientIndex, "This game allows no agent-controlled players; turn Options > Agent control off to join");
					break;
				}
				if (info.agent == on)
					break;
				info.agent = on;
				noteAgentPlayer(clientIndex);
				// told now if it is known who it is (a guest after its hello), else at its hello
				if (clientIndex == 0 || !info.name.empty() || replay || clientPlayerObjects[clientIndex]) {
					NetPacketWriter chat(NETCLIMSG_TEST);
					chat.writeStringZ(("[AGENT] " + clientDisplayName(clientIndex)).substr(0, 150) + ": agent control " + (on ? "ON" : "OFF"));
					sendToAll(chat);
				}
				printf("Agent control: %s turned it %s\n", clientDisplayName(clientIndex).c_str(), on ? "on" : "off");
				sendAgentPlayers();
				break;
			}
			case NETSRVMSG_BUILD_ANSWER: {
				ClientInfo& info = clientInfos[clientIndex];
				if (info.buildAnswered)
					break;
				info.buildAnswer = br.readStringZ();
				info.buildAnswered = true;
				// a hello waiting for it
				if (!info.pendingHello.empty()) {
					const std::string hello = std::move(info.pendingHello);
					info.pendingHello.clear();
					lobbyHello(clientIndex, hello);
				}
				break;
			}
			case NETSRVMSG_MOD_MANIFEST: {
				ClientInfo& info = clientInfos[clientIndex];
				const uint16_t part = br.readUint16(), parts = br.readUint16();
				const uint8_t length = br.readUint8();
				if (part == 0)
					info.modManifestParts.clear();
				if (info.modManifestParts.size() < 1000000)
					info.modManifestParts += br.readString(length);
				if (part + 1 == parts)
					info.modManifest = std::move(info.modManifestParts);
				break;
			}
			case NETSRVMSG_TAKE_SEAT: {
				const uint32_t id = br.readUint32();
				ClientInfo& info = clientInfos[clientIndex];
				if (clientIndex == 0 || player || info.spectator || !getLevel())
					break;
				if (id == 0) {
					if (directSpectatorPlace())
						makeSpectator(clientIndex);
					else
						offerSeats(clientIndex);
					break;
				}
				// (a guest who gave the spectators' password: no place)
				if (info.watchOnly) {
					offerSeats(clientIndex);
					break;
				}
				const std::vector<ServerGameObject*> seats = freeSeats();
				auto seat = std::find_if(seats.begin(), seats.end(), [id](ServerGameObject* p) { return p->id == id; });
				if (seat == seats.end()) {
					// taken meanwhile: the places as they are now
					offerSeats(clientIndex);
					break;
				}
				ServerGameObject* taken = *seat;
				// an AI's player goes back to a human's blueprint, its AI stopped
				const std::string& bp = taken->blueprint->name;
				if (bp.size() > 10 && StrCICompare(std::string_view(bp).substr(bp.size() - 10), " Kingmaker") == 0) {
					auto hb = humanBlueprints.find(taken->id);
					const GameObjBlueprint* human = hb != humanBlueprints.end() ? hb->second
						: gameSet->findBlueprint(Tags::GAMEOBJCLASS_PLAYER, "Human Player");
					if (human)
						taken->convertTo(human);
					taken->aiController = AIController(taken);
				}
				humanBlueprints.erase(taken->id);
				setClientPlayerControl(clientIndex, taken->id);
				if (!info.name.empty())
					taken->setName(info.name);
				NetPacketWriter cam{ NETCLIMSG_SNAP_CAMERA_POSITION };
				cam.writeVector3(taken->playerStartCameraPosition);
				cam.writeVector3(taken->playerStartCameraOrientation);
				sendToClient(clientIndex, cam);
				printf("Multiplayer: client %d took player %u\n", clientIndex, taken->id);
				NetPacketWriter chat(NETCLIMSG_TEST);
				chat.writeStringZ(info.name.substr(0, 150) + " joined the game");
				sendToAll(chat);
				break;
			}
			case NETSRVMSG_MAP_STATE: {
				// what the guest has of the host's map (NetMaps.h): it has it, wants it sent, is asked, said no
				const uint8_t state = br.readUint8();
				const std::string hash = br.readStringZ();
				if (hash != mapOfferHash || mapOfferHash.empty() || clientIndex <= 0)
					break;
				ClientInfo& info = clientInfos[clientIndex];
				info.mapState = state;
				if (state == NetMaps::STATE_WANT && !info.mapSending.package) {
					if (!mapOfferPackage) {
						auto package = std::make_shared<NetMaps::Package>();
						if (NetMaps::Read(mapOfferGamePath, *package) && package->hash == mapOfferHash)
							mapOfferPackage = package;
					}
					if (mapOfferPackage) {
						info.mapSending = NetMaps::Sender();
						info.mapSending.package = mapOfferPackage;
						printf("Map: sending %s (%llu kB) to %s\n", mapOfferTitle.c_str(), (unsigned long long)(mapOfferBytes / 1024), info.name.c_str());
					}
				}
				break;
			}
			case NETSRVMSG_LOBBY_REQUEST: {
				// (32 waiting at most, each one packet's worth: the client writes one into a
				// NetPacketWriter; a changed client's megabytes are dropped)
				auto& requests = clientInfos[clientIndex].lobbyRequests;
				std::string request = NetPacketWriter::validUtf8(br.readStringZ());
				// (one who gave the spectators' password takes no position, nor says it is ready to play)
				if (clientInfos[clientIndex].watchOnly && (request.rfind("slot", 0) == 0 || request.rfind("ready", 0) == 0))
					break;
				if (requests.size() < 32 && request.size() < NetPacketWriter::NET_MAX_PACKET_SIZE)
					requests.push_back(std::move(request));
				break;
			}
			case NETSRVMSG_COMMAND: {
				int cmdid = br.readUint32();
				int objid = br.readUint32();
				int mode = br.readUint8();
				int targetid = br.readUint32();
				Vector3 destination = br.readVector3();
				Vector3 faceTo = br.readVector3();
				if (!clientControls(clientIndex, (uint32_t)objid) || !clientPlaceOk(destination) || !clientPlaceOk(faceTo))
					break;
				// (a changed client's flood: the commands waiting for their step, and an object's
				// orders queued last (Shift), at most CLIENT_MAX_*; they grew for ever, in memory and
				// in the saves. Every peer gets the same packets: every one drops the same)
				if (pendingCommands.size() >= CLIENT_MAX_PENDING_COMMANDS)
					break;
				if (mode == Tags::ORDERASSIGNMODE_DO_LAST)
					if (ServerGameObject* obj = findObject((uint32_t)objid); obj && obj->orderConfig.orders.size() >= CLIENT_MAX_QUEUED_ORDERS)
						break;
				issueCommand(cmdid, objid, mode, targetid, destination, faceTo);
				break;
			}
			case NETSRVMSG_ENVIRONMENT_DEBUG: {
				// the environment's debug panel (F9): the host's only
				const float value = br.readFloat();
				const std::string name = br.readStringZ();
				// (a place after the name: the F2 debugger's tools at a point of the map, debugAt)
				const bool hasPlace = br.end && br.end - br.pnt >= 12;
				Vector3 place;
				if (hasPlace) {
					place.x = br.readFloat();
					place.y = br.readFloat();
					place.z = br.readFloat();
				}
				// (with cheat mode only; test runs' benchmarks use the panel's messages too, and a
				// replay plays the recorded ones, also those of a recording from before the setting)
				if (clientIndex == 0 && getLevel() && (cheatMode || BenchmarkEnabled() || replay)) {
					if (hasPlace)
						environment.debugAt(*this, name, place);
					else
						environment.debugSet(*this, name, value);
				}
				break;
			}
			case NETSRVMSG_PAUSE: {
				uint8_t newPaused = br.readUint8();
				// (while the game waits for the loads: as asked once it starts, the clock stands until then)
				if (waitingForLoads) {
					pauseAfterLoads = newPaused != 0;
					break;
				}
				// (a multiplayer game: the pause's time counts against its player, Server::pauseElapsed)
				if (newPaused && !timeManager.paused && player && multiplayerGame() && !replay)
					pauseState.owner = player->id;
				else if (!newPaused)
					pauseState.owner = 0;
				if (newPaused)
					timeManager.pause();
				else
					timeManager.unpause();
				syncTime();
				break;
			}
			case NETSRVMSG_STAMPDOWN: {
				const uint32_t bpid = br.readUint32();
				const uint32_t playerid = br.readUint32();
				const Vector3 pos = br.readVector3();
				const uint8_t flags = br.readUint8();
				const bool sendEvent = flags & 1;
				const bool inGameplay = flags & 2;
				// the building's orientation, turned a quarter at a time with [ and ] while it is
				// placed (WKB.exe sends the preview's, 0x650ac0); absent from the messages of
				// recordings made before, which were placed unturned
				Vector3 orientation(0.0f, 0.0f, 0.0f);
				if (data.size() >= (size_t)(br.pnt - data.c_str()) + 12)
					orientation = br.readVector3();

				clientInfos[clientIndex].lastStampdown = nullptr;

				const GameObjBlueprint* blueprint = gameSet->getBlueprint(bpid);
				ServerGameObject* owningPlayer = findObject(playerid);
				if (!blueprint || !owningPlayer || !clientControls(clientIndex, playerid) || !clientPlaceOk(pos)
					|| !std::isfinite(orientation.x) || !std::isfinite(orientation.y) || !std::isfinite(orientation.z))
					break;
				// a build menu stampdown the command doesn't allow yet (the Fort before its research)
				if (inGameplay && !StampdownAllowedByCommand(this, blueprint, owningPlayer))
					break;

				ServerGameObject* obj = stampdownObject(blueprint, owningPlayer, pos, orientation, sendEvent, inGameplay);

				clientInfos[clientIndex].lastStampdown = obj;
				break;
			}
			case NETSRVMSG_START_LEVEL: {
				// the host's (the debugger's button), not a guest's
				if (clientIndex != 0)
					break;
				startLevel();
				break;
			}
			case NETSRVMSG_GAME_TEXT_WINDOW_BUTTON_CLICKED: {
				const uint32_t gtwid = br.readUint32();
				const uint32_t button = br.readUint32();
				if (gtwid >= gameSet->gameTextWindows.size() || button >= gameSet->gameTextWindows[gtwid].buttons.size())
					break;
				// a guest's: of a window its player is shown (the host's own, as before: a script
				// test's clicks)
				if (clientIndex > 0) {
					auto shown = textWindowsShown.find(player->id);
					if (shown == textWindowsShown.end() || !shown->second.count((int)gtwid))
						break;
				}
				SrvScriptContext ctx(this, player);
				gameSet->gameTextWindows[gtwid].buttons[button].onClickSequence.run(&ctx); // TODO: Correct player object
				break;
			}
			case NETSRVMSG_CAMERA_PATH_ENDED: {
				const uint32_t camPathIndex = br.readUint32();
				if (camPathIndex >= gameSet->cameraPaths.size())
					break;
				// a guest's: of a path played for its player, once each time it was played
				if (clientIndex > 0) {
					auto owed = cameraPathsPlaying.find({ player->id, (int)camPathIndex });
					if (owed == cameraPathsPlaying.end())
						break;
					if (--owed->second <= 0)
						cameraPathsPlaying.erase(owed);
				}
				SrvScriptContext ctx(this, player);
				gameSet->cameraPaths[camPathIndex].postPlaySequence.run(&ctx);
				break;
			}
			case NETSRVMSG_CHANGE_GAME_SPEED: {
				// a speed the game can go at (the keys halve and double it without end; a changed
				// client's NaN, 0 or a negative one would stop or break the game of everyone)
				const float speed = br.readFloat();
				if (!std::isfinite(speed) || speed <= 0.0f)
					break;
				setGameSpeed(std::clamp(speed, MIN_GAME_SPEED, MAX_GAME_SPEED));
				break;
			}
			case NETSRVMSG_MUSIC_COMPLETED: {
				if (player)
					player->isMusicPlaying = false;
				break;
			}
			// the Diplomacy and Tributes windows (the sender's player; not where "Disallow
			// Diplomacy" is set, as WKB.exe's SetStatus)
			case NETSRVMSG_DIPLOMATIC_STATUS:
			case NETSRVMSG_DIPLOMATIC_OFFER:
			case NETSRVMSG_TRIBUTE: {
				ServerGameObject* me = (size_t)clientIndex < clientPlayerObjects.size() ? clientPlayerObjects[clientIndex].get() : nullptr;
				ServerGameObject* other = findObject(br.readUint32());
				if (!me || !other || other == me || other->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER || finishedPlayers.count(me->id))
					break;
				if (type == NETSRVMSG_TRIBUTE) {
					const int item = br.readUint16();
					giveTribute(me, other, item, br.readFloat());
					break;
				}
				const int disallow = gameSet->items.names.getIndex("Disallow Diplomacy");
				if (disallow >= 0 && getLevel() && getLevel()->getItem(disallow) != 0.0f)
					break;
				const int status = (int)(int8_t)br.readUint8();
				if (type == NETSRVMSG_DIPLOMATIC_STATUS) {
					if (status >= 0 && status < (int)gameSet->diplomaticStatuses.names.size())
						setDiplomaticStatus(me, other, status, me);
				}
				else if (status < (int)gameSet->diplomaticStatuses.names.size())
					makeDiplomaticOffer(me, other, status);
				break;
			}
			case NETSRVMSG_PATROL: {
				ServerGameObject* obj = findObject(br.readUint32());
				const bool more = br.readUint8() != 0;
				const Vector3 point = br.readVector3();
				// the game set's ORDER "Patrol" is a stub without a task (WKB.exe walks patrols
				// itself): its tasks when it has some, else the plain "Move" order's, cycled by the patrol points
				int patrol = gameSet->orders.names.getIndex("Patrol");
				if (patrol < 0 || gameSet->orders[patrol].tasks.empty())
					patrol = gameSet->orders.names.getIndex("Move");
				ServerGameObject* me = (size_t)clientIndex < clientPlayerObjects.size() ? clientPlayerObjects[clientIndex].get() : nullptr;
				if (getenv("WKB_TRACE_PATROL")) printf("PATROL obj %p patrol %d me %p owner ok %d\n", (void*)obj, patrol, (void*)me, obj && me ? obj->getPlayer() == me : -1);
				if (!obj || patrol < 0 || !me || obj->getPlayer() != me || !clientPlaceOk(point))
					break;
				const OrderBlueprint* bp = &gameSet->orders[patrol];
				// one more point of the patrol it walks, or a new patrol between where it stands and there
				Order* current = obj->orderConfig.getCurrentOrder();
				if (more && current && current->blueprint == bp && !current->patrolPoints.empty()) {
					if (current->patrolPoints.size() < CLIENT_MAX_QUEUED_ORDERS)
						current->patrolPoints.push_back(point);
					break;
				}
				Order* order = obj->orderConfig.addOrder(bp, Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE, nullptr, point, false);
				if (getenv("WKB_TRACE_PATROL")) printf("PATROL %u: order %s %s\n", obj->id, gameSet->orders.getString(bp).c_str(), order ? "made" : "refused");
				if (order) {
					order->patrolPoints = { obj->position, point };
					order->patrolNext = 1;
					if (order == obj->orderConfig.getCurrentOrder() && !order->isWorking() && !order->isDone())
						order->start();
				}
				break;
			}
			case NETSRVMSG_TERMINATE_OBJECT: {
				const uint32_t objectId = br.readUint32();
				if (!clientControls(clientIndex, objectId))
					break;
				if (ServerGameObject* obj = findObject(objectId)) {
					// As the original's Delete key: send the game set's "Die" event, which runs
					// the death sequence (death animation; for buildings the explosion, the
					// ruin and then the termination, Mechanics/Death.cpp). Without that event
					// the object is removed at once.
					const int dieEvent = gameSet->events.names.getIndex("Die");
					if (dieEvent >= 0)
						obj->sendEvent(dieEvent, obj);
					else
						deleteObject(obj);
				}
				break;
			}
			case NETSRVMSG_BUILD_LAST_STAMPDOWNED_OBJECT: {
				uint32_t objid = br.readUint32();
				if (!clientControls(clientIndex, objid))
					break;
				if (ServerGameObject* obj = findObject(objid)) {
					int assignmentMode = br.readUint32();
					if (assignmentMode == Tags::ORDERASSIGNMODE_DO_LAST && obj->orderConfig.orders.size() >= CLIENT_MAX_QUEUED_ORDERS)
						break;
					// Shift on a working peasant (farming, chopping: an order that cycles for ever):
					// put last, the Build never came, and the foundation stood unbuilt (the play
					// test). Nothing after a cycling order is ever reached, so the Build replaces it.
					if (assignmentMode == Tags::ORDERASSIGNMODE_DO_LAST)
						if (Order* current = obj->orderConfig.getCurrentOrder(); current && current->blueprint->cycleOrder && !current->finishAfterTask)
							assignmentMode = Tags::ORDERASSIGNMODE_FORGET_EVERYTHING_ELSE;
					int cmdid = gameSet->commands.names.getIndex("Build");
					gameSet->commands[cmdid].execute(obj, clientInfos[clientIndex].lastStampdown, assignmentMode);
				}
				break;
			}
			case NETSRVMSG_CANCEL_COMMAND: {
				auto [objectId, commandId] = br.readValues<uint32_t, int>();
				if (commandId < 0 || (size_t)commandId >= gameSet->commands.size() || !clientControls(clientIndex, objectId))
					break;
				if (ServerGameObject* obj = findObject(objectId)) {
					OrderBlueprint* orderBp = gameSet->commands[commandId].order;
					for (Order& order : obj->orderConfig.orders) {
						if (order.blueprint == orderBp && !order.isDone()) {
							order.cancel();
							break;
						}
					}
				}
				break;
			}
			case NETSRVMSG_PUT_UNIT_INTO_NEW_FORMATION: {
				uint32_t objId = br.readUint32();
				if (!clientControls(clientIndex, objId))
					break;
				// (each unit once: the same one sent again and again grew the list for ever)
				auto& units = clientInfos[clientIndex].unitsForNewFormation;
				if (std::find(units.begin(), units.end(), SrvGORef(objId)) == units.end())
					units.push_back(objId);
				break;
			}
			case NETSRVMSG_CREATE_NEW_FORMATION: {
				std::vector<ServerGameObject*> units;
				for (ServerGameObject* sub : clientInfos[clientIndex].unitsForNewFormation)
					if (sub)
						units.push_back(sub);
				clientInfos[clientIndex].unitsForNewFormation.clear();
				if (player)
					CreateFormationFrom(*this, player, units);
				break;
			}
			case NETSRVMSG_SET_BUILDING_SPAWNED_UNIT_ORDER_TO_TARGET: {
				auto [objectId, commandIndex, targetId] = br.readValues<uint32_t, uint32_t, uint32_t>();
				if (!clientControls(clientIndex, objectId))
					break;
				ServerGameObject* obj = findObject(objectId);
				const Command* command = gameSet->commands.getPointer(commandIndex);
				ServerGameObject* target = findObject(targetId);
				// (a target that is there: none, a changed client's 0 or one gone meanwhile,
				// crashed the host at its id)
				if (!(obj && command && target) || target->deleted)
					break;
				obj->setBuildingSpawnedUnitOrderToTarget(commandIndex, target);
				break;
			}
			case NETSRVMSG_SET_BUILDING_SPAWNED_UNIT_ORDER_TO_DESTINATION: {
				auto [objectId, commandIndex, destination, faceTo] = br.readValues<uint32_t, uint32_t, Vector3, Vector3>();
				if (!clientControls(clientIndex, objectId))
					break;
				ServerGameObject* obj = findObject(objectId);
				const Command* command = gameSet->commands.getPointer(commandIndex);
				if (!(obj && command) || !clientPlaceOk(destination) || !clientPlaceOk(faceTo))
					break;
				obj->setBuildingSpawnedUnitOrderToDestination(commandIndex, destination, faceTo);
				break;
			}
			}
		}
	}
	catch (const std::exception& e) {
		printf("Multiplayer: client %d's packet (type %u, %zu bytes) dropped: %s\n", clientIndex, data.empty() ? 0u : (unsigned)(uint8_t)data[0], data.size(), e.what());
		// (a lockstep guest's server plays the host's turns: the host decides who goes)
		if (clientIndex > 0 && (!lockNet || lockNet->host))
			refuseClient(clientIndex, "Your game sent the host a message it can't read");
	}
}

// Frees the objects deleted since the last call. After every simulation step, not only once per
// frame: a removed object went on running its orders and triggers until the frame's end (in the
// headless AI test for ever, as it never calls network()), so the game depended on the frame rate.
// The Kingmaker's "Transfer Peasants Marker" removes itself in its 1 s timer; left alive it moved all
// peasants back to the first town every second, and they never built or delivered anything.
void Server::freeDeletedObjects()
{
	auto* obj = objToDelete;
	while (obj) {
		auto* next = obj->nextDeleted;
		destroyObject(obj);
		obj = next;
	}
	objToDelete = nullptr;
	objToDeleteLast = nullptr;
}

// The host's map for the guests (NetMaps.h)
void Server::setMapOffer(const std::string& level)
{
	mapOfferLevel = level;
	const std::string gamePath = NetMaps::MapFolderOf(level);
	if (gamePath == mapOfferGamePath && (!mapOfferHash.empty() || gamePath.empty()))
		return;
	const std::string hash = gamePath.empty() ? std::string() : NetMaps::LocalHash(gamePath);
	if (gamePath == mapOfferGamePath && hash == mapOfferHash)
		return;
	mapOfferGamePath = gamePath;
	mapOfferHash = hash;
	mapOfferTitle = gamePath.substr(gamePath.find_last_of("\\/") + 1);
	if (mapOfferTitle.size() > 6)
		mapOfferTitle.resize(mapOfferTitle.size() - 6); // (".wkbai")
	mapOfferPackage.reset();
	mapOfferBytes = 0;
	mapOfferTriedAt = SDL_GetTicks();
	if (!hash.empty()) {
		// (the size from the files; read again for the parts when a guest asks)
		NetMaps::Package p;
		if (NetMaps::Read(gamePath, p) && p.hash == hash) {
			mapOfferBytes = p.bytes();
			mapOfferPackage = std::make_shared<NetMaps::Package>(std::move(p));
		}
	}
	for (ClientInfo& info : clientInfos) {
		info.mapOffered = false;
		info.mapState = -1;
		info.mapSending = NetMaps::Sender();
	}
	if (!gamePath.empty())
		printf("Map: offering %s to the guests (%s, %llu kB)\n", gamePath.c_str(), hash.empty() ? "not compiled yet" : hash.c_str(), (unsigned long long)(mapOfferBytes / 1024));
}

void Server::serveMaps()
{
	if (mapOfferGamePath.empty())
		return;
	// the host's own copy compiling still (the lobby's map just chosen): tried again each second
	if (mapOfferHash.empty()) {
		if (SDL_GetTicks() - mapOfferTriedAt < 1000)
			return;
		mapOfferTriedAt = SDL_GetTicks();
		mapOfferGamePath.clear();
		setMapOffer(std::string(mapOfferLevel));
		if (mapOfferHash.empty())
			return;
	}
	for (size_t i = 1; i < clientLinks.size() && i < clientInfos.size(); i++) {
		ClientInfo& info = clientInfos[i];
		NetLink* link = clientLinks[i];
		if (info.name.empty() || info.refused || !link)
			continue;
		if (!info.mapOffered) {
			info.mapOffered = true;
			link->send(NetPacket(NetMaps::OfferPacket(mapOfferGamePath, mapOfferTitle, mapOfferHash, mapOfferBytes)));
		}
		// (a few parts each tick: the lobby's and the game's own packets go on)
		if (info.mapSending.package && !info.mapSending.done()) {
			info.mapSending.pump(link, 96 * 1024);
			if (info.mapSending.done())
				printf("Map: %s sent to %s\n", mapOfferTitle.c_str(), info.name.c_str());
		}
	}
}

bool Server::hasHostMap(int clientIndex) const
{
	if (mapOfferGamePath.empty())
		return true;
	return clientIndex > 0 && (size_t)clientIndex < clientInfos.size() && !mapOfferHash.empty()
		&& clientInfos[clientIndex].mapState == NetMaps::STATE_HAVE;
}

std::string Server::mapWaitingFor() const
{
	if (mapOfferGamePath.empty())
		return {};
	std::string names;
	for (size_t i = 1; i < clientLinks.size() && i < clientInfos.size(); i++) {
		const ClientInfo& info = clientInfos[i];
		if (info.name.empty() || info.refused || info.mapState == NetMaps::STATE_HAVE)
			continue;
		names += (names.empty() ? "" : ", ") + info.name;
	}
	if (names.empty())
		return {};
	// (the host's own copy still compiling: nothing offered yet)
	return mapOfferHash.empty() ? "The map is still being compiled for the guests" : "Waiting for the map at " + names;
}
