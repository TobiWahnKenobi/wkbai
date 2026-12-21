// wkbai - lockstep multiplayer's test: a host and guests in processes of their own, over ENet on
// this machine (Server::LockNet, server.h)
// Licensed under the GNU General Public License 3
//
// Test 127 is the host: two humans' skirmish (the host and guest A) on 2 Player 4 Peaks, each
// moving its own units now and then. Guest A leaves at quitAt (an AI General takes its player);
// guest B comes at rejoinAt, takes that place, catches up from the start; B moves a unit 1 mm at
// nudgeAt and the game must stop there, out of sync. "LSNET ..." lines, "LSNET all ok" at the end.
// Test 128 is a guest (this program again, as a child: WKB_LS_PORT, WKB_LS_NAME, WKB_LS_QUIT_AT,
// WKB_LS_NUDGE_AT, WKB_LS_LATE).

#include "server.h"
#include "network.h"
#include "settings.h"
#include "file.h"
#include "platform.h"
#include "gameset/gameset.h"
#include "interface/QuickSkirmishMenu.h"
#include "matchmaking/EnetTransport.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <enet/enet.h>
#include "util/LoadingProgress.h"
#include <nlohmann/json.hpp>
#include <SDL3/SDL_timer.h>
#include <random>
#include <thread>
#include <mutex>
#include <cstdlib>
#include <deque>

void LoadBCP(const char* fn);

namespace {

const char* LEVEL = "Save_Games\\2 Player 4 Peaks.lvl";

// one of this client's units moved somewhere near (as a click would)
void SendMove(Server& server, NetLink& client, int clientIndex, std::mt19937& rng)
{
	if (clientIndex < 0 || (size_t)clientIndex >= server.clientPlayerObjects.size())
		return;
	ServerGameObject* player = server.clientPlayerObjects[clientIndex].get();
	const int move = server.gameSet ? server.gameSet->commands.names.getIndex("Move") : -1;
	if (!player || move < 0)
		return;
	std::vector<ServerGameObject*> units;
	for (CommonGameObject* c : server.idArray)
		if (c && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
			ServerGameObject* o = (ServerGameObject*)c;
			if (!o->deleted && o->getPlayer() == player)
				units.push_back(o);
		}
	if (units.empty())
		return;
	ServerGameObject* unit = units[rng() % units.size()];
	const Vector3 to = unit->position + Vector3((float)(rng() % 81) - 40.0f, 0.0f, (float)(rng() % 81) - 40.0f);
	NetPacketWriter packet(NETSRVMSG_COMMAND);
	packet.writeUint32((uint32_t)move);
	packet.writeUint32(unit->id);
	packet.writeUint8(0);
	packet.writeUint32(0);
	packet.writeVector3(to);
	packet.writeVector3(to);
	client.send(packet);
}

void Drain(NetLink& link)
{
	while (link.available())
		link.receive();
}

int OwnIndex(Server& server)
{
	if (!server.lockNet)
		return -1;
	const auto& applied = server.lockNet->applied;
	auto it = std::find(applied.begin(), applied.end(), server.lockNet->host ? 0u : server.lockNet->me);
	return it == applied.end() ? -1 : (int)(it - applied.begin());
}

// a link with lag: every packet, both ways, held lag ms, and jitter: up to that many more, at
// random (in order, as a reliable channel delivers: a late one holds those after it)
struct DelayLink : NetLink {
	NetLink* inner;
	uint32_t lag, jitter;
	std::mt19937 rng{ 99 };
	uint32_t lastIn = 0, lastOut = 0; // the latest due time so far each way
	std::deque<std::pair<uint32_t, NetPacket>> in, out; // (due time, packet)
	DelayLink(NetLink* inner, uint32_t lag, uint32_t jitter = 0) : inner(inner), lag(lag), jitter(jitter) {}
	uint32_t due(uint32_t& last) {
		const uint32_t d = (uint32_t)SDL_GetTicks() + lag + (jitter ? rng() % (jitter + 1) : 0);
		last = std::max(last, d);
		return last;
	}
	void pump() {
		while (inner->available()) {
			NetPacket p = inner->receive();
			in.emplace_back(due(lastIn), std::move(p));
		}
		const uint32_t now = (uint32_t)SDL_GetTicks();
		while (!out.empty() && (int32_t)(now - out.front().first) >= 0) {
			inner->send(out.front().second);
			out.pop_front();
		}
	}
	bool available() override { pump(); return !in.empty() && (int32_t)((uint32_t)SDL_GetTicks() - in.front().first) >= 0; }
	NetPacket receive() override { NetPacket p = in.front().second; in.pop_front(); return p; }
	void send(const NetPacket& p) override { out.emplace_back(due(lastOut), p); }
};

// the save game the network test's host starts from (WKB_LS_FROM_SAVE): this skirmish played 600 steps
const char* SAVE_NAME = "wkbai lockstep start.sav";

void SetUpSkirmish(Server& server, QuickSkirmishMenu& skirmish)
{
	server.loadSaveGame(LEVEL);
	g_settings["simSeed"] = 777u;
	skirmish.changeSettingsForLevel("2 Player 4 Peaks.lvl");
	std::vector<QuickSkirmishMenu::Slot> slots(2);
	slots[0].type = QuickSkirmishMenu::Slot::HUMAN;
	slots[1].type = QuickSkirmishMenu::Slot::GUEST;
	slots[1].client = 1;
	skirmish.setSlots(slots);
	server.timeManager.stepMs = 20;
	skirmish.applySettings(server);
	server.timeManager.unpause();
	g_settings.erase("simSeed");
}

// a guest's process, its output read on a thread of its own
struct Child {
	HiddenChild hc;
	std::thread reader;
	std::mutex m;
	std::vector<std::string> lines;
	std::string name;
	void start(const std::string& exe, const std::string& n) {
		name = n;
		hc = PopenHidden(exe.c_str());
		reader = std::thread([this]() {
			char buf[4096];
			while (hc.out && fgets(buf, sizeof(buf), hc.out)) {
				std::lock_guard<std::mutex> lock(m);
				lines.push_back(buf);
				if (strncmp(buf, "LSGUEST", 7) == 0 || strncmp(buf, "LOCKSTEP", 8) == 0 || strncmp(buf, "Joining", 7) == 0)
					printf("  [%s] %s", name.c_str(), buf);
			}
		});
	}
	int finish() {
		if (reader.joinable())
			reader.join();
		return PcloseHidden(hc);
	}
	bool saw(const char* text) {
		std::lock_guard<std::mutex> lock(m);
		for (const std::string& l : lines)
			if (l.find(text) != std::string::npos)
				return true;
		return false;
	}
};

} // namespace

void Test_LockstepGuest()
{
	LoadBCP("data.bcp");
	// the save game for the network test's host (a process of its own: its first game is that save's)
	if (getenv("WKB_LS_MAKESAVE")) {
		NetLocalBuffer q1, q2;
		NetLocalLink a(&q1, &q2), b(&q2, &q1);
		NetNullLink other;
		Server server;
		server.addClient(&a);
		server.addClient(&other);
		QuickSkirmishMenu skirmish;
		SetUpSkirmish(server, skirmish);
		// WKB_LS_SAVE_STEPS=<n> (600 by default): a longer game, both players played by AI Generals
		// until the save and humans' again in it (a guest who joins late gets a game of that size)
		const int saveSteps = getenv("WKB_LS_SAVE_STEPS") && *getenv("WKB_LS_SAVE_STEPS") ? atoi(getenv("WKB_LS_SAVE_STEPS")) : 600;
		const bool byAI = saveSteps > 600;
		const GameObjBlueprint* generals[2] = {
			server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_PLAYER, "Belisar The Hammer Kingmaker"),
			server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_PLAYER, "Lady Elinor Kingmaker") };
		const uint32_t humans[2] = { 1027, 1030 };
		if (byAI)
			for (int i = 0; i < 2; i++)
				if (ServerGameObject* p = server.findObject(humans[i]); p && generals[i])
					server.takeOverByAI(p, generals[i]);
		for (int i = 0; i < saveSteps; i++) {
			server.timeManager.pendingMs = server.timeManager.stepMs;
			if (server.timeManager.step())
				server.simulate();
			Drain(b);
		}
		// (as a guest taking an AI's place: the human's blueprint, the AI stopped)
		if (byAI)
			for (uint32_t id : humans)
				if (ServerGameObject* p = server.findObject(id); p && server.humanBlueprints.count(id)) {
					p->convertTo(server.humanBlueprints[id]);
					p->aiController = AIController(p);
					server.humanBlueprints.erase(id);
				}
		// the humans' names, as a lobby's save has them (a save game's lobby finds its players by them)
		if (ServerGameObject* p = server.findObject(1027)) p->setName("Host");
		if (ServerGameObject* p = server.findObject(1030)) p->setName("Guest");
		const std::string path = PathToUtf8(g_userPath / "saved" / "Save_Games" / SAVE_NAME);
		printf("LSGUEST save made: %s %d\n", path.c_str(), (int)server.saveGame(path.c_str()));
		fflush(stdout);
		return;
	}
	const uint32_t lagMs = getenv("WKB_LS_LAG_MS") ? (uint32_t)atoi(getenv("WKB_LS_LAG_MS")) : 0;
	const uint32_t jitterMs = getenv("WKB_LS_JITTER_MS") ? (uint32_t)atoi(getenv("WKB_LS_JITTER_MS")) : 0;
	// WKB_LS_NO_PACE=1: no buffer of turns in hand (the pace as before, to compare)
	if (getenv("WKB_LS_NO_PACE") && *getenv("WKB_LS_NO_PACE"))
		g_settings["lockstepPaceBuffer"] = false;
	const char* portText = getenv("WKB_LS_PORT");
	const std::string name = getenv("WKB_LS_NAME") ? getenv("WKB_LS_NAME") : "guest";
	const uint32_t quitAt = getenv("WKB_LS_QUIT_AT") ? (uint32_t)atoi(getenv("WKB_LS_QUIT_AT")) : UINT32_MAX;
	const uint32_t nudgeAt = getenv("WKB_LS_NUDGE_AT") ? (uint32_t)atoi(getenv("WKB_LS_NUDGE_AT")) : UINT32_MAX;
	const bool late = getenv("WKB_LS_LATE") != nullptr;
	// WKB_LS_STALLS="<step>:<ms>,...": at that step the whole computer stops that long (nothing
	// served, as a frozen window or a busy disk)
	std::vector<std::pair<uint32_t, uint32_t>> stalls;
	if (const char* text = getenv("WKB_LS_STALLS"))
		for (const char* p = text; *p;) {
			uint32_t step = 0, ms = 0;
			int used = 0;
			if (sscanf(p, "%u:%u%n", &step, &ms, &used) != 2)
				break;
			stalls.emplace_back(step, ms);
			p += used;
			if (*p == ',')
				p++;
		}
	if (!portText) {
		printf("LSGUEST %s: no WKB_LS_PORT\n", name.c_str());
		return;
	}
	const std::string hostAddress = std::string("127.0.0.1:") + portText;
	// WKB_LS_FIRST_PORT: the first try goes there (a port that doesn't answer), the next ones to the host
	const char* firstPort = getenv("WKB_LS_FIRST_PORT");
	auto connp = std::make_unique<EnetGuestConnection>(std::vector<std::string>{ firstPort && *firstPort ? std::string("127.0.0.1:") + firstPort : hostAddress }, "127.0.0.1");
	NetLink* link = nullptr;
	const uint64_t start = SDL_GetTicks();
	nlohmann::json begin;
	std::string seats, startFile;
	bool seatAsked = false;
	nlohmann::json prepare;
	while (SDL_GetTicks() - start < 60000 && begin.is_null() && prepare.is_null()) {
		for (GuestConnection::Event e; (e = connp->poll()) != GuestConnection::NONE;) {
			if (e == GuestConnection::CONNECTED) {
				link = connp->link();
				printf("LSGUEST %s: connected\n", name.c_str());
				// as a Client does: its mods, its hello
				const std::string text = ModManifest();
				const size_t PART = 240, parts = std::max<size_t>(1, (text.size() + PART - 1) / PART);
				for (size_t i = 0; i < parts; i++) {
					const std::string piece = text.substr(i * PART, PART);
					NetPacketWriter packet(NETSRVMSG_MOD_MANIFEST);
					packet.writeUint16((uint16_t)i);
					packet.writeUint16((uint16_t)parts);
					packet.writeUint8((uint8_t)piece.size());
					packet.writeString(piece);
					link->send(packet);
				}
				NetPacketWriter hello(NETSRVMSG_LOBBY_HELLO);
				hello.writeStringZ(name);
				link->send(hello);
			}
			else if (e == GuestConnection::DISCONNECTED && !link) {
				// no answer (a busy computer's host can miss the 5-10 s ENet gives an address):
				// tried again, as a player would, while the minute lasts
				// (at once: no socket, as before ENet started itself, EnsureEnet)
				if (connp->trying() < 1000)
					printf("LSGUEST %s: the connection failed at once\n", name.c_str());
				printf("LSGUEST %s: no answer from the host after %.1f s, tries again\n", name.c_str(), (SDL_GetTicks() - start) / 1000.0);
				connp = std::make_unique<EnetGuestConnection>(std::vector<std::string>{ hostAddress }, "127.0.0.1");
				break;
			}
			else if (e == GuestConnection::DISCONNECTED) {
				printf("LSGUEST %s: disconnected before the start\n", name.c_str());
				return;
			}
		}
		// (one at a time: what comes after the start is the server's)
		while (link && link->available() && begin.is_null() && prepare.is_null()) {
			const NetPacket p = link->receive();
			const uint8_t type = p.data.empty() ? 0 : (uint8_t)p.data[0];
			if (type == NETCLIMSG_LOCKSTEP && p.data.size() > 2 && p.data[1] == 'B')
				begin = nlohmann::json::parse(p.data.substr(2), nullptr, false);
			else if (type == NETCLIMSG_LOCKSTEP && p.data.size() > 2 && p.data[1] == 'P')
				prepare = nlohmann::json::parse(p.data.substr(2), nullptr, false);
			else if (type == NETCLIMSG_LOCKSTEP && p.data.size() >= 2 && p.data[1] == 'F')
				startFile = p.data.substr(2);
			else if (type == NETCLIMSG_SEATS && p.data.size() > 3) {
				const uint8_t part = (uint8_t)p.data[1], parts = (uint8_t)p.data[2];
				if (part == 0)
					seats.clear();
				seats += std::string(p.data.c_str() + 3);
				// the first place (an AI's, a human's who left)
				if (part + 1 == parts && late && !seatAsked) {
					uint32_t id = 0;
					size_t at = 0;
					while (at < seats.size() && !id) {
						size_t end = seats.find('\n', at);
						if (end == std::string::npos) end = seats.size();
						const std::string line = seats.substr(at, end - at);
						if (line.size() > 2 && (line[0] == 'A' || line[0] == 'D') && line[1] == '|')
							id = (uint32_t)atoi(line.c_str() + line.rfind('|') + 1);
						at = end + 1;
					}
					printf("LSGUEST %s: takes place %u\n", name.c_str(), id);
					NetPacketWriter take(NETSRVMSG_TAKE_SEAT);
					take.writeUint32(id);
					link->send(take);
					seatAsked = true;
				}
			}
		}
		SDL_Delay(1);
	}
	if ((begin.is_null() || begin.is_discarded()) && (prepare.is_null() || prepare.is_discarded())) {
		printf("LSGUEST %s: no start came\n", name.c_str());
		return;
	}
	NetLocalBuffer q1, q2;
	NetLocalLink srvSide(&q1, &q2), cliSide(&q2, &q1);
	Server server;
	// a slow link from here on (its lag both ways)
	std::unique_ptr<DelayLink> slow = lagMs || jitterMs ? std::make_unique<DelayLink>(link, lagMs, jitterMs) : nullptr;
	if (slow)
		printf("LSGUEST %s: %u ms lag each way, up to %u ms more\n", name.c_str(), lagMs, jitterMs);
	const uint64_t setUpAt = SDL_GetTicks();
	// the connection kept while the level loads, as the game's own guest keeps it (QuickStartMenu's
	// netKeepAlive): a load past ENet's 60 s timeout on a busy computer (163 s while other builds
	// ran) lost the host, and the test failed at step 0
	bool lostWhileLoading = false;
	LoadingSetWorkerPump([&]() {
		for (GuestConnection::Event e; (e = connp->poll()) != GuestConnection::NONE;)
			if (e == GuestConnection::DISCONNECTED)
				lostWhileLoading = true;
	});
	// the level loads while the host loads its ('P'); then the start ('B')
	auto waitBegin = [&](nlohmann::json& out) {
		printf("LSGUEST %s: loaded the level in %.1f s, waits for the start\n", name.c_str(), (SDL_GetTicks() - setUpAt) / 1000.0);
		for (uint64_t since = SDL_GetTicks(); SDL_GetTicks() - since < 300000;) {
			if (lostWhileLoading)
				return false;
			for (GuestConnection::Event e; (e = connp->poll()) != GuestConnection::NONE;)
				if (e == GuestConnection::DISCONNECTED)
					return false;
			while (link->available()) {
				const NetPacket p = link->receive();
				if (p.data.size() > 2 && (uint8_t)p.data[0] == NETCLIMSG_LOCKSTEP && p.data[1] == 'B') {
					out = nlohmann::json::parse(p.data.substr(2), nullptr, false);
					begin = out;
					printf("LSGUEST %s: the start came %.1f s after the level\n", name.c_str(), (SDL_GetTicks() - since) / 1000.0);
					return out.is_object();
				}
			}
			SDL_Delay(2);
		}
		return false;
	};
	const bool setUp = SetUpLockstepGame(server, begin.is_object() ? begin : prepare, startFile, &srvSide, slow ? slow.get() : link, waitBegin);
	LoadingSetWorkerPump(nullptr);
	if (!setUp) {
		printf("LSGUEST %s: the start can't be read%s\n", name.c_str(), lostWhileLoading ? " (the host was lost while loading)" : "");
		return;
	}
	std::mt19937 rng((uint32_t)std::hash<std::string>()(name));
	uint32_t lastMove = 0;
	// a unit moved 1 mm before that step's hash: the host must find it at that step
	server.lockNet->beforeStep = [&server, &name, nudgeAt](uint32_t step) {
		if (step != nudgeAt)
			return;
		for (CommonGameObject* c : server.idArray)
			if (c && c->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && !((ServerGameObject*)c)->deleted) {
				c->position.x += 0.001f;
				printf("LSGUEST %s: moved unit %u by 1 mm at step %u\n", name.c_str(), c->id, step);
				break;
			}
	};
	// WKB_LS_BOGUS_ACKS=1: 300 steps after it caught up, a changed client's acknowledgements: a
	// step played far past the turns sent, hashes of steps never sent nor hashed (the host neither
	// waits for it nor keeps them)
	const bool bogusAcks = getenv("WKB_LS_BOGUS_ACKS") && *getenv("WKB_LS_BOGUS_ACKS");
	uint32_t bogusAt = 0;
	uint64_t goneAt = 0;
	uint32_t paceFrom = 0, paceSteps = 0, hitches = 0, worstGap = 0;
	uint64_t lastStepAt = 0;
	bool paceReported = false;
	while (SDL_GetTicks() - start < 600000) {
		for (GuestConnection::Event e; (e = connp->poll()) != GuestConnection::NONE;)
			if (e == GuestConnection::DISCONNECTED && !goneAt)
				goneAt = SDL_GetTicks();
		// (the connection's end after the packets before it, which the lag holds)
		if (goneAt && SDL_GetTicks() - goneAt > lagMs + jitterMs + 50)
			server.lockNet->hostGone = true;
		Server::LockNet& ln = *server.lockNet;
		if (slow)
			slow->pump();
		static bool reported = false;
		if (!reported && ln.caughtUp && begin.value("catchUp", false)) {
			reported = true;
			const double s = (SDL_GetTicks() - setUpAt) / 1000.0;
			printf("LSGUEST %s: caught up %u steps in %.1f s (%.0f steps a second)\n", name.c_str(), ln.step, s, ln.step / std::max(0.001, s));
		}
		if (ln.step >= quitAt) {
			printf("LSGUEST %s: leaves at step %u, hash %016llx\n", name.c_str(), ln.step, (unsigned long long)server.stateHash());
			break;
		}
		if (!stalls.empty() && ln.step >= stalls.front().first) {
			printf("LSGUEST %s: stalls %u ms at step %u\n", name.c_str(), stalls.front().second, ln.step);
			fflush(stdout);
			SDL_Delay(stalls.front().second);
			stalls.erase(stalls.begin());
		}
		const uint32_t before = server.lockNet->step;
		const uint64_t tickAt = SDL_GetTicks();
		server.tick();
		Drain(cliSide);
		// the pace (steps 200 to 1000, before the pause; caught up): the longest gaps between steps
		if (server.lockNet->step != before && ln.caughtUp && !server.timeManager.paused) {
			const uint64_t now = SDL_GetTicks();
			if (ln.step >= 200 && ln.step < 1000 && lastStepAt) {
				const uint32_t gap = (uint32_t)(now - lastStepAt);
				const uint32_t played = ln.step - before;
				// (a gap's steps: at 20 ms each a gap of 60 ms is one the eye sees)
				if (gap > 60 + 20 * (played - 1)) {
					hitches++;
					if (getenv("WKB_LS_PACE_TRACE"))
						printf("LSGUEST %s: gap %u ms before step %u (%u played), %u in hand, budget %u, tick took %u ms\n", name.c_str(), gap, ln.step,
							played, ln.received - ln.step, ln.budgetMs, (uint32_t)(SDL_GetTicks() - tickAt));
				}
				worstGap = std::max(worstGap, gap);
				paceSteps += played;
				if (!paceFrom)
					paceFrom = ln.step;
			}
			lastStepAt = now;
		}
		if (!paceReported && ln.step >= 1000 && paceSteps) {
			paceReported = true;
			printf("LSGUEST %s: pace steps %u-%u: %u hitches over 60 ms, the longest gap %u ms; ran out of turns %u times, keeps %u in hand\n",
				name.c_str(), paceFrom, ln.step, hitches, worstGap, ln.starvations, ln.bufferTarget);
		}
		if (bogusAcks && ln.caughtUp && !bogusAt)
			bogusAt = ln.step + 300;
		if (bogusAt && ln.step >= bogusAt && bogusAt != UINT32_MAX) {
			bogusAt = UINT32_MAX;
			for (uint32_t i = 0; i < 3000; i++) {
				std::string packet(1, (char)NETSRVMSG_LOCKSTEP);
				packet += 'A';
				auto put = [&packet](uint64_t v, int bytes) { for (int k = 0; k < bytes; k++) packet += (char)(v >> (8 * k)); };
				put(i % 2 ? UINT32_MAX - 5 : ln.step + 1000000, 4);
				put(1, 1);
				put(i % 3 == 0 ? (ln.step + 100000 + i) / 10 * 10 : i % 3 == 1 ? ln.step / 10 * 10 + 3 : (uint64_t)(UINT32_MAX / 10 - i) * 10, 4);
				put(0x1234567800000000ull + i, 8);
				put(0, 4);
				(slow ? (NetLink*)slow.get() : link)->send(NetPacket(packet));
			}
			// (none of a step played: a wrong hash of one is out of sync, as it should be)
			printf("LSGUEST %s: sent 3000 changed acknowledgements at step %u\n", name.c_str(), ln.step);
		}
		// its own units moved now and then (once it plays: caught up)
		if (ln.caughtUp && ln.step / 120 != lastMove / 120) {
			lastMove = ln.step;
			SendMove(server, cliSide, OwnIndex(server), rng);
		}
		if (ln.stopped) {
			printf("LSGUEST %s: stopped at step %u: %s\n", name.c_str(), ln.desyncStep, ln.stopReason.c_str());
			break;
		}
		SDL_Delay(0);
	}
	printf("LSGUEST %s: end at step %u, %llu hashes, client %d\n", name.c_str(), server.lockNet->step,
		(unsigned long long)server.lockNet->hashes.size(), OwnIndex(server));
	connp->close();
	fflush(stdout);
}

void Test_LockstepNet()
{
	LoadBCP("data.bcp");
	const nlohmann::json cfg = g_settings.value("lockstepNet", nlohmann::json::object());
	const uint32_t total = cfg.value("steps", 6000u), quitAt = cfg.value("quitAt", 1800u), rejoinAt = cfg.value("rejoinAt", 2400u);
	const uint32_t nudgeAt = cfg.value("nudgeAt", 4000u);
	uint16_t port = (uint16_t)(27100 + SDL_GetTicks() % 700);
	// the guests at the game's pace (as in a game); the host, after A's pace is measured, as
	// fast as they follow
	g_settings["lockstepRealtime"] = cfg.value("realtime", true);
	bool ok = true;
	// the host's pause counted against its player; its speed change refused (a multiplayer game)
	bool pauseCounted = false, speedKept = false;
	auto check = [&](const char* what, bool good) {
		printf("LSNET %s %d\n", what, (int)good);
		ok &= good;
	};
	// (the next ones when it is taken: other test runs on this computer use ports of this range)
	EnetHostTransport transport;
	bool opened = false;
	for (int tries = 0; tries < 20; tries++) {
		if ((opened = transport.open("127.0.0.1", port)))
			break;
		transport.close();
		port = (uint16_t)(27100 + (port - 27100 + 37) % 700);
	}
	if (!opened) {
		check("the port opens", false);
		return;
	}
	// a port that never answers (bound, never read): guest C tries it first, as a host too busy
	// to answer in time, and must try the host again
	ENetSocket deaf = enet_socket_create(ENET_SOCKET_TYPE_DATAGRAM);
	ENetAddress deafAddress{};
	enet_address_set_host(&deafAddress, "127.0.0.1");
	deafAddress.port = 0;
	uint16_t deafPort = 0;
	if (deaf != ENET_SOCKET_NULL && enet_socket_bind(deaf, &deafAddress) == 0 && enet_socket_get_address(deaf, &deafAddress) == 0)
		deafPort = deafAddress.port;
	char* program = nullptr;
	_get_pgmptr(&program);
	const std::string exe = program ? program : "wkbai.exe";
	auto spawn = [&](Child& c, const char* name, bool late, uint32_t quit, uint32_t nudge, uint32_t lag = 0, const std::string& stalls = std::string()) {
		_putenv_s("WKB_LS_STALLS", stalls.c_str());
		_putenv_s("WKB_TEST", "LockstepGuest");
		_putenv_s("WKB_LS_MAKESAVE", "");
		_putenv_s("WKB_LS_LAG_MS", lag ? std::to_string(lag).c_str() : "");
		_putenv_s("WKB_LS_JITTER_MS", std::string(name) == "A" ? std::to_string(getenv("WKB_LS_JITTER_A") ? atoi(getenv("WKB_LS_JITTER_A")) : cfg.value("jitterMs", 0)).c_str() : "");
		_putenv_s("WKB_LS_PORT", std::to_string(port).c_str());
		_putenv_s("WKB_LS_FIRST_PORT", std::string(name) == "C" && deafPort ? std::to_string(deafPort).c_str() : "");
		_putenv_s("WKB_LS_NAME", name);
		_putenv_s("WKB_LS_LATE", late ? "1" : "");
		_putenv_s("WKB_LS_BOGUS_ACKS", std::string(name) == "C" ? "1" : "");
		_putenv_s("WKB_LS_QUIT_AT", quit == UINT32_MAX ? "" : std::to_string(quit).c_str());
		_putenv_s("WKB_LS_NUDGE_AT", nudge == UINT32_MAX ? "" : std::to_string(nudge).c_str());
		c.start(exe, name);
	};
	// WKB_LS_FROM_SAVE: the game starts from a save game (made by a child first)
	const bool fromSave = getenv("WKB_LS_FROM_SAVE") != nullptr;
	// B gets the game as it is when it joins (a snapshot, Server::lockstepSendJoins), the AI
	// General that took A's player included; WKB_LS_REPLAY_JOIN=1: every turn from the start
	// instead ("lockstepSnapshotJoins" off)
	const bool snapshotJoin = getenv("WKB_LS_REPLAY_JOIN") == nullptr;
	g_settings["lockstepSnapshotJoins"] = snapshotJoin;
	if (fromSave) {
		Child maker;
		_putenv_s("WKB_TEST", "LockstepGuest");
		_putenv_s("WKB_LS_MAKESAVE", "1");
		maker.start(exe, "save");
		maker.finish();
		check("the save game made", maker.saw("LSGUEST save made:") && maker.saw(" 1\n"));
		_putenv_s("WKB_LS_MAKESAVE", "");
	}
	const uint32_t lagA = cfg.value("lagMs", 120u);
	Child a, b, c;
	// A stalls 3 s at step 1600 (the game waits for it, it catches up), and at quitAt for good:
	// after "lockstepDropStalledAfter" (6 s here) it leaves the game, an AI General takes over
	g_settings["lockstepDropStalledAfter"] = 6u;
	spawn(a, "A", false, UINT32_MAX, UINT32_MAX, lagA, "1600:3000," + std::to_string(quitAt) + ":12000");

	NetLocalBuffer q1, q2;
	NetLocalLink srvSide(&q1, &q2), cliSide(&q2, &q1);
	Server server;
	server.addClient(&srvSide);
	server.buildPolicy = 0;
	std::vector<HostTransport::Event> events;
	// (those that came while the level loaded: the pump below)
	std::vector<HostTransport::Event> heldEvents;
	auto pollGuests = [&]() {
		events = std::move(heldEvents);
		heldEvents.clear();
		transport.poll(events);
		for (const HostTransport::Event& e : events) {
			if (e.type == HostTransport::Event::CONNECTED)
				server.addClient(e.link);
			else
				server.removeClient(e.link);
		}
	};
	const uint64_t start = SDL_GetTicks();
	while (server.clientLinks.size() < 2 && SDL_GetTicks() - start < 30000) {
		pollGuests();
		SDL_Delay(5);
	}
	check("guest A connects", server.clientLinks.size() == 2);
	if (server.clientLinks.size() < 2)
		return;
	// the lobby: A's hello and mods (the game set, the map, the clients: lockstep from here)
	for (uint64_t t = SDL_GetTicks(); SDL_GetTicks() - t < 1000;) {
		pollGuests();
		server.network();
		SDL_Delay(5);
	}
	// as QuickStartMenu's load: the guests' connections kept up while a long step blocks this
	// thread (the ground transitions, made once in a new user folder, take a minute)
	LoadingSetWorkerPump([&]() { transport.poll(heldEvents); });
	server.lockstepHostPrepare(fromSave ? std::string("Save_Games\\") + SAVE_NAME : std::string(LEVEL));
	QuickSkirmishMenu skirmish;
	if (fromSave) {
		// as QuickStartMenu with a save game: the lobby's settings (a save keeps its own), then
		// the saved players to their clients (applySavedPlayers)
		const std::string file = std::string("Save_Games\\") + SAVE_NAME;
		server.loadSaveGame(file.c_str());
		skirmish.changeSettingsForLevel(SAVE_NAME);
		server.timeManager.stepMs = 20;
		skirmish.applySettings(server);
		server.timeManager.unpause();
		server.setupPlayerControl(0, 1027, "Host");
		server.setupPlayerControl(1, 1030, "A");
		printf("LSNET from the save game: at %.1f s of game time\n", server.timeManager.currentTime);
		server.lockstepHostStart(skirmish.setupJson(SAVE_NAME, server.lastSeed), file);
	}
	else {
		SetUpSkirmish(server, skirmish);
		server.lockstepHostStart(skirmish.setupJson("2 Player 4 Peaks.lvl", server.lastSeed), LEVEL);
	}
	LoadingSetWorkerPump(nullptr);
	const uint32_t guestPlayer = server.clientPlayerObjects.size() > 1 && server.clientPlayerObjects[1] ? server.clientPlayerObjects[1]->id : 0;
	check("guest A has a player", guestPlayer != 0);

	Server::LockNet& ln = *server.lockNet;
	std::mt19937 rng(12345);
	uint32_t lastMove = 0;
	bool spawnedB = false;
	uint64_t comparedBeforeQuit = 0, comparedAtRejoin = 0;
	bool aiTookOver = false, bReady = false, spawnedC = false, cReady = false;
	uint32_t endAt = total;
	uint64_t lateWaitFrom = 0;
	uint64_t comparedAtC = 0;
	bool waitedForA = false, aOnAfterStall = false;
	std::set<NetLink*> offered;
	while (SDL_GetTicks() - start < 900000) {
		pollGuests();
		// a guest who said hello to the running game: its places (QuickStartMenu::joinRunningGame)
		for (size_t i = 1; i < server.clientLinks.size(); i++)
			if (server.clientInfos[i].joinedRunning && !server.clientInfos[i].refused && offered.insert(server.clientLinks[i]).second)
				server.offerSeats((int)i);
		const uint32_t hostBefore = ln.step;
		server.tick();
		// the host's pace, steps 200-1000 (at the game's speed: 800 steps are 16 s)
		{
			static uint32_t paceAt = 0, paceStart = 0, lastAt = 0, worst = 0, waits = 0, held = 0;
			const uint32_t t = SDL_GetTicks();
			// (the ticks it waited for a guest: held back by the lead it may have)
			if (ln.step >= 200 && ln.step < 1000)
				for (const Server::LockNet::Peer& p : ln.peers)
					if (p.begun && p.ready && !p.gone && p.played + server.lockstepLeadAllowed(p) < ln.step) {
						held++;
						break;
					}
			if (ln.step != hostBefore && ln.step >= 200 && ln.step < 1000) {
				if (!paceStart)
					paceStart = t, paceAt = ln.step;
				else {
					worst = std::max(worst, t - lastAt);
					if (t - lastAt > 60)
						waits++;
				}
				lastAt = t;
			}
			static bool told = false;
			if (!told && ln.step >= 1000 && paceStart) {
				told = true;
				printf("LSNET host pace steps %u-1000: %.1f s (%.1f at the game's speed), %u gaps over 60 ms, the longest %u ms; A's round trip %u ms; held back for a guest in %u ticks\n",
					paceAt, (lastAt - paceStart) / 1000.0, (1000 - paceAt) / 50.0, waits, worst, ln.peers.empty() ? 0u : ln.peers[0].rttMs, held);
			}
		}
		Drain(cliSide);
		if (ln.started && ln.step / 100 != lastMove / 100) {
			lastMove = ln.step;
			SendMove(server, cliSide, 0, rng);
		}
		// the host pauses at step 1000 for 100 steps (paused steps are turns too: a simulate()
		// without the clock), then asks for twice the speed until step 1400: refused, a
		// multiplayer game's speed stays
		static int timing = 0;
		NetLink& own = cliSide;
		if (timing == 0 && ln.step >= 1000) {
			NetPacketWriter w(NETSRVMSG_PAUSE);
			w.writeUint8(1);
			own.send(w);
			timing = 1;
			printf("LSNET host pauses at step %u, game time %.2f s\n", ln.step, server.timeManager.currentTime);
		}
		else if (timing == 1 && ln.step >= 1100) {
			const uint32_t owner = server.pauseState.owner;
			pauseCounted = owner != 0 && server.pauseLeftMs(owner) < server.pauseAllowanceMs() && server.pauseLeftMs(owner) > 0;
			printf("LSNET host's pause: player %u, %u ms of %u left\n", owner, owner ? server.pauseLeftMs(owner) : 0, server.pauseAllowanceMs());
			NetPacketWriter w(NETSRVMSG_PAUSE);
			w.writeUint8(0);
			own.send(w);
			NetPacketWriter v(NETSRVMSG_CHANGE_GAME_SPEED);
			v.writeFloat(2.0f);
			own.send(v);
			timing = 2;
			printf("LSNET host goes on at step %u, game time %.2f s, twice the speed\n", ln.step, server.timeManager.currentTime);
		}
		else if (timing == 2 && ln.step >= 1400) {
			speedKept = server.timeManager.timeSpeed == 1.0f;
			NetPacketWriter v(NETSRVMSG_CHANGE_GAME_SPEED);
			v.writeFloat(1.0f);
			own.send(v);
			timing = 3;
			printf("LSNET host back to the normal speed at step %u, game time %.2f s\n", ln.step, server.timeManager.currentTime);
		}
		if (ln.step < quitAt)
			comparedBeforeQuit = ln.hashesCompared;
		if (ln.waitingSent.find("Waiting for A") != std::string::npos)
			waitedForA = true;
		if (!aOnAfterStall && ln.step + 100 >= quitAt && ln.step < quitAt)
			for (const auto& p : ln.peers)
				if (p.id == 1 && !p.gone && p.ready && p.played > 1650)
					aOnAfterStall = true;
		if (!aiTookOver && ln.step > quitAt)
			if (ServerGameObject* p = server.findObject(guestPlayer); p && p->blueprint->name.find("Kingmaker") != std::string::npos) {
				aiTookOver = true;
				printf("LSNET guest A's player %u is %s at step %u\n", guestPlayer, p->blueprint->name.c_str(), ln.step);
			}
		if (!spawnedB && ln.step >= rejoinAt) {
			spawnedB = true;
			spawn(b, "B", true, UINT32_MAX, nudgeAt);
		}
		// B out of sync (its nudge) left the game: C joins in its place (the AI General's)
		if (!spawnedC && ln.desyncs > 0) {
			spawnedC = true;
			printf("LSNET guest B out of sync at step %u: it left, C joins at step %u\n", ln.desyncStep, ln.step);
			spawn(c, "C", true, UINT32_MAX, UINT32_MAX);
		}
		if (spawnedC && !cReady)
			for (const auto& p : ln.peers)
				if (p.id >= 3 && p.ready) {
					cReady = true;
					comparedAtC = ln.hashesCompared;
					// time for C's hashes, however late it came in
					endAt = std::max(endAt, ln.step + 500);
					printf("LSNET guest C ready at host step %u\n", ln.step);
				}
		// while B or C starts and joins, the host goes at the game's pace (flat out it would be done before)
		// (and until step 1000: A's pace measured as a game goes)
		ln.realtime = ln.step < 1000 || (spawnedB && !bReady) || (spawnedC && !cReady);
		if (!bReady)
			for (const auto& p : ln.peers)
				if (p.id >= 2 && p.ready) {
					bReady = true;
					comparedAtRejoin = ln.hashesCompared;
					printf("LSNET guest B ready at host step %u\n", ln.step);
				}
		// at the end, a guest still joining is waited for (a busy computer starts it slowly), up to a minute
		if (ln.step >= endAt && spawnedC && !cReady && !lateWaitFrom) {
			lateWaitFrom = SDL_GetTicks();
			printf("LSNET host at its end step %u: C still joining, waits up to a minute\n", ln.step);
		}
		if (ln.stopped || (ln.step >= endAt && !(spawnedC && !cReady && SDL_GetTicks() - lateWaitFrom < 60000)))
			break;
		SDL_Delay(0);
	}
	// C's changed acknowledgements: nothing kept of them, C not waited for
	size_t cHashes = SIZE_MAX;
	bool cStayed = false;
	for (const auto& p : ln.peers)
		if (p.id >= 3 && !p.relay) {
			cHashes = p.hashes.size();
			cStayed = !p.gone && !p.tooSlow && p.played <= ln.closed;
		}
	printf("LSNET C's hashes kept at the end: %zu\n", cHashes);
	check("C's changed acknowledgements kept nothing", cHashes < 50);
	check("C stayed in the game", cStayed);
	printf("LSNET host end at step %u: %llu hashes compared, stopped %d (%s)\n", ln.step, (unsigned long long)ln.hashesCompared, (int)ln.stopped, ln.stopReason.c_str());
	check("guests' hashes compared before A left", comparedBeforeQuit >= quitAt / ln.hashEvery / 2);
	check("an AI General took A's player over", aiTookOver);
	check("guest B caught up", bReady);
	check("B's hashes compared once it was there", ln.hashesCompared > comparedAtRejoin + 20);
	const uint32_t expected = (nudgeAt + ln.hashEvery - 1) / ln.hashEvery * ln.hashEvery;
	check("B's nudge found at its step", ln.desyncs == 1 && ln.desyncStep == expected);
	check("the game went on without B", !ln.stopped && ln.step >= total);
	check("C joined in B's place", cReady);
	check("C's hashes compared once it was there", ln.hashesCompared > comparedAtC + 20);
	check("the host's pause counted against its player", pauseCounted);
	check("the speed stayed (a multiplayer game)", speedKept);
	// the guests end on their own (A left, B stopped)
	for (auto& p : ln.peers)
		if (p.link && !p.gone)
			p.link->disconnect(true);
	for (uint64_t t = SDL_GetTicks(); SDL_GetTicks() - t < 2000;) {
		pollGuests();
		SDL_Delay(5);
	}
	const int codeA = a.finish(), codeB = spawnedB ? b.finish() : -1, codeC = spawnedC ? c.finish() : -1;
	check("the host waited for A while it stalled", waitedForA);
	check("A played on after its first stall", aOnAfterStall);
	check("A held the game back too long and left it", a.saw("held the game back too long") && a.saw("join it again"));
	check("guest B played and stopped out of sync", b.saw("out of sync") && b.saw("join it again"));
	check("no guest's connection failed at once", !a.saw("failed at once") && !b.saw("failed at once") && !c.saw("failed at once"));
	check("guest C tried again when the first address didn't answer", !deafPort || c.saw("no answer from the host"));
	if (deaf != ENET_SOCKET_NULL)
		enet_socket_destroy(deaf);
	check("guest C started from a snapshot", !snapshotJoin || c.saw("from the host's snapshot"));
	// the host gone, C saved the game (any player can host it to play on)
	check("guest C saved the game when the host left", c.saw("the game saved to "));
	// and the save plays on: loaded here (as a player hosting it would), 500 steps
	std::string savedTo;
	{
		std::lock_guard<std::mutex> lock(c.m);
		for (const std::string& l : c.lines)
			if (size_t at = l.find("the game saved to "); at != std::string::npos)
				savedTo = l.substr(at + 18);
	}
	while (!savedTo.empty() && (savedTo.back() == '\n' || savedTo.back() == '\r'))
		savedTo.pop_back();
	if (!savedTo.empty()) {
		Server again;
		again.loadSaveGame(savedTo.c_str());
		again.timeManager.stepMs = 20;
		again.timeManager.unpause();
		size_t objects = 0;
		for (CommonGameObject* o : again.idArray)
			objects += o != nullptr;
		for (int i = 0; i < 500; i++) {
			again.timeManager.pendingMs = again.timeManager.stepMs;
			if (again.timeManager.step())
				again.simulate();
		}
		printf("LSNET C's save %s: %zu objects, at %.1f s after 500 steps\n", savedTo.c_str(), objects, again.timeManager.currentTime);
		check("C's save loads and plays on", objects > 500 && again.timeManager.currentTime > 10.0f);
	}
	printf("LSNET guest C ended with %d\n", codeC);
	// (its start the game as it was, not every turn so far, when no AI plays)
	if (snapshotJoin)
		check("guest B started from a snapshot", b.saw("from the host's snapshot"));
	else
		check("guest B played every turn from the start", !b.saw("from the host's snapshot"));
	printf("LSNET guests ended with %d and %d\n", codeA, codeB);
	printf(ok ? "LSNET all ok\n" : "LSNET FAILED\n");
	fflush(stdout);
}
