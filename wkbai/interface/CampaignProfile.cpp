// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "CampaignProfile.h"
#include "../file.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <random>
#include "../platform.h"

namespace {
	std::filesystem::path folder() { return g_userPath / "saved" / "Campaigns"; }
	std::filesystem::path fileOf(const std::string& name) { return folder() / PathFromUtf8(name + ".json"); }
}

bool CampaignProfile::validName(const std::string& name)
{
	return !name.empty() && name.find_first_of("\\/:*?\"<>|") == std::string::npos && name.find_first_not_of(" .") != std::string::npos;
}

std::vector<std::string> CampaignProfile::list()
{
	std::vector<std::string> names;
	std::error_code ec;
	RemoveStaleTemporaries(folder());
	for (const auto& entry : std::filesystem::directory_iterator(folder(), ec))
		if (entry.is_regular_file() && entry.path().extension() == ".json")
			names.push_back(PathToUtf8(entry.path().stem()));
	std::sort(names.begin(), names.end());
	return names;
}

bool CampaignProfile::load(const std::string& name, CampaignProfile& out)
{
	if (!validName(name))
		return false;
	std::ifstream in(fileOf(name));
	if (!in)
		return false;
	const nlohmann::json j = nlohmann::json::parse(in, nullptr, false);
	if (!j.is_object())
		return false;
	// (a file edited by hand: value() throws on another type)
	if ((j.contains("campaign") && !j["campaign"].is_string()) || (j.contains("seed") && !j["seed"].is_number()))
		return false;
	out = {};
	out.name = name;
	out.campaign = j.value("campaign", std::string("Kingmaker"));
	if (const nlohmann::json date = j.value("date", nlohmann::json()); date.is_object()) {
		out.year = date.contains("year") && date["year"].is_number() ? date["year"].get<int>() : 0;
		out.season = date.contains("season") && date["season"].is_number() ? std::clamp(date["season"].get<int>(), 0, 3) : 0;
	}
	const nlohmann::json conquered = j.value("conquered", nlohmann::json::array());
	for (const auto& p : conquered)
		if (p.is_string())
			out.conquered.push_back(p.get<std::string>());
	const nlohmann::json items = j.value("items", nlohmann::json::object());
	for (const auto& [item, value] : items.items())
		if (value.is_number())
			out.items[item] = value.get<float>();
	// (the values kept in locals: items() of a temporary would outlive it)
	const nlohmann::json outcomes = j.value("outcomes", nlohmann::json::object());
	for (const auto& [node, outcome] : outcomes.items())
		if (outcome.is_string())
			out.outcomes[node] = outcome.get<std::string>();
	const nlohmann::json flags = j.value("flags", nlohmann::json::object());
	for (const auto& [flag, value] : flags.items())
		if (value.is_number())
			out.flags[flag] = value.get<float>();
	// profiles made before the seed get one now, kept from then on
	out.seed = j.value("seed", 0u);
	if (out.seed == 0) {
		out.seed = std::random_device()() | 1u;
		out.save();
	}
	return true;
}

bool CampaignProfile::save() const
{
	if (!validName(name))
		return false;
	std::error_code ec;
	std::filesystem::create_directories(folder(), ec);
	nlohmann::json j = { { "campaign", campaign }, { "conquered", conquered }, { "items", items }, { "seed", seed } };
	if (!outcomes.empty())
		j["outcomes"] = outcomes;
	if (!flags.empty())
		j["flags"] = flags;
	if (season >= 0)
		j["date"] = { { "year", year }, { "season", season } };
	// whole or not at all (a crash or a power cut while it is written keeps the campaign as it was)
	const std::string text = j.dump(1);
	return WriteFileWhole(fileOf(name), text.data(), text.size());
}

bool CampaignProfile::remove(const std::string& name)
{
	std::error_code ec;
	return validName(name) && std::filesystem::remove(fileOf(name), ec);
}
