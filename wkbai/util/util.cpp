// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "util.h"
#include <cstdlib>
#include <cstdarg>
#include <cstdio>
#include <nlohmann/json.hpp>
#include "../settings.h"
#include "../HostText.h"
#include "../Localization.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#endif

// Test and benchmark runs are started by scripts: print only, a dialog would block them
static bool DialogsAllowed()
{
	return !g_settings.is_object() || (!g_settings.value<bool>("test", false) && !g_settings.contains("benchmark"));
}

void fc_ferr(const char *f, int l, const char *s, ...)
{
	char t[512]; va_list v;
	va_start(v, s);
	vsnprintf(t, sizeof(t), s, v);
	char msg[600];
	snprintf(msg, sizeof(msg), "Error: %s\nLook at: %s, Line %i\n", t, f, l);
	puts(msg);
#ifdef _WIN32
	if (DialogsAllowed())
	{
		// the box in the player's language, the log above in English. (Loc may not be up yet, and
		// what it needs may be what failed: then the English, and no second failure on top)
		static bool failing = false;
		std::string shown = msg, title = "Fatal Error";
		if (!failing) {
			failing = true;
			try {
				if (Loc::CurrentLanguage() == "en")
					Loc::InitForMessage();
				shown = Tr("box.fatal", "Error: {error}\n\nPlace in the program: {file}, line {line}", { { "error", FatalErrorText(t) }, { "file", std::string(f) }, { "line", std::to_string(l) } });
				title = Tr("box.fatal-title", "Fatal Error");
			}
			catch (...) {}
		}
		ShowErrorBox(title, shown);
	}
#endif
	fflush(stdout); abort(); exit(-2);
}

void ShowErrorBox(const std::string& title, const std::string& msg, bool warning)
{
#ifdef _WIN32
	const auto wide = [](const std::string& s) {
		std::wstring w(MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0), L'\0');
		MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), (int)w.size());
		return w;
	};
	MessageBoxW(nullptr, wide(msg).c_str(), wide(title).c_str(), MB_OK | (warning ? MB_ICONWARNING : MB_ICONERROR));
#endif
}

void ShowWarningDialog(const char *title, const char *msg, const std::string& shownTitle, const std::string& shownMsg)
{
	printf("WARNING: %s\n%s\n", title, msg);
	fflush(stdout);
	if (DialogsAllowed())
		ShowErrorBox(shownTitle.empty() ? title : shownTitle, shownMsg.empty() ? msg : shownMsg, true);
}