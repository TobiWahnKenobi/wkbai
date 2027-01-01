// wkbai - languages: where a line of text may break
// Licensed under the GNU General Public License 3

#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

// Chinese and Japanese are written without spaces: a line may end between any two characters, except
// before a closing mark and after an opening one. Everything else breaks behind its spaces.
// One rule for the menus (FrontEndUI.lua's breakWord), ImGui's wrapped text, the chronicle and the help.
namespace LineBreak {

	inline bool Wide(uint32_t c)
	{
		return (c >= 0x2E80 && c <= 0x9FFF) || (c >= 0xF900 && c <= 0xFAFF) || (c >= 0xFF00 && c <= 0xFFEF) || (c >= 0x20000 && c <= 0x3FFFF);
	}

	// a character of the script itself, not one of its marks or wide forms of others
	inline bool Ideograph(uint32_t c)
	{
		return (c >= 0x3041 && c <= 0x30FF) || (c >= 0x3400 && c <= 0x9FFF) || (c >= 0xF900 && c <= 0xFAFF) || (c >= 0x20000 && c <= 0x3FFFF);
	}

	// ) ] } , . : ; ! ? % and their wide forms, closing quotes and brackets, the ellipsis and the dash
	// and, in Japanese, the small kana, the long vowel's mark, the signs of repetition and the wave dash
	inline bool NotAtStart(uint32_t c)
	{
		switch (c) {
		case ')': case ']': case '}': case ',': case '.': case ':': case ';': case '!': case '?': case '%':
		case 0xB0: case 0xB7: case 0x2014: case 0x2019: case 0x201D: case 0x2026:
		case 0x3001: case 0x3002: case 0x3009: case 0x300B: case 0x300D: case 0x300F: case 0x3011: case 0x30FB: case 0x30FC:
		case 0xFF01: case 0xFF05: case 0xFF09: case 0xFF0C: case 0xFF0E: case 0xFF1A: case 0xFF1B: case 0xFF1F: case 0xFF3D: case 0xFF5D:
		case 0x3041: case 0x3043: case 0x3045: case 0x3047: case 0x3049: case 0x3063: case 0x3083: case 0x3085: case 0x3087: case 0x308E: case 0x3095: case 0x3096:
		case 0x30A1: case 0x30A3: case 0x30A5: case 0x30A7: case 0x30A9: case 0x30C3: case 0x30E3: case 0x30E5: case 0x30E7: case 0x30EE: case 0x30F5: case 0x30F6:
		case 0x3005: case 0x309D: case 0x309E: case 0x30FD: case 0x30FE: case 0x301C: case 0xFF5E:
			return true;
		}
		return false;
	}

	inline bool NotAtEnd(uint32_t c)
	{
		switch (c) {
		case '(': case '[': case '{': case 0x2018: case 0x201C:
		case 0x3008: case 0x300A: case 0x300C: case 0x300E: case 0x3010: case 0xFF08: case 0xFF3B: case 0xFF5B:
			return true;
		}
		return false;
	}

	// Whether a line may end between two characters that have no space between them
	inline bool Between(uint32_t before, uint32_t after)
	{
		return (Wide(before) || Wide(after)) && !NotAtStart(after) && !NotAtEnd(before);
	}

	// The character at `at` of a UTF-8 text, and `at` moved behind it (a broken one counts as one byte)
	inline uint32_t Next(std::string_view s, size_t& at)
	{
		const unsigned char a = (unsigned char)s[at];
		const int more = a >= 0xF0 ? 3 : a >= 0xE0 ? 2 : a >= 0xC0 ? 1 : 0;
		if (more == 0 || at + more >= s.size()) {
			at++;
			return a;
		}
		uint32_t c = a & (0x3F >> more);
		for (int i = 1; i <= more; i++)
			c = c << 6 | ((unsigned char)s[at + i] & 0x3F);
		at += more + 1;
		return c;
	}

	// The last character of a text, 0 of an empty one
	inline uint32_t Last(std::string_view s)
	{
		if (s.empty())
			return 0;
		size_t at = s.size() - 1;
		while (at > 0 && ((unsigned char)s[at] & 0xC0) == 0x80)
			at--;
		return Next(s, at);
	}

	inline uint32_t First(std::string_view s)
	{
		size_t at = 0;
		return s.empty() ? 0 : Next(s, at);
	}

	// The end of the part of the text that starts at `from` and stays on one line: a word with the
	// spaces behind it, or a character with the marks that belong to it
	inline size_t PartEnd(std::string_view s, size_t from)
	{
		size_t at = from;
		if (at >= s.size())
			return s.size();
		uint32_t before = Next(s, at);
		while (at < s.size()) {
			size_t behind = at;
			const uint32_t c = Next(s, behind);
			if (before == ' ' ? c != ' ' : c != ' ' && Between(before, c))
				return at;
			before = c;
			at = behind;
		}
		return s.size();
	}
}
