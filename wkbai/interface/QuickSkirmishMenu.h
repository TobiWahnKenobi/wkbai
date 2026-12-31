#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <functional>
#include "../Environment.h"
#include <nlohmann/json_fwd.hpp>

class Server;
struct NetLink;

// A lockstep game's guest (Server::LockNet): its server set up as the host's from the host's start
// ('B', Server::lockstepHostStart): its clients, the level, the lobby's settings and places with
// the host's seed, then lockstepGuestStart. false: the start can't be read.
// startFile: a save game's start, the file the host sent ('F')
// (begin: the start, 'B'; or the level to load, 'P': then waitBegin gives the start once loaded)
bool SetUpLockstepGame(Server& server, const nlohmann::json& begin, const std::string& startFile, NetLink* localLink, NetLink* hostLink,
	const std::function<bool(nlohmann::json&)>& waitBegin = {});

class QuickSkirmishMenu
{
public:
	QuickSkirmishMenu() = default;

	void imguiWindow();
	void changeSettingsForLevel(std::string_view levelName);
	// A tutorial's level: played in campaign mode, but no mission
	static bool IsTutorial(std::string_view levelName);
	// "startPaused" (wkconfig.json, the lobby's and the campaign map's switch; off at first): whether
	// this game waits for the player to unpause (Server::holdStart). A new skirmish or mission in
	// single player only: not a multiplayer game, a save game or a tutorial
	static bool StartsPaused(std::string_view levelName, bool singlePlayer);
	void applySettings(Server& server);

	// Who plays at each start position of the map (the level's players in the order of their
	// ids), as chosen in the skirmish menu
	struct Slot {
		enum Type { HUMAN, AI, EMPTY, GUEST } type = AI;
		std::string general; // AI: an AI General (PLAYER blueprint); empty: a random one
		int client = 0;      // GUEST: the server's client index of the multiplayer guest
		std::string name;    // multiplayer: the human's player name (kept in save games)
		int colour = 0;      // player colour index (1 blue ... 8 brown); 0: the map's
		int team = 0;        // 0: no team
		std::string aiScript; // AI: its Lua AI (LuaAI\<name>.lua); empty: none
		// HUMAN, GUEST in Valhalla: the companies enlisted (COMPANY names, one per enlistment)
		std::vector<std::string> army;
	};
	void setSlots(std::vector<Slot> newSlots) { slots = std::move(newSlots); }
	// A campaign (Campaign.h; Kingmaker or a mod's): the USER object's items from the player's
	// profile (none: a new one), the node's level (played in campaign mode), and the environment
	// settings the campaign gives it (Campaigns::NodeEnvironment; none for Kingmaker)
	bool campaignProfile = false;
	std::map<std::string, float> campaignUserItems;
	std::string campaignLevel;
	std::vector<std::pair<std::string, float>> campaignEnvironment;
	// the campaign's named flags (the profile's; step 17.11), given to the server's campaignFlags
	std::map<std::string, float> campaignFlags;
	// A game setting by name, as the skirmish menu sends them ("startFood", "mode", ...)
	void setSetting(const std::string& name, int value);

	bool recordGame = false; // the game is recorded (Server::startRecording) when it starts
	// A game recording's setup (setup.json): the level, the settings as set, the slots with the
	// AI Generals chosen at random filled in (applySettings does that), so that a replay sets up
	// the same game. replaySetup: guests' positions stay theirs without their clients connected.
	std::string setupJson(const std::string& level, uint32_t seed) const;
	static bool readSetupJson(const std::string& text, std::string& level, uint32_t& seed,
		std::vector<std::pair<std::string, int>>& settings, std::vector<Slot>& slots);
	bool replaySetup = false;
	int forcedWindSeed = 0; // the wind's seed (a lockstep game's guest: the host's); 0: chosen at random
	std::vector<std::pair<std::string, int>> settingLog; // setSetting's calls, in order
	// the level chosen plays in campaign mode (a tutorial, a province from the campaign map)
	bool isCampaignMode() const { return mode == CampaignMode; }
private:
	enum GameMode {
		DevMode,
		StandardMode,
		ValhallaMode,
		CampaignMode
	};
	GameMode mode = DevMode;

	// the original's skirmish defaults, as the front end's (FrontEndUI.lua): the headless AI test
	// plays with these, and with 800 population the Kingmaker AI wanted 320 peasants before it would
	// turn to war
	int startFood = 500;
	int startWood = 500;
	int startGold = 200;
	int populationLimit = 200;
	int randomiseResources = 2; // Medium, the front end's default (0: the map's own resources only)
	int loseOnManorDestroyed = 1;
	bool kingPiece = false;
	bool clearFogOfWar = false;
	bool allowDiplomacy = false;
	bool teamReconnaissance = false;
	bool barbarianTribes = false;
	// the members of a team start at neighbouring positions (applySettings)
	bool teamPlacement = false;
	bool aggressiveAI = true; // Server::aggressiveAI
	bool cheatMode = false;   // Server::cheatMode (a skirmish against the AI only)
	bool aiGoldExpansion = false; // Server::aiGoldExpansion
	bool aiFocusAttacks = true; // Server::aiFocusAttacks
	int aiEarlyFarms = 0; // Server::aiEarlyFarms
	int aiFirstBarracks = 90; // Server::aiFirstBarracks
	bool aiAdapt = true; // Server::aiAdapt
	bool aiTakeOver = true; // Server::aiTakeOver
	int aiAdvanced = 0; // Server::aiAdvanced
	bool aiLifeline = true; // Server::aiLifeline
	bool aiFreePeasants = true; // Server::aiFreePeasants
	bool aiHomeGuard = true; // Server::aiHomeGuard
	bool aiWar = true; // Server::aiWar
	bool aiNaval = true; // Server::aiNaval
	bool aiMinistries = false; // Server::aiMinistries
	int aiVision = 0; // Server::aiVision
	int aiGenerals = 4; // Server::aiGenerals
	int aiReaction = 100; // Server::aiReaction
	int aiMinistriesSlots = 0; // Server::aiMinistriesSlots
	int aiWeather = 1; // Server::aiWeather
	int aiHumanFocus = 50; // Server::aiHumanFocus
	int modPolicy = 0; // Server::modPolicy
	int buildPolicy = 1; // Server::buildPolicy
	bool allowAgents = true; // Server::allowAgents
	bool allowSpectators = false; int maxSpectators = 4; // Server::allowSpectators, maxSpectators
	int spectatorMode = 0, spectatorDelay = 120, relaySnapshotEvery = 5; // Server's (the spectator relay)
	int pauseMinutes = 5, pauseWindowMinutes = 30; // Server::pauseMinutes, pauseWindowMinutes
	int aiMinPeasants = 40; // Server::aiMinPeasants
	int aiSurplusBuildings = 3, aiSurplusPerBuilding = 800; // Server::aiSurplusBuildings, aiSurplusPerBuilding
	bool aiLendFarmers = true; // Server::aiLendFarmers
	int aiRetreatHealth = 0; // Server::aiRetreatHealth, in percent (0: off)
	int aiAttackWave = 50; // Server::aiAttackWave (0: off)
	bool aiWaveGather = false; // Server::aiWaveGather
	bool aiWaveSiege = false; // Server::aiWaveSiege
	bool aiWaveFormations = true; // Server::aiWaveFormations
	bool aiFocusFire = true; // Server::aiFocusFire
	EnvironmentSettings environment; // Server::environment (wkbai's day and night, seasons, weather)

	int resourcePoints = 2500;
	int victoryPointLimit = 10000;
	int valhallaModeFood = 20000;
	int unitLives = 0;
	int capturableFlags = 4;

	int originalCampaignCelestialPath = 0;
	int battlesCampaignImperialTechLevel = 0;
	int battlesCampaignPaganTechLevel = 0;
	int battlesCampaignRenaissanceTechLevel = 0;

	// none chosen: player 1 is the human, the others random AI Generals
	std::vector<Slot> slots;
};