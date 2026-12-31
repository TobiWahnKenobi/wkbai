// wkbai - languages
// Licensed under the GNU General Public License 3

#pragma once

#include "Localization.h"
#include "gfx/LineBreak.h"
#include <sol/sol.hpp>

// The lookup for the interface's Lua scripts (Localization.h):
//     tr("menu.save.title", "Save game")
//     tr("lobby.left", "{name} left the game", { name = player })
//     trn("map.trees", "{n} tree", "{n} trees", count)
// The extractor (tools/lang/status.py) reads the calls: key and English are written out in them.
// trSource(text): the English of a text tr gave. lineParts(word): the parts a line may break between.
inline void BindLocalization(sol::state& lua)
{
	auto arguments = [](const sol::optional<sol::table>& t, std::vector<std::string>& names) {
		Loc::Args args;
		if (!t)
			return args;
		for (const auto& [k, v] : *t)
			if (k.get_type() == sol::type::string)
				names.push_back(k.as<std::string>());
		sol::state_view state(t->lua_state());
		const sol::function tostring = state["tostring"];
		for (const std::string& n : names)
			args.emplace_back(n, tostring((*t)[n]).get<std::string>());
		return args;
	};
	lua.set_function("tr", [arguments](const std::string& key, const std::string& english, sol::optional<sol::table> t) {
		std::vector<std::string> names;
		return t ? Loc::Tr(key, english, arguments(t, names)) : Loc::Tr(key, english);
	});
	lua.set_function("trn", [arguments](const std::string& key, const std::string& one, const std::string& other, double n, sol::optional<sol::table> t) {
		std::vector<std::string> names;
		return Loc::TrN(key, one, other, n > 0 ? (uint64_t)n : 0, arguments(t, names));
	});
	lua.set_function("lineParts", [](sol::this_state state, const std::string& word) {
		sol::table parts = sol::state_view(state).create_table();
		int n = 0;
		for (size_t at = 0; at < word.size();) {
			const size_t end = LineBreak::PartEnd(word, at);
			parts[++n] = word.substr(at, end - at);
			at = end;
		}
		return parts;
	});
	lua.set_function("trSource", [](const std::string& text) { return Loc::SourceOf(text); });
}
