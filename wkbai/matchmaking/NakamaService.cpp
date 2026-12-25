// wkbai - matchmaking: games on a Nakama server (Heroic Labs, Apache-2.0, self-hosted)
// Licensed under the GNU General Public License 3
//
// wkconfig.json "matchmaking": { "nakama": {
//     "server": "http://127.0.0.1:7350"   the server's API (https:// with TLS); none: off
//     "serverKey": "defaultkey"           the server's socket.server_key
//     "relay": "auto"                     "auto": through Nakama when ENet can't connect directly,
//                                         "always", "never"
//     "title": "Nakama"                   the name the game list shows
// } }, and "matchmaking": { "stun": "host:port" } for this side's public address (absent: a public
// one, MatchmakingStunServer; "" or "none": none).
//
// Only Nakama's own API is used, no server module:
//  - sign-in: a device id (made once, kept in the user folder's matchmaking.json), an account
//    created for it the first time (POST /v2/account/authenticate/device);
//  - a hosted game: a publicly readable storage object (collection "wkbai_games", key "game")
//    holding the listing, written again every 20 s (a listing not written for 60 s is left out:
//    its host is gone without withdrawing it); the newest first;
//  - a relayed match (the realtime socket) per hosted game, through which guests reach the host:
//      op 3 a guest's addresses: the host punches its NAT towards them, then the guest connects
//           with ENet to the host's addresses
//      op 4 the guest asks for the relay (or the host says it is there): the game's packets go
//           through Nakama, op 1 (each packet: its 16-bit length, then the packet)
//      op 5 gone
//      op 6 of the packets' messages (op 1), RELAY_ACK_EVERY more came: at most RELAY_WINDOW are on
//           their way to one player. Nakama ends the connection of who has more than 64 waiting
//           (socket.outgoing_queue_size), and a map or a snapshot is thousands: a guest on a slow
//           line was thrown out. (Both sides say in op 4 that they do this: "acks")

#include "Services.h"
#include "EnetTransport.h"
#include "HttpClient.h"
#include "../network.h"
#include "../settings.h"
#include "../util/NetJson.h"
#include "../file.h"
#include "../platform.h"
#include <enet/enet.h>
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <ctime>
#include <deque>
#include <fstream>
#include <functional>
#include <map>
#include <mutex>
#include <queue>
#include <random>
#include <thread>

namespace {

using json = nlohmann::json;

enum { OP_DATA = 1, OP_HELLO = 3, OP_RELAY = 4, OP_BYE = 5, OP_ACK = 6 };
const size_t RELAY_CHUNK = 2400; // raw bytes a message (Nakama takes 4096 bytes a message by default)
const uint32_t RELAY_WINDOW = 32, RELAY_ACK_EVERY = 8;
const char* const RELAY_ACKS = "acks";
const char* COLLECTION = "wkbai_games";

struct NakamaService;

int64_t OpCode(const json& j)
{
	if (j.is_number()) return j.get<int64_t>();
	if (j.is_string()) return atoll(j.get<std::string>().c_str());
	return 0;
}

std::string UrlEncode(const std::string& s)
{
	std::string out;
	char hex[4];
	for (const unsigned char c : s)
		if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '-' || c == '_' || c == '.' || c == '~')
			out += (char)c;
		else {
			snprintf(hex, sizeof(hex), "%%%02X", c);
			out += hex;
		}
	return out;
}

// RFC 3339 ("2026-11-02T10:00:00Z", maybe with fractions) to Unix time
int64_t ParseTime(const std::string& t)
{
	std::tm tm = {};
	if (sscanf(t.c_str(), "%d-%d-%dT%d:%d:%d", &tm.tm_year, &tm.tm_mon, &tm.tm_mday, &tm.tm_hour, &tm.tm_min, &tm.tm_sec) != 6)
		return 0;
	tm.tm_year -= 1900;
	tm.tm_mon -= 1;
#ifdef _WIN32
	return _mkgmtime(&tm);
#else
	return timegm(&tm);
#endif
}

// The game's packets through Nakama: a stream of { length (uint16), packet }; 65535 and more:
// 0xFFFF, the length (uint32), the packet (a running game's snapshot). A message holds whole
// packets, one larger than a message goes in several (Nakama ends the connection of who sends
// more than 4096 bytes in one: a map's parts, 48 kB each, did)
const uint32_t MAX_RELAYED_PACKET = 32u << 20; // (as ENet's)
struct RelayLink : NetLink {
	NakamaService* service;
	std::string matchId;
	json target; // the other side's presence
	std::queue<NetPacket> in;
	std::string out; // packets waiting: length, packet, ...
	size_t outAt = 0, splitLeft = 0; // sent of it; the rest of a packet in several messages
	std::string partial; // received, not a whole packet yet
	bool closed = false;
	bool acks = false;               // the other side tells what came
	uint32_t onTheWay = 0, came = 0; // messages: sent and not told of, come and not told yet
	RelayLink(NakamaService* s, const std::string& match, const json& presence) : service(s), matchId(match), target(presence) {}
	bool available() override { return !in.empty(); }
	NetPacket receive() override
	{
		NetPacket p = std::move(in.front());
		in.pop();
		return p;
	}
	void send(const NetPacket& packet) override
	{
		if (closed)
			return;
		if (packet.data.size() > MAX_RELAYED_PACKET) {
			printf("Matchmaking: a packet of %zu bytes is too large for the Nakama relay\n", packet.data.size());
			return;
		}
		const uint32_t size = (uint32_t)packet.data.size();
		const uint16_t n = (uint16_t)(std::min<uint32_t>)(size, 0xFFFF);
		out.append((const char*)&n, 2);
		if (n == 0xFFFF)
			out.append((const char*)&size, 4);
		out.append(packet.data);
	}
	void disconnect(bool afterSending) override;
	// the packet at a place of the stream: where its bytes begin and end; false: not all there
	static bool packetAt(const std::string& data, size_t at, size_t& begin, size_t& end)
	{
		uint16_t n;
		if (data.size() - at < 2)
			return false;
		memcpy(&n, data.data() + at, 2);
		uint32_t size = n;
		begin = at + 2;
		if (n == 0xFFFF) {
			if (data.size() - at < 6)
				return false;
			memcpy(&size, data.data() + at + 2, 4);
			begin = at + 6;
		}
		end = begin + size;
		return true;
	}
	// false: not a relayed game's packets, the link is to be ended
	bool received(const std::string& data)
	{
		if (++came >= RELAY_ACK_EVERY) {
			came = 0;
			if (acks)
				sendAck();
		}
		partial += data;
		size_t at = 0, begin, end;
		while (packetAt(partial, at, begin, end)) {
			if (end - begin > MAX_RELAYED_PACKET) {
				printf("Matchmaking: a packet larger than any came through the Nakama relay\n");
				partial.clear();
				return false;
			}
			if (end > partial.size())
				break;
			in.push(NetPacket(partial.substr(begin, end - begin)));
			at = end;
		}
		partial.erase(0, at);
		return true;
	}
	void acked() { onTheWay -= (std::min)(onTheWay, RELAY_ACK_EVERY); }
	void sendAck();
	void flush();
};

struct NakamaGuestConnection;

struct NakamaHostTransport : HostTransport {
	NakamaService* service = nullptr;
	std::map<std::string, RelayLink*> links; // by session id
	std::vector<Event> events;
	void poll(std::vector<Event>& out) override
	{
		out.insert(out.end(), events.begin(), events.end());
		events.clear();
	}
	void gone(const std::string& session)
	{
		auto it = links.find(session);
		if (it == links.end())
			return;
		it->second->closed = true;
		events.push_back({ Event::DISCONNECTED, it->second });
		links.erase(it);
	}
};

struct NakamaService : MatchmakingService {
	json settings;
	std::string server, wsServer, serverKey, relayMode, stateMessage;
	std::atomic<State> current{ State::OFF };

	// the account, set by the worker thread
	std::mutex accountMutex;
	std::string token, userId, deviceId;
	int64_t tokenExpiry = 0;
	// the server's clock less this computer's (which may be off by minutes: every game looked too
	// old to be listed, or a token was used long after its end)
	std::atomic<int64_t> clockAhead{ 0 };
	int64_t serverNow() const { return (int64_t)time(nullptr) + clockAhead; }
	HttpCancel cancel;

	// REST calls on a worker thread; their results run in tick()
	std::thread worker;
	std::mutex jobMutex;
	std::condition_variable jobWake;
	std::deque<std::function<void()>> jobs;
	std::deque<std::function<void()>> results;
	std::atomic<bool> stopping{ false };

	// the realtime socket: a reader and a sender thread
	WebSocketClient ws;
	std::thread reader, sender;
	std::mutex wsMutex;
	std::condition_variable sendWake;
	std::deque<std::string> outgoing, incoming;
	std::atomic<bool> wsOpen{ false };
	int nextCid = 1;
	std::map<std::string, std::function<void(const json&)>> pending;

	// Host
	bool hosting = false;
	json hostListing;
	std::string hostMatchId;
	int matchAsked = 0;        // which match_create's answer is meant
	uint64_t matchAskedAt = 0;
	std::atomic<int> removals{ 0 }; // the listing's, waiting to be sent
	uint64_t lastWrite = 0;
	NakamaHostTransport transport;
	EnetRaw::Stun stun;
	std::string listedStun;
	uint64_t triedAt = 0; // signed in, or tried to
	bool signedInOnce = false;
	bool wanted = false;  // signed in again after a while: the connection was lost, or games are looked for
	LineRate punches{ 64, 4 };

	// Guest
	std::vector<GameListing> found;
	std::map<std::string, std::string> matchOf; // listing id: its match
	std::vector<NakamaGuestConnection*> guests;
	bool listing = false;

	NakamaService()
	{
		settings = MatchmakingSettings("nakama");
		server = NetJson::Text(settings, "server");
		while (!server.empty() && server.back() == '/')
			server.pop_back();
		serverKey = NetJson::Text(settings, "serverKey", "defaultkey");
		relayMode = NetJson::Text(settings, "relay", "auto");
		wsServer = server.rfind("https://", 0) == 0 ? "wss://" + server.substr(8) : server.rfind("http://", 0) == 0 ? "ws://" + server.substr(7) : server;
		transport.service = this;
	}

	~NakamaService() override
	{
		withdraw();
		// the listing's removal goes out first (at most 3 s); nothing else is waited for (a server
		// that doesn't answer held the program for ten seconds and more)
		for (const uint64_t until = SDL_GetTicks() + 3000; worker.joinable() && removals > 0 && SDL_GetTicks() < until;)
			SDL_Delay(20);
		{
			std::lock_guard lock(jobMutex);
			stopping = true;
		}
		jobWake.notify_all();
		cancel.cancel();
		if (worker.joinable())
			worker.join();
		closeSocket();
	}

	std::string id() const override { return "nakama"; }
	std::string title() const override { return NetJson::Text(settings, "title", "Nakama"); }
	State state() const override { return current; }
	bool inUse() const override { return hosting || !guests.empty(); }
	std::string stateText() const override { return stateMessage; }

	// Worker -----------------------------------------------------------------------------

	void post(std::function<void()> job)
	{
		std::lock_guard lock(jobMutex);
		jobs.push_back(std::move(job));
		jobWake.notify_one();
	}
	void result(std::function<void()> f)
	{
		std::lock_guard lock(jobMutex);
		results.push_back(std::move(f));
	}
	void work()
	{
		while (!stopping) {
			std::function<void()> job;
			{
				std::unique_lock lock(jobMutex);
				jobWake.wait(lock, [&] { return stopping || !jobs.empty(); });
				if (stopping)
					return;
				job = std::move(jobs.front());
				jobs.pop_front();
			}
			try {
				job();
			}
			catch (const std::exception& e) {
				printf("Matchmaking: Nakama: an answer wasn't understood (%s)\n", e.what());
			}
		}
	}

	// the device id: made once, kept in the user folder
	std::string loadDeviceId()
	{
		const std::filesystem::path path = g_userPath / "matchmaking.json";
		json j = json::object();
		if (std::ifstream f(path); f)
			j = json::parse(f, nullptr, false);
		if (!j.is_object())
			j = json::object();
		std::string id = NetJson::Text(j, "deviceId");
		if (id.size() < 10) {
			std::random_device rd;
			char text[40];
			snprintf(text, sizeof(text), "wkbai-%08x%08x%08x%08x", rd(), rd(), rd(), rd());
			id = text;
			j["deviceId"] = id;
			std::error_code ec;
			std::filesystem::create_directories(g_userPath, ec);
			const std::string kept = j.dump(1);
			if (!WriteFileWhole(path, kept.data(), kept.size()))
				printf("Matchmaking: the device id can't be kept in %s: another one next time\n", PathToUtf8(path).c_str());
		}
		return id;
	}

	// on the worker thread: a session token (signing in again shortly before it expires)
	bool authenticate(std::string& error)
	{
		{
			std::lock_guard lock(accountMutex);
			if (!token.empty() && tokenExpiry - serverNow() > 20)
				return true;
		}
		const HttpResult r = HttpRequest("POST", server + "/v2/account/authenticate/device?create=true",
			json{ { "id", deviceId } }.dump(), { { "Authorization", "Basic " + Base64Encode(serverKey + ":") }, { "Content-Type", "application/json" } }, 10000, &cancel);
		if (r.date)
			clockAhead = r.date - (int64_t)time(nullptr);
		if (r.status != 200) {
			error = r.status ? "the server refused the sign-in (" + std::to_string(r.status) + ")" : "no answer from " + server + (r.error.empty() ? "" : ": " + r.error);
			return false;
		}
		const json j = NetJson::Parse(r.body);
		const std::string t = NetJson::Text(j, "token");
		// the token's payload: "uid" the user id, "exp" when it expires
		const size_t a = t.find('.'), b = t.find('.', a + 1);
		const json claims = (a != std::string::npos && b != std::string::npos) ? NetJson::Parse(Base64Decode(t.substr(a + 1, b - a - 1))) : json();
		if (t.empty() || !claims.is_object()) {
			error = "the server's answer to the sign-in wasn't understood";
			return false;
		}
		std::lock_guard lock(accountMutex);
		token = t;
		userId = NetJson::Text(claims, "uid");
		tokenExpiry = NetJson::Number(claims, "exp", 0, 0, INT64_MAX);
		return true;
	}

	HttpResult api(const std::string& method, const std::string& path, const std::string& body)
	{
		for (int attempt = 0;; attempt++) {
			HttpResult r;
			if (!authenticate(r.error))
				return r;
			std::string t;
			{
				std::lock_guard lock(accountMutex);
				t = token;
			}
			r = HttpRequest(method, server + path, body, { { "Authorization", "Bearer " + t }, { "Content-Type", "application/json" } }, 10000, &cancel);
			if (r.status != 401 || attempt > 0)
				return r;
			// (the token is no longer taken: the server started anew, or has another clock) once more
			std::lock_guard lock(accountMutex);
			token.clear();
		}
	}

	void signIn() override
	{
		if (server.empty()) {
			current = State::OFF;
			stateMessage = "no server set (wkconfig.json: \"matchmaking\": { \"nakama\": { \"server\": \"http://host:7350\" } })";
			return;
		}
		if (current == State::SIGNING_IN || current == State::READY)
			return;
		const std::string before = stateMessage; // (tried again and again: said once)
		triedAt = SDL_GetTicks();
		wanted = false;
		current = State::SIGNING_IN;
		stateMessage = "signing in to " + server;
		deviceId = loadDeviceId();
		if (!worker.joinable())
			worker = std::thread([this] { work(); });
		post([this, before] {
			std::string error;
			bool ok = false;
			try {
				ok = authenticate(error) && openSocket(error);
			}
			catch (const std::exception&) {
				error = "the server's answer to the sign-in wasn't understood";
			}
			result([this, ok, error, before] {
				current = ok ? State::READY : State::FAILED;
				stateMessage = ok ? std::string() : error;
				signedInOnce |= ok;
				wanted |= !ok && signedInOnce; // (until the server is back)
				if (ok || error != before)
					printf("Matchmaking: Nakama %s%s\n", ok ? "signed in at " : "sign-in failed: ", ok ? server.c_str() : error.c_str());
			});
		});
	}

	// Realtime socket --------------------------------------------------------------------

	bool openSocket(std::string& error)
	{
		std::string t;
		{
			std::lock_guard lock(accountMutex);
			t = token;
		}
		// (signed in again: the lost connection's threads end first, what waited for it is void)
		closeSocket();
		{
			std::lock_guard lock(wsMutex);
			outgoing.clear();
			incoming.clear();
		}
		if (!ws.open(wsServer + "/ws?lang=en&status=false&format=json&token=" + t, error, &cancel)) {
			error = "the realtime socket: " + error;
			// (the server started anew may not know the token)
			std::lock_guard lock(accountMutex);
			token.clear();
			return false;
		}
		wsOpen = true;
		reader = std::thread([this] {
			std::string message;
			while (ws.receive(message)) {
				std::lock_guard lock(wsMutex);
				incoming.push_back(message);
			}
			{
				std::lock_guard lock(wsMutex);
				wsOpen = false;
			}
			sendWake.notify_all();
		});
		sender = std::thread([this] {
			for (;;) {
				std::string message;
				{
					std::unique_lock lock(wsMutex);
					sendWake.wait(lock, [&] { return !outgoing.empty() || !wsOpen; });
					if (!wsOpen)
						return;
					message = std::move(outgoing.front());
					outgoing.pop_front();
				}
				if (!ws.send(message)) {
					// (the packets after it would make no sense: the connection counts as lost)
					std::lock_guard lock(wsMutex);
					if (wsOpen)
						printf("Matchmaking: Nakama: a message wasn't sent\n");
					wsOpen = false;
					return;
				}
			}
		});
		return true;
	}

	void closeSocket()
	{
		{
			std::lock_guard lock(wsMutex);
			wsOpen = false;
		}
		sendWake.notify_all();
		ws.close();
		if (reader.joinable()) reader.join();
		if (sender.joinable()) sender.join();
	}

	void sendEnvelope(json envelope, std::function<void(const json&)> answer = nullptr)
	{
		if (answer) {
			const std::string cid = std::to_string(nextCid++);
			envelope["cid"] = cid;
			pending[cid] = std::move(answer);
		}
		std::lock_guard lock(wsMutex);
		outgoing.push_back(envelope.dump());
		sendWake.notify_one();
	}

	void sendMatchData(const std::string& match, int op, const std::string& data, const json& to)
	{
		json d = { { "match_id", match }, { "op_code", op }, { "data", Base64Encode(data) }, { "reliable", true } };
		if (!to.is_null())
			d["presences"] = json::array({ to });
		sendEnvelope({ { "match_data_send", d } });
	}

	void dispatch(const json& m);

	// Host ---------------------------------------------------------------------------------

	json listingJson(const GameListing& l)
	{
		GameListing copy = l;
		// where ENet reaches the host: its public address (STUN), its local addresses
		copy.addresses.clear();
		const std::string port = std::to_string(lastContext.port);
		if (!stun.publicAddress.empty())
			copy.addresses.push_back(stun.publicAddress);
		if (!lastContext.bind.empty() && lastContext.bind != "0.0.0.0")
			copy.addresses.push_back(lastContext.bind + ":" + port);
		else {
			std::vector<std::string> mine, broadcasts;
			LocalIPv4Addresses(mine, broadcasts);
			for (const std::string& a : mine)
				copy.addresses.push_back(a + ":" + port);
		}
		json j = copy.toJson();
		j["match"] = hostMatchId;
		return j;
	}

	void writeListing()
	{
		if (!hosting || hostMatchId.empty())
			return;
		lastWrite = SDL_GetTicks();
		// Nakama leaves an object it is given unchanged as it was, its update_time too: the time of
		// writing makes every write a change
		json value = hostListing;
		value["written"] = (int64_t)time(nullptr);
		const json body = { { "objects", json::array({ { { "collection", COLLECTION }, { "key", "game" }, { "value", value.dump() },
			{ "permission_read", 2 }, { "permission_write", 1 } } }) } };
		post([this, body] {
			const HttpResult r = api("PUT", "/v2/storage", body.dump());
			if (r.status != 200)
				result([r] { printf("Matchmaking: Nakama: the listing wasn't written (%d %s%s)\n", r.status, r.error.c_str(), r.body.substr(0, 200).c_str()); });
		});
	}

	GameListing lastPublished;

	void publish(const GameListing& listing, const HostContext& context) override
	{
		lastContext = context;
		lastPublished = listing;
		if (!hosting) {
			hosting = true;
			// this side's public address for the listing (MatchmakingStunServer)
			if (const std::string s = MatchmakingStunServer(); !s.empty())
				stun.start(context.enet, s);
			createMatch();
		}
		else {
			hostListing = listingJson(listing);
			writeListing();
		}
	}

	// the match the guests join; its answer brings the listing (none: asked again, tick)
	void createMatch()
	{
		matchAskedAt = SDL_GetTicks();
		sendEnvelope({ { "match_create", json::object() } }, [this, asked = ++matchAsked](const json& m) {
			const std::string match = NetJson::Text(NetJson::Object(m, "match"), "match_id");
			// (taken off meanwhile, or offered anew: that match isn't the game's)
			if (!hosting || asked != matchAsked) {
				if (!match.empty())
					leaveMatch(match);
				return;
			}
			if (match.empty()) {
				printf("Matchmaking: Nakama: no match for the game (%s)\n", m.dump().c_str());
				return;
			}
			hostMatchId = match;
			hostListing = listingJson(lastPublished);
			writeListing();
		});
	}
	void leaveMatch(const std::string& match) { sendEnvelope({ { "match_leave", { { "match_id", match } } } }); }

	void removeListing()
	{
		removals++;
		post([this] {
			try {
				api("PUT", "/v2/storage/delete", json{ { "object_ids", json::array({ { { "collection", COLLECTION }, { "key", "game" } } }) } }.dump());
			}
			catch (const std::exception&) {
			}
			removals--;
		});
	}

	void update(const GameListing& listing) override { publish(listing, lastContext); }

	void withdraw() override
	{
		if (!hosting)
			return;
		hosting = false;
		stun.stop();
		for (auto& [session, link] : transport.links) {
			sendMatchData(hostMatchId, OP_BYE, std::string(), link->target);
			link->closed = true;
			transport.events.push_back({ HostTransport::Event::DISCONNECTED, link });
		}
		transport.links.clear();
		if (!hostMatchId.empty())
			leaveMatch(hostMatchId);
		hostMatchId.clear();
		matchAsked++;
		removeListing();
	}

	HostTransport* hostTransport() override { return &transport; }

	void hostReceived(const json& presence, int64_t op, const std::string& data)
	{
		const std::string session = NetJson::Text(presence, "session_id");
		if (op == OP_HELLO) {
			// a guest's addresses: a few datagrams there open this side's NAT for its ENet connect
			// (so many: a guest could have the host send to anyone, without end)
			if (lastContext.enet)
				for (const auto& [ip, port] : EnetRaw::punchTargets(data))
					if (punches.take((uint32_t)SDL_GetTicks()))
						for (int i = 0; i < 3; i++)
							EnetRaw::send(lastContext.enet, ip, port, std::string(EnetRaw::PUNCH, 7));
		}
		else if (op == OP_RELAY) {
			if (!transport.links.count(session)) {
				RelayLink* link = new RelayLink(this, hostMatchId, presence);
				link->acks = data == RELAY_ACKS;
				transport.links[session] = link;
				transport.events.push_back({ HostTransport::Event::CONNECTED, link });
				printf("Matchmaking: a guest joins through the Nakama relay\n");
			}
			sendMatchData(hostMatchId, OP_RELAY, RELAY_ACKS, presence);
		}
		else if (op == OP_DATA) {
			if (auto it = transport.links.find(session); it != transport.links.end() && !it->second->received(data))
				it->second->disconnect(false);
		}
		else if (op == OP_ACK) {
			if (auto it = transport.links.find(session); it != transport.links.end())
				it->second->acked();
		}
		else if (op == OP_BYE)
			transport.gone(session);
	}

	// Guest --------------------------------------------------------------------------------

	void signInWanted() override
	{
		if (current == State::FAILED)
			wanted = true;
	}

	void refresh(const ListFilter&) override
	{
		if (listing || current != State::READY)
			return;
		listing = true;
		post([this] {
			// every page: the server gives them in no order of time, and a game that ended with its
			// program stays listed there (100 such, and no other was seen)
			const std::string first = std::string("/v2/storage/") + COLLECTION + "?limit=100";
			HttpResult r = api("GET", first, std::string());
			std::vector<json> objects;
			for (int page = 1; r.status == 200; page++) {
				// (any player may write a listing: a number for its match's id made value() throw on this
				// thread, ending the game of everyone who looked for games: NetJson)
				const json j = NetJson::Parse(r.body);
				for (const auto& o : NetJson::Array(j, "objects"))
					objects.push_back(o);
				const std::string cursor = NetJson::Text(j, "cursor");
				if (cursor.empty() || page == 30 || stopping)
					break;
				const HttpResult next = api("GET", first + "&cursor=" + UrlEncode(cursor), std::string());
				if (next.status != 200)
					break; // (those found so far)
				r = next;
			}
			bool leftOver = false; // a listing of this player's own, of a game that is gone
			std::string me;
			{
				std::lock_guard lock(accountMutex);
				me = userId;
			}
			std::vector<std::pair<int64_t, GameListing>> written; // update time, listing
			std::map<std::string, std::string> matches;
			const int64_t now = serverNow();
			if (r.status == 200)
				for (const auto& o : objects) {
					const std::string owner = NetJson::Text(o, "user_id");
					// a listing not written for 60 s: its host is gone
					const int64_t updated = ParseTime(NetJson::Text(o, "update_time"));
					leftOver |= !owner.empty() && owner == me && now - updated > 60;
					if (owner.empty() || owner == me || now - updated > 60)
						continue;
					const json v = NetJson::Parse(NetJson::Text(o, "value"));
					if (NetJson::Text(v, "match").empty())
						continue;
					GameListing l = GameListing::fromJson(v);
					l.service = "nakama";
					l.id = owner;
					l.seen = SDL_GetTicks();
					matches[owner] = NetJson::Text(v, "match");
					written.emplace_back(updated, std::move(l));
				}
			std::stable_sort(written.begin(), written.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
			std::vector<GameListing> list;
			for (auto& w : written)
				list.push_back(std::move(w.second));
			result([this, r, leftOver, list = std::move(list), matches = std::move(matches)] {
				listing = false;
				if (r.status != 200) {
					printf("Matchmaking: Nakama: the games weren't listed (%d %s)\n", r.status, r.error.c_str());
					return;
				}
				found = list;
				matchOf = matches;
				if (leftOver && !hosting)
					removeListing();
			});
		});
	}

	std::vector<GameListing> listings() const override { return found; }

	std::unique_ptr<GuestConnection> connect(const GameListing& listing) override;

	void tick() override
	{
		{
			std::deque<std::function<void()>> todo;
			{
				std::lock_guard lock(jobMutex);
				todo.swap(results);
			}
			for (auto& f : todo)
				f();
		}
		std::deque<std::string> messages;
		{
			std::lock_guard lock(wsMutex);
			messages.swap(incoming);
		}
		for (const std::string& text : messages) {
			const json m = NetJson::Parse(text);
			if (m.is_object())
				try {
					dispatch(m);
				}
				catch (const json::exception&) {
					printf("Matchmaking: Nakama: a message wasn't understood\n");
				}
		}
		if (current == State::READY && !wsOpen) {
			current = State::FAILED;
			stateMessage = "the connection to the server was lost";
			printf("Matchmaking: Nakama: %s\n", stateMessage.c_str());
			wanted = true;
			connectionLost();
		}
		// (signed in again: a game still hosted is offered there again, Matchmaking::host)
		if (current == State::FAILED && wanted && SDL_GetTicks() - triedAt > 15000)
			signIn();
		if (hosting) {
			stun.tick();
			// no match for it (the server refused, or its answer got lost)
			if (current == State::READY && hostMatchId.empty() && SDL_GetTicks() - matchAskedAt > 10000)
				createMatch();
			// the public address came: in the listing
			if (!hostMatchId.empty() && stun.publicAddress != listedStun) {
				listedStun = stun.publicAddress;
				hostListing = listingJson(lastPublished);
				writeListing();
			}
			if (SDL_GetTicks() - lastWrite > 20000)
				writeListing();
		}
		for (auto& [session, link] : transport.links)
			link->flush();
		tickGuests();
	}
	void tickGuests();
	// the server's matches are gone with the connection, and who played through them
	void connectionLost();
};

struct NakamaGuestConnection : GuestConnection {
	NakamaService* service;
	GameListing listing;
	std::string matchId;
	json hostPresence;
	enum Phase { JOINING, DIRECT, RELAY_ASKED, CONNECTED_DIRECT, CONNECTED_RELAY, GONE } phase = JOINING;
	std::unique_ptr<EnetGuestConnection> direct;
	EnetRaw::Stun stun;
	std::string helloSent;
	RelayLink* relay = nullptr;
	std::deque<Event> events;
	uint64_t phaseStart = 0;
	// (an answer that comes after this connection was given up finds it gone)
	std::shared_ptr<char> alive = std::make_shared<char>();

	NakamaGuestConnection(NakamaService* s, const GameListing& l, const std::string& match) : service(s), listing(l), matchId(match)
	{
		phaseStart = SDL_GetTicks();
		service->guests.push_back(this);
		service->sendEnvelope({ { "match_join", { { "match_id", matchId } } } }, [this, there = std::weak_ptr<char>(alive)](const json& m) {
			if (!there.expired())
				joined(m);
		});
	}
	~NakamaGuestConnection() override
	{
		close();
		auto& g = service->guests;
		g.erase(std::remove(g.begin(), g.end(), this), g.end());
	}

	void fail(const std::string& why)
	{
		printf("Matchmaking: joining through Nakama: %s\n", why.c_str());
		if (phase == GONE)
			return;
		events.push_back(DISCONNECTED);
		// (the host may still answer: it would have a guest who isn't there)
		if (!hostPresence.is_null())
			service->sendMatchData(matchId, OP_BYE, std::string(), hostPresence);
		service->leaveMatch(matchId);
		phase = GONE;
	}

	void joined(const json& m)
	{
		if (phase != JOINING)
			return;
		if (!m.contains("match")) {
			fail("the game's match is gone");
			return;
		}
		for (const auto& p : NetJson::Array(NetJson::Object(m, "match"), "presences"))
			if (NetJson::Text(p, "user_id") == listing.id)
				hostPresence = p;
		if (hostPresence.is_null()) {
			fail("the host isn't there");
			return;
		}
		if (service->relayMode != "always" && !listing.addresses.empty()) {
			direct = std::make_unique<EnetGuestConnection>(listing.addresses, g_settings.value("hostBind", std::string()));
			if (const std::string s = MatchmakingStunServer(); !s.empty() && direct->host())
				stun.start(direct->host(), s);
			phase = DIRECT;
			sendHello();
		}
		else
			askRelay();
		phaseStart = SDL_GetTicks();
	}

	// this side's addresses (its local ones, its public one when STUN told it) for the host's punch
	void sendHello()
	{
		if (!direct || !direct->host())
			return;
		std::vector<std::string> endpoints;
		ENetAddress local;
		if (enet_socket_get_address(direct->host()->socket, &local) == 0) {
			if (local.host != ENET_HOST_ANY)
				endpoints.push_back(EnetRaw::addressText(local.host, local.port));
			else {
				std::vector<std::string> mine, broadcasts;
				LocalIPv4Addresses(mine, broadcasts);
				for (const std::string& a : mine)
					endpoints.push_back(a + ":" + std::to_string(local.port));
			}
		}
		if (!stun.publicAddress.empty())
			endpoints.push_back(stun.publicAddress);
		const std::string hello = json{ { "endpoints", endpoints } }.dump();
		if (hello != helloSent) {
			helloSent = hello;
			service->sendMatchData(matchId, OP_HELLO, hello, hostPresence);
		}
	}

	void askRelay()
	{
		if (service->relayMode == "never") {
			fail("no direct connection, and the relay is off (\"relay\": \"never\")");
			return;
		}
		if (direct) {
			stun.stop();
			direct.reset();
		}
		phase = RELAY_ASKED;
		phaseStart = SDL_GetTicks();
		service->sendMatchData(matchId, OP_RELAY, RELAY_ACKS, hostPresence);
	}

	void received(const json& presence, int64_t op, const std::string& data)
	{
		if (NetJson::Text(presence, "session_id") != NetJson::Text(hostPresence, "session_id"))
			return;
		if (op == OP_RELAY && phase == RELAY_ASKED) {
			relay = new RelayLink(service, matchId, hostPresence);
			relay->acks = data == RELAY_ACKS;
			phase = CONNECTED_RELAY;
			printf("Matchmaking: connected through the Nakama relay\n");
			events.push_back(CONNECTED);
		}
		else if (op == OP_DATA && relay) {
			if (!relay->received(data))
				hostGone();
		}
		else if (op == OP_ACK && relay)
			relay->acked();
		else if (op == OP_BYE)
			hostGone();
	}

	void hostGone()
	{
		if (phase == CONNECTED_RELAY) {
			relay->closed = true;
			events.push_back(DISCONNECTED);
			service->leaveMatch(matchId);
			phase = GONE;
		}
		else if (phase != CONNECTED_DIRECT && phase != GONE)
			fail("the host left");
	}

	void tick()
	{
		if (phase == DIRECT) {
			stun.tick();
			sendHello();
		}
		if (relay)
			relay->flush();
		// no answer to the relay request
		if (phase == RELAY_ASKED && SDL_GetTicks() - phaseStart > 10000)
			fail("the host didn't answer through the relay");
		if (phase == JOINING && SDL_GetTicks() - phaseStart > 10000)
			fail("the server didn't answer");
	}

	Event poll() override
	{
		if (phase == DIRECT || phase == CONNECTED_DIRECT) {
			const Event e = direct->poll();
			if (e == CONNECTED) {
				phase = CONNECTED_DIRECT;
				stun.stop();
				printf("Matchmaking: connected directly (%s)\n", direct->describe().c_str());
				// the match was for finding the host; the game goes through ENet
				service->leaveMatch(matchId);
				return CONNECTED;
			}
			if (e == DISCONNECTED) {
				if (phase == CONNECTED_DIRECT) {
					phase = GONE;
					return DISCONNECTED;
				}
				askRelay(); // no direct way
			}
			else if (phase == DIRECT && direct && direct->trying() > 9000)
				askRelay();
		}
		if (events.empty())
			return NONE;
		const Event e = events.front();
		events.pop_front();
		return e;
	}

	NetLink* link() override
	{
		if (phase == CONNECTED_DIRECT && direct)
			return direct->link();
		return relay;
	}

	void close() override
	{
		if (phase == CONNECTED_DIRECT && direct)
			direct->close();
		else if (phase != GONE && !matchId.empty()) {
			if (!hostPresence.is_null())
				service->sendMatchData(matchId, OP_BYE, std::string(), hostPresence);
			if (relay)
				relay->flush();
			service->leaveMatch(matchId);
			// the messages go out before the program goes on (it may quit)
			const uint64_t until = SDL_GetTicks() + 1000;
			for (;;) {
				{
					std::lock_guard lock(service->wsMutex);
					if (service->outgoing.empty())
						break;
				}
				if (SDL_GetTicks() > until)
					break;
				SDL_Delay(10);
			}
		}
		if (relay)
			relay->closed = true;
		phase = GONE;
	}

	std::string describe() const override
	{
		if (phase == CONNECTED_DIRECT && direct)
			return "Nakama, then " + direct->describe();
		return "Nakama relay";
	}
};

void RelayLink::disconnect(bool)
{
	if (closed)
		return;
	flush();
	service->sendMatchData(matchId, OP_BYE, std::string(), target);
	closed = true;
	// the host's side: the guest is gone from its transport
	service->transport.gone(NetJson::Text(target, "session_id"));
}

void RelayLink::sendAck()
{
	if (!closed)
		service->sendMatchData(matchId, OP_ACK, std::string(), target);
}

void RelayLink::flush()
{
	if (closed || matchId.empty())
		return;
	for (int n = 0; n < 16 && outAt < out.size() && (!acks || onTheWay < RELAY_WINDOW); n++) {
		size_t bytes = (std::min)(splitLeft, RELAY_CHUNK);
		if (splitLeft)
			splitLeft -= bytes;
		else {
			size_t at = outAt, begin, end;
			while (packetAt(out, at, begin, end) && (at == outAt || end - outAt <= RELAY_CHUNK))
				at = end;
			bytes = (std::min)(at - outAt, RELAY_CHUNK);
			splitLeft = at - outAt - bytes;
		}
		service->sendMatchData(matchId, OP_DATA, out.substr(outAt, bytes), target);
		outAt += bytes;
		onTheWay++;
		if (outAt == out.size() || outAt > (1u << 20)) {
			out.erase(0, outAt);
			outAt = 0;
		}
	}
}

void NakamaService::dispatch(const json& m)
{
	if (m.contains("cid")) {
		const std::string cid = m["cid"].is_string() ? m["cid"].get<std::string>() : m["cid"].dump();
		if (auto it = pending.find(cid); it != pending.end()) {
			auto f = std::move(it->second);
			pending.erase(it);
			f(m);
			return;
		}
	}
	if (m.contains("match_data")) {
		const json& d = NetJson::Object(m, "match_data");
		const std::string match = NetJson::Text(d, "match_id");
		const json& presence = NetJson::Object(d, "presence");
		const int64_t op = d.contains("op_code") ? OpCode(d["op_code"]) : 0;
		const std::string data = Base64Decode(NetJson::Text(d, "data"));
		if (hosting && match == hostMatchId)
			hostReceived(presence, op, data);
		else
			for (NakamaGuestConnection* g : guests)
				if (g->matchId == match)
					g->received(presence, op, data);
	}
	else if (m.contains("match_presence_event")) {
		const json& e = NetJson::Object(m, "match_presence_event");
		const std::string match = NetJson::Text(e, "match_id");
		for (const auto& p : NetJson::Array(e, "leaves")) {
			const std::string session = NetJson::Text(p, "session_id");
			if (hosting && match == hostMatchId)
				transport.gone(session);
			for (NakamaGuestConnection* g : guests)
				if (g->matchId == match && NetJson::Text(g->hostPresence, "session_id") == session)
					g->hostGone();
		}
	}
	else if (m.contains("error"))
		printf("Matchmaking: Nakama: %s\n", m["error"].dump().c_str());
}

void NakamaService::tickGuests()
{
	for (NakamaGuestConnection* g : std::vector<NakamaGuestConnection*>(guests))
		g->tick();
}

void NakamaService::connectionLost()
{
	pending.clear();
	listing = false;
	while (!transport.links.empty())
		transport.gone(transport.links.begin()->first);
	hostMatchId.clear();
	for (NakamaGuestConnection* g : std::vector<NakamaGuestConnection*>(guests))
		if (g->phase == NakamaGuestConnection::CONNECTED_RELAY)
			g->hostGone();
		else if (g->phase == NakamaGuestConnection::JOINING || g->phase == NakamaGuestConnection::RELAY_ASKED)
			g->fail(stateMessage);
}

std::unique_ptr<GuestConnection> NakamaService::connect(const GameListing& l)
{
	auto it = matchOf.find(l.id);
	if (current != State::READY || it == matchOf.end())
		return nullptr;
	return std::make_unique<NakamaGuestConnection>(this, l, it->second);
}

}

std::unique_ptr<MatchmakingService> CreateNakamaService() { return std::make_unique<NakamaService>(); }
