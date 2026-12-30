// wkbai - test of the update check's rules (UpdateCheck.h); tests/test_update_check.py runs it whole
// Licensed under the GNU General Public License 3

#include "UpdateCheck.h"

#include <cstdio>

#include <nlohmann/json.hpp>

#include "settings.h"

void Test_UpdateCheck()
{
	using namespace UpdateCheck;
	bool all = true;
	auto check = [&](const char* what, bool ok) { printf("UPDATE %s %d%s\n", what, ok ? 1 : 0, ok ? "" : " FAILED"); all &= ok; };

	check("version", ParseVersion("0.9.4") == Version{ 0, 9, 4 } && ParseVersion("10.0.123") == Version{ 10, 0, 123 });
	bool none = true;
	for (const char* bad : { "", "0.9", "0.9.", "0.9.4 ", " 0.9.4", "0.9.4.1", "v0.9.4", "0.9.-4", "0..4", "0.9.99999", "0.9.4-beta" })
		none = none && !ParseVersion(bad);
	check("not a version", none);
	check("order", *ParseVersion("0.9.10") > *ParseVersion("0.9.9") && *ParseVersion("1.0.0") > *ParseVersion("0.99.99"));

	const auto news = ParseNews(R"({"format": 1, "version": "0.9.4", "net": "wkbai-net-8", "places": ["nexus", "github", "elsewhere"], "url": "https://example.org"})");
	check("news", news && news->version == Version{ 0, 9, 4 } && news->net == "wkbai-net-8" && news->nexus && news->github);
	const auto one = ParseNews(R"({"format": 1, "version": "0.9.4", "places": ["github"]})");
	check("one place, no network version", one && one->net.empty() && !one->nexus && one->github);
	none = true;
	for (const char* bad : { "", "404: Not Found", "[]", "null", "{}", "{\"format\": 1", R"({"format": 2, "version": "0.9.4", "places": ["nexus"]})",
		R"({"format": 1, "version": 0.9, "places": ["nexus"]})", R"({"format": 1, "version": "0.9.4", "places": "nexus"})",
		R"({"format": 1, "version": "0.9.4", "places": []})", R"({"format": 1, "version": "0.9.4", "places": [1, null, {}]})",
		R"({"format": "1", "version": "0.9.4", "places": ["nexus"]})", R"({"version": "0.9.4", "places": ["nexus"]})", "\xff\xfe{}" })
		none = none && !ParseNews(bad);
	check("not news", none);
	check("too long", !ParseNews(R"({"format": 1, "version": "0.9.4", "places": ["nexus"]})" + std::string(5000, ' ')));
	check("too deep", !ParseNews(std::string(4000, '[')));

	const int64_t now = 1800000000, day = 86400;
	check("once a day", IsDue(now, 0) && !IsDue(now, now) && !IsDue(now, now - day + 1) && IsDue(now, now - day) && IsDue(now, now + 5));

	// (this run has "test": true, and the repository's redata no updates.json)
	const nlohmann::json kept = g_settings;
	g_settings["updateCheck"] = true;
	g_settings["updateFound"] = R"({"format": 1, "version": "99.0.0", "places": ["nexus"]})";
	check("none without the package's file", !Available() && !QuestionDue() && !Tick());
	g_settings = kept;
	printf("UPDATE all %d\n", all ? 1 : 0);
}
