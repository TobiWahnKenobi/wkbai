// wkbai-relay-probe: tests of the spectator relay's protocol, without the game
// Licensed under the GNU General Public License 3
//
// A host and spectators as small ENet clients, each check what the relay does with what a
// changed or broken client might send (docs/engine/spectator-relay.md, "Security"). Run by
// tests/test_spectator_relay.py (test_protocol) against relays it starts:
//   wkbai-relay-probe <port> <check>...    a relay with no key, connectionsPerAddress 64, maxMapMB 1,
//                                          maxModMB 1, maxGameMB 2
//   wkbai-relay-probe <port> full          a relay with no key and maxGames 1
// Each check prints "PROBE <check>: ok" or "PROBE <check>: FAILED <why>"; the exit code is the
// number that failed.

#include "RelayProtocol.h"
#include <enet/enet.h>
#include <nlohmann/json.hpp>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <functional>
#include <map>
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
};
std::map<ENetPeer*, Client*> g_clients;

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

bool Connect(Client& c)
{
	c.peer = enet_host_connect(g_host, &g_relay, 2, 0);
	if (!c.peer)
		return false;
	g_clients[c.peer] = &c;
	for (int i = 0; i < 300 && !c.connected; i++)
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

// the game's start ('B') and turns from a host (each turn: its step, its commands)
void Start(Client& host)
{
	Send(host, Head(CLI_LOCKSTEP, 'B') + "{\"you\": 1, \"fingerprint\": \"simStepMs=20\"}");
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
	const bool ok = ReadTurns(s, TURNS - 1, count, why);
	Leave(s);
	Leave(host);
	if (!ok)
		return why;
	return count == TURNS ? std::string() : "the spectator got " + std::to_string(count) + " of " + std::to_string(TURNS) + " turns";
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

} // namespace

int main(int argc, char** argv)
{
	setvbuf(stdout, nullptr, _IONBF, 0);
	if (argc < 3) {
		fprintf(stderr, "wkbai-relay-probe <port> <check>... (badhello maplate maptoolarge modsonce limits logname turns gametoolarge deepjson lognet tinyextras offerkept full)\n");
		return 100;
	}
	if (enet_initialize() != 0) {
		fprintf(stderr, "wkbai-relay-probe: ENet can't start\n");
		return 100;
	}
	g_host = enet_host_create(nullptr, 64, 2, 0, 0);
	enet_address_set_host(&g_relay, "127.0.0.1");
	g_relay.port = (enet_uint16)atoi(argv[1]);
	static const std::map<std::string, std::string (*)()> CHECKS = {
		{ "badhello", BadHello }, { "maplate", MapLate }, { "maptoolarge", MapTooLarge }, { "modsonce", ModsOnce },
		{ "limits", Limits }, { "logname", LogName }, { "turns", TurnsKept }, { "gametoolarge", GameTooLarge },
		{ "deepjson", DeepJson }, { "lognet", LogNet }, { "tinyextras", TinyExtras }, { "offerkept", OfferKept }, { "full", Full },
	};
	int failed = 0;
	for (int i = 2; i < argc; i++) {
		const auto it = CHECKS.find(argv[i]);
		const std::string why = it == CHECKS.end() ? std::string("no such check") : it->second();
		printf("PROBE %s: %s\n", argv[i], why.empty() ? "ok" : ("FAILED " + why).c_str());
		failed += !why.empty();
	}
	enet_host_destroy(g_host);
	enet_deinitialize();
	return failed;
}
