// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

// A player's progress through a campaign (Campaign.h; Kingmaker, the original's, or a mod's): the
// nodes (provinces) conquered and the items of the USER object (resources, population, tech
// levels, "<Province> Completed", ...) that carry over from one node to the next. Kept as JSON in
// the user folder (saved\Campaigns\<name>.json), not the original's .usr profiles.
struct CampaignProfile {
	std::string name;
	// the campaign's id (campaign.json "id"); profiles from before campaign.json are Kingmaker's
	std::string campaign = "Kingmaker";
	// the campaign's calendar (campaign.json "calendar"): the date of the next node; season -1:
	// the campaign has no calendar
	int year = 0, season = -1;
	std::vector<std::string> conquered; // province keys ("Angland")
	std::map<std::string, float> items;
	// a branching campaign (campaign.json "kind": "branching", step 17.11): the outcome each node
	// was won with (CONQUER_LEVEL "<outcome>"; "" without one), by node id
	std::map<std::string, std::string> outcomes;
	// the named flags carried from one mission to the next (SET_CAMPAIGN_FLAG, campaign.json
	// "flags" and an outcome's "flags"), read by the missions' scripts (CAMPAIGN_FLAG)
	std::map<std::string, float> flags;
	// the campaign's seed: it fixes which AI General plays on which province for the whole
	// campaign (WKB.exe keeps one in the .usr profile, 0x63a870 draws the generals from it)
	uint32_t seed = 0;

	static std::vector<std::string> list();
	static bool load(const std::string& name, CampaignProfile& out);
	bool save() const;
	static bool remove(const std::string& name);
	// A file name, not a path
	static bool validName(const std::string& name);
};
