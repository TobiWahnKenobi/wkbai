// wkbai - languages
// Licensed under the GNU General Public License 3

#include "UiFonts.h"
#include "../Localization.h"
#include "../imgui/imgui.h"
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace {
	ImFont* s_sans = nullptr;
	ImFont* s_serif = nullptr;

	std::string path(const char* file) { return std::string("redata/fonts/") + file; }

	// The file's bytes, read once and kept: several fonts take letters from the same file
	std::vector<char>& fileData(const char* file)
	{
		static std::map<std::string, std::vector<char>> files;
		auto [it, isNew] = files.try_emplace(file);
		if (isNew) {
			std::ifstream in(path(file), std::ios::binary);
			it->second.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
		}
		return it->second;
	}

	bool exists(const char* file) { return !fileData(file).empty(); }

	// bigger: see MergeAll
	ImFont* add(ImFontAtlas* atlas, const char* file, float size, bool merge, float bigger = 1.0f)
	{
		std::vector<char>& data = fileData(file);
		ImFontConfig cfg;
		cfg.MergeMode = merge;
		// beside the standard font's whole-pixel letters: a width of 7.3 would blur the line after it
		cfg.PixelSnapH = merge && size <= 13.0f;
		cfg.FontDataOwnedByAtlas = false;
		return atlas->AddFontFromMemoryTTF(data.data(), (int)data.size(), size * bigger, &cfg);
	}

	// The font of a language in Chinese characters or Korean letters; null for another
	const char* scriptFont(std::string_view language)
	{
		return language == "zh-CN" ? "NotoSansSC-Regular.otf" : language == "ja" ? "NotoSansJP-Regular.otf"
			: language == "ko" ? "NotoSansKR-Regular.otf" : language == "zh-TW" ? "NotoSansTC-Regular.otf" : nullptr;
	}

	// The Chinese, Japanese and Korean fonts draw the same characters differently: the current
	// language's comes first
	std::vector<const char*> scriptFonts()
	{
		std::vector<const char*> list = { "NotoSansSC-Regular.otf", "NotoSansJP-Regular.otf", "NotoSansKR-Regular.otf", "NotoSansTC-Regular.otf" };
		const char* own = scriptFont(Loc::CurrentLanguage());
		const char* first = own ? own : list[0];
		std::vector<const char*> ordered = { "NotoSans-Regular.ttf", first };
		for (const char* f : list)
			if (std::string_view(f) != first)
				ordered.push_back(f);
		ordered.push_back("NotoSansThai-Regular.ttf");
		return ordered;
	}
}

// A font's size is its line's height, and the Chinese, Japanese and Korean fonts' line is 1.45 times
// as high as their characters: 9 pixels of 13, too few for them. bigCharacters makes these larger,
// as far as the line has room (1.34: 12 of 13)
void UiFonts::MergeAll(ImFontAtlas* atlas, float size, float bigCharacters)
{
	for (const char* file : scriptFonts())
		if (exists(file))
			add(atlas, file, size, true, std::string_view(file).ends_with(".otf") ? bigCharacters : 1.0f);
}

void UiFonts::Add(ImFontAtlas* atlas)
{
	ImFont* standard = atlas->Fonts.empty() ? atlas->AddFontDefault() : atlas->Fonts[0];
	MergeAll(atlas, 13.0f, 1.34f); // (the default font's size)
	s_sans = s_serif = standard;
	if (exists("NotoSans-Regular.ttf")) {
		s_sans = s_serif = add(atlas, "NotoSans-Regular.ttf", 20.0f, false);
		MergeAll(atlas, 20.0f, 1.25f);
	}
	if (exists("Forum-Regular.ttf")) {
		s_serif = add(atlas, "Forum-Regular.ttf", 20.0f, false);
		MergeAll(atlas, 20.0f, 1.25f);
	}
}

std::string UiFonts::ScriptFile(const std::string& language)
{
	const char* file = scriptFont(language);
	return file && std::ifstream(path(file)).good() ? path(file) : std::string();
}

ImFont* UiFonts::Get(bool serif) { return serif ? s_serif : s_sans; }
