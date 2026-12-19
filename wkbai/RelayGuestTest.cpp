// wkbai - the test of a spectator's side of the spectator relay against a relay of anyone's (a
// spectator can't tell the relay it was given from one someone else runs): what the relay sends
// is read as what a relay may send, and nothing in it ends the program, writes outside its
// folder or holds the spectator catching up for ever (docs/engine/spectator-relay.md, Security)
// Licensed under the GNU General Public License 3
//
// Needs no game data (tests/test_builtin.py). Prints "HOSTILERELAY <what>: ok|FAILED", then
// "HOSTILERELAY PASSED|FAILED".

#include "server.h"
#include "client.h"
#include "network.h"
#include "file.h"
#include "RelayProtocol.h"
#include <nlohmann/json.hpp>
#include <filesystem>
#include <cstdio>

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

	// the game's start: the host's Lua AIs under their folder, file names only
	const std::filesystem::path scripts = g_userPath / "saved" / "Lockstep" / "LuaAI";
	std::error_code ec;
	std::filesystem::remove(g_userPath / "saved" / "Lockstep" / "escaped.lua", ec);
	Server server;
	{
		nlohmann::json begin;
		begin["you"] = 1;
		begin["luaScripts"] = { { "../escaped", "-- out" }, { "kept", "-- in" }, { "not text", 5 }, { "", "-- no name" } };
		server.lockstepGuestClients(begin, nullptr);
		server.lockstepGuestBegin(begin);
		check(std::filesystem::is_regular_file(scripts / "kept.lua", ec), "a Lua AI of a file name written");
		check(!std::filesystem::exists(g_userPath / "saved" / "Lockstep" / "escaped.lua", ec), "a Lua AI named ../escaped not written outside its folder");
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

	printf("HOSTILERELAY %s\n", failures ? "FAILED" : "PASSED");
	fflush(stdout);
}
