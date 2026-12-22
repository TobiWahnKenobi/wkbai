// wkbai - the spectator relay, the host's side (docs/engine/spectator-relay.md, relay/RelayProtocol.h)
// Licensed under the GNU General Public License 3
//
// In spectatorMode 1 the host of a lockstep game connects out to the relay (wkconfig.json
// "spectatorRelay", "host[:port]"; "spectatorRelayKey" its key) once the game starts, and
// registers it. To the lockstep game the relay is then one more peer (LockNet::Peer::relay): it
// joins as a spectator in a turn, gets the start or a snapshot and every turn as a late guest
// does, but all of it only once it is spectatorDelay seconds old: RelayHost::Link holds each
// packet that long. So the relay never has the game live. Nothing from it goes into a turn, the
// game never waits for it, and its hashes are never compared: a relay that lies or stalls
// changes nothing for the players.
//
// The host also signs its state's hashes (RELAY 'S', every Relay::SIGN_EVERY hashed steps) with a
// key it makes for the game (Ed25519). The start the relay gets names the public key ("hostKey");
// its fingerprint goes to spectators outside the relay (the listing, the places screen, the
// host's chat), so a spectator can tell the host's game from one the relay made up.

#ifndef NOMINMAX
#define NOMINMAX // (enet.h brings windows.h)
#endif
#include "server.h"
#include "settings.h"
#include "network.h"
#include "netenetlink.h"
#include "NetMaps.h"
#include "matchmaking/EnetTransport.h"
#include "RelayProtocol.h"
#include "file.h"
#include <enet/enet.h>
#include <nlohmann/json.hpp>
#include <SDL3/SDL_timer.h>
#include <atomic>
#include <deque>
#include <filesystem>
#include <thread>

const char* MatchmakingGameVersion(); // matchmaking/Matchmaking.cpp

namespace {
uint32_t Ticks() { return (uint32_t)SDL_GetTicks(); }

// the host's logic mods, as a guest is sent them (Server::sendModsTo), numbered as the relay
// keeps them
nlohmann::json RelayModList()
{
	nlohmann::json list = nlohmann::json::array();
	int index = 0;
	for (const ModInfo& m : GetMods())
		if (m.enabled && m.logicFiles > 0)
			list.push_back({ { "index", index++ }, { "name", m.name }, { "logic", m.logicHash } });
	return { { "customOrder", IsCustomModLoadOrder() }, { "list", list } };
}

// their files, at once ('f'), then 'z'
void SendRelayMods(NetLink* to)
{
	uint32_t index = 0;
	size_t files = 0, bytes = 0;
	for (const ModInfo& m : GetMods()) {
		if (!m.enabled || m.logicFiles == 0)
			continue;
		for (const auto& [path, time] : ModLogicFileList(m.id)) {
			std::string data;
			if (!LoadModFile(m.id, path, data))
				continue;
			std::string f = Relay::Head(NETSRVMSG_RELAY, 'f');
			Relay::PutU32(f, index);
			Relay::PutU64(f, time);
			f += path;
			f.push_back('\0');
			f += data;
			to->send(NetPacket(f));
			files++;
			bytes += data.size();
		}
		index++;
	}
	to->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'z')));
	printf("RELAY host: the host's %u logic mods on the relay (%zu files, %zu kB)\n", index, files, bytes / 1024);
}

// sends each packet at once, in front of a kind (the relay's 'e' and 'm')
struct WrapLink : NetLink {
	NetLink* to;
	char kind;
	WrapLink(NetLink* to, char kind) : to(to), kind(kind) {}
	bool available() override { return false; }
	NetPacket receive() override { return NetPacket(std::string()); }
	void send(const NetPacket& p) override { to->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, kind) + p.data)); }
};
}

struct RelayHost {
	Server& server;
	std::string address, key, bind, wantedGame;
	uint32_t delayMs = 0;
	std::string salt, verifier;
	// the game's own key, its hashes signed with (made in relayHostStart)
	std::string publicKey, secretKey;
	std::unique_ptr<EnetGuestConnection> connection;
	// the relay's name looked up, on a thread of its own: a name server that doesn't answer takes
	// seconds, and the game (every player's) stood still that long, every 10 s
	struct Lookup {
		std::atomic<bool> done{ false };
		std::string found; // "a.b.c.d:port", "" none (read once done)
	};
	std::shared_ptr<Lookup> lookup;
	// connections left: the relay is told, and has 1 s to confirm, while the game goes on
	struct Leaving {
		std::unique_ptr<EnetGuestConnection> connection;
		uint32_t since;
	};
	std::vector<Leaving> leaving;
	enum State { RH_CONNECTING, RH_OPENED, RH_CHALLENGED, RH_REGISTERED, RH_REFUSED } state = RH_CONNECTING;
	uint32_t retryAt = 0, connectingSince = 0;
	// the game's id on the relay (asked for again when the connection comes back)
	std::string gameId;
	// test runs: "lobbyTest": { "dropRelayFile": path } the connection drops (no word to the
	// relay) when that file appears
	std::string dropFile;
	uint32_t dropCheckAt = 0;
	// the lockstep game's link to the relay: everything sent is held delayMs, then goes out
	struct Link : NetLink {
		std::deque<std::pair<uint32_t, std::string>> held;
		std::deque<NetPacket> inbound;
		bool dropAsked = false;
		// (its connection lost: what the game still sends it goes nowhere, not held for the rest
		// of the game)
		bool gone = false;
		bool available() override { return !inbound.empty(); }
		NetPacket receive() override { NetPacket p = std::move(inbound.front()); inbound.pop_front(); return p; }
		void send(const NetPacket& p) override
		{
			if (!gone)
				held.emplace_back(Ticks(), p.data);
		}
		void disconnect(bool) override { dropAsked = true; }
	};
	std::unique_ptr<Link> link;
	std::vector<std::unique_ptr<Link>> oldLinks; // (of connections lost: the game may still name them)
	uint32_t peerId = 0;
	NetMaps::Sender mapSender;
	bool wantSnapshot = false;
	uint32_t spectatorsSaid = 0;
	uint32_t spectatorsLogged = 0, spectatorsLoggedAt = 0;
	uint32_t lastSnapshotAt = 0;
	bool snapshotsImpossible = false;
	// the listing the relay has (RELAY 'i' when it changed, at most every 5 s)
	std::string sentListing;
	uint32_t listingAt = 0;

	explicit RelayHost(Server& server) : server(server) {}

	// (screen: on the host's screen too, in its chat; the same line not twice in a row: a relay that
	// stays away failed every 10 s, a line of the chat each time for the rest of the game)
	std::string screenSaid;
	void status(const std::string& text, bool screen = false)
	{
		printf("RELAY host: %s\n", text.c_str());
		server.setRelayInfo([&](Server::RelayInfo& i) { i.status = text; });
		if (screen && text != screenSaid) {
			screenSaid = text;
			server.tellClient(0, "Spectators: " + text);
		}
	}

	void connect()
	{
		lookup = std::make_shared<Lookup>();
		std::thread([l = lookup, a = address]() {
			uint32_t ip = 0;
			uint16_t port = 0;
			if (EnetRaw::resolve(a, Relay::DEFAULT_PORT, ip, port))
				l->found = EnetRaw::addressText(ip, port);
			l->done = true;
		}).detach();
		state = RH_CONNECTING;
		connectingSince = Ticks();
		status("connecting to the spectator relay " + address);
	}

	static bool peerGone(EnetGuestConnection& c)
	{
		const NetEnetLink* l = (const NetEnetLink*)c.link();
		return !l || !c.host() || l->peer->state == ENET_PEER_STATE_DISCONNECTED;
	}

	// leaves the connection without waiting for the relay's word (EnetGuestConnection::close waits
	// up to 1 s: a relay that refuses and falls silent stopped the players' game that long)
	void leave()
	{
		if (connection && !peerGone(*connection)) {
			connection->link()->disconnect(false);
			enet_host_flush(connection->host());
			leaving.push_back({ std::move(connection), Ticks() });
		}
		connection.reset();
	}

	void leavingTick()
	{
		for (size_t i = 0; i < leaving.size();) {
			EnetGuestConnection& c = *leaving[i].connection;
			const bool told = c.poll() == GuestConnection::DISCONNECTED;
			while (c.link()->available())
				c.link()->receive();
			if (told || peerGone(c) || Ticks() - leaving[i].since >= 1000)
				leaving.erase(leaving.begin() + i);
			else
				i++;
		}
	}

	// the connection gone (or never made): the relay's peer leaves the game, again in 10 s (or
	// retryMs: as long as a relay that refused the game for now said)
	void lost(const std::string& why, uint32_t retryMs = 10000)
	{
		if (link) {
			if (server.lockNet)
				server.removeClient(link.get());
			link->gone = true;
			link->held.clear();
			link->inbound.clear();
			oldLinks.push_back(std::move(link));
		}
		leave();
		lookup.reset();
		mapSender = NetMaps::Sender();
		spectatorsSaid = 0;
		if (state == RH_REFUSED)
			return;
		state = RH_CONNECTING;
		retryAt = Ticks() + retryMs;
		server.setRelayInfo([](Server::RelayInfo& i) { i.registered = false; i.spectators = 0; });
		status(why + "; trying again in " + std::to_string(retryMs / 1000) + " s", true);
	}

	void registered(const std::string& game)
	{
		state = RH_REGISTERED;
		gameId = game;
		spectatorsSaid = 0;
		server.setRelayInfo([&](Server::RelayInfo& i) { i.game = game; i.registered = true; i.spectators = 0; });
		status("the game is on the spectator relay " + address + " as \"" + game + "\" (" + std::to_string(delayMs / 1000) + " s late): watch it as "
			+ address + "/" + game + "/" + Relay::HostKeyFingerprint(publicKey), true);
		NetLink* raw = connection->link();
		if (server.modPolicy == Server::MODS_SEND)
			SendRelayMods(raw);
		// what every spectator gets first: the AI General files, the map's offer and parts (at once:
		// they are no part of the game's time)
		WrapLink extras(raw, 'e');
		if (server.relayPreamble)
			server.relayPreamble(&extras);
		if (!server.mapOfferGamePath.empty() && !server.mapOfferHash.empty()) {
			if (!server.mapOfferPackage) {
				auto package = std::make_shared<NetMaps::Package>();
				if (NetMaps::Read(server.mapOfferGamePath, *package) && package->hash == server.mapOfferHash)
					server.mapOfferPackage = package;
			}
			if (server.mapOfferPackage) {
				extras.send(NetPacket(NetMaps::OfferPacket(server.mapOfferGamePath, server.mapOfferTitle, server.mapOfferHash, server.mapOfferBytes)));
				mapSender = NetMaps::Sender();
				mapSender.package = server.mapOfferPackage;
			}
		}
		// the relay joins the game in a turn, as a spectator (lockstepPlayTurn's 'J')
		Server::LockNet& ln = *server.lockNet;
		link = std::make_unique<Link>();
		Server::LockNet::Peer p;
		p.link = link.get();
		p.id = ln.nextPeerId++;
		p.heardAt = Ticks();
		p.ready = true;
		p.relay = true;
		ln.peers.push_back(p);
		ln.pending.push_back({ p.id, 'J', std::string() });
		peerId = p.id;
		lastSnapshotAt = 0;
		wantSnapshot = false;
	}

	void tick()
	{
		const uint32_t now = Ticks();
		leavingTick();
		if (state == RH_REFUSED)
			return;
		if (lookup) {
			if (!lookup->done) {
				if (now - connectingSince > 20000)
					lost("the spectator relay's address " + address + " can't be looked up");
				return;
			}
			const std::string found = std::move(lookup->found);
			lookup.reset();
			if (found.empty()) {
				lost("the spectator relay's address " + address + " isn't found");
				return;
			}
			connection = std::make_unique<EnetGuestConnection>(std::vector<std::string>{ found }, bind);
		}
		if (!connection) {
			if ((int32_t)(now - retryAt) >= 0)
				connect();
			return;
		}
		for (GuestConnection::Event e; connection && (e = connection->poll()) != GuestConnection::NONE;) {
			if (e == GuestConnection::CONNECTED) {
				connection->link()->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'o') + Relay::PROTOCOL));
				state = RH_OPENED;
			}
			else {
				lost(state == RH_REGISTERED ? "lost the spectator relay" : "the spectator relay " + address + " doesn't answer");
				return;
			}
		}
		if (state != RH_REGISTERED && now - connectingSince > 20000) {
			lost("the spectator relay " + address + " didn't take the game");
			return;
		}
		if (link && link->dropAsked) {
			lost("the spectator relay said nothing for too long");
			return;
		}
		if (!dropFile.empty() && state == RH_REGISTERED && now - dropCheckAt >= 500) {
			dropCheckAt = now;
			std::error_code ec;
			if (std::filesystem::remove(PathFromUtf8(dropFile), ec)) {
				printf("Lobby test: the host's relay connection drops\n");
				if (ENetHost* h = connection->host())
					for (size_t i = 0; i < h->peerCount; i++)
						if (h->peers[i].state != ENET_PEER_STATE_DISCONNECTED)
							enet_peer_reset(&h->peers[i]);
				lost("lost the spectator relay");
				return;
			}
		}
		NetLink* raw = connection->link();
		if (!raw)
			return;
		while (raw->available()) {
			NetPacket packet = raw->receive();
			const std::string& d = packet.data;
			if (d.size() >= 2 && (uint8_t)d[0] == NETCLIMSG_RELAY) {
				const char kind = d[1];
				if (kind == 'c' && state == RH_OPENED && d.size() >= 2 + Relay::NONCE_BYTES) {
					nlohmann::json j;
					j["net"] = MatchmakingGameVersion();
					// (again: the id it had, its key, its signature of this connection's nonce)
					const std::string id = gameId.empty() ? wantedGame : gameId;
					j["game"] = id;
					j["hostKey"] = Relay::Hex(publicKey);
					if (!id.empty())
						j["hostAgain"] = Relay::Hex(Relay::HostSign(secretKey, Relay::HostAgainMessage(d.substr(2, Relay::NONCE_BYTES), id)));
					sentListing = server.relayInfoListing();
					listingAt = Ticks();
					j["listing"] = nlohmann::json::parse(sentListing, nullptr, false);
					if (!j["listing"].is_object())
						j["listing"] = nlohmann::json::object();
					j["salt"] = Relay::Hex(salt);
					j["verifier"] = Relay::Hex(verifier);
					j["maxSpectators"] = std::clamp(server.maxSpectators, 0, (int)Server::MAX_RELAY_SPECTATORS);
					j["delay"] = delayMs / 1000;
					// the host sends its logic mods (modPolicy 1): its spectators get them too
					if (server.modPolicy == Server::MODS_SEND)
						j["mods"] = RelayModList();
					raw->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'g') + Relay::KeyProof(key, d.substr(2, Relay::NONCE_BYTES)) + j.dump()));
					state = RH_CHALLENGED;
				}
				else if (kind == 'w' && state == RH_CHALLENGED) {
					const nlohmann::json w = nlohmann::json::parse(d.substr(2), nullptr, false);
					const nlohmann::json* game = w.is_object() && w.contains("game") ? &w["game"] : nullptr;
					const std::string id = game && game->is_string() ? game->get<std::string>() : std::string();
					// (an id the relay makes or takes is one: else it isn't the relay it says)
					if (!Relay::ValidGameId(id)) {
						leave();
						state = RH_REFUSED;
						lost("the spectator relay " + address + " named the game with no game id");
						server.setRelayInfo([](Server::RelayInfo& i) { i.registered = false; i.spectators = 0; });
						status("the spectator relay " + address + " named the game with no game id: not a wkbai relay?", true);
						return;
					}
					registered(id);
				}
				else if (kind == 'r') {
					uint32_t retry = 0;
					const std::string reason = Server::relayRefusalReason(d, retry);
					leave();
					if (retry) {
						lost("the spectator relay " + address + " refused the game for now: " + reason, retry * 1000);
						return;
					}
					// (also a game the relay took and then let go, as one grown past its maxGameMB: the
					// relay's peer leaves the game, and the listing no longer sends spectators there)
					state = RH_REFUSED;
					lost(reason);
					server.setRelayInfo([](Server::RelayInfo& i) { i.registered = false; i.spectators = 0; });
					status("the spectator relay " + address + " refused the game: " + reason, true);
					return;
				}
				else if (kind == 'n' && d.size() >= 6) {
					// (the listing's count: no more than a relay takes; logged below)
					const uint32_t n = std::min<uint32_t>(Relay::GetU32(d, 2), Server::MAX_RELAY_SPECTATORS);
					if (n != spectatorsSaid) {
						spectatorsSaid = n;
						server.setRelayInfo([n](Server::RelayInfo& i) { i.spectators = n; });
					}
				}
				else if (kind == 'q') {
					// (logged when it is a new wish: the relay asks once a minute at most, one that
					// asked with every packet filled the host's log)
					if (!wantSnapshot && !snapshotsImpossible)
						printf("RELAY host: the relay asks for a fresh snapshot\n");
					wantSnapshot = !snapshotsImpossible;
				}
				continue;
			}
			// (the game reads only its keep-alive, the turns it has: the last one says it. All kept,
			// a relay sending faster than the game reads filled the host's memory)
			if (link && d.size() >= 2 && (uint8_t)d[0] == NETSRVMSG_LOCKSTEP && d[1] == 'A') {
				link->inbound.clear();
				link->inbound.push_back(std::move(packet));
			}
		}
		// (once a second at most: a relay whose count changed with every packet filled the log)
		if (spectatorsSaid != spectatorsLogged && now - spectatorsLoggedAt >= 1000) {
			spectatorsLogged = spectatorsSaid;
			spectatorsLoggedAt = now;
			printf("RELAY host: %u spectators on the relay\n", spectatorsSaid);
		}
		if (state != RH_REGISTERED || !link)
			return;
		// the listing, when it changed (the players, the places, ...): at once (nothing of the
		// game's state is in it)
		if (now - listingAt >= 5000) {
			listingAt = now;
			if (std::string listing = server.relayInfoListing(); listing != sentListing && nlohmann::json::accept(listing)) {
				sentListing = listing;
				raw->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'i') + listing));
			}
		}
		// what has waited spectatorDelay goes out
		while (!link->held.empty() && now - link->held.front().first >= delayMs) {
			raw->send(NetPacket(std::move(link->held.front().second)));
			link->held.pop_front();
		}
		if (mapSender.package && !mapSender.done()) {
			WrapLink parts(raw, 'm');
			mapSender.pump(&parts, 96 * 1024);
			if (mapSender.done())
				printf("RELAY host: the map is on the relay\n");
		}
	}

	// the end of the game (the host leaves): what is held goes out at once, each packet marked with
	// the time the relay holds it ('Q'), so that the spectators see the end too
	~RelayHost()
	{
		std::fill(secretKey.begin(), secretKey.end(), '\0');
		if (!connection || state != RH_REGISTERED || !connection->link())
			return;
		NetLink* raw = connection->link();
		const uint32_t now = Ticks();
		size_t sent = 0;
		if (link)
			for (auto& [at, data] : link->held) {
				const uint32_t waited = now - at;
				if (waited < delayMs) {
					std::string q = Relay::Head(NETSRVMSG_RELAY, 'Q');
					Relay::PutU32(q, delayMs - waited);
					raw->send(NetPacket(q));
				}
				raw->send(NetPacket(std::move(data)));
				sent++;
			}
		// (the game ended: the relay doesn't wait for this host to come back)
		raw->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'x')));
		raw->disconnect(true);
		ENetEvent event;
		const uint32_t until = Ticks() + 10000;
		bool gone = false;
		// (10 s for a relay that takes it slowly; one that confirms nothing for 4 s is gone: the
		// host's leaving waited all 10 for it)
		const ENetPeer* peer = ((const NetEnetLink*)raw)->peer;
		uint32_t heard = peer->lastReceiveTime, heardAt = Ticks();
		while (!gone && Ticks() < until && Ticks() - heardAt < 4000 && enet_host_service(connection->host(), &event, 50) >= 0) {
			if (peer->lastReceiveTime != heard) {
				heard = peer->lastReceiveTime;
				heardAt = Ticks();
			}
			if (event.type == ENET_EVENT_TYPE_DISCONNECT)
				gone = true;
			else if (event.type == ENET_EVENT_TYPE_RECEIVE)
				enet_packet_destroy(event.packet);
		}
		printf("RELAY host: the game's last %zu packets sent to the relay%s\n", sent, gone ? "" : " (the relay did not confirm)");
	}
};

std::string Server::relayInfoListing() const
{
	std::lock_guard<std::mutex> lock(relayInfoMutex);
	return relayListingJson;
}

bool Server::directSpectatorPlace() const
{
	return allowSpectators && spectatorMode == 0 && spectatorCount() < std::min(maxSpectators, (int)MAX_DIRECT_SPECTATORS);
}

std::string Server::relayRefusalReason(const std::string& packet, uint32_t& retrySeconds)
{
	// (after the reason, the seconds until the relay may take it, as when it is full: then again
	// that much later; none, as a wrong key: never. 5 s at least: a relay saying 1 s again and
	// again had the host connect, and tell its chat, each second)
	const std::string sent = packet.size() > 2 ? std::string(packet.c_str() + 2) : std::string();
	const size_t at = 2 + sent.size() + 1;
	retrySeconds = packet.size() >= at + 4 && Relay::GetU32(packet, at) ? std::clamp<uint32_t>(Relay::GetU32(packet, at), 5, 3600) : 0;
	// (cut again once repaired: a bad byte is 3 as U+FFFD)
	std::string reason = NetPacketWriter::cutUtf8(Utf8Repaired(NetPacketWriter::cutUtf8(sent, 200)), 200);
	for (char& ch : reason)
		if ((unsigned char)ch < 0x20 || ch == 0x7f)
			ch = ' ';
	return reason.empty() ? std::string("(no reason given)") : reason;
}

void Server::relayHostStart()
{
	if (!lockNet || !lockNet->host || !allowSpectators || spectatorMode != 1 || lockNet->relay)
		return;
	std::string address = g_settings.value("spectatorRelay", std::string());
	if (address.empty()) {
		setRelayInfo([](RelayInfo& i) { i.status = "no spectator relay set (Options > Online)"; });
		printf("RELAY host: spectators through a relay, but no relay is set (wkconfig.json spectatorRelay)\n");
		return;
	}
	if (!Relay::CryptoInit()) {
		setRelayInfo([](RelayInfo& i) { i.status = "libsodium can't start: no spectator relay"; });
		printf("RELAY host: libsodium can't start\n");
		return;
	}
	// (a port of its own, the game's port + 1, unless the address has one)
	if (address.find(':') == std::string::npos || (address.front() == '[' && address.find("]:") == std::string::npos))
		address += ":" + std::to_string(Relay::DEFAULT_PORT);
	auto r = std::make_shared<RelayHost>(*this);
	r->address = address;
	r->key = g_settings.value("spectatorRelayKey", std::string());
	r->bind = g_settings.value("hostBind", std::string());
	r->wantedGame = g_settings.value("spectatorRelayGame", std::string());
	r->dropFile = g_settings.value("lobbyTest", nlohmann::json::object()).value("dropRelayFile", std::string());
	r->delayMs = (uint32_t)std::clamp(spectatorDelay, 0, (int)MAX_SPECTATOR_DELAY) * 1000u;
	// the spectators' password: the relay gets its verifier only (Argon2id, slow on purpose: once)
	if (const std::string& pw = spectatorsPassword(); !pw.empty()) {
		r->salt = Relay::RandomBytes(Relay::SALT_BYTES);
		r->verifier = Relay::PasswordVerifier(pw, r->salt);
		if (r->verifier.empty()) {
			setRelayInfo([](RelayInfo& i) { i.status = "the spectators' password can't be prepared: no spectator relay"; });
			return;
		}
	}
	// the game's own key: its hashes signed, its fingerprint shown outside the relay
	if (!Relay::HostKeyPair(r->publicKey, r->secretKey)) {
		setRelayInfo([](RelayInfo& i) { i.status = "the game's key can't be made: no spectator relay"; });
		return;
	}
	const std::string fingerprint = Relay::HostKeyFingerprint(r->publicKey);
	setRelayInfo([&](RelayInfo& i) { i = RelayInfo(); i.address = address; i.fingerprint = fingerprint; });
	printf("RELAY host: the game's key %s\n", fingerprint.c_str());
	lockNet->relay = r;
	r->connect();
}

void Server::relayHostEnd()
{
	if (!lockNet || !lockNet->relay)
		return;
	// (the relay's peer: gone with its link)
	for (LockNet::Peer& p : lockNet->peers)
		if (p.relay) {
			p.gone = true;
			p.link = nullptr;
		}
	lockNet->relay.reset();
}

void Server::relayHostTick()
{
	if (lockNet && lockNet->relay)
		lockNet->relay->tick();
}

void Server::relaySendJoins()
{
	LockNet& ln = *lockNet;
	RelayHost* r = ln.relay.get();
	if (!r || !r->wantSnapshot)
		return;
	const uint32_t every = (uint32_t)std::max(1, relaySnapshotEvery) * 60000u;
	if (r->lastSnapshotAt && Ticks() - r->lastSnapshotAt < every)
		return;
	for (LockNet::Peer& p : ln.peers) {
		if (!p.relay || !p.begun || p.gone || !p.link)
			continue;
		nlohmann::json mine = nlohmann::json::parse(ln.beginJson);
		mine["you"] = p.id;
		mine["catchUp"] = true;
		mine["watch"] = true;
		mine["hostKey"] = Relay::Hex(r->publicKey);
		std::string snapshot;
		const uint32_t from = Ticks();
		const int made = lockstepSnapshot(p.id, mine, snapshot);
		if (made < 0)
			return;
		ln.snapshotWait[p.id] = 0;
		r->wantSnapshot = false;
		if (made == 0) {
			// (a Lua AI's state can't be saved: the relay keeps every turn from the start)
			r->snapshotsImpossible = true;
			std::string s = Relay::Head(NETCLIMSG_RELAY, 's');
			s.push_back(0);
			p.link->send(NetPacket(s));
			printf("RELAY host: no snapshot possible for the relay (a Lua AI's state, or snapshots off)\n");
			return;
		}
		r->lastSnapshotAt = Ticks();
		p.link->send(NetPacket(Relay::Head(NETCLIMSG_LOCKSTEP, 'F') + snapshot));
		p.link->send(NetPacket(Relay::Head(NETCLIMSG_LOCKSTEP, 'B') + mine.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace)));
		printf("RELAY host: a fresh snapshot for the relay at step %u (%zu kB, saved in %u ms)\n", ln.step, snapshot.size() / 1024, Ticks() - from);
		return;
	}
}

std::string Server::relayHostKey() const
{
	return lockNet && lockNet->relay ? Relay::Hex(lockNet->relay->publicKey) : std::string();
}

void Server::relaySignHashes(uint32_t step)
{
	LockNet& ln = *lockNet;
	RelayHost* r = ln.relay.get();
	const uint32_t span = (Relay::SIGN_EVERY - 1) * ln.hashEvery;
	if (!r || step % ln.hashEvery || (step / ln.hashEvery) % Relay::SIGN_EVERY || step < span)
		return;
	bool any = false;
	for (const LockNet::Peer& p : ln.peers)
		any = any || (p.relay && p.begun && !p.gone && p.link);
	if (!any)
		return;
	const uint32_t from = step - span;
	auto hashOf = [](void* context, uint32_t s, uint64_t& hash) {
		const auto& hashes = *(const std::map<uint32_t, uint64_t>*)context;
		const auto it = hashes.find(s);
		if (it == hashes.end())
			return false;
		hash = it->second;
		return true;
	};
	const std::string message = Relay::HashesMessage(from, step, ln.hashEvery, hashOf, &ln.hashes);
	if (message.empty())
		return;
	std::string s = Relay::Head(NETCLIMSG_RELAY, 'S');
	Relay::PutU32(s, from);
	Relay::PutU32(s, step);
	Relay::PutU32(s, ln.hashEvery);
	s += Relay::HostSign(r->secretKey, message);
	for (const LockNet::Peer& p : ln.peers)
		if (p.relay && p.begun && !p.gone && p.link)
			p.link->send(NetPacket(s));
}
