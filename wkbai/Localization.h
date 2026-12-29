// wkbai - languages
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// wkbai's own texts in the player's language (docs/engine/localization.md of the research
// repository). A text has a fixed key and its English in the code:
//
//     Tr("menu.save.title", "Save game")
//     Tr("lobby.left", "{name} left the game", { { "name", player } })
//     TrN("map.trees", "{n} tree", "{n} trees", count)
//
// and redata/lang/<code>.po its translations: msgctxt the key, msgid the English, msgstr the
// translation. An entry whose msgid is no longer the code's English is outdated: the English
// shows. So does it for a missing one, or one with other {places} than the English.
// Never for the simulation, a saved game or a packet: every computer has its own language.
namespace Loc {

	using Args = std::vector<std::pair<std::string_view, std::string>>;

	struct LanguageInfo {
		const char* code;       // the file's name: "de", "pt-BR"
		const char* nativeName; // as its speakers write it
		const char* fallback;   // the language asked before English ("" none)
		int (*plural)(uint64_t n); // the index of msgstr[...] (Unicode CLDR's cardinal rules for whole numbers)
		int pluralForms;
	};

	// Every language wkbai knows of, English first
	const std::vector<LanguageInfo>& KnownLanguages();
	const LanguageInfo* FindLanguage(std::string_view code);
	// Those with a file (and English), in the order of the list
	std::vector<const LanguageInfo*> AvailableLanguages();

	// Whether every text of a language is translated: those in redata/lang/shipped.txt (which the
	// release gate checks, tools/lang/status.py --release), and English
	bool IsComplete(std::string_view code);

	// The language of wkconfig.json's "language". Without one, English: settings from before the
	// languages came stay as they were. "auto" (a new wkconfig.json's, settings.cpp and the
	// installer): the system's if it is complete, else the main menu asks (QuestionDue). Either way
	// the language is written there, so a later update never changes it: only the player does.
	// A test run ("test", "benchmark", "menuTest" and the like) takes "auto" as English, asks
	// nothing and saves nothing, unless "testSystemLanguage" names a language to act on as the system's.
	void Init();
	// for a message before Init (the settings file is broken, the game not found): the language
	// Init would take, nothing saved and nobody asked
	void InitForMessage();
	// "auto" decided: the system's language ("" if wkbai doesn't know it), "" to ask the player,
	// English when there is no other to choose
	std::string FirstLanguage(const std::string& system, const std::vector<std::string>& available, const std::vector<std::string>& complete);
	bool QuestionDue();
	// The player's answer: set, and saved in wkconfig.json
	void Choose(const std::string& code);
	// A language's code; "en", or the test language "x-check" (longer texts with accents, Cyrillic
	// and Chinese letters, in marks: what shows without them has no key yet). An unknown one: English.
	void SetLanguage(const std::string& code);
	std::string CurrentLanguage();
	// The share of the current language's texts that no person has checked yet (0..1)
	float MachineTranslatedShare();
	// Changes with the language: for texts that are kept
	uint32_t Generation();
	// The language for a system locale: ("de", "AT") -> "de", ("zh", "TW") -> "zh-TW"; "" if none
	std::string LanguageForLocale(std::string_view language, std::string_view country);

	std::string Tr(std::string_view key, std::string_view english);
	std::string Tr(std::string_view key, std::string_view english, const Args& args);
	// an ImGui control's label: the text, then "###" and the English as its id (saved windows, the
	// help and the tests find it by that in every language)
	inline std::string TrId(std::string_view key, std::string_view english) { return Tr(key, english) + "###" + std::string(english); }
	// {n} is the number
	std::string TrN(std::string_view key, std::string_view one, std::string_view other, uint64_t n, Args args = {});

	// The original game's text for a Language.txt key: its translation if there is one for just
	// this English (mods' and missions' own texts, and a copy of the game in another language, stay)
	std::string TrGame(const std::string& key, const std::string& text);
	// What identifies an original text in redata/lang/<code>.game.po, which doesn't contain it
	std::string GameTextHash(std::string_view text);

	// The English of a text that Tr, TrN or TrGame gave (else the text itself): the menus' help ids
	// and the names tests find buttons by don't depend on the language. Two texts with one
	// translation: the one given last, so ask right after
	std::string SourceOf(const std::string& text);

	// For the tests: one entry of a PO file, and the parser
	struct PoEntry {
		std::string context, id, idPlural;
		std::vector<std::string> text;
		bool fuzzy = false, machine = false, obsolete = false;
	};
	std::vector<PoEntry> ParsePo(std::string_view file);
	// "{name}" replaced by its value; an unknown place stays
	std::string Fill(std::string_view text, const Args& args);
	// Whether both texts have the same places
	bool SamePlaces(std::string_view a, std::string_view b);
}

using Loc::Tr;
using Loc::TrId;
using Loc::TrN;
