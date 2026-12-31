// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <functional>
#include <string>
#include <vector>

// The settings that the Options menu shows: wkbre2's own (render, camera and sound settings),
// not the original's list. Pages show their options in the order registered here, and the menu
// shows the pages in this order (those of one group together, under its tab), so a new setting
// or page needs nothing but an entry here.
struct MenuOption {
	enum Type { TOGGLE, SLIDER, CHOICE, TEXT, BUTTON }; // BUTTON: set(1) runs it, get is 0
	std::string id;      // stable name, for scripts
	std::string page;    // a MenuPage id
	std::string label;   // plain text, or a Language.txt key
	Type type = TOGGLE;
	float min = 0.0f, max = 1.0f, step = 0.0f; // sliders; step 0: continuous
	bool logarithmic = false;                   // sliders over a wide range
	std::string format = "%.2f";                // how a slider shows its value
	std::vector<std::string> choices;          // CHOICE: labels, value = index
	std::function<std::vector<std::string>()> getChoices; // optional: the labels now (else choices)
	std::function<float()> get;
	std::function<void(float)> set;
	std::function<std::string()> getText;     // TEXT
	std::function<void(const std::string&)> setText;
	std::string hint;                           // TEXT: shown while it is empty
	std::string tip;                            // optional: a sentence or two at the mouse over its row
	int maxLength = 64;                         // TEXT
	bool secret = false;                        // TEXT: shown as stars (a key, a password)
	std::function<bool()> enabled;             // optional: greyed out when false
	bool needsRestart = false;                 // takes effect after restarting wkbre2
	std::string beside;                         // TOGGLE: a slider's id, drawn to its right in its row
	bool inRow = false;                         // drawn in another option's row (beside), not its own
};

// group: the tab the page sits under (a row of tabs of its own: the graphics pages); empty: a
// tab of its own
struct MenuPage {
	std::string id, title, group;
};

// Their texts in the player's language (Localization.h), by the page's, option's or key action's
// id; a page's title and group, an option's label, hint, tip and choices in these tables stay English
std::string PageTitleText(const MenuPage& page);
std::string PageGroupText(const MenuPage& page);
std::string OptionLabelText(const MenuOption& option);
std::string OptionHintText(const MenuOption& option);
std::string OptionTipText(const MenuOption& option);
std::vector<std::string> OptionChoiceTexts(const MenuOption& option);
std::string KeyActionText(const std::string& id, const std::string& name);
std::string KeyGroupText(const std::string& group);
// All of these, as a table for the translation tools: "wkbai --lang-texts <file>", a line
// "<key>\t<English>" each (tools/lang/status.py). Returns the program's exit code.
int WriteInterfaceTexts(const char* path);

const std::vector<MenuPage>& GetMenuPages();
const std::vector<MenuOption>& GetMenuOptions();
const MenuOption* FindMenuOption(const std::string& id);
// Saves the settings to wkconfig.json and applies those that need it (sound volumes)
void SaveMenuOptions();
// Remembers the settings when the Options menu opens, for Cancel
void BeginEditMenuOptions();
// Cancel: back to the settings as they were when the Options menu opened
void RevertMenuOptions();
// The Quality page's note after an update moved saved Ultra settings (UpgradeSavedPreset): true
// once, then never again: taken out of wkconfig.json at once, whether the Options are then saved,
// reverted or the game is closed (the page's other changes aren't saved with it)
bool TakePresetNote();
// A page's settings back to their defaults (RenderSettings'); not saved yet
void ResetMenuPage(const std::string& page);
