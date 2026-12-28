// wkbai - the host's and the spectator relay's sentences in the player's language
// Licensed under the GNU General Public License 3
#pragma once

#include <string>

// A chat line as the screen shows it: the host's own sentences ("Ann joined the game") in the
// player's language, a typed line as it came
std::string HostChatText(const std::string& text);
// Why a game stopped, why the host or the relay turned this player away, what the game waits for
std::string HostReasonText(const std::string& text);
