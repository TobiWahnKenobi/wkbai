// wkbai - the timeline told as a chronicle (ChronicleNarrator.h)

#include "ChronicleNarrator.h"
#include "../Environment.h"
#include "../file.h"
#include "../Localization.h"
#include "../gfx/LineBreak.h"
#include "GeneralNames.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <set>

namespace {
using Piece = ChronicleNarrator::Piece;
using Pieces = std::vector<Piece>;
using GC = GameChronicle;

// What the game knows and a sentence tells. The book gives it its form: {SIDE:dat} asks for the
// word "PLAYER:dat" (the lemma and the form), by the fact's tags first ("PLAYER:dat.first-der"),
// then "PLAYER" the same way; without any, the raw text. In such a word {IT} is the raw text, with
// the other facts of `with`.
struct Fact;
using Vars = std::map<std::string, Fact>;
struct Fact {
	Pieces raw;
	std::string lemma;
	std::vector<std::string> tags;
	std::shared_ptr<Vars> with;
	std::vector<Fact> items; // a list: each in the form asked for, joined by LIST_MORE and LIST_LAST
	bool whole = false;      // the raw piece's player or link holds for its form too
	bool capital = false;
	bool commas = false;     // a list without LIST_LAST
	int style = 0;           // its plain pieces' (Piece::Style)

	Fact() = default;
	Fact(Pieces p) : raw(std::move(p)) {}
	Fact(Pieces p, std::string l, std::vector<std::string> t) : raw(std::move(p)), lemma(std::move(l)), tags(std::move(t)) {}
};

// ---- the words (redata/chronicle/english.txt, and <code>.txt for the other languages)

struct Book {
	std::map<std::string, std::vector<std::string>> words, sentences;
	bool has(const std::string& word) const { return words.count(word) != 0; }
};
Book g_english, g_other;
Book* g_book = &g_english;
bool g_tried = false, g_fixed = false; // fixed: chosen by load(code) or loadText, not by the language
std::string g_language; // the one g_book was chosen for

std::string Trim(const std::string& s)
{
	const size_t a = s.find_first_not_of(" \t\r\n");
	if (a == std::string::npos)
		return std::string();
	const size_t b = s.find_last_not_of(" \t\r\n");
	return s.substr(a, b - a + 1);
}

void Parse(Book& book, const std::string& text)
{
	book.words.clear();
	book.sentences.clear();
	std::string slot;
	size_t at = 0;
	while (at <= text.size()) {
		size_t end = text.find('\n', at);
		if (end == std::string::npos)
			end = text.size();
		const std::string line = Trim(text.substr(at, end - at));
		at = end + 1;
		if (line.empty() || line[0] == '#')
			continue;
		if (line[0] == '@') {
			// @NAME = one | another
			const size_t eq = line.find('=');
			if (eq == std::string::npos)
				continue;
			const std::string name = Trim(line.substr(1, eq - 1));
			auto& list = book.words[name];
			size_t a = eq + 1;
			while (a <= line.size()) {
				size_t b = line.find('|', a);
				if (b == std::string::npos)
					b = line.size();
				const std::string alt = Trim(line.substr(a, b - a));
				if (!alt.empty())
					list.push_back(alt);
				a = b + 1;
			}
			slot.clear(); // (a word ends a sentence block)
			continue;
		}
		if (line[0] == '[' && line.back() == ']') {
			slot = Trim(line.substr(1, line.size() - 2));
			continue;
		}
		if (!slot.empty())
			book.sentences[slot].push_back(line);
	}
}

bool LoadBook(Book& book, const std::string& code)
{
	const std::string path = "chronicle/" + (code == "en" ? std::string("english") : code) + ".txt";
	if (!FileExists(path.c_str())) {
		book = Book();
		return false;
	}
	char* text = nullptr;
	int size = 0;
	LoadFile(path.c_str(), &text, &size);
	Parse(book, std::string(text, size));
	free(text);
	return !book.sentences.empty();
}

// the English slots a book lacks: with any, the whole chronicle is told in English
std::vector<std::string> MissingSlots(const Book& book)
{
	std::vector<std::string> out;
	for (const auto& [slot, forms] : g_english.sentences)
		if (auto it = book.sentences.find(slot); it == book.sentences.end() || it->second.empty())
			out.push_back(slot);
	// (the announcements are words, but each is needed)
	for (const auto& [word, forms] : g_english.words)
		if (word.rfind("NEWS.", 0) == 0 && !book.has(word))
			out.push_back(word);
	return out;
}

bool UseBook(const std::string& code)
{
	g_tried = true;
	g_language = code;
	g_book = &g_english;
	const bool english = LoadBook(g_english, "en");
	if (code == "en" || !english)
		return english;
	if (!LoadBook(g_other, code) || !MissingSlots(g_other).empty())
		return false;
	g_book = &g_other;
	return true;
}

void EnsureLoaded()
{
	if (g_fixed)
		return;
	const std::string code = Loc::CurrentLanguage();
	if (!g_tried || code != g_language)
		UseBook(code);
}

// the book's grammar has rules of the code's: "@RULES = english", "@RULES = chinese", "@RULES = russian"
bool HasRules(const char* name)
{
	auto it = g_book->words.find("RULES");
	return it != g_book->words.end() && !it->second.empty() && it->second[0] == name;
}
bool EnglishRules() { return HasRules("english"); }

uint32_t HashString(const std::string& s)
{
	uint32_t h = 2166136261u;
	for (unsigned char ch : s)
		h = (h ^ ch) * 16777619u;
	return h;
}

// the first letter a capital (UTF-8: also the accented Latin and the Cyrillic ones)
std::string Capital(std::string s)
{
	if (s.empty())
		return s;
	const unsigned char a = (unsigned char)s[0], b = s.size() > 1 ? (unsigned char)s[1] : 0;
	if (a < 0x80)
		s[0] = (char)std::toupper(a);
	else if (a == 0xC3 && b >= 0xA0 && b <= 0xBE && b != 0xB7)
		s[1] = (char)(b - 0x20);
	else if (a == 0xD0 && b >= 0xB0 && b <= 0xBF)
		s[1] = (char)(b - 0x20);
	else if (a == 0xD1 && b >= 0x80 && b <= 0x8F) {
		s[0] = (char)0xD0;
		s[1] = (char)(b + 0x20);
	}
	else if (a == 0xD1 && b == 0x91) { // (the Russian yo)
		s[0] = (char)0xD0;
		s[1] = (char)0x81;
	}
	else if (a == 0xC5 && b == 0x93) // (oe)
		s[1] = (char)0x92;
	return s;
}

// written with a vowel first, accents and the ligatures too: French takes "d'" before it ("d'Ondine")
bool VowelLetter(const std::string& s)
{
	const std::string c = Capital(s);
	if (c.empty())
		return false;
	if ((unsigned char)c[0] < 0x80) // (Yves, Ysuma, but York)
		return std::strchr("AEIOU", c[0]) || (c[0] == 'Y' && c.size() > 1 && !std::strchr("aeiouAEIOU", c[1]));
	if (c.size() < 2)
		return false;
	const unsigned char a = (unsigned char)c[0], b = (unsigned char)c[1];
	return (a == 0xC3 && ((b >= 0x80 && b <= 0x8F && b != 0x87) || (b >= 0x92 && b <= 0x96) || (b >= 0x98 && b <= 0x9C))) || (a == 0xC5 && b == 0x92);
}

// "Spearman" -> "Spearmen", "Archer" -> "Archers", "Militia" stays
std::string Plural(const std::string& type)
{
	if (type.size() >= 3 && type.compare(type.size() - 3, 3, "man") == 0)
		return type.substr(0, type.size() - 3) + "men";
	if (!type.empty() && (type.back() == 'a' || type.back() == 's'))
		return type;
	if (type.size() >= 2 && type.back() == 'y' && std::string("aeiou").find(type[type.size() - 2]) == std::string::npos)
		return type.substr(0, type.size() - 1) + "ies";
	return type + "s";
}

bool VowelSound(const char* w)
{
	static const char* silentH[] = { "honou", "hour", "heir", "honest" };
	for (const char* h : silentH)
		if (_strnicmp(w, h, strlen(h)) == 0)
			return true;
	return w[0] && std::strchr("aeiouAEIOU", w[0]) && _strnicmp(w, "one", 3) != 0 && _strnicmp(w, "use", 3) != 0;
}

// the plain text tidied: doubled commas and spaces go; in English also "a" before a vowel sound
// becomes "an", and the comma after an opening that ends in "when" or "that" goes
void Tidy(std::string& s)
{
	using Pairs = std::vector<std::pair<const char*, const char*>>;
	const bool english = EnglishRules();
	for (const auto& [from, to] : english ? Pairs{ { "when, ", "when " }, { "that, ", "that " },
		{ ",, ", ", " }, { ",,", "," }, { " ,", "," }, { ",.", "." }, { "  ", " " }, { " on on ", " on " }, { " in in ", " in " }, { " at at ", " at " } }
		: Pairs{ { ",, ", ", " }, { ",,", "," }, { " ,", "," }, { ",.", "." }, { "  ", " " }, { " :", ":" },
			// (the Chinese comma twice, and before the full stop)
			{ "\xEF\xBC\x8C\xEF\xBC\x8C", "\xEF\xBC\x8C" }, { "\xEF\xBC\x8C\xE3\x80\x82", "\xE3\x80\x82" } }) {
		size_t at;
		while ((at = s.find(from)) != std::string::npos)
			s.replace(at, strlen(from), to);
	}
	if (!english)
		return;
	for (size_t i = 0; i + 2 < s.size(); i++)
		if ((s[i] == 'a' || s[i] == 'A') && s[i + 1] == ' ' && (i == 0 || s[i - 1] == ' ') && VowelSound(s.c_str() + i + 2))
			s.insert(i + 1, "n");
}

// Chinese has a space beside figures and Latin letters ("day 21", a place named Nen Hithoel). The
// book leaves it out: the name put in may be Chinese as well.
bool SpaceBetween(uint32_t a, uint32_t b)
{
	auto latin = [](uint32_t c) { return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= 0xC0 && c < 0x500); };
	return (LineBreak::Ideograph(a) && latin(b)) || (latin(a) && LineBreak::Ideograph(b));
}

void SpaceChinese(Pieces& pieces)
{
	uint32_t before = 0;
	for (size_t j = 0; j < pieces.size(); j++) {
		const bool plain = pieces[j].player == 0 && pieces[j].mention < 0;
		std::string s;
		for (size_t at = 0; at < pieces[j].text.size();) {
			const size_t from = at;
			const uint32_t c = LineBreak::Next(pieces[j].text, at);
			if (SpaceBetween(before, c) && (plain || from == 0)) {
				if (from == 0 && !plain && j > 0)
					pieces[j - 1].text += ' '; // (a link has no space in front)
				else if (from > 0 || j > 0)
					s += ' ';
			}
			s.append(pieces[j].text, from, at - from);
			before = c;
		}
		pieces[j].text = std::move(s);
	}
}

// a title, a date, a type or a cause: told without finish()
std::string Spaced(std::string s)
{
	if (!HasRules("chinese"))
		return s;
	Pieces one;
	one.push_back({ std::move(s) });
	SpaceChinese(one);
	return one[0].text;
}

// ---- telling one event

struct Teller {
	const GC::Event& e;
	std::vector<std::string> tags;
	uint32_t counter = 0;
	std::map<std::string, std::set<int>> used; // the alternatives used in this paragraph

	explicit Teller(const GC::Event& ev) : e(ev) {}

	int pick(const std::string& key, int n)
	{
		if (n <= 1)
			return 0;
		uint32_t h = e.id * 2654435761u ^ (uint32_t)(e.time * 10.0f) * 40503u ^ HashString(key) ^ (counter++) * 2246822519u;
		h ^= h >> 15; h *= 2654435761u; h ^= h >> 13;
		// not the same one twice in a paragraph while others are left
		auto& u = used[key];
		if ((int)u.size() >= n)
			u.clear();
		int i = (int)(h % (uint32_t)n);
		while (u.count(i))
			i = (i + 1) % n;
		u.insert(i);
		return i;
	}

	// a word or a slot by the event's tags: "NAME.tag" first, in the tags' order, then "NAME"
	const std::vector<std::string>* find(const std::map<std::string, std::vector<std::string>>& in, const std::string& name, const std::vector<std::string>& extra) const
	{
		for (const auto* list : { &extra, &tags })
			for (const std::string& t : *list)
				if (auto it = in.find(name + "." + t); it != in.end() && !it->second.empty())
					return &it->second;
		auto it = in.find(name);
		return it != in.end() && !it->second.empty() ? &it->second : nullptr;
	}

	// a fact in a form: the book's word for it, or its raw text
	const std::vector<std::string>* wordFor(const Fact& f, const std::string& form) const
	{
		const auto& in = g_book->words;
		for (int k = form.empty() ? 1 : 0; k < 2; k++) {
			const std::string name = k == 0 ? f.lemma + ":" + form : f.lemma;
			for (const std::string& tag : f.tags)
				if (auto it = in.find(name + "." + tag); it != in.end() && !it->second.empty())
					return &it->second;
			if (auto it = in.find(name); it != in.end() && !it->second.empty())
				return &it->second;
		}
		return nullptr;
	}

	Pieces tell(const Fact& f, const std::string& form, int depth)
	{
		Pieces out;
		if (!f.items.empty()) {
			out = tell(f.items[0], form, depth + 1);
			for (size_t i = 1; i < f.items.size(); i++) {
				const Vars two = { { "A", Fact(out) }, { "B", Fact(tell(f.items[i], form, depth + 1)) } };
				auto it = g_book->words.find(i + 1 == f.items.size() && !f.commas ? "LIST_LAST" : "LIST_MORE");
				Pieces joined;
				expand(joined, it != g_book->words.end() && !it->second.empty() ? it->second[0] : std::string("{A}, {B}"), two, {}, depth + 1);
				out = std::move(joined);
			}
			return out;
		}
		const auto* alts = f.lemma.empty() || depth >= 16 ? nullptr : wordFor(f, form);
		if (alts) {
			Vars with = f.with ? *f.with : Vars();
			with.emplace("IT", Fact(f.raw));
			expand(out, (*alts)[pick("@" + f.lemma, (int)alts->size())], with, {}, depth + 1);
		}
		else
			out = f.raw;
		if (f.whole && !f.raw.empty() && !out.empty()) {
			// (all of it, "Tribok" for "Trebuchet"; around the name itself, what follows it: "Saint
			// Jane" + "'s" never wraps apart, and "vom " stays plain)
			size_t from = 0;
			while (from < out.size() && out[from].player == 0 && out[from].mention < 0)
				from++;
			Piece one = f.raw[0];
			one.text.clear();
			if (from == out.size())
				from = 0;
			for (size_t i = from; i < out.size(); i++)
				one.text += out[i].text;
			out.resize(from);
			out.push_back(one);
		}
		if (f.style)
			for (Piece& p : out)
				if (p.player == 0 && p.mention < 0 && p.style == 0)
					p.style = f.style;
		if (f.capital && !out.empty())
			out[0].text = Capital(out[0].text);
		return out;
	}

	void expand(Pieces& out, const std::string& tpl, const Vars& facts, const std::vector<std::string>& extra, int depth)
	{
		size_t i = 0;
		while (i < tpl.size()) {
			const size_t open = tpl.find('{', i);
			if (open == std::string::npos) {
				out.push_back({ tpl.substr(i) });
				break;
			}
			if (open > i)
				out.push_back({ tpl.substr(i, open - i) });
			const size_t close = tpl.find('}', open);
			if (close == std::string::npos)
				break;
			const std::string key = tpl.substr(open + 1, close - open - 1);
			i = close + 1;
			const size_t colon = key.find(':');
			if (auto it = facts.find(key.substr(0, colon)); it != facts.end()) {
				const Pieces told = tell(it->second, colon == std::string::npos ? std::string() : key.substr(colon + 1), depth);
				out.insert(out.end(), told.begin(), told.end());
			}
			else if (const auto* alts = depth < 16 ? find(g_book->words, key, extra) : nullptr)
				expand(out, (*alts)[pick("@" + key, (int)alts->size())], facts, extra, depth + 1);
			// (an unknown word: left out)
		}
	}

	// a slot's form, expanded, its plain pieces merged and tidied, the first letter a capital;
	// empty if the slot has none
	Pieces sentence(const std::string& slot, const Vars& facts, const std::vector<std::string>& extra = {}, bool capital = true)
	{
		Pieces out;
		const auto* forms = find(g_book->sentences, slot, extra);
		if (!forms)
			return out;
		expand(out, (*forms)[pick("[" + slot, (int)forms->size())], facts, extra, 0);
		return finish(std::move(out), capital);
	}

	Pieces finish(Pieces out, bool capital)
	{
		Pieces merged;
		for (Piece& p : out) {
			if (p.player == 0 && p.mention < 0 && !merged.empty() && merged.back().player == 0 && merged.back().mention < 0 && merged.back().style == p.style)
				merged.back().text += p.text;
			else
				merged.push_back(std::move(p));
		}
		for (Piece& p : merged)
			if (p.player == 0 && p.mention < 0)
				Tidy(p.text);
		// (a player's name begins it, or a sentence within it: "the Baron" -> "The Baron"; a unit's
		// name stays as it is)
		for (size_t j = 0; j < merged.size(); j++)
			if (merged[j].player != 0 && !merged[j].text.empty()) {
				const bool starts = j == 0 ? capital : merged[j - 1].mention < 0 && merged[j - 1].player == 0
					&& merged[j - 1].text.size() >= 2 && merged[j - 1].text.compare(merged[j - 1].text.size() - 2, 2, ". ") == 0;
				if (starts)
					merged[j].text = Capital(merged[j].text);
			}
		if (capital && !merged.empty() && merged[0].player == 0 && merged[0].mention < 0) {
			std::string& s = merged[0].text;
			const size_t first = s.find_first_not_of(' ');
			if (first != std::string::npos) {
				s.erase(0, first);
				s = Capital(s);
			}
		}
		if (HasRules("chinese"))
			SpaceChinese(merged);
		// a name that ends with a full stop ends the sentence too ("... von Kang dem Erbarmungslosen I.")
		for (size_t j = 1; j < merged.size(); j++) {
			const Piece& before = merged[j - 1];
			Piece& p = merged[j];
			if ((before.player != 0 || before.mention >= 0) && !before.text.empty() && before.text.back() == '.'
				&& p.player == 0 && p.mention < 0 && !p.text.empty() && p.text[0] == '.')
				p.text.erase(0, 1);
		}
		return merged;
	}

	// a word expanded to plain text
	std::string word(const std::string& name, const Vars& facts = {}, const std::vector<std::string>& extra = {})
	{
		Pieces p;
		expand(p, "{" + name + "}", facts, extra, 0);
		std::string s;
		for (const Piece& x : p)
			s += x.text;
		return s;
	}
};

void Append(Pieces& out, Pieces sentence)
{
	if (sentence.empty())
		return;
	const uint32_t last = out.empty() ? 0 : LineBreak::Last(out.back().text);
	if (!out.empty() && !LineBreak::Wide(last) && !(last == 0x201D && HasRules("chinese"))) // (no space behind the Chinese full stop)
		out.push_back({ " " });
	out.insert(out.end(), sentence.begin(), sentence.end());
}

Pieces Text(const std::string& s) { return { Piece{ s } }; }

// a number, an ordinal: the book's words by its value ("1"), by its last digit where English
// counts by it ("mod1": 21, 31, not 11), else the figures. {IT} the figures, {N} the plain number.
// Russian counts in three forms: "one" (1, 21, 101), "few" (2-4, 22-24), and without a tag the others
std::vector<std::string> NumberTags(int n)
{
	std::vector<std::string> tags{ std::to_string(n) };
	const int t = n % 100;
	if (n > 0 && !(t >= 11 && t <= 13))
		tags.push_back("mod" + std::to_string(n % 10));
	if (HasRules("russian") && !(t >= 11 && t <= 14)) {
		if (n % 10 == 1)
			tags.push_back("one");
		else if (n % 10 >= 2 && n % 10 <= 4)
			tags.push_back("few");
	}
	return tags;
}

Fact Num(int n, bool capital = false)
{
	Fact f(Text(std::to_string(n)), "NUM", NumberTags(n));
	f.with = std::make_shared<Vars>(Vars{ { "N", f } });
	f.capital = capital;
	return f;
}

Fact Ord(int n) { return Fact(Text(std::to_string(n)), "ORD", NumberTags(n)); }

// a clause of the book, with its own facts
Fact Clause(const char* lemma, std::vector<std::string> tags, Vars with)
{
	Fact f({}, lemma, std::move(tags));
	f.with = std::make_shared<Vars>(std::move(with));
	return f;
}

Fact List(std::vector<Fact> items)
{
	if (items.size() == 1)
		return items[0];
	Fact f;
	f.items = std::move(items);
	return f;
}

// a player's name, or another side's. Its tags: its first word ("first-der") if more follow, so
// a book can decline an article ({REST}: the name without it; {TAIL}: without its second word
// too, "first-der-stamm"); "ends-s"; last "vowel" ("Ondine")
// An AI General has the menus' name for it in another language's book. Where that changes with its
// form ("Belisar dem Hammer"), the book has words GENERAL:dat.BELISAR_THE_HAMMER: then the tag
// "general", and {SELF:dat} in the PLAYER's words is the name in that form.
// (A person who plays under a General's very name is called like it too.)
Fact Name(const std::string& given, uint32_t id)
{
	const bool english = g_book == &g_english;
	const std::string name = english ? given : GeneralNames::Display(given);
	Fact f(Pieces{ Piece{ name, id } }, "PLAYER", {});
	f.whole = true;
	Fact self(Pieces{ Piece{ name, id } });
	self.whole = true;
	if (name != given)
		if (const std::string key = GeneralNames::Key(given); g_book->has("GENERAL." + key) || g_book->has("GENERAL:dat." + key)) {
			self.lemma = "GENERAL";
			self.tags = { key };
			f.tags = { key, "general" }; // ("PLAYER:von.DUKE_OF_THE_DEAD": a form of one General's own)
		}
	std::string rest = name, tail;
	if (const size_t space = name.find(' '); space != std::string::npos && space > 0) {
		std::string first = name.substr(0, space);
		for (char& ch : first)
			ch = (char)std::tolower((unsigned char)ch);
		rest = name.substr(space + 1);
		// "first-der-stamm" before "first-der": a book that knows the noun can decline it too
		std::string second = rest.substr(0, rest.find(' '));
		for (char& ch : second)
			ch = (char)std::tolower((unsigned char)ch);
		if (second.size() < rest.size())
			tail = rest.substr(second.size() + 1);
		f.tags.push_back("first-" + first + "-" + second);
		f.tags.push_back("first-" + first);
	}
	if (!name.empty() && name.back() == 's')
		f.tags.push_back("ends-s");
	if (VowelLetter(name))
		f.tags.push_back("vowel");
	f.with = std::make_shared<Vars>(Vars{ { "REST", Fact(Pieces{ Piece{ rest, id } }) }, { "TAIL", Fact(Pieces{ Piece{ tail, id } }) }, { "SELF", self } });
	return f;
}

// the same as an owner: {SIDE_S}
Fact Owner(Fact f)
{
	f.lemma = "PLAYER_S";
	return f;
}

// a side without a name of its own: "none" (its people), "settlers"
Fact Nobody(const char* tag) { return Fact({}, "PLAYER", { tag }); }

// a unit type's name (the game set's blueprint), a link if it's a mention
Fact Type(const std::string& type, int mention = -1)
{
	Piece p{ type };
	p.mention = mention;
	Fact f(Pieces{ p }, "TYPE", { type.empty() ? std::string("none") : type });
	f.whole = true;
	return f;
}

// the book's gender of a type or a settlement ("" unknown)
std::string Gender(const std::string& type)
{
	auto it = g_book->words.find("GENDER." + type);
	return it != g_book->words.end() && !it->second.empty() ? it->second[0] : std::string();
}

// a unit known by its type only: "a Trebuchet"
Fact OneOf(const std::string& type, int mention = -1)
{
	Fact f = Type(type, mention);
	f.with = std::make_shared<Vars>(Vars{ { "IT", f } });
	f.lemma = "UNIT";
	f.whole = false;
	f.tags.clear();
	if (const std::string g = Gender(type); !g.empty())
		f.tags.push_back("unnamed-" + g);
	if (VowelSound(type.c_str()))
		f.tags.push_back("unnamed-vowel");
	f.tags.push_back("unnamed");
	return f;
}

// the given names of the unit history's lists (redata/names): 'f' a woman's, 'm' a man's, 0 none
char GivenNameOf(const std::string& given)
{
	static const std::map<std::string, char> names = [] {
		std::map<std::string, char> out;
		for (const char* id : { "english", "french", "norse", "nordic" }) {
			const std::string path = std::string("names/") + id + ".txt";
			if (!FileExists(path.c_str()))
				continue;
			char* data = nullptr;
			int size = 0;
			LoadFile(path.c_str(), &data, &size);
			const std::string text(data, size);
			free(data);
			char kind = 0;
			for (size_t at = 0; at < text.size();) {
				const size_t end = std::min(text.find('\n', at), text.size());
				const std::string line = Trim(text.substr(at, end - at));
				at = end + 1;
				if (line.empty() || line[0] == '#')
					continue;
				if (line[0] == '[')
					kind = line == "[female]" ? 'f' : line == "[male]" ? 'm' : 0;
				else if (kind == 'f')
					out[line] = 'f';
				else if (kind)
					out.emplace(line, kind);
			}
		}
		return out;
	}();
	const auto it = names.find(given);
	return it != names.end() ? it->second : 0;
}

// a unit's own name. A hero's epithet is English in the game ("Sigurd the Valiant", so it is saved
// and sent); another language's book has its word, "EPITHET.the-Valiant", and "EPITHET.f-the-Valiant"
// for a woman, with forms; NAMED puts it to the {GIVEN} name. The English bynames of a birth name
// ("Jöns of Gotland", "Sigurd Ironside") are "BYNAME.of-Gotland" the same way, "BYNAME.daughter-of"
// with {REST}, but only after a given name of the lists: a type ("Mounted Archer") is no name.
// Others (the French, Swedish and Danish ones, that are to sound so) stay. A second of the same name
// ("Sigurd Ironside II") is NAMED.nth, {N} its number. An English ship's whole name is "SHIP.Sea-Hawk"
Fact UnitName(const std::string& name, int mention = -1)
{
	Piece p{ name };
	p.mention = mention;
	Fact f(Pieces{ p });
	if (g_book == &g_english)
		return f;
	std::string whole = name, number;
	if (const size_t last = name.rfind(' '); last != std::string::npos && last + 1 < name.size()
		&& name.find_first_not_of("IVX", last + 1) == std::string::npos) {
		whole = name.substr(0, last);
		number = name.substr(last + 1);
	}
	std::string ship = whole;
	std::replace(ship.begin(), ship.end(), ' ', '-');
	if (g_book->has("SHIP." + ship)) {
		Piece own{ whole };
		own.mention = mention;
		const Fact called(Pieces{ own }, "SHIP", { ship });
		f.lemma = number.empty() ? "SHIP" : "NAMED";
		f.tags = { number.empty() ? ship : std::string("ship-nth") };
		f.whole = true;
		f.with = std::make_shared<Vars>(Vars{ { "NAME", called }, { "N", Fact(Text(number)) } });
		return f;
	}
	for (size_t space = whole.find(' '); space != std::string::npos; space = whole.find(' ', space + 1)) {
		Piece given{ whole.substr(0, space) };
		given.mention = mention;
		const char kind = GivenNameOf(given.text);
		const std::string rest = whole.substr(space + 1);
		std::string key = rest, father;
		std::replace(key.begin(), key.end(), ' ', '-');
		std::string lemma = "EPITHET";
		if (!g_book->has("EPITHET." + key)) {
			if (!kind)
				continue;
			if (rest.rfind("daughter of ", 0) == 0) {
				father = rest.substr(12);
				key = "daughter-of";
			}
			if (!g_book->has("BYNAME." + key))
				continue;
			lemma = "BYNAME";
		}
		std::vector<std::string> tags{ key };
		if (kind == 'f')
			tags.insert(tags.begin(), "f-" + key);
		Fact second(Text(rest), lemma, tags);
		if (!father.empty())
			second.with = std::make_shared<Vars>(Vars{ { "REST", Fact(Text(father)) } });
		f.lemma = "NAMED";
		if (!number.empty())
			f.tags = { "nth" };
		f.whole = true;
		f.with = std::make_shared<Vars>(Vars{ { "GIVEN", Fact(Pieces{ given }) }, { "EPITHET", second }, { "N", Fact(Text(number)) } });
		break;
	}
	return f;
}

// a name as a sentence uses it: the barbarians' "Baresark Player" as their people
std::string StoryName(Teller& t, const std::string& name)
{
	if (name.size() > 7 && name.compare(name.size() - 7, 7, " Player") == 0)
		return t.word("BARBARIANS", { { "NAME", Fact(Text(name.substr(0, name.size() - 7))) } });
	// ("Player 5", "player 5": the maps' own names)
	if (name.size() > 7 && _strnicmp(name.c_str(), "Player ", 7) == 0 && name.find_first_not_of("0123456789", 7) == std::string::npos
		&& g_book->has("NUMBERED_PLAYER"))
		return t.word("NUMBERED_PLAYER", { { "N", Fact(Text(name.substr(7))) } });
	return name;
}

// who slew a hero, as the server says it: a name, a type, "Saint Jane's Trebuchet"
Fact Killer(Teller& t, const std::string& killer)
{
	Fact f(Text(killer), "KILLER", {});
	const size_t s = killer.find("'s ");
	if (s != std::string::npos && !Gender(killer.substr(s + 3)).empty()) {
		f.tags.push_back("owned");
		f.with = std::make_shared<Vars>(Vars{ { "SIDE", Name(StoryName(t, killer.substr(0, s)), 0) }, { "UNIT", OneOf(killer.substr(s + 3)) } });
	}
	else if (!Gender(killer).empty()) {
		f.tags.push_back("type");
		f.with = std::make_shared<Vars>(Vars{ { "UNIT", OneOf(killer) } });
	}
	else if (Fact named = UnitName(killer); !named.lemma.empty()) {
		f.tags.push_back("type");
		f.with = std::make_shared<Vars>(Vars{ { "UNIT", named } });
	}
	return f;
}

const char* StorySeason(int s)
{
	static const char* names[] = { "spring", "summer", "autumn", "winter" };
	return names[((s % 4) + 4) % 4];
}

// the time of day: the tag of its words, and the date line's word
const char* TodTag(float hour)
{
	if (hour >= 5.0f && hour < 7.0f) return "dawn";
	if (hour >= 7.0f && hour < 11.0f) return "morning";
	if (hour >= 11.0f && hour < 14.0f) return "noon";
	if (hour >= 14.0f && hour < 18.0f) return "afternoon";
	if (hour >= 18.0f && hour < 21.0f) return "dusk";
	return "night";
}

struct Calendar {
	int season = 0, year = 1000, day = 1;
	float hour = 12.0f;
};

Calendar CalendarAt(float t, const ChronicleNarrator::Context& c)
{
	Calendar cal;
	const float elapsed = t / std::max(c.seasonLengthS, 1.0f) + c.yearShift * 4.0f + (float)c.startSeason;
	cal.season = (int)std::floor(elapsed) % 4;
	cal.year = 1000 + (int)std::floor(elapsed / 4.0f);
	const float days = (float)c.startHour / 24.0f + t / std::max(c.dayLengthS, 1.0f);
	cal.day = 1 + (int)std::floor(days);
	cal.hour = (days - std::floor(days)) * 24.0f;
	return cal;
}

// a settlement's blueprint as a word: "Village Wood" -> "village", "Manor" -> "manor"
std::string SettlementWord(const std::string& what)
{
	std::string s = what.empty() ? std::string("settlement") : what;
	for (const char* material : { " Wood", " Stone", " Brick", " Timber" }) {
		const size_t n = strlen(material);
		if (s.size() > n && s.compare(s.size() - n, n, material) == 0)
			s.resize(s.size() - n);
	}
	// ("Palace_Celestial": a palace)
	s.resize(std::min(s.size(), s.find('_')));
	for (char& ch : s)
		ch = (char)std::tolower((unsigned char)ch);
	return s;
}

// a death's cause as a tag of the CAUSE word (and the killer's name, for "slain")
std::string CauseTag(const std::string& extra, std::string& killer)
{
	static const std::map<std::string, std::string> causes = {
		{ "froze to death", "cold" }, { "died of thirst", "heat" }, { "drowned", "drowned" }, { "went through the ice", "ice" },
		{ "burned to death", "fire" }, { "struck by lightning", "lightning" }, { "fell", "none" }, { "", "none" } };
	if (auto it = causes.find(extra); it != causes.end())
		return it->second;
	if (extra.rfind("slain by ", 0) == 0) {
		killer = extra.substr(9);
		return "slain";
	}
	return "other";
}

// the cause in the server's own words, for a book to put into its own: by the words themselves
// ("EXTRA.drowned-in-the-tide"), or by the cause ("EXTRA.drowned")
Fact Extra(const std::string& extra, const std::string& tag)
{
	std::string words = extra;
	std::replace(words.begin(), words.end(), ' ', '-');
	return Fact(Text(extra), "EXTRA", { words, tag });
}

Fact PlaceFact(const std::string& place) { return place.empty() ? Fact({}, "PLACE", { "none" }) : Fact(Text(place), "PLACE", {}); }
}

bool ChronicleNarrator::load(const std::string& code)
{
	g_fixed = !code.empty();
	return UseBook(code.empty() ? Loc::CurrentLanguage() : code);
}

void ChronicleNarrator::loadText(const std::string& text)
{
	g_fixed = g_tried = true;
	Parse(g_other, text);
	g_book = &g_other;
}

std::vector<std::string> ChronicleNarrator::missing(const std::string& code)
{
	Book book;
	if (g_english.sentences.empty())
		LoadBook(g_english, "en");
	LoadBook(book, code);
	return MissingSlots(book);
}

const std::map<std::string, std::vector<std::string>>& ChronicleNarrator::words() { EnsureLoaded(); return g_book->words; }
const std::map<std::string, std::vector<std::string>>& ChronicleNarrator::sentences() { EnsureLoaded(); return g_book->sentences; }

std::string ChronicleNarrator::title(const GameChronicle::Event& e, bool atSea)
{
	EnsureLoaded();
	const char* kind = nullptr;
	switch (e.kind) {
	case GC::Kind::Battle: kind = atSea ? "seabattle" : "battle"; break;
	case GC::Kind::Siege: kind = "siege"; break;
	case GC::Kind::Raid: kind = "raid"; break;
	case GC::Kind::Founded: kind = "founded"; break;
	case GC::Kind::Destroyed: kind = "destroyed"; break;
	case GC::Kind::Fallen: kind = "fallen"; break;
	}
	if (!kind || !g_book->has(std::string("TITLE.") + kind))
		return e.title();
	Teller t(e);
	Vars v;
	v["PLACE"] = PlaceFact(e.place);
	// (a hero's name, or a settlement)
	v["WHAT"] = e.kind == GC::Kind::Fallen ? UnitName(e.what) : Fact(Text(e.what), "WHAT", { SettlementWord(e.what) });
	return Spaced(t.word("TITLE", v, { kind }));
}

std::string ChronicleNarrator::playerName(const std::string& name)
{
	EnsureLoaded();
	if (g_book == &g_english)
		return name;
	static const GC::Event none{};
	Teller t(none);
	return Spaced(Capital(plain(t.tell(Name(StoryName(t, name), 0), std::string(), 0))));
}

std::string ChronicleNarrator::unitName(const std::string& name)
{
	EnsureLoaded();
	if (g_book == &g_english)
		return name;
	static const GC::Event none{};
	Teller t(none);
	return Spaced(plain(t.tell(UnitName(name), std::string(), 0)));
}

std::vector<ChronicleNarrator::Piece> ChronicleNarrator::news(const std::string& kind, const News& n)
{
	EnsureLoaded();
	static const GC::Event none{};
	const GC::Event& e = n.event ? *n.event : none;
	Teller t(e);
	auto figure = [](int x) { return Fact(Text(std::to_string(x)), "", {}); };
	auto side = [&](uint32_t id) { return Name(StoryName(t, n.playerName ? n.playerName(id) : std::to_string(id)), id); };
	auto styled = [](Fact f, int style) { f.style = style; return f; };
	Vars v;
	v["SIDE"] = side(n.player);
	v["OTHER"] = side(n.other);
	v["OTHER_S"] = Owner(side(n.other));
	v["PLACE"] = n.place.empty() ? Fact() : styled(PlaceFact(n.place), Piece::HEADING);
	v["UNIT"] = styled(UnitName(n.unit), Piece::UNIT);
	v["NEW_NAME"] = styled(UnitName(n.newName), Piece::UNIT);
	v["N"] = figure(n.kills);
	v["KILLS"] = n.kills ? Clause("NEWS_KILLS", NumberTags(n.kills), { { "N", figure(n.kills) } }) : Fact();
	std::string killer;
	const std::string tag = CauseTag(n.extra, killer);
	Fact cause = Extra(n.extra, tag);
	cause.with = std::make_shared<Vars>(Vars{ { "KILLER", Killer(t, killer) } });
	v["CAUSE_CLAUSE"] = n.extra.empty() ? Fact() : Clause("CAUSE_CLAUSE", {}, { { "IT", cause } });
	if (!n.things.empty()) {
		std::vector<Fact> list;
		for (const auto& [type, count] : n.things) {
			Fact many = Type(type);
			many.raw = Text(EnglishRules() ? Plural(type) : type);
			many.lemma = g_book->has("TYPES." + type) ? "TYPES" : "TYPE";
			list.push_back(Clause("THING", { count == 1 ? "one" : "more" }, { { "N", figure(count) }, { "TYPE", Type(type) }, { "TYPES", many } }));
		}
		v["THING"] = Type(n.things[0].first);
		const std::string settlement = SettlementWord(n.things[0].first);
		v["A_SETTLEMENT"] = Fact(Text(settlement), "A_SETTLEMENT", { settlement });
		Fact things = List(std::move(list));
		things.commas = true;
		v["THINGS"] = things;
	}
	if (n.event) {
		v["TITLE"] = styled(Fact(Text(title(e, n.atSea))), Piece::HEADING);
		v["SIZE"] = e.size > 0 && e.kind != GC::Kind::Raid ? styled(Clause("NEWS_SIZE", NumberTags(e.size), { { "N", figure(e.size) } }), Piece::DIM) : Fact();
		std::vector<Fact> sides, losses;
		for (uint32_t p : e.players) {
			int lost = 0;
			if (auto it = e.lost.find(p); it != e.lost.end())
				for (const auto& [type, x] : it->second)
					lost += x;
			sides.push_back(side(p));
			losses.push_back(Clause("NEWS_LOSS", NumberTags(lost), { { "SIDE", side(p) }, { "N", figure(lost) } }));
		}
		if (!sides.empty()) {
			v["SIDES"] = List(sides);
			Fact each = List(losses);
			each.commas = true;
			v["LOSSES"] = each;
		}
	}
	Pieces out;
	t.expand(out, "{NEWS}", v, { kind }, 0);
	out = t.finish(std::move(out), true);
	// (nothing after the last word: a place not known)
	while (!out.empty()) {
		std::string& last = out.back().text;
		last.resize(last.find_last_not_of(' ') + 1);
		if (!last.empty())
			break;
		out.pop_back();
	}
	return out;
}

std::string ChronicleNarrator::capital(const std::string& text) { return Capital(text); }

std::string ChronicleNarrator::typeName(const std::string& type, int count)
{
	EnsureLoaded();
	static const GC::Event none{};
	Teller t(none);
	Fact f = Type(type);
	if (count != 1 && g_book->has("TYPES." + type))
		f.lemma = "TYPES";
	return Spaced(plain(t.tell(f, std::string(), 0)));
}

std::string ChronicleNarrator::causeName(const std::string& extra)
{
	EnsureLoaded();
	static const GC::Event none{};
	Teller t(none);
	std::string killer;
	const std::string tag = CauseTag(extra, killer);
	Fact f = Extra(extra, tag);
	f.with = std::make_shared<Vars>(Vars{ { "KILLER", Killer(t, killer) } });
	return Spaced(plain(t.tell(f, std::string(), 0)));
}

void ChronicleNarrator::Context::fromSettings(const EnvironmentSettings& env, bool active)
{
	seasons = active && env.seasons && env.seasonLengthMin > 0;
	dayNight = active && env.dayNight && env.dayLengthMin > 0;
	seasonLengthS = seasons ? env.seasonLengthS() : 1800.0f;
	dayLengthS = env.dayLengthS() > 0.0f ? env.dayLengthS() : 1200.0f;
	yearShift = env.yearShift;
	startSeason = env.startSeason;
	startHour = env.startHour;
}

std::string ChronicleNarrator::dateLine(float time, const Context& c)
{
	const Calendar cal = CalendarAt(time, c);
	char clock[16];
	snprintf(clock, sizeof(clock), "%d:%02d", (int)time / 60, (int)time % 60);
	EnsureLoaded();
	std::string s;
	if (c.seasons || c.dayNight) {
		static const GC::Event none{};
		Teller t(none);
		Vars v;
		v["YEAR"] = Fact(Text(std::to_string(cal.year)));
		v["DAY"] = Fact(Text(std::to_string(cal.day)));
		v["SEASON"] = Fact(Text(t.word("CAL_SEASON", {}, { StorySeason(cal.season) })));
		v["TOD"] = Fact(Text(t.word("CAL_TOD", {}, { TodTag(cal.hour) })));
		s = t.word("DATELINE", v, { c.seasons ? (c.dayNight ? "season-tod" : "season") : "day-tod" });
	}
	return s.empty() ? std::string(clock) : Spaced(s) + "  (" + clock + ")";
}

std::string ChronicleNarrator::plain(const std::vector<Piece>& pieces)
{
	std::string s;
	for (const Piece& p : pieces)
		s += p.text;
	return s;
}

std::vector<ChronicleNarrator::Piece> ChronicleNarrator::narrate(const GameChronicle::Event& e, const Context& c)
{
	EnsureLoaded();
	Pieces out;
	if (g_book->sentences.empty()) {
		out.push_back({ e.title() + "." });
		return out;
	}
	Teller t(e);
	const Calendar cal = CalendarAt(e.time, c);
	const bool weatherKnown = e.weather >= 0 && e.weather < WEATHER_COUNT;
	// the event's tags, in the order its words are looked up by
	const char* tod = c.dayNight ? TodTag(cal.hour) : nullptr;
	const bool night = tod && std::strcmp(tod, "night") == 0;
	if (weatherKnown) {
		static const std::vector<std::vector<std::string>> byWeather = {
			{ "clear" }, { "cloudy" }, { "rain" }, { "heavyrain", "rain" }, { "storm", "rain" }, { "fog" },
			{ "snow" }, { "blizzard", "snow" }, { "heat" }, { "drought", "heat" },
			{ "showers", "rain" }, { "sleet", "snow", "rain" }, { "gale", "storm" } };
		if (night && e.weather == WEATHER_CLEAR)
			t.tags.push_back("clearnight");
		if (night && (e.weather == WEATHER_HEATWAVE || e.weather == WEATHER_DROUGHT))
			t.tags.push_back("hotnight");
		for (const std::string& w : byWeather[e.weather])
			t.tags.push_back(w);
		if (e.temperature < -2.0f)
			t.tags.push_back("cold");
		if (e.snowCover > 0.3f)
			t.tags.push_back("snowground");
	}
	if (tod)
		t.tags.push_back(tod);
	if (c.seasons)
		t.tags.push_back(StorySeason(cal.season));
	t.tags.push_back(e.time < 120.0f ? "outset" : e.time < 600.0f ? "early" : e.time < 1800.0f ? "mid" : "late");
	const int n = e.size;
	t.tags.push_back(n < 8 ? "skirmish" : n < 25 ? "battle" : n < 60 ? "great" : "huge");

	// a player's name: an unnamed one (the map's own villages) as the people of the land, the
	// barbarians' "Baresark Player" as "the Baresarks"; the same words for it all through
	std::map<uint32_t, std::string> sideNames;
	auto player = [&](uint32_t id) {
		auto it = sideNames.find(id);
		if (it == sideNames.end()) {
			std::string name = c.playerName ? c.playerName(id) : std::string();
			if (name.empty() || name.find_first_not_of("0123456789") == std::string::npos)
				name = t.word("UNKNOWN_SIDE");
			else
				name = StoryName(t, name);
			it = sideNames.emplace(id, name).first;
		}
		return Name(it->second, id);
	};
	auto possessive = [&](uint32_t id) { return Owner(player(id)); };
	// a unit with a name ("Sigurd the Valiant"), or one known by its type only ("unnamed", the
	// server's: "a Trebuchet")
	auto unnamed = [&](size_t i) { return e.mentions[i].extra == "unnamed" || e.mentions[i].name.empty(); };
	auto unit = [&](size_t i, bool late = false) {
		const GC::Mention& m = e.mentions[i];
		if (m.name.empty())
			return Fact({}, "UNIT", { "lost" });
		if (unnamed(i) || !Gender(m.name).empty()) // (a hero named by its type, "Arch Druid", too)
			return OneOf(m.name, (int)i);
		const Fact named = UnitName(m.name, (int)i);
		if (!late)
			return named.lemma.empty() ? Fact(named.raw, "UNIT", {}) : named;
		Fact dead(named.raw, "UNIT", { "late" });
		dead.with = std::make_shared<Vars>(Vars{ { "IT", named } });
		return dead;
	};
	// who razed a settlement: "Saint Jane's Trebuchet"
	auto razer = [&](size_t i) {
		const GC::Mention& m = e.mentions[i];
		return Clause("RAZER", {}, { { "SIDE", player(m.player) }, { "SIDE_S", possessive(m.player) }, { "UNIT_BARE", Type(m.name, (int)i) },
			{ "UNIT", unit(i) } });
	};

	// the facts every sentence may use
	Vars v;
	v["PLACE"] = PlaceFact(e.place);
	v["YEAR"] = Fact(Text(std::to_string(cal.year)));
	v["DAY"] = Ord(cal.day);
	v["COUNT"] = Num(n);
	std::vector<uint32_t> sides(e.players.begin(), e.players.end());
	{
		std::vector<Fact> names;
		for (uint32_t p : sides)
			names.push_back(player(p));
		v["SIDES"] = names.empty() ? Fact({}, "PLAYER", { "sides" }) : List(names);
	}
	// the opening, by the calendar known
	{
		const char* slot = c.seasons ? (c.dayNight ? (weatherKnown ? "date.season.tod.weather" : "date.season.tod") : (weatherKnown ? "date.season.weather" : "date.season"))
			: c.dayNight ? (weatherKnown ? "date.day.tod.weather" : "date.day.tod") : (weatherKnown ? "date.weather" : "date.war");
		Pieces d = t.sentence(slot, v, {}, false);
		v["DATE"] = d.empty() ? Fact({}, "DATE", { "none" }) : Fact(d);
	}

	// the units named, by kind
	std::vector<size_t> top, present, fallen, razers;
	for (size_t i = 0; i < e.mentions.size(); i++)
		switch (e.mentions[i].kind) {
		case GC::MENTION_TOP_KILLER: top.push_back(i); break;
		case GC::MENTION_PRESENT: present.push_back(i); break;
		case GC::MENTION_FALLEN: fallen.push_back(i); break;
		case GC::MENTION_RAZED_BY: razers.push_back(i); break;
		}
	auto fellHere = [&](uint32_t id) {
		return std::any_of(fallen.begin(), fallen.end(), [&](size_t i) { return e.mentions[i].unit == id; });
	};
	// a unit's facts ({UNIT} {UNIT_S} {SIDE} {SIDE_S} {KILLS} ...), and its death's cause as a tag
	auto unitFacts = [&](size_t i, bool late, std::vector<std::string>& extra) {
		const GC::Mention& m = e.mentions[i];
		Vars w = v;
		const Fact kills = Num(m.kills);
		const std::vector<std::string> many = NumberTags(m.kills);
		w["UNIT"] = unit(i, late);
		w["UNIT_S"] = Clause("UNIT_S", {}, { { "IT", w["UNIT"] } });
		w["SIDE"] = player(m.player);
		w["SIDE_S"] = possessive(m.player);
		w["KILLS"] = kills;
		w["KILLS_CAP"] = Num(m.kills, true);
		w["KILLS_PHRASE"] = Clause("KILLS_PHRASE", many, { { "IT", kills } });
		w["KILLS_FOES"] = Clause("KILLS_FOES", many, { { "IT", kills } });
		w["N_FOES"] = Clause("N_FOES", many, { { "IT", kills }, { "FOE_WORD", Fact(Text(t.word(m.kills == 1 ? "FOE" : "FOES"))) } });
		w["KILLS_CLAUSE"] = m.kills > 0 ? Clause("KILLS_CLAUSE", many, { { "IT", kills } }) : Fact();
		std::string killer;
		const std::string tag = CauseTag(m.extra, killer);
		extra = { tag };
		w["KILLER"] = Killer(t, killer);
		w["EXTRA"] = Extra(m.extra, tag);
		w["CAUSE_CLAUSE"] = tag == "none" ? Fact() : Clause("CAUSE_CLAUSE", {}, { { "IT", Fact(Text(t.word("CAUSE", w, extra))) } });
		return w;
	};

	// who fought there and their deeds, the dead
	auto deeds = [&]() {
		for (size_t i : top) {
			const GC::Mention& m = e.mentions[i];
			std::vector<std::string> extra;
			Vars w = unitFacts(i, m.dead && !fellHere(m.unit), extra);
			Append(out, t.sentence(m.kills == 1 ? "top.one" : "top", w));
		}
		// the heroes there not named for their kills nor among the dead
		std::vector<size_t> heroes;
		for (size_t i : present) {
			const GC::Mention& m = e.mentions[i];
			// (a hero has a name: one known by its type only is no hero to tell of)
			if (unnamed(i) || fellHere(m.unit) || std::any_of(top.begin(), top.end(), [&](size_t k) { return e.mentions[k].unit == m.unit; }))
				continue;
			heroes.push_back(i);
		}
		if (heroes.size() == 1) {
			std::vector<std::string> extra;
			Vars w = unitFacts(heroes[0], false, extra);
			Append(out, t.sentence(e.mentions[heroes[0]].dead ? "hero.one.dead" : "hero.one", w));
		}
		else if (heroes.size() > 1) {
			std::vector<Fact> list;
			for (size_t i : heroes)
				list.push_back(unit(i, e.mentions[i].dead));
			Vars w = v;
			w["HEROES"] = List(list);
			Append(out, t.sentence("hero.many", w));
		}
		for (size_t i : fallen) {
			std::vector<std::string> extra;
			Vars w = unitFacts(i, false, extra);
			Append(out, t.sentence("fallen.here", w, extra));
		}
	};

	// the losses, and who held the field
	auto outcome = [&]() {
		std::map<uint32_t, int> lost;
		std::map<uint32_t, std::pair<std::string, int>> mostType;
		int total = 0;
		for (uint32_t p : sides) {
			int k = 0;
			if (auto it = e.lost.find(p); it != e.lost.end())
				for (const auto& [type, x] : it->second) {
					k += x;
					if (x > mostType[p].second)
						mostType[p] = { type, x };
				}
			lost[p] = k;
			total += k;
		}
		if (sides.empty())
			return;
		if (total == 0) {
			Append(out, t.sentence("outcome.none", v));
			return;
		}
		auto byLoss = sides;
		std::sort(byLoss.begin(), byLoss.end(), [&](uint32_t a, uint32_t b) { return lost[a] < lost[b] || (lost[a] == lost[b] && a < b); });
		const uint32_t winner = byLoss.front(), loser = byLoss.back();
		const int lo = lost[winner], hi = lost[loser];
		Vars w = v;
		w["WINNER"] = player(winner);
		w["LOSER"] = player(loser);
		w["WINNER_S"] = possessive(winner);
		w["LOSER_S"] = possessive(loser);
		w["SIDE"] = player(loser);
		w["SIDE_S"] = possessive(loser);
		w["LOST_HI"] = Num(hi);
		w["LOST_LO"] = Num(lo);
		const auto& [type, k] = mostType[loser];
		Vars types = v;
		types["TYPES"] = Fact(Text(EnglishRules() ? Plural(type) : type), "TYPES", { type });
		w["TYPE_CLAUSE"] = !type.empty() && k * 10 >= hi * 7 && hi >= 3
			? Clause("TYPE_CLAUSE", {}, { { "IT", Fact(Text(t.word(k == hi ? "ALL_OF_THEM" : "MOST_OF_THEM", types))) } }) : Fact();
		if (sides.size() == 1) {
			Append(out, t.sentence("outcome.single", w));
			return;
		}
		if (hi >= 2 * lo + 2 || (lo == 0 && hi > 0))
			Append(out, t.sentence(lo == 0 ? "outcome.win.noloss" : "outcome.win", w));
		else {
			std::vector<Fact> each;
			for (uint32_t p : sides)
				each.push_back(Clause("LOSS", {}, { { "SIDE", player(p) }, { "N", Num(lost[p]) } }));
			w["LOSSES"] = List(each);
			Append(out, t.sentence("outcome.even", w));
		}
	};

	switch (e.kind) {
	case GC::Kind::Battle:
	case GC::Kind::Siege:
	case GC::Kind::Raid: {
		if (e.kind == GC::Kind::Battle)
			Append(out, t.sentence(sides.size() == 1 ? "battle.open.one" : "battle.open", v));
		else if (e.kind == GC::Kind::Siege)
			Append(out, t.sentence("siege.open", v));
		else {
			// the raided: the side that lost the most there
			uint32_t victim = 0;
			int most = -1;
			for (uint32_t p : sides) {
				int k = 0;
				if (auto it = e.lost.find(p); it != e.lost.end())
					for (const auto& [type, x] : it->second)
						k += x;
				if (k > most) { most = k; victim = p; }
			}
			Vars w = v;
			w["VICTIM"] = victim ? player(victim) : Nobody("none");
			Append(out, t.sentence(most > 0 && sides.size() > 1 ? "raid.open" : "raid.open.plain", w));
		}
		// (one or two: no count worth telling)
		if (n >= 3) {
			Append(out, t.sentence("size", v));
			if (sides.size() == 2) {
				auto a = e.strength.find(sides[0]), b = e.strength.find(sides[1]);
				if (a != e.strength.end() && b != e.strength.end() && a->second > 0 && b->second > 0 && (a->second * 2 <= b->second || b->second * 2 <= a->second)) {
					const bool aMore = a->second > b->second;
					Vars w = v;
					w["MORE"] = player(aMore ? sides[0] : sides[1]);
					w["FEWER"] = player(aMore ? sides[1] : sides[0]);
					w["MORE_N"] = Num(std::max(a->second, b->second));
					w["FEWER_N"] = Num(std::min(a->second, b->second));
					Append(out, t.sentence("strength", w));
				}
			}
		}
		// the weather, often
		if (weatherKnown && t.pick("weather?", 5) < 3)
			Append(out, t.sentence("weather.fight", v));
		const float d = e.endTime - e.time;
		if (d < 20.0f)
			Append(out, t.sentence("duration.short", v));
		else if (d > 240.0f)
			Append(out, t.sentence("duration.long", v));
		outcome();
		deeds();
		break;
	}
	case GC::Kind::Founded: {
		Vars w = v;
		std::string lower = SettlementWord(e.what);
		w["SIDE"] = sides.empty() ? Nobody("settlers") : player(sides[0]);
		w["SIDE_S"] = sides.empty() ? Owner(Nobody("settlers")) : possessive(sides[0]);
		w["SETTLEMENT"] = Fact(Text(lower), "SETTLEMENT", { lower });
		w["A_SETTLEMENT"] = Fact(Text(lower), "A_SETTLEMENT", { lower });
		Append(out, t.sentence("founded", w));
		break;
	}
	case GC::Kind::Destroyed: {
		// its owner: a side none of the razers belong to
		std::vector<uint32_t> razerSides;
		for (size_t i : razers)
			razerSides.push_back(e.mentions[i].player);
		uint32_t owner = 0;
		for (uint32_t p : sides)
			if (std::find(razerSides.begin(), razerSides.end(), p) == razerSides.end()) {
				owner = p;
				break;
			}
		Vars w = v;
		std::string lower = SettlementWord(e.what);
		w["SETTLEMENT"] = Fact(Text(lower), "SETTLEMENT", { lower });
		w["A_SETTLEMENT"] = Fact(Text(lower), "A_SETTLEMENT", { lower });
		w["OWNER"] = owner ? player(owner) : Nobody("none");
		w["OWNER_S"] = owner ? possessive(owner) : Owner(Nobody("none"));
		std::vector<Fact> by;
		for (size_t i : razers)
			by.push_back(razer(i));
		w["RAZERS"] = List(by);
		Append(out, t.sentence(by.empty() ? "destroyed" : "destroyed.by", w));
		if (!top.empty() || !present.empty())
			Append(out, t.sentence("destroyed.fight", v));
		deeds();
		break;
	}
	case GC::Kind::Fallen: {
		for (size_t i : fallen) {
			std::vector<std::string> extra;
			Vars w = unitFacts(i, false, extra);
			Append(out, t.sentence("fallen.away", w, extra));
			if (e.mentions[i].kills > 0 && t.pick("songs?", 2) == 0)
				Append(out, t.sentence("fallen.songs", w, extra));
		}
		if (fallen.empty())
			Append(out, t.sentence("fallen.unknown", v));
		break;
	}
	}
	return out;
}
