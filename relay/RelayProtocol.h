// wkbai - the spectator relay's protocol, shared by the game (host and spectators) and the relay
// program (wkbai-relay). Portable C++17: no platform code, no game code.
// Licensed under the GNU General Public License 3
//
// RE repo docs/engine/spectator-relay.md (and wkbai's docs/engine/spectator-relay.md) for the
// whole design. In short: the host connects out to the relay and registers its game; to the
// host's lockstep game the relay is one spectator, sent everything only once it is
// spectatorDelay old (the host holds the delay). The relay keeps the newest start or snapshot
// and the turns since, and passes them on to any number of spectators, who run the game as a
// lockstep guest does with the relay as their host.
//
// Packets are ENet reliable on channel 0, the game's own format: a type byte, then the fields.
// The relay's own messages are type RELAY_TO_GUEST (relay to host or spectator) or RELAY_TO_RELAY
// (host or spectator to the relay), then a kind letter. The game's lockstep packets pass through
// unchanged.
//
// Host and relay:
//   host  'o' <protocol z>                         opens
//   relay 'c' <nonce 32>                           a challenge
//   host  'g' <proof 32> <JSON>                    registers: proof = KeyProof(relay key, nonce);
//         JSON { "net", "game" (wanted id, "" any), "listing" {...}, "salt" (hex, "" no password),
//         "verifier" (hex), "maxSpectators", "delay" (s), "mods" (a host that sends its logic
//         mods, modPolicy 1: { "customOrder", "list": [{ "index", "name", "logic" }] }),
//         "hostKey" (the game's public key, hex), "hostAgain" (hex: HostSign of
//         HostAgainMessage(nonce, game): a host whose connection dropped takes its game back) }
//   relay 'w' <JSON { "game" }>                    welcome      'r' <reason z>   refused
//         ('r' <reason z> <seconds u32>: refused for now, as the relay full; a host may try again
//         that much later. A game that reads the reason only, as before, doesn't.)
//   then from the host, everything spectatorDelay old (Server::LockNet::RelayLink):
//         LOCKSTEP 'F' 'B' 'K' 'T' 'W' 'D' 'X'     the game, as a late guest gets it
//         RELAY 'H' <step u32> <hash u64>          the host's state hash
//         RELAY 'S' <from u32> <to u32> <every u32> <signature 64>
//                                                  the host's signature of its hashes of the steps
//                                                  from..to (each every-th: HashesMessage), with
//                                                  the game's own key (Ed25519, made per game;
//                                                  the start's "hostKey" its public key, hex)
//         RELAY 'Q' <ms u32>                       the next packet may go out ms later (the end)
//         RELAY 'x'                                the game ended (the host leaves): without it,
//                                                  a host whose connection drops may come back
//                                                  (hostReturnSeconds) with "hostAgain"
//         RELAY 's' <0|1>                          snapshots possible (1) or not (0: a Lua AI)
//   and at once (not part of the game's time):
//         RELAY 'e' <packet>                       a packet every spectator gets first (the AI
//                                                  General files, the map's offer)
//         RELAY 'm' <packet>                       a part of the map (NETCLIMSG_MAP_FILE)
//         RELAY 'i' <JSON listing>                 the listing changed ({ "name", "host", "map",
//                                                  "version", "players", "places", "running" }:
//                                                  the relay's log, the spectators' welcome)
//         RELAY 'f' <index u32> <time u64> <path z> <data>   a file of its logic mod "index"
//         RELAY 'z'                                every mod file sent
//   relay to host:
//         LOCKSTEP 'A'                             keep-alive (no hash)
//         RELAY 'n' <spectators u32>               how many watch
//         RELAY 'q'                                a fresh snapshot, please
//
// Spectator and relay:
//   spec  'v' <JSON { "protocol", "net", "game", "name" }>   wants to watch
//   relay 'c' <nonce 32> <salt hex z>              a challenge (salt "": no password)
//   spec  'p' <proof 32>                           proof = PasswordProof(verifier, nonce, game)
//   relay 'w' <JSON { "game", "delay", "listing" }>  or NETCLIMSG_JOIN_REFUSED <reason z>
//   a game with the host's mods: relay 'l' <JSON mods, as the host's "mods">; the spectator
//   'M' <JSON [index, ...]> the ones it lacks (its own with the same logic it uses); the relay
//   'f' (as the host's) for each of their files, then 'z'; the spectator mounts them (for this
//   game only) and says 'k'. Only then:
//   then the 'e' packets as they are (the map's offer, AI General files), the map's parts when
//   it asks (NETSRVMSG_MAP_STATE want), the game once it has the map (or there is none):
//   LOCKSTEP 'F' 'B' 'K', then 'T' 'W' 'D' 'X' and RELAY 'H' 'S' as they come.
//
// The host's key: a spectator checks the start's "hostKey" against the fingerprint it was given
// outside the relay (the matchmaking listing's "relayKey", the host's places screen, or typed as
// relay/game/fingerprint), then every 'S' against its own state's hashes: a relay that showed
// another game, or forged the hashes, or held the signatures back, is caught.
//   spec  LOCKSTEP 'A' 'R'                         read, never passed on
//         LOCKSTEP 'C'                             only a chat line (NETSRVMSG_TEST): to every
//                                                  spectator of the game ('X'); the rest dropped

#pragma once

#include <cstdint>
#include <string>

namespace Relay {

constexpr const char* PROTOCOL = "wkbai-relay-1";
constexpr uint16_t DEFAULT_PORT = 1235;

// a game id: 1-32 letters, digits, '-' and '_' (the relay takes no other from a host; the host
// takes no other from a relay: it goes in the "R|<relay>|<game>|<key>" line of the places a guest
// is offered, where a '|' or a line break of a relay's made places of its own)
inline bool ValidGameId(const std::string& id)
{
	if (id.empty() || id.size() > 32)
		return false;
	for (char ch : id)
		if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '-' || ch == '_'))
			return false;
	return true;
}

// the game's message types (network.h; ServerLockstep.cpp checks they match)
constexpr uint8_t CLI_TEST = 2;          // NETCLIMSG_TEST (a chat line on the screen)
constexpr uint8_t CLI_GAME_SET_FILE = 53; // NETCLIMSG_GAME_SET_FILE
constexpr uint8_t CLI_JOIN_REFUSED = 56; // NETCLIMSG_JOIN_REFUSED
constexpr uint8_t CLI_LOCKSTEP = 96;     // NETCLIMSG_LOCKSTEP
constexpr uint8_t CLI_MAP_OFFER = 98;    // NETCLIMSG_MAP_OFFER
constexpr uint8_t CLI_MAP_FILE = 99;     // NETCLIMSG_MAP_FILE
constexpr uint8_t TO_GUEST = 100;        // NETCLIMSG_RELAY
constexpr uint8_t SRV_TEST = 2;          // NETSRVMSG_TEST
constexpr uint8_t SRV_LOCKSTEP = 30;     // NETSRVMSG_LOCKSTEP
constexpr uint8_t SRV_MAP_STATE = 31;    // NETSRVMSG_MAP_STATE
constexpr uint8_t TO_RELAY = 32;         // NETSRVMSG_RELAY
constexpr uint8_t MAP_STATE_HAVE = 0, MAP_STATE_WANT = 1, MAP_STATE_WAITING = 2, MAP_STATE_DECLINED = 3;

constexpr size_t NONCE_BYTES = 32, PROOF_BYTES = 32, SALT_BYTES = 16, VERIFIER_BYTES = 32;
constexpr size_t HOST_KEY_BYTES = 32, SIGNATURE_BYTES = 64, FINGERPRINT_BYTES = 10;
// the host signs its hashes every SIGN_EVERY hashed steps (with 10 steps a hash, 5 s of game)
constexpr uint32_t SIGN_EVERY = 25;
// the longest spectator delay a host may register (the game's MAX_SPECTATOR_DELAY): what a host
// that left holds back ('Q') is at most its delay
constexpr uint32_t MAX_DELAY_SECONDS = 600;

// a packet's head: the type, the kind
inline std::string Head(uint8_t type, char kind) { std::string s(1, (char)type); s.push_back(kind); return s; }

// little-endian fields, as the game's packets have them
inline void PutU32(std::string& s, uint32_t v) { for (int i = 0; i < 4; i++) s.push_back((char)(v >> (8 * i))); }
inline void PutU64(std::string& s, uint64_t v) { for (int i = 0; i < 8; i++) s.push_back((char)(v >> (8 * i))); }
inline uint32_t GetU32(const std::string& s, size_t at) { uint32_t v = 0; if (at + 4 <= s.size()) for (int i = 0; i < 4; i++) v |= (uint32_t)(uint8_t)s[at + i] << (8 * i); return v; }
inline uint64_t GetU64(const std::string& s, size_t at) { uint64_t v = 0; if (at + 8 <= s.size()) for (int i = 0; i < 8; i++) v |= (uint64_t)(uint8_t)s[at + i] << (8 * i); return v; }

// Crypto (libsodium: RelayCrypto.cpp). False from Init: libsodium can't start (then nothing
// here works and the relay mode is off).
bool CryptoInit();
std::string RandomBytes(size_t n);
std::string Hex(const std::string& bytes);
std::string FromHex(const std::string& hex); // "" when it isn't hex
// the spectator password's verifier: Argon2id (crypto_pwhash, interactive limits) of the password
// with the salt; what the host gives the relay and a spectator works out; "" when it fails
std::string PasswordVerifier(const std::string& password, const std::string& salt);
// what a spectator proves it knows the verifier with: keyed BLAKE2b of nonce + game id
std::string PasswordProof(const std::string& verifier, const std::string& nonce, const std::string& game);
// what a host proves it knows the relay key with: keyed BLAKE2b (key: BLAKE2b of the relay key)
std::string KeyProof(const std::string& relayKey, const std::string& nonce);
// constant time
bool SameBytes(const std::string& a, const std::string& b);

// The host's key, made per game (Ed25519): false when it can't be made
bool HostKeyPair(std::string& publicKey, std::string& secretKey);
// what a spectator is given to check the key with, outside the relay: 20 hex digits (the first
// 10 bytes of BLAKE2b of the public key)
std::string HostKeyFingerprint(const std::string& publicKey);
// what the host signs: "wkbai-host-hashes\n" + from + to + every + BLAKE2b-256 of each step's
// <step u32> <hash u64>, the steps from, from + every, ... to; "" when hashOf doesn't have one
std::string HashesMessage(uint32_t from, uint32_t to, uint32_t every, bool (*hashOf)(void* context, uint32_t step, uint64_t& hash), void* context);
std::string HostSign(const std::string& secretKey, const std::string& message);
bool HostVerify(const std::string& publicKey, const std::string& message, const std::string& signature);
// what a host that takes its game back signs: "wkbai-relay-host-again\n" + the relay's nonce + the game's id
inline std::string HostAgainMessage(const std::string& nonce, const std::string& game) { return "wkbai-relay-host-again\n" + nonce + game; }

// A turn's step from its body (<step u32> <count u16> ...), and the length of the whole body;
// false when the bytes don't hold one
bool TurnAt(const std::string& data, size_t at, uint32_t& step, size_t& length);

} // namespace Relay
