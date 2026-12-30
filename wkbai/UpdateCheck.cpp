// wkbai - the update check: is a newer wkbai out?
// Licensed under the GNU General Public License 3

#include "UpdateCheck.h"

#include <atomic>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <memory>
#include <thread>

#include <SDL3/SDL_misc.h>
#include <nlohmann/json.hpp>

#include "Version.h"
#include "matchmaking/HttpClient.h"
#include "settings.h"

namespace {
	const char* const NEWS_URL = "https://raw.githubusercontent.com/TobiWahnKenobi/wkbai/updates/version.json";
	const char* const NEXUS_PAGE = "https://www.nexusmods.com/warriorkingsbattles/mods/3?tab=files";
	const char* const GITHUB_PAGE = "https://github.com/TobiWahnKenobi/wkbai/releases";
	constexpr size_t MAX_NEWS = 4096; // bytes
	constexpr int64_t DAY = 24 * 60 * 60;

	// the request running or answered, not looked at yet
	struct Request {
		HttpCancel cancel;
		HttpResult result;
		std::atomic<bool> done{ false };
		std::thread thread;
	};
	std::unique_ptr<Request> g_request;
	bool g_asked = false; // in this run: one try, whether or not it was answered

	std::string testUrl()
	{
		const auto it = g_settings.find("testUpdateUrl");
		if (it == g_settings.end() || !it->is_string())
			return {};
		const std::string url = it->get<std::string>();
		return url.rfind("http://127.0.0.1:", 0) == 0 ? url : std::string();
	}

	// A run that a script drives (Localization.cpp's rule)
	bool scriptedRun()
	{
		for (const auto& [key, value] : g_settings.items())
			if (key == "test" ? value.is_boolean() && value.get<bool>() : key == "benchmark" || (key.size() > 4 && key.compare(key.size() - 4, 4, "Test") == 0))
				return true;
		return false;
	}

	// (settings are the player's to edit: anything can be there)
	int64_t number(const char* key)
	{
		const auto it = g_settings.find(key);
		return it != g_settings.end() && it->is_number_integer() ? it->get<int64_t>() : 0;
	}
	std::string text(const char* key)
	{
		const auto it = g_settings.find(key);
		return it != g_settings.end() && it->is_string() ? it->get<std::string>() : std::string();
	}
	bool allowed()
	{
		const auto it = g_settings.find("updateCheck");
		return it != g_settings.end() && it->is_boolean() && it->get<bool>();
	}
}

std::optional<UpdateCheck::Version> UpdateCheck::ParseVersion(const std::string& text)
{
	Version v{};
	size_t at = 0;
	for (int part = 0; part < 3; part++) {
		if (part > 0 && (at >= text.size() || text[at++] != '.'))
			return std::nullopt;
		const size_t start = at;
		while (at < text.size() && isdigit((unsigned char)text[at]) && at - start < 4)
			v[part] = v[part] * 10 + (text[at++] - '0');
		if (at == start)
			return std::nullopt;
	}
	return at == text.size() ? std::optional(v) : std::nullopt;
}

std::string UpdateCheck::VersionText(const Version& v)
{
	return std::to_string(v[0]) + "." + std::to_string(v[1]) + "." + std::to_string(v[2]);
}

std::optional<UpdateCheck::News> UpdateCheck::ParseNews(const std::string& text)
{
	if (text.size() > MAX_NEWS)
		return std::nullopt;
	const nlohmann::json j = nlohmann::json::parse(text, nullptr, false);
	if (!j.is_object())
		return std::nullopt;
	auto field = [&](const char* key) -> const nlohmann::json& {
		static const nlohmann::json none;
		const auto it = j.find(key);
		return it != j.end() ? *it : none;
	};
	if (!field("format").is_number_integer() || field("format") != 1 || !field("version").is_string() || !field("places").is_array())
		return std::nullopt;
	const auto version = ParseVersion(field("version").get<std::string>());
	if (!version)
		return std::nullopt;
	News news;
	news.version = *version;
	if (field("net").is_string())
		news.net = field("net").get<std::string>();
	for (const nlohmann::json& place : field("places")) {
		news.nexus |= place == "nexus";
		news.github |= place == "github";
	}
	return news.nexus || news.github ? std::optional(news) : std::nullopt;
}

bool UpdateCheck::IsDue(int64_t now, int64_t last)
{
	return last <= 0 || now < last || now - last >= DAY;
}

bool UpdateCheck::Available()
{
#ifdef _WIN32 // (web requests: Windows only so far, HttpClient.h)
	// (the package's own file, not a mod's: no VFS)
	static const bool packaged = [] {
		std::error_code ec;
		return std::filesystem::is_regular_file("redata/updates.json", ec);
	}();
	return packaged && (!scriptedRun() || !testUrl().empty());
#else
	return false;
#endif
}

bool UpdateCheck::QuestionDue()
{
	return Available() && !g_settings.contains("updateCheck");
}

void UpdateCheck::Answer(bool yes)
{
	g_settings["updateCheck"] = yes;
	SaveSettings();
}

std::optional<UpdateCheck::News> UpdateCheck::Tick()
{
	if (!Available() || !allowed())
		return std::nullopt;
	if (!g_asked && IsDue((int64_t)time(nullptr), number("updateLast"))) {
		g_asked = true;
		g_request = std::make_unique<Request>();
		Request* r = g_request.get();
		const std::string test = testUrl();
		r->thread = std::thread([r, url = test.empty() ? std::string(NEWS_URL) : test] {
			r->result = HttpRequest("GET", url, "", {}, 5000, &r->cancel, MAX_NEWS);
			r->done = true;
		});
	}
	if (g_request && g_request->done) {
		g_request->thread.join();
		const HttpResult result = std::move(g_request->result);
		g_request.reset();
		if (result.status == 0) // (offline: tried again at the next start)
			printf("Updates: no answer (%s)\n", result.error.c_str());
		else {
			const auto news = result.status == 200 ? ParseNews(result.body) : std::nullopt;
			if (news)
				printf("Updates: the newest version is %s\n", VersionText(news->version).c_str());
			else
				printf("Updates: an answer that says nothing (status %d, %zu bytes)\n", result.status, result.body.size());
			g_settings["updateLast"] = (int64_t)time(nullptr);
			if (news)
				g_settings["updateFound"] = result.body; // (kept for the starts until the next one)
			SaveSettings();
		}
	}
	const auto news = ParseNews(text("updateFound"));
	static const Version own = { WKBAI_VERSION_MAJOR, WKBAI_VERSION_MINOR, WKBAI_VERSION_PATCH };
	if (!news || news->version <= own)
		return std::nullopt;
	const auto skipped = ParseVersion(text("updateSkip"));
	if (skipped && news->version <= *skipped)
		return std::nullopt;
	return news;
}

void UpdateCheck::Skip(const News& news)
{
	g_settings["updateSkip"] = VersionText(news.version);
	SaveSettings();
}

void UpdateCheck::OpenPage(bool nexus)
{
	const char* page = nexus ? NEXUS_PAGE : GITHUB_PAGE;
	printf("Updates: opening %s\n", page);
	if (testUrl().empty())
		SDL_OpenURL(page);
}

void UpdateCheck::Shutdown()
{
	if (!g_request)
		return;
	g_request->cancel.cancel();
	g_request->thread.join();
	g_request.reset();
}
