// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "../UpdateCheck.h"
#include "../help/Help.h"
#include "../AgentUi.h"
#include "../client.h"
#include "../Environment.h"
#include "FrontEnd.h"
#include "../MapFolder.h"
#include "../terrain.h"
#include "LuaScripts.h"
#include "MenuOptions.h"
#include "../gfx/GraphicsPresets.h"
#include "../gfx/RenderSettings.h"
#include "KeyBindings.h"
#include "CampaignProfile.h"
#include "../Campaign.h"
#include "../gfx/BitmapFont.h"
#include "../LocalizationLua.h"
#include "../HostText.h"
#include "GeneralNames.h"
#include "../gfx/bitmap.h"
#include "../gfx/renderer.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_internal.h"
#include "../file.h"
#include "../window.h"
#include "../platform.h"
#include "../Language.h"
#include "../SoundPlayer.h"
#include "../util/StriCompare.h"
#include "../settings.h"
#include "../matchmaking/Matchmaking.h"
#include "../AIController.h"
#include <nlohmann/json.hpp>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_timer.h>
#include <sol/sol.hpp>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <algorithm>
#include <memory>
#include <sstream>
#include <filesystem>
#include <chrono>
#include <ctime>

namespace {
	FrontEnd* g_frontEnd = nullptr;

	// JSON as a Lua value: objects as tables by key, arrays as tables from 1, null as nil
	sol::object JsonToLua(sol::state& lua, const nlohmann::json& j)
	{
		switch (j.type()) {
		case nlohmann::json::value_t::object: {
			sol::table t = lua.create_table();
			for (const auto& [k, v] : j.items())
				t[k] = JsonToLua(lua, v);
			return t;
		}
		case nlohmann::json::value_t::array: {
			sol::table t = lua.create_table();
			int i = 1;
			for (const auto& v : j)
				t[i++] = JsonToLua(lua, v);
			return t;
		}
		case nlohmann::json::value_t::string: return sol::make_object(lua, j.get<std::string>());
		case nlohmann::json::value_t::boolean: return sol::make_object(lua, j.get<bool>());
		case nlohmann::json::value_t::number_integer:
		case nlohmann::json::value_t::number_unsigned: return sol::make_object(lua, j.get<int64_t>());
		case nlohmann::json::value_t::number_float: return sol::make_object(lua, j.get<double>());
		default: return sol::lua_nil;
		}
	}

	struct Image {
		texture tex = nullptr;
		int width = 0, height = 0;
		std::vector<uint8_t> alpha; // kept for imageAlpha (hit tests on shaped images)
	};

	// An AI General: a PLAYER blueprint "... Kingmaker" of the original's AI_Personalities.gsf, or
	// one the player made with the AI General Editor (Warrior Kings Game Set\AI Generals\*.gsf)
	struct General {
		std::string blueprint, nameTag, name, portrait, background, category, alignment;
		bool custom = false;
		std::map<std::string, float> stats; // STARTS_WITH_ITEM of a custom one
	};

	const char* const AI_GENERALS_DIR = "Warrior Kings Game Set\\AI Generals";

	// Read from the game set files themselves, as the menus have no game set loaded
	void ReadGenerals(const std::string& path, bool custom, std::vector<General>& generals)
	{
		if (!FileExists(path.c_str()))
			return;
		char* data = nullptr;
		int size = 0;
		LoadFile(path.c_str(), &data, &size, 1);
		std::istringstream in(std::string(data, size));
		free(data);
		auto quoted = [](const std::string& line) {
			const size_t a = line.find('"'), b = line.rfind('"');
			return (a != std::string::npos && b > a) ? line.substr(a + 1, b - a - 1) : std::string();
		};
		auto word = [](std::istringstream& ls) { std::string w; ls >> w; return w; };
		const size_t first = generals.size();
		std::string line;
		while (std::getline(in, line)) {
			if (!line.empty() && line.back() == '\r')
				line.pop_back();
			std::istringstream ls(line);
			const std::string key = word(ls);
			if (key == "PLAYER") {
				const std::string name = quoted(line);
				if (name.size() > 10 && name.compare(name.size() - 10, 10, " Kingmaker") == 0) {
					generals.push_back({ name });
					generals.back().custom = custom;
				}
			}
			else if (generals.size() == first || key.empty())
				continue;
			else if (key == "END_PLAYER" || key == "END_GAME_OBJECT")
				continue;
			else if (key == "STARTS_WITH_NAME_TAG")
				generals.back().nameTag = word(ls);
			else if (key == "STARTS_WITH_NAME")
				generals.back().name = quoted(line);
			else if (key == "GENERAL_PORTRAIT")
				generals.back().portrait = quoted(line);
			else if (key == "GENERAL_BACKGROUND")
				// a Language.txt key, or (made in the editor) the text itself
				generals.back().background = line.find('"') != std::string::npos ? "\"" + quoted(line) : word(ls);
			else if (key == "GENERAL_CATEGORY")
				generals.back().category = word(ls);
			else if (key == "GENERAL_ALIGNMENT")
				generals.back().alignment = quoted(line);
			else if (key == "STARTS_WITH_ITEM" && custom) {
				const std::string item = quoted(line);
				const size_t end = line.rfind('"');
				generals.back().stats[item] = (float)atof(line.c_str() + end + 1);
			}
		}
	}

	std::vector<General> LoadGenerals()
	{
		std::vector<General> generals;
		ReadGenerals("Warrior Kings Game Set\\AI\\Kingmaker AI\\Personalities\\AI_Personalities.gsf", false, generals);
		std::unique_ptr<std::vector<std::string>> files(ListFiles(AI_GENERALS_DIR));
		if (files) {
			std::sort(files->begin(), files->end());
			for (const std::string& f : *files)
				if (f.size() > 4 && StrCICompare(std::string_view(f).substr(f.size() - 4), ".gsf") == 0)
					ReadGenerals(std::string(AI_GENERALS_DIR) + "\\" + f, true, generals);
		}
		// only the ones the original lists (with a category)
		generals.erase(std::remove_if(generals.begin(), generals.end(), [](const General& g) { return g.category.empty(); }), generals.end());
		return generals;
	}

	// Valhalla's companies (Companies.cpp: COMPANY blocks) and the tags they use, for the lobby's
	// Army Enlistment (the menu has no game set loaded; read as the generals are)
	struct Company {
		std::string name, nameTag, descriptionTag, unitTypeTag, platform, thumbnail;
		std::vector<std::string> alignments;
		int cost = 0;
	};
	struct Companies {
		std::vector<Company> list;
		std::vector<std::string> alignments, platforms; // DECLARE_ALIGNMENT_TAG, DECLARE_WEAPON_PLATFORM_TAG
	};
	Companies LoadCompanies()
	{
		Companies c;
		const char* path = "Warrior Kings Game Set\\Companies.cpp";
		if (!FileExists(path))
			return c;
		char* data = nullptr;
		int size = 0;
		LoadFile(path, &data, &size, 1);
		std::istringstream in(std::string(data, size));
		free(data);
		auto quoted = [](const std::string& line) {
			const size_t a = line.find('"'), b = line.find('"', a == std::string::npos ? 0 : a + 1);
			return (a != std::string::npos && b != std::string::npos && b > a) ? line.substr(a + 1, b - a - 1) : std::string();
		};
		std::string line;
		bool inComment = false;
		Company* current = nullptr;
		while (std::getline(in, line)) {
			if (!line.empty() && line.back() == '\r')
				line.pop_back();
			if (inComment) {
				if (line.find("*/") != std::string::npos)
					inComment = false;
				continue;
			}
			if (const size_t c2 = line.find("//"); c2 != std::string::npos)
				line.resize(c2);
			if (line.find("/*") != std::string::npos) {
				inComment = line.find("*/") == std::string::npos;
				continue;
			}
			std::istringstream ls(line);
			std::string key, value;
			ls >> key;
			if (key == "DECLARE_ALIGNMENT_TAG")
				c.alignments.push_back(quoted(line));
			else if (key == "DECLARE_WEAPON_PLATFORM_TAG")
				c.platforms.push_back(quoted(line));
			else if (key == "COMPANY") {
				c.list.push_back({ quoted(line) });
				current = &c.list.back();
			}
			else if (key == "END_COMPANY")
				current = nullptr;
			else if (current) {
				if (key == "NAME_TAG") ls >> current->nameTag;
				else if (key == "DESCRIPTION_TAG") ls >> current->descriptionTag;
				else if (key == "UNIT_TYPE_TAG") ls >> current->unitTypeTag;
				else if (key == "AVAILABLE_TO_ALIGNMENT") current->alignments.push_back(quoted(line));
				else if (key == "WEAPON_PLATFORM") current->platform = quoted(line);
				else if (key == "THUMBNAIL_BITMAP") current->thumbnail = quoted(line);
				else if (key == "RESOURCE_POINT_COST") ls >> current->cost;
			}
		}
		return c;
	}

	// Saved Valhalla armies (the lobby's Save Army / Load Army), in the user folder
	std::filesystem::path ArmyFile(const std::string& name)
	{
		return g_userPath / "saved" / "Armies" / PathFromUtf8(name + ".army");
	}

	// The file of a general made in the editor, in the user folder (never the game folder)
	std::filesystem::path CustomGeneralFile(const std::string& name)
	{
		return g_userPath / "saved" / "Warrior Kings Game Set" / "AI Generals" / PathFromUtf8(name + ".gsf");
	}

	// What the Replays list shows of a recording: the name the player gave it (name.txt), its map
	// (setup.json's level, else the level's NAME in start.sav) and its length (events.bin's
	// stepped calls, as Server::startReplay reads them). Kept per folder until a file changes.
	struct RecordingInfo {
		std::string name, map;
		uint64_t lengthMs = 0;
	};

	std::string ReadSmallFile(const std::filesystem::path& path, size_t limit)
	{
		std::string text;
		if (FILE* f = _wfopen(path.wstring().c_str(), L"rb")) {
			char buf[4096];
			size_t n;
			while (text.size() < limit && (n = fread(buf, 1, std::min(sizeof(buf), limit - text.size()), f)) > 0)
				text.append(buf, n);
			fclose(f);
		}
		return text;
	}

	RecordingInfo recordingInfo(const std::filesystem::path& folder)
	{
		struct Cached { std::filesystem::file_time_type events, name; RecordingInfo info; };
		static std::map<std::filesystem::path, Cached> cache;
		std::error_code ec;
		const auto eventsTime = std::filesystem::last_write_time(folder / "events.bin", ec);
		const auto nameTime = std::filesystem::last_write_time(folder / "name.txt", ec);
		if (auto it = cache.find(folder); it != cache.end() && it->second.events == eventsTime && it->second.name == nameTime)
			return it->second.info;
		RecordingInfo info;
		info.name = ReadSmallFile(folder / "name.txt", 200);
		while (!info.name.empty() && (info.name.back() == '\n' || info.name.back() == '\r' || info.name.back() == ' '))
			info.name.pop_back();
		const nlohmann::json setup = nlohmann::json::parse(ReadSmallFile(folder / "setup.json", 1 << 20), nullptr, false);
		if (setup.is_object())
			info.map = setup.value("level", std::string());
		if (info.map.empty()) {
			// the level's NAME "<file>.lvl", near the start of the save game
			const std::string sav = ReadSmallFile(folder / "start.sav", 64 << 10);
			for (size_t at = sav.find("\nLEVEL "); at != std::string::npos;) {
				const size_t q = sav.find("NAME \"", at);
				const size_t e = q == std::string::npos ? q : sav.find('"', q + 6);
				if (e != std::string::npos)
					info.map = sav.substr(q + 6, e - q - 6);
				break;
			}
		}
		if (const size_t dot = info.map.rfind('.'); dot != std::string::npos)
			info.map.resize(dot);
		if (FILE* f = _wfopen((folder / "events.bin").wstring().c_str(), L"rb")) {
			char magic[7] = {};
			uint8_t clients = 0;
			if (fread(magic, 1, 7, f) == 7 && memcmp(magic, "WKBREC1", 7) == 0 && fread(&clients, 1, 1, f) == 1
				&& fseek(f, 4L * clients, SEEK_CUR) == 0) {
				int type;
				while ((type = fgetc(f)) != EOF) {
					if (type == 'S') {
						uint32_t ms = 0, count = 0;
						uint8_t paused = 0;
						if (fread(&ms, 4, 1, f) != 1 || fread(&paused, 1, 1, f) != 1 || fread(&count, 4, 1, f) != 1)
							break;
						info.lengthMs += (uint64_t)ms * count;
					}
					else if (type == 'M') {
						uint8_t client = 0;
						uint16_t length = 0;
						if (fread(&client, 1, 1, f) != 1 || fread(&length, 2, 1, f) != 1 || fseek(f, length, SEEK_CUR) != 0)
							break;
					}
					else if (type == 'R') {
						if (fseek(f, 10, SEEK_CUR) != 0)
							break;
					}
					else
						break;
				}
			}
			fclose(f);
		}
		cache[folder] = { eventsTime, nameTime, info };
		return info;
	}
}

struct FrontEnd::Impl {
	IRenderer* gfx;
	sol::state lua;
	bool scriptOk = false;
	UIScriptFiles scriptFiles; // what loadScripts ran (hot reload)
	uint64_t scriptCheckTime = 0;
	Language lang;
	std::map<std::string, Image, StrCICompareClass> images;
	std::map<std::string, std::unique_ptr<BitmapFont>, StrCICompareClass> fonts;
	std::vector<Request> requests;
	std::vector<std::string> saveGames;
	std::string currentSave;
	bool canSave = true;
	std::vector<Guest> guests;
	std::vector<std::string> chat, chatShown; // (as it came, and in the player's language)
	std::string lobbyState, lobbyStatus;
	// the host's map for a guest (setMapDownload), the host's wait for its guests' (setMapWaiting)
	std::string joiningTo; // (setJoining)
	bool joiningRelay = false;
	std::string mapDownloadState, mapDownloadTitle, mapDownloadError, mapWaiting;
	uint64_t mapDownloadBytes = 0, mapDownloadDone = 0;
	bool singlePlayer = true;
	Place place = Place::MAIN_MENU;
	uint64_t lastFrameTicks = 0; // SDL_GetTicks() of the last frame() (askQuit: a menu is drawn)
	bool quitPending = false;    // askQuit in game, the menu closed: the game opens it (takeQuitPending)
	ImDrawList* drawList = nullptr;
	std::vector<General> generals;
	bool generalsLoaded = false;
	Companies companies;
	bool companiesLoaded = false;
	// in game: the game text windows and objectives to draw, and the screen areas the windows
	// covered (last frame), for gameWindowsWantMouse
	std::vector<GameWindow> gameWindows;
	Objectives objectives;
	Diplomacy diplomacy;
	struct Area { float x, y, w, h; };
	std::vector<Area> windowAreas, nextWindowAreas;
	bool modalWindow = false, nextModalWindow = false;

	explicit Impl(IRenderer* gfx) : gfx(gfx) {}

	const Image& image(const std::string& path)
	{
		auto [it, isNew] = images.try_emplace(path);
		if (isNew) {
			if (FileExists(path.c_str())) {
				Bitmap bmp = Bitmap::loadBitmap(path.c_str());
				it->second.width = bmp.width;
				it->second.height = bmp.height;
				if (bmp.format == BMFORMAT_B8G8R8A8 || bmp.format == BMFORMAT_R8G8B8A8) {
					it->second.alpha.resize((size_t)bmp.width * bmp.height);
					for (size_t i = 0; i < it->second.alpha.size(); i++)
						it->second.alpha[i] = bmp.pixels[i * 4 + 3];
				}
				it->second.tex = gfx->CreateTexture(bmp, 1);
			}
			else
				printf("WARNING: menu image \"%s\" not found\n", path.c_str());
		}
		return it->second;
	}

	// The minimap image of a level's map, for a map preview: the level file names the map
	// (MAP "Maps\...\x.bcm"), and a .bcm keeps a 128x128 RGB image of its playable area right
	// after its header strings (docs/re/minimap.md). Cached under "level:<name>"; empty when the
	// map is no .bcm.
	const Image& levelPreview(const std::string& level)
	{
		auto [it, isNew] = images.try_emplace("level:" + level);
		if (!isNew)
			return it->second;
		std::string path = "Save_Games\\" + level;
		if (MapFolder::IsMapPath(path)) {
			// a map folder still compiling (in the background, the progress window over the menu):
			// nothing cached, asked again next frame
			path = MapFolder::LevelFileIfFresh(path);
			if (path.empty() && MapFolder::CompileProgress().background) {
				images.erase(it);
				static const Image none;
				return none;
			}
		}
		if (path.empty() || !FileExists(path.c_str()))
			return it->second;
		char* data = nullptr;
		int size = 0;
		LoadFile(path.c_str(), &data, &size, 1);
		data[size] = 0;
		std::string map;
		if (const char* m = strstr(data, "MAP \"")) {
			const char* end = strchr(m + 5, '"');
			if (end)
				map.assign(m + 5, end);
		}
		free(data);
		// a map folder's: the BCM of its cache
		if (MapFolder::IsMapPath(map))
			map = MapFolder::TerrainFileOf(map);
		if (map.size() < 4 || StrCICompare(std::string_view(map).substr(map.size() - 4), ".bcm") != 0 || !FileExists(map.c_str()))
			return it->second;
		LoadFile(map.c_str(), &data, &size);
		const uint8_t* fp = (const uint8_t*)data + 24;
		const uint8_t* fileEnd = (const uint8_t*)data + size;
		auto skipString = [&]() {
			if (fp + 2 > fileEnd) return false;
			const uint16_t bytes = *(const uint16_t*)fp;
			fp += 2 + bytes;
			return fp <= fileEnd;
		};
		// texture database path, scale, sun colour, sun vector, fog colour, sky directory
		bool ok = skipString();
		fp += 4 + 12 + 12 + 12;
		ok = ok && skipString() && fp + 128 * 128 * 3 <= fileEnd;
		if (ok) {
			Bitmap bmp;
			bmp.width = bmp.height = 128;
			bmp.format = BMFORMAT_R8G8B8A8;
			bmp.pixels.resize(128 * 128 * 4);
			for (int i = 0; i < 128 * 128; i++) {
				bmp.pixels[i * 4 + 0] = fp[i * 3 + 0];
				bmp.pixels[i * 4 + 1] = fp[i * 3 + 1];
				bmp.pixels[i * 4 + 2] = fp[i * 3 + 2];
				bmp.pixels[i * 4 + 3] = 255;
			}
			it->second.width = it->second.height = 128;
			it->second.tex = gfx->CreateTexture(bmp, 1);
		}
		free(data);
		return it->second;
	}

	// The start positions of a level's playable players ("Human Player"s, in the order of their
	// ids, as the skirmish slots), as fractions of its map's playable area with north up (as the
	// map's image): each player's Manor (Keep, Castle, Palace), else its start camera. Cached.
	std::map<std::string, std::vector<std::pair<float, float>>> levelStarts;
	const std::vector<std::pair<float, float>>& startsOf(const std::string& level)
	{
		auto [it, isNew] = levelStarts.try_emplace(level);
		if (!isNew)
			return it->second;
		std::string path = "Save_Games\\" + level;
		if (MapFolder::IsMapPath(path)) {
			path = MapFolder::LevelFileIfFresh(path);
			if (path.empty() && MapFolder::CompileProgress().background) {
				levelStarts.erase(it);
				static const std::vector<std::pair<float, float>> none;
				return none;
			}
		}
		if (path.empty() || !FileExists(path.c_str()))
			return it->second;
		char* data = nullptr;
		int size = 0;
		LoadFile(path.c_str(), &data, &size, 1);
		data[size] = 0;
		std::string map;
		if (const char* m = strstr(data, "MAP \"")) {
			const char* end = strchr(m + 5, '"');
			if (end)
				map.assign(m + 5, end);
		}
		// the players' blocks: "PLAYER <id> \"<blueprint>\"" (one tab in), their buildings and the
		// POSITION after each, their START_CAMERA_POS
		struct Start { uint32_t id; bool human; bool haveBase = false; float x = 0, z = 0, camX = 0, camZ = 0; };
		std::vector<Start> players;
		Start* cur = nullptr;
		bool baseNext = false;
		std::istringstream in(data);
		std::string line;
		while (std::getline(in, line)) {
			const size_t first = line.find_first_not_of(" \t");
			if (first == std::string::npos)
				continue;
			const std::string_view word = std::string_view(line).substr(first, line.find_first_of(" \t", first) - first);
			if (word == "PLAYER" && first == 1 && line.find('"') != std::string::npos) {
				Start s{ (uint32_t)strtoul(line.c_str() + first + 7, nullptr, 10), line.find("\"Human Player\"") != std::string::npos };
				players.push_back(s);
				cur = &players.back();
				baseNext = false;
			}
			else if (cur && word == "BUILDING" && !cur->haveBase) {
				for (const char* base : { "\"Manor\"", "\"Keep", "\"Castle", "\"Palace" })
					if (line.find(base) != std::string::npos)
						baseNext = true;
			}
			else if (cur && word == "POSITION" && baseNext) {
				sscanf(line.c_str() + first + 8, "%f %*f %f", &cur->x, &cur->z);
				cur->haveBase = true;
				baseNext = false;
			}
			else if (cur && word == "START_CAMERA_POS")
				sscanf(line.c_str() + first + 16, "%f %*f %f", &cur->camX, &cur->camZ);
		}
		free(data);
		if (map.empty() || !FileExists(map.c_str()))
			return it->second;
		Terrain trn;
		// (only its size: the generated ground transitions not made here, where no progress showed
		// and the lobby stood still for a minute the first time; the game's load makes them, its
		// loading screen showing their count)
		trn.texDb.withGeneratedTransitions = false;
		trn.readFromFile(map.c_str());
		const auto [w, d] = trn.getPlayableArea();
		std::sort(players.begin(), players.end(), [](const Start& a, const Start& b) { return a.id < b.id; });
		for (const Start& s : players) {
			if (!s.human)
				continue;
			const float x = s.haveBase ? s.x : s.camX, z = s.haveBase ? s.z : s.camZ;
			it->second.emplace_back(std::clamp(x / std::max(w, 1.0f), 0.0f, 1.0f), std::clamp(1.0f - z / std::max(d, 1.0f), 0.0f, 1.0f));
		}
		return it->second;
	}

	// "Morpheus 20" -> Fonts\Morpheus\20\*.font; "Drop_Shadow_White" -> Fonts\Drop_Shadow_White\*.font
	const BitmapFont* font(const std::string& name)
	{
		auto [it, isNew] = fonts.try_emplace(name);
		if (isNew) {
			std::string dir = "Fonts\\";
			const size_t space = name.rfind(' ');
			if (space != std::string::npos)
				dir += name.substr(0, space) + "\\" + name.substr(space + 1);
			else
				dir += name;
			std::unique_ptr<std::vector<std::string>> files(ListFiles(dir.c_str()));
			std::string file;
			if (files)
				for (const std::string& f : *files)
					if (f.size() > 5 && StrCICompare(std::string_view(f).substr(f.size() - 5), ".font") == 0)
						file = dir + "\\" + f;
			auto font = std::make_unique<BitmapFont>();
			if (!file.empty() && font->load(gfx, file))
				it->second = std::move(font);
			else
				printf("WARNING: menu font \"%s\" not found\n", name.c_str());
		}
		return it->second.get();
	}

	static uint32_t colourArg(sol::optional<uint32_t> c) { return c ? *c : 0xFFFFFFFF; }

	void bind()
	{
		lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::table);

		// Drawing; colours are 0xAABBGGRR (ImGui)
		lua.set_function("drawImage", [this](const std::string& path, float x, float y, float w, float h, sol::optional<uint32_t> colour) {
			const Image& img = image(path);
			if (img.tex)
				drawList->AddImage((ImTextureID)img.tex, ImVec2(x, y), ImVec2(x + w, y + h), ImVec2(0, 0), ImVec2(1, 1), colourArg(colour));
		});
		lua.set_function("drawImageUV", [this](const std::string& path, float x, float y, float w, float h, float u0, float v0, float u1, float v1, sol::optional<uint32_t> colour) {
			const Image& img = image(path);
			if (img.tex)
				drawList->AddImage((ImTextureID)img.tex, ImVec2(x, y), ImVec2(x + w, y + h), ImVec2(u0, v0), ImVec2(u1, v1), colourArg(colour));
		});
		lua.set_function("imageSize", [this](const std::string& path) {
			const Image& img = image(path);
			return std::make_tuple(img.width, img.height);
		});
		// The alpha (0..255) of an image's pixel, for hit tests on shaped images (0 outside)
		lua.set_function("imageAlpha", [this](const std::string& path, int x, int y) {
			const Image& img = image(path);
			if (x < 0 || y < 0 || x >= img.width || y >= img.height || img.alpha.empty())
				return 0;
			return (int)img.alpha[(size_t)y * img.width + x];
		});
		lua.set_function("drawRect", [this](float x, float y, float w, float h, uint32_t colour) {
			drawList->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), colour);
		});
		lua.set_function("drawFrame", [this](float x, float y, float w, float h, uint32_t colour, sol::optional<float> thickness) {
			drawList->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), colour, 0.0f, 0, thickness ? *thickness : 1.0f);
		});
		lua.set_function("pushClip", [this](float x, float y, float w, float h) { drawList->PushClipRect(ImVec2(x, y), ImVec2(x + w, y + h), true); });
		lua.set_function("popClip", [this]() { drawList->PopClipRect(); });
		// agent control: an interactive element drawn this frame (AgentUi's registry)
		lua.set_function("uiElement", [](const std::string& id, const std::string& label, float x, float y, float w, float h, sol::optional<bool> enabled, sol::optional<std::string> help) {
			AgentUi::Add(id, label, x, y, w, h, enabled.value_or(true), help.value_or(std::string()));
		});
		// the in-game help (help/Help.h): a part of a screen that is no button, with its help ids;
		// the screen being shown ("ui/frontend/<screen>"), for F1 over nothing
		lua.set_function("helpZone", [](const std::string& help, float x, float y, float w, float h) {
			AgentUi::AddHelpZone(help, x, y, w, h);
		});
		lua.set_function("setHelpScreen", [](const std::string& id) { Help::SetScreen(id); });
		// the main menu's Help button: the help at a page ("" or nil: the start page)
		lua.set_function("openHelp", [](sol::optional<std::string> ids) { Help::Open(ids && !ids->empty() ? *ids : "index"); });
		lua.set_function("drawText", [this](const std::string& fontName, float x, float y, const std::string& text, sol::optional<uint32_t> colour, sol::optional<float> scale) {
			if (const BitmapFont* f = font(fontName))
				f->draw(drawList, x, y, text, colourArg(colour), scale ? *scale : 1.0f);
		});
		lua.set_function("textWidth", [this](const std::string& fontName, const std::string& text, sol::optional<float> scale) {
			const BitmapFont* f = font(fontName);
			return f ? f->measure(text) * (scale ? *scale : 1.0f) : 0.0f;
		});
		lua.set_function("fontHeight", [this](const std::string& fontName, sol::optional<float> scale) {
			const BitmapFont* f = font(fontName);
			return f ? f->height * (scale ? *scale : 1.0f) : 0.0f;
		});
		lua.set_function("getText", [this](const std::string& key) { return lang.getText(key); });
		BindLocalization(lua);

		// Window, time and input
		// in points (window.h)
		lua.set_function("getWindowWidth", []() { return (int)(g_windowWidth / g_uiScale); });
		lua.set_function("getWindowHeight", []() { return (int)(g_windowHeight / g_uiScale); });
		lua.set_function("getTime", []() { return SDL_GetTicks() / 1000.0; });
		lua.set_function("isShiftHeld", []() { return g_modShift; });
		lua.set_function("getMouseX", []() { return UiMouseX(); });
		lua.set_function("getMouseY", []() { return UiMouseY(); });
		lua.set_function("getMouseWheel", []() { return g_mouseWheel; });
		lua.set_function("isMouseDown", [](int b) { return g_mouseDown[b % std::size(g_mouseDown)]; });
		lua.set_function("isMousePressed", [](int b) { return g_mousePressed[b % std::size(g_mousePressed)]; });
		lua.set_function("isMouseReleased", [](int b) { return g_mouseReleased[b % std::size(g_mouseReleased)]; });
		// An ImGui window (debug tools, the remaining ImGui menus) is under the mouse
		lua.set_function("isMouseOverOtherUi", []() { return ImGui::GetIO().WantCaptureMouse; });
		lua.set_function("isKeyPressed", [](const std::string& name) {
			const SDL_Scancode sc = SDL_GetScancodeFromName(name.c_str());
			return sc != SDL_SCANCODE_UNKNOWN && sc < (int)std::size(g_keyPressed) && g_keyPressed[sc];
		});
		lua.set_function("getTypedText", []() { return g_textTyped; });
		lua.set_function("playSound", [](const std::string& path) {
			if (FileExists(path.c_str()))
				SoundPlayer::getSoundPlayer()->playSound(path);
		});

		// The program
		lua.set_function("request", [this](const std::string& action, sol::optional<std::string> arg) {
			requests.push_back({ action, arg ? *arg : std::string() });
		});
		lua.set_function("getPlace", [this]() { return place == Place::IN_GAME ? "game" : "menu"; });
		// a game with day and night or seasons runs: its air makes the haze (EnvironmentView::Air).
		// (Not by g_environment alone: it keeps the last game's state in the main menu.)
		lua.set_function("gameHasAir", [this]() { return place == Place::IN_GAME && g_environment.air.on; });
		// the game text windows showing (oldest first): { id, text, page, pages, x, y, width,
		// atBottom, modal, buttons = { { text, x, y, width, height, enabled }, ... } }
		lua.set_function("getGameWindows", [this]() {
			sol::table list = lua.create_table();
			for (const GameWindow& w : gameWindows) {
				sol::table buttons = lua.create_table();
				for (const GameWindow::Button& b : w.buttons)
					buttons.add(lua.create_table_with("text", b.text, "x", b.x, "y", b.y, "width", b.width, "height", b.height, "enabled", b.enabled, "close", b.close));
				list.add(lua.create_table_with("id", w.id, "text", w.text, "page", w.page + 1, "pages", w.pages,
					"x", w.x, "y", w.y, "width", w.width, "atBottom", w.atBottom, "modal", w.modal, "buttons", buttons,
					"title", w.title, "general", w.general, "titleColour", w.titleColour));
			}
			return list;
		});
		// a screen area a game window covers this frame (the game gets no clicks there), and
		// whether it is modal (the game gets none at all)
		lua.set_function("reportGameWindowArea", [this](float x, float y, float w, float h, sol::optional<bool> modal) {
			nextWindowAreas.push_back({ x, y, w, h });
			if (modal && *modal)
				nextModalWindow = true;
		});
		// diplomacy: { statuses, players = { { id, name, general, colour, status, myOffer,
		// theirOffer }, ... } (this client's player first), relation(i, j), tributes = { { item,
		// name, have } }, enabled, news, tooltips (by window 1-3), canChange, notices = { { text,
		// colour, age } } }; statuses are 0-based ladder indices, -1 none
		lua.set_function("getDiplomacy", [this]() {
			const Diplomacy& d = diplomacy;
			sol::table statuses = lua.create_table();
			for (const std::string& s : d.statuses)
				statuses.add(s);
			sol::table players = lua.create_table();
			for (const Diplomacy::Player& p : d.players)
				players.add(lua.create_table_with("id", p.id, "name", p.name, "general", p.general, "colour", p.colour,
					"status", p.status, "myOffer", p.myOffer, "theirOffer", p.theirOffer));
			sol::table relations = lua.create_table();
			for (int r : d.relations)
				relations.add(r);
			sol::table tributes = lua.create_table();
			for (const Diplomacy::Tribute& tr : d.tributes)
				tributes.add(lua.create_table_with("item", tr.item, "name", tr.name, "have", tr.have));
			sol::table enabled = lua.create_table(), news = lua.create_table(), tooltips = lua.create_table();
			for (int i = 0; i < 3; i++) {
				enabled.add(d.enabled[i]);
				news.add(d.news[i]);
				tooltips.add(d.tooltips[i]);
			}
			sol::table notices = lua.create_table();
			for (const Diplomacy::Notice& n : d.notices)
				notices.add(lua.create_table_with("text", n.text, "colour", n.colour, "age", n.age));
			return lua.create_table_with("statuses", statuses, "players", players, "relations", relations, "tributes", tributes,
				"enabled", enabled, "news", news, "tooltips", tooltips, "canChange", d.canChange, "notices", notices);
		});
		// the mission objectives: { title, changed, entries = { { text, inactive }, ... } }, or nil
		lua.set_function("getObjectives", [this]() -> sol::object {
			if (objectives.title.empty())
				return sol::lua_nil;
			sol::table entries = lua.create_table();
			for (const Objectives::Entry& e : objectives.entries)
				entries.add(lua.create_table_with("text", e.text, "inactive", e.inactive));
			return sol::make_object(lua, lua.create_table_with("title", objectives.title, "changed", objectives.changed, "entries", entries, "map", objectives.map));
		});
		lua.set_function("isSinglePlayer", [this]() { return singlePlayer; });
		// "Start paused" (QuickSkirmishMenu::StartsPaused): kept for the next game at once
		lua.set_function("getStartPaused", []() { return g_settings.value("startPaused", false); });
		lua.set_function("setStartPaused", [](bool on) {
			g_settings["startPaused"] = on;
			SaveSettings();
		});
		lua.set_function("getSaveGames", [this]() { return sol::as_table(saveGames); });
		// whether a save game is the player's own (saved\Save_Games), the ones Delete may remove;
		// the game's own levels and saves are never deleted
		lua.set_function("isUserSave", [](const std::string& name) {
			if (name.empty() || name.find_first_of("\\/:") != std::string::npos)
				return false;
			std::error_code ec;
			return std::filesystem::is_regular_file(g_userPath / "saved" / "Save_Games" / PathFromUtf8(name), ec);
		});
		// the game recordings (folders in saved\Recordings with a start.sav), newest first (by
		// their start.sav: a rename doesn't move one up): { folder, name (name.txt, else the
		// folder's), map, date, length (seconds of game time) }
		lua.set_function("getRecordings", [this]() {
			struct Found { std::filesystem::file_time_type time; std::string folder; };
			std::vector<Found> found;
			std::error_code ec;
			const std::filesystem::path root = g_userPath / "saved" / "Recordings";
			for (const auto& entry : std::filesystem::directory_iterator(root, ec))
				if (entry.is_directory(ec) && std::filesystem::exists(entry.path() / "start.sav", ec))
					found.push_back({ std::filesystem::last_write_time(entry.path() / "start.sav", ec), PathToUtf8(entry.path().filename()) });
			std::sort(found.begin(), found.end(), [](const Found& a, const Found& b) { return a.time > b.time; });
			sol::table list = lua.create_table();
			int n = 1;
			for (const Found& f : found) {
				const RecordingInfo info = recordingInfo(root / PathFromUtf8(f.folder));
				char date[32] = {};
				const std::time_t t = std::chrono::system_clock::to_time_t(FileTimeToSystem(f.time));
				if (const std::tm* tm = std::localtime(&t))
					std::strftime(date, sizeof(date), "%Y-%m-%d %H:%M", tm);
				list[n++] = lua.create_table_with("folder", f.folder, "name", info.name.empty() ? f.folder : info.name,
					"map", info.map, "date", std::string(date), "length", info.lengthMs / 1000.0);
			}
			return list;
		});
		// a recording's own name (its name.txt; the folder stays): empty goes back to the folder's
		lua.set_function("renameRecording", [](const std::string& folder, const std::string& name) {
			if (folder.empty() || folder.find_first_of("\/") != std::string::npos || folder.find("..") != std::string::npos)
				return false;
			const std::filesystem::path dir = g_userPath / "saved" / "Recordings" / PathFromUtf8(folder);
			std::error_code ec;
			if (!std::filesystem::is_directory(dir, ec))
				return false;
			const std::filesystem::path file = dir / "name.txt";
			if (name.find_first_not_of(" ") == std::string::npos)
				return std::filesystem::remove(file, ec) || !ec;
			return WriteFileWhole(file, name.data(), name.size());
		});
		lua.set_function("getCurrentSave", [this]() { return currentSave; });
		lua.set_function("canSaveGame", [this]() { return canSave; });
		// The human players of a save game ({ id, name, colour }), as NUM_HUMAN_PLAYERS lists them
		lua.set_function("getSaveGameHumans", [this](const std::string& file) {
			sol::table list = lua.create_table();
			int n = 1;
			for (const SaveGameHuman& h : ReadSaveGameHumans("Save_Games\\" + file))
				list[n++] = lua.create_table_with("id", h.id, "name", h.name, "colour", h.colour);
			return list;
		});

		// A text file of the game's data (data.bcp, mods), or nil: lets the script read game data
		// such as Campaigns\\Kingmaker.cam
		lua.set_function("readDataFile", [this](const std::string& path) -> sol::object {
			if (!FileExists(path.c_str()))
				return sol::lua_nil;
			char* data = nullptr;
			int size = 0;
			LoadFile(path.c_str(), &data, &size, 1);
			std::string text(data, size);
			free(data);
			return sol::make_object(lua, text);
		});

		// The files of a game data folder (data.bcp, mods, the user folder)
		lua.set_function("listDataFiles", [](const std::string& dir) {
			std::unique_ptr<std::vector<std::string>> files(ListFiles(dir.c_str()));
			std::vector<std::string> list = files ? *files : std::vector<std::string>();
			std::sort(list.begin(), list.end());
			return sol::as_table(list);
		});

		// The AI General Editor: { name, category, alignment, portrait, background, stats = { item = value } }
		// as a PLAYER "<name> Kingmaker" like the original's generals, in the user folder's
		// Warrior Kings Game Set\AI Generals (the game set links AI Generals\*.gsf)
		lua.set_function("saveAIGeneral", [this](sol::table t) {
			const std::string name = t.get_or("name", std::string());
			if (!CampaignProfile::validName(name))
				return false;
			const std::filesystem::path file = CustomGeneralFile(name);
			std::error_code ec;
			std::filesystem::create_directories(file.parent_path(), ec);
			std::string out;
#ifdef _WIN32
			const std::string eol = "\r\n";
#else
			const std::string eol = "\n";
#endif
			auto line = [&](const std::string& l) { out += l + eol; };
			auto clean = [](std::string text) {
				for (char& c : text)
					if (c == '"' || c == '\n' || c == '\r')
						c = c == '"' ? '\'' : ' ';
				return text;
			};
			auto field = [&](const char* key, const char* otherwise) { return clean(t.get_or(key, std::string(otherwise))); };
			line("// Made with the wkbai AI General Editor");
			line("");
			line("\tPLAYER \"" + clean(name) + " Kingmaker\"");
			line("");
			line("\t\tINHERITS_FROM \"Kingmaker Player\"");
			line("\t\tSTARTS_WITH_NAME \"" + clean(name) + "\"");
			line("");
			line("\t\tGENERAL_PORTRAIT \"" + field("portrait", "") + "\"");
			line("\t\tGENERAL_BACKGROUND \"" + field("background", "") + "\"");
			line("\t\tGENERAL_CATEGORY " + field("category", "VETERAN"));
			line("\t\tGENERAL_ALIGNMENT \"" + field("alignment", "Renaissance") + "\"");
			line("");
			line("\t\tSTARTS_WITH_ITEM \"I Am A Player Designed AI General\" 1");
			if (sol::optional<sol::table> stats = t["stats"])
				for (const auto& [k, v] : *stats)
					if (k.is<std::string>() && v.is<double>()) {
						char number[40];
						snprintf(number, sizeof(number), "%g", v.as<double>());
						line("\t\tSTARTS_WITH_ITEM \"" + clean(k.as<std::string>()) + "\" " + number);
					}
			line("");
			line("\tEND_PLAYER");
			const bool ok = WriteFileWhole(file, out.data(), out.size());
			generalsLoaded = false;
			return ok;
		});
		lua.set_function("deleteAIGeneral", [this](const std::string& name) {
			std::error_code ec;
			const bool ok = CampaignProfile::validName(name) && std::filesystem::remove(CustomGeneralFile(name), ec);
			generalsLoaded = false;
			return ok;
		});

		// Kingmaker campaign profiles (CampaignProfile.h)
		lua.set_function("getCampaignProfiles", []() { return sol::as_table(CampaignProfile::list()); });
		lua.set_function("getCampaignProfile", [this](const std::string& name) -> sol::object {
			CampaignProfile p;
			if (!CampaignProfile::load(name, p))
				return sol::lua_nil;
			sol::table t = lua.create_table();
			t["name"] = p.name;
			t["seed"] = p.seed;
			t["campaign"] = p.campaign;
			if (p.season >= 0) {
				t["year"] = p.year;
				t["season"] = p.season;
			}
			t["conquered"] = sol::as_table(p.conquered);
			// step 17.11: the outcome each node was won with, the flags
			sol::table outcomes = lua.create_table();
			for (const auto& [node, outcome] : p.outcomes)
				outcomes[node] = outcome;
			t["outcomes"] = outcomes;
			sol::table flags = lua.create_table();
			for (const auto& [flag, value] : p.flags)
				flags[flag] = value;
			t["flags"] = flags;
			sol::table items = lua.create_table();
			for (const auto& [item, value] : p.items)
				items[item] = value;
			t["items"] = items;
			return t;
		});
		// a new campaign; start: the original's start options (Starting Food/Materials/Gold, the
		// Pagan/Imperial/Renaissance Advance), kept as the USER object's first items
		lua.set_function("createCampaignProfile", [](const std::string& name, sol::optional<sol::table> start, sol::optional<std::string> campaignId) {
			CampaignProfile p;
			if (CampaignProfile::load(name, p))
				return false; // exists
			p.name = name;
			p.seed = std::random_device()() | 1u;
			p.campaign = campaignId.value_or("Kingmaker");
			// the campaign's own start (campaign.json "start.items") and calendar
			nlohmann::json def;
			if (Campaigns::Load(p.campaign, def)) {
				if (const nlohmann::json items = def["start"].value("items", nlohmann::json::object()); items.is_object())
					for (const auto& [item, value] : items.items())
						if (value.is_number())
							p.items[item] = value.get<float>();
				if (!Campaigns::StartDate(def, p.year, p.season))
					p.season = -1;
				// the campaign's flags as it starts (step 17.11)
				if (def.contains("flags"))
					for (const auto& [flag, value] : def["flags"].items())
						p.flags[flag] = value.get<float>();
			}
			if (start) {
				static const std::pair<const char*, const char*> fields[] = {
					{ "food", "Food" }, { "wood", "Wood" }, { "gold", "Gold" }, { "population", "Total Population Count" },
					{ "pagan", "Pagan Tech Level" }, { "imperial", "Imperial Tech Level" }, { "renaissance", "Renaissance Tech Level" } };
				for (const auto& [field, item] : fields)
					if (sol::optional<float> v = (*start)[field])
						p.items[item] = *v;
			}
			return p.save();
		});
		lua.set_function("deleteCampaignProfile", [](const std::string& name) { return CampaignProfile::remove(name); });
		// Campaigns as data (Campaign.h): the ids that can be played (Kingmaker first), and one
		// campaign.json as a table (its arrays from 1), or nil and why
		lua.set_function("getCampaigns", []() { return sol::as_table(Campaigns::List()); });
		lua.set_function("getCampaign", [this](const std::string& id) -> std::tuple<sol::object, std::string> {
			nlohmann::json def;
			std::string error;
			if (!Campaigns::Load(id, def, &error))
				return { sol::lua_nil, error };
			def["source"] = Campaigns::SourceOf(id);
			return { JsonToLua(lua, def), "" };
		});
		// step 17.11: the nodes a profile can play next (Campaigns::Available: by outcome and flags in
		// a branching campaign), by id in the file's order
		lua.set_function("getCampaignAvailable", [](const std::string& profileName) {
			std::vector<std::string> ids;
			CampaignProfile p;
			nlohmann::json def;
			if (CampaignProfile::load(profileName, p) && Campaigns::Load(p.campaign, def))
				ids = Campaigns::Available(def, p.conquered, p.outcomes, p.flags);
			return sol::as_table(ids);
		});
		// The menus' mouse cursor: a cursor image ("Interface\\C_Attack.tga", the campaign map's
		// attack cursor), or "" for the arrow. Only a change is applied, and "" does nothing until
		// the menus have set another one, so the game's own cursors are left alone.
		lua.set_function("setMenuCursor", [](const std::string& path) {
			static std::map<std::string, WndCursor*> cursors;
			static std::string current;
			if (path == current)
				return;
			current = path;
			const std::string file = path.empty() ? std::string("Interface\\C_DEFAULT.TGA") : path;
			WndCursor*& c = cursors[file];
			if (!c)
				c = WndCreateCursor(file.c_str());
			WndSetCursor(c);
		});

		// Multiplayer lobby
		lua.set_function("getLobbyGuests", [this]() {
			sol::table list = lua.create_table();
			int i = 1;
			for (const Guest& g : guests)
				list[i++] = lua.create_table_with("id", g.id, "name", g.name, "requests", sol::as_table(g.requests));
			return list;
		});
		lua.set_function("getChat", [this]() { return sol::as_table(chatShown); });
		lua.set_function("getLobbyState", [this]() { return lobbyState; });
		lua.set_function("generalDisplayName", [](const std::string& english) { return GeneralNames::Display(english); });
		// agent control: the players an agent plays (the host's list, Client::agentPlayers)
		lua.set_function("getAgentPlayers", []() {
			std::vector<std::string> names;
			if (Client::instance)
				names = Client::instance->agentPlayers;
			return sol::as_table(names);
		});
		lua.set_function("getLobbyStatus", [this]() { return lobbyStatus; });
		lua.set_function("getJoining", [this]() { return std::make_tuple(joiningTo, joiningRelay); });
		// a guest: the host's map, { state = "" | "ask" | "downloading" | "failed", title, bytes, done, error }
		lua.set_function("getMapDownload", [this]() {
			return lua.create_table_with("state", mapDownloadState, "title", mapDownloadTitle, "bytes", (double)mapDownloadBytes,
				"done", (double)mapDownloadDone, "error", mapDownloadError);
		});
		// the host: why the start waits for a guest's map ("" it doesn't)
		lua.set_function("getMapWaiting", [this]() { return mapWaiting; });
		lua.set_function("getPlayerName", []() { return g_settings.value("playerName", std::string("Player")); });
		// a test run of the campaign ("campaignTest"): the campaign map's text steps go on by themselves
		lua.set_function("isCampaignTest", []() { return g_settings.contains("campaignTest"); });
		lua.set_function("getJoinAddress", []() { return g_settings.value("joinAddress", std::string("localhost")); });

		// a matchmaking service's name and state in the player's language (Nakama's name is the server's own)
		static const auto serviceTitle = [](const MatchmakingService& s) {
			return s.id() == "local" ? Tr("mm.local-network", "Local network") : s.title();
		};
		static const auto serviceState = [](const std::string& state) {
			return state == "off" ? Tr("mm.off", "off") : state == "signing in" ? Tr("mm.signing-in", "signing in")
				: state == "failed" ? Tr("mm.failed", "failed") : Tr("mm.ready", "ready");
		};
		// Matchmaking: the games every service found, a group per service (the local network
		// first): { id, title, state ("ready", "off", "signing in", "failed"), text, games = {
		// { id, name, host, map, players, places, spectators, maxSpectators, allowSpectators,
		// password, running, versionOk, mods ("match", "host sends", "differ", "no mods", "?"),
		// modsOk, modsWhy, ping (ms, -1 unknown) }, ... } }
		lua.set_function("getGameList", [this]() {
			sol::table groups = lua.create_table();
			const std::string mine = ModManifest();
			const nlohmann::json mineJson = nlohmann::json::parse(mine, nullptr, false);
			const bool haveMods = mineJson.is_object() && !mineJson.value("mods", nlohmann::json::array()).empty();
			int g = 1;
			for (const auto& s : Matchmaking::get().services()) {
				static const char* states[] = { "off", "signing in", "ready", "failed" };
				sol::table games = lua.create_table();
				int i = 1;
				for (const GameListing& l : s->listings()) {
					if (!Matchmaking::get().filter.accepts(l))
						continue;
					std::string mods = "?", why;
					bool modsOk = true;
					if (!l.modManifest.empty()) {
						why = CompareModLogic(l.modManifest, mine);
						if (l.modPolicy == 2 && haveMods) // Server::MODS_NONE
							mods = "no mods", modsOk = false, why = "the host allows no mods";
						else if (why.empty())
							mods = "match";
						else if (l.modPolicy == 1) // Server::MODS_SEND
							mods = "host sends";
						else
							mods = "differ", modsOk = false;
					}
					sol::table t = lua.create_table();
					t["id"] = l.id;
					t["name"] = l.name;
					t["host"] = l.hostName;
					t["map"] = l.map;
					t["players"] = l.players;
					t["places"] = l.places;
					t["spectators"] = l.spectators;
					t["maxSpectators"] = l.maxSpectators;
					t["allowSpectators"] = l.allowSpectators;
					t["relay"] = l.relayAddress;
					t["relayGame"] = l.relayGame;
					t["relayKey"] = l.relayKey;
					t["password"] = l.password;
					t["running"] = l.running;
					t["versionOk"] = l.version == MatchmakingGameVersion();
					t["mods"] = mods == "match" ? Tr("mods.match", "match") : mods == "host sends" ? Tr("mods.host-sends", "host sends")
						: mods == "differ" ? Tr("mods.differ", "differ") : mods == "no mods" ? Tr("mods.no-mods", "no mods") : mods;
					t["modsOk"] = modsOk;
					t["modsWhy"] = HostReasonText(why);
					t["ping"] = MatchmakingPing(l);
					games[i++] = t;
				}
				groups[g++] = lua.create_table_with("id", s->id(), "title", serviceTitle(*s), "state", states[(int)s->state()],
					"stateLabel", serviceState(states[(int)s->state()]), "text", HostReasonText(s->stateText()), "icon", s->icon(), "games", games);
			}
			return groups;
		});
		lua.set_function("refreshGameList", []() { Matchmaking::get().refresh(); });
		// the list's filter: { hideFull, hidePassword, sameVersionOnly, text }
		lua.set_function("setGameListFilter", [](sol::table f) {
			ListFilter& filter = Matchmaking::get().filter;
			filter.hideFull = f.get_or("hideFull", false);
			filter.hidePassword = f.get_or("hidePassword", false);
			filter.sameVersionOnly = f.get_or("sameVersionOnly", false);
			filter.text = f.get_or("text", std::string());
		});
		// the services a host can offer its game on: { id, title, state, text, offered }
		lua.set_function("getMatchmakingServices", [this]() {
			sol::table list = lua.create_table();
			int i = 1;
			static const char* states[] = { "off", "signing in", "ready", "failed" };
			for (const auto& s : Matchmaking::get().services())
				list[i++] = lua.create_table_with("id", s->id(), "title", serviceTitle(*s), "state", states[(int)s->state()],
					"stateLabel", serviceState(states[(int)s->state()]), "text", HostReasonText(s->stateText()), "offered", Matchmaking::get().hostedOn().count(s->id()) > 0,
					"chosen", Matchmaking::get().offerOn.count(s->id()) > 0);
			return list;
		});
		// Draws a level's map image into a box; returns false when the level has none
		lua.set_function("drawLevelPreview", [this](const std::string& level, float x, float y, float w, float h) {
			const Image& img = levelPreview(level);
			if (img.tex)
				drawList->AddImage((ImTextureID)img.tex, ImVec2(x, y), ImVec2(x + w, y + h));
			return img.tex != nullptr;
		});
		// A level's start positions as { x, y } fractions of its map image (startsOf), in the order
		// of the skirmish slots
		// the Lua AIs an AI position can have (LuaAI\*.lua: redata's and the mods')
		lua.set_function("getLuaAIs", [this]() { return sol::as_table(ListLuaAIs()); });
		lua.set_function("getLevelStarts", [this](const std::string& level) {
			sol::table list = lua.create_table();
			int n = 1;
			for (const auto& [x, y] : startsOf(level))
				list[n++] = lua.create_table_with("x", x, "y", y);
			return list;
		});
		// The original's AI Generals: { blueprint, name, category ("CONSCRIPT", "VETERAN", "ELITE"), portrait, biography }
		// Valhalla: the companies { name, title, description, unitType, alignments, platform,
		// thumbnail, cost }, the alignments and the weapon platforms (Companies.cpp)
		lua.set_function("getCompanies", [this]() {
			if (!companiesLoaded) {
				companies = LoadCompanies();
				companiesLoaded = true;
			}
			auto text = [this](const std::string& key) {
				std::string s = key.empty() ? std::string() : lang.getText(key); // (its line breaks real ones: Language::load)
				// a description's "|Title|" first line (the title is shown above it)
				if (!s.empty() && s[0] == '|')
					if (const size_t end = s.find('|', 1); end != std::string::npos)
						s = s.substr(s.find_first_not_of(" \n", end + 1) == std::string::npos ? s.size() : s.find_first_not_of(" \n", end + 1));
				return s;
			};
			sol::table list = lua.create_table();
			for (const Company& c : companies.list) {
				sol::table alignments = lua.create_table();
				for (const std::string& a : c.alignments)
					alignments.add(a);
				list.add(lua.create_table_with("name", c.name, "title", c.nameTag.empty() ? c.name : text(c.nameTag),
					"description", text(c.descriptionTag), "unitType", text(c.unitTypeTag), "alignments", alignments,
					"platform", c.platform, "thumbnail", c.thumbnail, "cost", c.cost));
			}
			sol::table alignments = lua.create_table(), platforms = lua.create_table();
			for (const std::string& a : companies.alignments)
				alignments.add(a);
			for (const std::string& p : companies.platforms)
				platforms.add(p);
			return std::make_tuple(list, alignments, platforms);
		});
		// Save Army / Load Army: "<alignment>\n<company>\n<company>..." under a name
		lua.set_function("saveArmy", [](const std::string& name, const std::string& text) {
			if (name.empty() || name.find_first_of("\\/:*?\"<>|") != std::string::npos)
				return false;
			std::error_code ec;
			std::filesystem::create_directories(ArmyFile(name).parent_path(), ec);
			return WriteFileWhole(ArmyFile(name), text.data(), text.size());
		});
		lua.set_function("loadArmy", [](const std::string& name) { return ReadSmallFile(ArmyFile(name), 65536); });
		lua.set_function("listArmies", [this]() {
			sol::table list = lua.create_table();
			std::error_code ec;
			std::vector<std::string> names;
			for (const auto& e : std::filesystem::directory_iterator(g_userPath / "saved" / "Armies", ec))
				if (e.path().extension() == ".army")
					names.push_back(PathToUtf8(e.path().stem()));
			std::sort(names.begin(), names.end());
			for (const std::string& n : names)
				list.add(n);
			return list;
		});
		lua.set_function("getGenerals", [this]() {
			if (!generalsLoaded) {
				generals = LoadGenerals();
				generalsLoaded = true;
			}
			sol::table list = lua.create_table();
			int i = 1;
			for (const General& g : generals) {
				std::string bio = g.background.empty() ? std::string()
					: g.background[0] == '"' ? Language::decodeLineBreaks(g.background.substr(1)) : lang.getText(g.background);
				// "|Name|%s\n..." in Language.txt: the name between bars and a placeholder line
				if (!bio.empty() && bio[0] == '|') {
					const size_t end = bio.find('|', 1);
					if (end != std::string::npos)
						bio = bio.substr(end + 1);
				}
				if (bio.rfind("%s", 0) == 0)
					bio = bio.substr(2);
				sol::table stats = lua.create_table();
				for (const auto& [item, value] : g.stats)
					stats[item] = value;
				list[i++] = lua.create_table_with("blueprint", g.blueprint,
					"name", !g.nameTag.empty() ? lang.getText(g.nameTag) : !g.name.empty() ? g.name : g.blueprint,
					"category", g.category, "portrait", g.portrait, "biography", bio,
					"custom", g.custom, "alignment", g.alignment, "stats", stats);
			}
			return list;
		});

		// Mods (file.h): the mods in load order, { id, name, description, kind, version, enabled,
		// problem }, whether the order is the player's own, and applying a new list
		lua.set_function("getMods", [this]() {
			sol::table list = lua.create_table();
			int i = 1;
			for (const ModInfo& m : GetMods()) {
				std::string campaigns;
				for (const std::string& c : m.campaigns)
					campaigns += (campaigns.empty() ? "" : ", ") + c;
				// (file.cpp finds the mods before the language is known, so their texts are made here)
				std::string kind = m.kind, problem;
				if (kind == "archive in the game folder")
					kind = Tr("mods.archive", "archive in the game folder");
				else if (kind == "data folder in the game folder")
					kind = Tr("mods.data-folder", "data folder in the game folder");
				else if (kind == "mod folder")
					kind = Tr("mods.mod-folder", "mod folder");
				for (const auto& [what, about] : m.problems) {
					problem += problem.empty() ? "" : "; ";
					if (what == "missing")
						problem += Tr("mods.needs-missing", "needs \"{name}\", which isn't installed", { { "name", about } });
					else if (what == "disabled")
						problem += Tr("mods.needs-disabled", "needs \"{name}\", which is disabled", { { "name", about } });
					else
						problem += Tr("mods.newer-format", "made for a newer wkbai (mod format {format}, this one has {own})",
							{ { "format", about }, { "own", std::to_string(MOD_API_VERSION) } });
				}
				list[i++] = lua.create_table_with("id", m.id, "name", m.name, "description", m.description, "kind", kind,
					"version", m.version, "enabled", m.enabled, "problem", problem, "campaigns", campaigns);
			}
			return list;
		});
		lua.set_function("isCustomModOrder", []() { return IsCustomModLoadOrder(); });
		// mods: { { id, enabled }, ... } in the new order; custom: keep that order (else newest file wins)
		lua.set_function("applyMods", [](sol::table list, bool custom) {
			const std::vector<ModInfo>& current = GetMods();
			std::vector<ModInfo> mods;
			for (size_t i = 1; i <= list.size(); i++) {
				sol::table entry = list[i];
				const std::string id = entry.get_or("id", std::string());
				auto it = std::find_if(current.begin(), current.end(), [&](const ModInfo& m) { return m.id == id; });
				if (it == current.end())
					continue;
				ModInfo mod = *it;
				mod.enabled = entry.get_or("enabled", true);
				mods.push_back(std::move(mod));
			}
			ApplyModConfiguration(mods, custom);
		});

		// the interface's language: its own name, how many there are, the share of its texts that no
		// person has checked, whether every text is translated, its code (Localization.h)
		lua.set_function("getLanguage", []() {
			const Loc::LanguageInfo* l = Loc::FindLanguage(Loc::CurrentLanguage());
			return std::make_tuple(std::string(l ? l->nativeName : "?"), (int)Loc::AvailableLanguages().size(), Loc::MachineTranslatedShare(), !l || Loc::IsComplete(l->code), Loc::CurrentLanguage());
		});
		// the first start in a system language without a complete translation: the languages to
		// choose from { code, name, complete }, else nil
		lua.set_function("languageQuestion", [this]() -> sol::object {
			if (!Loc::QuestionDue())
				return sol::lua_nil;
			sol::table list = lua.create_table();
			int i = 1;
			for (const Loc::LanguageInfo* l : Loc::AvailableLanguages())
				list[i++] = lua.create_table_with("code", l->code, "name", l->nativeName, "complete", Loc::IsComplete(l->code));
			return list;
		});
		lua.set_function("chooseLanguage", [](const std::string& code) { Loc::Choose(code); });

		// the update check (UpdateCheck.h): whether to ask the player, and the newer version there
		// is { version, nexus, github, otherNet }, else nil
		lua.set_function("updateQuestion", []() { return UpdateCheck::QuestionDue(); });
		lua.set_function("answerUpdateQuestion", [](bool yes) { UpdateCheck::Answer(yes); });
		lua.set_function("updateNews", [this]() -> sol::object {
			const auto news = UpdateCheck::Tick();
			if (!news)
				return sol::lua_nil;
			return lua.create_table_with("version", UpdateCheck::VersionText(news->version), "nexus", news->nexus, "github", news->github,
				"otherNet", !news->net.empty() && news->net != MatchmakingGameVersion());
		});
		lua.set_function("skipUpdate", []() { if (const auto news = UpdateCheck::Tick()) UpdateCheck::Skip(*news); });
		lua.set_function("openUpdatePage", [](bool nexus) { UpdateCheck::OpenPage(nexus); });

		// Options (MenuOptions.h)
		lua.set_function("getOptionPages", [this]() {
			sol::table pages = lua.create_table();
			int i = 1;
			for (const MenuPage& p : GetMenuPages())
				pages[i++] = lua.create_table_with("id", p.id, "title", PageTitleText(p), "group", PageGroupText(p), "groupId", p.group);
			return pages;
		});
		lua.set_function("getOptions", [this](const std::string& page) {
			sol::table list = lua.create_table();
			int i = 1;
			auto describe = [this](const MenuOption& o) {
				sol::table t = lua.create_table();
				t["id"] = o.id;
				t["label"] = OptionLabelText(o);
				t["type"] = o.type == MenuOption::TOGGLE ? "toggle" : o.type == MenuOption::SLIDER ? "slider" : o.type == MenuOption::TEXT ? "text" : o.type == MenuOption::BUTTON ? "button" : "choice";
				t["hint"] = OptionHintText(o);
				t["tip"] = OptionTipText(o);
				t["maxLength"] = o.maxLength;
				t["secret"] = o.secret;
				t["min"] = o.min;
				t["max"] = o.max;
				t["step"] = o.step;
				t["logarithmic"] = o.logarithmic;
				t["format"] = o.format;
				t["needsRestart"] = o.needsRestart;
				t["choices"] = sol::as_table(OptionChoiceTexts(o));
				return t;
			};
			for (const MenuOption& o : GetMenuOptions()) {
				if (o.page != page || o.inRow)
					continue;
				sol::table t = describe(o);
				// a slider drawn in this option's row, to the right of its control
				if (!o.beside.empty())
					if (const MenuOption* b = FindMenuOption(o.beside))
						t["beside"] = describe(*b);
				list[i++] = t;
			}
			return list;
		});
		lua.set_function("getOption", [](const std::string& id) {
			const MenuOption* o = FindMenuOption(id);
			return o && o->get ? o->get() : 0.0f;
		});
		lua.set_function("setOption", [](const std::string& id, float v) {
			if (const MenuOption* o = FindMenuOption(id); o && o->set)
				o->set(v);
		});
		lua.set_function("getOptionText", [](const std::string& id) {
			const MenuOption* o = FindMenuOption(id);
			return o && o->getText ? o->getText() : std::string();
		});
		lua.set_function("setOptionText", [](const std::string& id, const std::string& text) {
			if (const MenuOption* o = FindMenuOption(id); o && o->setText)
				o->setText(text);
		});
		lua.set_function("isOptionEnabled", [](const std::string& id) {
			const MenuOption* o = FindMenuOption(id);
			return o && (!o->enabled || o->enabled());
		});
		// The key bindings (KeyBindings.h), for the Keyboard page; slots 1 and 2, keys as text
		// ("Ctrl+F12"; "" none)
		lua.set_function("getKeyActions", [this]() {
			sol::table list = lua.create_table();
			int i = 1;
			for (const KeyActionInfo& info : GetKeyActions()) {
				sol::table t = lua.create_table();
				t["id"] = info.id;
				t["name"] = KeyActionText(info.id, info.name);
				t["group"] = KeyGroupText(info.group);
				t["cheat"] = info.cheat;
				list[i++] = t;
			}
			return list;
		});
		lua.set_function("getKeyBinding", [](const std::string& id, int slot) {
			const KeyActionInfo* info = FindKeyAction(id);
			return info ? GetKeyBinding(info->action, slot - 1).text() : std::string();
		});
		lua.set_function("getDefaultKeyBinding", [](const std::string& id, int slot) {
			const KeyActionInfo* info = FindKeyAction(id);
			return info && slot >= 1 && slot <= KEY_SLOTS ? info->defaults[slot - 1].text() : std::string();
		});
		lua.set_function("isKeyBindingDefault", [](const std::string& id) {
			const KeyActionInfo* info = FindKeyAction(id);
			return !info || KeyBindingIsDefault(info->action);
		});
		lua.set_function("setKeyBinding", [](const std::string& id, int slot, const std::string& key) {
			if (const KeyActionInfo* info = FindKeyAction(id))
				SetKeyBinding(info->action, slot - 1, KeyChord::parse(key));
		});
		lua.set_function("resetKeyBinding", [](const std::string& id) {
			if (const KeyActionInfo* info = FindKeyAction(id))
				ResetKeyBinding(info->action);
		});
		lua.set_function("resetAllKeyBindings", []() { ResetAllKeyBindings(); });
		// the other actions' slots that this key would clash with: { { id, slot, name }, ... }
		lua.set_function("getKeyConflicts", [this](const std::string& id, int slot, const std::string& key) {
			sol::table list = lua.create_table();
			if (const KeyActionInfo* info = FindKeyAction(id)) {
				int i = 1;
				for (const KeyConflict& c : FindKeyConflicts(info->action, slot - 1, KeyChord::parse(key)))
					list[i++] = lua.create_table_with("id", KeyActionOf(c.action).id, "slot", c.slot + 1, "name", KeyActionText(KeyActionOf(c.action).id, KeyActionOf(c.action).name));
			}
			return list;
		});
		lua.set_function("beginKeyCapture", []() { BeginKeyCapture(); });
		// "waiting", "done" (and the key's text) or "cancelled"
		lua.set_function("pollKeyCapture", []() {
			KeyChord c;
			switch (PollKeyCapture(c)) {
			case KeyCaptureResult::DONE: return std::make_tuple(std::string("done"), c.text());
			case KeyCaptureResult::WAITING: return std::make_tuple(std::string("waiting"), std::string());
			default: return std::make_tuple(std::string("cancelled"), std::string());
			}
		});
		lua.set_function("beginEditOptions", []() { BeginEditMenuOptions(); });
		lua.set_function("saveOptions", []() { SaveMenuOptions(); });
		lua.set_function("revertOptions", []() { RevertMenuOptions(); });
		lua.set_function("resetOptionsPage", [](const std::string& page) { ResetMenuPage(page); });
		lua.set_function("takePresetNote", []() { return TakePresetNote(); }); // (true once: MenuOptions.h)
		// the graphics card (GraphicsPresets.h), for the Quality page: { known, name, vramMB,
		// rayTracing, backend, suggested (the tier its rules give), rule }
		lua.set_function("getGraphicsInfo", [this]() {
			std::string rule;
			const int tier = GpuPresetTier(g_gpuInfo, &rule);
			// (what the player set differently from the quality shown: its view and fog, its look)
			const unsigned own = OwnPresetChoices(g_renderSettings, DetectGraphicsPreset(g_renderSettings, g_gpuInfo.rayTracing), g_gpuInfo.rayTracing);
			return lua.create_table_with("ownView", (own & PRESET_OWN_VIEW) != 0, "ownLook", (own & PRESET_OWN_LOOK) != 0, "known", g_gpuInfo.known, "name", g_gpuInfo.name, "vramMB", (double)g_gpuInfo.vramMB,
				"rayTracing", g_gpuInfo.rayTracing, "backend", g_gpuInfo.backend, "suggested", OptionChoiceTexts(*FindMenuOption("graphicsPreset"))[tier], "rule", rule);
		});
	}

	template <typename... Args> void call(const char* function, Args&&... args)
	{
		if (!scriptOk)
			return;
		try {
			sol::protected_function f = lua[function];
			if (!f.valid())
				return;
			sol::protected_function_result r = f(std::forward<Args>(args)...);
			if (!r.valid()) {
				sol::error err = r;
				printf("Menu script error in %s:\n%s\n", function, err.what());
				scriptOk = false;
			}
		}
		catch (const sol::error& err) {
			printf("Menu script error in %s:\n%s\n", function, err.what());
			scriptOk = false;
		}
	}
};

FrontEnd::FrontEnd(IRenderer* gfx) : impl(std::make_unique<Impl>(gfx))
{
	g_frontEnd = this;
	impl->lang.load("Languages\\Language.txt");
	impl->bind();
	loadScripts();
}

void FrontEnd::loadScripts()
{
	try {
		// FrontEndUI.lua (a mod's or redata's), then the mods' Lua\FrontEnd\*.lua
		impl->scriptOk = RunUIScripts(impl->lua, "FrontEndUI.lua", "Lua\\FrontEnd", "Menu", &impl->scriptFiles);
	}
	catch (const sol::error& err) {
		printf("Menu script error:\n%s\n", err.what());
	}
	impl->scriptCheckTime = SDL_GetTicks();
}

// Hot reload: a script edited, added or removed (checked every second) restarts the menu
// scripts in a new Lua state, on the screen that was open
void FrontEnd::reloadScriptsIfChanged()
{
	if (!HotReloadEnabled() || SDL_GetTicks() - impl->scriptCheckTime < 1000)
		return;
	impl->scriptCheckTime = SDL_GetTicks();
	if (!impl->scriptFiles.changed())
		return;
	std::string screen;
	try {
		sol::protected_function top = impl->lua["FE_Top"];
		if (top.valid())
			if (sol::protected_function_result r = top(); r.valid() && r.get_type() == sol::type::string)
				screen = r.get<std::string>();
	}
	catch (const sol::error&) {}
	printf("Hot reload: menu scripts (screen \"%s\")\n", screen.c_str());
	impl->lua = sol::state();
	impl->bind();
	loadScripts();
	if (!screen.empty())
		open(screen);
}

FrontEnd::~FrontEnd()
{
	if (g_frontEnd == this)
		g_frontEnd = nullptr;
}

FrontEnd* FrontEnd::get() { return g_frontEnd; }

void FrontEnd::frame(Place place)
{
	reloadScriptsIfChanged();
	impl->place = place;
	impl->lastFrameTicks = SDL_GetTicks();
	// The main menu is the background; the in-game menu covers the game and its HUD
	// The in-game menu is drawn in a window of its own, brought to the front each frame, not on
	// ImGui's foreground list: that list lies over every window, so the help window and its
	// right-click menu opened behind the options and the game menu (play test 13). It takes no
	// input (the menu reads the mouse itself; isMouseOverOtherUi stays true only over real windows).
	if (place == Place::MAIN_MENU)
		impl->drawList = ImGui::GetBackgroundDrawList();
	else {
		const ImGuiViewport* vp = ImGui::GetMainViewport();
		ImGui::SetNextWindowPos(vp->Pos);
		ImGui::SetNextWindowSize(vp->Size);
		ImGui::Begin("##menulayer", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoBackground
			| ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoBringToFrontOnFocus);
		ImGui::BringWindowToDisplayFront(ImGui::GetCurrentWindow());
		impl->drawList = ImGui::GetWindowDrawList();
		ImGui::End();
	}
	impl->nextWindowAreas.clear();
	impl->nextModalWindow = false;
	impl->call("FE_Frame", place == Place::IN_GAME ? "game" : "menu");
	// a map folder compiling in the background (MapFolder::LevelFileIfFresh): a progress window
	// over the menu, which takes the mouse (the menu's mouse.blocked) until it is done
	const MapFolder::Progress progress = MapFolder::CompileProgress();
	if (progress.background) {
		const ImGuiViewport* vp = ImGui::GetMainViewport();
		ImGui::SetNextWindowPos(vp->Pos);
		ImGui::SetNextWindowSize(vp->Size);
		ImGui::SetNextWindowBgAlpha(0.45f);
		ImGui::Begin("##mapcompileblock", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings
			| ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
		ImGui::End();
		const float w = std::min(520.0f, vp->Size.x - 40.0f);
		ImGui::SetNextWindowPos(ImVec2(vp->Pos.x + vp->Size.x * 0.5f, vp->Pos.y + vp->Size.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
		ImGui::SetNextWindowSize(ImVec2(w, 0));
		ImGui::Begin((Tr("map.preparing", "Preparing the map") + "###mapcompile").c_str(), nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove
			| ImGuiWindowFlags_NoSavedSettings);
		ImGui::BringWindowToDisplayFront(ImGui::GetCurrentWindow());
		ImGui::TextWrapped("%s", Tr("map.preparing-text", "Compiling \"{map}\". A large map takes a minute or so; this happens once, until the map changes.", { { "map", progress.map } }).c_str());
		ImGui::Spacing();
		char label[32];
		snprintf(label, sizeof(label), "%d %%", (int)(progress.fraction * 100 + 0.5f));
		ImGui::ProgressBar(progress.fraction, ImVec2(-1, 0), label);
		ImGui::TextDisabled("%s", MapCompilerText(progress.stage).c_str());
		ImGui::End();
	}
	impl->windowAreas = std::move(impl->nextWindowAreas);
	impl->modalWindow = impl->nextModalWindow;
	if (place != Place::IN_GAME) {
		impl->windowAreas.clear();
		impl->modalWindow = false;
	}
}

void FrontEnd::setGameWindows(std::vector<GameWindow> windows) { impl->gameWindows = std::move(windows); }
void FrontEnd::setObjectives(Objectives objectives) { impl->objectives = std::move(objectives); }
void FrontEnd::toggleObjectives() { impl->call("FE_ToggleObjectives"); }
void FrontEnd::setDiplomacy(Diplomacy diplomacy) { impl->diplomacy = std::move(diplomacy); }
void FrontEnd::toggleDiplomacyWindow(int window) { impl->call("FE_ToggleDiplomacyWindow", window); }

bool FrontEnd::objectivesNews() const
{
	if (!impl->scriptOk)
		return false;
	try {
		sol::protected_function f = impl->lua["FE_ObjectivesNews"];
		if (!f.valid())
			return false;
		sol::protected_function_result r = f();
		return r.valid() && r.get<bool>();
	}
	catch (const sol::error&) {
		return false;
	}
}

bool FrontEnd::gameWindowsWantMouse(float x, float y) const
{
	if (impl->modalWindow)
		return true;
	for (const Impl::Area& a : impl->windowAreas)
		if (x >= a.x && x < a.x + a.w && y >= a.y && y < a.y + a.h)
			return true;
	return false;
}

bool FrontEnd::isOpen() const
{
	if (!impl->scriptOk)
		return false;
	try {
		sol::protected_function f = impl->lua["FE_IsOpen"];
		if (!f.valid())
			return false;
		sol::protected_function_result r = f();
		return r.valid() && r.get<bool>();
	}
	catch (const sol::error&) {
		return false;
	}
}

void FrontEnd::open(const std::string& screen) { impl->call("FE_Open", screen); }
void FrontEnd::close() { impl->call("FE_Close"); }

bool FrontEnd::askQuit(bool closeMenuOnNo)
{
	if (!impl->scriptOk || impl->lastFrameTicks == 0 || SDL_GetTicks() - impl->lastFrameTicks > 1000)
		return false;
	try {
		sol::protected_function f = impl->lua["FE_AskQuit"];
		if (!f.valid())
			return false;
		if (impl->place == Place::IN_GAME && !isOpen()) {
			impl->quitPending = true;
			return true;
		}
		sol::protected_function_result r = f(impl->place == Place::IN_GAME ? "game" : "menu", closeMenuOnNo);
		return r.valid() && r.get<bool>();
	}
	catch (const sol::error&) {
		return false;
	}
}

bool FrontEnd::takeQuitPending() { return std::exchange(impl->quitPending, false); }

std::vector<FrontEnd::Request> FrontEnd::takeRequests()
{
	return std::exchange(impl->requests, {});
}

void FrontEnd::setSaveGames(std::vector<std::string> saves) { impl->saveGames = std::move(saves); }
void FrontEnd::setSinglePlayer(bool singlePlayer) { impl->singlePlayer = singlePlayer; }
void FrontEnd::setCurrentSave(const std::string& name) { impl->currentSave = name; }
void FrontEnd::setCanSave(bool canSave) { impl->canSave = canSave; }

std::vector<FrontEnd::SaveGameHuman> FrontEnd::ReadSaveGameHumans(const std::string& levelPath)
{
	std::vector<SaveGameHuman> humans;
	const std::string path = MapFolder::IsMapPath(levelPath) ? MapFolder::LevelFileIfFresh(levelPath) : levelPath;
	if (path.empty() || !FileExists(path.c_str()))
		return humans;
	char* data = nullptr;
	int size = 0;
	LoadFile(path.c_str(), &data, &size, 1);
	std::istringstream in(std::string(data, size));
	free(data);
	std::string line;
	SaveGameHuman* current = nullptr;
	int depth = 0;
	while (std::getline(in, line)) {
		std::istringstream ls(line);
		std::string tag;
		ls >> tag;
		if (tag == "NUM_HUMAN_PLAYERS") {
			int count = 0;
			ls >> count;
			for (int i = 0; i < count; i++) {
				SaveGameHuman h;
				ls >> h.id;
				humans.push_back(h);
			}
		}
		else if (tag == "PLAYER") {
			uint32_t id = 0;
			ls >> id;
			current = nullptr;
			for (SaveGameHuman& h : humans)
				if (h.id == id)
					current = &h;
			depth = 0;
		}
		else if (!current)
			continue;
		else if (tag.rfind("END_", 0) == 0) {
			if (tag == "END_PLAYER" && depth == 0)
				current = nullptr;
			else
				depth--;
		}
		else if (tag == "CHARACTER" || tag == "BUILDING" || tag == "CITY" || tag == "TOWN" || tag == "ARMY" || tag == "FORMATION"
			|| tag == "MARKER" || tag == "CONTAINER" || tag == "PROP" || tag == "MISSILE" || tag == "TERRAIN_ZONE" || tag == "USER")
			depth++;
		else if (depth > 0)
			continue;
		else if (tag == "COLOUR_INDEX")
			ls >> current->colour;
		else if (tag == "NAME") {
			// Battles: a character count and the codes; otherwise a quoted string
			std::string rest;
			std::getline(ls, rest);
			const size_t q = rest.find('"');
			if (q != std::string::npos)
				current->name = rest.substr(q + 1, rest.rfind('"') - q - 1);
			else {
				std::istringstream cs(rest);
				int count = 0, code = 0;
				cs >> count;
				std::wstring w;
				for (int i = 0; i < count && cs >> code; i++)
					w += (wchar_t)code;
				current->name = PathToUtf8(std::filesystem::path(w));
			}
		}
	}
	return humans;
}
void FrontEnd::saved(bool ok, const std::string& name) { impl->call("FE_Saved", ok, name); }

void FrontEnd::setMapDownload(const std::string& state, const std::string& title, uint64_t bytes, uint64_t done, const std::string& error)
{
	impl->mapDownloadState = state;
	impl->mapDownloadTitle = title;
	impl->mapDownloadBytes = bytes;
	impl->mapDownloadDone = done;
	impl->mapDownloadError = HostReasonText(error);
}

void FrontEnd::setMapWaiting(const std::string& text) { impl->mapWaiting = HostReasonText(text); }

void FrontEnd::setJoining(const std::string& to, bool relay)
{
	impl->joiningTo = to;
	impl->joiningRelay = relay;
}

void FrontEnd::setLobby(std::vector<Guest> guests, const std::vector<std::string>& chat, const std::string& state, const std::string& status)
{
	impl->guests = std::move(guests);
	// (another size, or the same once the oldest went: Client::addChat)
	if (chat.size() != impl->chat.size() || (!chat.empty() && chat.back() != impl->chat.back()))
	{
		impl->chat = chat;
		impl->chatShown.clear();
		for (const std::string& line : chat)
			impl->chatShown.push_back(HostChatText(line));
	}
	impl->lobbyState = state;
	impl->lobbyStatus = status.compare(0, 8, "refused:") == 0 ? "refused:" + HostReasonText(status.substr(8)) : status;
}
