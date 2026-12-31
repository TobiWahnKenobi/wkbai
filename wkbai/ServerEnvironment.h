// wkbai - the server's day and night, seasons and weather (wkbai's own; off by default)
// Licensed under the GNU General Public License 3

#pragma once

#include <array>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "Environment.h"
#include "Climate.h"
#include "GameObjectRef.h"
#include "PeasantLodging.h"
#include "Wind.h"
#include "Tide.h"

struct Server;
struct ServerGameObject;
struct GameObjBlueprint;
struct NetLink;

// Simulated once a game second from Server::simulate, with the simulation's random numbers
// only (g_simRandom), and only while a setting is on: with every setting off nothing here runs
// and the game is the same as before.
struct ServerEnvironment {
	EnvironmentSettings settings;
	EnvironmentState state;
	bool enabled() const { return settings.active(); }
	bool skyToSend() const { return !skySent; } // (with every setting off: the game's sky not sent yet)

	// once a game second (and at once at the start)
	void update(Server& server);
	// the state to every client (or one: a guest joining the running game)
	void send(Server& server, NetLink* only = nullptr);
	// the ground's speed factor for a unit (1 when off; boats keep theirs)
	float speedFactorFor(const ServerGameObject* obj) const;
	// winter: the fields give no food (the farming equation, values.cpp ValueEquationResult)
	bool fieldsFallow() const { return settings.seasons && state.season == 3; }
	// the farmers' food support in winter ("Support by Total Farmers", Economic Manager.cpp: what
	// the people eat beyond it comes out of the store): half when gentle, a quarter normally,
	// none when harsh; 1 the rest of the year
	static float WinterSupport(int severity) { return severity <= 0 ? 0.5f : severity == 1 ? 0.25f : 0.0f; }
	float supportScale() const { return fieldsFallow() ? WinterSupport(state.severity) : 1.0f; }
	// for the AI's winter store: the seconds of winter still to come once it is near (from the
	// middle of autumn: all of it), and that winter's severity; 0 the rest of the year
	float winterAhead(float now, int* severity) const;
	// wildfires (heatwaves and droughts): how likely any fire is to spread to the land (0 the rest
	// of the time); a flaming missile came down here (MissileTask: on a unit, a building or the
	// ground): in the heat it may set the land alight, a large fire at once
	float fireRisk() const;
	void fireLanded(Server& server, const Vector3& pos, bool sure = false);

	// the wind (Wind.h): simulated once a game second while the lobby's wind is on (whatever the
	// day and night and the seasons), sent to the clients (NETCLIMSG_WIND), saved
	WindState wind;
	bool windOn() const { return settings.wind != 0; }
	// how much it fans the fires: 0 (off, no effects, still air) .. 2.5 (a gale), 1 at 8 m/s
	float windFireFactor() const;
	// the felt cold's and heat's drop from the wind (degrees; 0 without its effects)
	float windChill() const;
	// a boat's speed factor on a leg heading that way (xz): with the wind faster, against it slower,
	// by the angle and the wind's speed (WindBoatFactor; 1 without its effects)
	float windBoatFactor(const Vector3& heading) const;
	void sendWind(Server& server, NetLink* only = nullptr);

	// ---- for the AI (AIWeather.cpp): what the weather does, asked without random numbers ----
	// the felt temperatures (the exposure's): below 2 C the cold exposure grows, below -4 C it
	// harms; above 30 C the heat exposure grows, above 34 C it harms
	float coldFeel() const;
	float heatFeel() const;
	// the day's mean temperature (the season's and the weather's, without the day's swing:
	// EnvironmentState::temperatureC has it), and what the ice and the snow cover answer to: the
	// mean with a quarter (the ice) or half (the snow's thaw) of the swing, as the water and the
	// ground are slow to warm and cool, so a frozen lake does not thaw every sunny afternoon
	float dailyMeanTemperature() const { return temperatureBase; }
	float iceTemperature() const { return temperatureBase + 0.25f * (state.temperatureC - temperatureBase); }
	float meltTemperature() const { return temperatureBase + 0.5f * (state.temperatureC - temperatureBase); }
	// a unit's cold and heat exposure (0-200; over 100 it is harmed)
	float coldExposure(uint32_t id) const { auto it = exposure.find(id); return it != exposure.end() ? it->second.cold : 0.0f; }
	float heatExposure(uint32_t id) const { auto it = exposure.find(id); return it != exposure.end() ? it->second.heat : 0.0f; }
	// the shelters (villages, manors, keeps, castles, palaces, fully built) as of the last update:
	// their player's id and place; within SHELTER_RADIUS of one's own or an ally's no one freezes
	static constexpr float SHELTER_RADIUS = 45.0f;
	struct ShelterSpot { uint32_t player; Vector3 pos; };
	const std::vector<ShelterSpot>& shelterSpots() const { return shelters; }
	// whether the cold and the heat touch this blueprint (the living, not machines or the undead)
	bool feelsWeather(const GameObjBlueprint* bp) const { return kindOf(bp) == K_LIVING; }
	bool isUndead(const GameObjBlueprint* bp) const { return kindOf(bp) == K_UNDEAD; }
	// water too deep to wade at a place (the ice over it breaks below ICE_BREAKS)
	bool onDeepWater(const Vector3& p) const;
	// how deep the flood water would stand at a place with the water risen by `rise` metres (0: no
	// land that floods there)
	float floodDepthAt(const Vector3& p, float rise) const;
	// where the water's level heads now (the weather's, metres)
	float waterTarget() const;
	// the burning land's patches
	std::vector<Vector3> firePositions() const;

	// ---- the weather on burning buildings (updateBuildingFires) ----
	// The game set's fire (Mechanics\Fire.cpp) burns a building by its "Fire Strength (SI)": the
	// Structural Integrity it loses every 2.9 s (3 when lit, up to 27; it grows by 1.5 whenever the
	// building's Fire Proofing fails a roll, a house's 1 in 5, a castle's 1 in 200). Once a second:
	//  - Rain puts it out: RAIN_DOUSE * rain^1.5 off the strength a second (EnvironmentState::rain:
	//    rain 0.5 0.18/s, a thunderstorm 0.9 0.43/s, heavy rain 1.0 0.5/s): a full fire (27) on a
	//    barracks goes out in about 2.5 minutes of rain and about a minute of heavy rain (test 96:
	//    150 s and 53 s; longer while the rain sets in, and for a house, whose fire grows fastest). Its flames shrink as it does
	//    (one "Building Fire" effect fewer below 19 and 9, the clients' flames by the share left,
	//    NETCLIMSG_FIRE_SHARES), and at 0.5 it is out ("Stop Building Burning", as the peasants').
	//  - Snow on a roof (the snow cover, less what a fire on it melted) slows a fire: at full
	//    cover the strength is held to half the most (SNOW_CAP: half the harm), and the building's
	//    Fire Proofing counts SNOW_PROOFING more (the item "Snow Fire Proofing", redata's "wkbai
	//    patches\Snow and Fire.cpp"): a house's fire grows and spreads to it 4 times less often.
	//    The fire melts its roof's snow: ROOF_MELT + ROOF_MELT_HOT * its strength / 27 a second (a
	//    new fire's roof bare in about 4 minutes, a full fire's in about 1); snow falling covers
	//    it again (ROOF_COVER * the snowfall a second).
	// Lightning still sets buildings alight in a storm; the storm's rain then works against it.
	static constexpr float RAIN_DOUSE = 0.5f, SNOW_CAP = 0.5f, SNOW_PROOFING = 30.0f;
	static constexpr float ROOF_MELT = 0.003f, ROOF_MELT_HOT = 0.012f, ROOF_COVER = 0.01f;
	// a building's roof snow (0..1) and its fire's share left by the weather (1: as it burned, or
	// not burning); tests
	float roofSnow(uint32_t id) const;
	float fireShare(uint32_t id) const;

	// ---- river currents (settings.riverCurrents, with the seasons; applyCurrents) ----
	// The water's flow (BuildWaterFlow: the map's water design, else the shores' shape; its speed
	// faster in floods and rain, EnvWaterFlowFactor) acts on the units in it once a second:
	//  - the water's depth: shallow (up to 0.75 m), normal (0.75-1.5 m: deeper is no land unit's),
	//    flood (all the water and the flooded land while it is risen FLOOD_RISE or more);
	//  - its speed (the flow map's, 0-1, times EnvWaterFlowFactor): slow below FLOW_SLOW, normal
	//    below FLOW_NORMAL, fast. The maps' water flows at 0.2-0.3 where units can wade (its banks
	//    and fords; at most about 0.45 in a river's middle): slow in fair weather, normal in rain
	//    and heavy rain (x1.15, x1.3, more as the water rises), fast in the faster spots then;
	//  - CURRENT_DRAG: how fast (m/s) the water carries them along the flow; CURRENT_HARM: the
	//    share of their health it takes a second (the undead twice that; flooded land deeper than
	//    applyFloods' drowning depth drowns them as before, not on top of it). Shallow water that
	//    flows slowly or normally does nothing.
	//  - Carried, they swim (at SWIM_SHARE of their speed) towards their path's next point, or to
	//    the nearest shore when they have nowhere to go; not in shallow water (they walk on), and
	//    machines don't swim. Each second they walk a leg of 1.5 s with the current and the swim
	//    together (one NETCLIMSG_OBJECT_MOVEMENT_STARTED); out of the water they go on their way.
	//  - A waterway of the map's water design with its own "speed" (WaterDesign::Waterway, m/s):
	//    its water's speed is that, the classes slow below 0.5 m/s, normal below 1.2 m/s, fast
	//    (as flow 0.3, 0.45: designedFlow), the weather's factor on it as on the rest.
	//  - Carried and swimming, a unit plays its "Swim" animation: its model's own (the Scout's, a
	//    mod's) or one made from its walk (SwimAnim.h; the client draws it at the water's surface),
	//    else (no walk) its walk, slower; out of the water an idle one stops, its default again.
	//  - waterHardiness: the war machines (rams, bombards, trebuchets, mangonels, siege towers,
	//    carts, the Infernal Engine ...) sink where the water would carry them (normal depth, a
	//    flood: MACHINE_SINK of their health a second), dragged MACHINE_DRAG of the current's way
	//    as they go under; in shallow water only dragged that much. The huge creatures (the
	//    Behemoth, the large Elementals, the Horde Spewer) drift with the current but can't swim,
	//    and are hurt as any. The otherworldly (the Archangel Michael, Abaddon) walk the bed as
	//    ever: neither carried nor hurt by water (nor drowned in floods or through the ice,
	//    applyFloods, whether or not the currents are on).
	//  - Formations' members, boats, buildings: not carried (the members are hurt, though).
	//  - The path finding (currentsPathCost, MovementController's searches) goes round the water
	//    that harms or carries, CURRENT_PATH_COST more a tile (a straight step 100), for land
	//    units whose way comes within 8 tiles of it; the AI (AIWeather.cpp) walks its units out of
	//    harmful water to the nearest dry land.
	// With the setting off, or without the seasons, nothing of this runs.
	enum WaterDepth : uint8_t { DEPTH_NONE = 0, DEPTH_SHALLOW = 1, DEPTH_NORMAL = 2, DEPTH_FLOOD = 3 };
	static constexpr float FLOOD_RISE = 0.3f;
	static constexpr float FLOW_SLOW = 0.3f, FLOW_NORMAL = 0.45f;
	static constexpr float SWIM_SHARE = 0.5f;
	//                                               slow  normal fast
	static constexpr float CURRENT_DRAG[3][3] = { { 0.0f, 0.0f, 0.4f },     // shallow
	                                              { 0.5f, 1.0f, 1.8f },     // normal
	                                              { 0.6f, 1.2f, 2.0f } };   // flood
	static constexpr float CURRENT_HARM[3][3] = { { 0.0f, 0.0f, 0.0f },
	                                              { 0.0f, 0.005f, 0.015f }, // about 3 min, 1 min
	                                              { 0.03f, 0.03f, 0.03f } };// about 30 s
	static constexpr int CURRENT_PATH_COST[3][3] = { { 0, 0, 60 },
	                                                 { 60, 300, 800 },
	                                                 { 800, 800, 800 } };
	// a waterway's speed set by the map's maker (m/s) as the flow map's scale: 0.5 m/s 0.3 (slow
	// below), 1.2 m/s 0.45 (normal below), on from there 0.2 a m/s
	static float designedFlow(float metresPerSecond);
	// how a unit fares in water: as any (swims), a war machine (sinks, dragged a little), a huge
	// creature (drifts, can't swim), otherworldly (untouched: Michael, Abaddon)
	enum : uint8_t { WATER_ANY = 0, WATER_MACHINE = 1, WATER_HUGE = 2, WATER_UNHARMED = 3 };
	static constexpr float MACHINE_SINK = 0.15f, MACHINE_DRAG = 0.35f;
	uint8_t waterHardiness(const GameObjBlueprint* bp) const;
	// what the water does at a place now (DEPTH_NONE: no water there); tests, the AI
	struct CurrentAt { int depth = DEPTH_NONE, speed = 0; float metres = 0, flow = 0, drag = 0, harm = 0; bool water = false; Vector3 dir, shore; };
	CurrentAt currentAt(Server& server, const Vector3& p);
	// the same without working out the flow first (the AI's: none until the currents ran once)
	CurrentAt currentHere(const Vector3& p) const;
	// the path finding's extra cost a tile for the water the currents make dangerous (null: none
	// now); around: whether the way between two points comes within margin tiles of any of it
	struct PathCost {
		int w = 0, h = 0;
		std::vector<int32_t> cost;
		std::vector<int32_t> sum; // (w + 1) x (h + 1): the tiles with a cost, summed (a box's count)
		std::vector<std::pair<int, int32_t>> tiles; // (the costly tiles: rebuilt only when they change)
		bool around(const Vector3& a, const Vector3& b, int margin = 8) const;
	};
	const PathCost* currentsPathCost() const { return pathCost.cost.empty() ? nullptr : &pathCost; }
	// the flow worked out again (tests: a water design changed)
	void forgetCurrents() { currentsPrepared = false; }
	// the playable tiles of water units can stand in (tests)
	const std::vector<int>& wadeableTiles(Server& server);
	size_t swimmerCount() const { return swimmers.size(); }

	// ---- artillery breaks the ice (settings.breakingIce, with the seasons; iceStruck) ----
	// A heavy shot (ShotHoleRadius: a bombard's ball, a trebuchet's, a mangonel's, a rocket)
	// coming down on frozen water (Terrain::frozenAt: walkable ice), on the ice or on a unit
	// standing on it, breaks a hole in it that wide (Order.cpp, the missile's landing). A shot
	// into a hole freezing over again breaks the new ice as far as it reaches. The holes are the
	// terrain's (Terrain::iceHoles: its tiles open water, not frozenAt, for the path finding, the
	// heights, the boats), sent to the clients (NETCLIMSG_ICE_HOLES), drawn there, saved.
	//  - Who stands on deep water (applyFloods' deepTiles) where it opens falls in: ICE_FALL_HARM
	//    of their health at once, then ICE_WATER_HARM a second in the icy water (the undead twice
	//    that), while they swim (the Swim animation, SWIM_SHARE of their speed) to the nearest
	//    ice or shore they can walk on. War machines sink (ICE_MACHINE_SINK a second), the huge
	//    creatures can't swim out, the otherworldly walk the bed untouched. A death in a hole is
	//    the shooter's kill (UnitHistory: the hole's shooter is the victim's last hit, each
	//    second); deaths are counted as drowned (stats.iceDrowned too).
	//  - In the frost (iceTemperature below 0) a hole closes: its radius shrinks by
	//    ICE_CLOSE_RATE m a second a degree of frost (at least ICE_CLOSE_MIN, at most
	//    ICE_CLOSE_MAX: about 2 minutes for a bombard's hole at -10 C), the new ice drawn thinner
	//    out to where it was widest; under Terrain::ICE_HOLE_MIN wide it is ice again, the thin
	//    ice fading out after. Not in the frost it stays open; the ice gone (below ICE_WALKABLE),
	//    the holes are too.
	// With the setting off, without the seasons or without ice, nothing of this runs.
	static constexpr float ICE_FALL_HARM = 0.1f, ICE_WATER_HARM = 0.06f, ICE_MACHINE_SINK = 0.25f;
	static constexpr float ICE_CLOSE_RATE = 0.004f, ICE_CLOSE_MIN = 0.005f, ICE_CLOSE_MAX = 0.05f;
	static constexpr size_t ICE_HOLES_MOST = 128;
	struct IceHole { float x = 0, z = 0, radius = 0, widest = 0; uint32_t shooter = 0; float born = 0; };
	// the hole a missile of this blueprint breaks (radius, m; 0: none, not artillery)
	static float ShotHoleRadius(const std::string& missileName);
	// a missile came down at a place (Order.cpp): breaks the ice there if it is artillery
	void iceStruck(Server& server, ServerGameObject* missile, const Vector3& at);
	// a hole that wide broken at a place by that shooter (its unit's id; 0 none); false: no ice
	// there to break (or the setting off)
	bool breakIce(Server& server, const Vector3& at, float radius, uint32_t shooter);
	const std::vector<IceHole>& iceHoles() const { return holes; }
	size_t iceSwimmerCount() const { return iceSwimmers.size(); }
	// A loaded game: the ice, its holes, the tide, the currents and the path finding's cost of them
	// as they were when it was saved. They are worked out once a second (update); until the first of
	// those a loaded game had none, and a unit that looked for its way before it went another way
	// than in the game that was saved (a guest who joined by a snapshot left the lockstep). A save
	// from before the "onterrain" line: from the first update on, as before.
	void restoreOnTerrain(Server& server);
	// NETCLIMSG_FIRE_SHARES' bytes for those fires (at most 255: the id, the share of 255)
	static std::string FireSharesPacket(const std::vector<std::pair<uint32_t, uint8_t>>& shares);
	// tests: the ice's temperature held there (below -999: not)
	float forceIceTemperature = -1000.0f;

	// ---- ebb and tide (settings.tides; Tide.h, updateTides) ----
	// Once a game second while the lobby's tides are on (whatever the day and night and the
	// seasons), on a map with tidal water: the regions' shapes to the terrain (Terrain::tide, its
	// tideOffset: the water's surface and depth there), and the tidal tiles whose water crossed
	// a depth that counts looked at again by the path finding (their vertices logged:
	// Terrain::changedVertices). Then:
	//  - who stands on tidal water deeper than TIDE_DROWN_DEPTH (the undead TIDE_UNDEAD_DEPTH)
	//    takes the flood's harm (5 % of the health a second; the undead 10 %), and swims (as in
	//    the ice's holes: SWIM_SHARE of its speed, the Swim animation) to the nearest land it can
	//    stand on; machines sink, the huge can't swim, the otherworldly walk the bed;
	//  - a boat on water shallower than TIDE_BOAT_DRAFT is aground: stopped, held there until the
	//    water is back (the path finding keeps the others off such water).
	// Nothing of it runs with the tides off or on a map without open sea; the level is no state
	// (Tide.h), the swimmers and the boats aground are (saved: "tideswim", "aground").
	bool tidesOn() const { return settings.tides != 0; }
	const TideMap& tideMap() const { return tides; }
	// the tidal water's depth at a place now, or `ahead` game seconds on (metres; below -999:
	// not tidal water)
	float tidalDepthAt(const Vector3& p, float ahead = 0.0f) const;
	// whether the tide rises at a place now (the flood) or falls (the ebb)
	bool tideRising(const Vector3& p) const;
	size_t tideSwimmerCount() const { return tideSwimmers.size(); }
	size_t agroundCount() const { return aground.size(); }
	void sendTide(Server& server, NetLink* only = nullptr);
	// the tides switched off to the clients (whether or not they were told it was on)
	void sendTideOff(Server& server);
	// a paused game (a loaded save, a benchmark paused from the start: no update runs): the tide's
	// and the wind's settings to the clients once, so they draw them (no game state changes)
	void sendPending(Server& server);
	// a game that starts paused (Server::holdStart): the clients get a save game's own weather, or a
	// new one's start hour's and season's light, before the first step works out the weather; changes nothing here, draws no random number
	void sendStart(Server& server);
	struct TideStats { int drowned = 0, swimSeconds = 0, swamOut = 0, agroundSeconds = 0, agroundMost = 0, wadeSeconds = 0, tilesChanged = 0, sent = 0, sentOn = 0; float lowest = 0.0f; float sentRange = 0.0f; } tideStats;

	// the peasants' lodging at night and in winter (PeasantLodging.h)
	PeasantLodging lodging;

	// the save file's environment section (an older save's side file <save>.env.txt): the settings
	// and the state, read back as is; the lodging's units after the world is loaded
	std::string saveText() const;
	void loadText(const std::string& text);
	void afterWorldLoaded(Server& server) { lodging.afterLoad(server); }

	// the map's climate (Climate.h): worked out once when a game with the seasons starts (from
	// settings.climate, the latitude and the map's tiles), saved with the game ("climate" line);
	// classic (inactive) without, as before
	ClimateProfile climate;
	bool climateKnown = false;
	void resolveClimate(Server& server);
	// the climate of the map a server has loaded: its tiles and trees measured at a latitude, the
	// class worked out (climateSetting CLIMATE_AUTO) or the one named adjusted by them
	static ClimateProfile MapClimate(Server& server, float latitude, int climateSetting, bool warmCurrent = false);
	// a climate put in place now (the map editor's preview): its calendar on the settings, sent
	void setClimate(Server& server, const ClimateProfile& p);
	// ---- scripted weather, wind and climate (for campaign triggers to come: a unit's death, a
	// building's fall, a timer; the debug panel and the tests use the same) ----
	// The server's, deterministic (no random numbers drawn), saved ("scripted" line), sent to the
	// clients as any change. They need the seasons (the weather) or the wind on; a script's wind
	// switches the wind on if it was off.
	//  - scriptWeather: that weather (an EnvWeather) from now for `seconds` (0 or less: until
	//    released), then the climate's chain (or the classic draw) goes on from it; a front's
	//    turn and gust of the wind as if it had come by itself
	//  - scriptWind: the wind from that bearing (degrees clockwise from north; below 0: as it
	//    blows) at that speed (m/s; below 0: as the weather has it) for `seconds` (0: until
	//    released); the speed eases there as any change of weather's does
	//  - scriptRelease: the weather, the wind or both back to the climate's
	//  - scriptSetting: any EnvironmentSettings::apply name (and the debug panel's "hour",
	//    "season", "weather"); "climate", "latitude" and "warmCurrent" work the climate out again
	//  - scriptClimate: a number of the climate worked out: "pace", "windiness", "windFrom",
	//    "meanC" (a season's, 0-3, or all with season -1), "fronts", "maxC", "rainFlood",
	//    "snowmeltM", "annualRiseM", "weight:<weather key>" (Climate.cpp's keys: "heavy rain",
	//    "gale" ...; a season's or all); false: no climate (classic) or no such number
	void scriptWeather(Server& server, int weather, float seconds);
	void scriptWind(Server& server, float fromDeg, float speed, float seconds);
	void scriptRelease(Server& server, bool weather, bool wind);
	//  - scriptCloudsFromAbove: the clients draw the clouds for a camera above them too (1) or not (0),
	//    whatever their graphics setting "Clouds from above" says, for `seconds` (0 or less: until
	//    released); view -1: back to each client's own setting. For a cinematic's or a campaign's
	//    high shots (the user, 2026-12-26: "an option for scripts/events/campaigns to modify that
	//    setting temporarily"). The picture only: nothing of the game changes with it.
	void scriptCloudsFromAbove(Server& server, int view, float seconds);
	bool scriptSetting(Server& server, const std::string& name, float value);
	bool scriptClimate(Server& server, const std::string& field, int season, float value);
	bool weatherScripted(float now) const { return scriptWeatherUntil > now; }
	// when the spell of weather now ends (game time; the tests' log of spells)
	float weatherEndsAt() const { return weatherEnds; }
	int weatherNext() const { return nextWeather; } // (the weather after it, -1 not drawn yet)
	bool windScripted(float now) const { return scriptWindUntil > now; }
	// the wind's climate now (the prevailing way this season, the windiness, a front's turn and
	// gusts easing out, a script's wind): what updateWind passes WindTarget (tests)
	WindClimate windClimate(float now) const;

	// the farmland the annual flood covered (river oasis): its harvest x1.25 for a year after
	// ("the black land"); 1 elsewhere and without a climate
	float harvestFactor(const Vector3& pos) const;
	static constexpr float FERTILE_HARVEST = 1.25f;
	void reset() { *this = ServerEnvironment(); }

	// for the tests: what happened ("AITEST environment" lines)
	struct Stats { int carriedSeconds = 0, carriedMost = 0, sweptAway = 0, rainedOut = 0, firesShrunk = 0, frozen = 0, thirst = 0, drowned = 0, lightningUnits = 0, lightningBuildings = 0, lightningGround = 0, lightningTrees = 0, floodedBuildings = 0; float floodDamage = 0;
		size_t floodTiles = 0, floodedTiles = 0; int onIceMost = 0, onIceSeconds = 0, fallowHarvests = 0, fertileHarvests = 0, fertileTiles = 0;
		int wildfires = 0, fireCells = 0, fireCellsMost = 0, fireDeaths = 0, buildingsFired = 0, fromMissiles = 0, fromBuildings = 0, spontaneous = 0, fromLightning = 0;
		int iceHolesBroken = 0, iceFallen = 0, iceDrowned = 0, iceSwamOut = 0, iceSwimSeconds = 0;
		// the deaths by player id: 0 frozen, 1 thirst, 2 drowned (floods and the ice), 3 fire, 4 lightning
		std::map<uint32_t, std::array<int, 5>> deathsBy; } stats;
	// what happens: frozen units, strikes (for the tests' census)
	bool trace = false;
	// tests ("environmentForce": { "weather": <EnvWeather>, "waterRise": <m> }): that weather
	// always, the water's level heading there; -1 / a NaN: none
	int forceWeather = -1;
	// tests (the weather log's "before"): a climate's weather as before its dynamics (the classic
	// draw on its weights, no chain, no pace, the kind of precipitation as drawn, the wind classic)
	bool legacyWeather = false;
	float forceWaterRise = -1000.0f;
	bool forceWaterRiseNow = false; // (the forced level at once, not risen to)
	float forceSnowCover = -1.0f, forceIce = -1.0f; // test runs: held (below 0: not)
	// tests ("environmentForce": { "fireAt": [x, z, after s] }): a flaming missile comes down there
	// once that many seconds in (the screenshots' fire)
	float forceFireX = -1, forceFireZ = -1, forceFireAt = -1;
	// tests ("environmentForce": { "lightningAt": [x, z, after s] }): a bolt strikes the building
	// nearest there once that many seconds in (the screenshot of a building struck)
	float forceLightningX = -1, forceLightningZ = -1, forceLightningAt = -1;
	// (the tests: one storm's strike where it falls, as a storm draws it)
	void testStrike(Server& server) { strikeLightning(server); }
	size_t charredCount() const { return charred.size(); }
	// the debug panel (F9, NETSRVMSG_ENVIRONMENT_DEBUG): a setting (EnvironmentSettings::apply's
	// names), or "hour" (0-24: the clock jumps there), "season" (0-4, spring 0: the year jumps
	// there), "weather" (an EnvWeather held from now on, -1: chosen again as usual); the clients
	// are told at once
	void debugSet(Server& server, const std::string& name, float value);
	// the F2 debugger's test tools at a place on the map (the ambience's tests): "fire" (a small
	// wildfire: a patch and a ring round it), "bigFire" (a wide front, a few dozen metres),
	// "lightning" (a strike on the ground there: its flash and thunder, nothing hit). Whatever
	// the weather: no fire risk asked, though the land must burn (no fire on water, rock, sand)
	void debugAt(Server& server, const std::string& name, const Vector3& at);
	// a new game's clock put at the start hour and season, whatever the map's game time: once,
	// by the first update or by a debug jump of the clock before it
	void startClock(float now);

	float fogWeather() const; // the fog weather's target strength this spell (the kinds of fog)
	// the weather at a place, for the chronicle's words: the map's, or fog where a local one lies
	// in dry weather
	int weatherAt(Server& server, const Vector3& at) const;
private:
	// the tide: its map (worked out at the first update), the tidal tiles (playable index, the
	// map's water level, the bed's lowest corner, the depth class last told the path finding:
	// 1 too shallow for boats, 2 too deep to wade), the swimmers and the boats aground (by id)
	TideMap tides;
	bool tidesPrepared = false, tideSent = false;
	float nextTideUpdate = -1.0f;
	float tideAt = -1.0f; // the time the terrain's tide is of (saved)
	struct TidalTile { int tile; float level, bed; uint8_t cls; };
	std::vector<TidalTile> tidalTiles;
	std::set<uint32_t> tideSwimmers, aground;
	void prepareTides(Server& server);
	void updateTides(Server& server);
	float nextUpdate = -1.0f;
	float nextWindUpdate = -1.0f; // (saved on the "wind" line; below 0: not started)
	bool windSent = false; // the clients were sent the wind on (not saved: a loaded game sends it again)
	bool environmentSent = false; // sendPending sent the environment once (a game paused from its start)
	void updateWind(Server& server);
	float weatherEnds = 0.0f, nextLightning = 0.0f;
	// the climate's weather after this spell, drawn when the spell began (a ClimateChainState; -1: none
	// yet, drawn when this one ends, as the classic weather is). The clients are sent it, for the high
	// veils that come ahead of rain (the user, 2026-12-30: "that's ok"). Saved ("nextweather").
	int nextWeather = -1;
	// the season it was drawn for (saved with it): when the season turns before the spell ends, it is
	// drawn again from the new season's chain, or a season's first spell would still be the old season's
	// (the monsoon's wet season began dry, 2026-12-31)
	int nextWeatherSeason = -1;
	// the climate's weights and chain for a season (the lobby's weather types, the severity, the kinds
	// of fog); returns the weights' sum
	float climateChain(int season, float weights[WEATHER_COUNT], float P[WEATHER_COUNT][WEATHER_COUNT]) const;
	int resolvedYear = -1;
	// the climate's weights for a season (classic: the game's own table)
	const float* weightsFor(int season) const;
	// the snow the last winter left (its deepest cover, 0-1; saved): the spring's melt flood
	float winterSnow = 0.0f;
	// per playable tile (row order) the game time the annual flood's fertility lasts until (empty
	// without one; saved: "fertile" line)
	std::vector<float> fertileUntil;
	int resolvedSeverity[4] = { 1, 1, 1, 1 };
	float temperatureTarget = 12.0f;
	// the day's mean, eased towards temperatureTarget (saved: "temperature"); a save from before
	// it had none: worked out again from its temperature at the first update (baseKnown false)
	float temperatureBase = 12.0f;
	bool baseKnown = true;
	// how far the heatwave's warm nights have come (0-1, eased; saved on the "temperature" line)
	float heatNights = 0.0f;
	bool started = false;
	// startClock done (not saved: a saved game has started)
	bool clockStarted = false;
	bool snapTemperature = false; // the debug panel's jump: the temperature at its target at once
	bool skySent = false; // (without day and night and the seasons: the clients sent the sky)
	// each unit's cold and heat exposure (by id: in order, saved)
	struct Exposure { float cold = 0.0f, heat = 0.0f; };
	std::map<uint32_t, Exposure> exposure;
	// the land tiles near water that can flood: playable tile index, the water's level, the ground's
	// (scale: the share of the rise it takes, FloodRiseScale)
	struct FloodTile { int tile; float water, ground, scale; };
	std::vector<FloodTile> floodTiles;
	// the water too deep to wade (MovementController::isTerrainBlocked): who is on it when the
	// ice breaks goes under
	std::vector<int> deepTiles;
	// the same as a grid (playable tiles, row order), and each tile's index in floodTiles (-1: none)
	int gridW = 0, gridH = 0;
	std::vector<uint8_t> deepGrid;
	std::vector<int> floodIndex;
	// each playable tile's share of the rise (FloodRiseScale: none at the open sea), empty before prepareFloods
	std::vector<float> riseScale;
	std::vector<ShelterSpot> shelters; // (saved, "shelter" lines: the AI reads it between the updates)
	void countDeath(ServerGameObject* unit, int cause);
	bool floodPrepared = false;
	int simTraceCountdown = 0;
	// blueprints by kind, worked out once
	mutable std::map<const GameObjBlueprint*, uint8_t> kinds;
	// K_UNDEAD: the Undead Legion, the Risen Undead Legion, the Gibbering Horde: no cold or heat,
	// but mud slows them to a crawl and water takes them sooner
	enum Kind : uint8_t { K_OTHER = 0, K_SHELTER = 1, K_LIVING = 2, K_MACHINE = 3, K_FOUNDATION = 4, K_UNDEAD = 5 };
	uint8_t kindOf(const GameObjBlueprint* bp) const;

	// the burning land: each patch a "Burning Object" (the Firestorm's flames and sound), spreading
	// over dry ground, hurting who is in it, setting buildings alight
	// gen: steps from where the fire started (it spreads no further than about 12 * the risk);
	// burnt: the tiles that burned (they don't burn again until the heat is over)
	// trees: how long it burns at least for the trees it lit (0: none), harming and passing from tree
	// to tree when the grass is out, as their flames last (the clients', 90 s)
	struct Wildfire { Vector3 pos; float born = 0, life = 0; SrvGORef visual; int gen = 0; float trees = 0; };
	static constexpr size_t MAX_FIRE_PATCHES = 100;
	std::vector<Wildfire> fires;
	std::set<int> burnt;
	// the trees and bushes a fire burned (by id; for good, saved): the client draws them charred,
	// bare of leaves; charredSent: how many the clients were last sent
	std::set<uint32_t> charred;
	std::vector<uint32_t> charredOrder; // the same, in the order they burned
	size_t charredSent = 0;
	// how many of charredOrder came with a saved game (sent as burned before, not burning now)
	size_t charredOld = 0;
	void sendCharred(Server& server, NetLink* only);
	// the shelters' sleepers (NETCLIMSG_SHELTERED), when they changed since the last sent (only:
	// all of them to that client)
	void sendSheltered(Server& server, NetLink* only);
	std::map<uint32_t, uint16_t> shelteredSent;
	uint8_t shelteredWhySent = 0;
	// the burning and snowed-on buildings (by id; saved, "roof" lines): the strength their fire
	// had at most while the weather was on it (0: not burning), the share of the snow cover a fire
	// melted off the roof, the share left this update (not saved: the next update's)
	struct Roof { float peak = 0.0f, melt = 0.0f, share = 1.0f; };
	std::map<uint32_t, Roof> roofs;
	bool snowProofed = false; // (some building's "Snow Fire Proofing" may be set; saved)
	std::vector<std::pair<uint32_t, uint8_t>> sharesSent; // what the clients were last sent
	void updateBuildingFires(Server& server);
	// the river currents: the flow per playable tile (worked out once: the direction, its speed
	// 0-255, the water's depth in 2 cm, the way to the nearest shore; on flooded land the nearest
	// water's flow and the way away from it), the tiles of water units can stand in, and the units
	// being carried (by id; saved, "swim" lines: on their path or not, its point they make for,
	// the leg they walk)
	struct FlowCell { int8_t dx = 0, dz = 0, sx = 0, sz = 0; uint8_t speed = 0, depth = 0, designed = 0; bool water = false; }; // (designed: 0.1 m/s)
	PathCost pathCost;
	void buildPathCost(float now);
	float pathCostAt = -1.0f; // when it was last looked at (saved: whether the tide rose then)
	// the terrain frozen or thawed by the state's ice
	void iceToTerrain(Server& server);
	// what the tide is at that time, on the terrain, and each tidal tile's depth class by it
	void tideToTerrain(Server& server, float now, bool logChanges);
	// the "onterrain" line: what of the lazily worked out was there when the game was saved
	struct Restore { bool there = false, floods = false, currents = false; float tideAt = -1.0f; } restore;
	mutable std::map<const GameObjBlueprint*, uint8_t> hardiness;
	std::vector<FlowCell> flowGrid;
	std::vector<int> currentTiles;
	bool currentsPrepared = false;
	struct Swimmer { bool pathing = false; Vector3 node, leg; };
	std::map<uint32_t, Swimmer> swimmers;
	void prepareCurrents(Server& server);
	void applyCurrents(Server& server);
	// the holes in the ice (saved, "icehole" lines), the units in them swimming (by id; saved,
	// "iceswim" lines), whether the terrain has them (not after a load until the next update)
	// and whether the clients do
	std::vector<IceHole> holes;
	std::set<uint32_t> iceSwimmers;
	bool holesOnTerrain = true, holesSent = true;
	void updateIceHoles(Server& server);
	void holesToTerrain(Server& server);
	void sendIceHoles(Server& server, NetLink* only);
	// the units in the holes' open water (all holes, or the one at index `only`): fallen in now
	// (the harm of the fall) or for a second already; each swims out, or sinks
	void iceHoleUnits(Server& server, int only, bool fell);
	CurrentAt currentAtTile(int ti) const;
	void sendFireShares(Server& server, NetLink* only);
	int charTrees(Server& server, const Vector3& at); // (how many caught)
	void updateFires(Server& server);
	bool igniteAt(Server& server, const Vector3& pos, float life, int gen = 0);
	float fuelAt(Server& server, const Vector3& pos);
	void pickWeather(Server& server, float now);
	// with a climate: the next weather from the chain (Climate.h ClimateWeatherChain), its kind of
	// precipitation by the temperature, the spell's length by the climate's pace
	void pickClimateWeather(Server& server, float now);
	// a season's weight of a weather (with a climate: of its chain state, snow with the rain ...)
	float seasonWeight(int season, int weather) const;
	// a change of weather's front: the wind turned and gusting from now, easing out (fronts: the
	// kick, saved "front" line)
	void frontFor(int before, int after, float now);
	// the kinds of fog (FogKinds.h), once a second with the setting on: the fog weather's strength
	// this spell, the local fogs' strengths eased towards the hour's, the wind's and the weather's.
	// Its random numbers are drawn only with the setting on. Saved: "fogkinds" line
	void updateFogKinds(Server& server, const SunState& sun, float dt);
	float fogSpellEnds = -1.0f, fogSpellDraw[4] = {}; // the spell the numbers are for (weatherEnds), and they
	int fogMorningDay = -1000000; // the day (turning at 18 h) the morning's number is for
	float fogMorningDraw = 0.0f;
	bool snapFog = false; // the debug panel's jump: the local fogs at their targets at once
	float frontAt = -1.0f, frontVeer = 0.0f, frontGust = 1.0f, frontGusty = 1.0f;
	// the spell's wind direction from the climate's wind rose (degrees it comes from; below 0 none yet)
	float spellFrom = -1.0f;
	// the air mass the wind brings: degrees C on the temperature (a winter easterly's cold), eased
	float airMassOffset() const;
	// the scripts' weather and wind (below 0: none; 1e30: until released)
	int scriptWeatherKind = -1;
	float scriptWeatherUntil = -1.0f, scriptWindFrom = -1.0f, scriptWindSpeed = -1.0f, scriptWindUntil = -1.0f;
	int scriptCloudsAbove = -1; // (scriptCloudsFromAbove: -1 the clients' own setting, 0 off, 1 on)
	float scriptCloudsAboveUntil = -1.0f;
	// a thunderstorm's strike (near: the building nearest that spot, the tests' hook)
	void strikeLightning(Server& server, const Vector3* near = nullptr);
	void applyExposure(Server& server);
	void applyFloods(Server& server);
	void prepareFloods(Server& server);
	void damage(Server& server, ServerGameObject* obj, float fraction, const char* cause = nullptr);
};
