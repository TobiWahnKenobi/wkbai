// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct BCPFileData
{
	uint32_t offset, endos, size, unk, form;
};

struct BCPFile
{
	uint32_t id;
	uint64_t time;
	std::string name;
};

class BCPWriter
{
private:
	FILE * file;
	std::vector<BCPFileData> ftable;

	void write8(uint8_t n) { fwrite(&n, 1, 1, file); }
	void write16(uint16_t n) { fwrite(&n, 2, 1, file); }
	void write32(uint32_t n) { fwrite(&n, 4, 1, file); }

public:
	struct WDirectory
	{
		std::vector<WDirectory*> dirs;
		std::vector<BCPFile> files;
		std::string name;
		BCPWriter *writer;

		WDirectory* addDir(const char *name);
		void insertFile(uint32_t id, const char *name);
		~WDirectory();

		void write();
	};
	WDirectory root;

	BCPWriter(const char *fn);
	uint32_t createFile(void *pnt, uint32_t siz);
	void finalize();
	void copyFile(const char *fn);
};

extern std::filesystem::path g_gamePath;
// Where the player's own files go (save games), so the game folder is never written to:
// "userPath" in wkconfig.json, else %APPDATA%\wkbai (copied from %APPDATA%\wkbre2 the first time). Its "saved" folder is searched before the game's.
extern std::filesystem::path g_userPath;
extern bool g_allowDataDirectory, g_macFileNamesFallbackEnabled;

// A content source mounted on top of data.bcp
struct ModInfo {
	std::string id;          // "<name>.bcp" (game folder archive), "data/" (loose files of the game folder) or "mods/<folder>"
	std::string name;        // display name (from mod.json if present)
	std::string description; // from mod.json
	std::string kind;        // human-readable source type
	bool enabled = true;
	uint64_t newestTime = 0; // newest file timestamp (FILETIME), orders the list in original mode
	// From mod.json: its own id (others name it in "requires"; default: the folder name), its
	// version, the mods it needs, and the oldest mod format ("wkbai", formerly "wkbre2") it works with
	std::string modId, version;
	std::vector<std::string> dependencies; // mod.json "requires"
	int apiVersion = 0;
	// the campaigns it brings (mod format 3: Campaigns\<id>\campaign.json, Campaign.h), by id
	std::vector<std::string> campaigns;
	// Why it may not work, "" if nothing: a needed mod missing or disabled, a newer mod format
	std::string problem;
	// the same for the mods page, which shows it in the player's language: what is wrong
	// ("missing", "disabled", "newer") and the mod or format it is about
	std::vector<std::pair<std::string, std::string>> problems;
	// Its files that change the game's logic (IsLogicFile: game set scripts, levels, maps, save
	// games), and a hash of their paths and timestamps; 0 files: it only changes how the game
	// looks or sounds (meshes, textures, sounds, the UI scripts)
	int logicFiles = 0;
	std::string logicHash;
	// mounted for a multiplayer game only (SetSessionMods): the host's mod as it sent it
	bool session = false;
};

// Whether a file (a game path) is part of the game's logic, which every computer in a
// multiplayer game must have alike: the game set's scripts (.cpp, .gsf, .h, and .txt in the game
// set), levels and save games (.lvl, .sav) and maps (.bcm)
bool IsLogicFile(const std::string& path);
// What this computer's game logic is made of, for multiplayer (and matchmaking listings):
// { "base": { "logic": hash, "files": n }, "customOrder": bool,
//   "mods": [ { "id", "modId", "name", "version", "logic", "files" }, ... ] } (the enabled ones,
// in load order). As JSON text.
std::string ModManifest();
// "" when two manifests have the same game logic (the same data.bcp logic and the same mods with
// logic files, in the same order when that order decides), else what differs, for the player
std::string CompareModLogic(const std::string& hostManifest, const std::string& guestManifest);
// A mod's logic files (game path, timestamp), and one of them loaded; by ModInfo::id
std::vector<std::pair<std::string, uint64_t>> ModLogicFileList(const std::string& modSourceId);
bool LoadModFile(const std::string& modSourceId, const std::string& path, std::string& data);
// A multiplayer game's mods (the host's): the mods with logic files are exactly these, in this
// order - a mod of this computer's (folder empty) or one the host sent (its folder); this
// computer's mods without logic files stay as the player set them. InitFileSystem mounts them
// until ClearSessionMods.
struct SessionMod { std::string id, name; std::filesystem::path folder; };
void SetSessionMods(const std::vector<SessionMod>& mods, bool customOrder);
void ClearSessionMods();
bool HasSessionMods();
// a file's timestamp (FILETIME, as the file sources report it) set
void SetFileTimeOf(const std::filesystem::path& path, uint64_t fileTime);
// a file's time as the system clock's and back (std::chrono::clock_cast, which libc++ lacks)
#include <chrono>
std::chrono::system_clock::time_point FileTimeToSystem(std::filesystem::file_time_type t);
std::filesystem::file_time_type SystemToFileTime(std::chrono::system_clock::time_point t);

// The mod format this build supports (mod.json "wkbai"; "wkbre2" before the rename): 1 = folders and archives overriding any
// game file, mod.json, Lua\FrontEnd\*.lua and Lua\InGame\*.lua extending the UI scripts;
// 2 = also .png/.dds/.ktx2 replacing a .tga/.pcx texture of any size (Bitmap::replacementFile);
// 3 = also campaigns (Campaigns\<id>\campaign.json, Campaign.h) listed on the Campaign screen, and
// text added by key (Languages\Add\*.txt merged over Languages\Language.txt, Language.h). A mod of
// format 1 or 2 loads as before; one of a newer format than this is marked (ModInfo::problem).
constexpr int MOD_API_VERSION = 3;

// Mounts data.bcp and the enabled mods according to wkconfig.json ("disabledMods", "modLoadOrder", "modsPath").
// Without "modLoadOrder" files resolve like the original game: data.bcp and all mods form one group
// and each file comes from the source with the newest timestamp. With it, mods are layered in that
// order on top of data.bcp and a later mod overrides an earlier one.
void InitFileSystem();
// Discovered mods in their current load order (lowest priority first)
const std::vector<ModInfo>& GetMods();
bool IsCustomModLoadOrder();
// Saves the mods' enabled state and, if customOrder, their order to wkconfig.json, then remounts
void ApplyModConfiguration(const std::vector<ModInfo>& mods, bool customOrder);
// Which archive or folder a file is loaded from ("" if it isn't in data.bcp or a mod)
std::string DescribeFileSource(const char* fn);

// str with each byte that begins no whole, shortest, valid UTF-8 character (a cut sequence, an
// overlong form, a surrogate, past U+10FFFF) as U+FFFD; str itself when it is valid
std::string Utf8Repaired(const std::string& str);
// a line a host (or a relay anyone may run) sends the screen: max bytes at most, cut where a
// character begins, valid UTF-8, control characters as spaces. One of megabytes was measured and
// drawn every frame
std::string HostLine(const std::string& text, size_t max);
// how many of a host's or relay's lines are taken: burst at once, then perSecond (a relay sending
// them without end filled the log, and the disk with it)
struct LineRate {
	float burst, perSecond;
	float left = burst;
	uint32_t at = 0;
	uint64_t refused = 0;
	bool take(uint32_t nowMs)
	{
		left += (float)(nowMs - at) * perSecond / 1000.0f;
		if (left > burst)
			left = burst;
		at = nowMs;
		if (left < 1.0f) {
			refused++;
			return false;
		}
		left -= 1.0f;
		return true;
	}
};
// UTF-8 conversions between std::string and paths. In C++20, path::u8string() returns
// std::u8string and std::filesystem::u8path is deprecated. (Text that isn't UTF-8 made the path
// throw on Windows: a host mod file's or a map's name from a host or a relay anyone may run
// ended the program; now its bad bytes are U+FFFD.)
inline std::filesystem::path PathFromUtf8(const std::string& str) {
	const std::string valid = Utf8Repaired(str);
	return std::filesystem::path(std::u8string(valid.begin(), valid.end()));
}
inline std::string PathToUtf8(const std::filesystem::path& path) {
	std::u8string u8 = path.u8string();
	return std::string(u8.begin(), u8.end());
}
// name (one part of a path, no folder) is one Windows takes as a file's or a folder's: not
// empty, ".", "..", ending in a dot or a space, with <>:"/\|?* or a control character, or a
// device's name (CON, NUL, COM1, LPT9, CONIN$, with an extension too, or a superscript 1-3). A
// file from a host or a relay anyone may run named COM1.lua went to the serial port on Windows 10
bool FileNameOk(const std::string& name);

void LoadBCP(const char *fn); // kept for existing callers; mounts everything via InitFileSystem()
void LoadFile(const char *fn, char **out, int *outsize, int extraBytes = 0);
//void TestBCP();
int FileExists(const char *fn);
// The timestamp (FILETIME) of the copy LoadFile would read, 0 if none: a changed file in a mod
// folder or redata gets a new one (hot reload); files in archives keep theirs
uint64_t FileModificationTime(const char* fn);
std::vector<std::string> *ListFiles(const char *dn, std::vector<std::string> *gsl = nullptr);
std::vector<std::string> *ListDirectories(const char *dn);
//void SetGameDir();