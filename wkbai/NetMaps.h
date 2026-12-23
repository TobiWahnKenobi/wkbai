// wkbai - the host's map for a multiplayer game's guests. A guest may lack the host's map
// folder (MapFolder.h), or have one of the same name that differs; it gets the host's compiled
// copy (map.json and the cache's map.bcm, map.wkbmap, map.water and level.txt), kept for this
// game only in the user folder's netmaps\<hash>\<name>.wkbai: its own folder of that name is
// never touched, and the copy is loaded as it came, never compiled again (the same map on every
// computer whatever its compiler did).
//
// The host offers the map it plays (NETCLIMSG_MAP_OFFER: the folder's game path, its title, the
// package's hash and size); a guest whose own copy has another hash (or none) asks its player
// (the lobby's "To play on this host you need to download ..." dialog), and says what it has
// or wants (NETSRVMSG_MAP_STATE). The host sends the files in parts (NETCLIMSG_MAP_FILE) and
// doesn't start while a guest lacks the map; the guest checks the hash and, for the game, uses
// the copy instead of its own folder (MapFolder::Resolve).

#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct NetLink;

namespace NetMaps {
	// a map's files at most (the host's offer is refused beyond it, a guest drops a larger one)
	constexpr uint64_t MAX_BYTES = 256ull << 20;
	constexpr uint32_t MAX_FILES = 32;
	// a NETCLIMSG_MAP_FILE's bytes at most
	constexpr uint32_t PART = 48 * 1024;

	struct File {
		std::string name; // "map.json", "build/map.bcm", ...
		std::string data;
	};
	struct Package {
		std::string gamePath; // "Maps\<name>.wkbai"
		std::string title;    // "<name>"
		std::string hash;     // 16 hex digits
		std::vector<File> files;
		uint64_t bytes() const;
	};

	// The map folder a level plays on, as its game path ("Maps\<name>.wkbai"): a map folder's
	// level ("Save_Games\<name>.wkbai", "<name>.wkbai"), a save game whose MAP is one. "" when it
	// is none (an original level: every computer has the game's own).
	std::string MapFolderOf(const std::string& level);
	// the package's hash over its files (their names and bytes)
	std::string HashOf(const std::vector<File>& files);
	// This computer's copy of a map folder, compiled (fresh: no compile here); false when there
	// is none or its cache isn't fresh. The hash of what it would send (cached by the files' times).
	bool Read(const std::string& gamePath, Package& out);
	std::string LocalHash(const std::string& gamePath);

	// the copy received for this hash (netmaps\<hash>\<name>.wkbai), empty when there is none
	std::filesystem::path Cached(const std::string& hash);
	// whether this computer can play the host's map: its own has the hash, or the copy is here
	bool Have(const std::string& gamePath, const std::string& hash);
	// For the game: the copy instead of this computer's own folder (when that one differs).
	// False when neither is the host's. StopUsing: the own folders again (a game over).
	bool Use(const std::string& gamePath, const std::string& hash);
	void StopUsing();
	// the copy in use for a game path ("" none): a recording keeps the hash
	std::string UsedHash(const std::string& gamePath);
	// A recording's maps: the copies in use as it starts (netmaps.txt in its folder, "<hash>
	// <game path>" a line each), used again by its replay when they are still here. False: not
	// written (none in use is true)
	bool WriteInUse(const std::filesystem::path& recording);
	void UseRecorded(const std::filesystem::path& recording);

	// the received files written to the cache, the hash checked; the folder, or empty (error says why)
	std::filesystem::path Store(const Package& package, std::string& error);
	// whether a received file's name is one a package has (no paths, no other files)
	bool AllowedName(const std::string& name);

	// the messages (raw packets: type byte, then the fields)
	std::string OfferPacket(const std::string& gamePath, const std::string& title, const std::string& hash, uint64_t bytes);
	std::string StatePacket(uint8_t state, const std::string& hash);
	enum State : uint8_t { STATE_HAVE = 0, STATE_WANT = 1, STATE_WAITING = 2, STATE_DECLINED = 3 };

	// The host: the parts of a package to one guest, a few each tick
	struct Sender {
		std::shared_ptr<const Package> package;
		size_t file = 0;
		uint64_t offset = 0;
		bool done() const;
		// up to budget bytes sent now; the bytes sent
		uint64_t pump(NetLink* link, uint64_t budget);
	};
	// The guest: the parts as they come, the package when all came
	struct Receiver {
		std::string hash, gamePath, title;
		uint64_t expected = 0, received = 0;
		uint32_t fileCount = 0;
		std::map<uint32_t, File> files;
		std::map<uint32_t, uint64_t> fileSizes;
		std::string error;
		bool complete = false;
		void begin(const std::string& gamePath, const std::string& title, const std::string& hash, uint64_t bytes);
		// a NETCLIMSG_MAP_FILE (the packet's bytes after its type); false: not this package's
		bool add(const std::string& body);
		Package take();
	};
}
