// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <memory>
#include "QuickSkirmishMenu.h"
#include "ModMenu.h"
#include "FrontEnd.h"

struct IRenderer;
struct NetLink;
struct NetPacket;
struct EnetHostTransport;
struct GameListing;
struct Server;
struct Client;
struct NetLocalBuffer;
struct NetLocalLink;
struct ClientInterface;
struct GuestConnection;

struct QuickStartMenu {
	QuickStartMenu(IRenderer* gfx);
	~QuickStartMenu();
	// The ImGui windows that the menus still open (skirmish settings, mods); the menu-time networking
	void draw();
	// What the player chose in the menus (FrontEnd requests)
	void handleRequest(const FrontEnd::Request& request);
	void launchGame();
private:
	std::vector<std::string> savegames;
	size_t savselected = 0;
	IRenderer* gfx;

	enum Mode {
		MODE_UNDEFINED = 0,
		MODE_SINGLEPLAYER = 1,
		MODE_MULTIPLAYER_HOST,
		MODE_MULTIPLAYER_JOIN,
	};
	Mode modeChosen = MODE_UNDEFINED;

	// the game port (ENet), and the guests through it or a matchmaking service's own transport
	std::unique_ptr<EnetHostTransport> enetHost;
	std::vector<NetLink*> guests;
	Server* server = nullptr;
	Client* client = nullptr;
	NetLocalBuffer* queue1 = nullptr, * queue2 = nullptr;
	NetLocalLink* srv2cli = nullptr, * cli2srv = nullptr;
	bool enetOn = false;

	bool showSkirmishWnd = false;

	// Multiplayer lobby. Host: the lobby screen is open (the network stays up), the guests' ids
	// (stable while they are connected) and the lobby text the guests are sent
	bool hosting = false;
	// the hosted lobby's connections served from long work on this thread (LoadingSetWorkerPump)
	bool lobbyPumpSet = false;
	std::map<NetLink*, int> guestIds;
	int nextGuestId = 1;
	std::string lobbyText;
	// the menu's Map Editor: the next level opens paused with the map editor
	bool editLevel = false;
	// a recording to play (its folder name in saved\Recordings), "" for a game
	std::string replayName;
	uint64_t lobbySentTime = 0;
	// the guests that have the host's AI General files
	std::set<NetLink*> generalsSent;
	std::string generalsFor; // the map or save the files sent were for
	// the guests who joined the running game and were sent its state; those turned away
	std::set<NetLink*> joinsSent, refusedSent, statesSent;
	// the password the host asks for (empty: none), the one the guest gives
	std::string hostPassword, joinPassword;
	// the spectators' own password (empty: the players'), Server::spectatorPassword
	std::string spectatorPassword;
	// the menus' music is playing (draw), stopped when a game starts
	bool menuMusic = false;
	void sendGameSetFiles(NetLink* link);
public:
	// The AI General files as NETCLIMSG_GAME_SET_FILE packets: each file in parts of GAME_SET_FILE_PART
	// bytes (raw packets, not NetPacketWriter's 256), at most 255 parts; a file longer than that is
	// left out and named in refused (it was cut at 38,250 bytes before, silently: guests and
	// spectators played another AI General than the host's)
	static constexpr size_t GAME_SET_FILE_PART = 16 * 1024;
	static std::vector<NetPacket> GameSetFilePackets(const std::vector<std::pair<std::string, std::string>>& files, std::vector<std::string>* refused = nullptr);
private:
	// Guest: the host to join ("address[:port]"), or a game from the list (matchmaking)
	std::string joinTarget;
	std::unique_ptr<GameListing> joinListing;
	// the game last joined, for "Join again" (a guest the host dropped: leaveAction "rejoin")
	std::string rejoinTarget;
	std::unique_ptr<GameListing> rejoinListing;
	// watching through the spectator relay: the game id there ("" a host's guest; joinTarget
	// then is the relay's address), the one for "Join again"; the fingerprint of the host's key
	// given with it ("" none: Server::watchHostFingerprint)
	std::string watchGame, rejoinWatchGame, watchKey, rejoinWatchKey;
	// Host: the game's listing for the matchmaking services, kept up to date while the network is
	// up (offered where Matchmaking::offerOn says)
	bool gameRunning = false;
	uint64_t listingTime = 0;
	std::string listingMap; // the lobby's name of the map, kept for the running game
	void updateListing();
	// Kingmaker campaign: the profile and province of the game being started or played
	std::string campaignProfile, campaignProvince;
	// step 17.11: the game is a node's cinematic level (its intro or outro, "campaign_cinematic"):
	// however it ends, nothing is won and the campaign map comes back
	bool campaignCinematic = false;
	// a campaign's video ("campaign_video": a game path), played before the next frame
	std::string pendingVideo;
	// a node's or a step's mission (mission.json, Mission.h) compiled and given to the game set;
	// "" on success, else why not (the node is played without it)
	std::string activateMission(const nlohmann::json& campaign, const std::string& missionPath);
	// A multiplayer save game being loaded: who takes each of its human players ("H" the host,
	// "G<guest id>", "AI": an AI General takes over)
	struct SavedPlayer {
		uint32_t playerId = 0;
		std::string who;
	};
	std::vector<SavedPlayer> savedPlayers;
	void applySavedPlayers();
	void updateLobby();
	void lobbyTest();
	std::string playerName() const;

	QuickSkirmishMenu skirmishMenu;
	ModMenu modMenu;

	// keepSelection: the selected level stays (a save game was added during the game)
	void refreshSaveGames(bool keepSelection = false);
	void selectSaveGame(const std::string& name);
	// A new server and client, for the next game
	void newSession();
	// After a game: what the player chose in the in-game menu
	void afterGame(const std::string& leaveAction, const std::string& leaveArg);
	void netInit();
	// the guests' connections; enetOnly: the direct ones alone, no listing (the server's thread,
	// under its lock, so that a window held or a long frame doesn't stop the game's packets)
	void netHandle(bool enetOnly = false);
	// the game port served while the server's thread loads the game (its lock held, the server
	// not to be changed): the packets kept in the links, who came and went for netHandle
	void netKeepAlive();
	std::vector<std::pair<bool, NetLink*>> heldNetEvents; // (connected, the link)
	void joinRunningGame();
	// a lockstep game's guest: this computer's server runs the host's game (QuickStartMenu.cpp)
	void playLockstepGuest(GuestConnection& connection, ClientInterface& cliui);
	void netDeinit();
};