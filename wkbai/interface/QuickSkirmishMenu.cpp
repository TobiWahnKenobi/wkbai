#include "QuickSkirmishMenu.h"
#include "../Localization.h"
#include <random>
#include "../server.h"
#include "../MapFolder.h"
#include "../imgui/imgui.h"
#include "../gameset/gameset.h"
#include "../gameset/ScriptContext.h"
#include "../util/StriCompare.h"

#include "../settings.h"
#include "../file.h"
#include "../terrain.h"
#include "../platform.h"
#include <cmath>
#include <nlohmann/json.hpp>
#include "../util/NetJson.h"

#include <algorithm>
#include <regex>

// ImGui::Combo with translated items
static bool TrCombo(const char* label, int* chosen, const std::string* items, int count)
{
	return ImGui::Combo(label, chosen, [](void* data, int i) { return ((const std::string*)data)[i].c_str(); }, (void*)items, count);
}

void QuickSkirmishMenu::imguiWindow()
{
	const bool isWKBattles = g_settings.value<int>("gameVersion", 1) == 2;

	ImGui::SeparatorText(Tr("dev.gameplay-mode", "Gameplay mode").c_str());
	int modeSelection = (int)mode;
	ImGui::RadioButton(TrId("dev.dev-mode", "Dev mode").c_str(), &modeSelection, (int)DevMode);
	ImGui::RadioButton(TrId("dev.standard-mode", "Standard mode").c_str(), &modeSelection, (int)StandardMode);
	if (isWKBattles) {
		ImGui::RadioButton(TrId("dev.valhalla-mode", "Valhalla mode").c_str(), &modeSelection, (int)ValhallaMode);
	}
	ImGui::RadioButton(TrId("dev.campaign-mode", "Campaign mode").c_str(), &modeSelection, (int)CampaignMode);
	mode = (GameMode)modeSelection;

	ImGui::PushItemWidth(200.0f);

	if (mode == StandardMode) {
		ImGui::SeparatorText(Tr("dev.skirmish-settings", "Skirmish settings").c_str());
		ImGui::InputInt(TrId("dev.start-food", "Start Food").c_str(), &startFood, 50, 100);
		ImGui::InputInt(TrId("dev.start-wood", "Start Wood").c_str(), &startWood, 50, 100);
		ImGui::InputInt(TrId("dev.start-gold", "Start Gold").c_str(), &startGold, 50, 100);
		ImGui::InputInt(TrId("dev.population-limit", "Population Limit").c_str(), &populationLimit, 10, 50);

		if (isWKBattles) {
			const std::string randomResourceValueNames[4] = {
				Tr("dev.off", "Off"), Tr("dev.low", "Low"), Tr("dev.medium", "Medium"), Tr("dev.high", "High")
			};
			TrCombo(TrId("dev.randomise-resources", "Randomise Resources").c_str(), &randomiseResources, randomResourceValueNames, 4);
			
			ImGui::Checkbox(TrId("dev.king-piece", "King Piece").c_str(), &kingPiece);
			ImGui::Checkbox(TrId("dev.clear-fog-of-war", "Clear Fog of War").c_str(), &clearFogOfWar);
			ImGui::Checkbox(TrId("dev.allow-diplomacy", "Allow Diplomacy").c_str(), &allowDiplomacy);
			ImGui::Checkbox(TrId("dev.team-reconnaissance", "Team Reconnaissance").c_str(), &teamReconnaissance);
			ImGui::Checkbox(TrId("dev.barbarian-tribes", "Barbarian Tribes").c_str(), &barbarianTribes);
			ImGui::Checkbox(TrId("dev.aggressive-ai", "Aggressive AI").c_str(), &aggressiveAI);
			ImGui::Checkbox(TrId("dev.free-peasants-for-the-ai", "Free peasants for the AI").c_str(), &aiFreePeasants);
		}
		else {
			ImGui::SeparatorText(Tr("dev.victory-condition", "Victory Condition").c_str());
			ImGui::RadioButton(TrId("dev.destroy-manor", "Destroy Manor").c_str(), &loseOnManorDestroyed, 1);
			ImGui::RadioButton(TrId("dev.destroy-all-enemy-units", "Destroy All Enemy Units").c_str(), &loseOnManorDestroyed, 0);
		}
	}
	else if (mode == ValhallaMode) {
		ImGui::SeparatorText(Tr("dev.valhalla-settings", "Valhalla settings").c_str());
		ImGui::InputInt(TrId("dev.resource-points", "Resource Points").c_str(), &resourcePoints, 100, 200);
		ImGui::InputInt(TrId("dev.victory-point-limit", "Victory Point Limit").c_str(), &victoryPointLimit, 500, 1000);
		ImGui::InputInt(TrId("dev.valhalla-mode-food", "Valhalla Mode Food").c_str(), &valhallaModeFood, 500, 1000);
		ImGui::InputInt(TrId("dev.unit-lives", "Unit Lives").c_str(), &unitLives);
		ImGui::InputInt(TrId("dev.capturable-flags", "Capturable Flags").c_str(), &capturableFlags);
		ImGui::Checkbox(TrId("dev.clear-fog-of-war", "Clear Fog of War").c_str(), &clearFogOfWar);
	}
	else if (mode == CampaignMode) {
		if (isWKBattles) {
			ImGui::SeparatorText(Tr("dev.user-progress", "User progress").c_str());
			ImGui::InputInt(TrId("dev.start-food", "Start Food").c_str(), &startFood, 50, 100);
			ImGui::InputInt(TrId("dev.start-wood", "Start Wood").c_str(), &startWood, 50, 100);
			ImGui::InputInt(TrId("dev.start-gold", "Start Gold").c_str(), &startGold, 50, 100);
			ImGui::InputInt(TrId("dev.population-limit", "Population Limit").c_str(), &populationLimit, 10, 50);
			ImGui::InputInt(TrId("dev.pagan-tech-level", "Pagan Tech Level").c_str(), &battlesCampaignPaganTechLevel);
			ImGui::InputInt(TrId("dev.imperial-tech-level", "Imperial Tech Level").c_str(), &battlesCampaignImperialTechLevel);
			ImGui::InputInt(TrId("dev.renaissance-tech-level", "Renaissance Tech Level").c_str(), &battlesCampaignRenaissanceTechLevel);
		}
		else {
			ImGui::SeparatorText(Tr("dev.campaign-path", "Campaign Path").c_str());
			ImGui::Text("%s", Tr("dev.side-alignment-for-renaissance-missions", "Side alignment for Renaissance missions:").c_str());
			ImGui::RadioButton(TrId("dev.pagan", "Pagan").c_str(), &originalCampaignCelestialPath, 0);
			ImGui::RadioButton(TrId("dev.imperial", "Imperial").c_str(), &originalCampaignCelestialPath, 1);
		}
	}

	ImGui::PopItemWidth();
}

// A lockstep guest's recording when the host records ("recorded" in its start), or this computer
// records the games it joins ("recordJoinedGames"): the same turns,
// so the same recording, in this computer's saved\Recordings ("<level> <date time>"); a guest who
// joined the running game, from there
static void RecordLockstepGame(Server& server, const nlohmann::json& begin, std::string level)
{
	// (Options > Online "Record the multiplayer games I join": whether the host records or not)
	if (!(begin.value("recorded", false) || g_settings.value("recordJoinedGames", false)) || server.recording)
		return;
	if (const size_t slash = level.find_last_of("\\/"); slash != std::string::npos)
		level.erase(0, slash + 1);
	if (level.size() > 4 && level[level.size() - 4] == '.')
		level.resize(level.size() - 4);
	char when[32];
	const time_t t = time(nullptr);
	strftime(when, sizeof(when), "%Y-%m-%d %H-%M-%S", localtime(&t));
	const std::string name = (level.empty() ? std::string("Multiplayer") : level) + " " + when;
	// (a guest who joined the running game: its recording starts from the game as it got it, its
	// start.sav; the lobby's setup, still in the host's start, would set a new game up instead)
	const std::string setup = begin.value("snapshot", false) ? std::string() : begin.value("setup", std::string());
	if (!server.startRecording(g_userPath / "saved" / "Recordings" / PathFromUtf8(name), setup))
		printf("Can't record the game to %s\n", name.c_str());
}

// The host's game for loadSaveGame: saved\Lockstep\<kind>.<this process>.sav, its path for
// loadSaveGame in `gamePath`. Each wkbai its own file: two on one computer (a test's guests, a
// player's second window) joining at once read their own, not one the other writes. Written whole
// or not at all (a full disk: false, not a cut-off game loaded). A file of a wkbai that stopped
// before removing its own (RemoveHostFile), over a minute old, removed.
static bool WriteHostFile(const std::string& data, const char* kind, std::string& gamePath, std::filesystem::path& file)
{
	const std::filesystem::path dir = g_userPath / "saved" / "Lockstep";
	std::error_code ec;
	std::filesystem::create_directories(dir, ec);
	const std::string prefix = std::string(kind) + ".";
	const auto now = std::filesystem::file_time_type::clock::now();
	for (std::filesystem::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
		const std::string name = PathToUtf8(it->path().filename());
		std::error_code fec;
		if (name.size() > prefix.size() + 4 && name.compare(0, prefix.size(), prefix) == 0 && name.compare(name.size() - 4, 4, ".sav") == 0
			&& name.find_first_not_of("0123456789", prefix.size()) == name.size() - 4 && it->is_regular_file(fec)
			&& now - it->last_write_time(fec) > std::chrono::minutes(1) && !fec)
			std::filesystem::remove(it->path(), fec);
	}
	const std::string name = prefix + std::to_string(ProcessId()) + ".sav";
	file = dir / PathFromUtf8(name);
	gamePath = "Lockstep\\" + name;
	FILE* f = _wfopen(file.wstring().c_str(), L"wb");
	if (!f)
		return false;
	const bool written = fwrite(data.data(), 1, data.size(), f) == data.size();
	if (fclose(f) != 0 || !written) {
		std::filesystem::remove(file, ec);
		printf("LOCKSTEP guest: the host's game can't be written to %s\n", PathToUtf8(file).c_str());
		return false;
	}
	return true;
}

static void RemoveHostFile(const std::filesystem::path& file)
{
	std::error_code ec;
	std::filesystem::remove(file, ec);
}

bool SetUpLockstepGame(Server& server, const nlohmann::json& first, const std::string& startFile, NetLink* localLink, NetLink* hostLink,
	const std::function<bool(nlohmann::json&)>& waitBegin)
{
	// 'P' (no "setup"): the level loads while the host loads its; the start comes after
	const bool prepared = !first.contains("setup");
	if (prepared && !waitBegin)
		return false;
	// the host's map folder: this computer's own when it is the same, else the copy the lobby
	// downloaded (NetMaps.h); neither: this computer can't play the host's game
	if (const std::string mapPath = first.value("mapPath", std::string()), mapHash = first.value("mapHash", std::string()); !mapPath.empty())
		if (!NetMaps::Use(mapPath, mapHash)) {
			printf("LOCKSTEP guest: the host's map %s (%s) isn't here\n", mapPath.c_str(), mapHash.c_str());
			return false;
		}
	server.lockstepGuestClients(first, localLink);
	// a guest who joins the running game: the game as it is on the host (a save made between two
	// steps, loaded as it was: Server::exactPositions), then the turns from there
	if (first.value("snapshot", false)) {
		std::string gamePath;
		std::filesystem::path file;
		if (!WriteHostFile(startFile, "join", gamePath, file))
			return false;
		server.lockstepGuestBegin(first);
		server.exactPositions = true;
		server.loadSaveGame(gamePath.c_str());
		server.exactPositions = false;
		RemoveHostFile(file);
		server.lockstepGuestSnapshot(first);
		printf("LOCKSTEP guest: the game from the host's snapshot at step %u (%zu kB)\n", server.lockNet->step, startFile.size() / 1024);
		server.lockstepGuestStart(first, hostLink);
		RecordLockstepGame(server, first, first.value("level", std::string()));
		return true;
	}
	// a save game: the host's file (Lockstep\start.sav in the user's saved folder)
	std::string start = first.value("level", std::string());
	std::filesystem::path startCopy;
	if (first.value("startFile", false))
		if (!WriteHostFile(startFile, "start", start, startCopy))
			return false;
	server.loadSaveGame(start.c_str());
	if (!startCopy.empty())
		RemoveHostFile(startCopy);
	nlohmann::json waited;
	if (prepared && !waitBegin(waited))
		return false;
	const nlohmann::json& begin = prepared ? waited : first;
	std::string level;
	uint32_t seed = 0;
	std::vector<std::pair<std::string, int>> settings;
	std::vector<QuickSkirmishMenu::Slot> slots;
	if (!QuickSkirmishMenu::readSetupJson(begin.value("setup", std::string()), level, seed, settings, slots))
		return false;
	server.lockstepGuestBegin(begin);
	QuickSkirmishMenu setup;
	setup.replaySetup = true;
	setup.changeSettingsForLevel(level);
	for (const auto& [name, value] : settings)
		setup.setSetting(name, value);
	setup.setSlots(slots);
	setup.forcedWindSeed = begin.value("windSeed", 0);
	// the host's random numbers (startLevel takes "simSeed")
	const nlohmann::json seedBefore = g_settings.value("simSeed", nlohmann::json());
	g_settings["simSeed"] = begin.value("seed", seed);
	setup.applySettings(server);
	if (seedBefore.is_null())
		g_settings.erase("simSeed");
	else
		g_settings["simSeed"] = seedBefore;
	server.lockstepSetupActions(begin.value("setupActions", nlohmann::json::array()));
	server.lockstepGuestStart(begin, hostLink);
	RecordLockstepGame(server, begin, level);
	return true;
}

std::string QuickSkirmishMenu::setupJson(const std::string& level, uint32_t seed) const
{
	nlohmann::json j;
	j["level"] = level;
	j["seed"] = seed;
	nlohmann::json settings = nlohmann::json::array();
	for (const auto& [name, value] : settingLog)
		settings.push_back({ name, value });
	j["settings"] = settings;
	nlohmann::json list = nlohmann::json::array();
	for (const Slot& s : slots)
		list.push_back({ { "type", (int)s.type }, { "general", s.general }, { "client", s.client }, { "name", s.name }, { "colour", s.colour }, { "team", s.team }, { "aiScript", s.aiScript }, { "army", s.army } });
	j["slots"] = list;
	return j.dump(1, ' ', false, nlohmann::json::error_handler_t::replace); // (a guest's name: invalid UTF-8 replaced, never thrown)
}

bool QuickSkirmishMenu::readSetupJson(const std::string& text, std::string& level, uint32_t& seed,
	std::vector<std::pair<std::string, int>>& settings, std::vector<Slot>& slots)
// (a host's or a damaged recording's setup, its values of other types: value() and get() threw;
// nested without end, value()'s copies ran out of stack, which no try catches: NetJson)
try {
	const nlohmann::json j = NetJson::Parse(text);
	if (j.is_discarded() || !j.is_object())
		return false;
	level = j.value("level", std::string());
	seed = j.value("seed", 0u);
	settings.clear();
	for (const auto& s : j.value("settings", nlohmann::json::array()))
		if (s.is_array() && s.size() == 2)
			settings.emplace_back(s[0].get<std::string>(), s[1].get<int>());
	slots.clear();
	for (const auto& s : j.value("slots", nlohmann::json::array())) {
		Slot slot;
		slot.type = (Slot::Type)s.value("type", 1);
		slot.general = s.value("general", std::string());
		slot.aiScript = s.value("aiScript", std::string());
		slot.client = s.value("client", 0);
		slot.name = s.value("name", std::string());
		slot.colour = s.value("colour", 0);
		slot.team = s.value("team", 0);
		// (a host's or a recording's: a client beyond the 255 a turn names grew the client lists to
		// it, billions; a colour is a byte on the network)
		if (slot.client < 0 || slot.client > 255)
			slot.client = 0;
		slot.colour = std::clamp(slot.colour, 0, 255);
		for (const auto& company : s.value("army", nlohmann::json::array()))
			if (company.is_string())
				slot.army.push_back(company.get<std::string>());
		slots.push_back(std::move(slot));
	}
	return !level.empty();
}
catch (const nlohmann::json::exception& e) {
	printf("Skirmish: the setup can't be read: %s\n", e.what());
	return false;
}

void QuickSkirmishMenu::setSetting(const std::string& name, int value)
{
	settingLog.emplace_back(name, value);
	if (environment.apply(name, (float)value))
		return;
	// skirmish maps only: other levels keep the mode chosen for them
	if (name == "mode") {
		if (mode == StandardMode || mode == ValhallaMode)
			mode = (value == 1) ? ValhallaMode : StandardMode;
	}
	else if (name == "startFood") startFood = value;
	else if (name == "startWood") startWood = value;
	else if (name == "startGold") startGold = value;
	else if (name == "populationLimit") populationLimit = value;
	else if (name == "randomiseResources") randomiseResources = value;
	else if (name == "kingPiece") kingPiece = value != 0;
	else if (name == "clearFogOfWar") clearFogOfWar = value != 0;
	else if (name == "allowDiplomacy") allowDiplomacy = value != 0;
	else if (name == "teamReconnaissance") teamReconnaissance = value != 0;
	else if (name == "barbarianTribes") barbarianTribes = value != 0;
	else if (name == "teamPlacement") teamPlacement = value != 0;
	else if (name == "aggressiveAI") aggressiveAI = value != 0;
	else if (name == "cheatMode") cheatMode = value != 0;
	else if (name == "aiGoldExpansion") aiGoldExpansion = value != 0;
	else if (name == "aiFocusAttacks") aiFocusAttacks = value != 0;
	else if (name == "aiEarlyFarms") aiEarlyFarms = value;
	else if (name == "aiFirstBarracks") aiFirstBarracks = value;
	else if (name == "aiAdapt") aiAdapt = value != 0;
	else if (name == "recordGame") recordGame = value != 0;
	else if (name == "aiTakeOver") aiTakeOver = value != 0;
	else if (name == "aiAdvanced") aiAdvanced = std::clamp(value, 0, 3);
	else if (name == "aiLifeline") aiLifeline = value != 0;
	else if (name == "aiFreePeasants") aiFreePeasants = value != 0;
	else if (name == "aiHomeGuard") aiHomeGuard = value != 0;
	else if (name == "aiWar") aiWar = value != 0;
	else if (name == "aiNaval") aiNaval = value != 0;
	else if (name == "aiMinistries") aiMinistries = value != 0;
	else if (name == "aiVision") aiVision = std::clamp(value, 0, 1);
	else if (name == "aiGenerals") aiGenerals = std::clamp(value, 1, 8);
	else if (name == "aiReaction") aiReaction = std::clamp(value, 25, 400);
	else if (name == "aiMinistriesSlots") aiMinistriesSlots = value;
	else if (name == "aiWeather") aiWeather = std::clamp(value, 0, 3);
	else if (name == "aiHumanFocus") aiHumanFocus = std::clamp(value, 10, 100);
	else if (name == "modPolicy") modPolicy = std::clamp(value, 0, 3);
	else if (name == "buildPolicy") buildPolicy = std::clamp(value, 0, 2);
	else if (name == "allowAgents") allowAgents = value != 0;
	else if (name == "allowSpectators") allowSpectators = value != 0;
	else if (name == "maxSpectators") maxSpectators = std::max(0, value);
	else if (name == "spectatorMode") spectatorMode = std::clamp(value, 0, 1);
	else if (name == "spectatorDelay") spectatorDelay = std::clamp(value, 0, (int)Server::MAX_SPECTATOR_DELAY);
	else if (name == "relaySnapshotEvery") relaySnapshotEvery = std::clamp(value, 1, 60);
	else if (name == "pauseMinutes") pauseMinutes = std::clamp(value, 0, 600);
	else if (name == "pauseWindowMinutes") pauseWindowMinutes = std::clamp(value, 1, 600);
	else if (name == "aiMinPeasants") aiMinPeasants = value;
	else if (name == "aiSurplusBuildings") aiSurplusBuildings = value;
	else if (name == "aiSurplusPerBuilding") aiSurplusPerBuilding = (float)value;
	else if (name == "aiLendFarmers") aiLendFarmers = value != 0;
	else if (name == "aiRetreatHealth") aiRetreatHealth = value;
	else if (name == "aiAttackWave") aiAttackWave = value;
	else if (name == "aiWaveGather") aiWaveGather = value != 0;
	else if (name == "aiWaveSiege") aiWaveSiege = value != 0;
	else if (name == "aiWaveFormations") aiWaveFormations = value != 0;
	else if (name == "aiFocusFire") aiFocusFire = value != 0;
	else if (name == "resourcePoints") resourcePoints = value;
	else if (name == "victoryPointLimit") victoryPointLimit = value;
	else if (name == "valhallaModeFood") valhallaModeFood = value;
	else if (name == "unitLives") unitLives = value;
	else if (name == "capturableFlags") capturableFlags = value;
}

// A level (.lvl, or a wkbai map folder's .wkbai), not a save game
static bool IsNewLevel(std::string_view levelName)
{
	const auto dotPosition = levelName.rfind('.');
	return dotPosition != levelName.npos && (StrCICompare(levelName.substr(dotPosition + 1), "lvl") == 0
		|| StrCICompare(levelName.substr(dotPosition + 1), "wkbai") == 0);
}

bool QuickSkirmishMenu::StartsPaused(std::string_view levelName, bool singlePlayer)
{
	return singlePlayer && IsNewLevel(levelName) && !IsTutorial(levelName) && g_settings.value("startPaused", false);
}

bool QuickSkirmishMenu::IsTutorial(std::string_view levelName)
{
	const char* tutorialNames[] = {
		"Advanced Economy.lvl",
		"Advanced Military.lvl",
		"Basic Economy.lvl",
		"Basic Military.lvl",
		"Interactive Tutorial.lvl"
	};
	for (const auto& tutoName : tutorialNames)
		if (StrCICompare(levelName, tutoName) == 0)
			return true;
	return false;
}

void QuickSkirmishMenu::changeSettingsForLevel(std::string_view levelName)
{
	// If it is not a LVL (such as SAV), then always use DevMode (to not restart the level).
	if (!IsNewLevel(levelName)) {
		mode = DevMode;
		return;
	}

	// Tutorial
	if (IsTutorial(levelName)) {
		mode = CampaignMode;
		return;
	}

	// Original Campaign level
	if (StrCICompare(levelName, "Prologue.lvl") == 0) {
		mode = CampaignMode;
		return;
	}
	if (std::regex_search(levelName.begin(), levelName.end(), std::regex("Level \\d+ - ", std::regex_constants::icase))) {
		mode = CampaignMode;
		return;
	}

	// Battles Campaign level (a Kingmaker province, CH2_<Province>.lvl and its _Multi variant):
	// Campaign mode only when it is played from the campaign map. The original plays the same
	// levels as skirmish and multiplayer maps (WKB.exe unlocks a conquered province's map for
	// them, 0x6f0d20), and then the level item "Skirmish Campaign Level" stays 0, so the
	// province script's campaign parts (the intro, the campaign resources, the conquest
	// ending) don't run. In Campaign mode wkbai sets it to 1.
	if (StrCICompare(levelName.substr(0, 4), "CH2_") == 0 && campaignProfile) {
		mode = CampaignMode;
		return;
	}
	// a node of another campaign (campaign.json, a mod's): its level from the campaign map
	if (campaignProfile && !campaignLevel.empty() && StrCICompare(levelName, campaignLevel) == 0) {
		mode = CampaignMode;
		return;
	}

	// Otherwise it is a regular skirmish map level
	if (mode != ValhallaMode) {
		mode = StandardMode;
	}
}

void QuickSkirmishMenu::applySettings(Server& server)
{
	auto setItemByName = [&server](ServerGameObject* obj, const char* name, float value) {
		int item = server.gameSet->items.names.getIndex(name);
		if (item != -1) {
			obj->setItem(item, value);
		}
		};

	ServerGameObject* level = server.getLevel();
	const bool isWKBattles = server.gameSet->version == GameSet::GSVERSION_WKBATTLES;
	std::vector<SrvGORef> aiPlayers; // the AI players, in a game without any human
	std::vector<uint32_t> positionIds; // the player at each start position (the slots')

	if (mode == StandardMode) {
		for (auto& [objType, objList] : level->children) {
			for (auto* comObj : objList) {
				ServerGameObject* obj = comObj->dyncast<ServerGameObject>();
				if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER) {
					obj->setItem(Tags::PDITEM_FOOD, startFood);
					obj->setItem(Tags::PDITEM_WOOD, startWood);
					obj->setItem(Tags::PDITEM_GOLD, startGold);
					setItemByName(obj, "Total Population Count", populationLimit);

					if (isWKBattles) {
						setItemByName(obj, "King Piece Lose Condition Set", kingPiece);
						setItemByName(obj, "Diplomacy Enabled", allowDiplomacy);
					}
					else {
						setItemByName(obj, "Lose on Manor Destroyed", loseOnManorDestroyed);
					}
				}
			}
		}

		if (isWKBattles) {
			setItemByName(level, "Amount of Resources", randomiseResources);
			setItemByName(level, "Random Barbarians Chosen", barbarianTribes);
		}
	}

	if (mode == ValhallaMode && isWKBattles) {
		setItemByName(level, "Valhalla Mode Chosen", 1.0f);
		setItemByName(level, "Number of Capturable Flags", capturableFlags);

		for (auto& [objType, objList] : level->children) {
			for (auto* comObj : objList) {
				ServerGameObject* obj = comObj->dyncast<ServerGameObject>();
				if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER) {
					setItemByName(obj, "Valhalla Resource Points", resourcePoints);
					setItemByName(obj, "Victory Time Limit", victoryPointLimit);
					setItemByName(obj, "Food", valhallaModeFood);
					// 0 is "Infinite": -1, the scripts' "lives option not chosen" (WKB.exe 0x7a5ce0)
					setItemByName(obj, "No. Of Lives Left", unitLives > 0 ? (float)unitLives : -1.0f);

				}
			}
		}
	}

	if (mode == CampaignMode) {
		const GameObjBlueprint* userBlueprint = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_USER, "Default");
		ServerGameObject* firstPlayerObject = server.findObject(1027);

		// the campaign's named flags (step 17.11), read and set by the mission's scripts
		if (campaignProfile)
			server.campaignFlags = campaignFlags;
		if (userBlueprint && firstPlayerObject) {
			ServerGameObject* userObject = server.createObject(userBlueprint);
			userObject->setParent(firstPlayerObject);

			if (isWKBattles && campaignProfile && !campaignUserItems.empty()) {
				// carried over from the provinces conquered before
				setItemByName(level, "Skirmish Campaign Level", 1.0f);
				for (const auto& [item, value] : campaignUserItems)
					setItemByName(userObject, item.c_str(), value);
			}
			else if (isWKBattles) {
				setItemByName(level, "Skirmish Campaign Level", 1.0f);
				setItemByName(userObject, "Food", startFood);
				setItemByName(userObject, "Wood", startWood);
				setItemByName(userObject, "Gold", startGold);
				setItemByName(userObject, "Total Population Count", populationLimit);
				setItemByName(userObject, "Pagan Tech Level", battlesCampaignPaganTechLevel);
				setItemByName(userObject, "Imperial Tech Level", battlesCampaignImperialTechLevel);
				setItemByName(userObject, "Renaissance Tech Level", battlesCampaignRenaissanceTechLevel);
			}
			else {
				setItemByName(userObject, "Chosen Celestial", originalCampaignCelestialPath);
			}
		}
	}

	if (mode != DevMode && isWKBattles && !slots.empty()) {
		// The map's start positions in the order of their player ids
		auto* humanPlayer = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_PLAYER, "Human Player");
		std::vector<ServerGameObject*> players;
		if (auto it = server.getLevel()->children.find(humanPlayer); it != server.getLevel()->children.end())
			for (CommonGameObject* obj : it->second)
				players.push_back(obj->dyncast<ServerGameObject>());
		std::sort(players.begin(), players.end(), [](auto* a, auto* b) { return a->id < b->id; });
		for (ServerGameObject* p : players)
			positionIds.push_back(p->id);

		// The AI Generals: the PLAYER blueprints "... Kingmaker" (AI_Personalities.gsf)
		std::vector<const GameObjBlueprint*> generals;
		const auto& playerTypes = server.gameSet->objBlueprints[Tags::GAMEOBJCLASS_PLAYER];
		for (size_t i = 0; i < playerTypes.size(); i++) {
			const std::string& name = playerTypes.names.getString(i);
			if (name.size() > 10 && StrCICompare(std::string_view(name).substr(name.size() - 10), " Kingmaker") == 0)
				generals.push_back(&playerTypes[i]);
		}

		// Team Placement (the lobby's switch): the members of a team start at neighbouring
		// positions. The positions go round the map's centre (by where each player's buildings
		// stand); the players take them in that order, team by team (no team: last, each alone).
		// A replay's slots were placed so already.
		if (teamPlacement && !replaySetup && players.size() > 1) {
			const bool anyTeam = std::any_of(slots.begin(), slots.end(), [](const Slot& s) { return s.type != Slot::EMPTY && s.team > 0; });
			if (anyTeam) {
				const auto area = server.terrain ? server.terrain->getPlayableArea() : std::make_pair(0.0f, 0.0f);
				const Vector3 centre(area.first * 0.5f, 0.0f, area.second * 0.5f);
				std::vector<std::pair<float, size_t>> ring; // angle round the centre, position index
				for (size_t i = 0; i < players.size(); i++) {
					// its buildings' middle, else its units' (a map that starts without buildings)
					Vector3 buildings, units;
					int nb = 0, nu = 0;
					// (the units may be in armies or formations)
					auto walk = [&](CommonGameObject* o, auto& self) -> void {
						for (const auto& [type, children] : o->children)
							for (CommonGameObject* c : children) {
								if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) { buildings += c->position; nb++; }
								else if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) { units += c->position; nu++; }
								self(c, self);
							}
					};
					walk(players[i], walk);
					const Vector3 at = nb ? buildings / (float)nb : nu ? units / (float)nu : centre;
					ring.emplace_back(std::atan2(at.x - centre.x, at.z - centre.z), i);
				}
				std::stable_sort(ring.begin(), ring.end());
				std::vector<Slot> playing;
				for (size_t r = 0; r < ring.size(); r++)
					if (ring[r].second < slots.size() && slots[ring[r].second].type != Slot::EMPTY)
						playing.push_back(slots[ring[r].second]);
				std::stable_sort(playing.begin(), playing.end(), [](const Slot& a, const Slot& b) {
					const int ta = a.team > 0 ? a.team : 1000, tb = b.team > 0 ? b.team : 1000;
					return ta < tb; });
				std::vector<Slot> placed(std::max(slots.size(), players.size()));
				for (Slot& s : placed)
					s.type = Slot::EMPTY;
				for (size_t r = 0; r < ring.size() && r < playing.size(); r++)
					placed[ring[r].second] = playing[r];
				for (size_t i = 0; i < placed.size(); i++)
					if (placed[i].type == Slot::EMPTY && i < slots.size())
						placed[i].colour = slots[i].colour;
				placed.resize(slots.size());
				slots = std::move(placed);
				for (size_t i = 0; i < slots.size(); i++)
					printf("Team Placement: position %zu: type %d team %d\n", i + 1, (int)slots[i].type, slots[i].team);
			}
		}

		// no guest keeps the player the level gave it by its order (one with no position would
		// control an AI's player): the slots say who plays where
		for (size_t i = 1; i < server.clientPlayerObjects.size(); i++)
			server.setClientPlayerControl((int)i, 0);
		bool humanPlaced = false, guestPlaced = false;
		std::vector<std::pair<ServerGameObject*, int>> playing; // with their teams
		for (size_t i = 0; i < players.size(); i++) {
			const Slot slot = i < slots.size() ? slots[i] : Slot{};
			ServerGameObject* player = players[i];
			if (slot.type == Slot::EMPTY) {
				// nobody plays here: the player goes with its units and buildings
				printf("Skirmish: position %zu (player %u): empty\n", i + 1, player->id);
				server.deleteObject(player);
				continue;
			}
			if (slot.type == Slot::HUMAN && !humanPlaced) {
				server.setClientPlayerControl(0, player->id);
				humanPlaced = true;
				if (!slot.name.empty())
					player->setName(slot.name);
				printf("Skirmish: position %zu (player %u): human\n", i + 1, player->id);
			}
			else if (slot.type == Slot::GUEST && slot.client > 0 && (replaySetup || slot.client < (int)server.clientLinks.size())) {
				server.setClientPlayerControl(slot.client, player->id);
				guestPlaced = true;
				if (!slot.name.empty())
					player->setName(slot.name);
				printf("Skirmish: position %zu (player %u): guest %d\n", i + 1, player->id, slot.client);
			}
			else {
				aiPlayers.emplace_back(player);
				const GameObjBlueprint* general = slot.general.empty() ? nullptr
					: server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_PLAYER, slot.general);
				if (!general && !generals.empty())
					general = generals[rand() % generals.size()];
				// the one chosen, for a recording's setup
				if (general && i < slots.size())
					slots[i].general = general->name;
				if (i < slots.size() && !slots[i].aiScript.empty())
					server.aiScripts[player->id] = slots[i].aiScript;
				if (general) {
					player->convertTo(general);
					printf("Skirmish: position %zu (player %u): %s\n", i + 1, player->id, general->name.c_str());
				}
				// renamed in the lobby (Rename)
				if (!slot.name.empty())
					player->setName(slot.name);
			}
			if (slot.colour > 0)
				player->setColor(slot.colour);
			// Valhalla: the companies the player enlisted, each one's PLAYER_START_SEQUENCE run on
			// it (raising "<company> Spawn": Valhalla Mode.cpp musters them at its Manor on level
			// start), as WKB.exe's lobby does
			if (mode == ValhallaMode && (slot.type == Slot::HUMAN || slot.type == Slot::GUEST))
				for (const std::string& name : slot.army) {
					const int c = server.gameSet->companies.names.getIndex(name);
					if (c < 0) {
						printf("Valhalla: no company \"%s\"\n", name.c_str());
						continue;
					}
					SrvScriptContext ctx(&server, player);
					server.gameSet->companies[c].playerStartSequence.run(&ctx);
					printf("Valhalla: player %u enlisted %s\n", player->id, name.c_str());
				}
			playing.emplace_back(player, slot.team);
		}
		if (humanPlaced || guestPlaced)
			aiPlayers.clear();

		// Teams: allied within a team, enemies to everyone else (the map's own diplomacy when no
		// teams are chosen)
		const bool anyTeam = std::any_of(playing.begin(), playing.end(), [](const auto& p) { return p.second > 0; });
		const int allied = server.gameSet->diplomaticStatuses.names.getIndex("Allied");
		const int enemy = server.gameSet->diplomaticStatuses.names.getIndex("Enemy");
		if (anyTeam && allied >= 0 && enemy >= 0)
			for (size_t a = 0; a < playing.size(); a++)
				for (size_t b = a + 1; b < playing.size(); b++) {
					const bool sameTeam = playing[a].second > 0 && playing[a].second == playing[b].second;
					server.setDiplomaticStatus(playing[a].first, playing[b].first, sameTeam ? allied : enemy);
					printf("Skirmish: players %u and %u %s\n", playing[a].first->id, playing[b].first->id, sameTeam ? "allied" : "enemies");
				}
		// Diplomacy as WKB.exe's lobby sets it (0x7a5f54): with Allow Diplomacy and no teams the
		// players may change their relations ("Disallow Diplomacy" 0, everyone's "Diplomacy
		// Enabled" 1); otherwise not, and with teams "Teams Selected" (tributes between team mates)
		if (isWKBattles) {
			const bool open = allowDiplomacy && !anyTeam;
			setItemByName(level, "Disallow Diplomacy", open ? 0.0f : 1.0f);
			setItemByName(level, "Teams Selected", anyTeam ? 1.0f : 0.0f);
			for (const auto& [player, team] : playing)
				setItemByName(player, "Diplomacy Enabled", open ? 1.0f : 0.0f);
		}
	}
	else if (mode != DevMode && isWKBattles) {
		auto* humanPlayer = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_PLAYER, "Human Player");
		const char* aiPlayerNames[] = {
			"Ignis the Lord Protector Kingmaker",
			"Xaphan the Keeper of the Furnace Kingmaker",
			"Grand Duke Guiscard Kingmaker",
			"Lukius, the Iron Priest Kingmaker",
			"Marjoria, War Queen of the Dawn Kingmaker",
			"Princess Sumarya the Vengeful Kingmaker",
			"Katkerry Gan Kingmaker",
			"Ichthyus Granitas Kingmaker",
		};
		int remainingAiTypes = std::size(aiPlayerNames);
		auto playerList = server.getLevel()->children.at(humanPlayer);
		for (auto& obj : playerList) {
			if (obj->id == 1027)
				continue;
			int aiTypeIndex = rand() % remainingAiTypes;
			const char* aiName = aiPlayerNames[aiTypeIndex];
			std::swap(aiPlayerNames[aiTypeIndex], aiPlayerNames[remainingAiTypes - 1]);
			remainingAiTypes -= 1;
			if (remainingAiTypes == 0) {
				remainingAiTypes = std::size(aiPlayerNames);
			}

			auto* aiPlayer = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_PLAYER, aiName);
			if (aiPlayer) {
				obj->dyncast<ServerGameObject>()->convertTo(aiPlayer);
			}
		}
	}

	// Team Reconnaissance: every player starts with the Shared Vision research done ("Reconnaissance
	// Upgrade Status" 2, as Reconnaissance.cpp's research sets it), so allies see what each other
	// sees (FogOfWar); the item is the players', kept by the save game
	if (teamReconnaissance && isWKBattles && !campaignProfile)
		for (auto& [objType, objList] : level->children)
			for (auto* comObj : objList)
				if (ServerGameObject* obj = comObj->dyncast<ServerGameObject>(); obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER)
					setItemByName(obj, "Reconnaissance Upgrade Status", 2.0f);
	// the game's settings: a save game keeps those it was saved with (Server::loadSaveGame,
	// <save>.ai.txt; the play test: a loaded game lost its cheat mode, so F9 stopped working)
	if (!server.settingsFromSave) {
		server.clearFogOfWar = clearFogOfWar;
		server.teamReconnaissance = teamReconnaissance;
		server.aggressiveAI = aggressiveAI;
		// cheat mode (the F9 panel): a skirmish against the AI only, not with guests, not the campaign
		server.cheatMode = cheatMode && !campaignProfile
			&& std::none_of(slots.begin(), slots.end(), [](const Slot& s) { return s.type == Slot::GUEST; });
		server.aiGoldExpansion = aiGoldExpansion;
		server.aiFocusAttacks = aiFocusAttacks;
		server.aiEarlyFarms = aiEarlyFarms;
		server.aiFirstBarracks = aiFirstBarracks;
		server.aiAdapt = aiAdapt;
		server.aiTakeOver = aiTakeOver;
		server.aiAdvanced = aiAdvanced;
		server.aiLifeline = aiLifeline;
		server.aiFreePeasants = aiFreePeasants && mode != ValhallaMode; // (Valhalla has no peasants)
		server.aiHomeGuard = aiHomeGuard;
		server.aiWar = aiWar;
		server.aiNaval = aiNaval;
		server.aiMinistries = aiMinistries;
		server.aiVision = aiVision;
		server.aiGenerals = aiGenerals;
		server.aiReaction = aiReaction;
		server.aiMinistriesSlots = aiMinistriesSlots;
		// "aiMinistriesSlots" names start positions (the lobby's AI choice per position, bit 0 the
		// first); Ministries::update counts the players there are (by id, not the Neutral Player).
		// An empty position's player is gone, so the bits go over to the players' places in that count.
		if (aiMinistries && aiMinistriesSlots != 0 && !positionIds.empty()) {
			std::vector<uint32_t> live;
			for (const auto& [type, children] : level->children)
				for (CommonGameObject* child : children) {
					ServerGameObject* p = child->dyncast<ServerGameObject>();
					if (p->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && p->blueprint->name != "Neutral Player" && !p->deleted)
						live.push_back(p->id);
				}
			std::sort(live.begin(), live.end());
			int mask = 0;
			for (size_t i = 0; i < positionIds.size() && i < 31; i++)
				if ((aiMinistriesSlots >> i) & 1)
					if (auto it = std::find(live.begin(), live.end(), positionIds[i]); it != live.end() && it - live.begin() < 31)
						mask |= 1 << (it - live.begin());
			server.aiMinistriesSlots = mask;
			// (none of them plays: no ministries, not every AI's)
			if (mask == 0)
				server.aiMinistries = false;
			printf("Skirmish: ministry AI at positions 0x%x, players 0x%x\n", aiMinistriesSlots, mask);
		}
		server.aiWeather = aiWeather;
		server.aiHumanFocus = aiHumanFocus;
		server.modPolicy = modPolicy;
		server.buildPolicy = buildPolicy;
		server.allowAgents = allowAgents;
		server.allowSpectators = allowSpectators;
		server.maxSpectators = maxSpectators;
		server.spectatorMode = spectatorMode;
		server.spectatorDelay = spectatorDelay;
		server.relaySnapshotEvery = relaySnapshotEvery;
		server.pauseMinutes = pauseMinutes;
		server.pauseWindowMinutes = pauseWindowMinutes;
		server.aiMinPeasants = aiMinPeasants;
		server.aiSurplusBuildings = aiSurplusBuildings;
		server.aiSurplusPerBuilding = (float)aiSurplusPerBuilding;
		server.aiLendFarmers = aiLendFarmers;
		server.aiRetreatHealth = aiRetreatHealth / 100.0f;
		server.aiAttackWave = aiAttackWave;
		server.aiWaveGather = aiWaveGather;
		server.aiWaveSiege = aiWaveSiege;
		server.aiWaveFormations = aiWaveFormations;
		server.aiFocusFire = aiFocusFire;
	}
	else if (server.clientLinks.size() > 1)
		server.cheatMode = false; // (never with guests)
	if (mode != DevMode) {
		// a new game: the day and night, seasons and weather as set (a save game keeps its own)
		server.environment.reset();
		// (none in the campaign: its levels play as the original's, whatever the skirmish set)
		server.environment.settings = campaignProfile ? EnvironmentSettings() : environment;
		// a campaign's own environment for the node (campaign.json's blocks and calendar), then
		// the map's latitude and climate resolved as for any game; none for Kingmaker
		if (campaignProfile && !campaignEnvironment.empty()) {
			int applied = 0;
			for (const auto& [name, value] : campaignEnvironment)
				applied += server.environment.settings.apply(name, value) ? 1 : 0;
			printf("Campaign: %d of the campaign's environment settings applied\n", applied);
			MapFolder::ResolveMapEnvironment(server.mapFile, server.environment.settings);
		}
		// a wkbai map folder's own defaults (map.json "environment", MapFolder.h), where the lobby
		// left a setting at its default
		if (!campaignProfile && MapFolder::IsMapPath(server.mapFile))
			MapFolder::ApplyEnvironmentDefaults(server.mapFile, server.environment.settings);
		// an original map's latitude, and the lobby's "the map's" climate (MapFolder.h)
		if (!campaignProfile)
			MapFolder::ResolveMapEnvironment(server.mapFile, server.environment.settings);
		// the natural moon starts at the phase it had on the first day of the starting season in
		// the year 1000 (unless the settings gave one), saved with the game
		if (server.environment.settings.moonStart < 0.0f)
			server.environment.settings.moonStart = HistoricMoonAge(server.environment.settings.startSeason);
		// the wind's seed (Wind.h: its prevailing direction, its swings and gusts), chosen now and
		// kept in the settings (saved, recorded), outside the simulation's random numbers
		if (forcedWindSeed)
			server.environment.settings.windSeed = forcedWindSeed;
		else if (server.environment.settings.wind != 0 && server.environment.settings.windSeed == 0)
			server.environment.settings.windSeed = 1 + (int)(std::random_device{}() % 16777214u);
		server.environment.trace = g_settings.value("environmentTrace", false);
		if (const nlohmann::json force = g_settings.value("environmentForce", nlohmann::json()); force.is_object()) {
			server.environment.forceWeather = force.value("weather", -1);
			server.environment.forceWaterRise = force.value("waterRise", -1000.0f);
			server.environment.forceWaterRiseNow = force.value("waterRiseNow", false);
			server.environment.forceSnowCover = force.value("snowCover", -1.0f);
			server.environment.forceIce = force.value("ice", -1.0f);
			if (force.contains("fireAt") && force["fireAt"].is_array() && force["fireAt"].size() == 3) {
				server.environment.forceFireX = force["fireAt"][0].get<float>();
				server.environment.forceFireZ = force["fireAt"][1].get<float>();
				server.environment.forceFireAt = force["fireAt"][2].get<float>();
			}
			if (force.contains("lightningAt") && force["lightningAt"].is_array() && force["lightningAt"].size() == 3) {
				server.environment.forceLightningX = force["lightningAt"][0].get<float>();
				server.environment.forceLightningZ = force["lightningAt"][1].get<float>();
				server.environment.forceLightningAt = force["lightningAt"][2].get<float>();
			}
		}
		server.startLevel();
		// Without a human player, "Set AI Difficulty Level" (On Level Start) sets a Conscript or
		// Veteran AI's population limit to a part of the human's, i.e. to 0: that AI then wants no
		// peasants and never trains any. The original's skirmish always has a human; AI-only games
		// (wkbre2's lobby, the headless AI test) give such an AI the skirmish's limit.
		for (const SrvGORef& ref : aiPlayers)
			if (ServerGameObject* player = ref.get())
				if (const int item = server.gameSet->items.names.getIndex("Total Population Count"); item >= 0 && player->getItem(item) <= 0.0f) {
					player->setItem(item, (float)populationLimit);
					printf("Skirmish: AI-only game, player %u gets population limit %d\n", player->id, populationLimit);
				}
	}
}
