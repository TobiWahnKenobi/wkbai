// wkbai - lockstep multiplayer: every peer runs the whole game, the host puts the messages in turns
// (Server::LockNet, server.h; RE repo docs/engine/lockstep.md)
// Licensed under the GNU General Public License 3

#include "server.h"
#include "settings.h"
#include "file.h"
#include "util/util.h"
#include "util/StriCompare.h"
#include "gameset/gameset.h"
#include "RelayProtocol.h"
#include <SDL3/SDL_timer.h>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <fstream>
#include <ctime>
#include <filesystem>

std::map<std::string, std::string> FingerprintParts(const std::string& text); // server.cpp

// the relay program has the game's message types as numbers (it doesn't include network.h)
static_assert(Relay::CLI_TEST == NETCLIMSG_TEST && Relay::CLI_GAME_SET_FILE == NETCLIMSG_GAME_SET_FILE
	&& Relay::CLI_JOIN_REFUSED == NETCLIMSG_JOIN_REFUSED && Relay::CLI_LOCKSTEP == NETCLIMSG_LOCKSTEP
	&& Relay::CLI_MAP_OFFER == NETCLIMSG_MAP_OFFER && Relay::CLI_MAP_FILE == NETCLIMSG_MAP_FILE && Relay::TO_GUEST == NETCLIMSG_RELAY
	&& Relay::SRV_TEST == NETSRVMSG_TEST && Relay::SRV_LOCKSTEP == NETSRVMSG_LOCKSTEP && Relay::SRV_MAP_STATE == NETSRVMSG_MAP_STATE
	&& Relay::TO_RELAY == NETSRVMSG_RELAY, "relay/RelayProtocol.h's message types differ from network.h's");
// (a host's delay past the relay's longest: its last packets' 'Q' cut short there)
static_assert(Relay::MAX_DELAY_SECONDS == Server::MAX_SPECTATOR_DELAY, "relay/RelayProtocol.h's longest delay differs from the game's");

namespace {

// the furthest past the step being played a guest keeps a turn: 2^22 steps, 23 hours of 20 ms
// steps (the most a game ahead of a guest catching up could be)
constexpr uint32_t MAX_TURNS_AHEAD = 1u << 22;

void PutU8(std::string& s, uint8_t v) { s.push_back((char)v); }
void PutU16(std::string& s, uint16_t v) { s.append((const char*)&v, 2); }
void PutU32(std::string& s, uint32_t v) { s.append((const char*)&v, 4); }
void PutU64(std::string& s, uint64_t v) { s.append((const char*)&v, 8); }

struct Reader {
	const std::string& s;
	size_t at;
	bool ok = true;
	bool has(size_t n) { if (at + n > s.size()) ok = false; return ok; }
	uint8_t u8() { if (!has(1)) return 0; return (uint8_t)s[at++]; }
	uint16_t u16() { uint16_t v = 0; if (has(2)) { memcpy(&v, s.data() + at, 2); at += 2; } return v; }
	uint32_t u32() { uint32_t v = 0; if (has(4)) { memcpy(&v, s.data() + at, 4); at += 4; } return v; }
	uint64_t u64() { uint64_t v = 0; if (has(8)) { memcpy(&v, s.data() + at, 8); at += 8; } return v; }
	std::string bytes(size_t n) { if (!has(n)) return std::string(); std::string r = s.substr(at, n); at += n; return r; }
};

std::string Head(uint8_t type, char kind) { std::string s(1, (char)type); s.push_back(kind); return s; }

// a turn: <step u32> <count u16>, then per message <client u8> <length u16> <bytes>
std::string TurnBody(uint32_t step, const std::vector<Server::LockNet::Msg>& msgs)
{
	std::string s;
	PutU32(s, step);
	PutU16(s, (uint16_t)msgs.size());
	for (const auto& m : msgs) {
		PutU8(s, m.client);
		PutU16(s, (uint16_t)m.data.size());
		s += m.data;
	}
	return s;
}

bool ReadTurn(Reader& r, uint32_t& step, std::vector<Server::LockNet::Msg>& msgs)
{
	step = r.u32();
	const uint16_t count = r.u16();
	msgs.clear();
	for (uint16_t i = 0; i < count && r.ok; i++) {
		Server::LockNet::Msg m;
		m.client = r.u8();
		const uint16_t length = r.u16();
		m.data = r.bytes(length);
		msgs.push_back(std::move(m));
	}
	return r.ok;
}

uint32_t Ticks() { return (uint32_t)SDL_GetTicks(); }

// about the memory a turn kept takes (LockNet::heldBytes): the map's node, each message's
uint64_t TurnHeldBytes(const std::vector<Server::LockNet::Msg>& msgs)
{
	uint64_t bytes = 64;
	for (const Server::LockNet::Msg& m : msgs)
		bytes += sizeof(Server::LockNet::Msg) + m.data.size();
	return bytes;
}

} // namespace

void Server::setupPlayerControl(int client, uint32_t playerId, const std::string& name)
{
	ServerGameObject* player = findObject(playerId);
	if (!player)
		return;
	setClientPlayerControl(client, playerId);
	if (!name.empty())
		player->setName(name);
	if (lockNet && lockNet->host)
		lockNet->setupActions.push_back({ "control", client, playerId, name });
}

void Server::setupPlayerAI(uint32_t playerId, const GameObjBlueprint* general)
{
	ServerGameObject* player = findObject(playerId);
	if (!player || !general)
		return;
	player->convertTo(general);
	if (const int setupAi = gameSet->events.names.getIndex("Setup My AI Player Stuff"); setupAi != -1)
		player->sendEvent(setupAi);
	if (lockNet && lockNet->host)
		lockNet->setupActions.push_back({ "ai", playerId, general->getFullId() });
}

void Server::lockstepSetupActions(const nlohmann::json& actions)
{
	if (!actions.is_array() || actions.empty())
		return;
	// (as applySavedPlayers: no client keeps a player the save gave it by its order)
	for (size_t i = 0; i < clientLinks.size(); i++)
		setClientPlayerControl((int)i, 0);
	for (const auto& a : actions) {
		if (!a.is_array() || a.empty())
			continue;
		const std::string kind = a[0].get<std::string>();
		if (kind == "control" && a.size() >= 4)
			setupPlayerControl(a[1].get<int>(), a[2].get<uint32_t>(), a[3].get<std::string>());
		else if (kind == "ai" && a.size() >= 3)
			setupPlayerAI(a[1].get<uint32_t>(), gameSet->getBlueprint(a[2].get<uint32_t>()));
	}
}

int Server::clientIndexOf(NetLink* link) const
{
	if (auto it = std::find(clientLinks.begin(), clientLinks.end(), link); it != clientLinks.end())
		return (int)(it - clientLinks.begin());
	if (lockNet)
		for (const LockNet::Peer& p : lockNet->peers)
			if (p.link == link)
				if (auto at = std::find(lockNet->applied.begin(), lockNet->applied.end(), p.id); at != lockNet->applied.end())
					return (int)(at - lockNet->applied.begin());
	return -1;
}

void Server::lockstepAddClient(NetLink* link)
{
	clientLinks.push_back(link);
	clientPlayerObjects.emplace_back();
	clientInfos.emplace_back();
}

static bool IsSaveFile(const std::string& file)
{
	return file.size() > 4 && StrCICompare(std::string_view(file).substr(file.size() - 4), ".sav") == 0;
}

void Server::lockstepHostPrepare(const std::string& levelFile)
{
	lockNet = std::make_unique<LockNet>();
	{
		std::lock_guard<std::mutex> lock(lockstepWaitingMutex);
		lockstepStoppedText.clear();
		lockstepRejoinable = false;
	}
	LockNet& ln = *lockNet;
	ln.host = true;
	ln.delay = std::max(1u, g_settings.value("lockstepDelay", 4u));
	ln.hashEvery = std::max(1u, g_settings.value("lockstepHashEvery", 10u));
	ln.maxLead = std::max(ln.delay + 2, g_settings.value("lockstepMaxLead", 50u));
	ln.realtime = g_settings.value("lockstepRealtime", true);
	ln.snapshotJoins = g_settings.value("lockstepSnapshotJoins", true);
	ln.desyncDrops = g_settings.value("lockstepDesyncDrops", true);
	ln.projected = { 0 };
	for (size_t i = 1; i < clientLinks.size(); i++) {
		LockNet::Peer p;
		p.link = clientLinks[i];
		p.id = ln.nextPeerId++;
		p.heardAt = Ticks();
		ln.peers.push_back(p);
		ln.projected.push_back(p.id);
		clientLinks[i] = ln.nullLink();
	}
	ln.applied = ln.projected;
	printf("LOCKSTEP host: %zu guests, turns %u steps after the messages, a hash every %u steps\n", ln.peers.size(), ln.delay, ln.hashEvery);
	if (levelFile.empty())
		return;
	// the guests load the level (a save game: its file) as this computer does; the start, with
	// the lobby's set-up, comes once it has (lockstepHostStart)
	const bool save = IsSaveFile(levelFile);
	if (save) {
		char* text = nullptr;
		int size = 0;
		LoadFile(levelFile.c_str(), &text, &size);
		ln.startFile.assign(text ? text : "", text ? size : 0);
		free(text);
	}
	nlohmann::json pj;
	pj["level"] = levelFile;
	pj["startFile"] = save;
	pj["peers"] = ln.projected;
	pj["fingerprint"] = simFingerprint();
	// the host's map folder (NetMaps.h): the guests play its copy, the one they were sent
	pj["mapPath"] = mapOfferGamePath;
	pj["mapHash"] = mapOfferHash;
	for (LockNet::Peer& p : ln.peers) {
		if (!p.link)
			continue;
		if (save)
			p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'F') + ln.startFile));
		pj["you"] = p.id;
		p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'P') + pj.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace)));
		p.prepared = true;
	}
	printf("LOCKSTEP host: the guests load %s too\n", levelFile.c_str());
}

void Server::lockstepHostStart(const std::string& setupJson, const std::string& levelFile)
{
	LockNet& ln = *lockNet;
	nlohmann::json b;
	b["setup"] = setupJson;
	b["level"] = levelFile;
	b["seed"] = lastSeed;
	b["peers"] = ln.projected;
	b["delay"] = ln.delay;
	b["hashEvery"] = ln.hashEvery;
	b["realtime"] = ln.realtime;
	b["fingerprint"] = simFingerprint();
	b["mapPath"] = mapOfferGamePath;
	b["mapHash"] = mapOfferHash;
	b["ai"] = aiSettingsText();
	b["windSeed"] = environment.settings.windSeed;
	b["allowSpectators"] = allowSpectators;
	b["maxSpectators"] = maxSpectators;
	b["aiTakeOver"] = aiTakeOver;
	b["paused"] = timeManager.paused;
	// the host records the game: so does every guest (the same turns: the same recording)
	b["recorded"] = recording != nullptr;
	lockstepClientsJson(b);
	// the Lua AIs as this computer has them (as a recording keeps them)
	nlohmann::json scripts = nlohmann::json::object();
	for (const auto& [id, name] : aiScripts) {
		std::string code;
		if (name.empty() || scripts.contains(name) || !luaAICode(name, code))
			continue;
		scripts[name] = code;
	}
	b["luaScripts"] = scripts;
	b["setupActions"] = ln.setupActions;
	// a save game: the guests get the file (a level, a map folder: they have their own)
	const bool save = IsSaveFile(levelFile);
	b["startFile"] = save;
	if (save && ln.startFile.empty()) {
		char* text = nullptr;
		int size = 0;
		LoadFile(levelFile.c_str(), &text, &size);
		ln.startFile.assign(text ? text : "", text ? size : 0);
		free(text);
	}
	// (invalid UTF-8 replaced, never thrown: the names are checked as they come, this is the backstop)
	ln.beginJson = b.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace);
	// the host plays the scripts as the guests get them
	keepLuaScripts(nlohmann::json::parse(ln.beginJson));
	for (LockNet::Peer& p : ln.peers) {
		if (p.gone || !p.link)
			continue;
		if (save && !p.prepared)
			p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'F') + ln.startFile));
		nlohmann::json mine = b;
		mine["you"] = p.id;
		mine["catchUp"] = false;
		p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'B') + mine.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace)));
		p.begun = true;
		p.heardAt = Ticks();
	}
	// the spectator relay (spectatorMode 1): connected now, it joins as a spectator
	relayHostStart();
	// without guests it goes at once
	ln.started = std::none_of(ln.peers.begin(), ln.peers.end(), [](const LockNet::Peer& p) { return p.begun && !p.gone; });
	printf("LOCKSTEP host: the start sent to %zu guests\n", ln.peers.size());
}

void Server::lockstepClientsJson(nlohmann::json& b)
{
	// the clients as they are now: their players, names, who watches
	nlohmann::json players = nlohmann::json::array(), names = nlohmann::json::array(), watching = nlohmann::json::array();
	if (clientInfos.size() > 0 && clientInfos[0].name.empty())
		clientInfos[0].name = clientDisplayName(0);
	for (size_t i = 0; i < clientLinks.size(); i++) {
		players.push_back(i < clientPlayerObjects.size() && clientPlayerObjects[i] ? clientPlayerObjects[i]->id : 0u);
		names.push_back(i < clientInfos.size() ? clientInfos[i].name : std::string());
		watching.push_back(i < clientInfos.size() && clientInfos[i].spectator);
	}
	b["players"] = players;
	b["names"] = names;
	b["spectators"] = watching;
}

void Server::lockstepSendJoins()
{
	LockNet& ln = *lockNet;
	// the spectator relay's fresh snapshot, when it asked for one
	relaySendJoins();
	for (LockNet::Peer& p : ln.peers) {
		if (p.begun || p.gone || !p.link)
			continue;
		auto at = std::find(clientLinks.begin(), clientLinks.end(), p.link);
		if (at == clientLinks.end())
			continue;
		const size_t index = at - clientLinks.begin();
		if (!(index < clientPlayerObjects.size() && clientPlayerObjects[index]) && !(index < clientInfos.size() && clientInfos[index].spectator))
			continue;
		nlohmann::json mine = nlohmann::json::parse(ln.beginJson);
		mine["you"] = p.id;
		mine["catchUp"] = true;
		// the spectator relay: its spectators watch (their client has no player)
		if (p.relay) {
			mine["watch"] = true;
			mine["hostKey"] = relayHostKey();
		}
		// the game as it is, when a save of it plays the same game (else every turn so far)
		std::string snapshot;
		const uint32_t savingFrom = Ticks();
		if (lockstepSnapshot(p.id, mine, snapshot) < 0)
			continue;
		const uint32_t snapshotMs = Ticks() - savingFrom; // (the game stands still while it is saved)
		const size_t firstTurn = snapshot.empty() ? 0 : ln.step;
		if (!snapshot.empty())
			p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'F') + snapshot));
		else if (mine.value("startFile", false))
			p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'F') + ln.startFile));
		p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'B') + mine.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace)));
		// the turns from there (all: from the start), in packets of about 60 kB
		std::string batch;
		size_t sent = 0;
		for (size_t t = firstTurn; t < ln.log.size(); t++) {
			const std::string& body = ln.log[t];
			if (batch.size() + body.size() > 60000) {
				p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'K') + batch));
				batch.clear();
			}
			batch += body;
			sent++;
		}
		if (!batch.empty())
			p.link->send(NetPacket(Head(NETCLIMSG_LOCKSTEP, 'K') + batch));
		*at = ln.nullLink();
		p.begun = true;
		p.heardAt = Ticks();
		if (snapshot.empty())
			printf("LOCKSTEP host: guest %u (client %zu) gets the start and %zu turns to catch up\n", p.id, index, sent);
		else
			printf("LOCKSTEP host: guest %u (client %zu) gets the game at step %u (%zu kB, saved in %u ms) and %zu turns\n", p.id, index, ln.step, snapshot.size() / 1024, snapshotMs, sent);
	}
}

int Server::lockstepSnapshot(uint32_t peerId, nlohmann::json& mine, std::string& snapshot)
{
	LockNet& ln = *lockNet;
	// (a Lua AI's state is saved only by its saveState and loadState)
	bool luaAI = false;
	for (const auto& [player, script] : aiScripts)
		if (!script.empty())
			if (ServerGameObject* po = findObject(player)) {
				bool saveable = true;
				po->aiController.luaStateText(&saveable);
				luaAI |= !saveable;
			}
	if (!ln.snapshotJoins || luaAI || replay)
		return 0;
	// a few steps waited for the orders being spread to be done
	uint32_t& waited = ln.snapshotWait[peerId];
	if (!pendingCommands.empty()) {
		if (waited < 500) {
			waited++;
			return -1;
		}
		return 0;
	}
	// (in memory: no wait for the disk while every peer is held, and all of the game whatever the
	// "saveFormat" setting, whose original format would leave the AI and the rest in side files)
	if (!saveGameToMemory(snapshot) || snapshot.empty())
		return 0;
	ln.snapshotAt = ln.step;
	mine["snapshot"] = true;
	mine["snapshotStep"] = ln.step;
	mine["psTime"] = timeManager.psCurrentTime;
	mine["timeSpeed"] = timeManager.timeSpeed;
	mine["paused"] = timeManager.paused;
	mine["recorded"] = recording != nullptr;
	mine["peers"] = ln.applied;
	mine["ai"] = aiSettingsText();
	mine["startFile"] = true;
	lockstepClientsJson(mine);
	return 1;
}

void Server::lockstepGuestSnapshot(const nlohmann::json& begin)
{
	LockNet& ln = *lockNet;
	ln.step = begin.value("snapshotStep", 0u);
	ln.snapshotAt = ln.step;
	ln.received = ln.step;
	timeManager.psCurrentTime = begin.value("psTime", timeManager.psCurrentTime);
	timeManager.currentTime = (float)timeManager.psCurrentTime / 1000.0f;
	timeManager.timeSpeed = begin.value("timeSpeed", 1.0f);
}

void Server::lockstepGuestClients(const nlohmann::json& begin, NetLink* localLink)
{
	lockNet = std::make_unique<LockNet>();
	{
		std::lock_guard<std::mutex> lock(lockstepWaitingMutex);
		lockstepStoppedText.clear();
		lockstepRejoinable = false;
	}
	LockNet& ln = *lockNet;
	ln.host = false;
	ln.me = begin.value("you", 0u);
	ln.localLink = localLink;
	clientLinks.clear();
	clientPlayerObjects.clear();
	clientInfos.clear();
	for (const auto& id : begin.value("peers", nlohmann::json::array())) {
		const uint32_t peer = id.get<uint32_t>();
		lockstepAddClient(peer == ln.me ? localLink : ln.nullLink());
		ln.applied.push_back(peer);
		if (peer == ln.me)
			ln.joined = true;
	}
	// the host's simulation settings
	const auto parts = FingerprintParts(begin.value("fingerprint", std::string()));
	if (auto it = parts.find("settings"); it != parts.end())
		applySimSettings(it->second);
}

void Server::lockstepGuestBegin(const nlohmann::json& begin)
{
	LockNet& ln = *lockNet;
	ln.delay = begin.value("delay", 4u);
	ln.hashEvery = std::max(1u, begin.value("hashEvery", 10u));
	ln.realtime = begin.value("realtime", true);
	ln.caughtUp = !begin.value("catchUp", false);
	ln.watch = begin.value("watch", false);
	// a spectator through the relay: the host's key, its signatures checked with, if it is the one
	// this computer was told of outside the relay
	if (ln.watch) {
		const std::string key = Relay::FromHex(begin.value("hostKey", std::string()));
		const std::string fingerprint = Relay::HostKeyFingerprint(key);
		if (watchHostFingerprint.empty()) {
			ln.hostKey = key;
			printf("LOCKSTEP spectator: %s\n", key.empty() ? "the host signs no hashes: the spectator relay's game can't be checked"
				: ("the host's key " + fingerprint + " (none given to check it with: the spectator relay is trusted)").c_str());
			tellClient(0, key.empty() ? "Spectators: the host signs no state hashes: this game can't be checked against the host's."
				: "Spectators: no host key given (relay/game/key): the relay is trusted to show the host's game.");
		}
		else if (!Relay::SameBytes(fingerprint, watchHostFingerprint)) {
			printf("LOCKSTEP spectator: the host's key on the relay is %s, not %s\n", fingerprint.empty() ? "none" : fingerprint.c_str(), watchHostFingerprint.c_str());
			ln.hostKey.clear();
			ln.badHostKey = true;
		}
		else {
			ln.hostKey = key;
			printf("LOCKSTEP spectator: the host's key %s, as given\n", fingerprint.c_str());
		}
	}
	// (a client that came or went while the host loaded: the clients as the start has them)
	std::vector<uint32_t> peers;
	for (const auto& id : begin.value("peers", nlohmann::json::array()))
		peers.push_back(id.get<uint32_t>());
	if (peers != ln.applied) {
		printf("LOCKSTEP guest %u: the clients changed while the host loaded\n", ln.me);
		const size_t keep = std::min(clientLinks.size(), peers.size());
		clientLinks.resize(keep);
		clientPlayerObjects.resize(keep);
		clientInfos.resize(keep);
		ln.joined = false;
		for (size_t i = 0; i < peers.size(); i++) {
			NetLink* link = peers[i] == ln.me ? ln.localLink : ln.nullLink();
			if (i < keep)
				clientLinks[i] = link;
			else
				lockstepAddClient(link);
			ln.joined |= peers[i] == ln.me;
		}
		ln.applied = peers;
	}
	const auto parts = FingerprintParts(begin.value("fingerprint", std::string()));
	if (auto it = parts.find("settings"); it != parts.end())
		applySimSettings(it->second);
	allowSpectators = begin.value("allowSpectators", false);
	maxSpectators = begin.value("maxSpectators", 4);
	aiTakeOver = begin.value("aiTakeOver", true);
	// the host's Lua AIs, used instead of this computer's (AIController::startLuaAI)
	keepLuaScripts(begin);
}

void Server::keepLuaScripts(const nlohmann::json& begin)
{
	keptScripts.clear();
	// (a name from the host, or from a relay anyone may run: a file name only, no folder; a
	// recording writes them as files: a name as "../../x" or an absolute one would be written
	// outside its folder, a device's, as CON, to the console: FileNameOk)
	const auto fileName = [](const std::string& n) {
		return n.size() < 128 && n.find("..") == std::string::npos && FileNameOk(n) && FileNameOk(n + ".lua");
	};
	const nlohmann::json none = nlohmann::json::object();
	const nlohmann::json& scripts = begin.contains("luaScripts") && begin["luaScripts"].is_object() ? begin["luaScripts"] : none;
	for (const auto& [name, text] : scripts.items()) {
		if (!fileName(name) || !text.is_string()) {
			printf("Lockstep: the host's Lua AI \"%.60s\" left out (not a file name)\n", name.c_str());
			continue;
		}
		keptScripts[luaAIKey(name)] = text.get_ref<const std::string&>();
	}
}

void Server::lockstepGuestStart(const nlohmann::json& begin, NetLink* hostLink)
{
	LockNet& ln = *lockNet;
	applyAiSettingsText(begin.value("ai", std::string()));
	printf("LOCKSTEP guest: the host's options: improvedFormations %d, formationsFaceAttacks %d, threatAvoidance %d\n",
		(int)improvedFormations, (int)formationsFaceAttacks, (int)threatAvoidance);
	// test runs: "lobbyTest": { ..., "keepOwnOptions": true } plays by its own, as every guest did
	// before 2026-12-25 (it goes out of sync: test_lockstep's test_own_options_noticed)
	if (g_settings.value("lobbyTest", nlohmann::json::object()).value("keepOwnOptions", false))
		readPlayOptions();
	timeManager.paused = begin.value("paused", true);
	const auto players = begin.value("players", nlohmann::json::array());
	const auto names = begin.value("names", nlohmann::json::array());
	const auto watching = begin.value("spectators", nlohmann::json::array());
	for (size_t i = 0; i < clientLinks.size(); i++) {
		if (i < names.size())
			clientInfos[i].name = HostLine(names[i].get<std::string>(), 100); // (a relay's of a megabyte, drawn every frame)
		if (i < watching.size())
			clientInfos[i].spectator = watching[i].get<bool>();
		const uint32_t id = i < players.size() ? players[i].get<uint32_t>() : 0u;
		const ServerGameObject* now = i < clientPlayerObjects.size() ? clientPlayerObjects[i].get() : nullptr;
		if ((now ? now->id : 0u) != id)
			setClientPlayerControl((int)i, id);
	}
	// what differs from the host's (the host stops the game when anything but the build does)
	const auto hostParts = FingerprintParts(begin.value("fingerprint", std::string()));
	const auto mine = FingerprintParts(simFingerprint());
	for (const auto& [part, value] : hostParts)
		if (auto it = mine.find(part); it == mine.end() || it->second != value)
			printf("LOCKSTEP guest: %s differs from the host's: host %s, here %s\n", part.c_str(), value.c_str(), it == mine.end() ? "(none)" : it->second.c_str());
	ln.started = true;
	printf("LOCKSTEP guest %u: the game set up as the host's%s\n", ln.me, ln.caughtUp ? "" : ", catching up");
	if (hostLink)
		lockstepGuestConnect(hostLink);
}

void Server::lockstepGuestConnect(NetLink* hostLink)
{
	LockNet& ln = *lockNet;
	ln.hostLink = hostLink;
	// (ready once its own screen has loaded too: the host's first step waits for it, so that the
	// game's clock doesn't run while a player still loads; lockstepGuestNetwork sends it then)
	if (ln.caughtUp && localLoadPending)
		ln.readyHeld = true;
	else if (ln.caughtUp)
		hostLink->send(NetPacket(Head(NETSRVMSG_LOCKSTEP, 'R') + simFingerprint()));
}

void Server::lockstepStop(uint32_t step, const std::string& reason, bool rejoinable)
{
	lockstepSetWaiting(std::string());
	LockNet& ln = *lockNet;
	if (ln.stopped)
		return;
	ln.stopped = true;
	ln.stopReason = reason;
	{
		std::lock_guard<std::mutex> lock(lockstepWaitingMutex);
		lockstepStoppedText = reason.empty() ? std::string("the game stopped") : reason;
		lockstepRejoinable = rejoinable;
	}
	ln.desyncStep = step;
	printf("LOCKSTEP STOP at step %u: %s\n", step, reason.c_str());
	NetPacketWriter chat(NETCLIMSG_TEST);
	chat.writeStringZ(NetPacketWriter::cutUtf8("The game stops: " + reason, 250));
	sendToAll(chat);
	if (ln.host) {
		std::string packet = Head(NETCLIMSG_LOCKSTEP, 'D');
		PutU32(packet, step);
		packet += reason;
		for (LockNet::Peer& p : ln.peers)
			if (p.begun && !p.gone && p.link)
				p.link->send(NetPacket(packet));
	}
}

void Server::lockstepCompare(uint32_t peerIndex, uint32_t step)
{
	LockNet& ln = *lockNet;
	LockNet::Peer& p = ln.peers[peerIndex];
	if (p.outOfSync)
		return;
	auto mine = ln.hashes.find(step);
	auto theirs = p.hashes.find(step);
	if (mine == ln.hashes.end() || theirs == p.hashes.end())
		return;
	ln.hashesCompared++;
	if (mine->second != theirs->second) {
		char text[200];
		snprintf(text, sizeof(text), "out of sync at step %u (%.1f s): guest %u's state %016llx, the host's %016llx", step,
			step * (timeManager.stepMs ? timeManager.stepMs : 20) / 1000.0, p.id, (unsigned long long)theirs->second, (unsigned long long)mine->second);
		if (ln.desyncDrops) {
			// (it leaves once the packets are read: lockstepDropOutOfSync)
			p.outOfSync = true;
			p.outOfSyncStep = step;
			ln.desyncStep = step;
			ln.desyncs++;
			printf("LOCKSTEP host: %s: the guest leaves the game\n", text);
		}
		else
			lockstepStop(step, text);
	}
	p.hashes.erase(theirs);
}

void Server::lockstepCheckHostHash(uint32_t step)
{
	LockNet& ln = *lockNet;
	auto theirs = ln.hostHashes.find(step);
	auto mine = ln.hashes.find(step);
	if (theirs == ln.hostHashes.end() || mine == ln.hashes.end() || ln.stopped)
		return;
	const uint64_t host = theirs->second;
	ln.hostHashes.erase(theirs);
	ln.hostHashesCompared++;
	if (mine->second != host) {
		char text[240];
		snprintf(text, sizeof(text), "out of sync with the host at step %u (this computer's state %016llx, the host's %016llx): join it again from the Multiplayer menu",
			step, (unsigned long long)mine->second, (unsigned long long)host);
		lockstepStop(step, text, true);
		return;
	}
	if (ln.hostHashesCompared % 150 == 0)
		printf("LOCKSTEP spectator at step %u: %llu host hashes compared, all the same\n", ln.step, (unsigned long long)ln.hostHashesCompared);
}

void Server::lockstepCheckHostSignatures()
{
	LockNet& ln = *lockNet;
	if (ln.stopped)
		return;
	if (ln.badHostKey) {
		lockstepStop(ln.step, "not the host's game: the spectator relay names another key than the host's (the one this computer was given)", true);
		return;
	}
	if (ln.hostKey.empty())
		return;
	auto hashOf = [](void* context, uint32_t s, uint64_t& hash) {
		const auto& hashes = *(const std::map<uint32_t, uint64_t>*)context;
		const auto it = hashes.find(s);
		if (it == hashes.end())
			return false;
		hash = it->second;
		return true;
	};
	const uint32_t firstHash = ln.hashes.empty() ? UINT32_MAX : ln.hashes.begin()->first;
	for (auto it = ln.signatures.begin(); it != ln.signatures.end();) {
		// (of steps before this computer's first hash, a snapshot's: never to be checked)
		if (it->from < firstHash || it->every != ln.hashEvery) {
			it = ln.signatures.erase(it);
			continue;
		}
		// (this computer isn't there yet)
		if (ln.hashes.find(it->to) == ln.hashes.end()) {
			++it;
			continue;
		}
		const std::string message = Relay::HashesMessage(it->from, it->to, it->every, hashOf, &ln.hashes);
		if (!Relay::HostVerify(ln.hostKey, message, it->signature)) {
			char text[260];
			snprintf(text, sizeof(text), "not the host's game: the host's signed state hashes of steps %u to %u differ from this computer's (the spectator relay's game is changed, or out of sync)", it->from, it->to);
			lockstepStop(it->to, text, true);
			return;
		}
		ln.signedThrough = std::max(ln.signedThrough, it->to);
		ln.signaturesChecked++;
		if (ln.signaturesChecked == 1 || ln.signaturesChecked % 20 == 0)
			printf("LOCKSTEP spectator at step %u: %llu host signatures checked, all the host's (steps up to %u)\n", ln.step, (unsigned long long)ln.signaturesChecked, ln.signedThrough);
		it = ln.signatures.erase(it);
	}
	// held back: once caught up, one at least every 3 signatures' steps
	const uint32_t span = Relay::SIGN_EVERY * ln.hashEvery;
	if (!ln.caughtUp) {
		ln.signedThrough = std::max(ln.signedThrough, ln.step);
		return;
	}
	if (ln.step > ln.signedThrough + 3 * span + ln.delay) {
		char text[260];
		snprintf(text, sizeof(text), "the spectator relay passes on no signed state hashes of the host's since step %u: the game it shows can't be trusted", ln.signedThrough);
		lockstepStop(ln.step, text, true);
	}
}

void Server::lockstepDropOutOfSync()
{
	LockNet& ln = *lockNet;
	for (LockNet::Peer& p : ln.peers) {
		if (!(p.outOfSync || p.tooSlow) || p.gone || !p.link)
			continue;
		char text[240];
		if (p.outOfSync)
			snprintf(text, sizeof(text), "out of sync with the host at step %u: this computer left the game%s; join it again from the Multiplayer menu",
				p.outOfSyncStep, aiTakeOver ? ", an AI General plays its side" : "");
		else
			snprintf(text, sizeof(text), "this computer held the game back too long (%u s, at step %u): it left the game%s; join it again from the Multiplayer menu",
				g_settings.value("lockstepDropStalledAfter", 60u), ln.step, aiTakeOver ? ", an AI General plays its side" : "");
		printf("LOCKSTEP host: guest %u leaves: %s\n", p.id, text);
		std::string packet = Head(NETCLIMSG_LOCKSTEP, 'D');
		PutU32(packet, p.outOfSync ? p.outOfSyncStep : ln.step);
		packet += text;
		NetLink* link = p.link;
		link->send(NetPacket(packet));
		// as if it had left: its 'L' in the next turn, the AI General
		const int index = clientIndexOf(link);
		const std::string name = index >= 0 ? clientDisplayName(index) : std::string("A guest");
		removeClient(link);
		link->disconnect(true);
		NetPacketWriter chat(NETCLIMSG_TEST);
		chat.writeStringZ(NetPacketWriter::cutUtf8(name + (p.outOfSync ? " went out of sync with this game and left it" : " held the game back too long and left it"), 200));
		sendToAll(chat);
		p.behindSince = 0;
	}
}

void Server::lockstepWaitCheck(uint32_t now)
{
	LockNet& ln = *lockNet;
	const uint32_t dropAfter = g_settings.value("lockstepDropStalledAfter", 60u) * 1000u;
	std::string names;
	uint32_t longest = 0;
	for (LockNet::Peer& p : ln.peers) {
		const bool holding = ln.started && !ln.stopped && p.begun && p.ready && !p.gone && !p.outOfSync && !p.tooSlow
			&& p.played + lockstepLeadAllowed(p) < ln.step;
		if (!holding) {
			p.behindSince = 0;
			continue;
		}
		if (!p.behindSince)
			p.behindSince = now ? now : 1;
		const uint32_t waited = now - p.behindSince;
		// (a second: a short hitch says nothing)
		if (waited >= 1000) {
			const int index = clientIndexOf(p.link);
			names += (names.empty() ? "" : ", ") + (index >= 0 ? clientDisplayName(index) : std::string("a guest"));
			longest = std::max(longest, waited);
		}
		if (dropAfter && waited >= dropAfter)
			p.tooSlow = true;
	}
	std::string text;
	if (!names.empty()) {
		char tail[96];
		snprintf(tail, sizeof(tail), "... %u s", longest / 1000);
		text = "Waiting for " + names + tail;
		if (dropAfter && longest + 15000 >= dropAfter) {
			snprintf(tail, sizeof(tail), " (leaves the game in %u s)", (dropAfter - std::min(longest, dropAfter)) / 1000);
			text += tail;
		}
	}
	if (text != ln.waitingSent) {
		ln.waitingSent = text;
		const std::string packet = Head(NETCLIMSG_LOCKSTEP, 'W') + text;
		for (LockNet::Peer& p : ln.peers)
			if (p.begun && !p.gone && p.link && !p.behindSince)
				p.link->send(NetPacket(packet));
		if (!text.empty())
			printf("LOCKSTEP host at step %u: %s\n", ln.step, text.c_str());
	}
	lockstepSetWaiting(text);
}

void Server::lockstepHostNetwork()
{
	LockNet& ln = *lockNet;
	const uint32_t now = Ticks();
	for (size_t k = 0; k < ln.peers.size(); k++) {
		LockNet::Peer& p = ln.peers[k];
		if (p.gone || !p.link || !p.begun)
			continue;
		for (int n = 0; n < 500 && p.link->available(); n++) {
			const NetPacket packet = p.link->receive();
			if (packet.data.size() < 2 || (uint8_t)packet.data[0] != NETSRVMSG_LOCKSTEP)
				continue;
			p.heardAt = now;
			const char kind = packet.data[1];
			Reader r{ packet.data, 2 };
			// the spectator relay: only its keep-alive is read (how far it has the turns); nothing of
			// it goes into a turn, it is never waited for, its hashes are never compared
			if (p.relay) {
				if (kind == 'A')
					p.played = std::max(p.played, std::min(r.u32(), ln.closed)); // (not past the turns sent)
				continue;
			}
			if (kind == 'C') {
				// (with the filter network() has for the host's own: a guest with no player only talks)
				const uint8_t type = packet.data.size() > 2 ? (uint8_t)packet.data[2] : 0;
				auto at = std::find(ln.applied.begin(), ln.applied.end(), p.id);
				const int index = at == ln.applied.end() ? -1 : (int)(at - ln.applied.begin());
				// (too many chat lines at once: dropped, the sender told)
				if (index > 0 && type == NETSRVMSG_TEST && acceptsMessage(index, type) && !chatAllowed(index, packet.data.substr(2)))
					continue;
				// a spectator's chat: relayed to the spectators, not a turn (Server::spectatorChat)
				if (index > 0 && type == NETSRVMSG_TEST && spectatorInGame(index) && acceptsMessage(index, type)) {
					std::string text = NetPacketWriter::validUtf8(packet.data.substr(3).c_str()); // (zero-ended)
					if (!text.empty() && text[0] == '\x01') // (no allies to a spectator)
						text.erase(0, 1);
					spectatorChat(text);
				}
				else if (!ln.stopped && index >= 0 && acceptsMessage(index, type) && !IsLocalMessage(type)) {
					// (a client's message fits a NetPacketWriter; more, or more than the burst and the
					// rate allow, is a changed client's: dropped, said once a second)
					// det: the host's own decision before the turn, sent to every peer alike
					p.messageTokens = std::min(LockNet::MESSAGE_BURST, p.messageTokens + (now - p.messagesCountedAt) * (LockNet::MESSAGE_RATE / 1000.0f));
					p.messagesCountedAt = now;
					if (packet.data.size() - 2 > NetPacketWriter::NET_MAX_PACKET_SIZE || p.messageTokens < 1.0f) {
						if (p.messagesDropped++ % (uint32_t)LockNet::MESSAGE_RATE == 0)
							printf("LOCKSTEP host: guest %u's message dropped (%zu bytes; %u dropped so far)\n", p.id, packet.data.size() - 2, p.messagesDropped);
						continue;
					}
					p.messageTokens -= 1.0f;
					ln.pending.push_back({ p.id, 0, packet.data.substr(2) });
				}
			}
			else if (kind == 'R') {
				p.ready = true;
				p.fingerprint = packet.data.substr(2);
				// the same game set, map, Lua, settings: else it can't play the same game
				const auto mine = FingerprintParts(simFingerprint());
				const auto theirs = FingerprintParts(p.fingerprint);
				for (const auto& [part, value] : mine) {
					auto it = theirs.find(part);
					const std::string other = it == theirs.end() ? std::string("(none)") : it->second;
					if (other == value)
						continue;
					printf("LOCKSTEP host: guest %u's %s differs: %s, the host's %s\n", p.id, part.c_str(), other.c_str(), value.c_str());
					if (part != "build")
						lockstepStop(ln.step, "guest " + std::to_string(p.id) + "'s " + part + " differs from the host's");
				}
				printf("LOCKSTEP host: guest %u is ready (at step %u)\n", p.id, p.played);
			}
			else if (kind == 'A') {
				// (a changed guest's: no step past the turns sent, which wrapped the lead's sum)
				p.played = std::max(p.played, std::min(r.u32(), ln.closed));
				const uint8_t hashed = r.u8();
				const uint32_t step = r.u32();
				const uint64_t hash = r.u64();
				// (only a hashed step of the turns sent, not one the host has let go: a changed guest's
				// others stayed uncompared, kept for ever)
				const bool hashStep = step % ln.hashEvery == 0 && step <= ln.closed
					&& (ln.hashes.empty() || step >= ln.hashes.begin()->first);
				if (r.ok && hashed && hashStep) {
					p.hashes[step] = hash;
					if (p.hashes.size() > 4000)
						p.hashes.erase(p.hashes.begin());
					lockstepCompare((uint32_t)k, step);
				}
				// the turns it has (all before this step): the round trip since the last was sent
				if (const uint32_t received = r.u32(); r.ok && received > 0) {
					auto it = std::lower_bound(ln.sentAt.begin(), ln.sentAt.end(), std::make_pair(received - 1, 0u));
					if (it != ln.sentAt.end() && it->first == received - 1) {
						p.rtts.push_back(now - it->second);
						if (p.rtts.size() > 40)
							p.rtts.pop_front();
						p.rttMs = *std::min_element(p.rtts.begin(), p.rtts.end());
					}
				}
			}
		}
		// a guest that says nothing for 15 seconds is gone (the transport then reports it: removeClient).
		// (Before ENet's own timeout of 20 s (EnetTransport: enet_peer_timeout) drops it: at 20 s the
		// two raced, a frozen guest's link dropped as lost as often as let go as silent)
		if (p.begun && now - p.heardAt > (p.ready ? 15000u : 180000u) && !p.gone) {
			printf("LOCKSTEP host: guest %u says nothing for %d s: disconnected\n", p.id, p.ready ? 15 : 180);
			p.link->disconnect(false);
			p.heardAt = now;
		}
	}
	if (!ln.started) {
		// every guest of the start set up and on its screen ('R'), and the host's own screen loaded
		bool all = !localLoadPending;
		for (const LockNet::Peer& p : ln.peers)
			if (p.begun && !p.gone && !p.ready)
				all = false;
		if (all) {
			ln.started = true;
			printf("LOCKSTEP host: every guest is ready, the game goes\n");
		}
	}
}

void Server::lockstepGuestNetwork()
{
	LockNet& ln = *lockNet;
	if (!ln.hostLink)
		return;
	if (ln.readyHeld && !localLoadPending) {
		ln.readyHeld = false;
		printf("LOCKSTEP guest %u: its screen has loaded the game, ready\n", ln.me);
		ln.hostLink->send(NetPacket(Head(NETSRVMSG_LOCKSTEP, 'R') + simFingerprint()));
	}
	// with no turn to play (the host waits for another guest, or pauses) it says how far it is
	// every second anyway: the host lets a guest that says nothing for 15 s go
	if (ln.started && !ln.stopped && Ticks() - ln.reportedAt >= 1000) {
		std::string packet = Head(NETSRVMSG_LOCKSTEP, 'A');
		PutU32(packet, ln.step);
		PutU8(packet, 0);
		PutU32(packet, ln.step);
		PutU64(packet, 0);
		PutU32(packet, ln.received);
		ln.hostLink->send(NetPacket(packet));
		ln.reportedAt = Ticks();
	}
	for (int n = 0; n < 5000 && ln.hostLink->available(); n++) {
		const NetPacket packet = ln.hostLink->receive();
		// the host's state hash, through the spectator relay
		if (packet.data.size() >= 14 && (uint8_t)packet.data[0] == NETCLIMSG_RELAY && packet.data[1] == 'H' && ln.watch) {
			Reader r{ packet.data, 2 };
			const uint32_t step = r.u32();
			ln.hostHashes[step] = r.u64();
			while (ln.hostHashes.size() > 4000)
				ln.hostHashes.erase(ln.hostHashes.begin());
			lockstepCheckHostHash(step);
			continue;
		}
		// the host's signature of its hashes, through the spectator relay
		if (packet.data.size() >= 14 + Relay::SIGNATURE_BYTES && (uint8_t)packet.data[0] == NETCLIMSG_RELAY && packet.data[1] == 'S' && ln.watch) {
			LockNet::Signature s{ Relay::GetU32(packet.data, 2), Relay::GetU32(packet.data, 6), Relay::GetU32(packet.data, 10), packet.data.substr(14, Relay::SIGNATURE_BYTES) };
			if (!ln.hostKey.empty()) {
				ln.signatures.push_back(std::move(s));
				while (ln.signatures.size() > 200)
					ln.signatures.pop_front();
				lockstepCheckHostSignatures();
			}
			continue;
		}
		if (packet.data.size() < 2 || (uint8_t)packet.data[0] != NETCLIMSG_LOCKSTEP)
			continue;
		const char kind = packet.data[1];
		Reader r{ packet.data, 2 };
		if (kind == 'T' || kind == 'K') {
			while (r.ok && r.at < packet.data.size()) {
				uint32_t step;
				std::vector<LockNet::Msg> msgs;
				if (!ReadTurn(r, step, msgs))
					break;
				// (a step played already, or one no game reaches, as a relay anyone may run could
				// send: kept, it was never played nor let go, and one 2^31 steps on had this
				// computer catch up for ever)
				if (step < ln.step || step - ln.step >= MAX_TURNS_AHEAD)
					continue;
				std::vector<LockNet::Msg>& kept = ln.turns[step];
				ln.heldBytes -= std::min(ln.heldBytes, TurnHeldBytes(kept));
				const uint64_t bytes = TurnHeldBytes(msgs);
				if (ln.heldBytes + bytes > ln.maxHeldBytes) {
					ln.turns.erase(step);
					lockstepStop(ln.step, "the turns sent ahead are past " + std::to_string(ln.maxHeldBytes >> 20)
						+ " MB, more than a game holds (a relay or host not the game's)");
					break;
				}
				ln.heldBytes += bytes;
				ln.received = std::max(ln.received, step + 1);
				kept = std::move(msgs);
				if (kind == 'T')
					break;
			}
		}
		else if (kind == 'D') {
			const uint32_t step = r.u32();
			// (the host dropped this computer, out of sync or too slow, and plays on: lockstepDropOutOfSync)
			// (a changed host's short packet: substr past the end threw, ending the game)
			const std::string reason = HostLine(packet.data.size() > 6 ? packet.data.substr(6) : std::string(), 500);
			lockstepStop(step, reason, reason.find("join it again") != std::string::npos);
		}
		else if (kind == 'W')
			ln.waitingFromHost = HostLine(packet.data.substr(2), 1000);
		// a line for this computer's screen only, from the host (the spectators' chat, or that its
		// chat lines come too fast: Server::tellClient)
		else if (kind == 'X') {
			if (!ln.hostLines.take(Ticks())) {
				if (ln.hostLines.refused % 10000 == 1)
					printf("LOCKSTEP guest: the host's lines come too fast: %llu left out\n", (unsigned long long)ln.hostLines.refused);
				continue;
			}
			printf("LOCKSTEP guest: a chat line from the host to this screen%s\n", ln.localLink ? "" : " (no screen)");
			if (!ln.localLink)
				continue;
			NetPacketWriter chat(NETCLIMSG_TEST);
			chat.writeStringZ(HostLine(std::string(packet.data.c_str() + 2), 500));
			ln.localLink->send(chat);
		}
	}
}

void Server::lockstepCloseTurn()
{
	LockNet& ln = *lockNet;
	std::vector<LockNet::Msg> msgs;
	auto indexOf = [&ln](uint32_t peer) -> int {
		auto it = std::find(ln.projected.begin(), ln.projected.end(), peer);
		return it == ln.projected.end() ? -1 : (int)(it - ln.projected.begin());
	};
	for (const LockNet::Pending& e : ln.pending) {
		if (e.control == 'J') {
			ln.projected.push_back(e.peer);
			std::string d = "J";
			PutU32(d, e.peer);
			msgs.push_back({ 0xFF, d });
		}
		else if (e.control == 'L') {
			const int index = indexOf(e.peer);
			if (index <= 0)
				continue;
			ln.projected.erase(ln.projected.begin() + index);
			std::string d = "L";
			PutU8(d, (uint8_t)index);
			PutU8(d, e.takeOver ? 1 : 0);
			msgs.push_back({ 0xFF, d });
		}
		else if (e.control == 'N') {
			const int index = indexOf(e.peer);
			if (index >= 0)
				msgs.push_back({ 0xFF, "N" + std::string(1, (char)index) + e.data });
		}
		else {
			const int index = indexOf(e.peer);
			if (index >= 0 && index < 255)
				msgs.push_back({ (uint8_t)index, e.data });
		}
	}
	ln.pending.clear();
	const std::string body = TurnBody(ln.closed, msgs);
	ln.heldBytes += TurnHeldBytes(msgs);
	ln.turns[ln.closed] = std::move(msgs);
	ln.log.push_back(body);
	const std::string packet = Head(NETCLIMSG_LOCKSTEP, 'T') + body;
	for (LockNet::Peer& p : ln.peers)
		if (p.begun && !p.gone && p.link)
			p.link->send(NetPacket(packet));
	ln.sentAt.emplace_back(ln.closed, Ticks());
	while (ln.sentAt.size() > 1000)
		ln.sentAt.pop_front();
	ln.closed++;
}

uint32_t Server::lockstepLeadAllowed(const LockNet::Peer& p) const
{
	// a guest over the internet is behind by the round trip too (its turns on the way to it, its
	// word back): at most 5 s of it more (one that says nothing: no new round trips, the lead
	// as it was)
	const LockNet& ln = *lockNet;
	// nor does the spectator relay
	if (p.relay)
		return 1u << 30;
	// a spectator holds nobody back: it plays the turns as fast as it can when behind
	if (const int index = clientIndexOf(p.link); index >= 0 && (size_t)index < clientInfos.size() && clientInfos[index].spectator)
		return 1u << 30;
	const uint32_t stepMs = timeManager.stepMs ? timeManager.stepMs : 20;
	const float speed = timeManager.paused ? 1.0f : std::max(0.1f, timeManager.timeSpeed);
	const uint32_t net = (uint32_t)std::ceil(std::min(p.rttMs, 5000u) * speed / stepMs);
	return ln.maxLead + net;
}

void Server::lockstepPlayTurn()
{
	LockNet& ln = *lockNet;
	auto it = ln.turns.find(ln.step);
	if (it == ln.turns.end())
		return;
	// the host: a guest that joined the running game and has taken a place (or watches) gets its
	// start, here between two steps, as a save game is made
	if (ln.host)
		lockstepSendJoins();
	ln.heldBytes -= std::min(ln.heldBytes, TurnHeldBytes(it->second));
	const std::vector<LockNet::Msg> msgs = std::move(it->second);
	ln.turns.erase(it);
	for (const LockNet::Msg& m : msgs) {
		if (m.client != 0xFF) {
			if (m.client < clientLinks.size())
				applyClientMessage(m.client, m.data);
			continue;
		}
		// the clients that come and go, the same on every peer
		Reader r{ m.data, 1 };
		const char control = m.data.empty() ? 0 : m.data[0];
		if (control == 'J') {
			const uint32_t peer = r.u32();
			if (ln.host) {
				NetLink* link = nullptr;
				for (LockNet::Peer& p : ln.peers)
					if (p.id == peer && !p.gone)
						link = p.link;
				// (its lobby, its place, then its start: lockstepPlayTurn below)
				addClientNow(link ? link : ln.nullLink());
				// the spectator relay: no lobby, it watches at once
				for (const LockNet::Peer& p : ln.peers)
					if (p.id == peer && p.relay && !clientInfos.empty()) {
						clientInfos.back().spectator = true;
						clientInfos.back().awaitingState = false;
						clientInfos.back().name = "Spectator relay";
					}
			}
			else if (peer == ln.me) {
				// nothing of the game until it has caught up (then the whole state: lockstepTick)
				lockstepAddClient(ln.nullLink());
				ln.joined = true;
			}
			else
				lockstepAddClient(ln.nullLink());
			ln.applied.push_back(peer);
			printf("LOCKSTEP step %u: peer %u joins as client %zu\n", ln.step, peer, clientLinks.size() - 1);
		}
		else if (control == 'L') {
			const uint8_t index = r.u8();
			const bool takeOver = r.u8() != 0;
			if (index == 0 || index >= clientLinks.size())
				continue;
			if (!ln.host && index < ln.applied.size() && ln.applied[index] == ln.me) {
				lockstepStop(ln.step, "the host took this computer out of the game");
				continue;
			}
			printf("LOCKSTEP step %u: client %u leaves%s\n", ln.step, index, takeOver ? ", an AI General takes over" : "");
			clientLinks.erase(clientLinks.begin() + index);
			clientLeftGame(index, takeOver);
			if (index < ln.applied.size())
				ln.applied.erase(ln.applied.begin() + index);
		}
		else if (control == 'N') {
			const uint8_t index = r.u8();
			if (index < clientInfos.size() && m.data.size() >= 2)
				clientInfos[index].name = HostLine(m.data.substr(2), 100);
		}
	}
	freeDeletedObjects();
	if (ln.beforeStep)
		ln.beforeStep(ln.step);
	// the state's hash as the step starts (after its messages)
	const bool hashed = ln.step % ln.hashEvery == 0;
	uint64_t hash = 0;
	if (hashed) {
		// debugging: WKB_LS_DUMP_STEP=<step>: every peer's state at that step, to lsdump-<peer>-<step>.txt
		// in the user folder (0 the host); WKB_LS_DUMP_JOIN=<steps>: at each hashed step that long
		// after a snapshot join (the host's last sent, the guest's own)
		static const uint32_t dumpStep = getenv("WKB_LS_DUMP_STEP") ? (uint32_t)atoi(getenv("WKB_LS_DUMP_STEP")) : UINT32_MAX;
		static const uint32_t dumpJoin = getenv("WKB_LS_DUMP_JOIN") ? (uint32_t)atoi(getenv("WKB_LS_DUMP_JOIN")) : 0;
		if (ln.step == dumpStep || (dumpJoin && ln.snapshotAt != UINT32_MAX && ln.step >= ln.snapshotAt && ln.step <= ln.snapshotAt + dumpJoin))
			stateDumpTo = PathToUtf8(g_userPath / ("lsdump-" + std::to_string(ln.host ? 0u : ln.me) + "-" + std::to_string(ln.step) + ".txt"));
		hash = stateHash();
		stateDumpTo.clear();
		ln.hashes[ln.step] = hash;
		if (ln.hashes.size() > 4000)
			ln.hashes.erase(ln.hashes.begin());
		if (ln.host) {
			for (size_t k = 0; k < ln.peers.size(); k++)
				lockstepCompare((uint32_t)k, ln.step);
			// the spectator relay passes the host's hash on: its spectators check theirs
			std::string h = Head(NETCLIMSG_RELAY, 'H');
			PutU32(h, ln.step);
			PutU64(h, hash);
			for (const LockNet::Peer& p : ln.peers)
				if (p.relay && p.begun && !p.gone && p.link)
					p.link->send(NetPacket(h));
			relaySignHashes(ln.step);
		}
		else if (ln.watch) {
			lockstepCheckHostHash(ln.step);
			lockstepCheckHostSignatures();
		}
	}
	// the step, as tick() has it: paused, one without moving the clock; the time locked by the
	// scripts (LOCK_TIME), none
	const uint32_t stepMs = timeManager.stepMs ? timeManager.stepMs : 20;
	if (timeManager.paused) {
		// (a paused step goes as long as any: the pause's time, Server::pauseElapsed)
		pauseElapsed(stepMs);
		simulate();
	}
	else if (!timeManager.scriptLocks) {
		timeManager.previousTime = timeManager.currentTime;
		timeManager.psCurrentTime += stepMs;
		timeManager.currentTime = (float)timeManager.psCurrentTime / 1000.0f;
		timeManager.elapsedTime = timeManager.currentTime - timeManager.previousTime;
		simulate();
	}
	const uint32_t played = ln.step;
	ln.step++;
	// a guest: how far it is, and its hash
	if (!ln.host && ln.hostLink && (hashed || ln.step % 5 == 0)) {
		std::string packet = Head(NETSRVMSG_LOCKSTEP, 'A');
		PutU32(packet, ln.step);
		PutU8(packet, hashed ? 1 : 0);
		PutU32(packet, played);
		PutU64(packet, hash);
		PutU32(packet, ln.received);
		ln.hostLink->send(NetPacket(packet));
		ln.reportedAt = Ticks();
	}
}

void Server::lockstepTick()
{
	LockNet& ln = *lockNet;
	const uint32_t now = Ticks();
	const uint32_t elapsed = ln.lastTicks ? std::min(now - ln.lastTicks, 250u) : 0u;
	ln.lastTicks = now;
	if (ln.host) {
		relayHostTick();
		lockstepHostNetwork();
		lockstepWaitCheck(now);
		lockstepDropOutOfSync();
	}
	else
		lockstepGuestNetwork();
	if (ln.hostGone && !ln.stopped) {
		// the game as this computer has it (the same as the host's: a save plays on as saved):
		// any player can host it from the Multiplayer menu and the others join to play on
		// ("lockstepSaveOnHostLeft", on)
		// (this computer can't tell the host leaving from its own connection dropping: "Join again"
		// tries the host, a host still playing takes it back as one dropped)
		std::string reason = ln.watch ? "the spectator relay's connection was lost" : "the host left the game, or this computer lost its connection to it";
		// a game that is over (someone won, or every human's game is over): nothing to play on
		bool over = std::any_of(finishedPlayers.begin(), finishedPlayers.end(), [](const auto& f) { return f.second == 1; });
		if (!over) {
			bool humans = false, allFinished = true;
			for (size_t i = 0; i < clientPlayerObjects.size(); i++)
				if (const ServerGameObject* p = clientPlayerObjects[i].get()) {
					humans = true;
					allFinished &= finishedPlayers.count(p->id) > 0;
				}
			over = humans && allFinished;
		}
		if (over) {
			printf("LOCKSTEP guest %u: the game is over and the host left it\n", ln.me);
			lockstepStop(ln.step, "the game is over and the host left it");
			return;
		}
		if (!ln.host && !ln.watch && ln.started && ln.caughtUp && g_settings.value("lockstepSaveOnHostLeft", true)) {
			const std::time_t now = std::time(nullptr);
			char stamp[32] = "";
			if (const std::tm* t = std::localtime(&now))
				std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H-%M-%S", t);
			const std::string name = std::string("Host left ") + stamp;
			const std::filesystem::path dir = g_userPath / "saved" / "Save_Games";
			std::error_code ec;
			std::filesystem::create_directories(dir, ec);
			const std::string path = PathToUtf8(dir / PathFromUtf8(name + ".sav"));
			const bool saved = saveGame(path.c_str());
			printf("LOCKSTEP guest %u: the host left at step %u, the game %s %s\n", ln.me, ln.step, saved ? "saved to" : "could not be saved to", path.c_str());
			if (saved)
				reason += "; it is saved as \"" + name + "\": host it from the Multiplayer menu to play on";
			else
				reason += "; it could not be saved (is the disk full?)";
		}
		lockstepStop(ln.step, reason, !ln.host);
	}
	if (ln.stopped || !ln.started)
		return;
	const uint32_t stepMs = timeManager.stepMs ? timeManager.stepMs : 20;
	// a guest that has caught up: its pace by the turns it has in hand (LockNet::bufferTarget)
	float pace = 1.0f;
	const uint32_t buffered = ln.received > ln.step ? ln.received - ln.step : 0;
	if (!ln.host && ln.caughtUp && ln.realtime && ln.paceBuffer)
		pace = buffered < ln.bufferTarget ? 0.9f : buffered > ln.bufferTarget + 4 ? 1.1f : 1.0f;
	ln.budgetMs = std::min(ln.budgetMs + (uint32_t)std::lround(elapsed * pace * (timeManager.paused ? 1.0f : timeManager.timeSpeed)), 500u);
	if (ln.host) {
		while (!ln.stopped) {
			if (ln.realtime && ln.budgetMs < stepMs)
				break;
			// not more than maxLead steps ahead of the slowest guest
			bool behind = false;
			for (const LockNet::Peer& p : ln.peers)
				if (p.begun && p.ready && !p.gone && p.played + lockstepLeadAllowed(p) < ln.step)
					behind = true;
			if (behind)
				break;
			while (ln.closed <= ln.step + ln.delay)
				lockstepCloseTurn();
			lockstepPlayTurn();
			if (ln.realtime)
				ln.budgetMs -= stepMs;
			if (ln.step % 1500 == 0)
				printf("LOCKSTEP host at step %u: %llu guest hashes compared, all the same\n", ln.step, (unsigned long long)ln.hashesCompared);
			if (Ticks() - now > 50)
				break;
		}
		return;
	}
	// a guest: the turns as they come, at the game's pace; far behind (a late guest), as fast as it goes
	while (!ln.stopped && ln.turns.count(ln.step)) {
		// a late guest until it is there (else, at the game's pace as the host goes, it may never
		// close the last steps), and one far behind (more than a second past its buffer): flat out
		const bool catching = !ln.caughtUp || ln.received - ln.step > (ln.paceBuffer ? ln.bufferTarget + 50 : ln.delay * 3 + 10);
		if (!catching && ln.realtime && ln.budgetMs < stepMs)
			break;
		lockstepPlayTurn();
		ln.lastPlayedAt = Ticks();
		if (ln.budgetMs >= stepMs)
			ln.budgetMs -= stepMs;
		if (Ticks() - now > (catching ? 250u : 50u))
			break;
	}
	// out of turns while it should play: it keeps more in hand from now on; the time it waited
	// isn't made up in a burst (the steps go on evenly from here, a bit faster until it has its
	// buffer back). 10 s without: one fewer
	if (ln.caughtUp && ln.realtime && !ln.stopped) {
		ln.paceBuffer = g_settings.value("lockstepPaceBuffer", true);
		const bool starving = !ln.turns.count(ln.step) && ln.budgetMs >= stepMs * 2;
		if (starving && !ln.starved) {
			ln.starvations++;
			if (ln.paceBuffer)
				ln.bufferTarget = std::min(ln.bufferTarget + 2, 25u);
			ln.bufferChangedAt = now;
		}
		ln.starved = starving;
		if (starving && ln.paceBuffer)
			ln.budgetMs = std::min(ln.budgetMs, stepMs * 2);
		else if (now - ln.bufferChangedAt > 10000 && ln.bufferTarget > 2) {
			ln.bufferTarget--;
			ln.bufferChangedAt = now;
		}
	}
	// what it waits for: the host's word (another guest), else the host itself, after 1.5 s of no turn
	{
		std::string text = ln.waitingFromHost;
		if (text.empty() && ln.caughtUp && ln.lastPlayedAt && !ln.turns.count(ln.step) && now - ln.lastPlayedAt >= 1500) {
			char line[64];
			snprintf(line, sizeof(line), "Waiting for the host... %u s", (now - ln.lastPlayedAt) / 1000);
			text = line;
		}
		lockstepSetWaiting(text);
	}
	// a late guest there: its client gets the whole game, the host counts it in
	if (!ln.caughtUp && ln.joined && ln.received - ln.step <= ln.delay * 2 + 5) {
		ln.caughtUp = true;
		auto at = std::find(ln.applied.begin(), ln.applied.end(), ln.me);
		if (at != ln.applied.end() && (size_t)(at - ln.applied.begin()) < clientLinks.size()) {
			const size_t index = at - ln.applied.begin();
			if (ln.watch && index < clientInfos.size())
				clientInfos[index].spectator = true;
			clientLinks[index] = ln.localLink;
			sendStateTo(ln.localLink);
			if (ServerGameObject* player = index < clientPlayerObjects.size() ? clientPlayerObjects[index].get() : nullptr) {
				NetPacketWriter control{ NETCLIMSG_CONTROL_PLAYER };
				control.writeUint32(player->id);
				ln.localLink->send(control);
				NetPacketWriter cam{ NETCLIMSG_SNAP_CAMERA_POSITION };
				cam.writeVector3(player->playerStartCameraPosition);
				cam.writeVector3(player->playerStartCameraOrientation);
				ln.localLink->send(cam);
			}
			// a spectator: watching, from the host's player's start (as Server::makeSpectator)
			else if (index < clientInfos.size() && clientInfos[index].spectator) {
				NetPacketWriter watch(NETCLIMSG_SPECTATOR);
				watch.writeUint8(1);
				ln.localLink->send(watch);
				if (ServerGameObject* host = clientPlayerObjects.empty() ? nullptr : clientPlayerObjects[0].get()) {
					NetPacketWriter cam{ NETCLIMSG_SNAP_CAMERA_POSITION };
					cam.writeVector3(host->playerStartCameraPosition);
					cam.writeVector3(host->playerStartCameraOrientation);
					ln.localLink->send(cam);
				}
			}
		}
		if (ln.hostLink)
			ln.hostLink->send(NetPacket(Head(NETSRVMSG_LOCKSTEP, 'R') + simFingerprint()));
		printf("LOCKSTEP guest %u: caught up at step %u\n", ln.me, ln.step);
	}
}
