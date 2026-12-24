// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "Language.h"
#include "Localization.h"
#include "file.h"
#include "util/GSFileParser.h"
#include "util/StriCompare.h"
#include <algorithm>
#include <memory>
#include <vector>

namespace
{
	std::string convertLatin1ToUtf8(const std::string& str)
	{
		std::string u8str;
		u8str.reserve(str.size());
		for (char ch : str) {
			unsigned char code = (unsigned char)ch;
			if (code & 0x80) {
				u8str.push_back((code >> 6) | 0b1100'0000);
				u8str.push_back((code & 0b0011'1111) | 0b1000'0000);
			}
			else u8str.push_back(code);
		}
		return u8str;
	}
}

void Language::load(const char* path)
{
	loadFile(path, false);
	// mod format 3 (file.h): the game's text with lines added or changed by key, from every
	// Languages\Add\*.txt of the mods and the user folder (name them after the mod: files of the
	// same name replace each other), in the order of their names
	if (StrCICompare(path, "Languages\\Language.txt") == 0) {
		std::unique_ptr<std::vector<std::string>> files(ListFiles("Languages\\Add"));
		std::vector<std::string> names;
		for (const std::string& f : *files)
			if (f.size() > 4 && StrCICompare(std::string_view(f).substr(f.size() - 4), ".txt") == 0)
				names.push_back(f);
		std::sort(names.begin(), names.end(), [](const std::string& a, const std::string& b) { return StrCICompare(a, b) < 0; });
		names.erase(std::unique(names.begin(), names.end(), [](const std::string& a, const std::string& b) { return StrCICompare(a, b) == 0; }), names.end());
		for (const std::string& f : names)
			loadFile(("Languages\\Add\\" + f).c_str(), true);
	}
}

void Language::loadFile(const char* path, bool added)
{
	char* out; int outsize;
	LoadFile(path, &out, &outsize, 1);
	out[outsize] = 0;
	// an added file may be UTF-8 (when it is valid UTF-8 throughout), the game's is Latin-1
	const bool utf8 = added && Utf8Repaired(std::string(out, outsize)) == std::string(out, outsize);
	GSFileParser gsf(out);
	int lines = 0;
	while (!gsf.eof) {
		auto tag = gsf.nextTag();
		auto str = gsf.nextString(true);
		if (!added || !tag.empty()) {
			text[tag] = decodeLineBreaks(utf8 ? str : convertLatin1ToUtf8(str));
			lines++;
		}
		gsf.advanceLine();
	}
	free(out);
	if (added)
		printf("Language: %d lines from %s\n", lines, path);
}

std::string Language::decodeLineBreaks(const std::string& str)
{
	if (str.find('\\') == std::string::npos)
		return str;
	std::string out;
	out.reserve(str.size());
	for (size_t i = 0; i < str.size(); i++) {
		if (str[i] == '\\' && i + 1 < str.size()) {
			if (str[i + 1] == 'n') {
				out.push_back('\n');
				i++;
				continue;
			}
			if (str[i + 1] == '\\') { // an escaped backslash stays escaped
				out.append("\\\\");
				i++;
				continue;
			}
		}
		out.push_back(str[i]);
	}
	return out;
}

static std::unordered_map<std::string, std::string> s_missionText;

void Language::SetMissionText(const std::unordered_map<std::string, std::string>& missionText)
{
	s_missionText = missionText;
}

std::string Language::getText(const std::string& key) const
{
	if (!s_missionText.empty())
		if (auto m = s_missionText.find(key); m != s_missionText.end())
			return m->second;
	auto it = text.find(key);
	if (it != text.end())
		return Loc::TrGame(key, it->second); // (the player's language)
	else
		return key;
}
