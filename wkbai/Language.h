// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <string>
#include <unordered_map>

struct Language {
	std::unordered_map<std::string, std::string> text;

	// a text file ("Languages\\Language.txt": also the mods' Languages\\Add\\*.txt, merged by key)
	void load(const char* path);
	// one file; added: a mod's addition (UTF-8 when valid, else Latin-1 like the game's)
	void loadFile(const char* path, bool added);
	std::string getText(const std::string& key) const;

	// Text a mission brings (mission.json's own text, Mission.h, step 17.11): keys every Language
	// finds before its file's, until replaced (an empty map: none)
	static void SetMissionText(const std::unordered_map<std::string, std::string>& missionText);

	// Language.txt writes a line break as a backslash and n: made a real one at load, so every
	// reader of the text (menus, dialogs, tooltips) gets it. "\\" and other escapes ("\c", the
	// advisor's marker) are kept for the readers that interpret them.
	static std::string decodeLineBreaks(const std::string& str);

	Language() = default;
	//Language(const char* path) { load(path); }
};