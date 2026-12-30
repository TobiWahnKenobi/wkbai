// wkbai - languages
// Licensed under the GNU General Public License 3

#include "Localization.h"
#include "file.h"
#include "settings.h"
#include <SDL3/SDL_locale.h>
#include <SDL3/SDL_stdinc.h>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <set>
#include <sstream>
#include <unordered_map>

namespace {
	using namespace Loc;

	// Unicode CLDR, cardinal plurals, whole numbers (the "many" of French, Spanish, Italian and
	// Portuguese is for a full million and more: 1000000 "de")
	int pluralNone(uint64_t) { return 0; }
	int pluralOne(uint64_t n) { return n == 1 ? 0 : 1; }
	int pluralRomance(uint64_t n) { return n == 1 ? 0 : (n != 0 && n % 1000000 == 0) ? 1 : 2; }
	int pluralFrench(uint64_t n) { return n <= 1 ? 0 : (n % 1000000 == 0) ? 1 : 2; }
	int pluralEastSlavic(uint64_t n)
	{
		const uint64_t a = n % 10, b = n % 100;
		return (a == 1 && b != 11) ? 0 : (a >= 2 && a <= 4 && !(b >= 12 && b <= 14)) ? 1 : 2;
	}
	int pluralPolish(uint64_t n)
	{
		const uint64_t a = n % 10, b = n % 100;
		return n == 1 ? 0 : (a >= 2 && a <= 4 && !(b >= 12 && b <= 14)) ? 1 : 2;
	}
	int pluralCzech(uint64_t n) { return n == 1 ? 0 : (n >= 2 && n <= 4) ? 1 : 2; }
	int pluralRomanian(uint64_t n) { return n == 1 ? 0 : (n == 0 || (n % 100 >= 1 && n % 100 <= 19)) ? 1 : 2; }

	struct Entry {
		std::string id, idPlural;
		std::vector<std::string> text;
	};
	struct Catalog {
		std::string code;
		bool check = false; // the test language
		int (*plural)(uint64_t) = pluralOne;
		std::unordered_map<std::string, Entry> texts;
		std::unordered_map<std::string, std::string> game; // key and hash -> translation
		size_t total = 0, machine = 0;
		std::shared_ptr<const Catalog> fallback;
	};

	std::mutex g_mutex; // (Tr may be called from the game's other threads)
	std::shared_ptr<const Catalog> g_catalog;
	std::unordered_map<std::string, std::string> g_sources;
	std::atomic<uint32_t> g_generation{ 1 };
	bool g_questionDue = false;

	std::shared_ptr<const Catalog> current()
	{
		std::lock_guard<std::mutex> lock(g_mutex);
		return g_catalog;
	}

	std::string poPath(const std::string& code, bool game) { return "lang\\" + code + (game ? ".game.po" : ".po"); }

	std::string readFile(const std::string& path)
	{
		if (!FileExists(path.c_str()))
			return {};
		char* data = nullptr;
		int size = 0;
		LoadFile(path.c_str(), &data, &size);
		std::string text(data, size);
		free(data);
		return text;
	}

	std::set<std::string_view> places(std::string_view text)
	{
		std::set<std::string_view> found;
		for (size_t i = 0; i < text.size(); i++) {
			if (text[i] != '{')
				continue;
			const size_t end = text.find('}', i);
			if (end == std::string_view::npos)
				break;
			found.insert(text.substr(i, end - i + 1));
			i = end;
		}
		return found;
	}

	std::shared_ptr<const Catalog> loadCatalog(const LanguageInfo& info)
	{
		auto cat = std::make_shared<Catalog>();
		cat->code = info.code;
		cat->plural = info.plural;
		for (PoEntry& e : ParsePo(readFile(poPath(info.code, false)))) {
			if (e.context.empty() || e.obsolete || e.fuzzy || e.text.empty() || e.text[0].empty())
				continue;
			bool good = true;
			if (e.idPlural.empty())
				good = SamePlaces(e.id, e.text[0]);
			else {
				// (a singular may leave the number out: "one tree")
				good = (int)e.text.size() == info.pluralForms;
				for (const std::string& t : e.text)
					good = good && !t.empty();
				good = good && SamePlaces(e.idPlural, e.text.back());
			}
			if (!good) {
				printf("Localization: %s: \"%s\" has other places or plural forms than the English; the English is shown\n", info.code, e.context.c_str());
				continue;
			}
			cat->total++;
			cat->machine += e.machine;
			cat->texts[e.context] = { std::move(e.id), std::move(e.idPlural), std::move(e.text) };
		}
		// msgctxt: the hash of the original's text, msgid: its Language.txt key
		for (PoEntry& e : ParsePo(readFile(poPath(info.code, true)))) {
			if (e.context.empty() || e.obsolete || e.fuzzy || e.text.empty() || e.text[0].empty())
				continue;
			cat->total++;
			cat->machine += e.machine;
			cat->game[e.id + '\n' + e.context] = std::move(e.text[0]);
		}
		if (*info.fallback)
			if (const LanguageInfo* f = FindLanguage(info.fallback))
				cat->fallback = loadCatalog(*f);
		printf("Localization: %s, %zu texts, %zu of the original's\n", info.code, cat->texts.size(), cat->game.size());
		return cat;
	}

	// The test language: 40% longer, with letters of every kind, its places kept, in marks
	std::string checkText(std::string_view english)
	{
		static const std::pair<char, const char*> accents[] = { { 'a', "\xC3\xA4" }, { 'e', "\xC3\xA9" }, { 'i', "\xC3\xAE" }, { 'o', "\xC3\xB6" },
			{ 'u', "\xC3\xBC" }, { 'c', "\xC4\x8D" }, { 's', "\xC5\x9F" }, { 'z', "\xC5\xBC" }, { 'A', "\xC3\x84" }, { 'O', "\xC3\x96" } };
		static const char* const extra[] = { "\xD0\x96", "\xD1\x8F", "\xE6\x88\x98", "\xE5\x9F\x8E", "\xD0\xB4", "\xE7\x8E\x8B" }; // Ж я 战 城 д 王
		std::string out = "[";
		size_t letters = 0;
		for (size_t i = 0; i < english.size(); i++) {
			if (english[i] == '{') {
				const size_t end = english.find('}', i);
				if (end != std::string_view::npos) {
					out.append(english.substr(i, end - i + 1));
					i = end;
					continue;
				}
			}
			const char* accent = nullptr;
			for (const auto& [ch, a] : accents)
				if (ch == english[i])
					accent = a;
			if (accent) out += accent; else out += english[i];
			letters++;
		}
		out += ' ';
		for (size_t i = 0; i < std::max<size_t>(1, letters * 2 / 5); i++)
			out += extra[i % std::size(extra)];
		return out + "]";
	}

	void remember(const std::string& text, std::string_view english)
	{
		if (text == english)
			return;
		std::lock_guard<std::mutex> lock(g_mutex);
		// (texts with numbers in them would grow without end)
		if (g_sources.size() > 8192)
			g_sources.clear();
		if (auto [it, added] = g_sources.try_emplace(text, english); !added && it->second != english)
			it->second = english;
	}

	const std::string* find(const Catalog* cat, const std::string& key, std::string_view english)
	{
		for (; cat; cat = cat->fallback.get())
			if (auto it = cat->texts.find(key); it != cat->texts.end() && it->second.idPlural.empty() && it->second.id == english)
				return &it->second.text[0];
		return nullptr;
	}
}

const std::vector<LanguageInfo>& Loc::KnownLanguages()
{
	static const std::vector<LanguageInfo> list = {
		{ "en", "English", "", pluralOne, 2 },
		// phase 1
		{ "zh-CN", "\xE7\xAE\x80\xE4\xBD\x93\xE4\xB8\xAD\xE6\x96\x87", "", pluralNone, 1 },
		{ "ru", "\xD0\xA0\xD1\x83\xD1\x81\xD1\x81\xD0\xBA\xD0\xB8\xD0\xB9", "", pluralEastSlavic, 3 },
		{ "es", "Espa\xC3\xB1ol", "", pluralRomance, 3 },
		{ "pt-BR", "Portugu\xC3\xAAs (Brasil)", "", pluralFrench, 3 },
		{ "de", "Deutsch", "", pluralOne, 2 },
		{ "fr", "Fran\xC3\xA7" "ais", "", pluralFrench, 3 },
		{ "it", "Italiano", "", pluralRomance, 3 },
		// phase 2
		{ "ja", "\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E", "", pluralNone, 1 },
		{ "pl", "Polski", "", pluralPolish, 3 },
		{ "ko", "\xED\x95\x9C\xEA\xB5\xAD\xEC\x96\xB4", "", pluralNone, 1 },
		{ "tr", "T\xC3\xBCrk\xC3\xA7" "e", "", pluralOne, 2 },
		{ "zh-TW", "\xE7\xB9\x81\xE9\xAB\x94\xE4\xB8\xAD\xE6\x96\x87", "", pluralNone, 1 },
		// phase 3
		{ "th", "\xE0\xB9\x84\xE0\xB8\x97\xE0\xB8\xA2", "", pluralNone, 1 },
		{ "uk", "\xD0\xA3\xD0\xBA\xD1\x80\xD0\xB0\xD1\x97\xD0\xBD\xD1\x81\xD1\x8C\xD0\xBA\xD0\xB0", "", pluralEastSlavic, 3 },
		{ "cs", "\xC4\x8C" "e\xC5\xA1tina", "", pluralCzech, 3 },
		{ "hu", "Magyar", "", pluralOne, 2 },
		{ "pt-PT", "Portugu\xC3\xAAs (Portugal)", "pt-BR", pluralRomance, 3 },
		// phase 4
		{ "sv", "Svenska", "", pluralOne, 2 },
		{ "nl", "Nederlands", "", pluralOne, 2 },
		{ "da", "Dansk", "", pluralOne, 2 },
		{ "vi", "Ti\xE1\xBA\xBFng Vi\xE1\xBB\x87t", "", pluralNone, 1 },
		{ "id", "Bahasa Indonesia", "", pluralNone, 1 },
		{ "fi", "Suomi", "", pluralOne, 2 },
		{ "ro", "Rom\xC3\xA2n\xC4\x83", "", pluralRomanian, 3 },
		{ "nb", "Norsk bokm\xC3\xA5l", "", pluralOne, 2 },
		{ "el", "\xCE\x95\xCE\xBB\xCE\xBB\xCE\xB7\xCE\xBD\xCE\xB9\xCE\xBA\xCE\xAC", "", pluralOne, 2 },
		{ "bg", "\xD0\x91\xD1\x8A\xD0\xBB\xD0\xB3\xD0\xB0\xD1\x80\xD1\x81\xD0\xBA\xD0\xB8", "", pluralOne, 2 },
	};
	return list;
}

const LanguageInfo* Loc::FindLanguage(std::string_view code)
{
	for (const LanguageInfo& l : KnownLanguages())
		if (code == l.code)
			return &l;
	return nullptr;
}

std::vector<const LanguageInfo*> Loc::AvailableLanguages()
{
	// (looked for once: the menus ask every frame)
	static const std::vector<const LanguageInfo*> list = []() {
		std::vector<const LanguageInfo*> found;
		for (const LanguageInfo& l : KnownLanguages())
			if (std::string_view(l.code) == "en" || FileExists(poPath(l.code, false).c_str()))
				found.push_back(&l);
		return found;
	}();
	return list;
}

std::string Loc::LanguageForLocale(std::string_view language, std::string_view country)
{
	if (language == "zh")
		return (country == "TW" || country == "HK" || country == "MO") ? "zh-TW" : "zh-CN";
	if (language == "pt")
		return country == "PT" ? "pt-PT" : "pt-BR";
	if (language == "no" || language == "nn")
		return "nb";
	return FindLanguage(language) ? std::string(language) : std::string();
}

static const std::vector<std::string>& completeLanguages()
{
	static const std::vector<std::string> list = []() {
		std::vector<std::string> codes = { "en" };
		// a code a line, "#" starts a comment
		std::istringstream file(readFile("lang\\shipped.txt"));
		for (std::string line; std::getline(file, line); ) {
			line.resize(std::min(line.find('#'), line.size()));
			std::string code;
			for (char c : line)
				if (!isspace((unsigned char)c))
					code += c;
			if (!code.empty())
				codes.push_back(code);
		}
		return codes;
	}();
	return list;
}

bool Loc::IsComplete(std::string_view code)
{
	const std::vector<std::string>& list = completeLanguages();
	return std::find(list.begin(), list.end(), code) != list.end();
}

std::string Loc::FirstLanguage(const std::string& system, const std::vector<std::string>& available, const std::vector<std::string>& complete)
{
	if (available.size() <= 1)
		return "en";
	auto in = [&](const std::vector<std::string>& list) { return std::find(list.begin(), list.end(), system) != list.end(); };
	return in(available) && in(complete) ? system : std::string();
}

// A run that a script drives: nobody is there to answer
static bool scriptedRun()
{
	for (const auto& [key, value] : g_settings.items()) {
		if (key == "test" ? value.is_boolean() && value.get<bool>() : key == "benchmark" || (key.size() > 4 && key.compare(key.size() - 4, 4, "Test") == 0))
			return true;
	}
	return false;
}

// The language of a first start, "" when the player is to be asked; `system` gets the system's
static std::string firstStartLanguage(std::string& system)
{
	const auto simulated = g_settings.find("testSystemLanguage");
	int count = 0;
	if (simulated != g_settings.end())
		system = simulated->is_string() ? LanguageForLocale(simulated->get<std::string>(), "") : "";
	else if (SDL_Locale** locales = SDL_GetPreferredLocales(&count)) {
		if (count > 0)
			system = LanguageForLocale(locales[0]->language, locales[0]->country ? locales[0]->country : "");
		SDL_free(locales);
	}
	std::vector<std::string> available;
	for (const Loc::LanguageInfo* l : Loc::AvailableLanguages())
		available.push_back(l->code);
	return Loc::FirstLanguage(system, available, completeLanguages());
}

void Loc::InitForMessage()
{
	std::string code, system;
	if (auto it = g_settings.find("language"); it != g_settings.end() && it->is_string())
		code = it->get<std::string>();
	SetLanguage(code.empty() || code == "auto" ? firstStartLanguage(system) : code);
}

void Loc::Init()
{
	g_questionDue = false;
	const auto simulated = g_settings.find("testSystemLanguage");
	std::string code;
	if (auto it = g_settings.find("language"); it != g_settings.end() && it->is_string())
		code = it->get<std::string>();
	if (code == "auto" && simulated == g_settings.end() && scriptedRun())
		code = "en";
	else if (code == "auto") {
		// (the first of the system's list is its own language, the others are second choices)
		std::string system;
		code = firstStartLanguage(system);
		g_questionDue = code.empty();
		printf("Localization: first start, the system's language \"%s\": %s\n", system.c_str(), g_questionDue ? "the player is asked" : code.c_str());
		if (!g_questionDue) {
			g_settings["language"] = code;
			SaveSettings();
		}
	}
	SetLanguage(code);
}

bool Loc::QuestionDue() { return g_questionDue; }

void Loc::Choose(const std::string& code)
{
	g_questionDue = false;
	g_settings["language"] = code;
	SetLanguage(code);
	SaveSettings();
}

void Loc::SetLanguage(const std::string& code)
{
	std::shared_ptr<const Catalog> cat;
	if (code == "x-check") {
		auto c = std::make_shared<Catalog>();
		c->code = code;
		c->check = true;
		cat = c;
	}
	else if (const LanguageInfo* info = FindLanguage(code); info && code != "en")
		cat = loadCatalog(*info);
	std::lock_guard<std::mutex> lock(g_mutex);
	g_catalog = std::move(cat);
	g_sources.clear();
	g_generation++;
}

std::string Loc::CurrentLanguage()
{
	const auto cat = current();
	return cat ? cat->code : "en";
}

float Loc::MachineTranslatedShare()
{
	const auto cat = current();
	return cat && cat->total ? (float)cat->machine / (float)cat->total : 0.0f;
}

uint32_t Loc::Generation() { return g_generation; }

std::string Loc::Tr(std::string_view key, std::string_view english)
{
	const auto cat = current();
	if (!cat)
		return std::string(english);
	std::string out;
	if (cat->check)
		out = checkText(english);
	else if (const std::string* t = find(cat.get(), std::string(key), english))
		out = *t;
	else
		return std::string(english);
	remember(out, english);
	return out;
}

std::string Loc::Tr(std::string_view key, std::string_view english, const Args& args)
{
	const auto cat = current();
	if (!cat)
		return Fill(english, args);
	if (cat->check)
		return Fill(checkText(english), args);
	const std::string* t = find(cat.get(), std::string(key), english);
	if (!t)
		return Fill(english, args);
	std::string out = Fill(*t, args);
	remember(out, Fill(english, args));
	return out;
}

std::string Loc::TrN(std::string_view key, std::string_view one, std::string_view other, uint64_t n, Args args)
{
	const std::string number = std::to_string(n);
	args.emplace_back("n", number);
	const std::string_view english = n == 1 ? one : other;
	const auto cat = current();
	if (cat && cat->check)
		return Fill(checkText(english), args);
	const std::string k(key);
	for (const Catalog* c = cat.get(); c; c = c->fallback.get())
		if (auto it = c->texts.find(k); it != c->texts.end() && it->second.id == one && it->second.idPlural == other) {
			std::string out = Fill(it->second.text[std::clamp(c->plural(n), 0, (int)it->second.text.size() - 1)], args);
			remember(out, Fill(english, args));
			return out;
		}
	return Fill(english, args);
}

std::string Loc::GameTextHash(std::string_view text)
{
	uint64_t h = 14695981039346656037ull; // FNV-1a
	for (const char c : text)
		h = (h ^ (unsigned char)c) * 1099511628211ull;
	char hex[17];
	snprintf(hex, sizeof(hex), "%016llx", (unsigned long long)h);
	return hex;
}

std::string Loc::TrGame(const std::string& key, const std::string& text)
{
	const auto cat = current();
	if (!cat || text.empty())
		return text;
	if (cat->check)
		return text; // (shows what is the original's)
	std::string id;
	for (const Catalog* c = cat.get(); c; c = c->fallback.get()) {
		if (c->game.empty())
			continue;
		if (id.empty())
			id = key + '\n' + GameTextHash(text);
		if (auto it = c->game.find(id); it != c->game.end()) {
			remember(it->second, text);
			return it->second;
		}
	}
	return text;
}

std::string Loc::SourceOf(const std::string& text)
{
	std::lock_guard<std::mutex> lock(g_mutex);
	auto it = g_sources.find(text);
	return it != g_sources.end() ? it->second : text;
}

std::string Loc::Fill(std::string_view text, const Args& args)
{
	std::string out;
	out.reserve(text.size() + 32);
	for (size_t i = 0; i < text.size();) {
		if (text[i] == '{') {
			const size_t end = text.find('}', i);
			if (end != std::string_view::npos) {
				const std::string_view name = text.substr(i + 1, end - i - 1);
				auto it = std::find_if(args.begin(), args.end(), [&](const auto& a) { return a.first == name; });
				if (it != args.end()) {
					out += it->second;
					i = end + 1;
					continue;
				}
			}
		}
		out += text[i++];
	}
	return out;
}

bool Loc::SamePlaces(std::string_view a, std::string_view b) { return places(a) == places(b); }

std::vector<PoEntry> Loc::ParsePo(std::string_view file)
{
	std::vector<PoEntry> out;
	PoEntry e;
	std::string* target = nullptr; // what a line with only a string continues
	bool any = false;
	auto finish = [&]() {
		if (any)
			out.push_back(std::move(e));
		e = {};
		target = nullptr;
		any = false;
	};
	auto unquote = [](std::string_view s) {
		std::string r;
		const size_t a = s.find('"'), b = s.rfind('"');
		if (a == std::string_view::npos || b <= a)
			return r;
		for (size_t i = a + 1; i < b; i++) {
			if (s[i] == '\\' && i + 1 < b) {
				i++;
				r += s[i] == 'n' ? '\n' : s[i] == 't' ? '\t' : s[i] == 'r' ? '\r' : s[i];
			}
			else r += s[i];
		}
		return r;
	};
	if (file.substr(0, 3) == "\xEF\xBB\xBF")
		file.remove_prefix(3);
	while (!file.empty()) {
		const size_t nl = file.find('\n');
		std::string_view line = file.substr(0, nl);
		file.remove_prefix(nl == std::string_view::npos ? file.size() : nl + 1);
		while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t'))
			line.remove_suffix(1);
		while (!line.empty() && (line.front() == ' ' || line.front() == '\t'))
			line.remove_prefix(1);
		auto starts = [&](std::string_view w) { return line.substr(0, w.size()) == w; };
		if (line.empty()) {
			finish();
			continue;
		}
		if (line[0] == '#') {
			// (a comment after the texts starts the next entry, blank line or not)
			if (any && !e.text.empty())
				finish();
			if (starts("#~"))
				e.obsolete = true;
			else if (starts("#,")) {
				e.fuzzy = e.fuzzy || line.find("fuzzy") != std::string_view::npos;
				e.machine = e.machine || line.find("machine") != std::string_view::npos;
			}
			continue;
		}
		if (starts("msgctxt")) {
			if (!e.text.empty()) finish();
			any = true;
			e.context = unquote(line);
			target = &e.context;
		}
		else if (starts("msgid_plural")) {
			e.idPlural = unquote(line);
			target = &e.idPlural;
		}
		else if (starts("msgid")) {
			if (!e.text.empty()) finish();
			any = true;
			e.id = unquote(line);
			target = &e.id;
		}
		else if (starts("msgstr")) {
			e.text.push_back(unquote(line));
			target = &e.text.back();
		}
		else if (line[0] == '"' && target)
			*target += unquote(line);
	}
	finish();
	return out;
}
