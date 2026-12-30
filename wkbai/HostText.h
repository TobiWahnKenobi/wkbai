// wkbai - the host's, the spectator relay's and the map compiler's sentences in the player's language
// Licensed under the GNU General Public License 3
#pragma once

#include <string>

// A chat line as the screen shows it: the host's own sentences ("Ann joined the game") in the
// player's language, a typed line as it came
std::string HostChatText(const std::string& text);
// Why a game stopped, why the host or the relay turned this player away, what the game waits for
std::string HostReasonText(const std::string& text);
// A reason or warning of the map compiler, or the stage it is at, as a window shows it
std::string MapCompilerText(const std::string& text);
// Why the game stops at once (ferr), as its box shows it
std::string FatalErrorText(const std::string& text);
// A pass's name in the frame timings (PROFILE_SCOPE's)
std::string PassText(const std::string& name);
