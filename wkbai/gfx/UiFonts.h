// wkbai - languages
// Licensed under the GNU General Public License 3

#pragma once
#include <string>

struct ImFont;
struct ImFontAtlas;

// The fonts for the letters that the original's bitmap fonts (BitmapFont) and ImGui's own font
// lack: redata/fonts, each under the SIL Open Font License 1.1 (THIRD-PARTY-NOTICES.md). Their
// letters are drawn into the atlas as they are first used. A missing file is left out.
namespace UiFonts {
	// adds ImGui's default font first, with the letters it lacks from the others
	void Add(ImFontAtlas* atlas);
	// for a menu title or button (serif) or a list; never null after Add
	ImFont* Get(bool serif);
	// adds the letters of every script to the font added last
	// (bigCharacters: the Chinese, Japanese and Korean ones that much larger)
	void MergeAll(ImFontAtlas* atlas, float size, float bigCharacters = 1.0f);
	// the font file of a Chinese, Japanese or Korean language; "" for another, or if it is missing
	std::string ScriptFile(const std::string& language);
}
