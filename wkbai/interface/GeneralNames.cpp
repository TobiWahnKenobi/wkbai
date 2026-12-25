// wkbai - the AI Generals' names in the player's language (GeneralNames.h)
// Licensed under the GNU General Public License 3

#include "GeneralNames.h"
#include "../file.h"
#include "../Language.h"
#include "../Localization.h"
#include <cstdlib>
#include <map>
#include <sstream>

namespace {
	const char* const PREFIX = "KINGMAKER_AI_NAME_";

	struct Names {
		std::map<std::string, std::string> tags; // the English name -> its Language.txt key
		Language lang;
	};

	// read once, the first time another language than English asks
	const Names& Read()
	{
		static const Names names = [] {
			Names n;
			const char* path = "Warrior Kings Game Set\\AI\\Kingmaker AI\\Personalities\\AI_Personalities.gsf";
			if (!FileExists(path) || !FileExists("Languages\\Language.txt"))
				return n;
			n.lang.load("Languages\\Language.txt");
			char* data = nullptr;
			int size = 0;
			LoadFile(path, &data, &size, 1);
			std::istringstream in(std::string(data, size));
			free(data);
			const std::string suffix = " Kingmaker";
			std::string line, name;
			while (std::getline(in, line)) {
				std::istringstream words(line);
				std::string word;
				words >> word;
				if (word == "PLAYER") {
					name.clear();
					const size_t a = line.find('"'), b = line.rfind('"');
					if (a == std::string::npos || b <= a)
						continue;
					name = line.substr(a + 1, b - a - 1);
					if (name.size() > suffix.size() && name.compare(name.size() - suffix.size(), suffix.size(), suffix) == 0)
						name.resize(name.size() - suffix.size());
					else
						name.clear();
				}
				else if (word == "STARTS_WITH_NAME_TAG" && !name.empty()) {
					words >> word;
					n.tags[name] = word;
				}
			}
			return n;
		}();
		return names;
	}

	// the translation, "" without one; its key
	std::string Translated(const std::string& english, std::string& key)
	{
		if (Loc::CurrentLanguage() == "en")
			return std::string();
		const Names& n = Read();
		auto tag = n.tags.find(english);
		if (tag == n.tags.end())
			return std::string();
		auto text = n.lang.text.find(tag->second);
		if (text == n.lang.text.end())
			return std::string();
		const std::string shown = Loc::TrGame(tag->second, text->second);
		if (shown == text->second)
			return std::string();
		key = tag->second;
		return shown;
	}
}

std::string GeneralNames::Display(const std::string& english)
{
	std::string key;
	const std::string shown = Translated(english, key);
	return shown.empty() ? english : shown;
}

std::string GeneralNames::Key(const std::string& english)
{
	std::string key;
	Translated(english, key);
	const std::string prefix = PREFIX;
	return key.compare(0, prefix.size(), prefix) == 0 ? key.substr(prefix.size()) : key;
}
