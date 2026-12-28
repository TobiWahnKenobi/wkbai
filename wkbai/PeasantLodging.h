// wkbai - the peasants' lodging (wkbai's own, not in WKB.exe; off unless the lobby's switches and
// day and night or the seasons are on). docs/engine/peasant-lodging.md has the rules.
// Licensed under the GNU General Public License 3
//
// - Night ("peasantsSleep", with day and night): at dusk every peasant of every player goes into
//   the nearest of its own houses ("City Houses"), villages, manors, keeps, castles and palaces,
//   and back to its work at dawn. Nobody gathers at night; the farmers' food support goes on
//   ("Number Of Farmers" counts them as farming).
// - Winter ("farmersWinter", with the seasons): the farmers go in at winter's first dusk (without
//   day and night: when winter comes) and stay until spring's first dawn. Their support is the
//   winter's (ServerEnvironment::supportScale), and they give the player a small bonus on the
//   wood and gold delivered ("Winter Crafts Bonus": 0.2% each, at most 5%; the game set patch
//   "wkbai patches\Winter Crafts.cpp").
// - Builders, repairers, fire-fighters and peasants called up as militia go on with their job.
// - On the way in they can't be selected (nor given orders, by the player, the AI or the scripts);
//   inside they are hidden and can't be hurt (disabled, as a garrison). They can be selected
//   again once they leave for work. A shelter falling below a tenth of its structural integrity,
//   or gone, lets its sleepers out to the next one.
// - A shelter on fire (the scripts' "Burning Buildings") wakes its sleepers and those on the way
//   in: they put it out and repair it (the scripts' "Extinguish", then "Repair"), then go back in
//   if it is still night, else to the work they left. Nobody goes into a burning shelter.
// - The alarm: an enemy soldier within 30 m of a shelter wakes the sleepers of that shelter only
//   (the user's rule, 2026-12-23: awake at night they flee, repair or put out fires, they never
//   work). A shelter near on fire: they put it out; damaged, with at least five of them to an
//   enemy: they repair it; else they flee to the nearest safe shelter and sleep there; without
//   one they run from the enemy and go back in when it is gone. They refuse work (farms, wood,
//   mines, shops, new building) until dawn, not the call to the militia nor a player's move.
// - The walks are sped up (up to 2x) so that they take at most 5% of the day.
// Once a game second from ServerEnvironment::update, without random numbers (the departures are
// spread by a hash of the unit's id), saved in the save file's environment section.
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include "util/vecmat.h"

struct Server;
struct ServerGameObject;
struct OrderBlueprint;
struct GameObjBlueprint;
struct EnvironmentSettings;
struct EnvironmentState;

// (LODGE_FIRE: a lodger fighting its shelter's fire, the lodging's own record only: the unit itself is
// LODGE_ALARM. LODGE_ALARM: awake at night or in winter because of an enemy or a fire, it takes orders
// but no work, LodgingRefusesWork)
enum LodgeState : uint8_t { LODGE_NONE = 0, LODGE_GOING = 1, LODGE_INSIDE = 2, LODGE_WAITING = 3, LODGE_RETURNING = 4, LODGE_FIRE = 5, LODGE_ALARM = 6 };

// set while the lodging gives a lodger its orders: OrderConfiguration::assignOrder refuses every
// other order to a peasant going in, inside or waiting (Order.cpp)
extern bool g_lodgingOrders;
// the orders a peasant awake at night (LODGE_ALARM) refuses: farming, wood, mines, shops, new building
bool LodgingRefusesWork(const OrderBlueprint* order);

struct PeasantLodging {
	// once a game second (ServerEnvironment::update), with the sun's daylight of the moment
	void update(Server& server, const EnvironmentSettings& settings, const EnvironmentState& state, float daylight);
	// the peasants of a player counted as farming while lodged (going in, inside, waiting): added
	// to the scripts' "Number Of Farmers" (server.cpp), so that the food support goes on
	int farmersOf(uint32_t player) const { auto it = farmers.find(player); return it != farmers.end() ? it->second : 0; }
	bool active() const { return night || winter || !lodgers.empty(); }
	int lodgedCount() const { int n = 0; for (const auto& [id, l] : lodgers) n += l.state == LODGE_INSIDE; return n; }
	size_t count() const { return lodgers.size(); }
	// the sleepers inside each shelter, by shelter id in order (the clients' indicator by the
	// building's health bar and in its selection panel: NETCLIMSG_SHELTERED); why: 1 the night,
	// 2 the winter (both: 3)
	std::map<uint32_t, uint16_t> sheltered() const
	{
		std::map<uint32_t, uint16_t> m;
		for (const auto& [id, l] : lodgers)
			if (l.state == LODGE_INSIDE && l.shelter)
				m[l.shelter]++;
		return m;
	}
	uint8_t why() const { return (uint8_t)((night ? 1 : 0) | (winter ? 2 : 0)); }

	// the save file's environment section: "lodging ...", "lodger ..." and "farmers ..." lines
	std::string saveText(Server& server) const;
	bool loadLine(const std::string& tag, const std::string& line);
	// after the world is loaded: the units' lodging states, flags and speeds as saved
	void afterLoad(Server& server);

	// for the tests (test 30's AITEST lines)
	struct Stats { int departures = 0, lodged = 0, woken = 0, waited = 0, evicted = 0, stuck = 0, alarms = 0, fires = 0, alerted = 0, fled = 0, repairs = 0, ran = 0; } stats;
	bool trace = false;

private:
	struct Lodger {
		uint8_t state = LODGE_NONE;
		bool farmer = false;
		uint8_t tries = 0;
		uint32_t shelter = 0;
		const OrderBlueprint* order = nullptr; // the work to go back to, and its target
		uint32_t target = 0;
		const GameObjBlueprint* targetBp = nullptr;
		Vector3 work;                           // where it worked (the target's place, or its own)
		float since = 0.0f;                     // when the state began
		float until = 0.0f;                     // returning: when the sped-up walk ends at the latest
	};
	std::map<uint32_t, Lodger> lodgers;    // by unit id, in order
	std::map<uint32_t, int> farmers;       // by player id (saved: read between the updates)
	bool night = false, winter = false;
	float lastChange = -1e9f;              // when night or winter last began or ended
	float daySeconds = 1200.0f;
	bool dayNight = false;

	void depart(Server& server, ServerGameObject* p, Lodger& l, const std::vector<ServerGameObject*>& shelters, float now, bool keepWork);
	void lodge(ServerGameObject* p, Lodger& l, float now);
	void wake(Server& server, ServerGameObject* p, Lodger& l, float now);
	void fight(Server& server, ServerGameObject* p, Lodger& l, ServerGameObject* shelter, float now);
	void alert(Server& server, ServerGameObject* p, Lodger& l, const std::vector<ServerGameObject*>& shelters, float now);
	int threatAt(uint32_t shelter) const; // the enemy soldiers at it (this second)
	bool usable(ServerGameObject* b) const; // stands, not on fire, no enemy at it
	std::vector<uint32_t> burningNow;      // this second's burning buildings, by id in order
	std::map<uint32_t, int> threatNow;     // the shelters of the player at hand with enemy soldiers at them, and how many
	float commuteSpeed(float distance) const;
};
