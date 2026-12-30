// wkbai - day and night, seasons and weather (wkbai's own; off by default)
// Licensed under the GNU General Public License 3
//
// The server simulates the clock, the temperature and the weather (ServerEnvironment.cpp) and
// sends the state to its clients once a game second (NETCLIMSG_ENVIRONMENT). Everything here is
// shared by both: the settings, the state, the sun worked out from the clock, the temperature
// scales, and the night sight (both sides shorten sight ranges by the same rule, so the client's
// fog of war matches what the server's units see).

#pragma once

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>
#include "util/vecmat.h"

struct NetPacketWriter;
struct BinaryReader;
struct CommonGameState;
struct Terrain;

inline int WeatherTypeBit(int w); // (below: the lobby's custom bit of a weather)

// The skirmish settings ("dayNight", "dayLength", ... QuickSkirmishMenu::setSetting)
struct EnvironmentSettings {
	bool dayNight = false;
	int dayLengthMin = 20;     // a whole day and night, in game minutes
	int startHour = 8;         // the game starts at this hour
	bool seasons = false;
	int seasonLengthMin = 30;  // one season, in game minutes (never shorter than a day with dayNight)
	int startSeason = 0;       // 0 spring, 1 summer, 2 autumn, 3 winter
	int tempScale = 0;         // the HUD's: 0 Celsius, 1 Fahrenheit, 2 Kelvin
	// each season's weather: 0 gentle, 1 normal, 2 harsh, 3 random (chosen anew every year)
	int severity[4] = { 3, 3, 3, 3 };
	// the debug panel's (F9) moves of the clock: added to the day's fraction (startHour's) and to
	// the year's (startSeason's), so the time of day and the season jump there and go on from it
	float dayShift = 0.0f, yearShift = 0.0f;
	// the sky without the seasons' weather (the game settings "cloudWeather": 0 by the cloud
	// cover, 1-10 an EnvWeather + 1; "cloudCover" in percent); the clients draw it
	int skyWeather = 0, skyCover = 45;
	// the seasons' weather's cloud cover ("weatherCover", the debug panel's, F9): below 0 random
	// for each spell of weather around its kind's own (the clients draw it; WeatherCoverFor),
	// 0-100 that cover in percent whatever the weather
	int weatherCover = -1;
	// how uneven that cover is ("weatherBanks", the debug panel's): below 0 random for each spell
	// (WeatherBanksFor), 0-200 that strength in percent of the plain one
	int weatherBanks = -1;
	// the low clouds' base ("weatherBase", the debug panel's): below 0 by the air (CloudBaseFor),
	// else held at that height (world units, 100-400); and their growth ("weatherGrowth"): below 0 by
	// the day's heating (CloudGrowthFor), else held at that share of their weather's thickness (25-200 %)
	int weatherBase = -1, weatherGrowth = -1;
	// the high veils ahead of the next weather ("weatherVeils", the debug panel's): below 0 by the
	// weather to come (WeatherVeilsFor, over the spell's last minutes), else held at that share (0-100 %:
	// cirrus up to 50, then the middle sheet closing and lowering)
	int weatherVeils = -1;
	// how often the seasons' weather changes ("weatherStability"): 0 frequent (1-4 min between
	// changes), 1 normal (3-10 min), 2 seldom (8-20 min), 3 random (the default: as before, 10-35%
	// of a season, from 45 s to 10 min), 4 custom: between weatherMinChange and weatherMaxChange
	// minutes, and only the weathers in weatherTypes (bit n: EnvWeather n) as far as the season
	// has them (none of them in a season: clear then)
	int weatherStability = 3;
	int weatherMinChange = 3, weatherMaxChange = 10;
	int weatherTypes = 1023;
	// the moon's phase ("moonPhase"): 0 natural (a 29.53-day month over the game's days, from
	// moonStart, the moon's phase on the first day of startSeason in the year 1000), 1-8 fixed:
	// new, waxing crescent, first quarter, waxing gibbous, full, waning gibbous, third quarter,
	// waning crescent; moonStart 0..1 (0 new, 0.5 full), saved with the game ("moonStart";
	// "moonDay": the same in whole days of the month, 0-29, for the menu's integer settings and
	// tests); below 0 not chosen yet: the year 1000's for startSeason (HistoricMoonAge)
	int moonPhase = 0;
	float moonStart = -1.0f;
	// the map's latitude in degrees ("latitude"; north positive, south negative, -75..75): the
	// sun's path (how high it stands at noon, where it rises and sets) and the day's length by
	// the season. 47 (central Europe) where a map sets none, as before; the map editor's default
	// for a map is Britain's (MapLatitudeBritain). South of the equator the game's seasons stay
	// the same (summer the long days), the sun at noon in the north.
	float latitude = 47.0f;
	// a latitude applied by name (the lobby's chosen, map.json's, a save's): an original map's own
	// from the table (MapFolder::ResolveMapEnvironment) only where none was. Not in the text.
	bool latitudeChosen = false;
	// the map's climate (Climate.h, "climate"): -1 the map's (the lobby's default: map.json's, or
	// the original maps' table, else classic; resolved before the game starts), 0 classic (the
	// game's own seasons and weather, as before: the default here, so a save or recording without
	// it plays as it did), 1-9 and 11 a class adjusted by the map's tiles (11 maritime subarctic), 10 worked out from the
	// latitude and the tiles. The server works it out when the game starts (ServerEnvironment::
	// climate, saved in env.txt)
	int climate = 0;
	// map.json's "warmCurrent" ("warmCurrent"): a warm sea current off the map's coast (the Gulf
	// Stream's) for the climate worked out (Climate.h ClimateInputs::warmCurrent). In the text only on
	bool warmCurrent = false;
	// the climate worked out (the server's; sent to the clients, not in text()): its class (0
	// classic: the even year, the old code), the seasons' shares of the year and the year fraction
	// spring starts at (Climate.h ClimateSeasonAt)
	int climateClass = 0;
	float seasonShare[4] = { 0.25f, 0.25f, 0.25f, 0.25f };
	float seasonAnchor = 0.0f;
	bool unevenSeasons() const { return climateClass != 0; }
	// the peasants' lodging (PeasantLodging.h): "peasantsSleep" (with day and night) the peasants
	// go into their own houses, villages, manors and castles at dusk and back to work at dawn;
	// "farmersWinter" (with the seasons) the farmers go in at winter's first dusk and stay until
	// spring's first dawn. Off here (a save or recording without them: as before); the lobby's
	// default is on
	bool peasantsSleep = false, farmersWinter = false;
	// river currents ("riverCurrents", with the seasons; ServerEnvironment.h): the water's flow
	// drags the units in it, hurts them in deep or fast water and floods, and they swim to the
	// shore. A game setting, the host's, the server's alone: the same for every player whatever
	// their graphics. Off here (a save or recording without it: as before); the lobby's default
	// is on
	bool riverCurrents = false;
	// artillery breaks the ice ("breakingIce", with the seasons; ServerEnvironment.h, iceStruck):
	// a bombard's, trebuchet's, mangonel's or rocket's shot coming down on frozen water opens a
	// hole in it; who stands there falls in, swims out or drowns; the hole freezes over again in
	// the frost. Off here (a save or recording without it: as before); the lobby's default is on
	bool breakingIce = false;
	// the kinds of fog ("fogKinds", with the seasons; FogKinds.h): the fog weather by season and
	// climate from mist to dense fog, morning fog in the valleys, sea fog on the coasts, cloud on
	// the hilltops. A game setting, the host's. Off by default here and in the lobby (the user,
	// 2026-12-28): the one fog weather, as it was
	bool fogKinds = false;
	// with it, a fog held at a strength in percent (map.json's environment.fog, the scripts, the F9
	// panel), -1 as the weather has it: "fogStrength" the fog weather's, "fogMorning", "fogSea",
	// "fogHills" the local ones' (whatever the hour and the wind; where the map has a place for them)
	int fogStrength = -1, fogMorning = -1, fogSea = -1, fogHills = -1;
	bool kindsOfFog() const { return seasons && fogKinds; }
	// the wind (Wind.h): "wind" 0 off (the fixed look from before, no effect on the game), 1 on;
	// "windFrom" 0 random by windSeed (mostly westerly), 1-8 from the north, north-east, ... north-
	// west; "windStrength" 0 by the weather, 1-5 calm, light, breeze, strong, gale; "windVeers" its
	// direction turns slowly; "windEffects" it acts on the game (wildfires, wind chill);
	// "windSeed" 1-16777215 (chosen when the game starts, QuickSkirmishMenu; 0 not chosen yet)
	int wind = 0, windFrom = 0, windStrength = 0, windSeed = 0;
	bool windVeers = true, windEffects = true;
	// ebb and tide (Tide.h): "tides" 0 off (the sea stands at the map's level, as before), 1 on;
	// "tideRange" an open coast's spring range in metres (below 0: TIDE_OPEN_RANGE, the map's
	// own from map.json's environment.tides), "tideLag" the time of high water (0-1 of a half
	// day); "tideRange0"-"tideRange7", "tideLag0"-"tideLag7" a sea region's (below 0: as the map's)
	int tides = 0;
	float tideRange = -1.0f, tideLag = 0.0f;
	float tideRegionRange[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
	float tideRegionLag[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
	// the phase at a game time, 0..1 (0 new, 0.25 first quarter, 0.5 full, 0.75 third quarter)
	float moonAge(float time) const;
	// the time between changes in seconds (lo, hi); false: random, the season's length has it
	bool changeRange(float& lo, float& hi) const;
	bool weatherAllowed(int w) const { return weatherStability != 4 || ((weatherTypes >> WeatherTypeBit(w)) & 1) != 0; }
	bool active() const { return dayNight || seasons; }
	float dayLengthS() const { return dayLengthMin * 60.0f; }
	// the seasons since the game began (with the shift), as a count: its floor + startSeason is
	// the season, counted on over the years
	float seasonsElapsed(float time) const { return time / seasonLengthS() + yearShift * 4.0f; }
	// with a climate (unevenSeasons): the year fraction the start season begins at (startSeason *
	// 0.25 without), the season at a year fraction and how far into it
	float startSeasonFraction() const;
	int seasonAt(float yearFraction, float* into = nullptr) const;
	// a season never shorter than one day while days pass
	float seasonLengthS() const;
	// "name=value" lines, as Server::aiSettingsText (recordings); read by apply
	std::string text() const;
	bool apply(const std::string& name, float value);
};

enum EnvWeather : uint8_t {
	WEATHER_CLEAR, WEATHER_CLOUDY, WEATHER_RAIN, WEATHER_HEAVY_RAIN, WEATHER_THUNDERSTORM, WEATHER_FOG,
	WEATHER_SNOW, WEATHER_BLIZZARD, WEATHER_HEATWAVE, WEATHER_DROUGHT,
	// the climates' own (Climate.h; classic never picks them): showers with sunny intervals, sleet
	// (rain and snow together, near 0 C), a gale (a dry storm of wind)
	WEATHER_SHOWERS, WEATHER_SLEET, WEATHER_GALE,
	WEATHER_COUNT
};
// the game's own ten (the lobby's custom weathers, its sky, the clouds' presets)
constexpr int WEATHER_CLASSIC_COUNT = 10;
// a climate weather's nearest of the ten (the lobby's custom bits): showers
// rain, sleet snow, a gale cloudy; the ten themselves
inline int WeatherLookAlike(int w)
{
	return w == WEATHER_SHOWERS ? WEATHER_RAIN : w == WEATHER_SLEET ? WEATHER_SNOW : w == WEATHER_GALE ? WEATHER_CLOUDY : w;
}
// the lobby's custom bit a weather counts under (a gale: the thunderstorm's)
inline int WeatherTypeBit(int w) { return w == WEATHER_GALE ? WEATHER_THUNDERSTORM : WeatherLookAlike(w); }
const char* WeatherName(int weather);
// a spell of weather's cloud cover (0-1), random around its kind's within the kind's range (a
// cloudy day from a few broken clouds to nearly overcast), the same on every client: from the
// spell's seed (its end time, as the server sends it); centre: the middle of the kind's range
float WeatherCoverFor(int weather, float spellSeed, float* centre = nullptr);
// how uneven the spell's cloud cover is (the clouds' banks and gaps, CloudCover): 1 the plain
// strength, below it more even, above it stronger banks; by the kind of weather (showers and gales
// broken, a cloudy day anything from even to banked) and random per spell, from the same seed
float WeatherBanksFor(int weather, float spellSeed);
// The high cloud that comes ahead of a weather (the clouds' look only): 1 before rain, snow and their
// heavy kinds (a warm front's course: cirrus thickening, then a grey middle sheet that closes and
// lowers), 0.5 before a gale or a thunderstorm (the cirrus alone), 0 before the rest; none while
// `now` is itself a weather of low cloud. And the game seconds before the change they take.
float WeatherVeilsFor(int next, int now);
constexpr float WEATHER_VEILS_LEAD_S = 150.0f;
// The low clouds' base over the ground from the air: where rising air has cooled to its dew point (the
// lifting condensation level, 125 m a degree between temperature and dew point). meanC and humidity
// (relative, 0-1) give the day's dew point, temperatureC the air's now: low on a damp morning,
// rising as the day warms. In world units, a cloudy day's usual base (230) for a usual 760 m.
float CloudBaseFor(float temperatureC, float meanC, float humidity);
// How tall the heaps have grown by the day's heating, against their weather's thickness: about 0.65
// before dawn, 1.35 in the mid-afternoon (DiurnalShape, DiurnalAmplitude: more in summer, less under cloud)
float CloudGrowthFor(float hour, float sunrise, float amplitude);
const char* SeasonName(int season);
const char* WeatherStabilityName(int stability);
const char* MoonPhaseName(int setting); // EnvironmentSettings::moonPhase's (0 "Natural")
// the moon's phase (0 new, 0.5 full) at midnight starting the first day of a season (0 spring ..
// 3 winter, from its equinox or solstice) in the year 1000: the natural moon's start
float HistoricMoonAge(int season);
// the lit part of the moon's disc (0 new .. 1 full) at a phase (moonAge)
float MoonLitFraction(float age);

// What the server simulates; the clients get it every game second
// How fast the water flows against its usual (the drawn rivers' speed, EnvironmentView::flow, and
// the river currents', ServerEnvironment): faster as the water rises (floods) and in rain,
// slower in a drought; 0.4 to 2
float EnvWaterFlowFactor(float waterRise, float rain);

struct EnvironmentState {
	float time = 0.0f;          // the game time it is for
	float dayFraction = 0.0f;   // 0 midnight, 0.5 noon
	float yearFraction = 0.0f;  // 0..1 over the four seasons, 0: the start of spring
	int season = 0;
	int severity = 1;           // the current season's (random resolved)
	int weather = WEATHER_CLEAR;
	float temperatureC = 12.0f;
	float cloudCover = 0.0f, rain = 0.0f, snowfall = 0.0f, fog = 0.0f; // 0..1, as they are drawn
	float wetness = 0.0f;       // the ground: 0 dry, 1 soaked
	float snowCover = 0.0f;     // 0 none, 1 deep
	float ice = 0.0f;           // the rivers' and lakes' ice, 0 open, 1 frozen over
	float waterRise = 0.0f;     // metres above (flood) or below (drought) the water's normal level
	float sightFactor = 1.0f;   // the sight ranges away from light (night, fog, rain)
	float speedFactor = 1.0f;   // the ground's: wet, snowy
	uint32_t lightningCount = 0; // strikes so far (the client flashes for each new one)
	Vector3 lightningPos;       // the last strike
	// the kinds of fog (FogKinds.h; only with EnvironmentSettings::fogKinds, else all as here):
	// each local fog's strength (0-1), the sea fog's reach inland (m), the height the cloud on the
	// hills starts at, the fog weather's depth (its scale height, m) and the sight's factor without
	// any fog, not in steps (the night, rain, snow), which FogToSight cuts by the place's fog
	bool fogKinds = false;
	float morningFog = 0.0f, seaFog = 0.0f, seaReach = 0.0f, hillFog = 0.0f, cloudBase = 0.0f;
	float fogDepth = 90.0f, sightClear = 1.0f;
	void writeFogKinds(NetPacketWriter& w, const EnvironmentSettings& s) const;
	void readFogKinds(BinaryReader& r, EnvironmentSettings& s);
	void clearFogKinds();
	void write(NetPacketWriter& w) const;
	void read(BinaryReader& r);
};

// The ice (EnvironmentState::ice): land units walk over the frozen rivers and lakes from
// ICE_WALKABLE (boats are held fast); below it nobody sets out on it, and below ICE_BREAKS the
// ones still out on deep water go through it and drown
constexpr float ICE_WALKABLE = 0.85f, ICE_BREAKS = 0.5f;

// The sea's ice: the rivers and lakes freeze over whole, the open sea only from its coasts out, as
// far as the winter is hard (a gentle one: none; a normal one: about 6 tiles; a harsh one: about
// 16), growing with the ice. Never the whole sea; its edge follows the coast (each tile's
// distance to the nearest land), wandering by SeaIceEdge, so it is no straight line. The
// terrain shader draws the same edge (SeaIceEdge there), the path finding holds boats in it.
float SeaIceReach(int severity, float ice);           // tiles from the coast
float SeaIceEdge(float wx, float wz, float reach);    // the edge's wander at a world position, tiles
// per tile of a terrain (row order, width x height): each water tile's distance to the nearest
// land in quarter tiles (land 0, at most 255)
std::vector<uint8_t> BuildCoastDistance(const Terrain* t);
// the terrain's open sea and coast distances (Terrain::seaTiles, coastTiles), once
void PrepareSeaIce(Terrain* t);
// The open sea (BuildWaterFlow's: wide water reaching the edge) kept only where it is a sea: some
// of its water at least 8 tiles from any shore, and along a good stretch of the edge (at least 40
// tiles and an eighth of it); a river, however wide, crosses the edge only over its width (the
// Great River had counted as a sea: blue in a flood, the play test of 2026-11-12). sea: per tile,
// nonzero in the open sea (BuildWaterFlow's), cleared in the pieces that are rivers; coast:
// BuildCoastDistance's
void KeepOpenSea(const Terrain* t, std::vector<uint8_t>& sea, const std::vector<uint8_t>& coast);
// the open sea of a terrain as kept (per tile 1 sea, 0 not)
std::vector<uint8_t> OpenSeaTiles(Terrain* t);

// The land that floods (the server's floods and the client's picture of them, the same tiles):
// spread out from the shores, tile by tile (4 neighbours), up to 10 tiles from the water, over
// the land less than 4 m above the water it spreads from and not more than 1.5 m below it (so not
// down the cliff below a lake that ends in a waterfall); a tile reached from several waters takes
// the highest. Playable tile coordinates, the water's level, the ground at the tile's middle and
// at its lowest corner; in row order.
// The most a flood rises over a water's normal level (ServerEnvironment::waterTarget holds it
// there): the land it floods lies up to that over the water (FindFloodLand), the drawn flood's banks
// and rings reach that high. They had stopped at 2 m, heavy spring rain had risen 3 m and more, the
// water past the last ring standing in tile blocks (the user's flood play test of 17.9, 2026-12-03)
constexpr float FLOOD_MAX_RISE = 4.0f;
struct FloodLand { int x, z; float water, ground, low, riseScale; }; // (riseScale: FloodRiseScale, the share of the rise it takes)
std::vector<FloodLand> FindFloodLand(const Terrain* t);
// Per tile of the terrain (its edges included): water a flood raises (1). Never the open sea
// (OpenSeaTiles). Without designed waterways, all other water. With them, the water along them,
// and all of a lake one runs through (a lake the river ran through had stayed at its level
// beside the risen flood, staircases along its shores, the user's flood play test of 17.9,
// 2026-12-02); a pond not at all.
std::vector<uint8_t> FloodRisingWater(const Terrain* t);
// Per tile of the terrain (its edges included): the share of a flood's rise the water there takes,
// 0 to 1. Toward the open sea, which never rises, the rise runs out: 0 at the sea, the whole of it
// 16 tiles away or 4 m over the sea's level. A river's flood had spread over the sandbanks of its
// mouth at its risen level, metres over the sea beside them (the user's flood play test of 17.9,
// 2026-12-03: "Even flooded I see the ground of the blending area between sea and river").
std::vector<float> FloodRiseScale(const Terrain* t);
// when Environment.cpp was built (MapDataCache.h: the cached water maps' code)
const char* EnvironmentBuildTime();

// The sun worked out from the clock: towards it, how strong, its colour, the sky's
struct SunState {
	Vector3 direction{ 0.5f, 1.0f, 0.3f }; // towards the sun (or the moon at night), unit
	float elevation = 0.8f;   // sine of the sun's height over the horizon
	float daylight = 1.0f;    // 0 night .. 1 full day
	float colour[3] = { 1, 1, 1 }, ambient[3] = { 1, 1, 1 }; // multipliers of the map's own
	float moon = 0.0f;
	float moonAge = 0.5f;     // its phase (0 new, 0.5 full)
	float moonLit = 1.0f;     // the lit part of its disc (MoonLitFraction)
	float moonLight = 1.0f;   // its direct light: lit part times how far it is up (0 set)
	// the sky light's brightness on the scene (SkyAmbient) against the day's: 1 by day, at night
	// by the moon (0.36 moonless .. 0.92 a full moon high up)
	float skyLightScale = 1.0f;
	float shadowFade = 1.0f; // 0 where the light jumps between the sun and the moon (dusk, dawn)
	// the direct light's strength against the day sun's (the terrain's, the grass's: their shaders
	// have no light colour, ShadowParams.w): the sun's shadow fade by day, at night the moon's
	// light (its phase and height) times its fade; 0 on a moonless night
	float directLight = 1.0f;
	float sunrise = 6.0f, sunset = 18.0f; // the day's hours (by the season)
	// the clouds' light: the true sun until it is 4 degrees below the horizon (the clouds stay lit
	// after the ground; no shadow fade: theirs is the dusk's best light), then the moon; east, up,
	// south, and its colour (DuskTint reddens it in the shaders)
	Vector3 cloudDirection{ 0.5f, 1.0f, 0.3f };
	float cloudColour[3] = { 1, 1, 1 };
	// the sun's and the moon's own directions (east, up, south; unit), even below the horizon:
	// the night sky's (direction is the light's, the moon's at night, kept a little up)
	Vector3 sunTrue{ 0.5f, 1.0f, 0.3f }, moonTrue{ -0.5f, -1.0f, -0.3f };
};
// dayFraction 0..1, yearFraction 0..1 (the sun higher in summer); clouds dim it
// moonAge: the moon's phase (0 new, 0.5 full: opposite the sun, as without phases), its place
// on the sky, its lit part and its light by it
SunState ComputeSun(float dayFraction, float yearFraction, bool seasons, float cloudCover, float moonAge = 0.5f, float latitudeDeg = 47.0f);
// the map editor's default latitude: Britain's middle (53 degrees north)
constexpr float MapLatitudeBritain = 53.0f;
// the day at a latitude with the sun at a declination (degrees; the game's: +23.4 midsummer, 0 at
// the equinoxes, -23.4 midwinter, 10 without the seasons): the hours from sunrise to sunset of a
// 24-hour day (0 polar night, 24 midnight sun), the noon sun's height in degrees, and its
// height over the day (24 points, an hour apart from midnight) for the editor's picture
struct SunDay {
	float dayHours = 12.0f, noonDeg = 45.0f;
	float heightDeg[25] = {};
};
SunDay SunDayAt(float latitudeDeg, float declinationDeg);

// how far the volumetric clouds' weather front has come over the camera (0: the old weather's
// clouds overhead, 1: the new one's), set by the cloud renderer each frame (ticks: SDL_GetTicksNS
// of that frame): the rain, snow and lightning drawn wait for their clouds
extern float g_cloudFrontArrival;
// the clouds' light in the world's frame (SunState::cloudDirection, cloudColour times the map's
// sun colour), set by the environment's view each frame; g_cloudSunValid false: the scene's sun
extern Vector3 g_cloudSunDirection;
extern uint32_t g_cloudSunColor;
extern bool g_cloudSunValid;
extern uint64_t g_cloudFrontArrivalTicks;
// the height of the clouds' base overhead as drawn, a storm's towers' while they stand: where the
// lightning comes out (the bolt, the flash inside the cloud, its thunder)
extern float g_cloudBaseDrawn;
// tests: WKBAI_CLOUD_OLD, a list of items ("7,17"), draws the clouds as before them, for a before and
// after from one exe: 7 the map of the light under the clouds, 13 fronts and storms by the game's time,
// 14 the lightning's height, 15 showers', sleet's and gales' own skies, 16 base and growth by the air
// and the hour, 17 the wind with height
bool CloudOld(int item);
// the day fraction / year fraction at a game time
float EnvDayFraction(const EnvironmentSettings& s, float time);
float EnvYearFraction(const EnvironmentSettings& s, float time);

// The day's temperature curve (the server's, ServerEnvironment::update): -1 at its coldest, half
// an hour before sunrise (hours, 0-24: SunState::sunrise), +1 at its warmest at 14:30; a half
// cosine up through the morning and a longer one down through the evening and the night, so it
// is smooth (no kinks at the turns) and its mean over the day is 0 (the season's mean stays the
// day's mean)
float DiurnalShape(float hour, float sunrise);
// its half range in degrees (the mean to the warmest): by the season (a smooth curve over the
// year, 7 in midsummer, 4.5 in midwinter; 6 without the seasons), smaller under clouds (40% left
// overcast) and in fog
float DiurnalAmplitude(float yearFraction, bool seasons, float cloudCover, float fog);

// the temperature in the chosen scale, with its unit ("12 °C" in plain ASCII: "12 C")
float ConvertTemperature(float celsius, int scale);
std::string FormatTemperature(float celsius, int scale);

// The client's view of it, worked out every frame (interface/EnvironmentView.cpp) for the
// renderers: the shared interface for lighting and weather. active false: none (the map's own
// sun, no weather, every field at its neutral value).
struct EnvironmentView {
	bool active = false;
	float dayFraction = 0.5f, yearFraction = 0.125f;
	SunState sun;                 // also written into Terrain::sunVector/sunColor and the scene's sun
	Vector3 sunWorld{ 0, -1, 0 }, moonWorld{ 0, 1, 0 }; // sun.sunTrue and .moonTrue in the world's frame
	// the stars' frame (the night sky): a world direction's coordinates on the turning sky are
	// its dot products with these (they turn about the pole once a day)
	Vector3 starX{ 1, 0, 0 }, starY{ 0, 1, 0 }, starZ{ 0, 0, 1 };
	float temperatureC = 12.0f;
	int weather = -1;             // EnvWeather now (-1: inactive): the dynamic clouds' preset
	// its cloud cover (0-1; EnvironmentSettings::weatherCover or WeatherCoverFor): the dynamic
	// clouds' instead of their preset's; below 0 the preset's
	float weatherCover = -1.0f;
	float weatherBanks = 1.0f;    // how uneven that cover is (WeatherBanksFor; 1 without the seasons' weather)
	// the low clouds' base (world units) and growth (1: their weather's own thickness), by the air and
	// the hour or as the debug panel holds them (cloudBaseHeld, cloudGrowthHeld)
	float cloudBase = 230.0f, cloudGrowth = 1.0f;
	bool cloudBaseHeld = false, cloudGrowthHeld = false;
	// the veils ahead of the next weather now (0-1; WeatherVeilsFor by the time left, or held)
	float veils = 0.0f;
	// the air's humidity (0-1) from the weather, the season, the time of day (dew in the
	// morning) and the wet ground: the light shafts of the sun and the moon are stronger in moist
	// air (1 without the seasons' weather: the plain strength)
	float humidity = 0.5f;
	// how much moister or drier the air is than its weather's usual (about -0.3..0.3): the clouds
	// within their weather's range, thicker and denser, lower and more of them in moist air
	float humidityShift = 0.0f;
	// the game's sky without the seasons (EnvironmentSettings::skyWeather, its cover 0..1): -1
	// outside a game (the menus, the editor, a game from before): the lighting options' clouds
	int skyWeather = -1;
	float skyCover = 0.45f;
	float cloudCover = 0.0f, rain = 0.0f, snowfall = 0.0f, fog = 0.0f;
	// as drawn: rain and snowfall while their clouds are overhead (PrecipitationShown)
	float rainShown = 0.0f, snowShown = 0.0f;
	float wetness = 0.0f, snowCover = 0.0f, ice = 0.0f, waterRise = 0.0f;
	// the wet look's wetness (RenderSettings::wetSurfaces), the client's own: the simulation's
	// ground dries faster than light rain wets it on a mild day, so its wetness stays near 0 in
	// the rain the player sees. Soaked within 40 s of heavy rain (80 s of light), dry again over
	// two and a half minutes after it, never drier than the simulation's ground. The look only.
	float wetLook = 0.0f;
	int severity = 1; // the season's: 0 gentle, 1 normal, 2 harsh (the sea's ice: SeaIceReach)
	float lightningFlash = 0.0f;  // 0..1, this frame
	Vector3 lightningPos;
	float cloudGlow = 0.0f;       // 0..1: a flash inside the clouds, without a bolt (the look only)
	Vector3 cloudGlowPos;
	float flashLight = 0.0f;      // how much of both is in the exposure (1 + this)
	Vector3 wind{ 0.3f, 0.0f, 0.1f }; // metres per second of the falling rain and snow
	// the 3D scene's grade: night darker and paler, fog nearer (the renderers' FogBuffer)
	float exposure = 1.0f, saturation = 1.0f, fogDistance = 1.0f;
	// the land's look by the season: dryness 0..1 (summer a little, heatwave and drought much:
	// green grass and ground turn straw-yellow), autumn 0..1 (the broadleaf trees' colours)
	float dryness = 0.0f, autumn = 0.0f;
	// floods: mud 0..1 (the rivers greenish-brown), flow (how fast they run, 1 normal)
	float mud = 0.0f, flow = 1.0f;
	// a harsh winter's cold: the waterfalls frozen, 0..1
	float fallsFrozen = 0.0f;
	// clocks that run with the water (seconds, wrapped at 3600): the rivers' (faster in a flood)
	// and the waterfalls' (stopped when frozen), so a change of speed never jumps the patterns
	float riverClock = 0.0f, fallClock = 0.0f;
	// The air (EnvironmentView.cpp, the haze-fog-weather concept of 2026-12-14): how much light it
	// takes on its way to the eye, by the weather, the humidity, the season, the wind, worked out
	// every frame and eased (the renderers' AirFog, the sky's turbidity). Extinction in 1/m (one
	// world unit a metre; visibility ~ 3.9 / beta): the haze layer (the air's aerosol, swollen by
	// the humidity, and the falling rain and snow) with its scale height, and the low layer (the
	// fog weather's, later the ground fog's) with its own. Look only: the sight ranges keep
	// their own rule (NightSight, sightFactor).
	struct Air {
		bool on = false;
		float rh = 0.6f;            // relative humidity, 0-1
		float hazeBeta = 1e-4f;     // the haze layer at the ground (sea level), 1/m
		float hazeHeight = 1200.0f; // its scale height, m
		float lowBeta = 0.0f;       // the low layer at the ground, 1/m
		float lowHeight = 90.0f;    // its scale height, m
		// the sky's aerosol against the model's own (its Mie scattering and its scale height
		// follow the haze; absorption: dust and smoke, per channel, of the scattering)
		float mieScale = 1.0f;
		float mieAbsorb[3] = { 0.1f, 0.1f, 0.1f };
	} air;
};
extern EnvironmentView g_environment;
// how much water the waterfalls carry (their look and their sound): 1 as the map has it (and
// with the weather off), up to 2 in a flood with heavy rain, down to 0.35 in a drought (the streams
// keep a trickle in a dry spell, and so do their falls: at 0.1 the fall had gone, the stream running
// on to the cliff's lip and no further, 3 Player Fallen City at -1.2 m, 2026-12-11)
inline float WaterfallFlow(const EnvironmentView& v)
{
	if (!v.active)
		return 1.0f;
	float f = 1.0f + 0.6f * v.waterRise + 0.4f * v.rain;
	f = f < 0.35f ? 0.35f : f > 2.0f ? 2.0f : f;
	return f * (1.0f - v.fallsFrozen); // frozen: no water falls (and none is heard)
}

// The night's shorter sight: away from light, sight ranges are cut to `factor` of themselves; a
// target in a lit block (20 m, as Server::sightBlocks) is seen at the full range. Each game state
// (server and client) keeps its own and builds the lit blocks from its own objects.
struct NightSight {
	static constexpr float BLOCK = 20.0f;
	float factor = 1.0f;
	std::vector<uint8_t> lit;
	int width = 0, height = 0;
	// the local fog (FogKinds.h, FogToSight): per block (FogMap's, the same 20 m) its strength in
	// twentieths, and the factor for each; empty: none. A target is seen through the thicker of
	// two fogs, the viewer's and its own.
	static constexpr int FOG_STEPS = 20;
	std::vector<uint8_t> fog;
	int fogWidth = 0, fogHeight = 0;
	float fogFactor[FOG_STEPS + 1] = {};
	uint8_t fogAt(const Vector3& p) const {
		if (fog.empty() || p.x < 0 || p.z < 0)
			return 0;
		const int bx = (int)(p.x / BLOCK), bz = (int)(p.z / BLOCK);
		return bx < fogWidth && bz < fogHeight ? fog[(size_t)bz * fogWidth + bx] : 0;
	}
	bool active() const { return factor < 0.999f || !fog.empty(); }
	bool isLit(const Vector3& p) const {
		const int bx = (int)(p.x / BLOCK), bz = (int)(p.z / BLOCK);
		return p.x >= 0 && p.z >= 0 && bx < width && bz < height && lit[bz * width + bx];
	}
	// the sight radius (metres) at which `target` is seen by a viewer whose full radius is `full`,
	// standing in the fog viewerFog (fogAt of its place: once for a viewer, not for each target)
	float radiusFor(float full, uint8_t viewerFog, const Vector3& target) const {
		if (!active() || isLit(target))
			return full;
		if (fog.empty())
			return full * factor;
		return full * fogFactor[std::max(viewerFog, fogAt(target))];
	}
	// the lit blocks from the game state's buildings (fully built, any player's: windows, torches)
	// and the burning ones (alias "Burning Buildings": further)
	void rebuild(CommonGameState* gs);
};
