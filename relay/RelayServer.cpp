// wkbai-relay - the spectator relay: a headless program of its own (Windows, Linux, macOS). It
// runs no game and needs none of the game's files: it keeps the packets the hosts send it and
// passes them on to the spectators (RelayProtocol.h, docs/engine/spectator-relay.md).
// Licensed under the GNU General Public License 3
//
// wkbai-relay [--config relay.json] [--port 1235] [--bind 0.0.0.0] [--key <text>] [--snapshot-age <s>]
//   [--host-return <s>]
// relay.json: { "port": 1235, "bind": "", "key": "", "maxGames": 50, "maxSpectators": 1000,
//   "maxSpectatorsPerGame": 200, "connectionsPerAddress": 4, "maxMapMB": 256, "maxModMB": 256,
//   "maxGameMB": 256, "maxTotalMB": 4096, "snapshotAgeSeconds": 300, "hostReturnSeconds": 60,
//   "logLinesPerMinute": 30 }
// An empty key takes every host (a LAN or a private relay). Without --config it reads relay.json
// from the folder it was started in, or else from its own folder (a service, a double-click).

#ifndef NOMINMAX
#define NOMINMAX // (enet.h brings windows.h on Windows)
#endif
#include "RelayProtocol.h"
#include <enet/enet.h>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include <csignal>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <iterator>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
#if !defined(_WIN32)
#include <sys/socket.h>
#endif

#if WKBAI_RELAY_BUILDINFO
#include "buildinfo.h"
#else
#define WKBAI_COMMIT "unknown"
#define WKBAI_MODIFIED 0
#endif

using namespace Relay;

namespace {

// which relay this is: "wkbai-relay 78828e4b1c2d (modified), protocol wkbai-relay-1"
std::string Version()
{
	return std::string("wkbai-relay ") + WKBAI_COMMIT + (WKBAI_MODIFIED ? " (modified)" : "") + ", protocol " + PROTOCOL;
}

volatile std::sig_atomic_t g_quit = 0;
void OnSignal(int) { g_quit = 1; }

#if defined(_WIN32)
// The console's other ways to end a program (Ctrl+C is SIGINT's): Ctrl+Break, its window closed,
// the user logging off, Windows shutting down. Windows ends the program once this returns (and a
// closed window's within 5 s), so this waits until run() has told the spectators the relay is
// shutting down and let them go; before, they learned it only from a time-out, a minute later.
volatile std::sig_atomic_t g_stopped = 0;
BOOL WINAPI OnConsole(DWORD type)
{
	if (type == CTRL_C_EVENT)
		return FALSE;
	g_quit = 1;
	if (type != CTRL_BREAK_EVENT)
		for (int i = 0; i < 90 && !g_stopped; i++)
			Sleep(50);
	return TRUE;
}
#endif

uint64_t Now()
{
	using namespace std::chrono;
	return (uint64_t)duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

std::string Stamp()
{
	char text[32];
	const std::time_t t = std::time(nullptr);
	std::tm local{};
#ifdef _WIN32
	localtime_s(&local, &t);
#else
	localtime_r(&t, &local);
#endif
	std::strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", &local);
	return text;
}

#define LOG(...) do { printf("%s ", Stamp().c_str()); printf(__VA_ARGS__); printf("\n"); fflush(stdout); } while (0)
// a line of what one connection did: logLinesPerMinute an address at most (mayLog)
#define LOG_OF(ip, ...) do { if (mayLog(ip)) LOG(__VA_ARGS__); } while (0)
// a line of what a game or its host did: as many again for the games of one address
#define LOG_GAME(g, ...) do { if (mayLog((g).hostIp, true)) LOG(__VA_ARGS__); } while (0)

std::string AddressText(const ENetAddress& a)
{
	char ip[64] = "?";
	enet_address_get_host_ip(&a, ip, sizeof(ip));
	return std::string(ip) + ":" + std::to_string(a.port);
}

struct Config {
	uint16_t port = DEFAULT_PORT;
	std::string bind;
	std::string key;
	size_t maxGames = 50, maxSpectators = 1000, maxSpectatorsPerGame = 200, connectionsPerAddress = 4;
	uint64_t maxMapBytes = 256ull << 20, maxModBytes = 256ull << 20;
	// what the relay keeps of a game besides its map and mods: the turns since its base and what
	// it holds for the delay (a game that sends more ends; a real one is a few MB an hour)
	uint64_t maxGameBytes = 256ull << 20;
	// all the games keep together (maps, mods, play): at 7/8 of it no new game; past it a map or
	// mods not kept, a game's play ends (each game's limits alone were 38 GB at 50 games)
	uint64_t maxTotalBytes = 4096ull << 20;
	uint32_t logLinesPerMinute = 30;
	// a spectator who comes when the base is more turns old than this asks the host for a fresh
	// snapshot (the host makes one at most every relaySnapshotEvery minutes)
	uint32_t snapshotAgeSeconds = 300;
	// a host whose connection dropped (it didn't end the game, 'x') may take its game back this
	// long (its spectators wait); then the game ends
	uint32_t hostReturnSeconds = 60;
};

// A packet the relay keeps to send to many (the map's parts, the host's mods, the base, what goes
// to every spectator): one ENet packet, its bytes once however many spectators it is queued for.
// ENet counts who holds a packet and frees it at none (as enet_host_broadcast shares one); the
// relay holds one count of its own while it keeps it. (A copy each: 200 spectators who asked for
// a 256 MB map were 51 GB.)
class Shared {
	ENetPacket* p = nullptr;
public:
	Shared() = default;
	explicit Shared(const std::string& data)
	{
		if (!data.empty() && (p = enet_packet_create(data.data(), data.size(), ENET_PACKET_FLAG_RELIABLE)))
			p->referenceCount++;
	}
	Shared(const Shared& o) : p(o.p) { if (p) p->referenceCount++; }
	Shared& operator=(Shared o) { std::swap(p, o.p); return *this; }
	~Shared() { if (p && --p->referenceCount == 0) enet_packet_destroy(p); }
	ENetPacket* packet() const { return p; }
	size_t size() const { return p ? p->dataLength : 0; }
	bool empty() const { return !p; }
};

// What a packet the relay keeps counts against its limit (maxMapMB, maxModMB): at least KEPT_MIN.
// Each costs an ENet packet and a place in a list, and each is sent to each spectator who wants
// it (an ENet command each): a host that sent millions of 1-byte map parts or mod files, each
// counted as its byte, took the relay gigabytes, and each spectator who joined queued millions.
// (The game sends a map as parts of 48 kB, a part more for each smaller file, and few extras;
// the 4 kB minimum only limits a map or mod of very many tiny files: 65536 at the 256 MB default.)
constexpr uint64_t KEPT_MIN = 4096;
uint64_t Kept(size_t bytes) { return std::max<uint64_t>(bytes, KEPT_MIN); }
// what a packet held for the delay costs beside its bytes (its place in the deque, its string)
constexpr uint64_t HELD_OVERHEAD = 64;

// The turns since a game's base, in step order: their bytes one after another, and each one's
// step and where it begins. (A string each in a std::map was about 90 bytes for a turn of 6, and
// the relay keeps every turn of a game that makes no snapshot: 16 MB an hour of a game.)
class Turns {
	std::string bytes;
	std::vector<std::pair<uint32_t, uint32_t>> at; // (step, where its bytes begin: maxGameMB < 4 GB)
	std::vector<Shared> batches; // (catchUp's full 'K' packets: the first batchedTurns turns)
	size_t batchedTurns = 0, batchBytes = 0;
	void dropBatches()
	{
		std::vector<Shared>().swap(batches);
		batchedTurns = batchBytes = 0;
	}
public:
	// a turn after the last one kept (the host sends them in step order; one sent again is kept
	// once; none past 4 GB, though maxGameMB ends the game long before)
	void add(uint32_t step, const char* data, size_t length)
	{
		if ((!at.empty() && step <= at.back().first) || bytes.size() + length > UINT32_MAX)
			return;
		at.emplace_back(step, (uint32_t)bytes.size());
		bytes.append(data, length);
	}
	// those before step let go
	void dropBefore(uint32_t step)
	{
		const auto first = std::lower_bound(at.begin(), at.end(), step, [](const auto& a, uint32_t s) { return a.first < s; });
		if (first == at.begin())
			return;
		const uint32_t from = first == at.end() ? (uint32_t)bytes.size() : first->second;
		bytes.erase(0, from);
		at.erase(at.begin(), first);
		dropBatches();
		for (auto& a : at)
			a.second -= from;
		bytes.shrink_to_fit();
		at.shrink_to_fit();
	}
	void clear()
	{
		dropBatches();
		std::string().swap(bytes);
		std::vector<std::pair<uint32_t, uint32_t>>().swap(at);
	}
	size_t size() const { return at.size(); }
	// the turns (what maxGameMB counts), and with the batches made of them for spectators (what
	// the relay holds: at most twice that). The batches aren't counted against the limit: they
	// are the same turns again, and the first spectator who came to a long game doubled the count
	// and ended the game for all
	size_t turnBytes() const { return bytes.size() + at.size() * sizeof(at[0]); }
	size_t byteSize() const { return turnBytes() + batchBytes; }
	// The turns for a spectator who comes, as 'K' packets of up to 60000 bytes: the full ones are
	// kept and shared by all who come after (one ENet packet each, as the map's parts are), the
	// last one is made for each. (A copy each: 200 spectators who came to a long game, the relay
	// still sending them, held 200 copies of all its turns.) send(const Shared&); the turns sent.
	template <class F> size_t catchUp(F send)
	{
		std::string batch = Head(CLI_LOCKSTEP, 'K');
		for (size_t i = batchedTurns; i < at.size(); i++) {
			const size_t length = (i + 1 < at.size() ? at[i + 1].second : bytes.size()) - at[i].second;
			if (batch.size() + length > 60000 && batch.size() > 2) {
				batches.emplace_back(batch);
				batchBytes += batch.size();
				batchedTurns = i;
				batch = Head(CLI_LOCKSTEP, 'K');
			}
			batch.append(bytes.data() + at[i].second, length);
		}
		for (const Shared& b : batches)
			send(b);
		if (batch.size() > 2)
			send(Shared(batch));
		return at.size();
	}
};

struct Game;

struct Conn {
	ENetPeer* peer = nullptr;
	uint32_t ip = 0;
	std::string address;
	enum Role { NEW, HOST_CHALLENGED, HOST, SPEC_CHALLENGED, SPEC } role = NEW;
	std::string nonce;
	std::string gameId;
	// a spectator asked for its password: of which game (Game::serial; one with the same id
	// that came after it, a rematch, is not the one it was asked for)
	uint64_t challenged = 0;
	std::string name;
	uint64_t since = 0;
	// a spectator: waiting for the map, sent the map (once: each copy is up to maxMapMB queued in
	// ENet), streaming (it has had the start and gets the turns)
	bool mapWait = false, mapSent = false, streaming = false;
	// ... waiting for the host's mods: asked for (modsWanted), sent, mounted ('k')
	bool modWait = false, modsAsked = false, modsSent = false;
	std::vector<uint32_t> modsWanted;
	std::deque<uint64_t> chatTimes;
	// refused (refuse()): heard no more, let go at dropAt
	bool refused = false;
	uint64_t dropAt = 0;
	// told "too many lines" in this chat window (once a window, not once a line)
	bool chatWarned = false;
	// a host's connection beyond connectionsPerAddress: only its game's host coming back is let in
	bool overLimit = false;
	// What goes to this connection, in order, handed to ENet as it takes it (RelayServer::pump):
	// ENet queues all it is given, a command for each 1.4 kB fragment and each connection, so the
	// map, mods and turns sent at once to 200 spectators were GBs of ENet's queue, and a spectator
	// that acknowledged slowly made it grow with whatever it was sent. Here each packet is shared
	// (a place in this queue each); ENet has at most SEND_AHEAD of it at a time.
	std::deque<Shared> queue;
	uint64_t queued = 0; // (each packet at least KEPT_MIN: Kept())
	// let go once all queued went out (close()), or at closeAt whatever is left
	bool closing = false;
	uint64_t closeAt = 0;
	void send(const std::string& data) { send(Shared(data)); }
	void send(const Shared& data)
	{
		if (!peer || data.empty() || closing)
			return;
		queue.push_back(data);
		queued += Kept(data.size());
	}
	void close(uint64_t now)
	{
		if (closing)
			return;
		closing = true;
		closeAt = now + 60000;
	}
};

struct Game {
	std::string id;
	uint64_t serial = 0; // (each game its own, from 1)
	Conn* host = nullptr;
	bool hostGone = false;
	// the host's public key (its registration's "hostKey"): only it may take the game back
	std::string hostKey;
	// the host ended the game ('x'); its connection dropped instead: it may come back until then
	bool hostEnded = false;
	uint64_t awayUntil = 0;
	// the host took the game back: the spectators wait for its new start
	bool awaitNewBase = false;
	nlohmann::json listing;
	uint64_t listingLoggedAt = 0; // (a host's listing changes logged every 5 s at most)
	std::string net, salt, verifier;
	size_t maxSpectators = 4;
	uint32_t delay = 0;
	// the address that registered it (or took it back): its games, still here, count against it
	uint32_t hostIp = 0;
	// from the host, held until their time (RELAY 'Q' at the end)
	std::deque<std::pair<uint64_t, std::string>> held;
	uint64_t heldBytes = 0;
	uint32_t nextHold = 0;
	// what every spectator gets first (at most maxModBytes kept), the map's parts (at most
	// maxMapBytes: a map larger is not kept, and a spectator who wants it is told so)
	std::vector<Shared> extras, mapParts;
	Shared mapOffer; // (the map's offer, the last 'e' a spectator gets)
	// the host took the game back: its next offer may be the same (mapAgain); the parts it sends
	// again that the relay has (mapSkip)
	bool mapAgain = false;
	size_t mapSkip = 0;
	uint64_t extrasBytes = 0, mapBytes = 0; // (each packet at least KEPT_MIN: Kept())
	bool hasMap = false, mapTooLarge = false;
	bool mapNoRoom = false; // (not kept: the relay's maxTotalMB, not the map's size)
	// the host's logic mods (modPolicy 1): the list, each one's files ('f' bodies), all there
	nlohmann::json mods;
	bool hasMods = false, modsComplete = false;
	std::map<uint32_t, std::vector<Shared>> modFiles; // (each as it goes to a spectator, RELAY 'f')
	uint64_t modBytes = 0; // (with extrasBytes at most maxModMB)
	bool modsFull = false;
	// the base: a save game's file (or a snapshot's), the start ('B'), its step; the turns since
	std::string pendingFile;
	Shared baseFile, baseBegin;
	Shared stopped; // (the host's 'D': its game stopped)
	bool haveBase = false, snapshotBase = false;
	uint32_t baseStep = 0, baseYou = 0, stepMs = 20;
	Turns turns;
	bool snapshots = true;
	uint64_t askedAt = 0;
	std::set<Conn*> spectators;
	uint32_t reportedCount = UINT32_MAX;
	uint64_t keepAliveAt = 0;
	uint32_t lastTurn = 0;
	uint64_t endAt = 0; // (the host gone, all played out: when the spectators are told)
	std::string endReason = "the game's host left";

	// what maxGameMB counts: the turns since the base and what is held
	uint64_t stream() const { return heldBytes + turns.turnBytes(); }
	// all the game keeps (the map, the mods, the base besides)
	uint64_t kept() const
	{
		uint64_t n = heldBytes + turns.byteSize() + baseFile.size() + baseBegin.size() + pendingFile.size() + stopped.size();
		for (const Shared& p : extras)
			n += p.size();
		n += mapOffer.size();
		for (const Shared& p : mapParts)
			n += p.size();
		for (const auto& mod : modFiles)
			for (const Shared& f : mod.second)
				n += f.size();
		return n;
	}
};

// Text someone sent as UTF-8: each byte that doesn't begin a whole, shortest, valid character
// (U+10FFFF at most, no surrogate) as '?'. A chat line's bytes went on to every spectator and
// into the log as they came, and the game's JSON (nlohmann's dump) throws on them.
std::string ValidUtf8(const std::string& text)
{
	std::string out;
	out.reserve(text.size());
	for (size_t i = 0; i < text.size();) {
		const uint8_t b = (uint8_t)text[i];
		size_t more = 0;
		uint32_t cp = 0, least = 0;
		if (b < 0x80) {
			out.push_back((char)b);
			i++;
			continue;
		}
		if ((b & 0xE0) == 0xC0) { more = 1; cp = b & 0x1F; least = 0x80; }
		else if ((b & 0xF0) == 0xE0) { more = 2; cp = b & 0x0F; least = 0x800; }
		else if ((b & 0xF8) == 0xF0) { more = 3; cp = b & 0x07; least = 0x10000; }
		bool whole = more && i + more < text.size();
		for (size_t k = 1; whole && k <= more; k++) {
			const uint8_t c = (uint8_t)text[i + k];
			whole = (c & 0xC0) == 0x80;
			cp = cp << 6 | (c & 0x3F);
		}
		if (whole && cp >= least && cp <= 0x10FFFF && (cp < 0xD800 || cp >= 0xE000)) {
			out.append(text, i, more + 1);
			i += more + 1;
		}
		else {
			out.push_back('?');
			i++;
		}
	}
	return out;
}

// text's first bytes, at most max, ending where a character begins (as the game's cutUtf8)
std::string CutUtf8(const std::string& text, size_t max)
{
	if (text.size() <= max)
		return text;
	size_t end = max;
	while (end > 0 && ((uint8_t)text[end] & 0xC0) == 0x80)
		end--;
	return text.substr(0, end);
}

// Text someone sent, for the log: control characters as '?' (a newline in a spectator's name
// wrote a line of its own into the log, that could pass for the relay's), and valid UTF-8
std::string Printable(std::string text)
{
	for (char& ch : text)
		if ((uint8_t)ch < 0x20 || ch == 0x7f)
			ch = '?';
	return ValidUtf8(text);
}

// JSON from someone else, nested at most MAX_JSON_DEPTH deep, else a discarded value (as
// nlohmann's parse gives for text that isn't JSON). nlohmann writes (dump) and compares JSON by
// recursion: a host's listing nested 100000 deep ([[[[...) ended the relay with a stack overflow
// no try catches. (The game's JSON is a few levels deep.)
constexpr int MAX_JSON_DEPTH = 32;
nlohmann::json ParseJson(const std::string& text)
{
	int depth = 0;
	bool inString = false;
	for (size_t i = 0; i < text.size(); i++) {
		const char ch = text[i];
		if (inString) {
			if (ch == '\\')
				i++;
			else if (ch == '"')
				inString = false;
		}
		else if (ch == '"')
			inString = true;
		else if (ch == '[' || ch == '{') {
			if (++depth > MAX_JSON_DEPTH)
				return nlohmann::json(nlohmann::json::value_t::discarded);
		}
		else if (ch == ']' || ch == '}')
			depth--;
	}
	return nlohmann::json::parse(text, nullptr, false);
}

// a listing for the log: "name (host), map, players/places, running"
std::string ListingText(const nlohmann::json& l)
{
	if (!l.is_object())
		return "?";
	// (each text at most 80 characters: a log line, not the whole listing)
	auto s = [&](const char* key) { const auto it = l.find(key); return it != l.end() && it->is_string() ? Printable(CutUtf8(it->get<std::string>(), 80)) : std::string("?"); };
	auto n = [&](const char* key) { const auto it = l.find(key); return it != l.end() && it->is_number_integer() ? it->get<int>() : 0; };
	const auto running = l.find("running");
	return s("name") + " (" + s("host") + "), " + s("map") + ", " + std::to_string(n("players")) + "/" + std::to_string(n("places")) + " players"
		+ (running != l.end() && running->is_boolean() && running->get<bool>() ? ", running" : "");
}

// The host's listing as the relay keeps it (it goes to each spectator, and into the log): an
// object of at most MAX_LISTING bytes, else the one it had. (Before, its registration's listing
// had no limit, its 'i' one 8 kB.)
constexpr size_t MAX_LISTING = 8192;
nlohmann::json KeptListing(const nlohmann::json& sent, const nlohmann::json& had)
{
	return sent.is_object() && sent.dump().size() < MAX_LISTING ? sent : had;
}

// The host's list of logic mods (RelayModList: an index, a name and a hash each, about 100 bytes)
constexpr size_t MAX_MOD_LIST = 64 * 1024;

// A value of JSON someone sent: its default when missing or of another type (nlohmann's
// j.value() throws then, which ended the relay: a spectator's hello {"game": 5} was enough)
std::string Text(const nlohmann::json& j, const char* key, const std::string& def = std::string())
{
	const auto it = j.find(key);
	return it != j.end() && it->is_string() ? it->get<std::string>() : def;
}

bool Flag(const nlohmann::json& j, const char* key, bool def = false)
{
	const auto it = j.find(key);
	return it != j.end() && it->is_boolean() ? it->get<bool>() : def;
}

// a whole number within lo..hi (one outside: the nearer end), else def
int64_t Number(const nlohmann::json& j, const char* key, int64_t def, int64_t lo, int64_t hi)
{
	const auto it = j.find(key);
	if (it == j.end())
		return def;
	if (it->is_number_unsigned())
		return it->get<uint64_t>() > (uint64_t)hi ? hi : std::max<int64_t>(lo, (int64_t)it->get<uint64_t>());
	if (it->is_number_integer())
		return std::clamp<int64_t>(it->get<int64_t>(), lo, hi);
	return def;
}

struct Failures {
	uint32_t count = 0;
	uint64_t windowStart = 0, lockedUntil = 0;
};

struct RelayServer {
	Config config;
	ENetHost* enet = nullptr;
	std::map<ENetPeer*, std::unique_ptr<Conn>> conns;
	std::map<std::string, std::unique_ptr<Game>> games;
	uint64_t gameSerial = 0;
	// wrong spectator passwords, and wrong relay keys and host signatures, apart: spectators
	// behind a host's address who mistype a password don't lock its host out
	std::map<uint32_t, Failures> failures, hostFailures;
	uint64_t statusAt = 0, pruneAt = 0;
	bool idleReported = false;
	// what ENet counted, taken into 64 bits at each status (its own counters are 32-bit bytes,
	// which wrap after 4 GB; ENet leaves resetting them to the program)
	uint64_t sentBytes = 0, receivedBytes = 0;

	bool start()
	{
		ENetAddress address;
		address.host = ENET_HOST_ANY;
		address.port = config.port;
		if (!config.bind.empty() && enet_address_set_host(&address, config.bind.c_str()) != 0) {
			LOG("RELAY can't use the address %s", config.bind.c_str());
			return false;
		}
		const size_t wanted = config.maxSpectators + config.maxGames + 64;
		const size_t peers = std::min<size_t>(4095, wanted);
		enet = enet_host_create(&address, peers, 2, 0, 0);
		if (!enet) {
#if defined(_WIN32)
			LOG("RELAY can't open port %u (in use?)", (unsigned)config.port);
#else
			if (config.port < 1024)
				LOG("RELAY can't open port %u (in use? A port below 1024 needs root or the CAP_NET_BIND_SERVICE capability)", (unsigned)config.port);
			else
				LOG("RELAY can't open port %u (in use?)", (unsigned)config.port);
#endif
			return false;
		}
		// the socket's buffers 4 MB each (ENet's are 256 kB): one socket carries every host and
		// spectator, and a burst (a map's parts, the turns for spectators who come) overflowed
		// them; a datagram dropped there (ENet counts a send the full buffer refused as sent) is
		// sent again only after a round trip's wait, holding back all behind it. (The system may
		// give less: Linux caps it at net.core.rmem_max / wmem_max.)
		// at most a few connections an address in ENet itself (the relay refuses one past
		// connectionsPerAddress + 1 in its own words; two more for those still on their way
		// out): each may hold up to 64 MB of packets ENet puts together from their parts, and
		// ENet took 4095 from one address
		enet->duplicatePeers = std::min<size_t>(ENET_PROTOCOL_MAXIMUM_PEER_ID, config.connectionsPerAddress + 3);
		enet_socket_set_option(enet->socket, ENET_SOCKOPT_RCVBUF, 4 << 20);
		enet_socket_set_option(enet->socket, ENET_SOCKOPT_SNDBUF, 4 << 20);
		// (what the system gave: ENet's get_option doesn't read these)
		auto bufferSize = [&](int option) {
			int v = 0;
#if defined(_WIN32)
			int length = sizeof(v);
#else
			socklen_t length = sizeof(v);
#endif
			return getsockopt(enet->socket, SOL_SOCKET, option, (char*)&v, &length) == 0 ? v : 0;
		};
		const int rcv = bufferSize(SO_RCVBUF), snd = bufferSize(SO_SNDBUF);
		LOG("RELAY %s", Version().c_str());
#if defined(__linux__)
		const char* const allow = " (sysctl net.core.rmem_max=4194304 net.core.wmem_max=4194304 allows 4 MB)";
#else
		const char* const allow = "";
#endif
		if (rcv < (4 << 20) || snd < (4 << 20))
			LOG("RELAY the system gave the socket %d kB to receive and %d kB to send, not 4 MB: with many spectators some of what it sends is "
				"lost and sent again late%s", rcv / 1024, snd / 1024, allow);
		LOG("RELAY %s on %s:%u, %s, at most %zu games, %zu spectators (%zu a game)", PROTOCOL, config.bind.empty() ? "*" : config.bind.c_str(),
			(unsigned)config.port, config.key.empty() ? "any host may register (no key)" : "hosts need the relay key", config.maxGames,
			config.maxSpectators, std::min(config.maxSpectatorsPerGame, config.maxSpectators));
		LOG("RELAY %zu connections an address, maps up to %llu MB, mods up to %llu MB, %llu MB of a game, %llu MB of all games; a fresh snapshot after %u s, a host may come back within %u s, %u log lines an address a minute",
			config.connectionsPerAddress, (unsigned long long)(config.maxMapBytes >> 20), (unsigned long long)(config.maxModBytes >> 20),
			(unsigned long long)(config.maxGameBytes >> 20), (unsigned long long)(config.maxTotalBytes >> 20), config.snapshotAgeSeconds, config.hostReturnSeconds,
			config.logLinesPerMinute);
		if (wanted > peers)
			LOG("RELAY takes at most 4095 connections in all, so fewer than maxGames + maxSpectators may be in at once");
		if (!config.key.empty() && config.key.size() < 16)
			LOG("RELAY the key is only %zu characters: one that short can be guessed (wkbai-relay --new-key makes a good one)", config.key.size());
		return true;
	}

	size_t spectatorCount() const
	{
		size_t n = 0;
		for (const auto& game : games)
			n += game.second->spectators.size();
		return n;
	}

	// (retrySeconds: a refusal for now, as the relay full; a host tries again that much later)
	// What connections do goes into the log logLinesPerMinute lines an address at most (LOG_OF);
	// the rest is counted, a line an address each minute. (One address that connected, was refused
	// and connected again, or watched and left again and again, wrote a line each time, without end.)
	// Its games' lines (LOG_GAME) are counted apart, so that spectators behind a host's address
	// don't use up its games' (a host that sent its start again and again wrote a line for each
	// packet of a few bytes)
	std::map<std::pair<uint32_t, bool>, uint32_t> logLines; // this minute's lines, by address (true: its games')
	uint64_t logMinuteAt = Now();
	bool mayLog(uint32_t ip, bool games = false) { return ++logLines[{ ip, games }] <= config.logLinesPerMinute; }
	void logMinute(uint64_t now)
	{
		if (now - logMinuteAt < 60000)
			return;
		logMinuteAt = now;
		for (const auto& [whose, lines] : logLines)
			if (lines > config.logLinesPerMinute) {
				ENetAddress a = {};
				a.host = whose.first;
				char text[64] = "?";
				enet_address_get_host_ip(&a, text, sizeof(text));
				LOG("RELAY %s: %u lines more of what its %s did not logged (%u a minute at most: logLinesPerMinute)", text,
					lines - config.logLinesPerMinute, whose.second ? "games" : "connections", config.logLinesPerMinute);
			}
		logLines.clear();
	}

	void refuse(Conn& c, const std::string& reason, uint32_t retrySeconds = 0)
	{
		LOG_OF(c.ip, "RELAY %s refused: %s", c.address.c_str(), reason.c_str());
		// a host is told in the relay's words, a spectator as a host turns a guest away (its lobby
		// shows why); before any hello, both
		// (nothing else it was to get matters now)
		c.queue.clear();
		c.queued = 0;
		if (c.role == Conn::HOST_CHALLENGED || c.role == Conn::NEW) {
			std::string r = Head(TO_GUEST, 'r') + reason + std::string(1, '\0');
			if (retrySeconds)
				PutU32(r, retrySeconds);
			c.send(r);
		}
		if (c.role != Conn::HOST_CHALLENGED) {
			std::string r(1, (char)CLI_JOIN_REFUSED);
			r += ValidUtf8(CutUtf8(reason, 200));
			r.push_back('\0');
			c.send(r);
		}
		// let go in 3 s, not at once: an ENet peer told to disconnect drops the packets it has
		// received and not yet handed on, so a busy game would lose the refusal (it leaves on
		// its own once it has read it)
		c.refused = true;
		c.since = 0;
		c.dropAt = Now() + 3000;
	}

	// a line of text for a spectator not in the game (in its lobby): one packet, to share
	static Shared TellLine(const std::string& text)
	{
		std::string s(1, (char)CLI_TEST);
		s += ValidUtf8(CutUtf8(text, 240));
		s.push_back('\0');
		return Shared(s);
	}
	void tellSpectator(Conn& c, const std::string& text) { c.send(TellLine(text)); }

	// what ENet may have of a connection's queue at a time: 4 of its 64 kB windows (the most it
	// has unacknowledged), so a fast spectator waits for more a round trip in 5
	static constexpr size_t SEND_AHEAD = 256 * 1024;

	// Hands each connection's queue to ENet: once ENet has sent and been acknowledged all it had
	// of it (after a flush, nothing in transit is nothing left in ENet's queue: it sends while the
	// window allows), up to SEND_AHEAD more. all: everything, at once (the relay stopping).
	void pump(bool all = false)
	{
		enet_host_flush(enet);
		const uint64_t now = Now();
		for (auto& conn : conns) {
			Conn& c = *conn.second;
			if (!c.queue.empty() && (all || c.peer->reliableDataInTransit == 0)) {
				size_t n = 0;
				while (!c.queue.empty() && (all || n < SEND_AHEAD)) {
					const Shared& p = c.queue.front();
					enet_peer_send(c.peer, 0, p.packet()); // (refused: no longer connected)
					n += p.size();
					c.queued -= Kept(p.size());
					c.queue.pop_front();
				}
			}
			if (c.closing && c.closeAt && (c.queue.empty() || now >= c.closeAt)) {
				c.closeAt = 0;
				c.queue.clear();
				c.queued = 0;
				enet_peer_disconnect_later(c.peer, 0);
			}
		}
	}

	void run()
	{
		while (!g_quit) {
			ENetEvent ev;
			int got = enet_host_service(enet, &ev, 5);
			// (at most 4096 events before the rest of the relay's work: a flood of packets kept
			// held turns, keep-alives and drops waiting)
			for (int n = 0; got > 0 && n < 4096; n++) {
				handle(ev);
				got = enet_host_service(enet, &ev, 0);
			}
			if (got > 0)
				handle(ev);
			tick();
			pump();
		}
		LOG("RELAY stopping");
		const uint64_t now = Now();
		const Shared stopping(Head(CLI_LOCKSTEP, 'D') + std::string(4, '\0') + "the spectator relay is shutting down");
		for (auto& conn : conns) {
			Conn* c = conn.second.get();
			c->queue.clear();
			c->queued = 0;
			c->closing = false;
			if (c->role == Conn::SPEC && c->streaming)
				c->send(stopping);
			c->close(now);
		}
		pump(true);
		enet_host_flush(enet);
		const uint64_t until = Now() + 2000;
		ENetEvent ev;
		while (Now() < until && enet_host_service(enet, &ev, 50) >= 0)
			if (ev.type == ENET_EVENT_TYPE_RECEIVE)
				enet_packet_destroy(ev.packet);
		enet_host_destroy(enet);
	}

	void handle(ENetEvent& ev)
	{
		switch (ev.type) {
		case ENET_EVENT_TYPE_CONNECT: {
			size_t same = 0;
			for (const auto& conn : conns)
				same += conn.second->ip == ev.peer->address.host;
			auto c = std::make_unique<Conn>();
			c->peer = ev.peer;
			c->ip = ev.peer->address.host;
			c->address = AddressText(ev.peer->address);
			c->since = Now();
			enet_peer_timeout(ev.peer, 32, 20000, 60000);
			Conn& conn = *c;
			conns[ev.peer] = std::move(c);
			// (a game's host coming back may be one more: its old connection may not have
			// dropped yet here, and its spectators may share its address. receive, hostRegister)
			if (same >= config.connectionsPerAddress)
				conn.overLimit = true;
			if (same >= config.connectionsPerAddress + 1) {
				refuse(conn, "Too many connections from this address", 60);
				return;
			}
			break;
		}
		case ENET_EVENT_TYPE_DISCONNECT: {
			auto it = conns.find(ev.peer);
			if (it != conns.end()) {
				gone(*it->second);
				conns.erase(it);
			}
			break;
		}
		case ENET_EVENT_TYPE_RECEIVE: {
			auto it = conns.find(ev.peer);
			if (it != conns.end() && ev.packet->dataLength > 0 && !it->second->refused) {
				// (a packet the relay can't read ends that connection, never the relay)
				try {
					receive(*it->second, std::string((const char*)ev.packet->data, ev.packet->dataLength));
				} catch (const std::exception& e) {
					LOG_OF(it->second->ip, "RELAY %s sent a packet the relay can't read (%s)", it->second->address.c_str(), e.what());
					refuse(*it->second, "Bad request");
				}
			}
			enet_packet_destroy(ev.packet);
			break;
		}
		default:
			break;
		}
	}

	Game* gameOf(const Conn& c)
	{
		auto it = games.find(c.gameId);
		return it == games.end() ? nullptr : it->second.get();
	}

	void gone(Conn& c)
	{
		Game* g = gameOf(c);
		if (!g)
			return;
		if (c.role == Conn::HOST && g->host == &c) {
			g->host = nullptr;
			if (g->hostEnded || g->hostKey.empty()) {
				g->hostGone = true;
				LOG_GAME(*g, "RELAY game %s: the host left (%zu packets still held, %zu spectators)", g->id.c_str(), g->held.size(), g->spectators.size());
			}
			else {
				g->awayUntil = Now() + (uint64_t)config.hostReturnSeconds * 1000;
				LOG_GAME(*g, "RELAY game %s: the host's connection dropped: the game waits %u s for it (%zu spectators)", g->id.c_str(), config.hostReturnSeconds,
					g->spectators.size());
			}
		}
		else if (g->spectators.erase(&c))
			LOG_OF(c.ip, "RELAY game %s: %s (%s) stopped watching, %zu left", g->id.c_str(), c.name.c_str(), c.address.c_str(), g->spectators.size());
	}

	// (host: a wrong relay key or host signature; else a wrong spectator password)
	bool failedRecently(uint32_t ip, bool host)
	{
		const auto& list = host ? hostFailures : failures;
		auto it = list.find(ip);
		return it != list.end() && it->second.lockedUntil > Now();
	}

	void failed(uint32_t ip, bool host)
	{
		Failures& f = (host ? hostFailures : failures)[ip];
		const uint64_t now = Now();
		if (now - f.windowStart > 60000) {
			f.windowStart = now;
			f.count = 0;
		}
		if (++f.count >= 5)
			f.lockedUntil = now + 60000;
	}

	void receive(Conn& c, const std::string& data)
	{
		const uint8_t type = (uint8_t)data[0];
		const char kind = data.size() > 1 ? data[1] : 0;
		if (c.role == Conn::NEW) {
			if (c.overLimit && type == TO_RELAY && kind == 'v') {
				refuse(c, "Too many connections from this address", 60);
				return;
			}
			if (type == TO_RELAY && kind == 'o') {
				if (failedRecently(c.ip, true)) {
					refuse(c, "Too many failed tries: wait a minute", 60);
					return;
				}
				c.role = Conn::HOST_CHALLENGED;
				c.nonce = RandomBytes(NONCE_BYTES);
				c.send(Head(TO_GUEST, 'c') + c.nonce);
			}
			else if (type == TO_RELAY && kind == 'v')
				spectatorHello(c, data.substr(2));
			// (anything else before a hello: the game's own hello and mods, ignored)
			return;
		}
		if (c.role == Conn::HOST_CHALLENGED) {
			if (type == TO_RELAY && kind == 'g')
				hostRegister(c, data);
			return;
		}
		if (c.role == Conn::SPEC_CHALLENGED) {
			if (type == TO_RELAY && kind == 'p')
				spectatorProof(c, data.substr(2));
			return;
		}
		Game* g = gameOf(c);
		if (!g)
			return;
		if (c.role == Conn::HOST)
			fromHost(*g, data);
		else if (c.role == Conn::SPEC)
			fromSpectator(*g, c, data);
	}

	// The host's list of mods as spectators get it: only what their game reads, each of its type
	// (an index, a name, the logic's hash). It was passed on as the host sent it, and an entry
	// not an object, or an index not a number, ended each spectator's game. false: not a list
	static bool KeptMods(const nlohmann::json& in, nlohmann::json& out)
	{
		out = nlohmann::json::object();
		out["customOrder"] = Flag(in, "customOrder");
		nlohmann::json list = nlohmann::json::array();
		for (const nlohmann::json& m : in["list"]) {
			if (!m.is_object() || !m.contains("index") || !m["index"].is_number_unsigned() || m["index"].get<uint64_t>() > INT32_MAX)
				return false;
			nlohmann::json e = nlohmann::json::object();
			e["index"] = m["index"].get<uint64_t>();
			for (const char* key : { "name", "logic" })
				if (m.contains(key)) {
					if (!m[key].is_string())
						return false;
					e[key] = m[key].get<std::string>();
				}
			list.push_back(std::move(e));
		}
		out["list"] = std::move(list);
		return true;
	}

	// About when a game's id is free again, in seconds: its host gone, once it has played out
	// what is held; its host away, when the relay stops waiting for it (then that); its host
	// there, in half a minute (it may end)
	uint32_t IdFreeIn(const Game& g) const
	{
		const uint64_t now = Now();
		uint64_t ms = 30000;
		if (g.hostGone && g.held.empty())
			ms = (g.endAt > now ? g.endAt - now : 0) + 1000;
		else if (g.hostGone) {
			// (the last held to go: held for different times, not in the order they go)
			uint64_t last = now;
			for (const auto& h : g.held)
				last = std::max(last, h.first);
			ms = last - now + 2000;
		}
		else if (!g.host && g.awayUntil)
			ms = (g.awayUntil > now ? g.awayUntil - now : 0) + 1000;
		return (uint32_t)std::clamp<uint64_t>(ms / 1000 + 1, 2, 3600);
	}

	void hostRegister(Conn& c, const std::string& data)
	{
		const std::string proof = data.substr(2, PROOF_BYTES);
		const nlohmann::json j = ParseJson(data.size() > 2 + PROOF_BYTES ? data.substr(2 + PROOF_BYTES) : std::string());
		if (!config.key.empty() && !SameBytes(proof, KeyProof(config.key, c.nonce))) {
			failed(c.ip, true);
			refuse(c, "Wrong relay key");
			return;
		}
		if (!j.is_object()) {
			refuse(c, "Bad registration");
			return;
		}
		std::string id = Text(j, "game");
		if (!id.empty() && !ValidGameId(id)) {
			refuse(c, "Bad game id");
			return;
		}
		if (!id.empty() && games.count(id)) {
			Game& g = *games[id];
			if (hostAgain(c, g, j))
				return;
			// (for now: the id is free once that game is over. A host that keeps its id, the
			// rematch it starts while the last game still plays out its delay here, or the game
			// started again after a crash, with a new key, while the relay waits for the old
			// one, got it then: a refusal for good was the rematch unwatched)
			if (!c.overLimit) {
				refuse(c, "That game id is in use on this relay", IdFreeIn(g));
				return;
			}
		}
		if (c.overLimit) {
			refuse(c, "Too many connections from this address", 60);
			return;
		}
		if (games.size() >= config.maxGames) {
			refuse(c, "The relay is full", 60);
			return;
		}
		// (most of maxTotalMB held: a new game would have no room for its map or its play)
		if (totalKept >= config.maxTotalBytes / 8 * 7) {
			LOG_OF(c.ip, "RELAY %s refused: the relay holds %.1f of %llu MB of all games (maxTotalMB)", c.address.c_str(), totalKept / 1048576.0,
				(unsigned long long)(config.maxTotalBytes >> 20));
			refuse(c, "The relay is full", 60);
			return;
		}
		// (games whose host left, still playing out what is held, count too: a host that
		// registered and left again and again held every place on the relay)
		size_t own = 0;
		uint32_t freeIn = UINT32_MAX;
		for (const auto& game : games)
			if (game.second->hostIp == c.ip) {
				own++;
				freeIn = std::min(freeIn, IdFreeIn(*game.second));
			}
		if (own >= config.connectionsPerAddress) {
			refuse(c, "Too many games from this address", freeIn);
			return;
		}
		while (id.empty() || games.count(id)) {
			static const char* const letters = "abcdefghijkmnpqrstuvwxyz23456789";
			const std::string r = RandomBytes(8);
			id.clear();
			for (char ch : r)
				id.push_back(letters[(uint8_t)ch % 32]);
		}
		const bool hasMods = j.contains("mods") && j["mods"].is_object() && j["mods"].contains("list") && j["mods"]["list"].is_array();
		nlohmann::json mods;
		if (hasMods && !KeptMods(j["mods"], mods)) {
			refuse(c, "Bad list of mods");
			return;
		}
		if (hasMods && mods.dump().size() > MAX_MOD_LIST) {
			refuse(c, "The host's list of mods is longer than the relay takes (" + std::to_string(MAX_MOD_LIST / 1024) + " kB)");
			return;
		}
		auto g = std::make_unique<Game>();
		g->serial = ++gameSerial;
		g->id = id;
		g->host = &c;
		g->listing = KeptListing(j.contains("listing") ? j["listing"] : nlohmann::json(), nlohmann::json::object());
		g->net = Printable(CutUtf8(Text(j, "net"), 64));
		g->salt = FromHex(Text(j, "salt"));
		g->verifier = FromHex(Text(j, "verifier"));
		g->maxSpectators = std::min<size_t>(config.maxSpectatorsPerGame, (size_t)Number(j, "maxSpectators", 4, 0, 4095));
		g->delay = (uint32_t)Number(j, "delay", 0, 0, MAX_DELAY_SECONDS);
		g->hostIp = c.ip;
		if (const std::string k = FromHex(Text(j, "hostKey")); k.size() == HOST_KEY_BYTES)
			g->hostKey = k;
		if (hasMods) {
			g->mods = std::move(mods);
			g->hasMods = true;
		}
		c.role = Conn::HOST;
		c.gameId = id;
		LOG_GAME(*g, "RELAY game %s registered by %s (%s): delay %u s, at most %zu spectators, %s", id.c_str(), c.address.c_str(),
			ListingText(g->listing).c_str(), g->delay, g->maxSpectators, g->salt.empty() ? "no password" : "a password");
		nlohmann::json w;
		w["game"] = id;
		c.send(Head(TO_GUEST, 'w') + w.dump());
		games[id] = std::move(g);
	}

	// the game's host again (its connection dropped and came back): the same key, and its
	// signature of this connection's nonce ("hostAgain"); its old connection, if the relay still
	// has it, is dropped. What the host sends first again (the map, the mods, the extras) replaces
	// what the relay kept; its new start ('B', another "you") starts the spectators over
	bool hostAgain(Conn& c, Game& g, const nlohmann::json& j)
	{
		if (g.hostGone || g.hostKey.empty() || FromHex(Text(j, "hostKey")) != g.hostKey)
			return false;
		const std::string signature = FromHex(Text(j, "hostAgain"));
		if (!HostVerify(g.hostKey, HostAgainMessage(c.nonce, g.id), signature)) {
			failed(c.ip, true);
			return false;
		}
		const bool stale = g.host != nullptr;
		if (Conn* old = g.host) {
			old->role = Conn::NEW;
			old->gameId.clear();
			old->queue.clear();
			old->queued = 0;
			old->close(Now());
		}
		g.host = &c;
		g.hostIp = c.ip;
		g.awayUntil = 0;
		g.hostEnded = false;
		g.awaitNewBase = g.haveBase;
		if (j.contains("listing"))
			g.listing = KeptListing(j["listing"], g.listing);
		g.extras.clear();
		g.extrasBytes = 0;
		// (the map stays: the same game's host sends its offer and its parts again, from the
		// first; the same offer keeps the parts the relay has and skips as many as it sends again,
		// so a spectator getting the map isn't sent it again from the start. hasMap stays: a
		// spectator who comes before the offer arrives again waits for the map, not watch
		// without it)
		g.mapAgain = true;
		g.modFiles.clear();
		g.modBytes = 0;
		g.modsFull = false;
		g.modsComplete = false;
		g.nextHold = 0;
		g.reportedCount = UINT32_MAX;
		c.role = Conn::HOST;
		c.gameId = g.id;
		LOG_GAME(g, "RELAY game %s: the host is back (%s)%s, %zu spectators", g.id.c_str(), c.address.c_str(), stale ? ", its old connection dropped" : "",
			g.spectators.size());
		nlohmann::json w;
		w["game"] = g.id;
		c.send(Head(TO_GUEST, 'w') + w.dump());
		return true;
	}

	void fromHost(Game& g, const std::string& data)
	{
		const uint8_t type = (uint8_t)data[0];
		const char kind = data.size() > 1 ? data[1] : 0;
		if (type == TO_RELAY && kind == 'e') {
			const Shared packet(data.substr(2));
			if (packet.empty())
				return;
			if ((uint8_t)data[2] == CLI_MAP_OFFER) {
				// the map's offer: always kept (the last one alone, not counted): a spectator
				// waits for the map once there is one, and the host sends its mods first, so
				// at the limit the offer was the one dropped and spectators waited for ever
				const bool same = g.mapAgain && !g.mapOffer.empty() && g.mapOffer.size() == packet.size()
					&& memcmp(g.mapOffer.packet()->data, packet.packet()->data, packet.size()) == 0;
				g.mapAgain = false;
				if (same) {
					// (the host back with the same map: what the relay has of it stays, the parts
					// sent again skipped; a spectator has had this offer)
					g.mapSkip = g.mapParts.size();
					return;
				}
				g.mapOffer = packet;
				g.hasMap = true;
				g.mapParts.clear();
				g.mapBytes = 0;
				g.mapSkip = 0;
				g.mapTooLarge = false;
				g.mapNoRoom = false;
				// (a spectator who came before it, not yet watching, gets it below: it waits for
				// the map, as one who comes after; one sent an earlier map asks for this one)
				for (Conn* s : g.spectators)
					if (!s->modWait && !s->streaming) {
						s->mapWait = true;
						s->mapSent = false;
					}
			}
			else if (g.modsFull) {
			}
			else if (g.extrasBytes + g.modBytes + Kept(packet.size()) > config.maxModBytes) {
				LOG_GAME(g, "RELAY game %s: what the host sends every spectator first, with its mods, is larger than %llu MB: the rest not kept", g.id.c_str(),
					(unsigned long long)(config.maxModBytes >> 20));
				g.modsFull = true;
			}
			else if (!room(Kept(packet.size()))) {
				LOG_GAME(g, "RELAY game %s: what the host sends every spectator first: the rest not kept, the relay holds %llu MB of all games (maxTotalMB)",
					g.id.c_str(), (unsigned long long)(config.maxTotalBytes >> 20));
				g.modsFull = true;
			}
			else {
				g.extrasBytes += Kept(packet.size());
				totalKept += Kept(packet.size());
				g.extras.push_back(packet);
			}
			// (to those past their mods: one still mounting them gets it from g.extras then, once:
			// afterMods)
			for (Conn* s : g.spectators)
				if (!s->modWait)
					s->send(packet);
			return;
		}
		if (type == TO_RELAY && kind == 'm') {
			if (g.mapSkip) {
				g.mapSkip--;
				return;
			}
			if (g.mapTooLarge)
				return;
			const bool tooLarge = g.mapBytes + Kept(data.size()) > config.maxMapBytes;
			if (tooLarge || !room(Kept(data.size()))) {
				if (tooLarge)
					LOG_GAME(g, "RELAY game %s: the host's map is larger than %llu MB: not kept", g.id.c_str(), (unsigned long long)(config.maxMapBytes >> 20));
				else
					LOG_GAME(g, "RELAY game %s: the host's map not kept: the relay holds %llu MB of all games (maxTotalMB)", g.id.c_str(),
						(unsigned long long)(config.maxTotalBytes >> 20));
				g.mapTooLarge = true;
				g.mapNoRoom = !tooLarge;
				g.mapParts.clear();
				g.mapParts.shrink_to_fit();
				g.mapBytes = 0;
				for (Conn* s : g.spectators)
					if (s->mapWait && s->mapSent)
						mapTooLarge(g, *s);
				return;
			}
			g.mapBytes += Kept(data.size());
			totalKept += Kept(data.size());
			g.mapParts.emplace_back(data.substr(2));
			// (a spectator who asked while the host still sent it: the rest as it comes)
			for (Conn* s : g.spectators)
				if (s->mapWait && s->mapSent)
					s->send(g.mapParts.back());
			return;
		}
		if (type == TO_RELAY && kind == 'i') {
			if (data.size() >= MAX_LISTING)
				return;
			const nlohmann::json j = ParseJson(data.substr(2));
			if (j.is_object() && j != g.listing) {
				g.listing = j;
				// (the game sends one every 5 s at most: one sent with every packet filled the log)
				if (const uint64_t now = Now(); now - g.listingLoggedAt >= 5000) {
					g.listingLoggedAt = now;
					LOG_GAME(g, "RELAY game %s: the listing: %s", g.id.c_str(), ListingText(g.listing).c_str());
				}
			}
			return;
		}
		if (type == TO_RELAY && kind == 'f') {
			if (data.size() < 14 || g.modsFull)
				return;
			if (g.extrasBytes + g.modBytes + Kept(data.size()) > config.maxModBytes) {
				LOG_GAME(g, "RELAY game %s: the host's mods are larger than %llu MB: not kept", g.id.c_str(), (unsigned long long)(config.maxModBytes >> 20));
				g.modsFull = true;
				return;
			}
			if (!room(Kept(data.size()))) {
				LOG_GAME(g, "RELAY game %s: the host's mods not kept: the relay holds %llu MB of all games (maxTotalMB)", g.id.c_str(),
					(unsigned long long)(config.maxTotalBytes >> 20));
				g.modsFull = true;
				return;
			}
			g.modBytes += Kept(data.size());
			totalKept += Kept(data.size());
			g.modFiles[GetU32(data, 2)].emplace_back(Head(TO_GUEST, 'f') + data.substr(2));
			return;
		}
		if (type == TO_RELAY && kind == 'z') {
			// (logged once: a host may send it again and again)
			if (g.modsComplete)
				return;
			g.modsComplete = true;
			LOG_GAME(g, "RELAY game %s: the host's mods are here (%zu mods with files, %llu kB)", g.id.c_str(), g.modFiles.size(), (unsigned long long)(g.modBytes / 1024));
			for (Conn* s : g.spectators)
				if (s->modsAsked && !s->modsSent)
					sendMods(g, *s);
			return;
		}
		if (type == TO_RELAY && kind == 'Q') {
			// (at most the game's delay: what the host still held of it when it left)
			g.nextHold = std::min<uint32_t>(GetU32(data, 2), g.delay * 1000);
			return;
		}
		if (type == TO_RELAY && kind == 'x') {
			g.hostEnded = true;
			return;
		}
		if (type == SRV_LOCKSTEP)
			return;
		g.held.emplace_back(Now() + g.nextHold, data);
		g.heldBytes += data.size() + HELD_OVERHEAD;
		totalKept += data.size() + HELD_OVERHEAD;
		g.nextHold = 0;
		keptTooMuch(g);
	}

	// Only a game's host sends large packets (a snapshot, up to ENet's 32 MB); ENet keeps a
	// packet whole from its first part, so one not yet a host that sent the first parts of
	// large packets held up to 64 MB a connection (and the relay took thousands). One that
	// has more than MAX_GUEST_WAITING on its way in is let go now, its memory with it.
	static constexpr size_t MAX_GUEST_WAITING = 1 << 20;
	void dropLargeSenders()
	{
		std::vector<ENetPeer*> drop;
		for (const auto& conn : conns)
			if (conn.second->role != Conn::HOST && conn.first->totalWaitingData > MAX_GUEST_WAITING)
				drop.push_back(conn.first);
		for (ENetPeer* peer : drop) {
			auto it = conns.find(peer);
			LOG_OF(it->second->ip, "RELAY %s sent a packet larger than one not a host sends (%zu kB on its way): dropped", it->second->address.c_str(),
				peer->totalWaitingData / 1024);
			gone(*it->second);
			conns.erase(it);
			// (no DISCONNECT event for it: ENet lets it go here)
			enet_peer_disconnect_now(peer, 0);
		}
	}

	// What all the games keep, as last added up (tick, every 250 ms) and with what came since
	// (each map part, mod file and packet held adds itself): maxTotalMB
	uint64_t totalKept = 0, totalAt = 0;
	bool room(uint64_t bytes) const { return totalKept + bytes <= config.maxTotalBytes; }
	void addUpKept(uint64_t now)
	{
		if (now - totalAt < 250)
			return;
		totalAt = now;
		totalKept = 0;
		for (const auto& game : games)
			totalKept += game.second->kept();
	}

	// More of a game than maxGameMB kept (the turns since its base and what is held): a fresh
	// snapshot asked for at half of it (the turns before it go); at all of it the game ends (a
	// broken or hostile host: a real game sends a few MB an hour).
	void keptTooMuch(Game& g)
	{
		const uint64_t kept = g.stream();
		if (kept > config.maxGameBytes / 2 && g.host && g.snapshots && Now() - g.askedAt > 60000) {
			g.askedAt = Now();
			g.host->send(Head(TO_GUEST, 'q'));
			LOG_GAME(g, "RELAY game %s: a fresh snapshot asked of the host (%llu MB kept of the game)", g.id.c_str(), (unsigned long long)(kept >> 20));
		}
		if (kept > config.maxGameBytes && !g.hostGone) {
			LOG_GAME(g, "RELAY game %s sent more than the relay keeps of a game (%llu MB): it ends", g.id.c_str(), (unsigned long long)(config.maxGameBytes >> 20));
			char reason[120];
			snprintf(reason, sizeof(reason), "The game sent more than this relay keeps of a game (%llu MB)", (unsigned long long)(config.maxGameBytes >> 20));
			endPlay(g, reason);
			return;
		}
		// all games together past maxTotalMB: the one that keeps the most of its play ends (maps
		// and mods past it are not kept: only play grows it)
		if (totalKept <= config.maxTotalBytes)
			return;
		Game* most = nullptr;
		for (const auto& game : games)
			if (!game.second->hostGone && (!most || game.second->stream() > most->stream()))
				most = game.second.get();
		if (!most || !most->stream())
			return;
		LOG_GAME(*most, "RELAY game %s: the relay holds %llu MB of all games (maxTotalMB), this one keeps the most of its play (%llu MB): it ends", most->id.c_str(),
			(unsigned long long)(config.maxTotalBytes >> 20), (unsigned long long)(most->stream() >> 20));
		char reason[160];
		snprintf(reason, sizeof(reason), "The game sent more than this relay keeps (it holds %llu MB of all games)", (unsigned long long)(config.maxTotalBytes >> 20));
		endPlay(*most, reason);
	}

	// a game's play not kept any more: its host refused, its spectators told it ended once what
	// they have is played out
	void endPlay(Game& g, const char* reason)
	{
		if (Conn* h = g.host) {
			h->role = Conn::NEW;
			h->gameId.clear();
			refuse(*h, reason);
		}
		totalKept -= std::min<uint64_t>(totalKept, g.heldBytes + g.turns.byteSize());
		g.host = nullptr;
		g.hostGone = true;
		g.awayUntil = 0;
		g.held.clear();
		g.heldBytes = 0;
		g.turns.clear();
		g.endReason = "the game sent more than the spectator relay keeps";
	}

	void sendToStreaming(Game& g, const std::string& data)
	{
		const Shared packet(data);
		for (Conn* s : g.spectators)
			if (s->streaming)
				s->send(packet);
	}

	// a packet of the game, at its time
	void release(Game& g, const std::string& data)
	{
		const uint8_t type = (uint8_t)data[0];
		const char kind = data.size() > 1 ? data[1] : 0;
		if (type == TO_GUEST && kind == 's') {
			g.snapshots = data.size() > 2 && data[2] != 0;
			return;
		}
		if (type == TO_GUEST && (kind == 'H' || kind == 'S')) {
			sendToStreaming(g, data);
			return;
		}
		if (type != CLI_LOCKSTEP)
			return;
		if (kind == 'F') {
			g.pendingFile = data;
			return;
		}
		if (kind == 'B') {
			const nlohmann::json b = ParseJson(data.substr(2));
			if (!b.is_object())
				return;
			const uint32_t you = (uint32_t)Number(b, "you", 0, 0, UINT32_MAX);
			if (g.haveBase && you != g.baseYou) {
				// the host took the relay in again (its connection came back): the spectators
				// start over
				LOG_GAME(g, "RELAY game %s: the host started the stream again: %zu spectators join again", g.id.c_str(), g.spectators.size());
				const Shared again(Head(CLI_LOCKSTEP, 'D') + std::string(4, '\0') + "the spectator relay lost the host for a moment: join it again from the Multiplayer menu");
				for (Conn* s : g.spectators)
					if (s->streaming) {
						s->send(again);
						s->streaming = false;
						s->close(Now());
					}
				g.turns.clear();
			}
			g.awaitNewBase = false;
			g.haveBase = true;
			g.stopped = Shared();
			g.baseYou = you;
			g.snapshotBase = Flag(b, "snapshot");
			g.baseStep = g.snapshotBase ? (uint32_t)Number(b, "snapshotStep", 0, 0, UINT32_MAX) : 0u;
			g.baseFile = Flag(b, "startFile") ? Shared(g.pendingFile) : Shared();
			g.pendingFile.clear();
			g.baseBegin = Shared(data);
			const std::string fp = Text(b, "fingerprint");
			if (const size_t at = fp.find("simStepMs="); at != std::string::npos)
				g.stepMs = (uint32_t)std::clamp<long>(strtol(fp.c_str() + at + 10, nullptr, 10), 1, 60000); // (atoi of a number too large: undefined)
			g.turns.dropBefore(g.baseStep);
			LOG_GAME(g, "RELAY game %s: %s at step %u (%zu kB), %zu turns kept", g.id.c_str(), g.snapshotBase ? "a snapshot" : "the start", g.baseStep,
				(g.baseFile.size() + data.size()) / 1024, g.turns.size());
			// (not those just told to join again: they are on their way out)
			for (Conn* s : g.spectators)
				if (!s->streaming && !s->mapWait && !s->modWait && !s->closing)
					startStream(g, *s);
			return;
		}
		if (kind == 'T' || kind == 'K') {
			size_t at = 2, length = 0;
			uint32_t step = 0;
			while (at < data.size() && TurnAt(data, at, step, length)) {
				if (step >= g.baseStep)
					g.turns.add(step, data.data() + at, length);
				g.lastTurn = std::max(g.lastTurn, step);
				at += length;
				if (kind == 'T')
					break;
			}
			if (g.haveBase)
				sendToStreaming(g, data);
			keptTooMuch(g);
			return;
		}
		// 'W' (waiting), 'D' (the game stopped: kept for who comes after, else it waited at the
		// last turn till the game left the relay), 'X' (a line for the spectators' screens)
		if (kind == 'D')
			g.stopped = Shared(data);
		sendToStreaming(g, data);
	}

	void spectatorHello(Conn& c, const std::string& text)
	{
		const nlohmann::json j = ParseJson(text);
		if (!j.is_object()) {
			refuse(c, "Bad request");
			return;
		}
		c.gameId = Text(j, "game");
		c.name = Printable(CutUtf8(Text(j, "name", "Spectator"), 72));
		Game* g = gameOf(c);
		if (!g || g->hostGone) {
			refuse(c, "No such game on this relay (it may not have started yet)");
			return;
		}
		if (!g->host) {
			refuse(c, "The game's host is away for a moment: try again in a minute");
			return;
		}
		if (Text(j, "protocol") != PROTOCOL) {
			refuse(c, "This relay speaks " + std::string(PROTOCOL) + ", the game another version");
			return;
		}
		if (!g->net.empty() && Text(j, "net") != g->net) {
			refuse(c, "Your game's version (" + Printable(CutUtf8(Text(j, "net"), 64)) + ") is not the host's (" + g->net + ")");
			return;
		}
		if (failedRecently(c.ip, false)) {
			refuse(c, "Too many wrong passwords: wait a minute");
			return;
		}
		if (g->spectators.size() >= g->maxSpectators || spectatorCount() >= config.maxSpectators) {
			refuse(c, "No spectator place left");
			return;
		}
		c.role = Conn::SPEC_CHALLENGED;
		c.challenged = g->serial;
		c.nonce = RandomBytes(NONCE_BYTES);
		c.send(Head(TO_GUEST, 'c') + c.nonce + Hex(g->salt) + std::string(1, '\0'));
	}

	void spectatorProof(Conn& c, const std::string& proof)
	{
		Game* g = gameOf(c);
		// (a game with its id that came after the one it was asked the password of: its answer
		// was for the other's salt, not a wrong password to count against its address)
		if (!g || g->hostGone || g->serial != c.challenged) {
			refuse(c, "The game ended");
			return;
		}
		if (!g->salt.empty() && !SameBytes(proof.substr(0, PROOF_BYTES), PasswordProof(g->verifier, c.nonce, g->id))) {
			failed(c.ip, false);
			refuse(c, "Wrong password");
			return;
		}
		if (g->spectators.size() >= g->maxSpectators || spectatorCount() >= config.maxSpectators) {
			refuse(c, "No spectator place left");
			return;
		}
		c.role = Conn::SPEC;
		g->spectators.insert(&c);
		nlohmann::json w;
		w["game"] = g->id;
		w["delay"] = g->delay;
		w["listing"] = g->listing;
		c.send(Head(TO_GUEST, 'w') + w.dump());
		LOG_OF(c.ip, "RELAY game %s: %s (%s) watches, %zu spectators", g->id.c_str(), c.name.c_str(), c.address.c_str(), g->spectators.size());
		// the host's mods first: the spectator mounts them before anything of the game
		if (g->hasMods) {
			c.modWait = true;
			c.send(Head(TO_GUEST, 'l') + g->mods.dump());
			return;
		}
		afterMods(*g, c);
	}

	// the AI General files, the map's offer, then the game (once it has the map)
	void afterMods(Game& g, Conn& c)
	{
		for (const Shared& e : g.extras)
			c.send(e);
		if (!g.mapOffer.empty())
			c.send(g.mapOffer);
		c.mapWait = g.hasMap;
		if (!c.mapWait)
			startStream(g, c);
	}

	void mapTooLarge(const Game& g, Conn& c)
	{
		if (g.mapNoRoom)
			refuse(c, "The relay had no room for the map (it holds " + std::to_string(config.maxTotalBytes >> 20) + " MB of all games): watch with the map installed");
		else
			refuse(c, "The map is larger than this relay keeps (" + std::to_string(config.maxMapBytes >> 20) + " MB): watch with the map installed");
	}

	void sendMods(Game& g, Conn& c)
	{
		c.modsSent = true;
		size_t files = 0, bytes = 0;
		for (uint32_t index : c.modsWanted)
			if (auto it = g.modFiles.find(index); it != g.modFiles.end())
				for (const Shared& file : it->second) {
					c.send(file);
					files++;
					bytes += file.size() - 2;
				}
		c.send(Head(TO_GUEST, 'z'));
		LOG_OF(c.ip, "RELAY game %s: the host's mods to %s (%zu mods, %zu files, %zu kB)", g.id.c_str(), c.name.c_str(), c.modsWanted.size(), files, bytes / 1024);
	}

	void startStream(Game& g, Conn& c)
	{
		if (!g.haveBase || g.awaitNewBase) {
			char text[160];
			snprintf(text, sizeof(text), "(The game is shown %u s late: it appears here once that long has passed.)", g.delay);
			tellSpectator(c, text);
			return;
		}
		c.streaming = true;
		if (!g.baseFile.empty())
			c.send(g.baseFile);
		c.send(g.baseBegin);
		const size_t sent = g.turns.catchUp([&](const Shared& packet) { c.send(packet); });
		c.send(g.stopped);
		LOG_OF(c.ip, "RELAY game %s: %s gets %s at step %u and %zu turns", g.id.c_str(), c.name.c_str(), g.snapshotBase ? "the snapshot" : "the start", g.baseStep, sent);
		// a fresh snapshot when this one is more than snapshotAgeSeconds (5 minutes) of turns old
		// (the host makes one at most every relaySnapshotEvery minutes whatever is asked)
		const uint64_t behindMs = (uint64_t)(g.lastTurn > g.baseStep ? g.lastTurn - g.baseStep : 0) * g.stepMs;
		if (g.host && g.snapshots && behindMs > (uint64_t)config.snapshotAgeSeconds * 1000 && Now() - g.askedAt > 60000) {
			g.askedAt = Now();
			g.host->send(Head(TO_GUEST, 'q'));
			LOG_GAME(g, "RELAY game %s: a fresh snapshot asked of the host (this one is %llu s old)", g.id.c_str(), (unsigned long long)(behindMs / 1000));
		}
	}

	void fromSpectator(Game& g, Conn& c, const std::string& data)
	{
		const uint8_t type = (uint8_t)data[0];
		// the host's mods: those it lacks, then mounted
		if (type == TO_RELAY && data.size() >= 2 && data[1] == 'M' && c.modWait && !c.modsAsked) {
			const nlohmann::json wanted = ParseJson(data.substr(2));
			c.modsAsked = true;
			if (wanted.is_array())
				for (const auto& i : wanted)
					// (each once: a list that named one mod again and again had the relay send it
					// again each time, 256 times a mod of up to maxModMB)
					if (i.is_number_unsigned() && i.get<uint64_t>() <= UINT32_MAX && c.modsWanted.size() < 256
						&& std::find(c.modsWanted.begin(), c.modsWanted.end(), i.get<uint32_t>()) == c.modsWanted.end())
						c.modsWanted.push_back(i.get<uint32_t>());
			if (g.modsComplete)
				sendMods(g, c);
			return;
		}
		if (type == TO_RELAY && data.size() >= 2 && data[1] == 'k' && c.modWait) {
			c.modWait = false;
			afterMods(g, c);
			return;
		}
		if (type == SRV_MAP_STATE && c.mapWait && data.size() >= 2) {
			const uint8_t state = (uint8_t)data[1];
			if (state == MAP_STATE_HAVE) {
				c.mapWait = false;
				startStream(g, c);
			}
			else if (state == MAP_STATE_WANT && !c.mapSent) {
				c.mapSent = true;
				if (g.mapTooLarge) {
					mapTooLarge(g, c);
					return;
				}
				LOG_OF(c.ip, "RELAY game %s: the map to %s (%llu kB)", g.id.c_str(), c.name.c_str(), (unsigned long long)(g.mapBytes / 1024));
				for (const Shared& part : g.mapParts)
					c.send(part);
			}
			else if (state == MAP_STATE_DECLINED)
				c.close(Now());
			return;
		}
		// a chat line: in the game ('C' with a NETSRVMSG_TEST), or from the lobby screen
		std::string text;
		if (type == SRV_LOCKSTEP && data.size() > 3 && data[1] == 'C' && (uint8_t)data[2] == SRV_TEST)
			text = data.c_str() + 3;
		else if (type == SRV_TEST && data.size() > 1)
			text = data.c_str() + 1;
		else
			return; // (orders, 'A', 'R', the lobby's hello: never passed on)
		if (!text.empty() && text[0] == '\x01')
			text.erase(0, 1);
		if (text.empty())
			return;
		const uint64_t now = Now();
		while (!c.chatTimes.empty() && now - c.chatTimes.front() > 10000)
			c.chatTimes.pop_front();
		if (c.chatTimes.size() >= 5) {
			// (told once till a line goes through again: a line each told it, a spectator sending
			// 2-byte lines had the relay queue it a reply for each)
			if (!c.chatWarned)
				tellSpectator(c, "(Too many lines at once: wait a moment.)");
			c.chatWarned = true;
			return;
		}
		c.chatWarned = false;
		c.chatTimes.push_back(now);
		// a line starts with its spectator's own name, as the game writes it ("Name (spectators): ",
		// "Name: " from the lobby screen); one signed with another's ("Host: I give up") gets the
		// sender's put first, as a host does for its guests
		bool signedOwn = false;
		for (const char* after : { ": ", " (spectators): " })
			signedOwn = signedOwn || text.compare(0, c.name.size() + strlen(after), c.name + after) == 0;
		if (!signedOwn)
			text = c.name + " (spectators): " + text;
		// (200 bytes at most, cut where a character begins; what isn't UTF-8 as '?')
		text = ValidUtf8(CutUtf8(text, 200));
		LOG_OF(c.ip, "RELAY game %s: spectators' chat: %s", g.id.c_str(), Printable(text).c_str());
		// (one packet each way, shared: a queue holds a line as a place, not a copy, so one
		// slow to take them can't hold a copy of each line for each spectator)
		const Shared inGame(Head(CLI_LOCKSTEP, 'X') + text), inLobby = TellLine(text);
		for (Conn* s : g.spectators)
			s->send(s->streaming ? inGame : inLobby);
	}

	void tick()
	{
		const uint64_t now = Now();
		addUpKept(now);
		logMinute(now);
		dropLargeSenders();
		// (+ the start, its file and the map's offer, ENet's 32 MB packets at most, besides)
		const uint64_t tooSlow = config.maxGameBytes + config.maxMapBytes + config.maxModBytes + 3 * (32ull << 20) + (64ull << 20);
		// hellos that never came
		for (auto& conn : conns) {
			Conn* c = conn.second.get();
			if ((c->role == Conn::NEW || c->role == Conn::HOST_CHALLENGED || c->role == Conn::SPEC_CHALLENGED) && now - c->since > 10000 && c->since) {
				c->since = 0;
				LOG_OF(c->ip, "RELAY %s said no hello in 10 s: dropped", c->address.c_str());
				c->close(now);
			}
		}
		for (auto& conn : conns) {
			Conn* c = conn.second.get();
			if (c->refused && c->dropAt && now >= c->dropAt) {
				c->dropAt = 0;
				c->close(now);
			}
			// (more queued than all a game may keep, its map and mods besides: it takes the game
			// slower than the game goes. The packets are shared, the queue a place each, but
			// one that never catches up would hold the game's packets for ever)
			if (c->queued > tooSlow && !c->closing) {
				LOG_OF(c->ip, "RELAY %s (%s) takes the game slower than it is sent: dropped (%llu MB waiting)", c->name.c_str(), c->address.c_str(),
					(unsigned long long)(c->queued >> 20));
				c->queue.clear();
				c->queued = 0;
				if (c->streaming)
					c->send(Head(CLI_LOCKSTEP, 'D') + std::string(4, '\0') + "your connection to the spectator relay was too slow for this game");
				c->close(now);
			}
		}
		for (auto it = games.begin(); it != games.end();) {
			Game& g = *it->second;
			while (!g.held.empty() && g.held.front().first <= now) {
				const std::string data = std::move(g.held.front().second);
				g.held.pop_front();
				g.heldBytes -= data.size() + HELD_OVERHEAD;
				release(g, data);
			}
			if (g.host && now - g.keepAliveAt >= 1000) {
				g.keepAliveAt = now;
				std::string a = Head(SRV_LOCKSTEP, 'A');
				PutU32(a, g.lastTurn + 1);
				a.push_back(0);
				PutU32(a, g.lastTurn);
				PutU64(a, 0);
				PutU32(a, g.lastTurn + 1);
				g.host->send(a);
			}
			if (g.host && g.reportedCount != g.spectators.size()) {
				g.reportedCount = (uint32_t)g.spectators.size();
				std::string n = Head(TO_GUEST, 'n');
				PutU32(n, g.reportedCount);
				g.host->send(n);
			}
			// (the host away too long: it left)
			if (!g.host && !g.hostGone && g.awayUntil && now >= g.awayUntil) {
				g.hostGone = true;
				g.awayUntil = 0;
				LOG_GAME(g, "RELAY game %s: the host did not come back", g.id.c_str());
			}
			// (a second after the last turn went out: the spectators play it before they stop)
			if (g.hostGone && g.held.empty() && !g.endAt)
				g.endAt = now + 1000;
			if (g.hostGone && g.held.empty() && now >= g.endAt) {
				LOG_GAME(g, "RELAY game %s ended at step %u (%zu spectators told)", g.id.c_str(), g.lastTurn, g.spectators.size());
				std::string end = Head(CLI_LOCKSTEP, 'D');
				PutU32(end, g.lastTurn);
				end += g.endReason;
				const Shared inGame(end), inLobby = TellLine("The game ended: " + g.endReason + ".");
				for (Conn* s : g.spectators) {
					s->send(s->streaming ? inGame : inLobby);
					s->gameId.clear();
					s->close(now);
				}
				it = games.erase(it);
				continue;
			}
			++it;
		}
		// failed tries that count no more (their minute over, not locked) let go once a minute:
		// a relay running for months would otherwise keep every address that ever failed
		if (now - pruneAt >= 60000) {
			pruneAt = now;
			for (auto* list : { &failures, &hostFailures })
				for (auto f = list->begin(); f != list->end();)
					if (now - f->second.windowStart > 60000 && f->second.lockedUntil <= now)
						f = list->erase(f);
					else
						++f;
		}
		// a status every minute while anyone is connected; an empty relay says so once, then
		// every hour (a server's log doesn't fill up with nothing)
		const bool idle = games.empty() && conns.empty();
		if (now - statusAt >= (idle && idleReported ? 3600000u : 60000u)) {
			statusAt = now;
			idleReported = idle;
			sentBytes += enet->totalSentData;
			receivedBytes += enet->totalReceivedData;
			enet->totalSentData = enet->totalReceivedData = 0;
			uint64_t kept = 0;
			for (const auto& game : games)
				kept += game.second->kept();
			LOG("RELAY status: %zu games, %zu spectators, %zu connections, %llu kB sent, %llu kB received, %llu kB kept%s", games.size(), spectatorCount(),
				conns.size(), (unsigned long long)(sentBytes / 1024), (unsigned long long)(receivedBytes / 1024), (unsigned long long)(kept / 1024),
				idle ? " (the next in an hour, unless someone comes)" : "");
			// (what each keeps: its map, mods and start, and the turns and held packets that may
			// grow to maxGameMB)
			for (const auto& game : games) {
				const Game* g = game.second.get();
				LOG("RELAY   game %s: %s, %zu spectators, step %u, %llu kB kept (%llu kB of turns and held of %llu MB)%s", game.first.c_str(),
					ListingText(g->listing).c_str(), g->spectators.size(), g->lastTurn, (unsigned long long)(g->kept() / 1024),
					(unsigned long long)(g->stream() / 1024), (unsigned long long)(config.maxGameBytes >> 20),
					g->hostGone ? ", the host left" : !g->host ? ", the host away" : "");
			}
		}
	}
};

// The folder wkbai-relay.exe / wkbai-relay is in (empty if the system won't say)
std::filesystem::path ExeDir()
{
#if defined(_WIN32)
	wchar_t buf[32768];
	const DWORD n = GetModuleFileNameW(nullptr, buf, (DWORD)std::size(buf));
	if (n == 0 || n >= std::size(buf))
		return {};
	return std::filesystem::path(std::wstring(buf, n)).parent_path();
#elif defined(__APPLE__)
	std::error_code ec;
	uint32_t size = 0;
	_NSGetExecutablePath(nullptr, &size);
	std::string buf(size, '\0');
	if (_NSGetExecutablePath(buf.data(), &size) != 0)
		return {};
	const auto p = std::filesystem::canonical(buf.c_str(), ec);
	return ec ? std::filesystem::path() : p.parent_path();
#else
	std::error_code ec;
	const auto p = std::filesystem::read_symlink("/proc/self/exe", ec);
	return ec ? std::filesystem::path() : p.parent_path();
#endif
}

// The numbers the relay takes, with their ranges (ENet takes at most 4095 connections)
struct NumberSetting {
	const char* name;  // in relay.json
	const char* option; // on the command line, or nullptr
	int64_t lo, hi;
	void (*set)(Config&, int64_t);
	int64_t (*get)(const Config&); // (the default, for --help)
	const char* what;
};
const NumberSetting NUMBER_SETTINGS[] = {
	{ "port", "--port", 1, 65535, [](Config& c, int64_t v) { c.port = (uint16_t)v; }, [](const Config& c) -> int64_t { return c.port; },
		"the UDP port" },
	{ "maxGames", nullptr, 1, 4095, [](Config& c, int64_t v) { c.maxGames = (size_t)v; }, [](const Config& c) -> int64_t { return (int64_t)c.maxGames; },
		"games at once" },
	{ "maxSpectators", nullptr, 1, 4095, [](Config& c, int64_t v) { c.maxSpectators = (size_t)v; },
		[](const Config& c) -> int64_t { return (int64_t)c.maxSpectators; }, "spectators in all" },
	{ "maxSpectatorsPerGame", nullptr, 1, 4095, [](Config& c, int64_t v) { c.maxSpectatorsPerGame = (size_t)v; },
		[](const Config& c) -> int64_t { return (int64_t)c.maxSpectatorsPerGame; }, "spectators of one game (the host may allow fewer)" },
	{ "connectionsPerAddress", nullptr, 1, 4095, [](Config& c, int64_t v) { c.connectionsPerAddress = (size_t)v; },
		[](const Config& c) -> int64_t { return (int64_t)c.connectionsPerAddress; }, "connections, and games still on the relay, from one IP address" },
	{ "maxMapMB", nullptr, 1, 4096, [](Config& c, int64_t v) { c.maxMapBytes = (uint64_t)v << 20; },
		[](const Config& c) -> int64_t { return (int64_t)(c.maxMapBytes >> 20); }, "the largest map of the host's own kept for spectators" },
	{ "maxModMB", nullptr, 1, 4096, [](Config& c, int64_t v) { c.maxModBytes = (uint64_t)v << 20; },
		[](const Config& c) -> int64_t { return (int64_t)(c.maxModBytes >> 20); }, "the most of the host's mods kept for spectators" },
	{ "maxGameMB", nullptr, 1, 4095, [](Config& c, int64_t v) { c.maxGameBytes = (uint64_t)v << 20; },
		[](const Config& c) -> int64_t { return (int64_t)(c.maxGameBytes >> 20); }, "the most kept of one game's play (more ends the game)" },
	{ "maxTotalMB", nullptr, 1, 1048576, [](Config& c, int64_t v) { c.maxTotalBytes = (uint64_t)v << 20; },
		[](const Config& c) -> int64_t { return (int64_t)(c.maxTotalBytes >> 20); },
		"the most kept of all games together (at 7/8 of it no new game; past it a map or mods not kept, a game's play ends)" },
	{ "snapshotAgeSeconds", "--snapshot-age", 1, 86400, [](Config& c, int64_t v) { c.snapshotAgeSeconds = (uint32_t)v; },
		[](const Config& c) -> int64_t { return c.snapshotAgeSeconds; }, "a fresh snapshot asked for once the kept one is older" },
	{ "logLinesPerMinute", nullptr, 1, 1000000, [](Config& c, int64_t v) { c.logLinesPerMinute = (uint32_t)v; },
		[](const Config& c) -> int64_t { return c.logLinesPerMinute; },
		"lines of what connections do logged a minute for one IP address (refused, watching, leaving, chat), and as many of its games; the rest counted" },
	{ "hostReturnSeconds", "--host-return", 0, 86400, [](Config& c, int64_t v) { c.hostReturnSeconds = (uint32_t)v; },
		[](const Config& c) -> int64_t { return c.hostReturnSeconds; }, "how long a game waits for a host whose connection dropped" },
};

// A whole number, all of the text (so "12x" and "" are not 12 and 0)
bool ParseNumber(const std::string& text, int64_t& out)
{
	if (text.empty())
		return false;
	char* end = nullptr;
	errno = 0;
	out = strtoll(text.c_str(), &end, 10);
	return errno == 0 && end && *end == 0;
}

bool ReadConfig(const std::filesystem::path& path, Config& c, bool required)
{
	const std::string name = path.u8string();
	std::ifstream in(path);
	if (!in) {
		// (one there that can't be read, as after its owner changed, stops the relay: it ran
		// with no key and the default limits, and said only "any host may register")
		std::error_code ec;
		if (!required && !std::filesystem::exists(path, ec) && !ec)
			return true;
		LOG("RELAY can't read %s", name.c_str());
		return false;
	}
	const nlohmann::json j = nlohmann::json::parse(in, nullptr, false);
	if (!j.is_object()) {
		LOG("RELAY %s is not JSON", name.c_str());
		return false;
	}
	for (const auto& item : j.items()) {
		const std::string& key = item.key();
		const nlohmann::json& value = item.value();
		if (key == "bind" || key == "key") {
			if (!value.is_string()) {
				LOG("RELAY %s: \"%s\" must be a text", name.c_str(), key.c_str());
				return false;
			}
			(key == "bind" ? c.bind : c.key) = value.get<std::string>();
			continue;
		}
		const auto s = std::find_if(std::begin(NUMBER_SETTINGS), std::end(NUMBER_SETTINGS), [&](const NumberSetting& n) { return key == n.name; });
		if (s == std::end(NUMBER_SETTINGS)) {
			// (not refused: a relay.json written for a newer relay still starts this one)
			LOG("RELAY %s: \"%s\" is not a setting of this relay, it is left out", name.c_str(), key.c_str());
			continue;
		}
		if (!value.is_number_integer() || value.get<int64_t>() < s->lo || value.get<int64_t>() > s->hi) {
			LOG("RELAY %s: \"%s\" must be a whole number from %lld to %lld", name.c_str(), key.c_str(), (long long)s->lo, (long long)s->hi);
			return false;
		}
		s->set(c, value.get<int64_t>());
	}
	LOG("RELAY settings from %s", name.c_str());
	return true;
}

const char* const USAGE =
	"wkbai-relay [--config relay.json] [--port 1235] [--bind <address>] [--key <text>]\n"
	"            [--snapshot-age <seconds>] [--host-return <seconds>]\n"
	"wkbai-relay --new-key    prints a new random key for relay.json\n"
	"wkbai-relay --version    prints the commit it was built from and its protocol\n"
	"Without --config it reads relay.json from the folder it is started in, or else from its own folder.\n";

} // namespace

int main(int argc, char** argv)
{
	// The options, each with its value; anything else is refused, so that a typing mistake
	// doesn't go unseen
	static const char* const OPTIONS[] = { "--config", "--port", "--bind", "--key", "--snapshot-age", "--host-return" };
	std::vector<std::pair<std::string, std::string>> args;
	for (int i = 1; i < argc; i++) {
		const std::string a = argv[i];
		if (a == "--help" || a == "-h" || a == "/?") {
			printf("%s\nrelay.json (an option beside it overrides it):\n", USAGE);
			printf("  %-24s %s\n", "\"key\"", "the relay key hosts need (--key; empty: any host; --new-key makes one)");
			printf("  %-24s %s\n", "\"bind\"", "the address to listen on (--bind; empty: all)");
			const Config defaults;
			for (const NumberSetting& n : NUMBER_SETTINGS) {
				const std::string name = "\"" + std::string(n.name) + "\"";
				printf("  %-24s %s: %lld to %lld, default %lld%s%s%s\n", name.c_str(), n.what, (long long)n.lo, (long long)n.hi, (long long)n.get(defaults),
					n.option ? " (" : "", n.option ? n.option : "", n.option ? ")" : "");
			}
			return 0;
		}
		if (a == "--version") {
			printf("%s\n", Version().c_str());
			return 0;
		}
		if (a == "--new-key") {
			// 32 characters of 32 kinds: 160 random bits, no look-alikes (l 1, o 0)
			if (!CryptoInit()) {
				fprintf(stderr, "wkbai-relay: libsodium can't start\n");
				return 1;
			}
			static const char* const letters = "abcdefghijkmnpqrstuvwxyz23456789";
			std::string key;
			for (char ch : RandomBytes(32))
				key.push_back(letters[(uint8_t)ch % 32]);
			printf("%s\n", key.c_str());
			return 0;
		}
		if (std::find_if(std::begin(OPTIONS), std::end(OPTIONS), [&](const char* o) { return a == o; }) == std::end(OPTIONS)) {
			fprintf(stderr, "wkbai-relay: unknown option %s\n%s", a.c_str(), USAGE);
			return 2;
		}
		if (i + 1 >= argc) {
			fprintf(stderr, "wkbai-relay: %s needs a value\n%s", a.c_str(), USAGE);
			return 2;
		}
		args.emplace_back(a, argv[++i]);
	}
	Config config;
	std::filesystem::path configPath;
	for (const auto& arg : args)
		if (arg.first == "--config")
			configPath = std::filesystem::u8path(arg.second);
	if (!configPath.empty()) {
		if (!ReadConfig(configPath, config, true))
			return 1;
	} else {
		std::error_code ec;
		configPath = "relay.json";
		if (!std::filesystem::exists(configPath, ec) && !ExeDir().empty() && std::filesystem::exists(ExeDir() / "relay.json", ec))
			configPath = ExeDir() / "relay.json";
		if (!ReadConfig(configPath, config, false))
			return 1;
	}
	for (const auto& arg : args) {
		const std::string& a = arg.first;
		const std::string& v = arg.second;
		if (a == "--bind") config.bind = v;
		else if (a == "--key") config.key = v;
		else
			for (const NumberSetting& n : NUMBER_SETTINGS)
				if (n.option && a == n.option) {
					int64_t number = 0;
					if (!ParseNumber(v, number) || number < n.lo || number > n.hi) {
						fprintf(stderr, "wkbai-relay: %s %s must be a whole number from %lld to %lld\n", a.c_str(), v.c_str(), (long long)n.lo, (long long)n.hi);
						return 2;
					}
					n.set(config, number);
				}
	}
	if (!CryptoInit()) {
		LOG("RELAY libsodium can't start");
		return 1;
	}
	if (enet_initialize() != 0) {
		LOG("RELAY ENet can't start");
		return 1;
	}
	std::signal(SIGINT, OnSignal);
	std::signal(SIGTERM, OnSignal);
#if defined(_WIN32)
	SetConsoleCtrlHandler(OnConsole, TRUE);
#endif
	RelayServer server;
	server.config = config;
	if (!server.start()) {
		enet_deinitialize();
		return 1;
	}
	server.run();
	enet_deinitialize();
#if defined(_WIN32)
	g_stopped = 1;
#endif
	return 0;
}
