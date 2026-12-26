// wkbai - the AI Generals' names in the player's language
// Licensed under the GNU General Public License 3

#pragma once

#include <string>

// An AI General is known in a game by its blueprint's English name ("Belisar The Hammer" of
// "Belisar The Hammer Kingmaker"): so it is saved, sent and compared. For the screen only, this
// gives the name the menus show, by the general's STARTS_WITH_NAME_TAG and Language.txt.
namespace GeneralNames {
	// "Belisar der Hammer"; the same name in English, for any other player, and where there is no
	// translation (a general made in the editor, a mod's)
	std::string Display(const std::string& english);
	// "BELISAR_THE_HAMMER", the end of its key: only with a translation, else ""
	std::string Key(const std::string& english);
}
