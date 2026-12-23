#pragma once
// JSON that comes from another computer (a guest's mod manifest, the host's mod list, the
// spectator relay's welcome): anyone who has the address of a direct game can send it, so it
// may be of any shape. Two things in nlohmann end the program on it, and no try in the game
// caught either:
// - j.value(key, def) throws type_error when the key holds another type, or when j is not an
//   object: a guest's manifest {"mods":[{"name":5}]} or {"mods":[1]} ended the host's game.
// - copying (value() returns a copy), dump() and operator== recurse: JSON nested 100000 deep
//   ([[[[...) overflows the stack, which nothing catches.
// So such JSON is parsed with Parse (at most MAX_DEPTH levels, else a discarded value, as text
// that isn't JSON gives), and read with Text, Flag, Number, Array and Object, which give their
// default for a missing key, a key of another type, or a j that isn't an object. (The spectator
// relay has the same: relay/RelayServer.cpp ParseJson, Text, Flag, Number.)
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>

namespace NetJson {

// (the game's own network JSON is a few levels deep)
constexpr int MAX_DEPTH = 32;
// (a file's a host sends: its map, its snapshot, a save; a Lua AI's state has 34 tables in each other at
// most, LuaToJson, each 3 levels)
constexpr int MAX_FILE_DEPTH = 256;

// nesting deeper than maxDepth (outside strings)
inline bool TooDeep(std::string_view text, int maxDepth = MAX_DEPTH)
{
	int depth = 0;
	bool inString = false;
	for (size_t i = 0; i < text.size(); i++) {
		const char ch = text[i];
		if (inString) {
			if (ch == '\\')
				i++;
			else if (ch == '"')
				inString = false;
		}
		else if (ch == '"')
			inString = true;
		else if (ch == '[' || ch == '{') {
			if (++depth > maxDepth)
				return true;
		}
		else if (ch == ']' || ch == '}')
			depth--;
	}
	return false;
}

// the JSON in text, or a discarded value (is_discarded()) for text that isn't JSON or is nested
// deeper than maxDepth; never throws. (Parse<nlohmann::ordered_json>: the keys kept in their order,
// for a file that is written again; Text, Flag and Number read either)
template<class J = nlohmann::json>
inline J Parse(std::string_view text, int maxDepth = MAX_DEPTH)
{
	if (TooDeep(text, maxDepth))
		return J(J::value_t::discarded);
	return J::parse(text, nullptr, false);
}

// j[key] when j is an object and it is a string, else def
template<class J>
inline std::string Text(const J& j, const char* key, const std::string& def = std::string())
{
	if (!j.is_object())
		return def;
	const auto it = j.find(key);
	return it != j.end() && it->is_string() ? it->template get<std::string>() : def;
}

template<class J>
inline bool Flag(const J& j, const char* key, bool def = false)
{
	if (!j.is_object())
		return def;
	const auto it = j.find(key);
	return it != j.end() && it->is_boolean() ? it->template get<bool>() : def;
}

// a whole number within lo..hi (one outside: the nearer end), else def
template<class J>
inline int64_t Number(const J& j, const char* key, int64_t def, int64_t lo, int64_t hi)
{
	if (!j.is_object())
		return def;
	const auto it = j.find(key);
	if (it == j.end())
		return def;
	if (it->is_number_unsigned())
		return it->template get<uint64_t>() > (uint64_t)hi ? hi : std::max<int64_t>(lo, (int64_t)it->template get<uint64_t>());
	if (it->is_number_integer())
		return std::clamp<int64_t>(it->template get<int64_t>(), lo, hi);
	return def;
}

// j[key] when j is an object and it is an array, else an empty array (a reference: no copy)
inline const nlohmann::json& Array(const nlohmann::json& j, const char* key)
{
	static const nlohmann::json empty = nlohmann::json::array();
	if (!j.is_object())
		return empty;
	const auto it = j.find(key);
	return it != j.end() && it->is_array() ? *it : empty;
}

// j[key] when j is an object and it is an object, else an empty object (a reference: no copy)
inline const nlohmann::json& Object(const nlohmann::json& j, const char* key)
{
	static const nlohmann::json empty = nlohmann::json::object();
	if (!j.is_object())
		return empty;
	const auto it = j.find(key);
	return it != j.end() && it->is_object() ? *it : empty;
}

}
