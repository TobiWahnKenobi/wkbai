// wkbai - the test of a spectator's side of the spectator relay against a relay of anyone's (a
// spectator can't tell the relay it was given from one someone else runs): what the relay sends
// is read as what a relay may send, and nothing in it ends the program, writes outside its
// folder or holds the spectator catching up for ever (docs/engine/spectator-relay.md, Security)
// Licensed under the GNU General Public License 3
//
// Needs no game data (tests/test_builtin.py). Prints "HOSTILERELAY <what>: ok|FAILED", then
// "HOSTILERELAY PASSED|FAILED".

#ifndef NOMINMAX
#define NOMINMAX // (enet.h brings windows.h)
#endif
#include "server.h"
#include "client.h"
#include "network.h"
#include "file.h"
#include "RelayProtocol.h"
#include "matchmaking/EnetTransport.h"
#include "settings.h"
#include <enet/enet.h>
#include <SDL3/SDL_timer.h>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <random>

void Test_HostileRelay()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok)
			failures++;
		printf("HOSTILERELAY %s: %s\n", what.c_str(), ok ? "ok" : "FAILED");
		fflush(stdout);
	};

	// the client, before the game starts: only a relay's packets, its challenge answered once
	{
		NetLocalBuffer b1, b2;
		NetLocalLink fromRelay(&b1, &b2), relay(&b2, &b1);
		Client client;
		client.serverLink = &fromRelay;
		client.sendRelayHello("game", "Probe");
		while (relay.available())
			relay.receive();
		const std::string challenge = Relay::Head(Relay::TO_GUEST, 'c') + std::string(Relay::NONCE_BYTES, 'n') + std::string(1, '\0');
		for (int i = 0; i < 5; i++)
			relay.send(NetPacket(challenge));
		// the host's game messages, which a relay never sends: an object of a blueprint that
		// isn't there, a parent of an object that isn't there (each ended the program)
		std::string created(1, (char)NETCLIMSG_OBJECT_CREATED);
		created += std::string(64, '\xff');
		relay.send(NetPacket(created));
		std::string parent(1, (char)NETCLIMSG_OBJECT_PARENT_SET);
		parent += std::string(16, '\x7f');
		relay.send(NetPacket(parent));
		client.tick();
		int answers = 0;
		while (relay.available()) {
			const NetPacket p = relay.receive();
			if (p.data.size() >= 2 && (uint8_t)p.data[0] == Relay::TO_RELAY && p.data[1] == 'p')
				answers++;
		}
		check(answers == 1, "5 challenges answered " + std::to_string(answers) + " times (once due)");
		check(true, "a host's game messages from the relay before the start not read");
	}

	// a long name, cut inside a letter (71 bytes and a 2-byte one): the hello cut before it, as
	// UTF-8 (the cut name made nlohmann's dump throw and ended the program)
	{
		NetLocalBuffer b1, b2;
		NetLocalLink toRelay(&b1, &b2), relay(&b2, &b1);
		Client client;
		client.serverLink = &toRelay;
		bool threw = false;
		try {
			client.sendRelayHello("game", std::string(71, 'a') + "\xc3\xbc");
		}
		catch (const std::exception&) {
			threw = true;
		}
		std::string name;
		while (relay.available()) {
			const NetPacket p = relay.receive();
			const nlohmann::json j = nlohmann::json::parse(p.data.size() > 2 ? p.data.substr(2) : std::string(), nullptr, false);
			if (j.is_object() && j.contains("name") && j["name"].is_string())
				name = j["name"].get<std::string>();
		}
		check(!threw && name == std::string(71, 'a'), "a name of 73 bytes cut at 71, where its last letter begins");
	}

	// the game's start: the host's Lua AIs kept (a recording writes them as files), file names only
	Server server;
	{
		nlohmann::json begin;
		begin["you"] = 1;
		begin["luaScripts"] = { { "../escaped", "-- out" }, { "kept", "-- in" }, { "not text", 5 }, { "", "-- no name" } };
		server.lockstepGuestClients(begin, nullptr);
		server.lockstepGuestBegin(begin);
		check(server.keptScripts.count("kept") && server.keptScripts["kept"] == "-- in", "a Lua AI of a file name kept");
		check(server.keptScripts.size() == 1, "a Lua AI named ../escaped left out, so are the nameless and the one not text");
	}

	// the stream: a turn 2^31 steps on not kept, a stop too short to hold its step read
	{
		NetLocalBuffer h1, h2;
		NetLocalLink toHost(&h1, &h2), host(&h2, &h1);
		server.lockstepGuestConnect(&toHost);
		auto turn = [](uint32_t step) {
			std::string t = Relay::Head(NETCLIMSG_LOCKSTEP, 'T');
			Relay::PutU32(t, step);
			t.append(2, '\0'); // (no messages)
			return t;
		};
		host.send(NetPacket(turn(0x80000000u)));
		host.send(NetPacket(turn(3)));
		host.send(NetPacket(Relay::Head(NETCLIMSG_LOCKSTEP, 'D') + "ab"));
		server.lockstepGuestNetwork();
		const Server::LockNet& ln = *server.lockNet;
		check(ln.received == 4 && !ln.turns.count(0x80000000u), "a turn 2^31 steps on not kept (" + std::to_string(ln.received) + " received, 4 due)");
		check(ln.stopped, "a stop of 2 bytes read");
	}

	// turns ahead from a relay: the memory they take counted once a step (one sent again
	// replaces it), and past maxHeldBytes the game stops (millions of turns of 65535 empty
	// messages, 3 bytes sent and 40 kept each, were all kept)
	{
		Server held;
		nlohmann::json begin;
		begin["you"] = 1;
		held.lockstepGuestClients(begin, nullptr);
		held.lockstepGuestBegin(begin);
		NetLocalBuffer h1, h2;
		NetLocalLink toHost(&h1, &h2), host(&h2, &h1);
		held.lockstepGuestConnect(&toHost);
		Server::LockNet& ln = *held.lockNet;
		ln.maxHeldBytes = 16u << 20;
		const uint64_t start = ln.heldBytes;
		auto turn = [](char kind, uint32_t step, uint16_t messages) {
			std::string t = Relay::Head(NETCLIMSG_LOCKSTEP, kind);
			Relay::PutU32(t, step);
			t.append((const char*)&messages, 2);
			for (uint16_t i = 0; i < messages; i++)
				t.append(3, '\0'); // (client 0, no bytes)
			return t;
		};
		host.send(NetPacket(turn('T', ln.step + 1, 10)));
		host.send(NetPacket(turn('T', ln.step + 1, 10)));
		held.lockstepGuestNetwork();
		const uint64_t once = ln.heldBytes - start;
		check(!ln.stopped && once > 0 && once < 1000, "a turn sent twice counted once (" + std::to_string(once) + " bytes)");
		for (uint32_t i = 0; i < 20 && !ln.stopped; i++) {
			host.send(NetPacket(turn('K', ln.step + 10 + i, 65535)));
			held.lockstepGuestNetwork();
		}
		check(ln.stopped && ln.stopReason.find("turns sent ahead") != std::string::npos && ln.heldBytes <= ln.maxHeldBytes,
			"turns of 65535 empty messages: the game stops past 16 MB held (" + std::to_string(ln.heldBytes >> 20) + " MB, " + ln.stopReason + ")");
	}

	// chat lines from a relay before the start: the last MAX_CHAT kept, each counted (a relay
	// sending lines without end had all kept, the lobby copying them every time)
	{
		NetLocalBuffer b1, b2;
		NetLocalLink fromRelay(&b1, &b2), relay(&b2, &b1);
		Client client;
		client.serverLink = &fromRelay;
		client.sendRelayHello("game", "Chat");
		for (int i = 0; i < 3000; i++) {
			NetPacketWriter line(NETCLIMSG_TEST);
			line.writeStringZ("line " + std::to_string(i));
			relay.send(NetPacket(line.getString()));
		}
		client.tick();
		check(client.chatMessages.size() <= Client::MAX_CHAT && client.chatTrimmed + client.chatMessages.size() == 3000
				&& client.chatMessages.back() == "line 2999",
			"3000 chat lines from a relay: the last " + std::to_string(client.chatMessages.size()) + " kept, " + std::to_string(client.chatTrimmed)
				+ " let go");
		// and none longer than a real host's: a line, a refusal, a map's title of a megabyte
		const std::string mb(1 << 20, 'm');
		const std::string z(1, '\0');
		relay.send(NetPacket(std::string(1, (char)NETCLIMSG_TEST) + "a\nb" + mb + z));
		relay.send(NetPacket(std::string(1, (char)NETCLIMSG_JOIN_REFUSED) + "no\n\xff" + mb + z));
		relay.send(NetPacket(std::string(1, (char)NETCLIMSG_MAP_OFFER) + "x.wkbai" + z + mb + z + "00" + z + std::string(8, '\0')));
		client.tick();
		const std::string& line = client.chatMessages.back();
		check(line.size() == 500 && line.rfind("a bmm", 0) == 0 && client.refusedReason.size() <= 500
				&& client.refusedReason.rfind("no \xEF\xBF\xBDm", 0) == 0 && client.mapOffer.title.size() == 200 && client.mapOffer.gamePath == "x.wkbai",
			"a relay's chat line, refusal and map title of a megabyte: " + std::to_string(line.size()) + ", " + std::to_string(client.refusedReason.size())
				+ " and " + std::to_string(client.mapOffer.title.size()) + " bytes kept");
		check(client.chatLogged.refused > 2000, "of them " + std::to_string(client.chatLogged.refused) + " not in the log");
		const int offers = client.mapOffer.serial;
		relay.send(NetPacket(std::string(1, (char)NETCLIMSG_MAP_OFFER) + mb + z + "t" + z + mb + z + std::string(8, '\0')));
		client.tick();
		check(client.mapOffer.serial == offers, "a map offered with a path and hash of a megabyte: left out");
		// the welcome's line: its game's name, host and map 100 bytes each, the delay one a host can
		// set; the host's mods: 1000 at most, their names 200 bytes
		nlohmann::json w;
		w["delay"] = 4000000000u;
		w["listing"] = { { "name", "g\n" + mb }, { "host", mb }, { "map", mb }, { "players", 2 } };
		relay.send(NetPacket(Relay::Head(Relay::TO_GUEST, 'w') + w.dump()));
		nlohmann::json list = nlohmann::json::array();
		for (int i = 0; i < 5000; i++)
			list.push_back({ { "index", i }, { "name", i ? std::string("mod") : mb }, { "logic", "none of ours" } });
		relay.send(NetPacket(Relay::Head(Relay::TO_GUEST, 'l') + nlohmann::json{ { "list", list } }.dump()));
		relay.send(NetPacket(Relay::Head(Relay::TO_GUEST, 'z')));
		client.tick();
		const std::string welcome = client.chatMessages.back();
		const nlohmann::json session = nlohmann::json::parse(client.sessionMods, nullptr, false);
		const size_t mods = session.is_object() ? session["mods"].size() : 0;
		check(welcome.size() < 450 && welcome.rfind("Watching g m", 0) == 0 && client.relayDelay == (uint32_t)Server::MAX_SPECTATOR_DELAY,
			"a relay's welcome with names of a megabyte: a line of " + std::to_string(welcome.size()) + " bytes, " + std::to_string(client.relayDelay) + " s late");
		check(mods == Client::MAX_HOST_MODS && session["mods"][0]["name"].get<std::string>().size() == 200,
			"5000 mods of a host's from a relay: " + std::to_string(mods) + " taken, a name of a megabyte cut");
	}

	// lines for the screen from a relay or host: what it waits for ('W') 1000 bytes at most, a
	// stop's reason ('D') 500, UTF-8 on one line (a megabyte of either was drawn every frame)
	{
		Server lines;
		nlohmann::json begin;
		begin["you"] = 1;
		lines.lockstepGuestClients(begin, nullptr);
		lines.lockstepGuestBegin(begin);
		NetLocalBuffer h1, h2;
		NetLocalLink toHost(&h1, &h2), host(&h2, &h1);
		lines.lockstepGuestConnect(&toHost);
		const std::string mb = std::string(1 << 20, 'w') + "\n\xff";
		host.send(NetPacket(Relay::Head(NETCLIMSG_LOCKSTEP, 'W') + "line\nbroken " + mb));
		lines.lockstepGuestNetwork();
		const std::string waiting = lines.lockNet->waitingFromHost;
		std::string stop = Relay::Head(NETCLIMSG_LOCKSTEP, 'D');
		Relay::PutU32(stop, 0);
		host.send(NetPacket(stop + "\x01\xc3" + mb));
		lines.lockstepGuestNetwork();
		const std::string reason = lines.lockstepStopped(nullptr);
		const auto oneLine = [](const std::string& t) {
			return t.find_first_of("\r\n\x01") == std::string::npos && Utf8Repaired(t) == t;
		};
		check(waiting.size() <= 1000 && waiting.rfind("line broken", 0) == 0 && oneLine(waiting) && reason.size() <= 500 && !reason.empty()
				&& oneLine(reason),
			"a relay's lines for the screen: what it waits for 1000 bytes at most, a stop's reason 500, UTF-8 on one line (" + std::to_string(waiting.size())
				+ ", " + std::to_string(reason.size()) + ")");
		// lines for the screen without end: 300 at once
		{
			Server chatty;
			NetLocalBuffer s1, s2, g1, g2;
			NetLocalLink toScreen(&s1, &s2), screen(&s2, &s1), toRelay(&g1, &g2), relay(&g2, &g1);
			chatty.lockstepGuestClients(begin, &toScreen);
			chatty.lockstepGuestBegin(begin);
			chatty.lockstepGuestConnect(&toRelay);
			for (int i = 0; i < 4000; i++)
				relay.send(NetPacket(Relay::Head(NETCLIMSG_LOCKSTEP, 'X') + "line" + std::string(1, '\0')));
			chatty.lockstepGuestNetwork();
			int got = 0;
			while (screen.available())
				if (screen.receive().data.find("line") != std::string::npos)
					got++;
			check(got >= 300 && got < 1000, "4000 lines for the screen from a relay at once: " + std::to_string(got) + " shown");
		}
		// the players' names in the start
		Server named;
		begin["peers"] = { 0, 1 };
		begin["names"] = { "Host", "n\n" + std::string(1 << 20, 'n') };
		named.lockstepGuestClients(begin, nullptr);
		named.lockstepGuestBegin(begin);
		named.lockstepGuestStart(begin, nullptr);
		check(named.clientInfos.size() == 2 && named.clientInfos[0].name == "Host" && named.clientInfos[1].name.size() == 100
				&& oneLine(named.clientInfos[1].name),
			"a player's name of a megabyte in a relay's start: 100 bytes kept");
	}

	// what a host takes from a relay: a game id only as the relay makes or takes one (in the
	// "R|<relay>|<game>|<key>" line of a guest's places, a '|' or a line break made places of
	// the relay's own), a refusal's reason cut, UTF-8 and on one line
	{
		const bool ids = Relay::ValidGameId("ab3x9kzq") && Relay::ValidGameId("My_Game-2") && !Relay::ValidGameId("")
			&& !Relay::ValidGameId("a|b") && !Relay::ValidGameId("a\nD|x|1|0|5") && !Relay::ValidGameId(std::string(33, 'a'))
			&& !Relay::ValidGameId("\xc3\xbc");
		check(ids, "game ids from a relay: letters, digits, - and _, 32 at most");
		auto refusal = [](const std::string& reason, uint32_t seconds, bool withSeconds) {
			std::string r = Relay::Head(NETCLIMSG_RELAY, 'r') + reason + std::string(1, '\0');
			if (withSeconds)
				Relay::PutU32(r, seconds);
			return r;
		};
		uint32_t retry = 99;
		const std::string a = Server::relayRefusalReason(refusal("The relay is full", 60, true), retry);
		const bool full = a == "The relay is full" && retry == 60;
		const std::string b = Server::relayRefusalReason(refusal("line\nRELAY forged\x01 \xff" + std::string(1000000, 'x'), 1, true), retry);
		const bool cleaned = b.size() <= 200 && b.find('\n') == std::string::npos && b.find('\x01') == std::string::npos
			&& Utf8Repaired(b) == b && b.rfind("line RELAY forged  ", 0) == 0 && retry == 5;
		const std::string c = Server::relayRefusalReason(Relay::Head(NETCLIMSG_RELAY, 'r'), retry);
		const bool empty = c == "(no reason given)" && retry == 0;
		const std::string e = Server::relayRefusalReason(refusal("Wrong relay key", 0, false) + "\x05", retry);
		const bool cut = e == "Wrong relay key" && retry == 0;
		check(full && cleaned && empty && cut, "a relay's refusal: its reason cut to 200 bytes of UTF-8 on one line, its seconds 5-3600 (\"" + b.substr(0, 40) + "\")");
	}

	// a path from text that isn't UTF-8 (a host mod file's or a map's name from a relay): its bad
	// bytes as U+FFFD, no exception (on Windows the path threw, ending the program)
	{
		const std::string bad[] = { "a\xff.txt", "cut\xc3", "\xed\xa0\x80surrogate", "\xc0\xafoverlong", "\xf4\x90\x80\x80past" };
		bool threw = false;
		for (const std::string& b : bad)
			try {
				(void)PathFromUtf8(b).u8string();
			}
			catch (const std::exception&) {
				threw = true;
			}
		const bool repaired = Utf8Repaired("a\xff.txt") == "a\xEF\xBF\xBD.txt" && Utf8Repaired("\xc0\xafq") == "\xEF\xBF\xBD\xEF\xBF\xBDq"
			&& Utf8Repaired("ok \xc3\xbc \xe2\x82\xac \xf0\x9f\x98\x80") == "ok \xc3\xbc \xe2\x82\xac \xf0\x9f\x98\x80";
		check(!threw && repaired, "paths from text that isn't UTF-8: its bad bytes as U+FFFD, no exception");
	}

	// a host's mod files from a relay: no name Windows takes as a device (CON, COM1.txt: the
	// console, a serial port) or won't make; no more than MAX_HOST_MOD_FILES of them
	{
		const char* const bad[] = { "CON", "dir/nul.txt", "Com1.lua", "lpt9", "AUX .txt", "COM\xC2\xB9", "conin$", "a.", "dir /b", "q?x", "dir//b",
			"./a", "a\x01b", "x:y", "", "../a" };
		const char* const good[] = { "a.lua", "dir/b.txt", "console.lua", "com10.txt", "nul2", "CONX/a", "lpt", "data/aux_a.gsf", "\xC3\xBC.lua" };
		bool badOk = true, goodOk = true;
		for (const char* p : bad)
			if (Client::HostModPathOk(p)) {
				badOk = false;
				printf("RelayGuestTest: taken: %s\n", p);
			}
		for (const char* p : good)
			if (!Client::HostModPathOk(p)) {
				goodOk = false;
				printf("RelayGuestTest: refused: %s\n", p);
			}
		// (one part, for the host's Lua AIs and its map's folder: no folder in it)
		const bool parts = !FileNameOk("a/b") && !FileNameOk("a\\b") && !FileNameOk("..") && !FileNameOk("Nul.lua") && FileNameOk("ai.lua");
		check(badOk && goodOk && parts, "a host's file names: devices (CON, COM1.txt, ...) and what Windows won't make refused, others taken");
		std::error_code ec;
		std::filesystem::remove_all(g_userPath / "HostMods", ec);
		Client client;
		client.hostModFiles = Client::MAX_HOST_MOD_FILES - 1;
		client.writeHostModFile("0", "last.txt", 0, "x");
		client.writeHostModFile("0", "past.txt", 0, "x");
		check(std::filesystem::exists(g_userPath / "HostMods" / "0" / "last.txt", ec) && !std::filesystem::exists(g_userPath / "HostMods" / "0" / "past.txt", ec),
			"a host's mod files: " + std::to_string(Client::MAX_HOST_MOD_FILES) + " at most");
		check(!client.hostModsFailed.empty(), "a host's mods with files left out: not joined with");
		// one that can't be written (a folder in its place, as a full disk): not joined with them;
		// a file of an earlier game's mods gone with the first one written
		std::filesystem::create_directories(g_userPath / "HostMods" / "7", ec);
		std::ofstream(g_userPath / "HostMods" / "7" / "stale.txt") << "x";
		Client second;
		second.writeHostModFile("0", "a/whole.txt", 0, "x");
		const bool stale = std::filesystem::exists(g_userPath / "HostMods" / "7" / "stale.txt", ec), wholeOk = second.hostModsFailed.empty();
		std::filesystem::create_directories(g_userPath / "HostMods" / "0" / "blocked.txt", ec);
		second.writeHostModFile("0", "blocked.txt", 0, "x");
		check(!stale && wholeOk && second.hostModsFailed.find("blocked.txt") != std::string::npos,
			"a host's mod file that can't be written: said, an earlier game's files gone");
		std::filesystem::remove_all(g_userPath / "HostMods", ec);
	}

	// the AI General files a relay sends: parts with no end kept 64 MB at most (a host's are a few
	// kB; a relay's of 1100 parts of 64 kB each were all kept)
	{
		NetLocalBuffer b1, b2;
		NetLocalLink fromRelay(&b1, &b2), relay(&b2, &b1);
		Client client;
		client.serverLink = &fromRelay;
		client.sendRelayHello("game", "Probe");
		auto filePart = [](uint8_t part, const std::string& name, size_t bytes) {
			std::string p(1, (char)NETCLIMSG_GAME_SET_FILE);
			p += std::string("\0\0\x01\0", 4); // (file 0 of 1)
			p.push_back((char)part);
			p.push_back((char)255); // (of 255 parts: never the last)
			return p + name + std::string(1, '\0') + std::string(bytes, 'g') + std::string(1, '\0');
		};
		relay.send(NetPacket(filePart(0, "endless.gsf", 1000)));
		for (int i = 0; i < 1100; i++) {
			relay.send(NetPacket(filePart(1, "endless.gsf", 64 * 1024)));
			if (i % 100 == 99)
				client.tick();
		}
		client.tick();
		size_t kept = 0;
		for (const auto& [name, text] : client.hostFiles)
			kept += text.size();
		check(kept <= (64u << 20) && client.hostFilesOver, "AI General file parts with no end: " + std::to_string(kept >> 20) + " MB kept (64 at most)");
		client.hostFilesOver = false;
		relay.send(NetPacket(filePart(1, std::string(1 << 20, 'n'), 10)));
		client.tick();
		size_t longest = 0;
		for (const auto& [name, text] : client.hostFiles)
			longest = std::max(longest, name.size());
		check(longest <= 256 && client.hostFilesOver, "an AI General file with a name of a megabyte left out");
	}

	// fuzz: packets a relay may send, with fields random, cut short or added to (WKB_FUZZ_SEED,
	// else 1), to the client before the start and to the game's guest after it: no end of the
	// program, no file outside HostMods
	{
		const char* seedText = getenv("WKB_FUZZ_SEED");
		const uint32_t seed = seedText ? (uint32_t)strtoul(seedText, nullptr, 10) : 1u;
		std::mt19937 rng(seed);
		auto below = [&rng](size_t n) { return n ? (size_t)(rng() % n) : (size_t)0; };
		auto bytes = [&](size_t n) {
			std::string s(n, '\0');
			for (char& ch : s)
				ch = (char)rng();
			return s;
		};
		auto json = [&]() -> std::string {
			static const char* const SAMPLES[] = { "{}", "[]", "null", "5", "\"x\"", "{\"delay\": -1}", "{\"delay\": \"x\", \"listing\": []}",
				"{\"listing\": {\"name\": 5, \"players\": \"x\"}}", "{\"listing\": {\"name\": \"n\", \"host\": [1], \"players\": 1e300}}",
				"{\"customOrder\": 1, \"list\": [1, \"x\", {\"index\": \"y\", \"logic\": 5}]}", "{\"list\": {\"a\": 1}}",
				"{\"list\": [{\"index\": 4294967296, \"name\": null}]}", "{\"delay\": 1e30}" };
			return SAMPLES[below(sizeof(SAMPLES) / sizeof(SAMPLES[0]))];
		};
		auto changed = [&](std::string p) {
			switch (below(5)) {
			case 0: if (!p.empty()) p[below(p.size())] = (char)rng(); break;
			case 1: p.resize(below(p.size() + 1)); break;
			case 2: p += bytes(below(20)); break;
			}
			return p;
		};
		static const char* const PATHS[] = { "a.gsf", "dir/b.txt", "../fuzz-escaped.txt", "../../fuzz-escaped.txt", "/fuzz-escaped.txt",
			"C:/fuzz-escaped.txt", "a\\..\\..\\fuzz-escaped.txt", "", "dir/", "x:y" };
		std::error_code ec;
		std::filesystem::remove(g_userPath / "fuzz-escaped.txt", ec);
		std::filesystem::remove(g_userPath / "HostMods" / "fuzz-escaped.txt", ec);
		NetLocalBuffer b1, b2;
		NetLocalLink fromRelay(&b1, &b2), relay(&b2, &b1);
		Client client;
		client.serverLink = &fromRelay;
		client.sendRelayHello("game", "Fuzz");
		static const char RELAY_KINDS[] = "clfzwHSqnx";
		for (int i = 0; i < 4000; i++) {
			std::string p;
			switch (below(8)) {
			case 0: case 1: { // the relay's own
				const char kind = RELAY_KINDS[below(sizeof(RELAY_KINDS) - 1)];
				p = Relay::Head(Relay::TO_GUEST, kind);
				if (kind == 'c')
					p += bytes(Relay::NONCE_BYTES) + (below(2) ? std::string("00ff") : bytes(below(40)));
				else if (kind == 'f') {
					Relay::PutU32(p, below(3) ? (uint32_t)below(4) : (uint32_t)rng());
					Relay::PutU64(p, ((uint64_t)rng() << 32) | rng());
					p += std::string(PATHS[below(sizeof(PATHS) / sizeof(PATHS[0]))]) + std::string(1, '\0') + bytes(below(200));
				}
				else
					p += below(3) ? json() : bytes(below(60));
				break;
			}
			case 2: // a chat line, a refusal
				p = std::string(1, (char)(below(2) ? NETCLIMSG_TEST : NETCLIMSG_JOIN_REFUSED)) + bytes(below(300));
				break;
			case 3: { // an AI General file's part
				p = std::string(1, (char)NETCLIMSG_GAME_SET_FILE);
				for (int k = 0; k < 6; k++)
					p.push_back(k < 4 ? (char)below(3) : (char)below(4));
				p += std::string(below(2) ? "g.gsf" : "..\\h.gsf") + std::string(1, '\0') + bytes(below(100)) + std::string(1, '\0');
				break;
			}
			case 4: // the map's offer, a part
				p = std::string(1, (char)(below(2) ? NETCLIMSG_MAP_OFFER : NETCLIMSG_MAP_FILE)) + bytes(below(120));
				break;
			case 5: { // the game's start and what a host's game sends (not read from a relay)
				static const char LOCKSTEP_KINDS[] = "BPFTKDWX";
				p = Relay::Head(NETCLIMSG_LOCKSTEP, LOCKSTEP_KINDS[below(sizeof(LOCKSTEP_KINDS) - 1)]) + (below(2) ? json() : bytes(below(40)));
				break;
			}
			default:
				p = bytes(1 + below(80));
				break;
			}
			relay.send(NetPacket(changed(p)));
			if (i % 16 == 15) {
				client.tick();
				// (the start goes to QuickStartMenu, which isn't here: the client reads on)
				client.lockstepBegin.clear();
				client.lockstepPrepare.clear();
				while (relay.available())
					relay.receive();
			}
		}
		client.tick();
		check(!std::filesystem::exists(g_userPath / "fuzz-escaped.txt", ec) && !std::filesystem::exists(g_userPath / "HostMods" / "fuzz-escaped.txt", ec),
			"fuzz (seed " + std::to_string(seed) + "), the client before the start: no host mod file outside its folder");
		std::filesystem::remove_all(g_userPath / "HostMods", ec);

		// the game's guest: turns of random messages and steps, stops, waits, lines
		NetLocalBuffer h1, h2;
		NetLocalLink toHost(&h1, &h2), host(&h2, &h1);
		server.lockstepGuestConnect(&toHost);
		for (int i = 0; i < 4000; i++) {
			std::string p;
			const size_t what = below(6);
			if (what < 3) {
				p = Relay::Head(NETCLIMSG_LOCKSTEP, below(2) ? 'T' : 'K');
				for (size_t t = 1 + below(3); t > 0; t--) {
					Relay::PutU32(p, below(4) ? server.lockNet->step + (uint32_t)below(50) : (uint32_t)rng());
					const size_t count = below(4);
					p.push_back((char)count);
					p.push_back(below(8) ? 0 : (char)rng());
					for (size_t m = 0; m < count; m++) {
						p.push_back((char)(below(2) ? 0xFF : below(4)));
						const size_t length = below(30);
						p.push_back((char)length);
						p.push_back(0);
						p += (below(2) ? std::string(1, "JLNP"[below(4)]) : std::string()) + bytes(length);
					}
				}
			}
			else if (what == 3)
				p = Relay::Head(NETCLIMSG_LOCKSTEP, "DWX"[below(3)]) + bytes(below(30));
			else if (what == 4) {
				p = Relay::Head(Relay::TO_GUEST, below(2) ? 'H' : 'S');
				p += bytes(below(100));
			}
			else
				p = bytes(below(40));
			host.send(NetPacket(changed(p)));
			if (i % 16 == 15) {
				server.lockstepGuestNetwork();
				while (host.available())
					host.receive();
			}
		}
		server.lockstepGuestNetwork();
		check(true, "fuzz (seed " + std::to_string(seed) + "), the game's guest: read to the end");
	}

	// the host's side: a relay that takes the connection, refuses the game for now and falls
	// silent, and one whose name isn't found: no tick of the players' game waits for either (the
	// first held it 1 s each time, the second as long as the name server took)
	enet_initialize();
	for (const bool named : { false, true }) {
		const nlohmann::json before = g_settings;
		ENetAddress at;
		enet_address_set_host(&at, "127.0.0.1");
		at.port = 0;
		ENetHost* silent = enet_host_create(&at, 4, 2, 0, 0);
		enet_socket_get_address(silent->socket, &at);
		g_settings["spectatorRelay"] = named ? std::string("relay.invalid") : "127.0.0.1:" + std::to_string(at.port);
		{
			Server server;
			server.lockNet = std::make_unique<Server::LockNet>();
			server.lockNet->host = true;
			server.allowSpectators = true;
			server.spectatorMode = 1;
			NetLocalBuffer b1, b2;
			NetLocalLink toScreen(&b1, &b2), screen(&b2, &b1);
			server.clientLinks.push_back(&toScreen);
			uint64_t longest = 0;
			const auto timed = [&](auto&& f) {
				const uint64_t from = SDL_GetTicks();
				f();
				longest = std::max(longest, SDL_GetTicks() - from);
			};
			timed([&]() { server.relayHostStart(); });
			const std::string wanted = named ? "relay.invalid" : "refused the game for now: full; trying again in 5 s";
			// (the refused host tries again: silent 2 s after each no, two of them)
			const int noes = named ? 0 : 2;
			int refused = 0;
			uint64_t refusedAt = 0;
			bool said = false;
			const uint64_t from = SDL_GetTicks();
			uint64_t saidAt = 0;
			// (1.5 s more once it's said: the connection left, let go)
			while (SDL_GetTicks() - from < 30000 && (!said || SDL_GetTicks() - saidAt < 1500)) {
				ENetEvent event;
				while (refused < noes && (!refused || SDL_GetTicks() - refusedAt > 2000) && enet_host_service(silent, &event, 0) > 0)
					if (event.type == ENET_EVENT_TYPE_RECEIVE) {
						enet_packet_destroy(event.packet);
						std::string no = Relay::Head(Relay::TO_GUEST, 'r') + "full" + std::string(1, '\0');
						Relay::PutU32(no, 5);
						enet_peer_send(event.peer, 0, enet_packet_create(no.data(), no.size(), ENET_PACKET_FLAG_RELIABLE));
						enet_host_flush(silent);
						refused++;
						refusedAt = SDL_GetTicks();
						break;
					}
				timed([&]() { server.relayHostTick(); });
				const std::string status = server.relayInfo().status;
				if (!said && refused == noes && SDL_GetTicks() - refusedAt > 100 && status.find(wanted) != std::string::npos && status.find("trying again") != std::string::npos) {
					said = true;
					saidAt = SDL_GetTicks();
				}
				SDL_Delay(5);
			}
			timed([&]() { server.relayHostEnd(); });
			check(said && longest < 400, std::string(named ? "a relay's name that isn't found" : "a relay that refuses the host and falls silent")
				+ ": the host's game waits " + std::to_string(longest) + " ms at most");
			int lines = 0;
			while (screen.available())
				if (screen.receive().data.find("trying again") != std::string::npos)
					lines++;
			if (!named)
				check(refused == 2 && lines == 1, "a relay that refuses the host " + std::to_string(refused) + " times: " + std::to_string(lines) + " line in the host's chat");
			server.clientLinks.clear();
		}
		enet_host_destroy(silent);
		g_settings = before;
	}

	// the relay's address as typed: its own port unless it has one, and who reaches it
	{
		bool ports = true, kinds = true;
		for (const auto& [text, wanted] : std::map<std::string, std::string>{ { "relay.example.org", "relay.example.org:1235" }, { " relay.example.org ", "relay.example.org:1235" },
				 { "relay.example.org:", "relay.example.org:1235" }, { "relay.example.org:99999", "relay.example.org:1235" }, { "1.2.3.4:77", "1.2.3.4:77" }, { "", "" } })
			ports &= WithPort(text, Relay::DEFAULT_PORT) == wanted;
		for (const auto& [text, wanted] : std::map<std::string, int>{ { "LocalHost:1235", 1 }, { "127.0.0.1", 1 }, { "10.1.2.3:5", 2 }, { "172.16.0.1", 2 }, { "172.32.0.1", 0 },
				 { "192.168.1.5:1235", 2 }, { "169.254.1.1", 2 }, { "8.8.8.8", 0 }, { "10.example.org", 0 }, { "relay.example.org", 0 }, { "", 0 } })
			kinds &= LocalAddressKind(text) == wanted;
		check(ports, "a relay's address without a port, or a wrong one: 1235");
		check(kinds, "a relay's address only this computer or its network reaches: known as that");
	}

	// the game list's names: known a little later, the menu never waits; a relay game's line is none
	{
		uint32_t ip = 0;
		uint16_t port = 0;
		uint64_t longest = 0;
		const uint64_t from = SDL_GetTicks();
		auto ask = [&](const char* name) {
			const uint64_t t = SDL_GetTicks();
			const bool known = EnetRaw::resolveSoon(name, 1234, ip, port);
			longest = std::max(longest, SDL_GetTicks() - t);
			return known;
		};
		const bool numeric = ask("127.0.0.1:77") && port == 77;
		const bool first = ask("localhost");
		bool known = false, unknown = false;
		while (!known && SDL_GetTicks() - from < 20000) {
			unknown |= ask("relay.invalid");
			known = ask("localhost:78");
			SDL_Delay(2);
		}
		check(numeric && !first && known && port == 78 && EnetRaw::addressText(ip, port) == "127.0.0.1:78" && !unknown
				&& !ask("127.0.0.1:1235/testgame/00ff") && !ask("localhost/testgame") && longest < 100,
			"the game list's names: looked up while the menu goes on (it waits " + std::to_string(longest) + " ms at most)");
	}

	// a listed game and a joining guest's addresses, as anyone may send them
	{
		nlohmann::json many = nlohmann::json::array({ 5, "", "relay.invalid:5", "255.255.255.255:5", "224.0.0.1:5", "0.0.0.0:5", "10.0.0.1", "10.0.0.1:5", "10.0.0.1:5" });
		for (int i = 0; i < 1000; i++)
			many.push_back("10.1.0." + std::to_string(i % 256) + ":" + std::to_string(1000 + i));
		const uint64_t from = SDL_GetTicks();
		const auto to = EnetRaw::punchTargets(nlohmann::json{ { "endpoints", many } }.dump());
		check(to.size() == MAX_LISTED_ADDRESSES && EnetRaw::addressText(to[0].first, to[0].second) == "10.0.0.1:5" && EnetRaw::addressText(to[1].first, to[1].second) == "10.1.0.0:1000"
				&& SDL_GetTicks() - from < 100 && EnetRaw::punchTargets("{\"endpoints\":7}").empty() && EnetRaw::punchTargets("[").empty(),
			"a guest's 1009 addresses: " + std::to_string(to.size()) + " sent to, no name, broadcast or multicast address");
		const std::string text = std::string(5000, 'x') + "\n\n";
		const GameListing l = GameListing::fromJson({ { "name", text }, { "host", text }, { "map", text }, { "version", text }, { "hostId", text }, { "relay", text },
			{ "relayGame", text }, { "relayKey", text }, { "addresses", many } });
		check(l.name.size() <= 100 && l.hostName.size() <= 100 && l.map.size() <= 200 && l.version.size() <= 100 && l.hostId.size() <= 100 && l.relayAddress.size() <= 260
				&& l.relayGame.size() <= 100 && l.relayKey.size() <= 100 && !l.name.empty() && l.addresses.size() == MAX_LISTED_ADDRESSES,
			"a listed game's texts and addresses: so long, so many");
		// mod lists of any shape: never thrown (nested deep: NetJson::Parse, before fromJson)
		bool ok = true;
		for (const std::string& mods : { std::string("{\"base\":5}"), std::string("{\"mods\":5}"), std::string("{\"mods\":[5]}"),
				 std::string("{\"mods\":[{\"files\":\"x\"}]}"), std::string("{\"mods\":[{\"files\":1,\"logic\":3}]}"), std::string("{\"customOrder\":\"x\"}") }) {
			nlohmann::json listed;
			listed["mods"] = nlohmann::json::parse(mods, nullptr, false);
			const GameListing d = GameListing::fromJson(listed);
			CompareModLogic(d.modManifest, ModManifest()); // (must not throw)
		}
		nlohmann::json own;
		own["mods"] = nlohmann::json::parse(ModManifest(), nullptr, false);
		ok &= CompareModLogic(GameListing::fromJson(own).modManifest, ModManifest()).empty();
		check(ok, "a listed game's mod list of any shape: read, nothing thrown");
	}

	// the public address from a STUN server given by name: looked up while the game goes on
	{
		ENetAddress at;
		enet_address_set_host(&at, "127.0.0.1");
		at.port = 0;
		ENetHost* host = enet_host_create(&at, 1, 2, 0, 0);
		ENetSocket stunServer = enet_socket_create(ENET_SOCKET_TYPE_DATAGRAM);
		enet_socket_set_option(stunServer, ENET_SOCKOPT_NONBLOCK, 1);
		enet_socket_bind(stunServer, &at);
		enet_socket_get_address(stunServer, &at);
		uint64_t longest = 0;
		const uint64_t from = SDL_GetTicks();
		{
			EnetRaw::Stun stun;
			stun.start(host, "localhost:" + std::to_string(at.port));
			longest = SDL_GetTicks() - from;
			while (stun.publicAddress.empty() && SDL_GetTicks() - from < 20000) {
				const uint64_t t = SDL_GetTicks();
				stun.tick();
				longest = std::max(longest, SDL_GetTicks() - t);
				uint8_t data[64];
				ENetAddress who;
				ENetBuffer buffer;
				buffer.data = data;
				buffer.dataLength = sizeof(data);
				if (enet_socket_receive(stunServer, &who, &buffer, 1) == 20) {
					// the answer: MAPPED-ADDRESS 1.2.3.4:1234
					const uint8_t mapped[12] = { 0, 1, 0, 8, 0, 1, 0x04, 0xD2, 1, 2, 3, 4 };
					data[0] = 1;
					data[1] = 1;
					data[3] = 12;
					memcpy(data + 20, mapped, 12);
					buffer.dataLength = 32;
					enet_socket_send(stunServer, &who, &buffer, 1);
				}
				ENetEvent event;
				enet_host_service(host, &event, 2);
			}
			check(stun.publicAddress == "1.2.3.4:1234" && longest < 100, "a STUN server's name: looked up while the game goes on (it waits " + std::to_string(longest) + " ms at most)");
		}
		enet_socket_destroy(stunServer);
		enet_host_destroy(host);
	}

	// a guest's or spectator's connection: names looked up while the menu goes on; one that isn't
	// found said as that, one that is connects, the other names or not
	{
		ENetAddress at;
		enet_address_set_host(&at, "127.0.0.1");
		at.port = 0;
		ENetHost* host = enet_host_create(&at, 4, 2, 0, 0);
		enet_socket_get_address(host->socket, &at);
		const std::string good = "localhost:" + std::to_string(at.port), bad = "relay.invalid:1235";
		for (const std::vector<std::string>& to : { std::vector<std::string>{ bad }, { good }, { bad, good }, {} }) {
			uint64_t longest = 0, from = SDL_GetTicks();
			EnetGuestConnection c(to, "127.0.0.1");
			longest = SDL_GetTicks() - from;
			GuestConnection::Event got = GuestConnection::NONE;
			while (got == GuestConnection::NONE && SDL_GetTicks() - from < 30000) {
				const uint64_t poll = SDL_GetTicks();
				got = c.poll();
				longest = std::max(longest, SDL_GetTicks() - poll);
				ENetEvent event;
				while (enet_host_service(host, &event, 0) > 0)
					if (event.type == ENET_EVENT_TYPE_RECEIVE)
						enet_packet_destroy(event.packet);
				SDL_Delay(2);
			}
			const bool connects = !to.empty() && to.back() == good;
			// (gone once, not again)
			const bool once = connects || c.poll() == GuestConnection::NONE;
			std::string names;
			for (const std::string& t : to)
				names += (names.empty() ? "" : " and ") + t.substr(0, t.find(':'));
			check(got == (connects ? GuestConnection::CONNECTED : GuestConnection::DISCONNECTED) && c.notFound() == !connects && once && longest < 400,
				"joining " + (names.empty() ? std::string("no address") : names) + ": " + (connects ? "connected" : "not found") + ", the menu waits "
					+ std::to_string(longest) + " ms at most");
		}
		enet_host_destroy(host);
	}

	// a relay that takes the game, then sends without end: one keep-alive kept for the game to read;
	// and gone silent when the host leaves: 4 s waited, not 10
	{
		const nlohmann::json before = g_settings;
		ENetAddress at;
		enet_address_set_host(&at, "127.0.0.1");
		at.port = 0;
		ENetHost* flood = enet_host_create(&at, 4, 2, 0, 0);
		enet_socket_get_address(flood->socket, &at);
		g_settings["spectatorRelay"] = "127.0.0.1:" + std::to_string(at.port);
		{
			Server server;
			server.lockNet = std::make_unique<Server::LockNet>();
			server.lockNet->host = true;
			server.allowSpectators = true;
			server.spectatorMode = 1;
			NetLocalBuffer b1, b2;
			NetLocalLink toScreen(&b1, &b2), screen(&b2, &b1);
			server.clientLinks.push_back(&toScreen);
			server.relayHostStart();
			const auto say = [](ENetPeer* peer, const std::string& p) {
				enet_peer_send(peer, 0, enet_packet_create(p.data(), p.size(), ENET_PACKET_FLAG_RELIABLE));
			};
			bool sent = false;
			const uint64_t from = SDL_GetTicks();
			while (SDL_GetTicks() - from < 20000 && !(sent && server.relayInfo().spectators == 7)) {
				ENetEvent event;
				while (enet_host_service(flood, &event, 0) > 0) {
					if (event.type != ENET_EVENT_TYPE_RECEIVE)
						continue;
					const std::string p((const char*)event.packet->data, event.packet->dataLength);
					enet_packet_destroy(event.packet);
					if (p.size() >= 2 && (uint8_t)p[0] == Relay::TO_RELAY && p[1] == 'o')
						say(event.peer, Relay::Head(Relay::TO_GUEST, 'c') + std::string(Relay::NONCE_BYTES, 'n'));
					else if (p.size() >= 2 && (uint8_t)p[0] == Relay::TO_RELAY && p[1] == 'g') {
						say(event.peer, Relay::Head(Relay::TO_GUEST, 'w') + "{\"game\":\"flood\"}");
						for (uint32_t i = 0; i < 5000; i++) {
							std::string a = Relay::Head(NETSRVMSG_LOCKSTEP, i % 2 ? 'A' : 'C');
							Relay::PutU32(a, i);
							say(event.peer, a);
						}
						std::string n = Relay::Head(Relay::TO_GUEST, 'n');
						Relay::PutU32(n, 7);
						say(event.peer, n);
						sent = true;
					}
				}
				server.relayHostTick();
				SDL_Delay(1);
			}
			int kept = 0;
			uint32_t last = 0;
			if (!server.lockNet->peers.empty())
				for (NetLink* l = server.lockNet->peers.back().link; l && l->available(); kept++)
					last = Relay::GetU32(l->receive().data, 2);
			check(server.relayInfo().spectators == 7 && kept == 1 && last == 4999,
				"5000 packets at once from a relay that took the game: " + std::to_string(kept) + " kept for the game, the last keep-alive");
			int told = 0;
			while (screen.available())
				if (screen.receive().data.find("on this computer only") != std::string::npos)
					told++;
			check(told == 1, "a host whose relay is on 127.0.0.1: told that spectators elsewhere can't watch");
			server.clientLinks.clear();
			const uint64_t leaves = SDL_GetTicks();
			server.relayHostEnd();
			const uint64_t took = SDL_GetTicks() - leaves;
			check(took >= 3000 && took < 6000, "the host leaves a relay that fell silent after " + std::to_string(took) + " ms");
		}
		enet_host_destroy(flood);
		g_settings = before;
	}

	printf("HOSTILERELAY %s\n", failures ? "FAILED" : "PASSED");
	fflush(stdout);
}
