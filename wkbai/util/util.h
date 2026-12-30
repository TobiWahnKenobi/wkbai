// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <string>

#define ferr(s, ...) {fc_ferr(__FILE__, __LINE__, s, ##__VA_ARGS__);}

[[noreturn]] void fc_ferr(const char *f, int l, const char *s, ...);

// Non-fatal: prints the message and, on Windows, shows it in a warning box
// (only printed in test mode, so headless runs don't block). The log gets the English; the box
// shows `shownTitle` and `shownMsg` (the player's language) when they are given
void ShowWarningDialog(const char *title, const char *msg, const std::string& shownTitle = {}, const std::string& shownMsg = {});

// An error box (Windows; UTF-8 text)
void ShowErrorBox(const std::string& title, const std::string& msg, bool warning = false);

