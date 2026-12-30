// wkbai - the update check: is a newer wkbai out?
// Licensed under the GNU General Public License 3
//
// Once a day at most, and only for a player who said yes to the question at the start, the main menu
// reads one small file on GitHub: {"format": 1, "version": "0.9.4", "net": "wkbai-net-8", "places":
// ["nexus", "github"]}. A newer version shows as a note there, with buttons that open its download
// page in the browser. Nothing is downloaded, installed or started, nothing about the player is sent.
//
// The addresses are fixed here: whoever changes the file can announce a version, not name a page.
// A package has the check only with the file redata/updates.json in it (packaging/make_installer.py
// --updates): Nexus Mods doesn't allow it in its files unasked. Not in the repository's redata, so
// builds of one's own never ask or connect.
//
// wkconfig.json: "updateCheck" true or false (missing: not answered yet), "updateLast" when the file
// was last read (Unix time), "updateFound" what it said, "updateSkip" the version not to tell again.
// Test runs: "testUpdateUrl" (127.0.0.1 only) reads there, and logs the page instead of opening it.

#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string>

namespace UpdateCheck {
	using Version = std::array<int, 3>;
	struct News {
		Version version{};
		std::string net;                      // its network version, "" not told
		bool nexus = false, github = false;   // where it can be downloaded
	};

	// "0.9.4" (three numbers of up to 4 digits, nothing else)
	std::optional<Version> ParseVersion(const std::string& text);
	std::string VersionText(const Version& version);
	// the file's text; nothing for one that isn't exactly what is expected
	std::optional<News> ParseNews(const std::string& text);
	// whether a day has passed (or the clock was set back)
	bool IsDue(int64_t now, int64_t last);

	// This package has the check, and this run isn't a script's
	bool Available();
	bool QuestionDue();       // the player hasn't been asked yet
	void Answer(bool yes);    // saved
	// The main menu, each frame it shows: asks when it is time. -> the newer version to tell of
	std::optional<News> Tick();
	void Skip(const News& news);       // not told again, until one newer still
	void OpenPage(bool nexus);         // its download page, in the browser
	void Shutdown();                   // ends a request that still runs
}
