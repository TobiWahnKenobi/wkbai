// wkbai - the timeline's Export (TimelineExport.h)

#include "TimelineExport.h"
#include "../file.h"
#include "../Localization.h"
#include <algorithm>
#include <cstdio>
#include <ctime>
#include <set>
#include <utility>
#include <vector>

std::string TimelineExport::sideText(const GameChronicle::Event& e, uint32_t p, const std::string& player, const Escape& escape)
{
	auto brought = e.strength.find(p);
	auto lost = e.lost.find(p);
	int total = 0;
	std::string types;
	if (lost != e.lost.end())
		for (const auto& [type, n] : lost->second) {
			total += n;
			types += (types.empty() ? "" : ", ") + std::to_string(n) + " " + ChronicleNarrator::typeName(type, n);
		}
	if (escape)
		types = escape(types);
	if (brought != e.strength.end() && lost != e.lost.end())
		return Tr("timeline.side.both", "{player}: {n} fighting, lost {lost} ({types})",
			{ { "player", player }, { "n", std::to_string(brought->second) }, { "lost", std::to_string(total) }, { "types", types } });
	if (brought != e.strength.end())
		return Tr("timeline.side.fighting", "{player}: {n} fighting", { { "player", player }, { "n", std::to_string(brought->second) } });
	if (lost != e.lost.end())
		return Tr("timeline.side.lost", "{player}, lost {lost} ({types})", { { "player", player }, { "lost", std::to_string(total) }, { "types", types } });
	return player;
}

std::string TimelineExport::mentionLabel(int kind)
{
	switch (kind) {
	case GameChronicle::MENTION_TOP_KILLER: return Tr("timeline.mention.top", "Most kills");
	case GameChronicle::MENTION_RAZED_BY: return Tr("timeline.mention.razed", "Razed by");
	case GameChronicle::MENTION_PRESENT: return Tr("timeline.mention.present", "Present");
	default: return Tr("timeline.mention.fallen", "Fallen");
	}
}

std::string TimelineExport::mentionName(const GameChronicle::Mention& m)
{
	return m.extra == "unnamed" ? ChronicleNarrator::typeName(m.name) : ChronicleNarrator::unitName(m.name);
}

std::pair<std::string, std::string> TimelineExport::mentionText(const GameChronicle::Mention& m, const std::string& player, const Escape& escape)
{
	const std::string kills = TrN("timeline.kills", "{n} kill", "{n} kills", (uint64_t)std::max(m.kills, 0));
	const std::string n = std::to_string(m.kills);
	// (without a value for {unit}, its place stays: the name goes there, a link)
	std::string s;
	switch (m.kind) {
	case GameChronicle::MENTION_TOP_KILLER:
		s = Tr("timeline.unit.top", "{player}'s {unit} ({n})", { { "player", player }, { "n", n } });
		break;
	case GameChronicle::MENTION_RAZED_BY:
		s = m.dead ? Tr("timeline.unit.razed.dead", "the late {player}'s {unit}", { { "player", player } })
			: Tr("timeline.unit.razed", "{player}'s {unit}", { { "player", player } });
		break;
	case GameChronicle::MENTION_PRESENT:
		s = m.dead ? Tr("timeline.unit.present.dead", "the late {unit} ({kills})", { { "kills", kills } })
			: Tr("timeline.unit.present", "{unit} ({kills})", { { "kills", kills } });
		break;
	default: {
		std::string cause = m.extra.empty() ? std::string() : ChronicleNarrator::causeName(m.extra);
		if (escape)
			cause = escape(cause);
		s = m.extra.empty() ? Tr("timeline.unit.fallen", "{unit} ({kills})", { { "kills", kills } })
			: Tr("timeline.unit.fallen.cause", "{unit} ({kills}), {cause}", { { "kills", kills }, { "cause", cause } });
	}
	}
	const std::string place = "{unit}";
	const size_t at = s.find(place);
	return at == std::string::npos ? std::pair{ s + " ", std::string() } : std::pair{ s.substr(0, at), s.substr(at + place.size()) };
}

std::string TimelineExport::text(const Input& in, bool html, const std::string& when)
{
	auto esc = [&](const std::string& s) {
		if (!html)
			return s;
		std::string o;
		for (char ch : s) {
			if (ch == '&') o += "&amp;";
			else if (ch == '<') o += "&lt;";
			else if (ch == '>') o += "&gt;";
			else if (ch == '"') o += "&quot;";
			else o += ch;
		}
		return o;
	};
	auto clock = [](float t) {
		char buf[16];
		snprintf(buf, sizeof(buf), "%d:%02d", (int)t / 60, (int)t % 60);
		return std::string(buf);
	};
	auto hexOf = [&](uint32_t p) {
		const uint32_t c = in.colour ? in.colour(p) : 0xFFFFFFFF;
		char buf[8];
		snprintf(buf, sizeof(buf), "#%02x%02x%02x", (unsigned)(c & 0xFF), (unsigned)((c >> 8) & 0xFF), (unsigned)((c >> 16) & 0xFF));
		return std::string(buf);
	};
	auto nameOf = [&](uint32_t p) { return in.name ? in.name(p) : std::to_string(p); };
	// a player's name: bold in Markdown, in its colour on the web page; a unit's name in italics
	auto named = [&](uint32_t p, const std::string& text) {
		return html ? "<span class=\"p\" style=\"color:" + hexOf(p) + "\">" + esc(text) + "</span>" : "**" + text + "**";
	};
	auto player = [&](uint32_t p) { return named(p, nameOf(p)); };
	auto unit = [&](const std::string& n) { return html ? "<em>" + esc(n) + "</em>" : "*" + n + "*"; };

	std::vector<const GameChronicle::Event*> events;
	std::set<uint32_t> players;
	if (in.chronicle)
		for (const GameChronicle::Event& e : in.chronicle->events)
			if (in.all || e.seen) {
				events.push_back(&e);
				players.insert(e.players.begin(), e.players.end());
			}
	const std::string heading = Tr("timeline.chronicle", "Chronicle");
	std::string out;
	if (html)
		out += "<!doctype html>\n<html lang=\"" + Loc::CurrentLanguage() + "\"><head><meta charset=\"utf-8\">"
			"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
			"<title>" + esc(heading) + "</title><style>"
			"body{background:#241c14;color:#e6dcc4;font:17px/1.55 Georgia,'Times New Roman',serif;max-width:46em;margin:2em auto;padding:0 16px}"
			"h1,h2{color:#edd18c;font-weight:normal}h2{margin:1.6em 0 .1em}.date{color:#9c917c;font-size:.9em}"
			".p{font-weight:bold}em{color:#f0e6c8}ul{color:#c9bea6;font-size:.92em;padding-left:1.3em}.note{color:#9c917c}"
			"</style></head><body>\n<h1>" + esc(heading) + "</h1>\n";
	else
		out += "# " + heading + "\n\n";
	const std::string note = in.all
		? TrN("timeline.export.note", "Exported from wkbai on {when}, {n} event.", "Exported from wkbai on {when}, {n} events.", events.size(), { { "when", when } })
		: TrN("timeline.export.note.seen", "Exported from wkbai on {when}, {n} event, as seen by {player}.",
			"Exported from wkbai on {when}, {n} events, as seen by {player}.", events.size(), { { "when", when }, { "player", in.viewer } });
	out += html ? "<p class=\"note\">" + esc(note) + "</p>\n" : "_" + note + "_\n\n";
	if (!players.empty()) {
		std::string list;
		for (uint32_t p : players)
			list += (list.empty() ? "" : ", ") + player(p);
		const std::string line = Tr("timeline.export.players", "Players: {players}", { { "players", list } });
		out += html ? "<p>" + line + "</p>\n" : line + "\n\n";
	}
	for (const GameChronicle::Event* ep : events) {
		const GameChronicle::Event& e = *ep;
		const std::string date = ChronicleNarrator::dateLine(e.time, in.context);
		out += html ? "<h2>" + esc(ChronicleNarrator::title(e)) + "</h2>\n<div class=\"date\">" + esc(date) + "</div>\n<p>"
			: "## " + ChronicleNarrator::title(e) + "\n\n_" + date + "_\n\n";
		// the chronicle's paragraph
		for (const ChronicleNarrator::Piece& piece : ChronicleNarrator::narrate(e, in.context)) {
			// (the name as the sentence has it: "Saint Jane's", "vom Herzog der Toten")
			if (piece.player)
				out += named(piece.player, piece.text);
			else if (piece.mention >= 0)
				out += unit(piece.text);
			else
				out += esc(piece.text);
		}
		out += html ? "</p>\n<ul>\n" : "\n\n";
		// the Statistics view's numbers
		std::vector<std::string> items;
		const std::string first = e.size
			? Tr("timeline.export.at.fighters", "At {time}, {n} fighters, lasting {duration}",
				{ { "time", clock(e.time) }, { "n", std::to_string(e.size) }, { "duration", clock(e.endTime - e.time) } })
			: Tr("timeline.export.at", "At {time}", { { "time", clock(e.time) } });
		items.push_back(esc(first));
		for (uint32_t p : e.players)
			items.push_back(sideText(e, p, player(p), esc));
		for (int kind : { GameChronicle::MENTION_TOP_KILLER, GameChronicle::MENTION_RAZED_BY, GameChronicle::MENTION_PRESENT, GameChronicle::MENTION_FALLEN }) {
			std::string line;
			for (const GameChronicle::Mention& m : e.mentions) {
				if (m.kind != kind)
					continue;
				const auto [before, after] = mentionText(m, player(m.player), esc);
				line += (line.empty() ? "" : (kind == GameChronicle::MENTION_FALLEN ? "; " : ", ")) + before + unit(mentionName(m)) + after;
			}
			if (!line.empty())
				items.push_back(mentionLabel(kind) + ": " + line);
		}
		for (const std::string& item : items)
			out += html ? "<li>" + item + "</li>\n" : "- " + item + "\n";
		out += html ? "</ul>\n" : "\n";
	}
	if (events.empty()) {
		const std::string none = in.all ? Tr("timeline.empty", "Nothing has happened yet.") : Tr("timeline.empty.seen", "Nothing seen yet.");
		out += html ? "<p>" + none + "</p>\n" : none + "\n";
	}
	if (html)
		out += "</body></html>\n";
	return out;
}

std::filesystem::path TimelineExport::write(const Input& in, bool html)
{
	const std::time_t now = std::time(nullptr);
	std::tm local {};
	localtime_s(&local, &now);
	char stamp[32], when[32];
	std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H-%M-%S", &local);
	std::strftime(when, sizeof(when), "%Y-%m-%d %H:%M", &local);
	const std::string out = text(in, html, when);
	std::error_code ec;
	const std::filesystem::path dir = g_userPath / "chronicles";
	std::filesystem::create_directories(dir, ec);
	const std::filesystem::path file = dir / PathFromUtf8(std::string("Chronicle ") + stamp + (html ? ".html" : ".md"));
	FILE* f = nullptr;
	if (_wfopen_s(&f, file.c_str(), L"wb") != 0 || !f)
		return std::filesystem::path();
	const bool ok = fwrite(out.data(), 1, out.size(), f) == out.size();
	fclose(f);
	return ok ? file : std::filesystem::path();
}
