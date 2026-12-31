// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "QuickStartMenu.h"
#include "../UpdateCheck.h"
#include "../Localization.h"
#include "../MapFolder.h"
#include "../NetMaps.h"
#include "KeyBindings.h"
#include "../util/LoadingProgress.h"
#include "../file.h"
#include "../imgui/imgui.h"
#include "../imguiimpl.h"
#include "../window.h"
#include "../gfx/renderer.h"
#include <SDL3/SDL_keycode.h>

#include "../server.h"
#include "../client.h"
#include "../network.h"
#include <SDL3/SDL_timer.h>
#include <filesystem>
#include "ClientInterface.h"
#include "ServerDebugger.h"
#include "../SoundPlayer.h"
#include "../netenetlink.h"
#include "../matchmaking/Matchmaking.h"
#include "../matchmaking/EnetTransport.h"
#include "RelayProtocol.h"

#ifdef HAS_DISCORD
#include <discord_rpc.h>
#endif

#include "../settings.h"
#include <nlohmann/json.hpp>
#include "../util/NetJson.h"

#include <thread>
#include "../platform.h"
#include "../util/FrameStats.h"
#include "PlayerBenchmark.h"
#include <tracy/Tracy.hpp>
#include <algorithm>
#include <cctype>
#include "../util/StriCompare.h"
#include "CampaignProfile.h"
#include "../Campaign.h"
#include "../Mission.h"
#include "IntroVideo.h"
#include "../gameset/gameset.h"
#include <atomic>
#include <fstream>

namespace {
#ifdef HAS_DISCORD
	bool g_discordRpcEnabled = false;
	void initDiscordRPC() {
		if (!g_settings.value<bool>("discord-rpc", false)) return;
		static DiscordEventHandlers deh;
		deh.ready = [](const DiscordUser* request) {
			printf("Discord-RPC: Hello %s!\n", request->username);
		};
		deh.disconnected = [](int errorCode, const char* message) {
			printf("Discord-RPC: Disconnected %i, %s\n", errorCode, message);
		};
		deh.errored = [](int errorCode, const char* message) {
			printf("Discord-RPC: Error %i, %s\n", errorCode, message);
		};
		deh.joinGame = nullptr;
		deh.spectateGame = nullptr;
		deh.joinRequest = nullptr;

		Discord_Initialize("885838737379045377", &deh, 0, nullptr);
		g_discordRpcEnabled = true;
	}

	void updateDiscordRPC(const char* state, const char* details) {
		if (!g_discordRpcEnabled) return;
		DiscordRichPresence rp;
		memset(&rp, 0, sizeof(DiscordRichPresence));
		rp.state = state;
		rp.details = details;
		rp.largeImageKey = "peasont_color_0";
		rp.largeImageText = details;
		rp.smallImageKey = "peasont_color_0";
		rp.smallImageText = "Player X";
		rp.startTimestamp = time(nullptr);
		Discord_UpdatePresence(&rp);
	}

	void runDiscordCallbacks() {
		if (!g_discordRpcEnabled) return;
		Discord_RunCallbacks();
	}

	void closeDiscordRPC() {
		if (!g_discordRpcEnabled) return;
		Discord_Shutdown();
	}
#else
	void initDiscordRPC() {}
	void updateDiscordRPC(const char* state, const char* details) {}
	void runDiscordCallbacks() {}
	void closeDiscordRPC() {}
#endif
}

QuickStartMenu::QuickStartMenu(IRenderer* gfx) : gfx(gfx)
{
	refreshSaveGames();
	
	newSession();

	initDiscordRPC();
	updateDiscordRPC("In menu", nullptr);
	Matchmaking::get().init();

	// test runs: "benchmark": { ..., "replay": "<recording>" } plays a recording (saved\Recordings)
	const std::string benchReplay = BenchmarkEnabled() ? g_settings.value("benchmark", nlohmann::json::object()).value("replay", std::string()) : std::string();
	if (!benchReplay.empty())
		handleRequest({ "replay", benchReplay });
	else if (BenchmarkEnabled()) {
		auto it = std::find(savegames.begin(), savegames.end(), BenchmarkSaveGame());
		if (it != savegames.end()) {
			savselected = it - savegames.begin();
			skirmishMenu.changeSettingsForLevel(*it);
			modeChosen = MODE_SINGLEPLAYER;
			// test runs: "benchmark": { ..., "slots": "H|A:<AI General>|E" } as chosen in the skirmish menu
			const std::string slots = g_settings.value("benchmark", nlohmann::json::object()).value("slots", std::string());
			if (!slots.empty())
				handleRequest({ "slots", slots });
			// test runs: "benchmark": { ..., "skirmishSettings": { "<name>": <value>, ... } } as set in
			// the lobby (the day and night, seasons and weather: "seasons": 1, ...)
			const nlohmann::json lobby = g_settings.value("benchmark", nlohmann::json::object()).value("skirmishSettings", nlohmann::json::object());
			if (lobby.is_object())
				for (const auto& [name, value] : lobby.items())
					if (value.is_number())
						skirmishMenu.setSetting(name, value.get<int>());
		}
		else
			printf("Benchmark: save game \"%s\" not found in Save_Games\n", BenchmarkSaveGame());
	}
}

QuickStartMenu::~QuickStartMenu()
{
	netDeinit();
	Matchmaking::get().shutdown();
	UpdateCheck::Shutdown();
	closeDiscordRPC();
}

void QuickStartMenu::newSession()
{
	// The previous game's objects are not freed yet (Server and Client have no destructors)
	delete server;
	delete client;
	delete srv2cli;
	delete cli2srv;
	delete queue1;
	delete queue2;
	server = new Server;
	client = new Client;
	queue1 = new NetLocalBuffer;
	queue2 = new NetLocalBuffer;
	srv2cli = new NetLocalLink(queue1, queue2);
	cli2srv = new NetLocalLink(queue2, queue1);
	server->addClient(srv2cli);
	client->serverLink = cli2srv;
	// a spectator relay's spectators get the host's AI General files first, as a guest does
	server->relayPreamble = [this](NetLink* link) { sendGameSetFiles(link); };
}

void QuickStartMenu::refreshSaveGames(bool keepSelection)
{
	const std::string selected = (keepSelection && savselected < savegames.size()) ? savegames[savselected] : std::string();
	// a save's half-written copy of a game that stopped while saving (WriteFileWhole) not listed
	RemoveStaleTemporaries(g_userPath / "saved" / "Save_Games");
	auto* gsl = ListFiles("Save_Games");
	savegames = std::move(*gsl);
	delete gsl;
	// wkbai's map folders (MapFolder.h): Maps\<name>.wkbai, listed as "<name>.wkbai"
	for (const std::string& dir : MapFolder::ListFolders())
		if (std::find(savegames.begin(), savegames.end(), dir) == savegames.end())
			savegames.push_back(dir);
	savselected = 0;
	if (auto it = std::find(savegames.begin(), savegames.end(), selected); !selected.empty() && it != savegames.end())
		savselected = it - savegames.begin();
	else if (!savegames.empty()) {
		skirmishMenu.changeSettingsForLevel(savegames[0]);
	}
	if (FrontEnd* fe = FrontEnd::get())
		fe->setSaveGames(savegames);
}

void QuickStartMenu::selectSaveGame(const std::string& name)
{
	auto it = std::find(savegames.begin(), savegames.end(), name);
	if (it == savegames.end())
		return;
	savselected = it - savegames.begin();
	// every time, also for the level already selected: the same province from the skirmish
	// menu (Standard mode) and then from the campaign map (Campaign mode)
	skirmishMenu.changeSettingsForLevel(name);
}

void QuickStartMenu::handleRequest(const FrontEnd::Request& request)
{
	if (request.action == "start") {
		selectSaveGame(request.arg);
		modeChosen = MODE_SINGLEPLAYER;
		editLevel = false;
		replayName.clear();
	}
	else if (request.action == "replay") {
		// a recording (saved\Recordings\<name>): its start, then its events
		replayName = request.arg;
		modeChosen = MODE_SINGLEPLAYER;
		editLevel = false;
	}
	else if (request.action == "edit_level") {
		// the menu's Map Editor: the level in single player, paused, with the editor open
		selectSaveGame(request.arg);
		modeChosen = MODE_SINGLEPLAYER;
		editLevel = true;
	}
	else if (request.action == "select_level")
		selectSaveGame(request.arg);
	// the Options screen's graphics benchmark (PlayerBenchmark.h): its scene, paused
	else if (request.action == "graphics_benchmark")
		PlayerBenchmark::Request();
	else if (request.action == "slots") {
		// "H;c1;t1|A:<AI General>;c3|A|E": per position human, an AI General (or a random one) or
		// empty, then optionally ";c<colour>" and ";t<team>"
		std::vector<QuickSkirmishMenu::Slot> slots;
		auto split = [](const std::string& text, char sep) {
			std::vector<std::string> parts;
			size_t start = 0;
			while (start <= text.size()) {
				size_t end = text.find(sep, start);
				if (end == std::string::npos)
					end = text.size();
				parts.push_back(text.substr(start, end - start));
				start = end + 1;
			}
			return parts;
		};
		for (const std::string& part : split(request.arg, '|')) {
			if (part.empty())
				continue;
			const std::vector<std::string> fields = split(part, ';');
			QuickSkirmishMenu::Slot slot;
			const std::string& type = fields[0];
			if (type == "H") {
				slot.type = QuickSkirmishMenu::Slot::HUMAN;
				if (hosting)
					slot.name = playerName();
			}
			else if (type.size() > 1 && type[0] == 'G') {
				// a guest by its lobby id: its client index now
				slot.type = QuickSkirmishMenu::Slot::EMPTY;
				const int id = atoi(type.c_str() + 1);
				for (const auto& [link, guestId] : guestIds)
					if (guestId == id)
						if (auto it = std::find(server->clientLinks.begin(), server->clientLinks.end(), (NetLink*)link); it != server->clientLinks.end()) {
							slot.type = QuickSkirmishMenu::Slot::GUEST;
							slot.client = (int)(it - server->clientLinks.begin());
							slot.name = server->clientInfos[slot.client].name;
						}
			}
			else if (type == "E")
				slot.type = QuickSkirmishMenu::Slot::EMPTY;
			else if (type.rfind("A:", 0) == 0)
				slot.general = type.substr(2);
			for (size_t f = 1; f < fields.size(); f++) {
				if (fields[f].size() < 2)
					continue;
				// ";n<name>": the name the lobby gave the player (Rename)
				if (fields[f][0] == 'n') {
					slot.name = fields[f].substr(1);
					continue;
				}
				// ";s<name>": an AI's Lua AI
				if (fields[f][0] == 's') {
					slot.aiScript = fields[f].substr(1);
					continue;
				}
				// ";v<company>,<company>,...": a Valhalla army (the lobby's Army Enlistment)
				if (fields[f][0] == 'v') {
					for (const std::string& company : split(fields[f].substr(1), ','))
						if (!company.empty())
							slot.army.push_back(company);
					continue;
				}
				const int value = atoi(fields[f].c_str() + 1);
				if (fields[f][0] == 'c') slot.colour = value;
				else if (fields[f][0] == 't') slot.team = value;
			}
			slots.push_back(slot);
		}
		skirmishMenu.setSlots(std::move(slots));
	}
	else if (request.action == "skirmish_setting") {
		// "<name>=<value>"
		const size_t eq = request.arg.find('=');
		if (eq != std::string::npos) {
			skirmishMenu.setSetting(request.arg.substr(0, eq), atoi(request.arg.c_str() + eq + 1));
			if (request.arg.substr(0, eq) == "modPolicy")
				server->modPolicy = atoi(request.arg.c_str() + eq + 1);
			// the lobby's Lock Server: no more guests join
			if (request.arg.substr(0, eq) == "lockServer")
				server->lockServer = atoi(request.arg.c_str() + eq + 1) != 0;
			if (request.arg.substr(0, eq) == "buildPolicy")
				server->buildPolicy = std::clamp(atoi(request.arg.c_str() + eq + 1), 0, 2);
			if (request.arg.substr(0, eq) == "allowAgents")
				server->allowAgents = atoi(request.arg.c_str() + eq + 1) != 0;
		}
	}
	else if (request.action == "skirmish_settings")
		showSkirmishWnd = true;
	else if (request.action == "host") {
		// the lobby screen (FrontEndUI.lua) is open: guests can join (with the password, if any)
		netInit();
		hosting = true;
		server->password = hostPassword;
		server->spectatorPassword = spectatorPassword;
		server->lockServer = false;
	}
	else if (request.action == "host_password")
		hostPassword = request.arg;
	else if (request.action == "join_password")
		joinPassword = request.arg;
	else if (request.action == "spectator_password")
		spectatorPassword = request.arg;
	else if (request.action == "stop_hosting")
		hosting = false;
	else if (request.action == "host_offer") {
		// "nakama,eos": the services the game is offered on besides the local network
		std::set<std::string>& hostOffer = Matchmaking::get().offerOn;
		hostOffer.clear();
		size_t start = 0;
		while (start < request.arg.size()) {
			size_t end = request.arg.find(',', start);
			if (end == std::string::npos)
				end = request.arg.size();
			if (end > start)
				hostOffer.insert(request.arg.substr(start, end - start));
			start = end + 1;
		}
		listingTime = 0; // offered (or withdrawn) at once
	}
	else if (request.action == "kick_guest") {
		// a guest by its lobby id: disconnected (it sees its lobby lost)
		const int id = atoi(request.arg.c_str());
		for (const auto& [link, guestId] : guestIds)
			if (guestId == id) {
				printf("Lobby: guest %d removed\n", id);
				link->disconnect(false);
			}
	}
	else if (request.action == "campaign_play" || request.action == "campaign_cinematic") {
		// "<profile>|<province>", before the "slots" and "start" of the province's level;
		// "campaign_cinematic": "<profile>|<node>|<level>|<mission>", a node's intro or outro
		// level (step 17.11), played in campaign mode with that mission ("" none)
		std::vector<std::string> parts;
		for (size_t at = 0;;) {
			const size_t bar = request.arg.find('|', at);
			parts.push_back(request.arg.substr(at, bar == std::string::npos ? std::string::npos : bar - at));
			if (bar == std::string::npos)
				break;
			at = bar + 1;
		}
		parts.resize(std::max<size_t>(parts.size(), 4));
		campaignProfile = parts[0];
		campaignProvince = parts[1];
		campaignCinematic = request.action == "campaign_cinematic";
		CampaignProfile profile;
		const bool loaded = CampaignProfile::load(campaignProfile, profile);
		skirmishMenu.campaignProfile = true;
		skirmishMenu.campaignUserItems = loaded ? profile.items : std::map<std::string, float>();
		skirmishMenu.campaignFlags = loaded ? profile.flags : std::map<std::string, float>();
		Missions::Deactivate();
		// the campaign's node (campaign.json, Campaign.h): its level, and the environment the
		// campaign gives it (its blocks and the calendar's season; none for Kingmaker)
		skirmishMenu.campaignLevel.clear();
		skirmishMenu.campaignEnvironment.clear();
		nlohmann::json def;
		if (Campaigns::Load(loaded ? profile.campaign : std::string("Kingmaker"), def)) {
			if (const nlohmann::json* node = Campaigns::FindNode(def, campaignProvince)) {
				skirmishMenu.campaignLevel = (*node)["level"].get<std::string>();
				if (const size_t slash = skirmishMenu.campaignLevel.find_last_of("\\/"); slash != std::string::npos)
					skirmishMenu.campaignLevel = skirmishMenu.campaignLevel.substr(slash + 1);
			}
			int year = profile.year, season = profile.season;
			if (season < 0 && !Campaigns::StartDate(def, year, season))
				season = -1;
			skirmishMenu.campaignEnvironment = Campaigns::NodeEnvironment(def, campaignProvince, season);
			// the node's mission (mission.json, Mission.h): its script, text and environment; a
			// cinematic level the step's own mission and level
			const nlohmann::json* node = Campaigns::FindNode(def, campaignProvince);
			std::string missionPath = campaignCinematic ? parts[3] : (node ? Campaigns::MissionPath(def, *node) : std::string());
			if (campaignCinematic && !missionPath.empty() && missionPath.find_first_of("\\/") == std::string::npos)
				missionPath = "Campaigns\\" + def.value("id", std::string()) + "\\" + missionPath;
			if (campaignCinematic) {
				skirmishMenu.campaignLevel = parts[2];
				if (const size_t slash = skirmishMenu.campaignLevel.find_last_of("\\/"); slash != std::string::npos)
					skirmishMenu.campaignLevel = skirmishMenu.campaignLevel.substr(slash + 1);
			}
			if (!missionPath.empty()) {
				const std::string problem = activateMission(def, missionPath);
				if (!problem.empty())
					printf("Campaign: the mission of %s isn't played: %s\n", campaignProvince.c_str(), problem.c_str());
				else {
					const auto& env = Missions::ActiveMission().environment;
					skirmishMenu.campaignEnvironment.insert(skirmishMenu.campaignEnvironment.end(), env.begin(), env.end());
				}
			}
		}
	}
	else if (request.action == "campaign_video") {
		// a campaign's video (a game path: the game data, a mod), played before the next frame
		pendingVideo = request.arg;
	}
	else if (request.action == "mp_saved_players") {
		// "<player id>=<H|G<id>|AI>|...", before "start_multiplayer" of a save game
		savedPlayers.clear();
		size_t start = 0;
		while (start < request.arg.size()) {
			size_t end = request.arg.find('|', start);
			if (end == std::string::npos)
				end = request.arg.size();
			const std::string part = request.arg.substr(start, end - start);
			if (const size_t eq = part.find('='); eq != std::string::npos)
				savedPlayers.push_back({ (uint32_t)atoi(part.c_str()), part.substr(eq + 1) });
			start = end + 1;
		}
	}
	else if (request.action == "start_multiplayer") {
		selectSaveGame(request.arg);
		modeChosen = MODE_MULTIPLAYER_HOST;
	}
	else if (request.action == "join" && request.arg.find('/') != std::string::npos) {
		// "<relay address>/<game id>[/<host key>]", as the host's chat gives it: a relay's game to
		// watch (Enter in the address field, or Join, tried it as a host's address)
		std::string arg = request.arg;
		arg.erase(std::remove_if(arg.begin(), arg.end(), [](unsigned char c) { return std::isspace(c); }), arg.end());
		if (!arg.empty() && arg.back() == '/')
			arg.pop_back();
		std::replace(arg.begin(), arg.end(), '/', '\t');
		handleRequest({ "watch_relay", arg });
	}
	else if (request.action == "join") {
		joinTarget = request.arg;
		joinListing.reset();
		watchGame.clear();
		watchKey.clear();
		modeChosen = MODE_MULTIPLAYER_JOIN;
	}
	else if (request.action == "watch_relay") {
		// "<relay address>\t<game id>[\t<host key's fingerprint>]": watch a game through its
		// spectator relay (the address without a port: the relay's own, 1235)
		const size_t tab = request.arg.find('\t');
		const std::string address = WithPort(request.arg.substr(0, tab), Relay::DEFAULT_PORT);
		joinTarget = address;
		watchGame = tab == std::string::npos ? std::string() : request.arg.substr(tab + 1);
		const size_t keyTab = watchGame.find('\t');
		watchKey = keyTab == std::string::npos ? std::string() : watchGame.substr(keyTab + 1);
		watchGame = watchGame.substr(0, keyTab);
		std::transform(watchKey.begin(), watchKey.end(), watchKey.begin(), [](unsigned char c) { return (char)std::tolower(c); });
		joinListing.reset();
		modeChosen = MODE_MULTIPLAYER_JOIN;
		printf("Watching the game %s through the spectator relay %s\n", watchGame.c_str(), address.c_str());
	}
	else if (request.action == "join_listing") {
		// "<service>\t<listing id>": a game from the list
		const size_t tab = request.arg.find('\t');
		MatchmakingService* service = Matchmaking::get().find(request.arg.substr(0, tab));
		if (service && tab != std::string::npos)
			for (const GameListing& l : service->listings())
				if (l.id == request.arg.substr(tab + 1)) {
					joinListing = std::make_unique<GameListing>(l);
					joinTarget = l.addresses.empty() ? std::string() : l.addresses[0];
					watchGame.clear();
					watchKey.clear();
					modeChosen = MODE_MULTIPLAYER_JOIN;
				}
		if (!joinListing)
			printf("Matchmaking: the game %s isn't listed any more\n", request.arg.c_str());
	}
	else if (request.action == "chat") {
		if (!request.arg.empty())
			client->sendMessage(playerName() + ": " + request.arg);
	}
	else if (request.action == "lobby_state")
		lobbyText = request.arg;
	else if (request.action == "player_name" || request.action == "join_address") {
		g_settings[request.action == "player_name" ? "playerName" : "joinAddress"] = request.arg;
		SaveSettings();
	}
	else if (request.action == "mods")
		modMenu.open();
	else if (request.action == "quit")
		g_windowQuit = true;
	else if (request.action == "delete_save") {
		// Load Game's Delete (confirmed): one of the player's own saves in saved\Save_Games and its
		// side files ("<name>.ai.txt" and any other "<name>.*"); never the game's own
		const std::string& name = request.arg;
		if (!name.empty() && name.find_first_of("\\/:") == std::string::npos) {
			const std::filesystem::path dir = g_userPath / "saved" / "Save_Games";
			std::error_code ec;
			if (std::filesystem::is_regular_file(dir / PathFromUtf8(name), ec)) {
				std::filesystem::remove(dir / PathFromUtf8(name), ec);
				const std::string prefix = name + ".";
				for (const auto& entry : std::filesystem::directory_iterator(dir, ec))
					if (entry.is_regular_file() && PathToUtf8(entry.path().filename()).rfind(prefix, 0) == 0)
						std::filesystem::remove(entry.path(), ec);
				printf("Deleted the save game %s\n", name.c_str());
				refreshSaveGames(false);
			}
		}
	}
}

std::string QuickStartMenu::activateMission(const nlohmann::json& campaign, const std::string& missionPath)
{
	Missions::Compiled mission;
	std::string error;
	if (!Missions::LoadAndCompile(missionPath, mission, &error))
		return error;
	Missions::Activate(mission);
	return "";
}

void QuickStartMenu::afterGame(const std::string& leaveAction, const std::string& leaveArg)
{
	// Kingmaker campaign: a won province goes into the profile, with the USER object's items
	// (as UPDATE_USER_PROFILE kept them, else as they are now). A node's cinematic level (step
	// 17.11) wins nothing: however it ends, the campaign map comes back and goes on.
	const bool cinematic = campaignCinematic && !campaignProfile.empty() && leaveAction != "restart";
	const bool conquered = leaveAction == "campaign_conquered" && !cinematic;
	const std::string profileName = campaignProfile;
	if (conquered) {
		CampaignProfile profile;
		CampaignProfile::load(campaignProfile, profile);
		profile.name = campaignProfile;
		// a conquered province played again: its script gives no bonus ("<P> Not Previously
		// Completed") and doesn't run UPDATE_USER_PROFILE, so the profile's items stay as they were
		const bool replay = std::find(profile.conquered.begin(), profile.conquered.end(), campaignProvince) != profile.conquered.end();
		if (!replay)
			profile.conquered.push_back(campaignProvince);
		// step 17.11: the outcome (CONQUER_LEVEL "<outcome>") and the flags the mission set, then
		// the outcome's own flags (campaign.json "outcomes"); a node played again changes nothing
		if (!replay) {
			if (!server->levelOutcome.empty())
				profile.outcomes[campaignProvince] = server->levelOutcome;
			profile.flags = server->campaignFlags;
		}
		// what the campaign carries over (campaign.json "carry.items": all, none or the ones named;
		// Kingmaker: all) and its calendar moved on
		nlohmann::json def;
		const bool hasDef = Campaigns::Load(profile.campaign, def);
		const nlohmann::json carry = hasDef ? def["carry"]["items"] : nlohmann::json("all");
		auto carried = [&](const std::map<std::string, float>& items) {
			if (carry.is_array()) {
				std::map<std::string, float> kept;
				// (item names as the game set's: any case)
				for (const auto& [item, value] : items)
					if (std::any_of(carry.begin(), carry.end(), [&](const nlohmann::json& c) { return c.is_string() && StrCICompare(c.get<std::string>(), item) == 0; }))
						kept[item] = value;
				return kept;
			}
			return items;
		};
		if (carry == "none") {
			// (the items stay as the campaign started them)
		}
		else if (server->userProfileUpdated)
			profile.items = carried(server->userProfileItems);
		else if (ServerGameObject* user = replay ? nullptr : server->findUser()) {
			std::map<std::string, float> items;
			for (const auto& [item, value] : user->items)
				items[server->gameSet->items.names.getString(item)] = value;
			profile.items = carried(items);
		}
		if (hasDef && !replay)
			if (const nlohmann::json* node = Campaigns::FindNode(def, campaignProvince))
				if (const nlohmann::json* o = Campaigns::OutcomeOf(*node, server->levelOutcome); o && o->contains("flags"))
					for (const auto& [flag, value] : (*o)["flags"].items())
						profile.flags[flag] = value.get<float>();
		if (hasDef && !replay) {
			if (profile.season < 0 && !Campaigns::StartDate(def, profile.year, profile.season))
				profile.season = -1;
			if (profile.season >= 0)
				Campaigns::AdvanceDate(def, profile.year, profile.season);
		}
		printf("Campaign: %s conquered %s%s (%zu provinces, %zu flags): %s\n", campaignProfile.c_str(), campaignProvince.c_str(),
			server->levelOutcome.empty() ? "" : (" (" + server->levelOutcome + ")").c_str(), profile.conquered.size(), profile.flags.size(),
			profile.save() ? "saved" : "not saved");
	}
	if (cinematic)
		printf("Campaign: the cinematic level of %s ended (%s)\n", campaignProvince.c_str(), leaveAction.c_str());
	// the mission's script and text were for that game (a restart plays it again)
	if (leaveAction != "restart")
		Missions::Deactivate();
	savedPlayers.clear();
	// this computer's own AI Generals again (a save game's or a host's were for that game)
	g_gameSetFolderOverrides.erase("Warrior Kings Game Set\\AI Generals");
	if (leaveAction != "restart") {
		campaignProfile.clear();
		campaignProvince.clear();
		skirmishMenu.campaignProfile = false;
		skirmishMenu.campaignUserItems.clear();
		skirmishMenu.campaignLevel.clear();
		skirmishMenu.campaignEnvironment.clear();
		skirmishMenu.campaignFlags.clear();
		campaignCinematic = false;
	}
	newSession();
	hosting = false;
	modeChosen = MODE_UNDEFINED;
	if (FrontEnd* fe = FrontEnd::get())
		fe->close();
	// the graphics benchmark: its settings put back if it was left before the end; back to the
	// Options screen's Quality page when it ended
	PlayerBenchmark::Abort();
	if (PlayerBenchmark::TakeReturnToOptions())
		if (FrontEnd* fe = FrontEnd::get())
			fe->open("options.preset");
	if (leaveAction == "restart")
		modeChosen = MODE_SINGLEPLAYER;
	else if (leaveAction == "start") {
		refreshSaveGames(true); // a level saved in the game (the map editor's play test)
		handleRequest({ "start", leaveArg });
	}
	else if (leaveAction == "edit") {
		refreshSaveGames(true); // a level the map editor just made (a new map of another size)
		handleRequest({ "edit_level", leaveArg });
	}
	// a guest the host dropped (out of sync, or it held the game back): the same game again, as
	// it is now (the host sends it, a snapshot)
	else if (leaveAction == "rejoin") {
		joinTarget = rejoinTarget;
		joinListing = rejoinListing ? std::make_unique<GameListing>(*rejoinListing) : nullptr;
		watchGame = rejoinWatchGame;
		watchKey = rejoinWatchKey;
		modeChosen = MODE_MULTIPLAYER_JOIN;
		printf("Multiplayer: joining the game again\n");
	}
	// a guest who chose to watch through the spectator relay (its places' screen): to the relay
	else if (leaveAction == "watch_relay")
		handleRequest({ "watch_relay", leaveArg });
	// a won province goes back to the campaign map; a lost one to the main menu (WKB.exe 0x76c5ba);
	// a cinematic level, however it ended (its script, or the player leaving it: a skip), back to
	// the campaign map, which goes on with the node
	else if (conquered || cinematic)
		if (FrontEnd* fe = FrontEnd::get())
			fe->open("campaignmap." + profileName);
}

void QuickStartMenu::draw()
{	
	// Mods can add or replace levels, so list them again after a change
	if (modMenu.draw())
		refreshSaveGames();

	if (showSkirmishWnd) {
		ImGui::Begin(TrId("dev.skirmish-settings", "Skirmish settings").c_str(), &showSkirmishWnd);
		skirmishMenu.imguiWindow();
		ImGui::End();
	}

	// The menus' music, as WKB.exe's front end (0x6380f0): whenever none plays, one of four
	// tracks at random (picked by the clock: the game's random numbers stay untouched)
	if (SoundPlayer* sp = SoundPlayer::getSoundPlayer()) {
		sp->update();
		static uint32_t lastTry = 0;
		const uint32_t now = (uint32_t)SDL_GetTicks();
		if (now - lastTry > 1000 && !sp->isMusicPlaying()) {
			lastTry = now;
			static const char* const tracks[4] = { "wk_title.mp2", "title_version_2.mp2", "end_pagan_0.mp2", "action_1.mp2" };
			sp->playMusic(std::string("Warrior Kings Game Set\\Sounds\\Music\\") + tracks[(now / 7) % 4]);
			menuMusic = true;
		}
	}

	// the network is up while the multiplayer lobby is open
	if (!hosting) {
		netDeinit();
	}
	updateLobby();
	lobbyTest();
	// Test runs: "campaignTest": { "profile": name, "province": key, "level": file, "conquerAfter": s }
	// starts a province of a campaign profile and wins it after that many seconds of play
	if (static bool started = false; !started && modeChosen == MODE_UNDEFINED) {
		const nlohmann::json test = g_settings.value("campaignTest", nlohmann::json());
		// "viaMap": true plays the node from its campaign map instead (FrontEndUI.lua's
		// "campaignplay.<profile>|<node>"): its intro steps, then the node, then its outro (step 17.11)
		if (test.is_object() && test.value("viaMap", false)) {
			started = true;
			if (FrontEnd* fe = FrontEnd::get())
				fe->open("campaignplay." + test.value("profile", std::string()) + "|" + test.value("province", std::string()));
		}
		else if (test.is_object()) {
			started = true;
			handleRequest({ "slots", "H;c1|A;c2|A;c3|E|E|E|E|E" });
			handleRequest({ "campaign_play", test.value("profile", std::string()) + "|" + test.value("province", std::string()) });
			handleRequest({ "start", test.value("level", std::string()) });
		}
	}

	// the graphics benchmark asked for (Options > Graphics > Quality): its scene started
	if (modeChosen == MODE_UNDEFINED && PlayerBenchmark::TakeRequest()) {
		const std::string level = PlayerBenchmark::SceneLevel(savegames);
		if (level.empty()) {
			printf("PLAYERBENCH: no original level found for the scene\n");
			PlayerBenchmark::Abort();
		}
		else {
			printf("PLAYERBENCH scene: %s\n", level.c_str());
			handleRequest({ "slots", "H;c1|A;c2" });
			handleRequest({ "start", level });
		}
	}

	netHandle();
	server->tick();
	Matchmaking::get().tick();
	runDiscordCallbacks();
}

void QuickStartMenu::launchGame()
{
	// a campaign's video (step 17.11): from the game data or a mod, through a file of the user
	// folder (Media Foundation reads files), played as the intro video is
	if (!pendingVideo.empty()) {
		const std::string video = pendingVideo;
		pendingVideo.clear();
		char* data = nullptr;
		int size = 0;
		if (FileExists(video.c_str()))
			LoadFile(video.c_str(), &data, &size, 0);
		if (data) {
			const std::string ext = video.find_last_of('.') == std::string::npos ? std::string(".wmv") : video.substr(video.find_last_of('.'));
			const std::filesystem::path file = g_userPath / "cache" / ("campaign video" + ext);
			std::error_code ec;
			std::filesystem::create_directories(file.parent_path(), ec);
			std::ofstream(file, std::ios::binary).write(data, size);
			free(data);
			printf("Campaign: the video %s\n", video.c_str());
			PlayIntroVideo(gfx, file);
			std::filesystem::remove(file, ec);
		}
		else
			printf("Campaign: the video %s isn't there\n", video.c_str());
	}
	if (modeChosen == MODE_UNDEFINED)
		return;
	// (a host's map from the last game joined: this computer's own folders again)
	NetMaps::StopUsing();
	// (the lobby's pump: the load sets its own)
	if (lobbyPumpSet) {
		LoadingSetWorkerPump(nullptr);
		lobbyPumpSet = false;
	}
	// the menus' music ends with them (the level's own starts with its scripts)
	if (menuMusic) {
		SoundPlayer::getSoundPlayer()->stopMusic(0.0f);
		menuMusic = false;
	}

	// What the player chose in the in-game menu when the game ended
	std::string leaveAction, leaveArg;
	// The main menu's screens are gone in the game; Esc opens the in-game menu
	if (FrontEnd* fe = FrontEnd::get())
		fe->close();

	if (modeChosen == MODE_MULTIPLAYER_JOIN) {
		updateDiscordRPC("Multiplayer", "?");
		// a game from the list: its service connects (ENet to an address it hands out, or its
		// own transport); else ENet to the address typed in ("address[:port]")
		std::unique_ptr<GuestConnection> connection;
		const std::string bind = g_settings.value("hostBind", std::string());
		if (joinListing) {
			if (MatchmakingService* service = Matchmaking::get().find(joinListing->service))
				connection = service->connect(*joinListing);
			printf("Joining %s's game through %s\n", joinListing->hostName.c_str(), joinListing->service.c_str());
		}
		else
			connection = std::make_unique<EnetGuestConnection>(std::vector<std::string>{ joinTarget.empty() ? std::string("localhost") : joinTarget }, bind);
		// (its screen names it: it named the address typed in, whatever was joined)
		const bool watching = !watchGame.empty();
		std::string joiningTo = joinTarget.empty() ? std::string("localhost") : joinTarget;
		if (joinListing && !joinListing->hostName.empty())
			joiningTo = HostLine(joinListing->hostName, 60) + "'s game";
		rejoinTarget = joinTarget;
		rejoinListing = std::move(joinListing);
		rejoinWatchGame = watchGame;
		rejoinWatchKey = watchKey;
		// (a guest who chooses the relay on the places' screen: "<address>\t<game>")
		std::string watchInstead;
		std::string status = connection ? "connecting" : "lost";

		ClientInterface cliui(client, gfx);
		client->attachInterface(&cliui);
		// until the host starts the game, the guest's lobby screen (FrontEndUI.lua)
		FrontEnd* fe = FrontEnd::get();
		if (fe) {
			fe->setJoining(joiningTo, watching);
			fe->open("mpguest");
		}
		bool inLobby = true, leave = false;
		std::string leaveWhy; // (logged: the host sees only its connection end)
		// (its load starts when the game set comes: Client, LoadingBegin); the loading frames also
		// keep the connection served (this guest's progress out, the others' in), its events
		// kept for the loop below
		std::vector<GuestConnection::Event> heldEvents;
		LoadingSetPump([&cliui, &connection, &heldEvents]() {
			for (GuestConnection::Event e; connection && (e = connection->poll()) != GuestConnection::NONE;)
				heldEvents.push_back(e);
			cliui.loadingFrame();
		});
		auto nextEvent = [&]() {
			if (!heldEvents.empty()) {
				const GuestConnection::Event e = heldEvents.front();
				heldEvents.erase(heldEvents.begin());
				return e;
			}
			return connection->poll();
		};

		// the host's map (NetMaps.h): the offer last seen, the dialog's state ("" nothing to do,
		// "ask", "downloading", "failed") and why it failed
		int mapOfferSeen = 0;
		std::string mapDownload, mapError;
		const auto startDownload = [&]() {
			const Client::MapOffer& o = client->mapOffer;
			client->mapReceiver.begin(o.gamePath, o.title, o.hash, o.bytes);
			client->sendMapState(NetMaps::STATE_WANT, o.hash);
			mapDownload = "downloading";
			printf("Map: downloading the host's %s (%llu kB)\n", o.title.c_str(), (unsigned long long)(o.bytes / 1024));
		};
		while (!g_windowQuit && !cliui.wantsToLeave() && !leave) {
			client->tick();
			// the host offers its map: this computer's own, or the copy from an earlier game; else
			// the player is asked (the lobby's dialog: Download, Cancel)
			if (client->mapOffer.serial != mapOfferSeen && client->serverLink) {
				mapOfferSeen = client->mapOffer.serial;
				const Client::MapOffer& o = client->mapOffer;
				mapError.clear();
				if (o.hash.empty() || NetMaps::Use(o.gamePath, o.hash)) {
					mapDownload.clear();
					if (!o.hash.empty())
						client->sendMapState(NetMaps::STATE_HAVE, o.hash);
				}
				else if (o.bytes > NetMaps::MAX_BYTES) {
					mapDownload = "failed";
					mapError = "The host's map is too large to download (" + std::to_string(o.bytes >> 20) + " MB).";
					client->sendMapState(NetMaps::STATE_DECLINED, o.hash);
				}
				// test runs: "lobbyTest": { ..., "downloadMap": true } downloads it unasked
				else if (g_settings.value("lobbyTest", nlohmann::json::object()).value("downloadMap", false))
					startDownload();
				else {
					mapDownload = "ask";
					printf("Map: the host's %s (%s) isn't here or differs: the player is asked\n", o.title.c_str(), o.hash.c_str());
					client->sendMapState(NetMaps::STATE_WAITING, o.hash);
				}
			}
			if (mapDownload == "downloading") {
				NetMaps::Receiver& r = client->mapReceiver;
				if (!r.error.empty()) {
					mapDownload = "failed";
					mapError = r.error;
					client->sendMapState(NetMaps::STATE_DECLINED, r.hash);
				}
				else if (r.complete) {
					const NetMaps::Package package = r.take();
					std::string error;
					if (NetMaps::Store(package, error).empty() || !NetMaps::Use(package.gamePath, package.hash)) {
						mapDownload = "failed";
						mapError = error.empty() ? "The map that came can't be used." : error;
						client->sendMapState(NetMaps::STATE_DECLINED, package.hash);
					}
					else {
						mapDownload.clear();
						client->sendMapState(NetMaps::STATE_HAVE, package.hash);
					}
					r = NetMaps::Receiver();
				}
			}
			if (fe)
				fe->setMapDownload(mapDownload, client->mapOffer.title, client->mapOffer.bytes, client->mapReceiver.received, mapError);
			// a lockstep game's start: this computer runs the game
			if (!client->lockstepBegin.empty() || !client->lockstepPrepare.empty())
				break;
			// the game set's Exit to Main Menu, clicked by this guest (EXIT_TO_MAIN_MENU): it leaves
			if (client->exitToMenu) {
				cliui.leaveAction = "exit_to_menu";
				leaveWhy = "the host's Exit to Main Menu";
				break;
			}

			Matchmaking::get().tick();
			for (GuestConnection::Event e; connection && (e = nextEvent()) != GuestConnection::NONE;) {
				if (e == GuestConnection::CONNECTED) {
					printf("Connected (%s)\n", connection->describe().c_str());
					client->serverLink = connection->link();
					status = "connected";
					// the spectator relay: a hello of its own (no lobby, no mods: it plays nobody)
					if (!watchGame.empty()) {
						client->relayPassword = joinPassword;
						client->sendRelayHello(watchGame, playerName());
						continue;
					}
					client->sendModManifest();
					client->sendLobbyHello(playerName(), joinPassword);
					// test runs: "lobbyTest": { ..., "chat": "<text>" }
					if (const std::string chat = g_settings.value("lobbyTest", nlohmann::json::object()).value("chat", std::string()); !chat.empty())
						client->sendMessage(playerName() + ": " + chat);
					// { ..., "requests": ["slot 3", "ready 1"] } asks the host's lobby for these
					for (const auto& r : g_settings.value("lobbyTest", nlohmann::json::object()).value("requests", nlohmann::json::array()))
						client->sendLobbyRequest(r.get<std::string>());
				}
				else {
					printf("disconnected\n");
					client->serverLink = nullptr;
					status = connection->notFound() ? "notfound" : "lost";
				}
			}

			// the host's mods for this game came: mounted (this computer's logic mods out), then
			// hello again
			if (client->sessionModsReady && !client->hostModsFailed.empty()) {
				// (not whole here: not joined with them, the lobby's screen says why)
				client->sessionModsReady = false;
				client->refusedReason = "The host's mods can't be used: " + client->hostModsFailed;
				printf("Mods: %s\n", client->refusedReason.c_str());
			}
			if (client->sessionModsReady && client->serverLink) {
				client->sessionModsReady = false;
				// (the host's, of any shape: NetJson)
				const nlohmann::json session = NetJson::Parse(client->sessionMods);
				std::vector<SessionMod> mods;
				for (const auto& m : NetJson::Array(session, "mods")) {
					if (m.is_object() && m.contains("local"))
						mods.push_back({ NetJson::Text(m, "local"), std::string(), {} });
					else if (m.is_object() && m.contains("sent"))
						mods.push_back({ "", HostLine(NetJson::Text(m, "name", "host mod"), 100), g_userPath / "HostMods" / std::to_string(NetJson::Number(m, "sent", 0, 0, INT32_MAX)) });
				}
				SetSessionMods(mods, NetJson::Flag(session, "customOrder"));
				InitFileSystem();
				printf("Mods: the host's %zu mods mounted for this game\n", mods.size());
				// (a spectator through the relay: the relay goes on with the game)
				if (!watchGame.empty())
					client->serverLink->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'k')));
				else {
					client->sendModManifest();
					client->sendLobbyHello(playerName(), joinPassword);
				}
			}
			// a running game: the guest takes a place (or watches) before it sees the game
			if (inLobby && client->getLevel() && !client->awaitingSeat) {
				// the host started: the game
				inLobby = false;
				if (fe)
					fe->close();
			}
			// test runs: "lobbyTest": { ..., "watchFromSeats": true } takes the places' screen's
			// "Watch through the spectator relay" (its "R|<address>|<game>|<key>" line)
			if (client->awaitingSeat && client->serverLink && watchInstead.empty()
				&& g_settings.value("lobbyTest", nlohmann::json::object()).value("watchFromSeats", false))
				if (const size_t at = client->seats.find("\nR|"); at != std::string::npos) {
					const std::string line = client->seats.substr(at + 3, client->seats.find('\n', at + 3) - at - 3);
					const size_t bar = line.find('|');
					if (bar != std::string::npos) {
						printf("Lobby test: watching through the spectator relay (%s)\n", line.c_str());
						watchInstead = line;
						std::replace(watchInstead.begin(), watchInstead.end(), '|', '\t');
						leave = true;
						leaveWhy = "to watch through the spectator relay";
					}
				}
			// test runs: "lobbyTest": { ..., "takeSeat": n } takes the n-th place offered (0: watches),
			// once the host's map is here (as the places' screen lets a player)
			if (client->awaitingSeat && client->serverLink && mapDownload.empty())
				if (const nlohmann::json t = g_settings.value("lobbyTest", nlohmann::json::object()); t.contains("takeSeat")) {
					const int n = t.value("takeSeat", 0);
					uint32_t id = 0;
					int k = 0;
					size_t start = 0;
					while (n > 0 && start < client->seats.size()) {
						size_t end = client->seats.find('\n', start);
						if (end == std::string::npos) end = client->seats.size();
						const std::string line = client->seats.substr(start, end - start);
						if (line.size() > 2 && (line[0] == 'A' || line[0] == 'D') && line[1] == '|' && ++k == n)
							id = (uint32_t)atoi(line.c_str() + line.rfind('|') + 1);
						start = end + 1;
					}
					printf("Lobby test: taking place %d (player %u)\n", n, id);
					client->sendTakeSeat(id);
					client->awaitingSeat = false;
				}
			if (inLobby && fe) {
				ImGuiImpl_NewFrame();
				// the lobby, or a running game's places ("seats"), or why the host turned it away
				if (!client->refusedReason.empty())
					fe->setLobby({}, client->chatMessages, std::string(), "refused:" + client->refusedReason);
				else if (client->awaitingSeat)
					fe->setLobby({}, client->chatMessages, client->seats, "seats");
				else
					fe->setLobby({}, client->chatMessages, client->lobbyState, status);
				fe->frame(FrontEnd::Place::MAIN_MENU);
				for (const FrontEnd::Request& r : fe->takeRequests()) {
					// (without the host's map: no Ready, no place in a running game)
					const bool mapMissing = !mapDownload.empty();
					if (r.action == "chat" && !r.arg.empty() && client->serverLink)
						client->sendMessage(playerName() + ": " + r.arg);
					else if (r.action == "map_download" && client->serverLink && mapDownload == "ask")
						startDownload();
					else if (r.action == "map_cancel") {
						if (client->serverLink && !client->mapOffer.hash.empty())
							client->sendMapState(NetMaps::STATE_DECLINED, client->mapOffer.hash);
						leave = true;
						leaveWhy = "the host's map not downloaded";
					}
					else if ((r.action == "lobby_request" && r.arg.rfind("ready 1", 0) == 0 || r.action == "take_seat") && mapMissing)
						printf("Lobby: %s waits for the host's map\n", r.action.c_str());
					else if (r.action == "lobby_request" && client->serverLink)
						client->sendLobbyRequest(r.arg);
					else if (r.action == "take_seat" && client->serverLink) {
						client->sendTakeSeat((uint32_t)atoi(r.arg.c_str()));
						client->awaitingSeat = false;
					}
					else if (r.action == "leave_lobby") {
						leave = true;
						leaveWhy = r.arg == "Back" ? "the Back button" : "Esc";
					}
					else if (r.action == "watch_relay") {
						watchInstead = r.arg;
						leave = true;
						leaveWhy = "to watch through the spectator relay";
					}
					else if (r.action == "quit")
						g_windowQuit = true;
				}
				gfx->ClearFrame();
				gfx->BeginDrawing();
				gfx->InitImGuiDrawing();
				ImGuiImpl_Render(gfx);
				// test runs: "lobbyTest": { ..., "screenshot": path } of the lobby after 6 seconds
				static const uint64_t lobbyStart = SDL_GetTicks();
				static bool lobbyShot = false;
				if (!lobbyShot && SDL_GetTicks() - lobbyStart > 6000) {
					lobbyShot = true;
					if (const std::string shot = g_settings.value("lobbyTest", nlohmann::json::object()).value("screenshot", std::string()); !shot.empty())
						gfx->SaveScreenshot(shot.c_str());
				}
				gfx->EndDrawing();
				HandleWindow();
			}
			else
				cliui.iter();
			runDiscordCallbacks();
		}
		if (inLobby && (leave || g_windowQuit || cliui.wantsToLeave()))
			printf("Lobby: left it: %s (%s)\n", g_windowQuit ? "the program quits" : leaveWhy.empty() ? "no reason known" : leaveWhy.c_str(),
				client->refusedReason.empty() ? status.c_str() : "turned away");
		LoadingSetPump(nullptr);
		LoadingAbort();
		if ((!client->lockstepBegin.empty() || !client->lockstepPrepare.empty()) && connection && !g_windowQuit) {
			if (fe)
				fe->close();
			playLockstepGuest(*connection, cliui);
		}
		if (!watchInstead.empty()) {
			leaveAction = "watch_relay";
			leaveArg = watchInstead;
		}
		else if (leave)
			leaveAction = "exit_to_menu";
		else {
			leaveAction = cliui.leaveAction;
			leaveArg = cliui.leaveArg;
		}
		// the host is told at once (else it waits for the timeout before an AI takes over)
		if (connection)
			connection->close();
		client->serverLink = nullptr;
		connection.reset();
		// the host's mods were for that game only
		if (HasSessionMods()) {
			ClearSessionMods();
			InitFileSystem();
			std::error_code ec;
			std::filesystem::remove_all(g_userPath / "HostMods", ec);
			printf("Mods: this computer's own mods again\n");
		}
		// this computer's own AI Generals again
		g_gameSetFolderOverrides.clear();
		client->hostFiles.clear();
		client->hostFilesComplete.clear();
	}
	else {
		updateDiscordRPC((modeChosen == MODE_MULTIPLAYER_HOST) ? "Multiplayer (Host)" : "Singleplayer", savegames.at(savselected).c_str());
		client->localServer = true;
		std::string savfile = replayName.empty() ? std::string("Save_Games\\") + savegames.at(savselected)
			: "Recordings\\" + replayName + "\\start.sav";
		// a recording of a new level: its setup, to set the same game up again
		std::string replaySetupText;
		if (!replayName.empty())
			if (FILE* sf = _wfopen((g_userPath / "saved" / "Recordings" / PathFromUtf8(replayName) / "setup.json").wstring().c_str(), L"rb")) {
				char buf[4096];
				size_t n;
				while ((n = fread(buf, 1, sizeof(buf), sf)) > 0)
					replaySetupText.append(buf, n);
				fclose(sf);
			}
		std::string replayLevel;
		uint32_t replaySeed = 0;
		std::vector<std::pair<std::string, int>> replaySettings;
		std::vector<QuickSkirmishMenu::Slot> replaySlots;
		if (!replaySetupText.empty() && QuickSkirmishMenu::readSetupJson(replaySetupText, replayLevel, replaySeed, replaySettings, replaySlots))
			savfile = "Save_Games\\" + replayLevel;
		else
			replayLevel.clear();
		const std::string replay = replayName;
		const std::string recordName = (skirmishMenu.recordGame && replay.empty())
			? [&]() {
				// "<level> 2026-11-01 14-30-05"
				char when[32];
				const time_t t = time(nullptr);
				strftime(when, sizeof(when), "%Y-%m-%d %H-%M-%S", localtime(&t));
				std::string level = savegames.at(savselected);
				if (level.size() > 4)
					level.resize(level.size() - 4);
				return level + " " + when;
			}()
			: std::string();
		printf("Starting %s\n", savfile.c_str());
		std::mutex srvMutex;
		// the matchmaking and the guests' connections: the server's thread serves them in the
		// game, this one while the server loads
		std::mutex netMutex;
		std::atomic<bool> stopServer = false;
		// the loading screen's progress from here (the server's thread reads the game set, the
		// map and the level; meanwhile this thread draws the loading screen)
		LoadingBegin();
		std::atomic<bool> serverLoading = true;
		std::thread srvThread([this, savfile, replay, recordName, replayLevel, replaySeed, replaySettings, replaySlots, &srvMutex, &netMutex, &stopServer, &serverLoading]() {
			tracy::SetThreadName("Server");
			srvMutex.lock();
			// the game time stands until this computer's screen has loaded the game (a replay's
			// follows its recording)
			server->localLoadPending = replay.empty();
			// the guests' connections stay up while a long step of the load blocks this thread (the
			// ground transitions made once take a minute): the game port served from here, who
			// comes and goes kept for after the load (netHandle)
			if (modeChosen == MODE_MULTIPLAYER_HOST)
				LoadingSetWorkerPump([this, &netMutex]() {
					std::lock_guard<std::mutex> net(netMutex);
					netKeepAlive();
				});
			// a lockstep game (the Options' "lockstepMultiplayer", on unless switched off): every
			// guest runs it on its own server (Server::LockNet); a replay: the host's
			const bool lockstepGame = modeChosen == MODE_MULTIPLAYER_HOST && replay.empty() && g_settings.value("lockstepMultiplayer", true);
			// the map for guests who lack it (NetMaps.h; one joining the running game too)
			if (modeChosen == MODE_MULTIPLAYER_HOST && replay.empty())
				server->setMapOffer(savfile);
			if (lockstepGame)
				server->lockstepHostPrepare(savfile);
			// a recording from its start.sav (no new level's setup), written with start.json: as it
			// was saved (Server::startRecording)
			nlohmann::json exactStart;
			if (!replay.empty() && replayLevel.empty())
				if (std::ifstream in(g_userPath / "saved" / "Recordings" / PathFromUtf8(replay) / "start.json"); in)
					exactStart = nlohmann::json::parse(in, nullptr, false);
			const bool exact = exactStart.is_object() && exactStart.value("exact", false);
			// a recording made on a host's map (NetMaps.h): that copy again
			if (!replay.empty())
				NetMaps::UseRecorded(g_userPath / "saved" / "Recordings" / PathFromUtf8(replay));
			server->exactPositions = exact;
			server->loadSaveGame(savfile.c_str());
			server->exactPositions = false;
			if (exact) {
				server->timeManager.psCurrentTime = exactStart.value("psTime", server->timeManager.psCurrentTime);
				server->timeManager.currentTime = (float)server->timeManager.psCurrentTime / 1000.0f;
			}
			if (!replay.empty()) {
				// a recording: the same setup (a new level's) or its start as saved, then its events;
				// this client views its host's player
				if (!replayLevel.empty()) {
					QuickSkirmishMenu setup;
					setup.replaySetup = true;
					setup.changeSettingsForLevel(replayLevel);
					for (const auto& [name, value] : replaySettings)
						setup.setSetting(name, value);
					setup.setSlots(replaySlots);
					const nlohmann::json seedBefore = g_settings.value("simSeed", nlohmann::json());
					g_settings["simSeed"] = replaySeed;
					setup.applySettings(*server);
					if (seedBefore.is_null())
						g_settings.erase("simSeed");
					else
						g_settings["simSeed"] = seedBefore;
				}
				if (server->startReplay(g_userPath / "saved" / "Recordings" / PathFromUtf8(replay)) && !server->replay->clientPlayers.empty())
					server->setClientPlayerControl(0, server->replay->clientPlayers[0]);
				// test runs: "benchmark": { ..., "replaySpeed": <times> } plays it faster
				if (BenchmarkEnabled())
					if (const float speed = g_settings.value("benchmark", nlohmann::json::object()).value("replaySpeed", 0.0f); speed > 0.0f)
						server->setGameSpeed(speed);
			}
			else {
				skirmishMenu.applySettings(*server);
				applySavedPlayers();
				if (modeChosen == MODE_MULTIPLAYER_HOST)
					for (size_t i = 1; i < server->clientLinks.size(); i++)
						if (!server->clientPlayerObjects[i]) {
							if (server->directSpectatorPlace())
								server->makeSpectator((int)i);
							else
								server->refuseClient((int)i, "No place in the game");
						}
			}
			// the timeline's map regions as this computer has them, for every client
			server->prepareHostData();
			// not a replay: it starts when all the players have loaded it, this computer's screen
			// too (single player as well: the clock must not run from the morning while the
			// screen loads; a lockstep game's steps go once every player has: Server::lockstepTick)
			// (not a game held paused on purpose: the benchmark's, the map editor's)
			if (replay.empty() && !server->lockNet && !(BenchmarkPaused() || editLevel || PlayerBenchmark::Active()))
				server->waitForLoads();
			else if (!server->lockNet)
				server->localLoadPending = false;
			// "Start paused": every single-player game waits for the player, a save game and a replay
			// too (not a campaign's cinematic level, which plays by itself, nor the map editor;
			// test runs: with the benchmark's "startPaused")
			if (!editLevel && !campaignCinematic && !BenchmarkPaused() && !PlayerBenchmark::Active()
				&& QuickSkirmishMenu::StartsPaused(modeChosen == MODE_SINGLEPLAYER)
				&& (!BenchmarkEnabled() || g_settings.value("benchmark", nlohmann::json::object()).value("startPaused", false)))
				server->holdStart();
			// a save game doesn't start its level (startLevel), which puts the cameras: put each
			// human's at its player's start
			if (savfile.size() > 4 && StrCICompare(std::string_view(savfile).substr(savfile.size() - 4), ".sav") == 0)
				for (const SrvGORef& ref : server->clientPlayerObjects)
					if (ServerGameObject* player = ref.get())
						server->snapCameraPosition(player, player->playerStartCameraPosition, player->playerStartCameraOrientation);
			if (BenchmarkPaused() || editLevel || PlayerBenchmark::Active())
				server->timeManager.pause();
			// a new level's setup is recorded too (a replay sets up the same game); a save game's
			// recording starts from its snapshot
			const std::string level = savegames.at(savselected);
			const bool fromLevel = level.size() > 4 && StrCICompare(std::string_view(level).substr(level.size() - 4), ".lvl") == 0;
			if (!recordName.empty() && !server->startRecording(g_userPath / "saved" / "Recordings" / PathFromUtf8(recordName),
				fromLevel ? skirmishMenu.setupJson(level, server->lastSeed) : std::string()))
				printf("Can't record the game to %s\n", recordName.c_str());
			if (server->lockNet)
				server->lockstepHostStart(skirmishMenu.setupJson(level, server->lastSeed), savfile);
			LoadingSetWorkerPump(nullptr);
			serverLoading = false;
			srvMutex.unlock();
			while (!g_windowQuit && !stopServer) {
				srvMutex.lock();
				// (the guests' packets here too, a relay's through the matchmaking: the window's
				// thread stops while the window is held or a frame takes long)
				if (modeChosen == MODE_MULTIPLAYER_HOST) {
					std::lock_guard<std::mutex> net(netMutex);
					Matchmaking::get().tick();
					netHandle();
				}
				server->tick();
				srvMutex.unlock();
				_sleep(1000 / 60);
			}
			});

		ClientInterface cliui(client, gfx);
		cliui.singlePlayer = modeChosen == MODE_SINGLEPLAYER;
		cliui.replayMode = !replay.empty();
		cliui.replayServer = replay.empty() ? nullptr : server;
		// the map editor changes the server's state while its thread waits
		if (modeChosen == MODE_SINGLEPLAYER)
			cliui.withServer = [this, &srvMutex](const std::function<void(Server&)>& f) {
				srvMutex.lock();
				f(*server);
				srvMutex.unlock();
			};
		cliui.editorOn = editLevel;
		cliui.editorAllowed = editLevel;
		if (modeChosen == MODE_MULTIPLAYER_HOST) {
			cliui.lockstepWaiting = [this]() { return server->lockstepWaiting(); };
			// (a lockstep game's; another's says nothing)
			cliui.lockstepStopped = [this](bool* rejoinable) { return server->lockNet ? server->lockstepStopped(rejoinable) : std::string(); };
		}
		// single player and the multiplayer host (who runs the game) can save
		cliui.saveGame = [this, &srvMutex](const std::string& name) {
			// a file name, not a path
			if (name.find_first_of("\\/:*?\"<>|") != std::string::npos || name.find_first_not_of(" .") == std::string::npos)
				return false;
			const std::string path = PathToUtf8(g_userPath / "saved" / "Save_Games" / PathFromUtf8(name + ".sav"));
			srvMutex.lock();
			const bool ok = server->saveGame(path.c_str());
			srvMutex.unlock();
			printf("Saving the game to %s: %s\n", path.c_str(), ok ? "done" : "failed");
			refreshSaveGames(true);
			return ok;
		};
		if (FrontEnd* fe = FrontEnd::get()) {
			// a save game (not a level) is the one "Save Game" writes to
			const std::string& file = savegames.at(savselected);
			const bool isSave = file.size() > 4 && StrCICompare(std::string_view(file).substr(file.size() - 4), ".sav") == 0;
			fe->setCurrentSave(isSave ? file.substr(0, file.size() - 4) : std::string());
		}
		client->attachInterface(&cliui);
		ServerDebugger srvdbg(server);
		bool onServerUi = false;
		gameRunning = modeChosen == MODE_MULTIPLAYER_HOST;
		listingTime = 0;
		// the work that blocks this thread while the game loads draws loading frames, and serves
		// the guests' connections (their progress in, the host's out; not while this thread
		// holds the server's lock, as with the F1 server window)
		LoadingSetPump([this, &cliui, &srvMutex, &netMutex]() {
			if (srvMutex.try_lock()) {
				std::lock_guard<std::mutex> net(netMutex);
				netHandle();
				srvMutex.unlock();
			}
			cliui.loadingFrame();
		});

		while (!g_windowQuit && !cliui.wantsToLeave()) {
			// while the server's thread loads the game: the loading screen alone (the client has
			// nothing yet, and netHandle would wait for the server's lock)
			if (serverLoading) {
				{
					std::lock_guard<std::mutex> net(netMutex);
					Matchmaking::get().tick();
				}
				cliui.loadingFrame();
				continue;
			}
			// Kingmaker campaign: the province is won (CONQUER_LEVEL)
			if (server->levelConquered && !campaignProvince.empty())
				cliui.leaveAction = "campaign_conquered";
			// the scripts end the game: EXIT_TO_MAIN_MENU (in a campaign: back to its map), BOOT_LEVEL
			else if (server->exitToMenu)
				cliui.leaveAction = campaignProvince.empty() ? "exit_to_menu" : "campaign_lost";
			else if (server->levelBooted) {
				cliui.leaveAction = "start";
				cliui.leaveArg = server->bootLevel;
			}
			// test runs: "campaignTest": { ..., "conquerAfter": seconds } runs the province's ending
			// actions through the script chat ("!<action>"), that many real seconds after the level
			// is there (the intros' LOCK_TIME holds the game time); "actions": [ lines ] runs those
			// instead (a mission's flags, CONQUER_LEVEL "<outcome>"). Not in a cinematic level,
			// which ends by itself.
			if (static bool conquerSent = false; !conquerSent && !campaignProvince.empty() && !campaignCinematic && client->getLevel()) {
				const nlohmann::json test = g_settings.value("campaignTest", nlohmann::json::object());
				const float after = test.value("conquerAfter", 0.0f);
				static uint64_t levelSince = 0;
				if (!levelSince)
					levelSince = SDL_GetTicks();
				if (after > 0.0f && (SDL_GetTicks() - levelSince) / 1000.0f > after) {
					conquerSent = true;
					if (test.contains("actions") && test["actions"].is_array()) {
						for (const auto& a : test["actions"])
							if (a.is_string())
								client->sendMessage("!" + a.get<std::string>());
					}
					else {
						client->sendMessage("!UPDATE_USER_PROFILE");
						client->sendMessage("!CONQUER_LEVEL");
					}
				}
			}
			client->tick();
			if (!onServerUi)
				srvMutex.lock();
			// (the server's thread serves the matchmaking too)
			{
				std::lock_guard<std::mutex> net(netMutex);
				Matchmaking::get().tick();
				netHandle();
				joinRunningGame();
				// test runs: "lobbyTest": { ..., "leaveAtStep": n } the host leaves its lockstep game
				// (Exit to Main Menu) once it is at step n; "leaveFile": path, once that file is there
				// (a test that waits for something first, as a spectator watching)
				static const nlohmann::json leaveTest = g_settings.value("lobbyTest", nlohmann::json::object());
				static const uint32_t leaveAt = leaveTest.value("leaveAtStep", 0u);
				static const std::string leaveFile = leaveTest.value("leaveFile", std::string());
				static uint64_t leaveCheckAt = 0;
				if (server->lockNet && server->lockNet->host && cliui.leaveAction.empty()) {
					bool leave = leaveAt && server->lockNet->step >= leaveAt;
					if (!leave && !leaveFile.empty() && SDL_GetTicks() >= leaveCheckAt) {
						leaveCheckAt = SDL_GetTicks() + 500;
						std::error_code ec;
						leave = std::filesystem::exists(std::filesystem::u8path(leaveFile), ec);
					}
					if (leave) {
						printf("Lobby test: the host leaves the game at step %u\n", server->lockNet->step);
						cliui.leaveAction = "exit_to_menu";
					}
				}
			}
			if (!onServerUi)
				srvMutex.unlock();
			// Ctrl+F1: the server's window (the whole game's state, editable): a cheat key, as F2 and F9 (F1 is the help)
			// (closing it always works)
			if (onServerUi ? KeyPressedUngated(KeyAction::ServerWindow) : (KeyPressed(KeyAction::ServerWindow) && cliui.cheatKeysAllowed())) {
				onServerUi = !onServerUi;
				if (onServerUi)
					srvMutex.lock();
				else
					srvMutex.unlock();
			}
			if (onServerUi) {
				server->tick();
				ImGuiImpl_NewFrame();
				srvdbg.draw();
				gfx->ClearFrame();
				gfx->BeginDrawing();
				gfx->InitImGuiDrawing();
				ImGuiImpl_Render(gfx);
				gfx->EndDrawing();
				HandleWindow();
			}
			else
				cliui.iter();
			runDiscordCallbacks();
		}
		if (onServerUi)
			srvMutex.unlock();
		LoadingSetPump(nullptr);
		LoadingAbort(); // (left before it loaded)

		stopServer = true;
		srvThread.join();
		gameRunning = false;
		// the spectator relay gets the rest of the game at once, and is told the host left
		server->relayHostEnd();
		server->stopRecording();
		server->replay.reset();
		leaveAction = cliui.leaveAction;
		leaveArg = cliui.leaveArg;
	}
	if (!g_windowQuit)
		afterGame(leaveAction, leaveArg);
}

// A multiplayer save game: its human players go to the host and the guests the lobby gave them;
// the ones nobody takes become AI Generals (a random one; "Setup My AI Player Stuff" starts its AI
// as the game set does for a player who leaves)
void QuickStartMenu::applySavedPlayers()
{
	if (savedPlayers.empty())
		return;
	std::vector<const GameObjBlueprint*> generals;
	const auto& playerTypes = server->gameSet->objBlueprints[Tags::GAMEOBJCLASS_PLAYER];
	for (size_t i = 0; i < playerTypes.size(); i++) {
		const std::string& name = playerTypes.names.getString(i);
		if (name.size() > 10 && StrCICompare(std::string_view(name).substr(name.size() - 10), " Kingmaker") == 0)
			generals.push_back(&playerTypes[i]);
	}
	// no client keeps a player the save gave it by its order
	for (size_t i = 0; i < server->clientLinks.size(); i++)
		server->setClientPlayerControl((int)i, 0);
	for (const SavedPlayer& sp : savedPlayers) {
		ServerGameObject* player = server->findObject(sp.playerId);
		if (!player)
			continue;
		int client = -1;
		if (sp.who == "H")
			client = 0;
		else if (sp.who.size() > 1 && sp.who[0] == 'G') {
			const int id = atoi(sp.who.c_str() + 1);
			for (const auto& [link, guestId] : guestIds)
				if (guestId == id)
					client = server->clientIndexOf((NetLink*)link);
		}
		if (client >= 0) {
			const std::string name = client > 0 ? server->clientInfos[client].name : playerName();
			server->setupPlayerControl(client, player->id, name);
			printf("Save game: player %u to client %d\n", player->id, client);
		}
		else if (!generals.empty()) {
			const GameObjBlueprint* general = generals[rand() % generals.size()];
			server->setupPlayerAI(player->id, general);
			printf("Save game: player %u to the AI (%s)\n", player->id, general->name.c_str());
		}
	}
}

std::string QuickStartMenu::playerName() const
{
	return g_settings.value("playerName", std::string("Player"));
}

void QuickStartMenu::sendGameSetFiles(NetLink* link)
{
	const char* dir = "Warrior Kings Game Set\\AI Generals";
	std::vector<std::pair<std::string, std::string>> files;
	// the game running: the files its game set was read with; a save game to be hosted: the ones
	// it keeps (its generals section, as Server::loadSaveGame will take them); else this
	// computer's folder
	bool chosen = false;
	if (gameRunning && server->gameSet) {
		for (const auto& [name, text] : server->gameSet->aiGeneralFiles)
			files.emplace_back(name, text);
		chosen = true;
	}
	else if (savselected < savegames.size()) {
		const std::string& file = savegames[savselected];
		if (file.size() > 4 && StrCICompare(std::string_view(file).substr(file.size() - 4), ".sav") == 0)
			if (const Server::SaveParts parts = Server::ReadSaveParts(("Save_Games\\" + file).c_str()); !parts.generals.empty()) {
				for (auto& [name, text] : Server::ReadGeneralFiles(parts.generals))
					files.emplace_back(name, std::move(text));
				chosen = true;
			}
	}
	std::unique_ptr<std::vector<std::string>> names(chosen ? nullptr : ListFiles(dir));
	if (names)
		for (const std::string& n : *names)
			if (n.size() > 4 && StrCICompare(std::string_view(n).substr(n.size() - 4), ".gsf") == 0) {
				const std::string path = std::string(dir) + "\\" + n;
				char* data = nullptr;
				int size = 0;
				LoadFile(path.c_str(), &data, &size, 1);
				files.emplace_back(n, std::string(data, size));
				free(data);
			}
	std::vector<std::string> refused;
	const std::vector<NetPacket> packets = GameSetFilePackets(files, &refused);
	for (const NetPacket& p : packets)
		link->send(p);
	for (const std::string& r : refused)
		printf("ERROR: Lobby: the AI General file %s is too large to send (more than %zu bytes): a guest plays its own\n",
			r.c_str(), (size_t)255 * GAME_SET_FILE_PART);
	printf("Lobby: sent %zu AI General files to a guest\n", files.size() - refused.size());
}

std::vector<NetPacket> QuickStartMenu::GameSetFilePackets(const std::vector<std::pair<std::string, std::string>>& all, std::vector<std::string>* refused)
{
	std::vector<const std::pair<std::string, std::string>*> files;
	for (const auto& f : all) {
		if (f.second.size() > 255 * GAME_SET_FILE_PART) {
			if (refused)
				refused->push_back(f.first);
			continue;
		}
		files.push_back(&f);
	}
	// the layout NetPacketWriter wrote (u16 file, u16 files, u8 part, u8 parts, name, text, both
	// zero-ended), in a raw packet: a part as long as GAME_SET_FILE_PART
	std::vector<NetPacket> packets;
	auto add = [&](size_t file, size_t part, size_t parts, const std::string& name, const std::string& text) {
		std::string d(1, (char)NETCLIMSG_GAME_SET_FILE);
		auto u16 = [&](size_t v) { d.push_back((char)(v & 255)); d.push_back((char)((v >> 8) & 255)); };
		u16(file);
		u16(files.size());
		d.push_back((char)part);
		d.push_back((char)parts);
		d += name;
		d.push_back('\0');
		d += text;
		d.push_back('\0');
		packets.emplace_back(std::move(d));
	};
	if (files.empty())
		add(0, 0, 1, std::string(), std::string());
	for (size_t f = 0; f < files.size(); f++) {
		const std::string& text = files[f]->second;
		const size_t parts = std::max<size_t>(1, (text.size() + GAME_SET_FILE_PART - 1) / GAME_SET_FILE_PART);
		for (size_t p = 0; p < parts; p++)
			add(f, p, parts, files[f]->first, text.substr(p * GAME_SET_FILE_PART, GAME_SET_FILE_PART));
	}
	return packets;
}

void QuickStartMenu::updateLobby()
{
	FrontEnd* fe = FrontEnd::get();
	// a long piece of work on this thread while hosting (the ground transitions, made once, as the
	// lobby looks at a level: a minute): the game port served meanwhile, who comes and goes kept
	// for netHandle, so that no guest times out
	if (hosting && enetOn) {
		LoadingSetWorkerPump([this]() { netKeepAlive(); });
		lobbyPumpSet = true;
	}
	else if (lobbyPumpSet) {
		LoadingSetWorkerPump(nullptr);
		lobbyPumpSet = false;
	}
	if (!fe || !hosting) {
		if (fe)
			fe->setMapWaiting(std::string());
		guestIds.clear();
		return;
	}
	std::vector<FrontEnd::Guest> list;
	for (NetLink* link : guests) {
		if (auto ci = std::find(server->clientLinks.begin(), server->clientLinks.end(), (NetLink*)link);
			ci != server->clientLinks.end() && server->clientInfos[ci - server->clientLinks.begin()].refused) {
			if (refusedSent.insert(link).second)
				link->disconnect(true);
			continue;
		}
		auto [it, isNew] = guestIds.try_emplace(link, nextGuestId);
		if (isNew)
			nextGuestId++;
		std::string name;
		std::vector<std::string> requests;
		if (auto ci = std::find(server->clientLinks.begin(), server->clientLinks.end(), (NetLink*)link); ci != server->clientLinks.end()) {
			auto& info = server->clientInfos[ci - server->clientLinks.begin()];
			name = info.name;
			// agent control: marked wherever the lobby shows the name (the guests' lobbies too)
			if (info.agent && !name.empty())
				name += " [AGENT]";
			requests = std::move(info.lobbyRequests);
			info.lobbyRequests.clear();
		}
		list.push_back({ it->second, name.empty() ? "Player " + std::to_string(it->second) : name, std::move(requests) });
	}
	for (auto it = guestIds.begin(); it != guestIds.end();)
		it = (std::find(guests.begin(), guests.end(), it->first) == guests.end()) ? guestIds.erase(it) : std::next(it);
	// a guest that said hello gets the host's AI General files, so that its game set is the same;
	// every guest again when the host picks another map or save (a save's are the ones it keeps)
	if (const std::string chosen = savselected < savegames.size() ? savegames[savselected] : std::string(); chosen != generalsFor) {
		if (!generalsFor.empty() || !generalsSent.empty())
			printf("Lobby: %s chosen, its AI General files to every guest again\n", chosen.c_str());
		generalsFor = chosen;
		generalsSent.clear();
	}
	// the map for the guests who lack it (NetMaps.h); the start waits for them
	if (const std::string level = savselected < savegames.size() ? "Save_Games\\" + savegames[savselected] : std::string(); level != server->mapOfferLevel)
		server->setMapOffer(level);
	fe->setMapWaiting(server->mapWaitingFor());
	for (NetLink* link : guests)
		if (!generalsSent.count(link))
			if (auto ci = std::find(server->clientLinks.begin(), server->clientLinks.end(), (NetLink*)link);
				ci != server->clientLinks.end() && !server->clientInfos[ci - server->clientLinks.begin()].name.empty()) {
				generalsSent.insert(link);
				sendGameSetFiles(link);
			}
	for (auto it = generalsSent.begin(); it != generalsSent.end();)
		it = (std::find(guests.begin(), guests.end(), *it) == guests.end()) ? generalsSent.erase(it) : std::next(it);
	for (auto it = refusedSent.begin(); it != refusedSent.end();)
		it = (std::find(guests.begin(), guests.end(), *it) == guests.end()) ? refusedSent.erase(it) : std::next(it);
	fe->setLobby(std::move(list), client->chatMessages, std::string(), "connected");

	// the lobby for the guests, again every second (for the ones who just joined), in parts
	const uint64_t now = SDL_GetTicks();
	if (!lobbyText.empty() && now - lobbySentTime >= 1000) {
		lobbySentTime = now;
		const size_t PART = 200;
		const size_t parts = std::min<size_t>(255, (lobbyText.size() + PART - 1) / PART);
		for (size_t i = 0; i < parts; i++) {
			NetPacketWriter msg(NETCLIMSG_LOBBY_STATE);
			msg.writeUint8((uint8_t)i);
			msg.writeUint8((uint8_t)parts);
			msg.writeStringZ(lobbyText.substr(i * PART, PART));
			for (NetLink* link : guests)
				link->send(msg);
		}
	}
}

// Test runs (two instances on one machine): "lobbyTest": { "host": "<level>", "guestSlot": n }
// hosts the level and starts once a guest has joined, with the guest at position n;
// { "join": "<address>", "chat": "<text>" } joins and says something in the lobby
void QuickStartMenu::lobbyTest()
{
	static bool done = false;
	const nlohmann::json test = g_settings.value("lobbyTest", nlohmann::json());
	if (done || !test.is_object() || modeChosen != MODE_UNDEFINED)
		return;
	// { "find": "<service>", "findOnly": bool }: looks for games (every second) and joins the
	// first that service lists; every listing is logged ("MATCHMAKING listing ...")
	if (test.contains("find")) {
		static uint64_t last = 0;
		static std::set<std::string> logged;
		const uint64_t now = SDL_GetTicks();
		if (now - last < 1000)
			return;
		last = now;
		Matchmaking::get().refresh();
		const std::string want = test.value("find", std::string());
		const std::string mine = ModManifest();
		for (const auto& s : Matchmaking::get().services())
			for (const GameListing& l : s->listings()) {
				char line[1024];
				snprintf(line, sizeof(line), "MATCHMAKING listing %s: \"%s\" host \"%s\" map \"%s\" players %d/%d spectators %d/%d password %d running %d version %s mods %s addresses %zu",
					s->id().c_str(), l.name.c_str(), l.hostName.c_str(), l.map.c_str(), l.players, l.places, l.spectators, l.maxSpectators, (int)l.password, (int)l.running,
					l.version.c_str(), l.modManifest.empty() ? "?" : CompareModLogic(l.modManifest, mine).empty() ? "match" : "differ", l.addresses.size());
				// with the ping (it comes with a later look); flushed, since tests stop the program
				const std::string withPing = std::string(line) + " ping " + std::to_string(MatchmakingPing(l));
				if (logged.insert(withPing).second) {
					printf("%s\n", withPing.c_str());
					fflush(stdout);
				}
			}
		MatchmakingService* service = Matchmaking::get().find(want);
		const std::vector<GameListing> list = service ? service->listings() : std::vector<GameListing>();
		if (list.empty() || test.value("findOnly", false))
			return;
		done = true;
		joinPassword = test.value("password", std::string());
		printf("Lobby test: joining %s's game listed by %s\n", list[0].hostName.c_str(), want.c_str());
		handleRequest({ "join_listing", want + "\t" + list[0].id });
		return;
	}
	// "watch": "<relay address>\t<game id>" watches through the spectator relay ("password" its)
	if (test.contains("watch")) {
		done = true;
		joinPassword = test.value("password", std::string());
		handleRequest({ "watch_relay", test.value("watch", std::string()) });
		return;
	}
	if (test.contains("join")) {
		done = true;
		// "password": "<text>" given to the host
		joinPassword = test.value("password", std::string());
		handleRequest({ "join", test.value("join", std::string("localhost")) });
		return;
	}
	FrontEnd* fe = FrontEnd::get();
	// { "load": "<save game>" }: host a saved game (the menu script matches the players and starts,
	// alone after 20 s); "loadGuests": <n> opens it once that many guests are here (on a busy
	// computer a guest's program took longer than those 20 s)
	if (const std::string save = test.value("load", std::string()); !save.empty()) {
		if (!hosting)
			handleRequest({ "host", "" });
		if ((int)guests.size() < test.value("loadGuests", 0))
			return;
		done = true;
		if (fe)
			fe->open("mpload." + save);
		return;
	}
	const std::string level = test.value("host", std::string());
	if (level.empty())
		return;
	if (!hosting) {
		handleRequest({ "select_level", level });
		// "password": "<text>" asked of guests
		handleRequest({ "host_password", test.value("password", std::string()) });
		handleRequest({ "spectator_password", test.value("spectatorPassword", std::string()) });
		handleRequest({ "host", "" });
		if (fe)
			fe->open("mphost");
		// "offer": ["nakama", ...] offers the game there too (as the lobby's "Offer on" ticks)
		std::string offer;
		for (const auto& s : test.value("offer", nlohmann::json::array()))
			if (s.is_string())
				offer += (offer.empty() ? "" : ",") + s.get<std::string>();
		if (!offer.empty())
			handleRequest({ "host_offer", offer });
		return;
	}
	// "settings": ["buildPolicy=2", ...] for the hosted lobby, once it is open (after the lobby
	// screen sent its own)
	static bool settingsApplied = false;
	if (!settingsApplied) {
		settingsApplied = true;
		// the lobby screen chose its own list's level as it opened: a map folder's the test's again
		// (the lobby offers the selected level's map to the guests, NetMaps.h, as its Start would
		// play it; an original level every computer has, nothing offered)
		if (fe && !test.value("solo", false) && !NetMaps::MapFolderOf(level).empty())
			fe->open("select:" + level);
		for (const auto& s : test.value("settings", nlohmann::json::array()))
			if (s.is_string())
				handleRequest({ "skirmish_setting", s.get<std::string>() });
	}
	// { "host": "<level>", "solo": true }: starts at once with no guest, the host alone (the other
	// positions empty)
	if (test.value("solo", false)) {
		done = true;
		const int players = atoi(level.c_str()) > 0 ? atoi(level.c_str()) : 2;
		std::string slots = "H;c1";
		for (int i = 2; i <= players; i++)
			slots += "|E";
		// "slots": "<slots>" as the skirmish menu sends them, instead
		if (const std::string given = test.value("slots", std::string()); !given.empty())
			slots = given;
		printf("Lobby test: starting %s alone with slots %s\n", level.c_str(), slots.c_str());
		// the settings as the menu's Start sends them (FrontEndUI.lua's SETTINGS defaults)
		for (const char* setting : { "mode=0", "startFood=500", "startWood=500", "startGold=200", "populationLimit=200",
			"randomiseResources=2", "kingPiece=0", "clearFogOfWar=0", "allowDiplomacy=0", "teamReconnaissance=0",
			"barbarianTribes=0", "resourcePoints=2500", "victoryPointLimit=10000", "valhallaModeFood=20000",
			"unitLives=0", "capturableFlags=4", "aggressiveAI=1", "recordGame=0" })
			handleRequest({ "skirmish_setting", setting });
		// "settings": ["allowSpectators=1", ...] besides, "password": "<text>" asked of guests
		for (const auto& s : test.value("settings", nlohmann::json::array()))
			handleRequest({ "skirmish_setting", s.get<std::string>() });
		hostPassword = server->password = test.value("password", std::string());
		// "spectatorPassword": "<text>": the spectators' own
		spectatorPassword = server->spectatorPassword = test.value("spectatorPassword", std::string());
		handleRequest({ "slots", slots });
		handleRequest({ "start_multiplayer", level });
		return;
	}
	// a guest with its name: wait a moment for its chat, then start
	static uint64_t joinedTime = 0;
	// "guestSlots": [2, 3, ...]: that many guests, in the order they came, at those positions
	// (else one, at "guestSlot")
	std::vector<int> guestSlots;
	for (const auto& s : test.value("guestSlots", nlohmann::json::array()))
		if (s.is_number_integer())
			guestSlots.push_back(s.get<int>());
	if (guestSlots.empty())
		guestSlots.push_back(test.value("guestSlot", 2));
	if (guests.size() < guestSlots.size())
		return;
	for (size_t g = 0; g < guestSlots.size(); g++) {
		auto ci = std::find(server->clientLinks.begin(), server->clientLinks.end(), (NetLink*)guests[g]);
		if (ci == server->clientLinks.end() || server->clientInfos[ci - server->clientLinks.begin()].name.empty() || !guestIds.count(guests[g]))
			return;
	}
	if (!joinedTime)
		joinedTime = SDL_GetTicks();
	// "selectAfterJoin": "<map or save>": a second after the guest came, the host picks that instead
	if (static bool reselected = false; !reselected && SDL_GetTicks() - joinedTime > 1000)
		if (const std::string other = test.value("selectAfterJoin", std::string()); !other.empty()) {
			reselected = true;
			printf("Lobby test: selecting %s\n", other.c_str());
			handleRequest({ "select_level", other });
		}
	if (SDL_GetTicks() - joinedTime < test.value("startAfter", 3000u))
		return;
	// (as the lobby's Start: not while a guest lacks the host's map)
	if (const std::string waiting = server->mapWaitingFor(); !waiting.empty()) {
		static std::string logged;
		if (waiting != logged)
			printf("Lobby test: %s\n", (logged = waiting).c_str());
		return;
	}
	done = true;
	const int players = atoi(level.c_str()) > 0 ? atoi(level.c_str()) : 2;
	// "aiGeneral": "<blueprint>" plays the other positions (else they are empty)
	const std::string aiGeneral = test.value("aiGeneral", std::string());
	const std::string other = aiGeneral.empty() ? std::string("E") : "A:" + aiGeneral + ";c" + std::to_string(guestSlots.size() + 2);
	std::string slots;
	for (int i = 1; i <= players; i++) {
		if (i > 1)
			slots += "|";
		const auto g = std::find(guestSlots.begin(), guestSlots.end(), i);
		slots += (i == 1) ? std::string("H;c1") : g != guestSlots.end()
			? "G" + std::to_string(guestIds[guests[g - guestSlots.begin()]]) + ";c" + std::to_string(g - guestSlots.begin() + 2) : other;
	}
	printf("Lobby test: starting %s with slots %s\n", level.c_str(), slots.c_str());
	for (const auto& s : test.value("settings", nlohmann::json::array()))
		handleRequest({ "skirmish_setting", s.get<std::string>() });
	handleRequest({ "slots", slots });
	handleRequest({ "start_multiplayer", level });
}

void QuickStartMenu::netInit()
{
	if (enetOn) return;
	// "hostBind": "127.0.0.1" only takes guests from this machine (tests)
	if (!enetHost)
		enetHost = std::make_unique<EnetHostTransport>();
	enetOn = enetHost->open(g_settings.value("hostBind", std::string()), (uint16_t)g_settings.value("hostPort", 1234));
	listingTime = 0;
}

void QuickStartMenu::netHandle(bool enetOnly)
{
	if (!enetOn || !enetHost) return;
	std::vector<HostTransport::Event> events;
	// (those that came while the game loaded: netKeepAlive)
	for (const auto& [connected, link] : heldNetEvents)
		events.push_back({ connected ? HostTransport::Event::CONNECTED : HostTransport::Event::DISCONNECTED, link });
	heldNetEvents.clear();
	enetHost->poll(events);
	if (!enetOnly)
		for (HostTransport* t : Matchmaking::get().hostTransports())
			t->poll(events);
	for (const HostTransport::Event& e : events) {
		if (e.type == HostTransport::Event::CONNECTED) {
			guests.push_back(e.link);
			if (server)
				server->addClient(e.link);
		}
		else if (auto it = std::find(guests.begin(), guests.end(), e.link); it != guests.end()) {
			guests.erase(it);
			if (server)
				server->removeClient(e.link);
		}
	}
	if (!enetOnly)
		updateListing();
}

void QuickStartMenu::netKeepAlive()
{
	if (!enetOn || !enetHost) return;
	std::vector<HostTransport::Event> events;
	enetHost->poll(events);
	for (const HostTransport::Event& e : events)
		heldNetEvents.emplace_back(e.type == HostTransport::Event::CONNECTED, e.link);
}

// The game as the matchmaking services list it, again every second (they pass it on when it
// changed)
void QuickStartMenu::updateListing()
{
	const uint64_t now = SDL_GetTicks();
	if (listingTime && now - listingTime < 1000)
		return;
	listingTime = now;
	GameListing l;
	static const std::string hostId = std::to_string(SDL_GetPerformanceCounter()) + "-" + std::to_string(rand());
	l.hostId = hostId;
	l.hostName = playerName();
	l.name = playerName() + "'s game";
	l.version = MatchmakingGameVersion();
	l.modManifest = ModManifest();
	l.modPolicy = server->modPolicy;
	l.password = !server->password.empty();
	l.allowSpectators = server->allowSpectators;
	l.maxSpectators = server->maxSpectators;
	l.running = gameRunning;
	// the spectator relay: spectators go there (its address and the game's id there)
	const Server::RelayInfo relay = server->relayInfo();
	if (server->allowSpectators && server->spectatorMode == 1) {
		l.maxSpectators = std::min(server->maxSpectators, (int)Server::MAX_RELAY_SPECTATORS);
		if (relay.registered) {
			l.relayAddress = relay.address;
			l.relayGame = relay.game;
			l.relayKey = relay.fingerprint;
		}
	}
	else
		l.maxSpectators = std::min(server->maxSpectators, (int)Server::MAX_DIRECT_SPECTATORS);
	if (gameRunning) {
		// a game in progress: its humans and the places a guest can take
		l.spectators = server->spectatorMode == 1 && server->allowSpectators ? (int)relay.spectators : server->spectatorCount();
		int humans = 0;
		for (size_t i = 0; i < server->clientLinks.size(); i++)
			if (server->clientPlayerObjects[i].get())
				humans++;
		l.players = humans;
		l.places = humans + (int)server->freeSeats().size();
	}
	else {
		// the lobby (FrontEndUI.lua's text): "level\nH|...\nG|...\nA|...\nE|..."
		size_t start = 0;
		int line = 0;
		while (start < lobbyText.size()) {
			size_t end = lobbyText.find('\n', start);
			if (end == std::string::npos)
				end = lobbyText.size();
			const std::string part = lobbyText.substr(start, end - start);
			if (line++ == 0)
				l.map = listingMap = part.substr(0, part.find('\t'));  // the title (after it: "\tP5/30", "\tV2500")
			else if (!part.empty()) {
				l.places++;
				if (part[0] == 'H' || part[0] == 'G')
					l.players++;
			}
			start = end + 1;
		}
		l.spectators = std::max(0, (int)guests.size() + 1 - l.players);
	}
	if (l.map.empty())
		l.map = listingMap;
	if (l.map.empty() && savselected < savegames.size()) {
		l.map = savegames[savselected];
		if (const size_t dot = l.map.rfind('.'); dot != std::string::npos)
			l.map.resize(dot);
	}
	// (written as JSON, whose dump() throws on text that isn't UTF-8)
	for (std::string* text : { &l.name, &l.hostName, &l.map })
		*text = Utf8Repaired(*text);
	// what the spectator relay is told of the game (its log, its spectators' welcome; RelayHost
	// sends it again when it changes)
	server->setRelayListing(nlohmann::json{ { "name", l.name }, { "host", l.hostName }, { "map", l.map }, { "version", l.version },
		{ "players", l.players }, { "places", l.places }, { "running", l.running } }.dump());
	HostContext context;
	context.enet = enetHost ? enetHost->host() : nullptr;
	context.port = (uint16_t)g_settings.value("hostPort", 1234);
	context.bind = g_settings.value("hostBind", std::string());
	Matchmaking::get().host(l, Matchmaking::get().offerOn, context);
}

// A lockstep game's guest (Server::LockNet): the host's start came (Client::lockstepBegin); this
// computer's own server sets the game up as the host's and plays the host's turns, this client
// sees it. The connection is served on this thread (ENet under netMutex, the server's thread
// reads and writes its link under it too), also while the server's thread loads.
void QuickStartMenu::playLockstepGuest(GuestConnection& connection, ClientInterface& cliui)
{
	// (the level to load, 'P', while the host loads its; else the start of a running game, 'B')
	// (the host's, nested at most NetJson::MAX_DEPTH deep: copies and dump() of it recurse)
	const nlohmann::json begin = NetJson::Parse(client->lockstepBegin.empty() ? client->lockstepPrepare : client->lockstepBegin);
	const std::string startFile = std::move(client->lockstepFile);
	client->lockstepBegin.clear();
	client->lockstepPrepare.clear();
	client->lockstepFile.clear();
	if (!begin.is_object())
		return;
	NetLink* hostLink = connection.link();
	client->localServer = true;
	client->serverLink = cli2srv;
	// a spectator through the relay: the host's key it checks the relay's game with
	server->watchHostFingerprint = watchGame.empty() ? std::string() : watchKey;
	std::mutex srvMutex, netMutex;
	std::atomic<bool> stopServer = false, serverLoading = true, hostGone = false;
	LoadingBegin();
	std::thread srvThread([this, &begin, &startFile, hostLink, &connection, &srvMutex, &netMutex, &stopServer, &serverLoading, &hostGone]() {
		tracy::SetThreadName("Server");
		srvMutex.lock();
		// (its 'R' to the host waits for this computer's screen: Server::lockstepGuestConnect)
		server->localLoadPending = true;
		// the start once loaded: the host's next packet
		auto waitBegin = [hostLink, &netMutex, &stopServer, &hostGone](nlohmann::json& out) {
			LoadingDetail("waiting for the host");
			const uint64_t since = SDL_GetTicks();
			while (!g_windowQuit && !stopServer && !hostGone && SDL_GetTicks() - since < 600000) {
				{
					std::lock_guard<std::mutex> net(netMutex);
					while (hostLink->available()) {
						const NetPacket p = hostLink->receive();
						if (p.data.size() > 2 && (uint8_t)p.data[0] == NETCLIMSG_LOCKSTEP && p.data[1] == 'B') {
							out = NetJson::Parse(std::string_view(p.data).substr(2));
							return out.is_object();
						}
					}
				}
				SDL_Delay(5);
			}
			return false;
		};
		// (the host's start, of any shape: one that throws, as a key of another type, is one that
		// can't be read; on this thread nothing else would catch it, and the program would end)
		bool ok = false;
		try {
			ok = SetUpLockstepGame(*server, begin, startFile, srv2cli, nullptr, waitBegin);
		}
		catch (const std::exception& e) {
			printf("Lockstep: the host's start: %s\n", e.what());
		}
		if (ok) {
			std::lock_guard<std::mutex> net(netMutex);
			server->lockstepGuestConnect(hostLink);
		}
		else
			printf("Lockstep: the host's start can't be read\n");
		serverLoading = false;
		srvMutex.unlock();
		while (ok && !g_windowQuit && !stopServer) {
			srvMutex.lock();
			{
				std::lock_guard<std::mutex> net(netMutex);
				// (the host's packets here too, a relay's through the matchmaking: the window's
				// thread stops while the window is held or a frame takes long)
				Matchmaking::get().tick();
				for (GuestConnection::Event e; (e = connection.poll()) != GuestConnection::NONE;)
					if (e == GuestConnection::DISCONNECTED)
						hostGone = true;
				if (hostGone)
					server->lockNet->hostGone = true;
				server->tick();
			}
			const bool catching = server->lockstepCatchingUp();
			srvMutex.unlock();
			// (catching up: the next turns at once)
			_sleep(catching ? 0 : 1000 / 60);
		}
	});
	cliui.singlePlayer = false;
	cliui.lockstepWaiting = [this]() { return server->lockstepWaiting(); };
	cliui.lockstepStopped = [this](bool* rejoinable) { return server->lockstepStopped(rejoinable); };
	// it runs the whole game: it can save it, as the host
	cliui.saveGame = [this, &srvMutex](const std::string& name) {
		if (name.find_first_of("\\/:*?\"<>|") != std::string::npos || name.find_first_not_of(" .") == std::string::npos)
			return false;
		const std::string path = PathToUtf8(g_userPath / "saved" / "Save_Games" / PathFromUtf8(name + ".sav"));
		srvMutex.lock();
		const bool ok = server->saveGame(path.c_str());
		srvMutex.unlock();
		printf("Saving the game to %s: %s\n", path.c_str(), ok ? "done" : "failed");
		refreshSaveGames(true);
		return ok;
	};
	// (the matchmaking's too: a relay's packets come through it, the start while this computer
	// waits for the host to load; under the lock, as the server's thread reads the link)
	auto serveConnection = [&]() {
		std::lock_guard<std::mutex> net(netMutex);
		for (GuestConnection::Event e; (e = connection.poll()) != GuestConnection::NONE;)
			if (e == GuestConnection::DISCONNECTED)
				hostGone = true;
		Matchmaking::get().tick();
	};
	while (!g_windowQuit && !cliui.wantsToLeave()) {
		serveConnection();
		if (serverLoading) {
			cliui.loadingFrame();
			continue;
		}
		if (server->exitToMenu || client->exitToMenu) {
			cliui.leaveAction = "exit_to_menu";
			break;
		}
		// test runs: "lobbyTest": { ..., "rejoinWhenDropped": true } clicks "Join again"
		if (static const bool rejoinTest = g_settings.value("lobbyTest", nlohmann::json::object()).value("rejoinWhenDropped", false); rejoinTest) {
			bool rejoinable = false;
			if (!server->lockstepStopped(&rejoinable).empty() && rejoinable) {
				printf("Lobby test: Join again\n");
				cliui.leaveAction = "rejoin";
				break;
			}
		}
		client->tick();
		// a late guest catching up: its client gets the game once its server is there
		if (!client->gameSet || !client->getLevel()) {
			if (const Server::LockNet* ln = server->lockNet.get(); ln && ln->received > 0) {
				static uint32_t shown = 0;
				if (ln->step / 250 != shown / 250) {
					shown = ln->step;
					LoadingDetail("catching up with the game: " + std::to_string(ln->step * 100 / std::max(1u, ln->received)) + "%");
				}
			}
			cliui.loadingFrame();
			continue;
		}
		cliui.iter();
		runDiscordCallbacks();
	}
	LoadingAbort(); // (left before it loaded)
	stopServer = true;
	srvThread.join();
	server->stopRecording(); // (the host recorded: so did this computer)
	server->lockNet.reset();
	client->serverLink = nullptr;
}

// The host's game: a guest who said hello to the running game gets the host's AI General files,
// its places (QuickStartMenu's lock held), then the game's state; one turned away is disconnected
// once the reason is sent
void QuickStartMenu::joinRunningGame()
{
	if (!enetOn)
		return;
	for (NetLink* link : guests) {
		auto ci = std::find(server->clientLinks.begin(), server->clientLinks.end(), (NetLink*)link);
		if (ci == server->clientLinks.end())
			continue;
		const int index = (int)(ci - server->clientLinks.begin());
		const Server::ClientInfo& info = server->clientInfos[index];
		if (info.joinedRunning && !info.refused && joinsSent.insert(link).second) {
			printf("Multiplayer: %s joins the running game\n", info.name.c_str());
			sendGameSetFiles(link);
			// the places first: the guest waits for one before it shows the game
			server->offerSeats(index);
		}
		// the game's state once the guest has the host's map (NetMaps.h: one who lacks it downloads
		// it first, its state would name a level it cannot load); a lockstep game's guest gets the
		// start once it has its place, which waits for the map too (Server::lockstepPlayTurn)
		if (joinsSent.count(link) && !server->clientInfos[index].refused && !server->lockNet
			&& server->hasHostMap(index) && statesSent.insert(link).second)
			server->sendStateTo(link);
		if (server->clientInfos[index].refused && refusedSent.insert(link).second)
			link->disconnect(true);
	}
	for (auto it = joinsSent.begin(); it != joinsSent.end();)
		it = (std::find(guests.begin(), guests.end(), *it) == guests.end()) ? joinsSent.erase(it) : std::next(it);
	for (auto it = refusedSent.begin(); it != refusedSent.end();)
		it = (std::find(guests.begin(), guests.end(), *it) == guests.end()) ? refusedSent.erase(it) : std::next(it);
	for (auto it = statesSent.begin(); it != statesSent.end();)
		it = (std::find(guests.begin(), guests.end(), *it) == guests.end()) ? statesSent.erase(it) : std::next(it);
}

void QuickStartMenu::netDeinit()
{
	if (!enetOn) return;
	enetOn = false;
	Matchmaking::get().stopHosting();
	enetHost->close();
}
