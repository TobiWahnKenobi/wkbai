// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <queue>
#include <memory>
#include <string>
#include <cassert>
#include <mutex>
#include "util/BinaryReader.h"
#include "util/vecmat.h"

enum NetClientMessages {
	NETCLIMSG_HELLO = 1,
	NETCLIMSG_TEST,
	NETCLIMSG_GAME_SET,
	NETCLIMSG_OBJECT_CREATED,
	NETCLIMSG_OBJECT_PARENT_SET,
	NETCLIMSG_OBJECT_ITEM_SET,
	NETCLIMSG_TERRAIN_SET,
	NETCLIMSG_OBJECT_POSITION_SET,
	NETCLIMSG_OBJECT_ORIENTATION_SET,
	NETCLIMSG_OBJECT_SUBTYPE_APPEARANCE_SET,
	NETCLIMSG_OBJECT_COLOR_SET,
	NETCLIMSG_TIME_SYNC,
	NETCLIMSG_OBJECT_ANIM_SET,
	NETCLIMSG_OBJECT_MOVEMENT_STARTED,
	NETCLIMSG_OBJECT_MOVEMENT_STOPPED,
	NETCLIMSG_OBJECT_REMOVED,
	NETCLIMSG_OBJECT_CONVERTED,
	NETCLIMSG_DIPLOMATIC_STATUS_SET,
	NETCLIMSG_SHOW_GAME_TEXT_WINDOW,
	NETCLIMSG_OBJECT_SCALE_SET,
	NETCLIMSG_HIDE_GAME_TEXT_WINDOW,
	NETCLIMSG_HIDE_CURRENT_GAME_TEXT_WINDOW,
	NETCLIMSG_OBJECT_FLAGS_SET,
	NETCLIMSG_OBJECT_DISABLE_COUNT_SET,
	NETCLIMSG_STORE_CAMERA_POSITION,
	NETCLIMSG_RESTORE_CAMERA_POSITION,
	NETCLIMSG_PLAY_CAMERA_PATH,
	NETCLIMSG_STOP_CAMERA_PATH,
	NETCLIMSG_OBJECT_TRAJECTORY_STARTED,
	NETCLIMSG_GAME_SPEED_CHANGED,
	NETCLIMSG_SOUND_AT_OBJECT,
	NETCLIMSG_SOUND_AT_POSITION,
	NETCLIMSG_MUSIC_CHANGED,
	NETCLIMSG_CONTROL_PLAYER,
	NETCLIMSG_SNAP_CAMERA_POSITION,
	NETCLIMSG_SPECIAL_EFFECT_PLAYED_AT_POS,
	NETCLIMSG_SPECIAL_EFFECT_PLAYED_BETWEEN,
	NETCLIMSG_ATTACHED_SPECIAL_EFFECT_PLAYED,
	NETCLIMSG_OBJECT_NAME_SET,
	NETCLIMSG_CURRENT_ORDER_REPORT,
	NETCLIMSG_LOOPING_SPECIAL_EFFECT_ATTACHED,
	NETCLIMSG_LOOPING_SPECIAL_EFFECT_DETACHED,
	NETCLIMSG_SKIP_CAMERA_PATH,
	NETCLIMSG_ALIAS_ASSIGNED,
	NETCLIMSG_ALIAS_UNASSIGNED,
	NETCLIMSG_ALIAS_CLEARED,
	NETCLIMSG_INTERPOLATE_CAMERA_TO_POSITION,
	NETCLIMSG_INTERPOLATE_CAMERA_TO_STORED_POSITION,
	NETCLIMSG_UPDATE_BUILDING_ORDER_COUNT_MAP,
	NETCLIMSG_CITY_RECTANGLE_ADDED,
	NETCLIMSG_BUILDING_SPAWNED_UNIT_ORDER_CHANGED,
	// The multiplayer lobby as the host shows it, for the guests (text, in parts: a packet is small)
	NETCLIMSG_LOBBY_STATE,
	// The host's AI General files (the game set links AI Generals\\*.gsf), for the guests to load
	// the same game set: file index, file count, part, parts, name, text (in parts)
	NETCLIMSG_GAME_SET_FILE,
	// Terrain vertices set to one height (a building levelling the ground under it): count,
	// height in steps (float), the vertex indices
	NETCLIMSG_TERRAIN_HEIGHTS,
	// The loading screen's rows, one per client (human player): count, then for each its stage
	// (1-8), its player's colour index, whether it is the receiving client, its name
	NETCLIMSG_LOADING_STAGES,
	// The host turned the guest away (a wrong password, a running game with no place left): the
	// reason; the host disconnects it
	NETCLIMSG_JOIN_REFUSED,
	// A running game's places for a guest who joined it, before the game's state: text, in parts
	// as NETCLIMSG_LOBBY_STATE, a line each: a title, then "A|name|colour|team|player id" (A: an AI
	// plays it, D: its human left), a last line "S|n": n spectator places
	NETCLIMSG_SEATS,
	// The client watches (a spectator): no player of its own, no fog of war, its orders ignored
	NETCLIMSG_SPECTATOR,
	// What the host works out from its own files, that a client's own files could have
	// otherwise: kind (1: the timeline's map regions, MapRegions' JSON; 2: the map's water
	// design, WaterDesign's JSON, empty: none), part, parts (16 bits each), length (8 bits),
	// the bytes
	NETCLIMSG_HOST_DATA,
	// The host's build check (BuildIdentity): a random challenge (zero-ended text) the guest
	// answers with NETSRVMSG_BUILD_ANSWER
	NETCLIMSG_BUILD_CHALLENGE,
	// Agent control: the players an agent plays (AgentInput), their names a line each (zero-ended,
	// empty: none), to everyone whenever it changes and to each guest who joins
	NETCLIMSG_AGENT_PLAYERS,
	// (NETCLIMSG_HOST_DATA kinds 3 and 4: a joining guest's mods for this game, when the host
	// sends its mods: 4 is one logic file of a mod the guest lacks, "<mod index>\n<game path>\n
	// <timestamp>\n" then its bytes; 3, after the files, the mods to mount in order, JSON
	// { "customOrder", "mods": [ { "local": "<the guest's mod id>" } or { "sent": <index>,
	// "name" } ] }: the guest mounts them and says hello again)
	// wkbai's day and night, seasons and weather (Environment.h), once a game second: flags (1 day
	// and night, 2 seasons), day length (16 bits, minutes), start hour, season length (16 bits),
	// start season, temperature scale, then EnvironmentState::write
	NETCLIMSG_ENVIRONMENT,
	// the trees a wildfire charred (wkbai's seasons; drawn black and bare): reset (1: the client
	// drops the ones it has first), count (up to 60), the ids (32 bits each); the new ones after
	// each NETCLIMSG_ENVIRONMENT, all of them to a client joining
	NETCLIMSG_CHARRED_TREES,
	// wkbai's unit history: an object's kill counts (UnitHistory): its id, the victim's (0: no new
	// kill, the counts only: a client joining, a game loaded), kills, buildings destroyed (32 bits each)
	NETCLIMSG_UNIT_KILLS,
	// a tracked unit's history (UnitHistory::sendRecord): id, birth (float, game s), kind (8 bits:
	// person, ship, no name, own name), flags (8 bits: hero, age unknown, just became a hero,
	// dead, female), the name shown and the birth name (zero-ended)
	NETCLIMSG_UNIT_HISTORY,
	// a unit no longer tracked (a conscript back to the fields without a kill, a dead one that
	// didn't count): its id
	NETCLIMSG_UNIT_UNTRACKED,
	// the kills to become a hero (32 bits)
	NETCLIMSG_HERO_THRESHOLD,
	// the server's timeline and statistics (ServerChronicle): a line of text ("RESET", "EVENT ...",
	// "SAMPLE ...") in parts: part, parts (16 bits each), length (8 bits), the bytes
	NETCLIMSG_CHRONICLE,
	// a player's game is over (REMOVE_MULTIPLAYER_PLAYER, Server::finishedPlayers): its id (32
	// bits), the outcome (8 bits: 1 won, 2 lost); id 0: the list starts over (a game loaded, a
	// guest joining; the players follow). Its client then sees the whole map and everyone's statistics.
	NETCLIMSG_PLAYER_FINISHED,
	// the player's mission objectives (MISSION_OBJECTIVES): SET, the active set's index (32 bits,
	// -1: none), its entries at their start states; ENTRY, an entry's key (string) and state
	// (8 bits: MissionObjectives::State)
	NETCLIMSG_MISSION_OBJECTIVES_SET,
	NETCLIMSG_MISSION_OBJECTIVES_ENTRY,
	// diplomacy (ServerDiplomacy.cpp): an offer from a player to another, from and to ids (32 bits
	// each), the status offered (8 bits signed, -1: withdrawn)
	NETCLIMSG_DIPLOMATIC_OFFER,
	// an AI General's message (SEND_CHAT_MESSAGE) to this client's player: the sender's id (32
	// bits), the Language key (zero-ended), the number of values (8 bits), the values (floats)
	NETCLIMSG_CHAT_DISPLAY,
	// a tribute to this client's player: the giver's id (32 bits), the item (16 bits), the amount (float)
	NETCLIMSG_TRIBUTE_RECEIVED,
	// a top bar diplomacy button on this client's player's screen: the window (8 bits:
	// Server::DiplomacyWindow), enabled (8 bits), the tooltip's Language key (zero-ended)
	NETCLIMSG_DIPLOMACY_WINDOW,
	// a disguise (ADOPT_APPEARANCE_FOR, Server::Disguise): the object id (32 bits), the blueprint's
	// full id (32 bits, 0: none), subtype and appearance (32 bits each); seen by every enemy again
	NETCLIMSG_DISGUISE,
	// the disguise unmasked for this client's player (ADOPT_DEFAULT_APPEARANCE_FOR): the object id
	NETCLIMSG_UNMASK,
	// REVEAL_FOG_OF_WAR for this client's player: the object id (32 bits), the seconds (float, 0:
	// for good), the radius in 5 m tiles (float)
	NETCLIMSG_FOG_REVEAL,
	// a minimap alert for this client's player (SHOW_BLINKING_DOT_ON_MINIMAP, COLLAPSING_CIRCLE_ON_MINIMAP):
	// circle (8 bits), x and z (floats), the colour (32 bits, Server::sendMinimapAlert), the seconds
	// (float), the circles (8 bits)
	NETCLIMSG_MINIMAP_ALERT,
	// STOP_SOUND: the sounds the object (id, 32 bits) played on this client stopped
	NETCLIMSG_STOP_SOUND,
	// STOP_MUSIC / FADE_STOP_MUSIC for this client's player: fade (8 bits, 1: over 2 s)
	NETCLIMSG_MUSIC_STOP,
	// ENABLE_/DISABLE_GAME_INTERFACE for this client's player: enabled (8 bits)
	NETCLIMSG_GAME_INTERFACE,
	// a mission objectives entry's position marker for this client's player: the entry's key
	// (zero-ended), kind (8 bits: 0 none, 1 a place, 2 an object), x and z (floats), object id (32 bits)
	NETCLIMSG_OBJECTIVE_MARKER,
	// UNLOCK_LEVEL: the level's name (zero-ended)
	NETCLIMSG_LEVEL_UNLOCKED,
	// ENABLE_/DISABLE_SHADOW (mods): the object id (32 bits), on (8 bits)
	NETCLIMSG_SHADOW_SWITCH,
	// RESET_FOG_OF_WAR (mods) for this client's player: the object id (32 bits), its reveal ended
	NETCLIMSG_FOG_RESET,
	// DISPLAY_SAVE_GAME_MENU (mods) for this client's player: the in-game menu's Save screen
	NETCLIMSG_SAVE_GAME_MENU,
	// SET_ACTIVE_MISSION_OBJECTIVES_MAP_GRAPHIC (mods) for this client's player: the picture's path
	// (zero-ended; empty: none)
	NETCLIMSG_OBJECTIVES_MAP_GRAPHIC,
	// PLAY_LOOPED_SOUND (mods): the source's id (32 bits), the sound tag (32 bits), the target's id
	// (32 bits); it loops until STOP_SOUND of the source
	NETCLIMSG_LOOPED_SOUND,
	// SET_TILE_STATUS (mods): x and z (16 bits each), the status (8 bits, CommonGameState::Tile)
	NETCLIMSG_TILE_STATUS,
	// EXIT_TO_MAIN_MENU run for this client's player (a guest's Exit button, WKB.exe's msg 0xC2):
	// this client leaves the game, the others play on
	NETCLIMSG_EXIT_TO_MENU,
	// the burning buildings' fires as wkbai's weather left them (ServerEnvironment.h: rain puts
	// them out, snow holds them down): count (8 bits), then each one's id (32 bits) and the share
	// of its fire left (8 bits, 255 whole); the ones not sent burn whole. When they change, after
	// NETCLIMSG_ENVIRONMENT
	NETCLIMSG_FIRE_SHARES,
	// wkbai's: an association changed (REGISTER_/DEREGISTER_/CLEAR_ASSOCIATES), so the client's
	// finders see the server's (a command button's condition: the Dark Portal's "Don't Already
	// have a portal", FINDER_ASSOCIATES "Portal Exit"): the change (8 bits: 1 associated, 2
	// dissociated, 3 the category cleared), the object's id, the category (32 bits each), the
	// associated object's id (32 bits; 0 for 3). All of them to a client joining.
	NETCLIMSG_OBJECT_ASSOCIATION,
	// wkbai's wind (Wind.h), once a game second while the lobby's wind is on: the settings
	// (WindSettings::write) and the state (WindState::write)
	NETCLIMSG_WIND,
	// wkbai's holes in the ice that artillery broke (ServerEnvironment::iceStruck, Terrain::
	// iceHoles): count (16 bits), then each one's x, z, radius and widest (floats, playable world
	// coordinates). Whenever they change (a shot, refreezing, the ice gone), all of them to a
	// client joining (after NETCLIMSG_ENVIRONMENT)
	NETCLIMSG_ICE_HOLES,
	// Lockstep multiplayer (Server::LockNet), the host to a guest: a kind, then its data:
	// 'P' <JSON>: the level to load while the host loads its (the clients, the fingerprint; 'F'
	// <file> before it: a save game's file); 'B' <JSON>: the game's start (QuickStartMenu,
	// SetUpLockstepGame); 'T' <turn>: one step's
	// messages; 'K' <turn>...: many (a late guest's catch-up); 'D' <step> <reason>: the game went
	// out of sync (or another reason to stop), it stops there. A turn: <step u32> <count u16>, then
	// per message <client u8> <length u16> <bytes>
	NETCLIMSG_LOCKSTEP,
	// wkbai's ebb and tide (Tide.h): once when the game starts with the tides on, again when a
	// setting changes, to a client joining: on (8 bits), the clock (day length 16 bits, start
	// hour 8, day shift float), the moon (start season 8, phase 8, start float), the ranges and
	// lags (map's range, lag, then per region range and lag: floats). Each client works out the
	// level from the game time itself (Tide.h: no state)
	NETCLIMSG_TIDE,
	// The map the host plays, when it is a map folder (NetMaps.h): its game path, title and the
	// package's hash (zero-ended), its size (64 bits); an empty hash: an original level (nothing to send)
	NETCLIMSG_MAP_OFFER,
	// a part of the host's map (NETSRVMSG_MAP_STATE asked for it): the hash (zero-ended), the
	// file's index and the file count (16 bits each), its name (zero-ended), its size and this
	// part's offset (64 bits each), then the part's bytes
	NETCLIMSG_MAP_FILE,
	// The spectator relay's own messages (relay/RelayProtocol.h): a kind letter, then its fields
	NETCLIMSG_RELAY,
	// wkbai's peasant lodging (PeasantLodging.h): the sleepers inside the shelters, for the
	// indicator by a building's health bar and in its selection panel: why (8 bits: 1 the night,
	// 2 the winter, 128 the first part: the list begins anew), count (8 bits), then each shelter's
	// id (32 bits) and sleepers (16 bits), 40 to a part. All of them when they change (checked
	// once a game second), and to a client joining
	NETCLIMSG_SHELTERED,
};

enum NetServerMessages {
	NETSRVMSG_HELLO = 1,
	NETSRVMSG_TEST,
	NETSRVMSG_COMMAND,
	NETSRVMSG_PAUSE,
	NETSRVMSG_STAMPDOWN,
	NETSRVMSG_START_LEVEL,
	NETSRVMSG_GAME_TEXT_WINDOW_BUTTON_CLICKED,
	NETSRVMSG_CAMERA_PATH_ENDED,
	NETSRVMSG_CHANGE_GAME_SPEED,
	NETSRVMSG_MUSIC_COMPLETED,
	NETSRVMSG_TERMINATE_OBJECT,
	NETSRVMSG_BUILD_LAST_STAMPDOWNED_OBJECT,
	NETSRVMSG_CANCEL_COMMAND,
	NETSRVMSG_PUT_UNIT_INTO_NEW_FORMATION,
	NETSRVMSG_CREATE_NEW_FORMATION,
	NETSRVMSG_SET_BUILDING_SPAWNED_UNIT_ORDER_TO_TARGET,
	NETSRVMSG_SET_BUILDING_SPAWNED_UNIT_ORDER_TO_DESTINATION,
	// A guest joining the lobby: its player name
	NETSRVMSG_LOBBY_HELLO,
	// A guest asking the lobby's host for something: "slot <n>", "colour <c>", "team <t>", "ready <0|1>"
	NETSRVMSG_LOBBY_REQUEST,
	// A client's loading stage (1-8), for the others' loading screens
	NETSRVMSG_LOADING_STAGE,
	// A guest who joined a running game takes a place: the player's id (one NETCLIMSG_SEATS
	// offered), 0: it watches
	NETSRVMSG_TAKE_SEAT,
	// The guest's mods (ModManifest, JSON), before its NETSRVMSG_LOBBY_HELLO: part, parts (16 bits
	// each), length (8 bits), the bytes
	NETSRVMSG_MOD_MANIFEST,
	// The environment's debug panel (F9, single player): a value (float), then its name (zero-ended)
	// for ServerEnvironment::debugSet. As every message, recorded, so a replay does the same.
	NETSRVMSG_ENVIRONMENT_DEBUG,
	// The Diplomacy window's Send (WKB.exe's 0x1a and 0xb7): a status set directly with a player
	// (declaring war, accepting an offer), the other player's id (32 bits), the status (8 bits);
	// and an offer to a player, its id (32 bits), the status (8 bits signed, -1: withdrawn)
	NETSRVMSG_DIPLOMATIC_STATUS,
	NETSRVMSG_DIPLOMATIC_OFFER,
	// The Tributes window's Send (WKB.exe's 0xa9): the receiver's id (32 bits), the item (16
	// bits), the amount (float)
	NETSRVMSG_TRIBUTE,
	// R held with a right-click (WKB.exe's patrol): the object (32 bits), whether the point is one
	// more of its patrol (8 bits: Shift), the point (3 floats)
	NETSRVMSG_PATROL,
	// The answer to NETCLIMSG_BUILD_CHALLENGE: BuildIdentity::ChallengeAnswer (hex, zero-ended)
	NETSRVMSG_BUILD_ANSWER,
	// Agent control on (1) or off (0) at this client, sent after its hello and whenever it changes;
	// recorded, so a replay shows it too
	NETSRVMSG_AGENT_STATE,
	// Lockstep multiplayer, a guest to the host: 'C' <message>: its own client's message, for
	// a turn; 'R' <hash u64> <fingerprint>: it has set the game up (its state's hash at step 0);
	// 'A' <steps u32> <hashed u8> <hash step u32> <hash u64>: the steps it has played, and the
	// state's hash at a step (Server::stateHash, every LockNet::hashEvery steps)
	NETSRVMSG_LOCKSTEP,
	// The guest and the host's map (NETCLIMSG_MAP_OFFER): a state (8 bits, NetMaps::State: 0 it
	// has it, 1 send it, 2 its player is asked, 3 its player said no), the hash (zero-ended)
	NETSRVMSG_MAP_STATE,
	// To the spectator relay (relay/RelayProtocol.h): a kind letter, then its fields
	NETSRVMSG_RELAY,
};

struct NetPacketWriter {
	static const size_t NET_MAX_PACKET_SIZE = 256;

	uint8_t *nextWritePnt;
	uint8_t data[NET_MAX_PACKET_SIZE];

	bool overflowed = false; // something did not fit: cut (a string) or left out (the rest)

	size_t size() const { return nextWritePnt - data; }
	size_t rem() const { return NET_MAX_PACKET_SIZE - size(); }

	// Nothing is written past the buffer: the asserts were off in a release build, and a chat line
	// of a long name to the allies overwrote memory. A string is cut to the room left (a zero-ended
	// one keeps its zero), a number that doesn't fit is left out; the first such packet is reported.
	bool room(size_t n) {
		if (rem() >= n)
			return true;
		if (!overflowed) {
			static int reported = 0;
			if (reported++ < 5)
				printf("WARNING: network packet of type %d over %d bytes: cut\n", size() ? (int)data[0] : -1, (int)NET_MAX_PACKET_SIZE);
		}
		overflowed = true;
		return false;
	}
	void writeUint8(uint8_t a) { if (room(1)) { *nextWritePnt = a; nextWritePnt++; } }
	void writeUint16(uint16_t a) { if (room(2)) { memcpy(nextWritePnt, &a, 2); nextWritePnt += 2; } }
	void writeUint32(uint32_t a) { if (room(4)) { memcpy(nextWritePnt, &a, 4); nextWritePnt += 4; } }
	void writeFloat(float a) { if (room(4)) { memcpy(nextWritePnt, &a, 4); nextWritePnt += 4; } }
	void writeString(const std::string &str) { const size_t len = room(str.size()) ? str.size() : rem(); memcpy(nextWritePnt, str.c_str(), len); nextWritePnt += len; }
	// A string too long for the packet is cut where a letter begins (never inside a UTF-8 sequence) and still ends in its zero.
	void writeStringZ(const std::string &str) {
		if (room(str.size() + 1)) { writeString(str); writeUint8(0); return; }
		if (!rem()) return;
		writeString(cutUtf8(str, rem() - 1)); writeUint8(0);
	}
	// str's first bytes, at most max, ending where a letter begins.
	static std::string cutUtf8(const std::string &str, size_t max) {
		if (str.size() <= max) return str;
		size_t end = max;
		while (end > 0 && ((unsigned char)str[end] & 0xC0) == 0x80) end--;
		return str.substr(0, end);
	}
	// str with every byte that isn't part of a valid UTF-8 letter made '?' (overlong forms, surrogates
	// and beyond U+10FFFF too): a changed client's name or chat line in a JSON dump threw (nlohmann
	// type_error 316) and ended the host's game
	static std::string validUtf8(const std::string &str) {
		std::string out;
		out.reserve(str.size());
		const size_t n = str.size();
		for (size_t i = 0; i < n;) {
			const unsigned char c = (unsigned char)str[i];
			size_t len = c < 0x80 ? 1 : (c & 0xE0) == 0xC0 ? 2 : (c & 0xF0) == 0xE0 ? 3 : (c & 0xF8) == 0xF0 ? 4 : 0;
			bool ok = len > 0 && i + len <= n;
			uint32_t cp = len == 1 ? c : len == 2 ? (c & 0x1F) : len == 3 ? (c & 0x0F) : (c & 0x07);
			for (size_t k = 1; ok && k < len; k++) {
				const unsigned char d = (unsigned char)str[i + k];
				ok = (d & 0xC0) == 0x80;
				cp = (cp << 6) | (d & 0x3F);
			}
			if (ok && len > 1)
				ok = !(len == 2 && cp < 0x80) && !(len == 3 && cp < 0x800) && !(len == 4 && cp < 0x10000)
					&& !(cp >= 0xD800 && cp <= 0xDFFF) && cp <= 0x10FFFF;
			if (ok) {
				out.append(str, i, len);
				i += len;
			}
			else {
				out.push_back('?');
				i++;
			}
		}
		return out;
	}
	void writeVector3(const Vector3 &vec) { writeFloat(vec.x); writeFloat(vec.y); writeFloat(vec.z); }

	void writeValues(uint8_t a) { writeUint8(a); }
	void writeValues(uint16_t a) { writeUint16(a); }
	void writeValues(uint32_t a) { writeUint32(a); }
	void writeValues(int32_t a) { writeUint32((uint32_t)a); }
	void writeValues(float a) { writeFloat(a); }
	void writeValues(const std::string & str) { writeStringZ(str); }
	void writeValues(const Vector3 &vec) { writeVector3(vec); }
	template<typename T, typename ... Args> void writeValues(T val, Args ... rest) { writeValues(val); writeValues(rest...); }

	std::string getString() const { return std::string((char*)data, size()); }

	//NetPacketWriter() : nextWritePnt(data) {}
	NetPacketWriter(uint8_t type) { nextWritePnt = data;  writeUint8(type); }
};

struct NetPacket {
	//std::unique_ptr<uint8_t> data;
	std::string data;
	NetPacket(const std::string &data) : data(data) {}
	NetPacket(const std::string &&data) : data(data) {}
};

// A packet with a list of any length: the same bytes NetPacketWriter would write, not cut at its 256
// (the holes in the ice, the fires the weather puts out); a link sends a packet of any size.
struct NetLongWriter {
	std::string data;
	NetLongWriter(uint8_t type) { writeUint8(type); }
	void writeUint8(uint8_t a) { data.append((const char*)&a, 1); }
	void writeUint16(uint16_t a) { data.append((const char*)&a, 2); }
	void writeUint32(uint32_t a) { data.append((const char*)&a, 4); }
	void writeFloat(float a) { data.append((const char*)&a, 4); }
};

// A packet of its type, a zero-ended string of any length and then `after`'s bytes: the same bytes
// NetPacketWriter would write, for a file's path (a map in a deep folder runs past its 256 bytes,
// and a cut path loads another file or none); a link sends a packet of any size.
inline NetPacket NetStringPacket(uint8_t type, const std::string &str, const std::string &after = std::string()) {
	std::string s(1, (char)type);
	s += str;
	s.push_back('\0');
	s += after;
	return NetPacket(std::move(s));
}

struct NetLocalBuffer {
	std::mutex mutex;
	std::queue<NetPacket> queue;
};

struct NetLink {
	// Reading
	virtual bool available() = 0;
	virtual NetPacket receive() = 0;
	virtual void send(const NetPacket &packet) = 0;

	void send(const NetPacketWriter &writer) { send(NetPacket(writer.getString())); }

	// Ends the connection (the other side sees it gone): at once, or once what was sent before
	// has gone out. Links of no network (NetLocalLink) do nothing.
	virtual void disconnect(bool afterSending) {}
	// The newest packet of that type waiting to be read, left in the queue (the loading screen's
	// rows while the client is busy loading); none: false
	virtual bool peekLast(uint8_t type, std::string& data) { return false; }
	virtual ~NetLink() = default;

	//int beginRead() = 0;
	//void endRead() = 0;
};

// A client of nobody: what a lockstep game's server has for the other peers' clients (their
// own servers send them their game), sends go nowhere, nothing comes
struct NetNullLink : NetLink {
	bool available() override { return false; }
	NetPacket receive() override { return NetPacket(std::string()); }
	void send(const NetPacket&) override {}
};

struct NetLocalLink : NetLink {
	NetLocalBuffer *inMessages, *outMessages;

	bool available() override;
	NetPacket receive() override;
	void send(const NetPacket &packet) override;
	bool peekLast(uint8_t type, std::string& data) override;

	NetLocalLink(NetLocalBuffer *inMessages, NetLocalBuffer *outMessages) : inMessages(inMessages), outMessages(outMessages) {}
};
