// wkbai - the map's climate (wkbai's own)
// Licensed under the GNU General Public License 3
#pragma once

// The map's climate (RE repo docs/engine/map-climate.md): the seasons' lengths, their mean
// temperatures, the weather each season brings and the water's floods, worked out from the
// map's latitude and its tiles (the sea, forest, desert, snow, height, rivers), or named.
//
// The climate is the server's, worked out once when a game starts and saved with it
// (ServerEnvironment's "climate" line), so a save keeps the climate it began with however many
// trees are felled. "Classic" is today's numbers exactly: every game without a climate plays as
// before (the game hash unchanged).

#include <cstdint>
#include <string>
#include <vector>
#include <utility>
#include "Environment.h"

struct Terrain;

enum ClimateClass : int {
	CLIMATE_CLASSIC = 0,       // the game's own (12 / 24 / 11 / -3 C, ServerEnvironment's table)
	CLIMATE_OCEANIC,           // temperate oceanic (Britain)
	CLIMATE_CONTINENTAL,       // cold winters, summer thunderstorms
	CLIMATE_MEDITERRANEAN,     // dry, hot summers, wet winters
	CLIMATE_STEPPE,            // dry, hot summers, cold winters
	CLIMATE_DESERT,            // hot desert: heatwaves, drought, rare storms
	CLIMATE_RIVER_OASIS,       // a dry land with a great river: the annual flood (the Nile's)
	CLIMATE_MONSOON,           // a dry season and a wet season
	CLIMATE_RAINFOREST,        // rain and fog all year (a drier and a wetter season)
	CLIMATE_SUBARCTIC,         // a long winter, a short summer
	// EnvironmentSettings::climate's 10 (not a class): worked out from the map (kept at 10 for
	// the saves, lobbies and map.json from before the maritime subarctic)
	CLIMATE_AUTO = 10,
	CLIMATE_MARITIME_SUBARCTIC = 11, // Iceland, the Faroes, coastal Norway: ~0 C winters, wind, changeable
	CLIMATE_COUNT = 12,        // the slots (10, CLIMATE_AUTO, is none: ClimateIsClass)
	// the lobby's "the map's": the map's own (map.json, the originals' table), else classic
	CLIMATE_MAPS = -1,
};
// a class (0 classic, 1-9, 11), not "auto" or "the map's"
inline bool ClimateIsClass(int c) { return c >= 0 && c < CLIMATE_COUNT && c != CLIMATE_AUTO; }
const char* ClimateName(int cls);        // "Temperate oceanic", ...
const char* ClimateKey(int cls);         // "oceanic", ... (map.json, the data files)
int ClimateFromKey(const std::string& key); // -1 unknown; "auto" CLIMATE_AUTO
// two seasons (monsoon, rainforest): the summer slot is the dry season, the autumn slot the wet
bool ClimateTwoSeasons(int cls);
// the season's name in a climate ("Dry season" for summer in a monsoon; SeasonName otherwise)
const char* ClimateSeasonName(int cls, int season);

// What the map's tiles say (measured once, MeasureClimate)
struct ClimateInputs {
	float latitude = 47.0f;
	float seaShare = 0.0f;     // the open sea's share of the map's tiles
	float waterShare = 0.0f;   // all water (sea, lakes, rivers)
	float forest = 0.0f;       // the land under trees: the share of 40 m cells of land with a tree (0-1)
	float desertShare = 0.0f;  // sand and desert tiles' share of the land (beaches not)
	float snowShare = 0.0f;    // snow and ice tiles' share of the land
	float reliefM = 0.0f;      // the land's height range (5th to 95th percentile), m
	float meanHeightM = 0.0f;  // the land's mean height over the lowest water (or ground), m
	float steepShare = 0.0f;   // land steeper than 25 degrees
	bool riverFromEdge = false; // a river (water not open sea) crossing the map's edge
	int trees = 0;
	// the prevailing wind (where it blows from, degrees clockwise from north: ClimateWindFrom by the
	// latitude), the open sea's share of the map's upwind part (the half the wind comes from,
	// weighted to its edge: the air the map gets has crossed it), and map.json's "warmCurrent" (a
	// warm sea current off the coast, the Gulf Stream's: milder winters, a maritime class further
	// north)
	float windFrom = 250.0f;
	float upwindSea = 0.0f;
	bool warmCurrent = false;
	// the sea as the climate feels it: the whole map's, or the upwind part's, the larger (0-1)
	float maritime() const;
};
// the prevailing wind at a latitude (degrees it blows from, clockwise from north): the trade winds
// (north-east, south-east) below ~25, the westerlies (west-south-west; the roaring forties' west-
// north-west south of the equator) from ~35 to ~60, the polar easterlies beyond ~68, blended between
float ClimateWindFrom(float latitude);
// the map's trees found by the caller (the server's objects: x and z, m). The forest is the land
// they stand on, not their number: the original maps plant dense clumps, a wood of the map tools
// ~700 trees/km2; at 40 m cells a wood of either covers its land
ClimateInputs MeasureClimate(const Terrain* t, const std::vector<std::pair<float, float>>& trees, float latitude, bool warmCurrent = false);

// A climate, worked out
struct ClimateProfile {
	int cls = CLIMATE_CLASSIC;
	bool mountain = false;
	float share[4] = { 0.25f, 0.25f, 0.25f, 0.25f }; // the seasons' shares of the year
	float anchor = 0.0f;       // the year fraction spring starts at (the calendar's: 0 the even year's)
	float meanC[4] = { 12.0f, 24.0f, 11.0f, -3.0f };
	float maxC = 40.0f;
	float weights[4][WEATHER_COUNT] = {};
	float rainFlood = 1.0f;    // the rain's and drought's rise and fall (WEATHER_WATER) times this
	float floodDamp = 1.0f;    // forest: the rise lower and slower (1 none, 0.5 the most)
	// the annual flood (river oasis): its rise in metres, from start to its peak and down by end
	// (year fractions of the calendar, as yearFraction: 0.375 midsummer)
	float annualRiseM = 0.0f, annualStart = 0.42f, annualPeak = 0.6f, annualEnd = 0.78f;
	// snowmelt: the spring's rise in metres for a winter's full snow cover
	float snowmeltM = 0.0f;
	// the weather's dynamics, per season: how long a spell lasts against the classic (0.3 maritime
	// subarctic: a new weather every minute or two; 2+ a desert's or a continental winter's
	// settled spells; the lobby's stability scales it), how windy (the weather's wind times this),
	// and where the wind prevails from (degrees; the monsoon's turns with its seasons)
	float pace[4] = { 1, 1, 1, 1 };
	float windiness[4] = { 1, 1, 1, 1 };
	float windFrom[4] = { 250, 250, 250, 250 };
	// how strongly the weather runs in fronts (0-1): clear, clouding over, rain, showers, clearing
	// (and heat breaking in a thunderstorm) rather than either way round (ClimateWeatherChain)
	float fronts = 0.5f;
	// the wind rose: where each spell's wind comes from, drawn about windFrom - how steady about it
	// (the peak's concentration per season: 4 the trade winds, 1.5 Britain's westerlies, 1 the
	// changeable north), the tail any direction may come from (a share), a second peak (degrees from
	// windFrom, and its share: Iceland's easterlies, Britain's winter easterlies); and the air mass
	// a wind from the other side brings (degrees C at the opposite side, per season: Britain's
	// easterly -6 in winter, a hot continental wind +3 in summer)
	float windSteady[4] = { 2, 2, 2, 2 };
	float windTail = 0.1f;
	float windSecondAt = 180.0f, windSecond = 0.0f;
	float airMassC[4] = { 0, 0, 0, 0 };
	ClimateInputs inputs;
	bool active() const { return cls != CLIMATE_CLASSIC; }
	// "Mediterranean (from 38 N, 31% sea, 4% forest)": for the editor and the logs
	std::string describe() const;
	// one line for the save ("climate ..."), read back by fromText
	std::string toText() const;
	bool fromText(const std::string& line);
};
// The weather's chain (ServerEnvironment::pickWeather with a climate): the next spell's weather
// by the current one, its transition matrix built so that over many spells each weather comes as
// often as the season's weights have it (a reversible chain on how near two weathers are - rain to
// showers, heat to a thunderstorm, never fog to a gale - with a circulation along the fronts on
// top, which keeps those shares). Snow, sleet and rain are one state here, as are heavy rain and
// the blizzard: the temperature decides which falls (ClimatePrecipitation). P[i][j]: from i to j;
// rows of weathers the season hasn't are the weights themselves. The weights as the server uses
// them (the severity's and the lobby's custom weathers applied).
void ClimateWeatherChain(const float weights[WEATHER_COUNT], float fronts, float P[WEATHER_COUNT][WEATHER_COUNT]);
// a weather drawn from a row (r 0..1); the chain's state of a weather (snow and sleet rain, a
// blizzard heavy rain)
int ClimateDrawWeather(const float row[WEATHER_COUNT], float r);
int ClimateChainState(int weather);
// a weather by its key ("heavy rain", "gale"; map.json's, the data files', the scripts'); -1 none
int ClimateWeatherFromKey(const std::string& key);
// what falls of a chain state at a temperature (C), with the last weather for its hysteresis:
// rain above ~2 C, sleet near 0, snow below; heavy rain and the blizzard, showers and snow
// (snow showers) alike; the rest as they are
int ClimatePrecipitation(int state, float temperatureC, int previous);
// A spell's wind direction (degrees it comes from) drawn from the climate's wind rose this season;
// chainState: the spell's weather as ClimateChainState has it (rain, showers and gales hold nearer
// the prevailing wind; clear, fog, heat and drought spells come more often from elsewhere); r in
// [0, 1). dm:: math: the same on every machine.
float ClimateDrawWindFrom(const ClimateProfile& p, int season, int chainState, float r);
// how far a wind from fromDeg is from the season's prevailing one: 0 the same, 1 the opposite side
float ClimateWindAway(const ClimateProfile& p, int season, float fromDeg);
// its mean over the season's wind rose (the air mass is reckoned from it: the season's mean temperature
// stays the climate's, a westerly a little milder, an easterly colder)
float ClimateMeanAway(const ClimateProfile& p, int season);

// the class's own numbers (built in; Environment\climates\<key>.json changes or adds them)
ClimateProfile ClimateBase(int cls);
// which class the inputs make (latitude bands, then sea, desert, snow, rivers), and whether
// mountain
int ClimateClassFor(const ClimateInputs& in, bool* mountain = nullptr);
// the class (forced >= 1, else from the inputs) adjusted by the inputs: the sea mild and foggy,
// forest wetter and its floods damped, desert dry, height colder and snowier
ClimateProfile DeriveClimate(const ClimateInputs& in, int forced = CLIMATE_AUTO);
// the season at a year fraction in a climate's calendar (zero-length seasons skipped), and how far
// into it (0..1); the year fraction a season starts at; the middle of a season
int ClimateSeasonAt(const float share[4], float anchor, float yearFraction, float* into = nullptr);
float ClimateSeasonStart(const float share[4], float anchor, int season);
// a value through the seasons' middles (as the classic temperature curve: cosine eased)
float ClimateCurve(const float share[4], float anchor, float yearFraction, const float values[4]);
// the annual flood's rise (m) at a year fraction
float ClimateAnnualRise(const ClimateProfile& p, float yearFraction);

// The original maps' latitudes (docs/engine/map-climate.md A5), by the level's name without
// path and extension ("2 Player 4 Peaks", "CH2_Angland"); false when none
bool OriginalMapLatitude(const std::string& mapPath, float& latitude);
