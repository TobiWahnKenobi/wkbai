// wkbai-relay-probe: tests of the spectator relay's protocol, without the game
// Licensed under the GNU General Public License 3
//
// A host and spectators as small ENet clients, each check what the relay does with what a
// changed or broken client might send (docs/engine/spectator-relay.md, "Security"). Run by
// tests/test_spectator_relay.py (test_protocol) against relays it starts:
//   wkbai-relay-probe <port> <check>...    a relay with no key, connectionsPerAddress 64, maxMapMB 1,
//                                          maxModMB 1, maxGameMB 2
//   wkbai-relay-probe <port> full          a relay with no key and maxGames 1
//   wkbai-relay-probe <port> gamesperaddress peersperaddress   a relay with no key and connectionsPerAddress 2
//   wkbai-relay-probe <port> totalmemory   a relay with no key, connectionsPerAddress 64, maxTotalMB 3,
//                                          maxMapMB 2, hostReturnSeconds 0
//   wkbai-relay-probe <port> fuzz          a relay with no key, connectionsPerAddress 200, maxGames 4095
//   wkbai-relay-probe <port> soak <games> <spectators a game> <seconds>   (by hand: Soak)
// Each check prints "PROBE <check>: ok" or "PROBE <check>: FAILED <why>"; the exit code is the
// number that failed.

#include "RelayProtocol.h"
#include <enet/enet.h>
#include <nlohmann/json.hpp>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <random>
#include <string>
#include <vector>

using namespace Relay;

namespace {

ENetHost* g_host = nullptr;
ENetAddress g_relay;

struct Client {
	ENetPeer* peer = nullptr;
	bool connected = false, gone = false;
	std::deque<std::string> got;
	// (one a check left in, as on its way out when it failed, gone with it: the packets that came
	// for it later were written to the freed Client)
	~Client();
};
std::map<ENetPeer*, Client*> g_clients;
Client::~Client()
{
	if (peer) {
		enet_peer_disconnect_now(peer, 0);
		g_clients.erase(peer);
	}
}

uint64_t Ms()
{
	using namespace std::chrono;
	return (uint64_t)duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

// ENet's events for ms (what comes goes to its client's queue)
void Pump(int ms)
{
	const uint64_t until = Ms() + (uint64_t)ms;
	do {
		ENetEvent ev;
		while (enet_host_service(g_host, &ev, 1) > 0) {
			auto it = g_clients.find(ev.peer);
			Client* c = it == g_clients.end() ? nullptr : it->second;
			if (ev.type == ENET_EVENT_TYPE_CONNECT && c)
				c->connected = true;
			else if (ev.type == ENET_EVENT_TYPE_DISCONNECT && c)
				c->gone = true;
			else if (ev.type == ENET_EVENT_TYPE_RECEIVE) {
				if (c)
					c->got.emplace_back((const char*)ev.packet->data, ev.packet->dataLength);
				enet_packet_destroy(ev.packet);
			}
		}
	} while (Ms() < until);
}

bool Connect(Client& c, int waitMs = 3000)
{
	c.peer = enet_host_connect(g_host, &g_relay, 2, 0);
	if (!c.peer)
		return false;
	g_clients[c.peer] = &c;
	for (int i = 0; i < waitMs / 10 && !c.connected; i++)
		Pump(10);
	return c.connected;
}

void Send(Client& c, const std::string& data)
{
	enet_peer_send(c.peer, 0, enet_packet_create(data.data(), data.size(), ENET_PACKET_FLAG_RELIABLE));
	enet_host_flush(g_host);
}

// the first packet (taken out of the queue, with those before it) that passes, within ms; "" none
std::string Await(Client& c, const std::function<bool(const std::string&)>& wanted, int ms = 3000)
{
	const uint64_t until = Ms() + (uint64_t)ms;
	for (;;) {
		while (!c.got.empty()) {
			std::string d = std::move(c.got.front());
			c.got.pop_front();
			if (wanted(d))
				return d;
		}
		if (Ms() >= until || c.gone)
			return std::string();
		Pump(5);
	}
}

auto Kind(uint8_t type, char kind)
{
	return [=](const std::string& d) { return d.size() >= 2 && (uint8_t)d[0] == type && d[1] == kind; };
}

bool IsRefusal(const std::string& d) { return !d.empty() && (uint8_t)d[0] == CLI_JOIN_REFUSED; }
std::string RefusalText(const std::string& d) { return d.size() > 1 ? std::string(d.c_str() + 1) : std::string(); }

// a host: its game's id, or "" (why: the relay's refusal, the whole 'r' packet)
std::string Register(Client& host, const nlohmann::json& j, std::string* refused = nullptr)
{
	if (!Connect(host))
		return std::string();
	Send(host, Head(TO_RELAY, 'o') + PROTOCOL);
	if (Await(host, Kind(TO_GUEST, 'c')).empty())
		return std::string();
	Send(host, Head(TO_RELAY, 'g') + std::string(PROOF_BYTES, '\0') + j.dump());
	const std::string a = Await(host, [](const std::string& d) { return Kind(TO_GUEST, 'w')(d) || Kind(TO_GUEST, 'r')(d); });
	if (Kind(TO_GUEST, 'r')(a)) {
		if (refused)
			*refused = a;
		return std::string();
	}
	const nlohmann::json w = nlohmann::json::parse(a.size() > 2 ? a.substr(2) : std::string(), nullptr, false);
	return w.is_object() && w.contains("game") && w["game"].is_string() ? w["game"].get<std::string>() : std::string();
}

// a spectator of game: its welcome ('w'), or "" (refused: why)
std::string Watch(Client& s, const std::string& game, const std::string& name = "Probe", std::string* refused = nullptr)
{
	if (!Connect(s))
		return std::string();
	nlohmann::json j;
	j["game"] = game;
	j["protocol"] = PROTOCOL;
	j["name"] = name;
	Send(s, Head(TO_RELAY, 'v') + j.dump());
	const std::string c = Await(s, [](const std::string& d) { return Kind(TO_GUEST, 'c')(d) || IsRefusal(d); });
	if (c.empty() || IsRefusal(c)) {
		if (refused)
			*refused = RefusalText(c);
		return std::string();
	}
	Send(s, Head(TO_RELAY, 'p') + std::string(PROOF_BYTES, '\0'));
	return Await(s, [](const std::string& d) { return Kind(TO_GUEST, 'w')(d) || IsRefusal(d); });
}

void Leave(Client& c)
{
	if (c.peer) {
		enet_peer_disconnect_now(c.peer, 0);
		g_clients.erase(c.peer);
		c.peer = nullptr;
	}
}

const char MAP_PART = 'P'; // (the first byte of each map part here: the relay passes them on as they are)

size_t CountParts(Client& c, size_t wanted, int ms)
{
	size_t n = 0;
	const uint64_t until = Ms() + (uint64_t)ms;
	while (n < wanted && Ms() < until)
		if (!Await(c, [](const std::string& d) { return !d.empty() && d[0] == MAP_PART; }, 100).empty())
			n++;
	// (and nothing more for a while)
	Pump(300);
	while (!c.got.empty()) {
		if (!c.got.front().empty() && c.got.front()[0] == MAP_PART)
			n++;
		c.got.pop_front();
	}
	return n;
}

std::string MapPart(size_t bytes)
{
	return Head(TO_RELAY, 'm') + std::string(1, MAP_PART) + std::string(bytes - 1, 'x');
}

void MapOffer(Client& host)
{
	Send(host, Head(TO_RELAY, 'e') + std::string(1, (char)CLI_MAP_OFFER) + "offer");
}

void WantMap(Client& s)
{
	Send(s, std::string(1, (char)SRV_MAP_STATE) + std::string(1, (char)MAP_STATE_WANT));
}

// ---- the checks: "" passed, else why not

// JSON of a wrong type in a spectator's hello ended the relay (abf5e89)
std::string BadHello()
{
	const char* const bad[] = { "{\"game\": 5}", "{\"game\": \"x\", \"name\": [1]}", "{\"protocol\": 1}", "[]", "not json" };
	for (const char* b : bad) {
		Client c;
		if (!Connect(c))
			return std::string("no connection for the hello ") + b + " (the relay is gone?)";
		Send(c, Head(TO_RELAY, 'v') + b);
		const std::string r = Await(c, IsRefusal);
		Leave(c);
		if (r.empty())
			return std::string("no refusal for the hello ") + b;
	}
	Client c;
	std::string why;
	Watch(c, "nosuchgame", "Probe", &why);
	Leave(c);
	return why.find("No such game") == 0 ? std::string() : "after the bad hellos, a good one got \"" + why + "\"";
}

// a spectator who asks for the map while the host still sends it gets the rest as it comes
// (4e57d8c); asking again sends it no second copy (45e6fc7)
std::string MapLate()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	MapOffer(host);
	Send(host, MapPart(10000));
	Pump(200);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	if (Await(s, [](const std::string& d) { return !d.empty() && (uint8_t)d[0] == CLI_MAP_OFFER; }).empty())
		return "no map offer";
	WantMap(s);
	Pump(200);
	for (int i = 0; i < 4; i++)
		Send(host, MapPart(10000));
	size_t n = CountParts(s, 5, 3000);
	if (n != 5)
		return "the spectator got " + std::to_string(n) + " of the map's 5 parts";
	WantMap(s);
	n = CountParts(s, 1, 800);
	Leave(s);
	Leave(host);
	return n == 0 ? std::string() : "asked again, the spectator got " + std::to_string(n) + " parts more";
}

// a map larger than maxMapMB (1 here): a spectator getting it is told so (4e57d8c)
std::string MapTooLarge()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	MapOffer(host);
	Send(host, MapPart(600000));
	Pump(300);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	WantMap(s);
	Pump(300);
	Send(host, MapPart(600000));
	const std::string r = Await(s, IsRefusal, 5000);
	Leave(s);
	Leave(host);
	return RefusalText(r).find("The map is larger than this relay keeps") == 0 ? std::string() : "no refusal for the map (\"" + RefusalText(r) + "\")";
}

// a list of wanted mods naming one mod again and again gets it once (aa6a243)
std::string ModsOnce()
{
	Client host, s;
	nlohmann::json j;
	j["mods"] = { { "customOrder", false }, { "list", { { { "index", 0 }, { "name", "m" }, { "logic", "0" } } } } };
	const std::string game = Register(host, j);
	if (game.empty())
		return "the host was not registered";
	std::string file(12, '\0'); // (mod 0, then the file's header)
	file += std::string(1000, 'f');
	Send(host, Head(TO_RELAY, 'f') + file);
	Send(host, Head(TO_RELAY, 'z'));
	Pump(200);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	if (Await(s, Kind(TO_GUEST, 'l')).empty())
		return "no list of mods";
	Send(s, Head(TO_RELAY, 'M') + "[0,0,0,0,0,0,0,0]");
	size_t files = 0;
	for (;;) {
		const std::string d = Await(s, [](const std::string& d) { return Kind(TO_GUEST, 'f')(d) || Kind(TO_GUEST, 'z')(d); });
		if (d.empty())
			return "the mods never ended ('z')";
		if (d[1] == 'z')
			break;
		files++;
	}
	Leave(s);
	Leave(host);
	return files == 1 ? std::string() : "mod 0 asked 8 times came " + std::to_string(files) + " times";
}

// the host's listing is kept up to 8 kB, its list of mods up to 64 kB (6bb5d7d)
std::string Limits()
{
	Client host, s;
	nlohmann::json j;
	j["listing"] = { { "name", std::string(100000, 'n') } };
	const std::string game = Register(host, j);
	if (game.empty())
		return "the host with a long listing was not registered";
	const std::string w = Watch(s, game);
	Leave(s);
	Leave(host);
	if (w.empty() || w.size() > 1000)
		return "a spectator's welcome is " + std::to_string(w.size()) + " bytes with a 100 kB listing";
	Client host2;
	nlohmann::json list = nlohmann::json::array();
	for (int i = 0; i < 1000; i++)
		list.push_back({ { "index", i }, { "name", std::string(90, 'm') }, { "logic", "0" } });
	nlohmann::json k;
	k["mods"] = { { "customOrder", false }, { "list", list } };
	std::string refused;
	Register(host2, k, &refused);
	Leave(host2);
	return refused.find("longer than the relay takes") != std::string::npos ? std::string() : "a host with a 100 kB list of mods was not refused";
}

// a spectator's name with a line break: the relay's log can't be given a line of its own (45e6fc7;
// the test reads the log)
std::string LogName()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	const std::string w = Watch(s, game, "Eve\nRELAY forged line");
	Pump(200);
	Leave(s);
	Leave(host);
	return w.empty() ? "the spectator was not let in" : std::string();
}

// a host that sends its listing changed and its mods done ('z') with every packet: a few lines
// in the log, not one each (the test counts the log's "LogFlood" lines)
std::string LogFlood()
{
	Client host;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	for (int i = 0; i < 300; i++) {
		Send(host, Head(TO_RELAY, 'i') + "{\"name\": \"LogFlood " + std::to_string(i) + "\"}");
		Send(host, Head(TO_RELAY, 'z'));
	}
	Pump(500);
	Leave(host);
	return std::string();
}

// the game's start ('B') and turns from a host (each turn: its step, its commands)
void Start(Client& host)
{
	Send(host, Head(CLI_LOCKSTEP, 'B') + "{\"you\": 1, \"fingerprint\": \"simStepMs=20\"}");
}

// 60 spectators one after another asking for a game that isn't there: each refused, the log
// writes logLinesPerMinute of them (the test: 10, then a line with the rest counted)
std::string LogBudget()
{
	for (int i = 0; i < 60; i++) {
		Client s;
		std::string why;
		Watch(s, "nosuchgame", "Budget", &why);
		Leave(s);
		if (why.find("No such game") != 0)
			return "spectator " + std::to_string(i) + " got \"" + why + "\"";
	}
	// and a host that sends its game's start 300 times: its games' lines, as many
	Client host;
	if (Register(host, nlohmann::json::object()).empty())
		return "the host was not registered";
	for (int i = 0; i < 300; i++)
		Start(host);
	Pump(500);
	Leave(host);
	return std::string();
}

std::string Turn(uint32_t step, size_t commandBytes = 0)
{
	std::string t;
	PutU32(t, step);
	t.push_back(commandBytes ? 1 : 0);
	t.push_back(0);
	if (commandBytes) {
		t.push_back(1);
		t.push_back((char)(commandBytes & 0xff));
		t.push_back((char)(commandBytes >> 8));
		t += std::string(commandBytes, 'c');
	}
	return t;
}

// the turns in a spectator's 'K' and 'T' packets (until the step last), in order; false: a turn
// out of order or missing
bool ReadTurns(Client& s, uint32_t last, size_t& count, std::string& why)
{
	uint32_t next = 0;
	count = 0;
	while (next <= last) {
		const std::string d = Await(s, [](const std::string& d) { return Kind(CLI_LOCKSTEP, 'K')(d) || Kind(CLI_LOCKSTEP, 'T')(d); }, 5000);
		if (d.empty()) {
			why = "no turns after step " + std::to_string(next);
			return false;
		}
		size_t at = 2, length = 0;
		uint32_t step = 0;
		while (at < d.size() && TurnAt(d, at, step, length)) {
			if (step != next) {
				why = "step " + std::to_string(step) + " came where " + std::to_string(next) + " was due";
				return false;
			}
			next++;
			count++;
			at += length;
		}
	}
	return true;
}

// the turns since the start, kept for a spectator who comes later: all, in order, once each
// (a turn sent again is kept once)
std::string TurnsKept()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	Start(host);
	const uint32_t TURNS = 20000;
	std::string batch = Head(CLI_LOCKSTEP, 'K');
	for (uint32_t step = 0; step < TURNS; step++) {
		batch += Turn(step, step % 100 == 0 ? 20 : 0);
		if (batch.size() > 30000 || step + 1 == TURNS) {
			Send(host, batch);
			batch = Head(CLI_LOCKSTEP, 'K');
		}
		if (step == 5000)
			Send(host, Head(CLI_LOCKSTEP, 'T') + Turn(4000));
	}
	Pump(300);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	if (Await(s, Kind(CLI_LOCKSTEP, 'B'), 5000).empty())
		return "the spectator got no start";
	size_t count = 0;
	std::string why;
	if (!ReadTurns(s, TURNS - 1, count, why))
		return why;
	if (count != TURNS)
		return "the spectator got " + std::to_string(count) + " of " + std::to_string(TURNS) + " turns";
	// as many again, and a second spectator: the full packets the first got are kept and shared,
	// the rest made (Turns::catchUp)
	for (uint32_t step = TURNS; step < 2 * TURNS; step++) {
		batch += Turn(step, step % 100 == 0 ? 20 : 0);
		if (batch.size() > 30000 || step + 1 == 2 * TURNS) {
			Send(host, batch);
			batch = Head(CLI_LOCKSTEP, 'K');
		}
	}
	Pump(300);
	Client s2;
	if (Watch(s2, game).empty())
		return "the second spectator was not let in";
	if (Await(s2, Kind(CLI_LOCKSTEP, 'B'), 5000).empty())
		return "the second spectator got no start";
	const bool ok = ReadTurns(s2, 2 * TURNS - 1, count, why);
	Leave(s2);
	Leave(s);
	Leave(host);
	if (!ok)
		return "the second spectator: " + why;
	return count == 2 * TURNS ? std::string() : "the second spectator got " + std::to_string(count) + " of " + std::to_string(2 * TURNS) + " turns";
}

// a relay with maxGameMB 2: a host whose turns grow past 1 MB is asked for a snapshot, past 2 MB
// the game ends (its spectators are told)
std::string GameTooLarge()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	Start(host);
	Pump(200);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	if (Await(s, Kind(CLI_LOCKSTEP, 'B'), 5000).empty())
		return "the spectator got no start";
	for (uint32_t step = 0; step < 60; step++)
		Send(host, Head(CLI_LOCKSTEP, 'T') + Turn(step, 50000));
	const bool asked = !Await(host, Kind(TO_GUEST, 'q'), 5000).empty();
	const std::string r = Await(host, Kind(TO_GUEST, 'r'), 5000);
	const std::string d = Await(s, Kind(CLI_LOCKSTEP, 'D'), 5000);
	Leave(s);
	Leave(host);
	if (!asked)
		return "the host was not asked for a snapshot";
	if (r.size() < 3 || std::string(r.c_str() + 2).find("The game sent more than this relay keeps") != 0)
		return "the host was not refused";
	if (d.size() < 6 || d.find("the game sent more than the spectator relay keeps") == std::string::npos)
		return "the spectator was not told the game ended";
	return std::string();
}

// JSON nested 100000 deep (a host's listing, a spectator's hello, a listing update): ended the
// relay with a stack overflow (nlohmann writes and compares JSON by recursion)
std::string DeepJson()
{
	const std::string deep = std::string(100000, '[') + std::string(100000, ']');
	Client host;
	if (!Connect(host))
		return "no connection";
	Send(host, Head(TO_RELAY, 'o') + PROTOCOL);
	if (Await(host, Kind(TO_GUEST, 'c')).empty())
		return "no challenge";
	Send(host, Head(TO_RELAY, 'g') + std::string(PROOF_BYTES, '\0') + "{\"listing\": {\"a\": " + deep + "}}");
	const std::string w = Await(host, [](const std::string& d) { return Kind(TO_GUEST, 'w')(d) || Kind(TO_GUEST, 'r')(d); });
	Leave(host);
	if (w.empty())
		return "the deep listing had no answer (the relay is gone?)";
	Client host2, s;
	const std::string game = Register(host2, nlohmann::json::object());
	if (game.empty())
		return "after the deep listing, a host was not registered (the relay is gone?)";
	Send(host2, Head(TO_RELAY, 'i') + "{\"a\": " + std::string(4000, '[') + std::string(4000, ']') + "}");
	if (!Connect(s))
		return "no connection for the deep hello";
	Send(s, Head(TO_RELAY, 'v') + "{\"game\": \"" + game + "\", \"a\": " + deep + "}");
	const std::string r = Await(s, IsRefusal);
	Leave(s);
	Client s2;
	const std::string welcome = Watch(s2, game);
	Leave(s2);
	Leave(host2);
	if (r.empty())
		return "the deep hello was not refused";
	return welcome.empty() ? "after the deep hello, a spectator was not let in (the relay is gone?)" : std::string();
}

// the game's version in a spectator's hello, with a line break: the log can't be given a line of
// its own (the test reads the log)
std::string LogNet()
{
	Client host, s;
	nlohmann::json j;
	j["net"] = "1";
	const std::string game = Register(host, j);
	if (game.empty())
		return "the host was not registered";
	nlohmann::json v;
	v["game"] = game;
	v["protocol"] = PROTOCOL;
	v["net"] = "2\nRELAY forged version";
	if (!Connect(s))
		return "no connection";
	Send(s, Head(TO_RELAY, 'v') + v.dump());
	const std::string r = Await(s, IsRefusal);
	Leave(s);
	Leave(host);
	return RefusalText(r).find("is not the host's") != std::string::npos ? std::string() : "no refusal for the version (\"" + RefusalText(r) + "\")";
}

// a relay with maxModMB 1: 2000 one-byte packets for every spectator ('e') are kept as 4 kB each,
// 256 at most (each a 1-byte one, a host's millions took the relay gigabytes, each spectator who
// came millions of sends)
std::string TinyExtras()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	for (int i = 0; i < 2000; i++)
		Send(host, Head(TO_RELAY, 'e') + std::string(1, MAP_PART));
	Pump(500);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	const size_t n = CountParts(s, 2000, 1500);
	Leave(s);
	Leave(host);
	return n <= 256 ? std::string() : "the spectator got " + std::to_string(n) + " of the 2000 tiny packets";
}

// a relay with maxModMB 1: the map's offer after what fills it (the host sends its mods first, the
// offer last) is still kept: without it a spectator who came waited for the map for ever
std::string OfferKept()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	for (int i = 0; i < 300; i++)
		Send(host, Head(TO_RELAY, 'e') + std::string(1, MAP_PART));
	MapOffer(host);
	Pump(500);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	const bool offered = !Await(s, [](const std::string& d) { return !d.empty() && (uint8_t)d[0] == CLI_MAP_OFFER; }, 3000).empty();
	Leave(s);
	Leave(host);
	return offered ? std::string() : "the spectator got no map offer";
}

// the host's connection drops while a spectator gets the map; the host takes its game back (its
// key's signature) and sends the same offer and parts again, then one more: the spectator gets
// the one more alone, not the map again from the start
std::string MapAgain()
{
	std::string publicKey, secretKey;
	if (!HostKeyPair(publicKey, secretKey))
		return "no key pair";
	nlohmann::json j;
	j["hostKey"] = Hex(publicKey);
	Client host, s;
	const std::string game = Register(host, j);
	if (game.empty())
		return "the host was not registered";
	MapOffer(host);
	for (int i = 0; i < 3; i++)
		Send(host, MapPart(10000));
	Pump(200);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	if (Await(s, [](const std::string& d) { return !d.empty() && (uint8_t)d[0] == CLI_MAP_OFFER; }).empty())
		return "no map offer";
	WantMap(s);
	size_t n = CountParts(s, 3, 3000);
	if (n != 3)
		return "the spectator got " + std::to_string(n) + " of the map's 3 parts";
	Leave(host); // (its connection drops: no 'x')
	Client again;
	if (!Connect(again))
		return "no connection for the host's return";
	Send(again, Head(TO_RELAY, 'o') + PROTOCOL);
	const std::string c = Await(again, Kind(TO_GUEST, 'c'));
	if (c.size() < 2 + NONCE_BYTES)
		return "no challenge for the host's return";
	nlohmann::json k;
	k["game"] = game;
	k["hostKey"] = Hex(publicKey);
	k["hostAgain"] = Hex(HostSign(secretKey, HostAgainMessage(c.substr(2, NONCE_BYTES), game)));
	Send(again, Head(TO_RELAY, 'g') + std::string(PROOF_BYTES, '\0') + k.dump());
	if (Await(again, Kind(TO_GUEST, 'w')).empty())
		return "the host did not take its game back";
	MapOffer(again);
	for (int i = 0; i < 4; i++)
		Send(again, MapPart(10000));
	Pump(300);
	size_t offers = 0;
	n = 0;
	const uint64_t until = Ms() + 1500;
	while (Ms() < until) {
		const std::string d = Await(s, [](const std::string& d) { return !d.empty() && ((uint8_t)d[0] == CLI_MAP_OFFER || d[0] == MAP_PART); }, 100);
		if (!d.empty())
			((uint8_t)d[0] == CLI_MAP_OFFER ? offers : n)++;
	}
	Leave(s);
	Leave(again);
	if (offers || n != 1)
		return "after the host's return the spectator got " + std::to_string(offers) + " offers and " + std::to_string(n) + " parts (1 part due)";
	return std::string();
}

// a relay with maxGames 1: the second host is refused for now, 60 s (b36fec8)
std::string Full()
{
	Client first, second;
	if (Register(first, nlohmann::json::object()).empty())
		return "the first host was not registered";
	std::string r;
	Register(second, nlohmann::json::object(), &r);
	Leave(second);
	Leave(first);
	if (r.empty())
		return "the second host was not refused";
	const std::string reason = r.c_str() + 2;
	const size_t at = 2 + reason.size() + 1;
	if (reason != "The relay is full")
		return "refused: \"" + reason + "\"";
	if (r.size() < at + 4 || GetU32(r, at) != 60)
		return "the refusal has no \"try again in 60 s\"";
	return std::string();
}

// the seconds a host's refusal says to try again in (0: none, a refusal for good)
uint32_t RetrySeconds(const std::string& r)
{
	if (r.size() < 3)
		return 0;
	const size_t at = 2 + strlen(r.c_str() + 2) + 1;
	return r.size() >= at + 4 ? GetU32(r, at) : 0;
}

// a host that keeps its game's id: its rematch, while the last game still plays out here, is
// refused for now (it was refused for good: the rematch unwatched), then let in. Another host
// with the id of a game whose host is there: for now too
std::string IdInUse()
{
	const std::string id = "probe-rematch";
	nlohmann::json j;
	j["game"] = id;
	Client first;
	if (Register(first, j) != id)
		return "the first host was not registered";
	Client other;
	std::string r;
	Register(other, j, &r);
	Leave(other);
	if (RetrySeconds(r) == 0)
		return "a second host with the id of a game going on was refused for good";
	Send(first, Head(TO_RELAY, 'x'));
	Pump(100);
	Leave(first);
	Client rematch;
	r.clear();
	Register(rematch, j, &r);
	Leave(rematch);
	const uint32_t retry = RetrySeconds(r);
	if (retry == 0 || retry > 10)
		return "the rematch was refused with \"try again in " + std::to_string(retry) + " s\" (2 to 10 due)";
	Pump((int)retry * 1000 + 500);
	Client later;
	r.clear();
	const std::string again = Register(later, j, &r);
	Leave(later);
	return again == id ? std::string() : "the rematch was not let in once the last game ended (\"" + (r.size() > 2 ? std::string(r.c_str() + 2) : r) + "\")";
}

// a spectator asked its password by a game that ended, answering once a rematch took the id (with a
// password): told the game ended, not counted a wrong password against its address
std::string RematchProof()
{
	const std::string id = "probe-rematch-proof";
	nlohmann::json j;
	j["game"] = id;
	Client first, s;
	if (Register(first, j) != id)
		return "the first host was not registered";
	if (!Connect(s))
		return "the spectator could not connect";
	nlohmann::json v;
	v["game"] = id;
	v["protocol"] = PROTOCOL;
	v["name"] = "Probe";
	Send(s, Head(TO_RELAY, 'v') + v.dump());
	if (Await(s, Kind(TO_GUEST, 'c')).empty())
		return "the spectator was not asked its password";
	Send(first, Head(TO_RELAY, 'x'));
	Pump(100);
	Leave(first);
	Client rematch;
	std::string r;
	Register(rematch, j, &r);
	Leave(rematch);
	Pump((int)RetrySeconds(r) * 1000 + 500);
	j["salt"] = "00112233445566778899aabbccddeeff";
	j["verifier"] = std::string(64, '7');
	Client second;
	if (Register(second, j) != id)
		return "the rematch was not registered";
	Send(s, Head(TO_RELAY, 'p') + std::string(PROOF_BYTES, '\0'));
	const std::string a = Await(s, [](const std::string& d) { return Kind(TO_GUEST, 'w')(d) || IsRefusal(d); });
	Leave(s);
	Leave(second);
	if (!IsRefusal(a))
		return "the answer for the game that ended let the spectator into the rematch";
	return RefusalText(a).find("ended") != std::string::npos ? std::string() : "the answer for the game that ended was told \"" + RefusalText(a) + "\"";
}

// a spectator sending chat lines as fast as it can is told "too many lines" once, not once a line
// (each a packet the relay queued for it)
std::string ChatFlood()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	for (int i = 0; i < 200; i++)
		Send(s, std::string(1, (char)SRV_TEST) + "a" + std::string(1, '\0'));
	Pump(1000);
	size_t told = 0;
	for (const std::string& d : s.got)
		if (!d.empty() && (uint8_t)d[0] == CLI_TEST && d.find("Too many lines") != std::string::npos)
			told++;
	Leave(s);
	Leave(host);
	return told == 1 ? std::string() : "200 lines at once, \"too many lines\" told " + std::to_string(told) + " times";
}

// a host's list of mods: an entry not an object refused (a spectator's game ended on it); the rest
// of an entry passed on as index, name and logic alone
std::string BadMods()
{
	Client bad;
	nlohmann::json j;
	j["mods"] = { { "list", { 1 } } };
	std::string r;
	Register(bad, j, &r);
	Leave(bad);
	if (r.size() < 3 || std::string(r.c_str() + 2) != "Bad list of mods")
		return "a list of mods [1] was not refused";
	Client host, s;
	j["mods"] = { { "customOrder", "yes" }, { "list", { { { "index", 0 }, { "name", "m" }, { "logic", "0" }, { "extra", { 1, 2 } } } } } };
	const std::string game = Register(host, j);
	if (game.empty())
		return "the host with an extra key in its mods was not registered";
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	const std::string l = Await(s, Kind(TO_GUEST, 'l'));
	Leave(s);
	Leave(host);
	const nlohmann::json got = nlohmann::json::parse(l.size() > 2 ? l.substr(2) : std::string(), nullptr, false);
	const nlohmann::json due = { { "customOrder", false }, { "list", { { { "index", 0 }, { "name", "m" }, { "logic", "0" } } } } };
	return got == due ? std::string() : "the spectator's list of mods: " + l.substr(std::min<size_t>(2, l.size()));
}

// the host's game stopped ('D') before a spectator came: it gets the start, the turns, then that
// (it waited at the last turn)
std::string Stopped()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	Start(host);
	for (uint32_t step = 0; step < 10; step++)
		Send(host, Head(CLI_LOCKSTEP, 'T') + Turn(step));
	std::string d = Head(CLI_LOCKSTEP, 'D');
	PutU32(d, 9);
	d += "probe stopped";
	Send(host, d);
	Pump(300);
	if (Watch(s, game).empty())
		return "the spectator was not let in";
	size_t count = 0;
	std::string why;
	if (!ReadTurns(s, 9, count, why))
		return why;
	const std::string stop = Await(s, Kind(CLI_LOCKSTEP, 'D'), 3000);
	Leave(s);
	Leave(host);
	return stop.find("probe stopped") != std::string::npos ? std::string() : "the spectator was not told the game stopped";
}

// the host starts the stream again (its connection came back, a new 'B'): a spectator watching
// is told to join again and is not started on the new stream on its way out (the test reads the
// log: "Restarter gets the start" once)
std::string Restart()
{
	Client host, s;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	Start(host);
	for (uint32_t step = 0; step < 5; step++)
		Send(host, Head(CLI_LOCKSTEP, 'T') + Turn(step));
	Pump(200);
	if (Watch(s, game, "Restarter").empty())
		return "the spectator was not let in";
	size_t count = 0;
	std::string why;
	if (!ReadTurns(s, 4, count, why))
		return why;
	Send(host, Head(CLI_LOCKSTEP, 'B') + "{\"you\": 2, \"fingerprint\": \"simStepMs=20\"}");
	for (uint32_t step = 0; step < 5; step++)
		Send(host, Head(CLI_LOCKSTEP, 'T') + Turn(step));
	const std::string d = Await(s, Kind(CLI_LOCKSTEP, 'D'), 3000);
	if (d.find("join it again") == std::string::npos)
		return "the spectator was not told to join again";
	const std::string again = Await(s, Kind(CLI_LOCKSTEP, 'B'), 500);
	Leave(s);
	Leave(host);
	return again.empty() ? std::string() : "the spectator told to join again was sent the new start";
}

// a spectator's chat line goes on to the others as UTF-8: a byte that begins no whole, shortest,
// valid character as '?' (a surrogate, an overlong form, one cut short), a line of more than 200
// bytes cut where a character begins. The relay passed the bytes on as they came, cut at 200
// inside a character; the game's JSON (nlohmann's dump) throws on them. And a line signed with
// another's name has its spectator's own put first
std::string ChatUtf8()
{
	Client host, from, other, to;
	const std::string game = Register(host, nlohmann::json::object());
	if (game.empty())
		return "the host was not registered";
	if (Watch(from, game).empty() || Watch(other, game, "Other").empty() || Watch(to, game).empty())
		return "the spectators were not let in";
	// (each signed with its spectator's name, "Probe: "; Other's with another's name get its own
	// put first. 5 lines at once a spectator, the most the relay passes on)
	const std::pair<std::string, std::string> lines[] = {
		{ "Probe: x\xffy\xc3", "Probe: x?y?" },
		{ "Probe: " + std::string(192, 'a') + "\xc3\xbc", "Probe: " + std::string(192, 'a') },
		{ "Probe: \xed\xa0\x80z", "Probe: ???z" },
		{ "Probe (spectators): \xc0\xafq \xe2\x82\xac", "Probe (spectators): ??q \xe2\x82\xac" },
		{ "Host: I give up", "Other (spectators): Host: I give up" },
		{ "OtherX: hi", "Other (spectators): OtherX: hi" },
	};
	for (size_t i = 0; i < 4; i++)
		Send(from, std::string(1, (char)SRV_TEST) + lines[i].first + std::string(1, '\0'));
	// (after them: the order they come in)
	Pump(300);
	for (size_t i = 4; i < 6; i++)
		Send(other, std::string(1, (char)SRV_TEST) + lines[i].first + std::string(1, '\0'));
	std::string why;
	for (const auto& line : lines) {
		// (not the relay's own notices, in brackets)
		const std::string d = Await(to, [](const std::string& d) { return d.size() > 1 && (uint8_t)d[0] == CLI_TEST && d[1] != '('; });
		const std::string got = d.empty() ? std::string("(none)") : std::string(d.c_str() + 1);
		if (got != line.second && why.empty())
			why = "\"" + got.substr(0, 20) + "\" (" + std::to_string(got.size()) + " bytes) where \"" + line.second.substr(0, 20) + "\" (" +
				std::to_string(line.second.size()) + " bytes) was due";
	}
	Leave(to);
	Leave(other);
	Leave(from);
	Leave(host);
	return why;
}

// games whose host left, still playing out what is held, count against the address that
// registered them (a relay with connectionsPerAddress 2): a host that registered and left again
// and again held every place on the relay. And what a host holds back as it leaves ('Q') is at
// most its game's delay: here 3 s, not the 4000 s asked
std::string GamesPerAddress()
{
	for (int i = 0; i < 2; i++) {
		Client host;
		nlohmann::json j;
		j["delay"] = 3;
		if (Register(host, j).empty())
			return "game " + std::to_string(i + 1) + " was not registered";
		Start(host);
		std::string q = Head(TO_RELAY, 'Q');
		PutU32(q, 4000000);
		Send(host, q);
		Send(host, Head(CLI_LOCKSTEP, 'T') + Turn(0));
		Pump(200);
		Leave(host);
	}
	Pump(300);
	Client third;
	std::string r;
	const std::string id = Register(third, nlohmann::json::object(), &r);
	Leave(third);
	if (!id.empty())
		return "a third game from the address was let in";
	const std::string reason = r.size() > 2 ? std::string(r.c_str() + 2) : std::string();
	if (reason != "Too many games from this address")
		return "refused: \"" + reason + "\"";
	const uint32_t retry = RetrySeconds(r);
	if (retry < 2 || retry > 8)
		return "try again in " + std::to_string(retry) + " s, not the delay's 3 s and a little";
	Pump((int)retry * 1000 + 1000);
	Client later;
	if (Register(later, nlohmann::json::object(), &r).empty())
		return "not let in " + std::to_string(retry) + " s later: \"" + (r.size() > 2 ? std::string(r.c_str() + 2) : std::string()) + "\"";
	Leave(later);
	return std::string();
}

// a packet of 4 MB from one not a host: let go within 1.5 s, as soon as ENet holds its first parts (ENet keeps
// a packet whole from its first part: up to 64 MB a connection); the relay serves on
std::string LargePacket()
{
	Client big;
	if (!Connect(big))
		return "no connection";
	Send(big, Head(TO_RELAY, 'v') + std::string(4 << 20, 'x'));
	for (int i = 0; i < 150 && !big.gone; i++)
		Pump(10);
	const bool dropped = big.gone;
	Leave(big);
	if (!dropped)
		return "a spectator's 4 MB packet: still connected after 1.5 s (refused only once all of it came: 3 s later)";
	Client s;
	std::string why;
	Watch(s, "nosuchgame", "Probe", &why);
	Leave(s);
	return why.find("No such game") == 0 ? std::string() : "after the large packet, a spectator got \"" + why + "\"";
}

// connections from one address in ENet itself (connectionsPerAddress 2 here: the relay takes 3,
// refuses the 4th in its words, ENet takes 5): the 6th not connected; once they leave, one is
std::string PeersPerAddress()
{
	Client c[6];
	int connected = 0;
	// (the sixth: 1.5 s, not 3. The relay lets the refused fourth and fifth go 3 s after it
	// refused them, and ENet keeps asking: at 3 s the sixth got in as often as not)
	for (int i = 0; i < 6; i++)
		connected += Connect(c[i], i == 5 ? 1500 : 3000) ? 1 : 0;
	const bool sixth = c[5].connected;
	for (Client& one : c)
		Leave(one);
	if (sixth || connected != 5)
		return std::to_string(connected) + " of 6 connections from one address connected, not 5";
	Pump(1000);
	Client later;
	const bool again = Connect(later);
	Leave(later);
	return again ? std::string() : "no connection once the others left";
}

// all games together, maxTotalMB (3 here, maps 2): at 7/8 of it a new game is refused; a map
// past it not kept (its spectator told the relay had no room); play past it ends the game that
// keeps the most of its play (each game's limits alone were 38 GB at 50 games)
std::string TotalMemory()
{
	Client a, b, c, s;
	const std::string gameA = Register(a, nlohmann::json::object());
	if (gameA.empty())
		return "the first host was not registered";
	MapOffer(a);
	Send(a, MapPart(1000000));
	Send(a, MapPart(1000000));
	Pump(1500);
	const std::string gameB = Register(b, nlohmann::json::object());
	if (gameB.empty())
		return "the second host was not registered (2 of 3 MB held)";
	MapOffer(b);
	Send(b, MapPart(1000000));
	Pump(1500);
	std::string r;
	if (!Register(c, nlohmann::json::object(), &r).empty())
		return "a third host was let in with 2.9 of 3 MB held";
	Leave(c);
	const std::string reason = r.size() > 2 ? std::string(r.c_str() + 2) : std::string();
	if (reason != "The relay is full")
		return "the third host refused: \"" + reason + "\"";
	if (Watch(s, gameB).empty())
		return "the spectator was not let in";
	WantMap(s);
	Pump(300);
	Send(b, MapPart(1000000));
	const std::string no = Await(s, IsRefusal, 5000);
	Leave(s);
	if (RefusalText(no).find("The relay had no room for the map") != 0)
		return "the spectator of a map past 3 MB held: \"" + RefusalText(no) + "\"";
	Pump(1500);
	Start(a);
	for (uint32_t step = 0; step < 30; step++)
		Send(a, Head(CLI_LOCKSTEP, 'T') + Turn(step, 50000));
	const std::string end = Await(a, Kind(TO_GUEST, 'r'), 5000);
	Leave(a);
	Leave(b);
	if (end.size() < 3 || std::string(end.c_str() + 2).find("it holds 3 MB of all games") == std::string::npos)
		return "the game whose play passed 3 MB held was not ended (\"" + (end.size() > 2 ? std::string(end.c_str() + 2) : std::string()) + "\")";
	return std::string();
}

// ---- fuzz: hosts, spectators and strangers sending random packets, and packets near the real
// ones with bytes changed, cut or added, for a while (WKB_FUZZ_SECONDS, 20; WKB_FUZZ_SEED, the
// time); then a new host is let in and a spectator gets its turns. No passwords and no
// "hostAgain": a lockout of the address would end the check, not show a fault.

struct Fuzzer {
	Client c;
	enum { HOST, SPECTATOR, STRANGER } role = STRANGER;
	std::string game;
	uint32_t step = 0;
};

using Rng = std::mt19937_64;

size_t Below(Rng& rng, size_t n) { return n ? (size_t)(rng() % n) : 0; }

std::string RandomBytesOf(Rng& rng, size_t n)
{
	std::string s(n, '\0');
	for (char& ch : s)
		ch = (char)rng();
	return s;
}

nlohmann::json RandomJson(Rng& rng, int depth)
{
	static const char* const KEYS[] = { "net", "game", "listing", "salt", "verifier", "maxSpectators", "delay", "mods", "hostKey", "protocol", "name",
		"customOrder", "list", "index", "logic", "host", "map", "version", "players", "places", "running", "you", "fingerprint", "x" };
	switch (Below(rng, depth > 3 ? 6 : 8)) {
	case 0: return nullptr;
	case 1: return (bool)(rng() & 1);
	case 2: return (int64_t)rng() >> Below(rng, 64);
	case 3: return (double)(int64_t)rng() / (double)(1 + Below(rng, 1000));
	case 4: return std::string(PROTOCOL);
	case 5: return RandomBytesOf(rng, Below(rng, 3)) + "abc";
	case 6: {
		nlohmann::json a = nlohmann::json::array();
		for (size_t i = Below(rng, 4); i > 0; i--)
			a.push_back(RandomJson(rng, depth + 1));
		return a;
	}
	default: {
		nlohmann::json o = nlohmann::json::object();
		for (size_t i = Below(rng, 6); i > 0; i--)
			o[KEYS[Below(rng, sizeof(KEYS) / sizeof(KEYS[0]))]] = RandomJson(rng, depth + 1);
		return o;
	}
	}
}

// a packet near one a host or spectator sends (its kind and fields), or random bytes
// (its strings may not be UTF-8: written as they are, not refused by dump)
std::string Dump(const nlohmann::json& j) { return j.dump(-1, ' ', false, nlohmann::json::error_handler_t::ignore); }

std::string FuzzPacket(Rng& rng, Fuzzer& f)
{
	static const char RELAY_KINDS[] = "ogvpMkHSQxseimfzlnqcw";
	static const char LOCKSTEP_KINDS[] = "FBKTWDXACR";
	std::string p;
	switch (Below(rng, 10)) {
	case 0:
		return RandomBytesOf(rng, Below(rng, 64));
	case 1: case 2: { // the relay's own
		const char kind = RELAY_KINDS[Below(rng, sizeof(RELAY_KINDS) - 1)];
		p = Head(TO_RELAY, kind);
		if (kind == 'g')
			p += std::string(PROOF_BYTES, '\0');
		if (kind == 'H' || kind == 'S' || kind == 'Q' || kind == 'f')
			for (int i = 0; i < 3; i++)
				PutU32(p, Below(rng, 3) ? f.step + (uint32_t)Below(rng, 4) : (uint32_t)rng());
		if (kind == 'e' || kind == 'm')
			p.push_back((char)(Below(rng, 2) ? CLI_MAP_OFFER : rng()));
		if (kind == 'f')
			p += "mods/x" + std::string(Below(rng, 2) ? "/../../y" : "") + std::string(1, '\0');
		if (Below(rng, 2))
			p += Dump(RandomJson(rng, 0));
		else
			p += RandomBytesOf(rng, Below(rng, kind == 'm' || kind == 'f' ? 5000 : 80));
		break;
	}
	case 3: case 4: case 5: { // the game's lockstep packets
		const char kind = LOCKSTEP_KINDS[Below(rng, sizeof(LOCKSTEP_KINDS) - 1)];
		p = Head(Below(rng, 4) ? CLI_LOCKSTEP : SRV_LOCKSTEP, kind);
		if (kind == 'T' || kind == 'K') {
			for (size_t i = 1 + Below(rng, 3); i > 0; i--) {
				const uint32_t step = Below(rng, 4) ? f.step++ : (uint32_t)rng();
				p += Turn(step, Below(rng, 3) ? 0 : Below(rng, 300));
			}
		}
		else if (kind == 'B' || kind == 'F')
			p += Below(rng, 2) ? Dump(RandomJson(rng, 0)) : std::string("{\"you\": 1}");
		else
			p += RandomBytesOf(rng, Below(rng, 40));
		break;
	}
	case 6: // the map's state, a chat line
		p = Below(rng, 2) ? std::string(1, (char)SRV_MAP_STATE) + std::string(1, (char)Below(rng, 5)) : std::string(1, (char)SRV_TEST) + RandomBytesOf(rng, Below(rng, 300));
		break;
	default: // a hello or registration of random JSON
		p = Below(rng, 2) ? Head(TO_RELAY, 'v') + Dump(RandomJson(rng, 0)) : Head(TO_RELAY, 'g') + std::string(PROOF_BYTES, '\0') + Dump(RandomJson(rng, 0));
		break;
	}
	// changed: a byte, cut short, more after
	switch (Below(rng, 6)) {
	case 0: if (!p.empty()) p[Below(rng, p.size())] = (char)rng(); break;
	case 1: p.resize(Below(rng, p.size() + 1)); break;
	case 2: p += RandomBytesOf(rng, Below(rng, 16)); break;
	}
	return p;
}

// connects and says hello as its role, without waiting for the answer
void FuzzJoin(Rng& rng, Fuzzer& f, const std::vector<std::string>& games)
{
	f.c = Client();
	f.c.peer = enet_host_connect(g_host, &g_relay, 2, 0);
	if (!f.c.peer)
		return;
	g_clients[f.c.peer] = &f.c;
	f.step = 0;
	for (int i = 0; i < 100 && !f.c.connected && !f.c.gone; i++)
		Pump(5);
	if (f.role == Fuzzer::HOST)
		Send(f.c, Head(TO_RELAY, 'o') + PROTOCOL);
	else if (f.role == Fuzzer::SPECTATOR && !games.empty()) {
		nlohmann::json j;
		j["game"] = games[Below(rng, games.size())];
		j["protocol"] = PROTOCOL;
		j["name"] = "Fuzz";
		Send(f.c, Head(TO_RELAY, 'v') + j.dump());
	}
}

// what the relay sent: a host answers its challenge and starts, a spectator answers its own
void FuzzRead(Rng& rng, Fuzzer& f, std::vector<std::string>& games)
{
	while (!f.c.got.empty()) {
		const std::string d = std::move(f.c.got.front());
		f.c.got.pop_front();
		if (f.role == Fuzzer::HOST && Kind(TO_GUEST, 'c')(d)) {
			nlohmann::json j = Below(rng, 4) ? nlohmann::json::object() : RandomJson(rng, 1);
			if (!j.is_object())
				j = nlohmann::json::object();
			j.erase("salt");
			j.erase("verifier");
			Send(f.c, Head(TO_RELAY, 'g') + std::string(PROOF_BYTES, '\0') + Dump(j));
		}
		else if (f.role == Fuzzer::HOST && Kind(TO_GUEST, 'w')(d)) {
			const nlohmann::json w = nlohmann::json::parse(d.substr(2), nullptr, false);
			if (w.is_object() && w.contains("game") && w["game"].is_string())
				games.push_back(w["game"].get<std::string>());
			MapOffer(f.c);
			Start(f.c);
		}
		else if (f.role == Fuzzer::SPECTATOR && Kind(TO_GUEST, 'c')(d))
			Send(f.c, Head(TO_RELAY, 'p') + std::string(PROOF_BYTES, '\0'));
		else if (f.role == Fuzzer::SPECTATOR && Kind(TO_GUEST, 'w')(d))
			WantMap(f.c);
	}
}

std::string Fuzz()
{
	const char* seedText = getenv("WKB_FUZZ_SEED");
	const char* secondsText = getenv("WKB_FUZZ_SECONDS");
	const uint64_t seed = seedText ? strtoull(seedText, nullptr, 10) : Ms();
	const int seconds = secondsText && atoi(secondsText) > 0 ? atoi(secondsText) : 20;
	printf("PROBE fuzz: seed %llu, %d s (WKB_FUZZ_SEED, WKB_FUZZ_SECONDS)\n", (unsigned long long)seed, seconds);
	Rng rng(seed);
	std::vector<std::unique_ptr<Fuzzer>> fuzzers;
	std::vector<std::string> games;
	for (int i = 0; i < 30; i++) {
		fuzzers.push_back(std::make_unique<Fuzzer>());
		fuzzers.back()->role = i < 6 ? Fuzzer::HOST : i < 24 ? Fuzzer::SPECTATOR : Fuzzer::STRANGER;
	}
	for (auto& f : fuzzers)
		FuzzJoin(rng, *f, games);
	size_t sent = 0, rejoined = 0;
	const uint64_t until = Ms() + (uint64_t)seconds * 1000;
	while (Ms() < until) {
		for (auto& f : fuzzers) {
			FuzzRead(rng, *f, games);
			if (f->c.gone || !f->c.peer || Below(rng, 2000) == 0) {
				// (gone, or leaves now and then: in a different role)
				Leave(f->c);
				f->role = (decltype(f->role))Below(rng, 3);
				FuzzJoin(rng, *f, games);
				rejoined++;
				continue;
			}
			if (Below(rng, 4) == 0) {
				Send(f->c, FuzzPacket(rng, *f));
				sent++;
			}
		}
		if (games.size() > 64)
			games.erase(games.begin(), games.begin() + 32);
		Pump(1);
	}
	for (auto& f : fuzzers)
		Leave(f->c);
	printf("PROBE fuzz: %zu packets, %zu games, %zu came back in another role\n", sent, games.size(), rejoined);
	Pump(1000);
	// the relay after it: a new host's game, watched
	Client host, spectator;
	const std::string id = Register(host, nlohmann::json::object());
	if (id.empty())
		return "a host was not let in after the fuzz";
	Start(host);
	for (uint32_t step = 0; step < 10; step++)
		Send(host, Head(CLI_LOCKSTEP, 'T') + Turn(step, step % 3 ? 0 : 20));
	const std::string w = Watch(spectator, id);
	size_t count = 0;
	std::string why;
	const bool turns = !w.empty() && !IsRefusal(w) && ReadTurns(spectator, 9, count, why);
	Leave(spectator);
	Leave(host);
	if (w.empty() || IsRefusal(w))
		return "a spectator was not let in after the fuzz" + (IsRefusal(w) ? ": " + RefusalText(w) : std::string());
	return turns ? std::string() : "the spectator's turns after the fuzz: " + why;
}

// ---- soak: many games at once, by hand (not a check: minutes long)
//   wkbai-relay-probe <port> soak <games> <spectators a game> <seconds>
// A relay with no key and connectionsPerAddress, maxSpectators high enough. Each host sends a turn
// every 20 ms (now and then one with a command); its spectators come at different times, one a
// game leaves and comes back every 10 s, and each checks it has every turn from the start, in
// order. Prints a line every 10 s and the result; the exit code is the spectators that failed.

// (each spectator joins step by step as the loop goes round: one that waited for its answers
// held every host's turns back, and the hosts' bursts after it were what failed)
struct Watcher {
	Client c;
	size_t game = 0;
	uint32_t next = 0;
	enum { WAITING, CONNECTING, HELLO, PROOF, WATCHING } state = WAITING;
	bool started = false, failed = false;
	uint64_t joinAt = 0, since = 0;
	std::string why;
};

void JoinStart(Watcher& w, const std::string& game)
{
	w.c.peer = enet_host_connect(g_host, &g_relay, 2, 0);
	if (!w.c.peer) {
		w.failed = true;
		w.why = "no connection";
		return;
	}
	g_clients[w.c.peer] = &w.c;
	w.state = Watcher::CONNECTING;
	w.since = Ms();
	(void)game;
}

void ReadWatcher(Watcher& w, const std::string& game)
{
	if (w.failed || w.state == Watcher::WAITING)
		return;
	if (w.state != Watcher::WATCHING && Ms() - w.since > 15000) {
		w.failed = true;
		w.why = "not let in within 15 s";
		return;
	}
	if (w.state == Watcher::CONNECTING) {
		if (!w.c.connected)
			return;
		nlohmann::json j;
		j["game"] = game;
		j["protocol"] = PROTOCOL;
		j["name"] = "Soak";
		Send(w.c, Head(TO_RELAY, 'v') + j.dump());
		w.state = Watcher::HELLO;
	}
	while (!w.c.got.empty()) {
		const std::string d = std::move(w.c.got.front());
		w.c.got.pop_front();
		if (IsRefusal(d)) {
			w.failed = true;
			w.why = "refused: " + RefusalText(d);
			return;
		}
		if (w.state == Watcher::HELLO && Kind(TO_GUEST, 'c')(d)) {
			Send(w.c, Head(TO_RELAY, 'p') + std::string(PROOF_BYTES, '\0'));
			w.state = Watcher::PROOF;
		}
		else if (w.state == Watcher::PROOF && Kind(TO_GUEST, 'w')(d))
			w.state = Watcher::WATCHING;
		else if (Kind(CLI_LOCKSTEP, 'B')(d))
			w.started = true;
		else if ((Kind(CLI_LOCKSTEP, 'K')(d) || Kind(CLI_LOCKSTEP, 'T')(d)) && !w.failed) {
			size_t at = 2, length = 0;
			uint32_t step = 0;
			while (at < d.size() && TurnAt(d, at, step, length)) {
				if (!w.started || step != w.next) {
					w.failed = true;
					w.why = "step " + std::to_string(step) + " where " + std::to_string(w.next) + " was due";
					return;
				}
				w.next++;
				at += length;
			}
		}
	}
}

int Soak(size_t games, size_t perGame, int seconds)
{
	std::vector<Client> hosts(games);
	std::vector<std::string> ids(games);
	std::vector<uint32_t> sent(games, 0);
	for (size_t i = 0; i < games; i++) {
		nlohmann::json j;
		j["maxSpectators"] = perGame;
		ids[i] = Register(hosts[i], j);
		if (ids[i].empty()) {
			printf("SOAK host %zu was not registered\n", i);
			return 1;
		}
		Start(hosts[i]);
	}
	const uint64_t start = Ms();
	std::vector<Watcher> watchers(games * perGame);
	for (size_t i = 0; i < watchers.size(); i++) {
		watchers[i].game = i % games;
		// (half at once, the rest over the first half of the run)
		watchers[i].joinAt = start + (i % 2 ? (uint64_t)(i * (seconds * 500ull) / watchers.size()) : 0);
	}
	uint64_t reportAt = start + 10000, churnAt = start + 10000;
	size_t churned = 0, rejoined = 0;
	for (;;) {
		const uint64_t now = Ms();
		if (now - start >= (uint64_t)seconds * 1000)
			break;
		// each host: its turns due by now
		for (size_t g = 0; g < games; g++)
			while (sent[g] < (uint32_t)((now - start) / 20)) {
				Send(hosts[g], Head(CLI_LOCKSTEP, 'T') + Turn(sent[g], sent[g] % 50 == 0 ? 30 : 0));
				sent[g]++;
			}
		for (Watcher& w : watchers) {
			if (w.state == Watcher::WAITING && !w.failed && now >= w.joinAt)
				JoinStart(w, ids[w.game]);
			ReadWatcher(w, ids[w.game]);
		}
		// one spectator a game leaves and comes back
		if (now >= churnAt) {
			churnAt += 10000;
			for (size_t g = 0; g < games; g++) {
				Watcher& w = watchers[g + games * (churned % perGame)];
				if (w.state != Watcher::WATCHING || w.failed)
					continue;
				Leave(w.c);
				w = Watcher();
				w.game = g;
				JoinStart(w, ids[g]);
				rejoined++;
			}
			churned++;
		}
		if (now >= reportAt) {
			reportAt += 10000;
			size_t ok = 0, bad = 0;
			for (const Watcher& w : watchers)
				(w.failed ? bad : ok) += w.failed || w.state == Watcher::WATCHING;
			printf("SOAK %llu s: %zu games at step %u, %zu spectators watching, %zu failed, %zu came back\n", (unsigned long long)((now - start) / 1000), games,
				sent[0], ok, bad, rejoined);
		}
		Pump(2);
	}
	// the last turns: 5 s to come
	const uint64_t until = Ms() + 5000;
	while (Ms() < until) {
		Pump(5);
		for (Watcher& w : watchers)
			ReadWatcher(w, ids[w.game]);
	}
	int failed = 0;
	for (const Watcher& w : watchers) {
		const uint32_t due = sent[w.game];
		if (!w.failed && w.next != due) {
			printf("SOAK a spectator of game %zu has %u of %u turns\n", w.game, w.next, due);
			failed++;
		}
		else if (w.failed) {
			printf("SOAK a spectator of game %zu failed: %s\n", w.game, w.why.c_str());
			failed++;
		}
	}
	printf("SOAK %zu games, %zu spectators, %d s, %u turns a game, %zu came back: %s\n", games, watchers.size(), seconds, sent[0], rejoined,
		failed ? (std::to_string(failed) + " spectators FAILED").c_str() : "ok");
	return failed;
}

} // namespace

int main(int argc, char** argv)
{
	setvbuf(stdout, nullptr, _IONBF, 0);
	if (argc < 3) {
		fprintf(stderr, "wkbai-relay-probe <port> <check>... (badhello maplate maptoolarge modsonce limits logname turns gametoolarge deepjson lognet tinyextras offerkept mapagain full idinuse chatflood badmods stopped restart rematchproof chatutf8 largepacket logflood logbudget fuzz gamesperaddress peersperaddress totalmemory)\n");
		return 100;
	}
	if (enet_initialize() != 0 || !CryptoInit()) {
		fprintf(stderr, "wkbai-relay-probe: ENet or libsodium can't start\n");
		return 100;
	}
	const bool soak = std::string(argv[2]) == "soak";
	g_host = enet_host_create(nullptr, soak ? 4000 : 64, 2, 0, 0);
	if (soak) {
		// (one socket for all its hosts and spectators: ENet's 256 kB overflowed)
		enet_socket_set_option(g_host->socket, ENET_SOCKOPT_RCVBUF, 8 << 20);
		enet_socket_set_option(g_host->socket, ENET_SOCKOPT_SNDBUF, 8 << 20);
	}
	enet_address_set_host(&g_relay, "127.0.0.1");
	g_relay.port = (enet_uint16)atoi(argv[1]);
	if (soak) {
		if (argc < 6 || atoi(argv[3]) < 1 || atoi(argv[4]) < 1 || atoi(argv[5]) < 1) {
			fprintf(stderr, "wkbai-relay-probe <port> soak <games> <spectators a game> <seconds>\n");
			return 100;
		}
		const int failed = Soak((size_t)atoi(argv[3]), (size_t)atoi(argv[4]), atoi(argv[5]));
		enet_host_destroy(g_host);
		enet_deinitialize();
		return failed;
	}
	static const std::map<std::string, std::string (*)()> CHECKS = {
		{ "badhello", BadHello }, { "maplate", MapLate }, { "maptoolarge", MapTooLarge }, { "modsonce", ModsOnce },
		{ "limits", Limits }, { "logname", LogName }, { "turns", TurnsKept }, { "gametoolarge", GameTooLarge },
		{ "deepjson", DeepJson }, { "lognet", LogNet }, { "tinyextras", TinyExtras }, { "offerkept", OfferKept }, { "mapagain", MapAgain }, { "full", Full },
		{ "idinuse", IdInUse }, { "chatflood", ChatFlood }, { "badmods", BadMods }, { "stopped", Stopped }, { "restart", Restart }, { "rematchproof", RematchProof }, { "chatutf8", ChatUtf8 },
		{ "fuzz", Fuzz }, { "gamesperaddress", GamesPerAddress }, { "totalmemory", TotalMemory }, { "largepacket", LargePacket }, { "logflood", LogFlood }, { "logbudget", LogBudget },
		{ "peersperaddress", PeersPerAddress },
	};
	int failed = 0;
	for (int i = 2; i < argc; i++) {
		const auto it = CHECKS.find(argv[i]);
		std::string why;
		try {
			why = it == CHECKS.end() ? std::string("no such check") : it->second();
		}
		catch (const std::exception& e) {
			why = std::string("the probe threw: ") + e.what();
		}
		printf("PROBE %s: %s\n", argv[i], why.empty() ? "ok" : ("FAILED " + why).c_str());
		failed += !why.empty();
	}
	enet_host_destroy(g_host);
	enet_deinitialize();
	return failed;
}
