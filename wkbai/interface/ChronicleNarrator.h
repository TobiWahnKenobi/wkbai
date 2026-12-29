// wkbai - the timeline told as a chronicle: each event as a paragraph a historian could have
// written ("On a foggy morning in the spring of the year 1000, the warbands of Saint Jane and
// the Baron clashed at Nen Hithoel. ..."), from the same facts as the statistics view (the RE
// repo's docs/engine/unit-history.md, section 10).
//
// The words are in redata/chronicle/english.txt: sentence slots of ten and more forms each, and a
// lexicon of words with their alternatives ({KILLED}: slew, cut down, struck down, ...), some by
// the event's weather, time of day, season, size or a death's cause. The game puts the facts in
// ({UNIT}, {PLACE}, {SIDES}, ...); every other word, the small ones too, is the book's.

#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "GameChronicle.h"

struct EnvironmentSettings;

struct ChronicleNarrator {
	// a piece of the text: plain, a player's name (player != 0, drawn in its colour) or a unit
	// named in the event (mention >= 0: its index in the event's mentions, drawn as a link)
	struct Piece {
		std::string text;
		uint32_t player = 0;
		int mention = -1;
		enum Style { PLAIN, HEADING, DIM, UNIT }; // (news only) an event's title or place, a side note, a unit's name
		int style = PLAIN;
	};
	struct Context {
		std::function<std::string(uint32_t)> playerName;
		// the calendar: with the seasons, the season and the year (from 1000); with day and night,
		// the day and the time of day; else the war's progress
		bool seasons = false, dayNight = false;
		float seasonLengthS = 1800.0f, dayLengthS = 1200.0f, yearShift = 0.0f;
		int startSeason = 0, startHour = 8;
		void fromSettings(const EnvironmentSettings& env, bool active);
	};

	// the event's paragraph. The wording is chosen by the event's number and time: every client
	// and every reading of a save tells it the same way.
	static std::vector<Piece> narrate(const GameChronicle::Event& e, const Context& c);
	// the date line over it: "Spring, the year 1000, dusk" / "Day 3, morning" / "0:42"
	static std::string dateLine(float time, const Context& c);
	// the event's title: "Battle of Ergor", "Village founded at Fangorn"
	static std::string title(const GameChronicle::Event& e, bool atSea = false);
	// a player's name for a list or a label: the General's in the language ("Belisar der Hammer"),
	// the barbarians as their people; in English as it is. (A context's playerName gives the
	// plain one: the sentences put it into the form they need.)
	static std::string playerName(const std::string& name);
	// a unit's name for a list or a label: a hero's epithet in the language ("Sigurd der Tapfere")
	static std::string unitName(const std::string& name);
	// an announcement on the screen, one line: the book's words NEWS.<kind>
	struct News {
		std::function<std::string(uint32_t)> playerName;
		uint32_t player = 0, other = 0;
		const GameChronicle::Event* event = nullptr; // a fight's, for its title, sides and losses
		bool atSea = false;
		std::vector<std::pair<std::string, int>> things; // blueprints, and how many
		std::string place, unit, newName, extra;
		int kills = 0;
	};
	static std::vector<Piece> news(const std::string& kind, const News& n);
	// for the statistics view: a unit type's name (one or several), a death's cause as the server
	// says it ("froze to death")
	static std::string typeName(const std::string& type, int count = 1);
	// the first letter a capital, accented ones too ("éclaireur" -> "Éclaireur")
	static std::string capital(const std::string& text);
	static std::string causeName(const std::string& extra);
	// the pieces as one string (tests, logs)
	static std::string plain(const std::vector<Piece>& pieces);

	// the words: read from redata/chronicle/english.txt at the first narration (false: not found);
	// loadText reads them from a string instead (tests, mods). Lines: "@WORD = a | b",
	// "[slot]" and its forms.
	// Every language has a book of its own, redata/chronicle/<code>.txt, with its own sentences and
	// its own grammar; one that lacks a slot of the English isn't used: the whole chronicle, dates
	// and titles too, is told in English then. load() takes the language of the game (as the first
	// narration does by itself), load(code) that one until the next load(); false: English instead.
	static bool load(const std::string& code = std::string());
	// the English sentence slots a language's book lacks
	static std::vector<std::string> missing(const std::string& code);
	static void loadText(const std::string& text);
	static const std::map<std::string, std::vector<std::string>>& words();
	static const std::map<std::string, std::vector<std::string>>& sentences();
};
