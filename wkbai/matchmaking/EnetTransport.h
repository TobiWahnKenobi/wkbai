// wkbai - matchmaking: ENet, the game's transport, for hosts and guests
// Licensed under the GNU General Public License 3
//
// Besides ENet's own packets, the game port takes a few raw datagrams of wkbai's (ENet's
// "intercept"), so that no other port has to be opened:
//   "\xFFWKBAI?" + token(4)          a query (the local network's discovery, pings): the host
//                                    answers "\xFFWKBAI!" + token + its listing (JSON)
//   "\xFFWKBAI*"                     a punch: opens the sender's NAT towards the other side
//   STUN binding responses           this side's public address (RFC 5389), when asked for

#pragma once

#include "Matchmaking.h"
#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <vector>

struct _ENetHost;
struct _ENetAddress;
struct NetEnetLink;

namespace EnetRaw {
	extern const char QUERY[7], ANSWER[7], PUNCH[7];
	// A raw datagram the game port got: the handlers are asked in turn, true takes it
	using Handler = std::function<bool(uint32_t ip, uint16_t port, const uint8_t* data, size_t size)>;
	// returns a handle for removeHandler
	int addHandler(_ENetHost* host, Handler handler);
	void removeHandler(_ENetHost* host, int handle);
	void send(_ENetHost* host, uint32_t ip, uint16_t port, const std::string& data);
	// "a.b.c.d:port" (ip and port in network order, as ENet keeps them)
	std::string addressText(uint32_t ip, uint16_t port);
	bool resolve(const std::string& text, uint16_t defaultPort, uint32_t& ip, uint16_t& port);
	// The same without waiting, for what is asked again and again (the game list's refresh, on the
	// menu's thread): a name is looked up on a thread of its own, false until it is known; looked
	// up again after a minute. A relay game's line ("address/game/key") is no address
	bool resolveSoon(const std::string& text, uint16_t defaultPort, uint32_t& ip, uint16_t& port);

	// Where a joining guest asks the host to send ({ "endpoints": ["a.b.c.d:port", ...] }), so the
	// host's NAT lets it in: at most MAX_LISTED_ADDRESSES, numeric ones only (any guest may send
	// this: a name was looked up while the game stood still), no broadcast or multicast address
	std::vector<std::pair<uint32_t, uint16_t>> punchTargets(const std::string& hello);

	// The public address this ENet host's socket is seen at, from a STUN server ("host:port"),
	// asked once; "" until answered (or when no server is set). The server's name is looked up in
	// the background (resolveSoon)
	struct Stun {
		void start(_ENetHost* host, const std::string& server);
		void stop();
		void tick(); // asks again after a while when no answer came
		std::string publicAddress;
		~Stun() { stop(); }
	private:
		_ENetHost* host = nullptr;
		int handle = 0;
		std::string server;
		uint32_t serverIp = 0; // 0: its name isn't known yet
		uint16_t serverPort = 0;
		uint8_t transaction[12] = {};
		uint64_t askedAt = 0;
		int tries = 0;
		void ask();
	};
}

// The host's game port: ENet guests (the address typed in, the local network, services that
// hand out addresses)
struct EnetHostTransport : HostTransport {
	// false: the port could not be opened (in use)
	bool open(const std::string& bind, uint16_t port);
	void close();
	void poll(std::vector<Event>& events) override;
	_ENetHost* host() const { return enet; }
	~EnetHostTransport() override { close(); }
private:
	_ENetHost* enet = nullptr;
};

// A guest's ENet connection to one of a host's addresses: all are tried at once, the first to
// answer is kept. A name is looked up on a thread of its own: a name server that doesn't answer
// takes seconds, and the menu, or the players' game (its host's relay), stood still that long
struct EnetGuestConnection : GuestConnection {
	// bind: wkconfig.json "hostBind" (tests: this machine only), else any
	EnetGuestConnection(const std::vector<std::string>& addresses, const std::string& bind);
	~EnetGuestConnection() override;
	Event poll() override;
	NetLink* link() override;
	void close() override;
	std::string describe() const override { return "ENet " + target; }
	// before connecting, a raw datagram from this socket (a punch through this side's NAT)
	_ENetHost* host() const { return enet; }
	bool failed() const { return lost && !everConnected; }
	bool notFound() const override { return lost && !everConnected && known == 0; }
	// how long it has been trying, milliseconds
	uint64_t trying() const;
private:
	_ENetHost* enet = nullptr;
	NetEnetLink* netLink = nullptr;
	std::string target;
	bool lost = false, everConnected = false;
	uint64_t startTime = 0;
	int pending = 0;
	size_t known = 0; // (the addresses found)
	struct Lookup {
		std::string address;
		uint32_t ip = 0;
		uint16_t port = 0;
		bool found = false;
		std::atomic<bool> done{ false }; // (the rest read once it is)
	};
	std::vector<std::shared_ptr<Lookup>> lookups;
	bool connectTo(const std::string& name, uint32_t ip, uint16_t port);
};
