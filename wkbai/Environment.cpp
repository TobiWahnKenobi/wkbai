// wkbai - day and night, seasons and weather (see Environment.h)
// Licensed under the GNU General Public License 3

#include "Environment.h"
#include "Climate.h"
#include "common.h"
#include "network.h"
#include "terrain.h"
#include "MapDataCache.h"
#include "gfx/EnhancedTerrainData.h"
#include "tags.h"
#include "util/BinaryReader.h"
#include "util/DetMath.h"
#include "gameset/gameset.h"
#include "gameset/GameObjBlueprint.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <chrono>
#include <deque>
#include <mutex>

namespace {
	constexpr float PI = 3.14159265358979f;
	float Smoothstep(float a, float b, float x) {
		const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
		return t * t * (3.0f - 2.0f * t);
	}
	float Frac(float x) { return x - std::floor(x); }
}

EnvironmentView g_environment;
float g_cloudFrontArrival = 1.0f;
Vector3 g_cloudSunDirection(0, 1, 0);
uint32_t g_cloudSunColor = 0xFFFFFFFF;
bool g_cloudSunValid = false;
uint64_t g_cloudFrontArrivalTicks = 0;

float EnvironmentSettings::seasonLengthS() const
{
	float s = std::max(1, seasonLengthMin) * 60.0f;
	if (dayNight)
		s = std::max(s, dayLengthS());
	return s;
}

std::string EnvironmentSettings::text() const
{
	char buf[256];
	snprintf(buf, sizeof(buf), "dayNight=%d\ndayLength=%d\nstartHour=%d\nseasons=%d\nseasonLength=%d\nstartSeason=%d\ntempScale=%d\n"
		"weatherSpring=%d\nweatherSummer=%d\nweatherAutumn=%d\nweatherWinter=%d\n",
		(int)dayNight, dayLengthMin, startHour, (int)seasons, seasonLengthMin, startSeason, tempScale,
		severity[0], severity[1], severity[2], severity[3]);
	std::string out = buf;
	// (only once moved: the text of a game without them, a recording's, stays as it was)
	if (skyWeather != 0 || skyCover != 45) {
		snprintf(buf, sizeof(buf), "cloudWeather=%d\ncloudCover=%d\n", skyWeather, skyCover);
		out += buf;
	}
	if (weatherStability != 3 || weatherMinChange != 3 || weatherMaxChange != 10 || weatherTypes != 1023) {
		snprintf(buf, sizeof(buf), "weatherStability=%d\nweatherMinChange=%d\nweatherMaxChange=%d\nweatherTypes=%d\n",
			weatherStability, weatherMinChange, weatherMaxChange, weatherTypes);
		out += buf;
	}
	if (moonPhase != 0 || moonStart >= 0.0f) {
		snprintf(buf, sizeof(buf), "moonPhase=%d\nmoonStart=%.9g\n", moonPhase, moonStart);
		out += buf;
	}
	if (weatherCover >= 0) {
		snprintf(buf, sizeof(buf), "weatherCover=%d\n", weatherCover);
		out += buf;
	}
	// (only off 47: the text of a game without a latitude stays as it was)
	if (latitude != 47.0f) {
		snprintf(buf, sizeof(buf), "latitude=%.9g\n", latitude);
		out += buf;
	}
	// (only with one: the text of a game without a climate stays as it was)
	if (climate != 0) {
		snprintf(buf, sizeof(buf), "climate=%d\n", climate);
		out += buf;
	}
	if (warmCurrent)
		out += "warmCurrent=1\n";
	// (only with the wind on: the text of a game without it stays as it was)
	if (wind != 0) {
		snprintf(buf, sizeof(buf), "wind=%d\nwindFrom=%d\nwindStrength=%d\nwindVeers=%d\nwindEffects=%d\nwindSeed=%d\n",
			wind, windFrom, windStrength, (int)windVeers, (int)windEffects, windSeed);
		out += buf;
	}
	// (only with day and night or the seasons on: they do nothing without, and the lobby sends them
	// for every game)
	if (active() && (peasantsSleep || farmersWinter)) {
		snprintf(buf, sizeof(buf), "peasantsSleep=%d\nfarmersWinter=%d\n", (int)peasantsSleep, (int)farmersWinter);
		out += buf;
	}
	if (seasons && riverCurrents)
		out += "riverCurrents=1\n";
	if (seasons && breakingIce)
		out += "breakingIce=1\n";
	// (only with the tides on: the text of a game without them stays as it was)
	if (tides != 0) {
		snprintf(buf, sizeof(buf), "tides=%d\ntideRange=%.9g\ntideLag=%.9g\n", tides, tideRange, tideLag);
		out += buf;
		for (int r = 0; r < 8; r++) {
			if (tideRegionRange[r] >= 0.0f) {
				snprintf(buf, sizeof(buf), "tideRange%d=%.9g\n", r, tideRegionRange[r]);
				out += buf;
			}
			if (tideRegionLag[r] >= 0.0f) {
				snprintf(buf, sizeof(buf), "tideLag%d=%.9g\n", r, tideRegionLag[r]);
				out += buf;
			}
		}
	}
	if (dayShift != 0.0f || yearShift != 0.0f) {
		snprintf(buf, sizeof(buf), "dayShift=%.9g\nyearShift=%.9g\n", dayShift, yearShift);
		out += buf;
	}
	return out;
}

float EnvWaterFlowFactor(float waterRise, float rain)
{
	return std::clamp(1.0f + 0.55f * std::max(waterRise, 0.0f) + 0.3f * rain - 0.3f * std::max(-waterRise, 0.0f), 0.4f, 2.0f);
}

float WeatherCoverFor(int weather, float spellSeed, float* centre)
{
	// each kind's range: from the clouds' preset's (DiligentClouds g_cloudPresets) out to both sides
	static const float range[WEATHER_COUNT][2] = {
		{ 0.0f, 0.0f },   // clear
		{ 0.30f, 0.85f }, // cloudy: a few cumulus to a nearly closed deck
		{ 0.70f, 0.90f }, // rain
		{ 0.84f, 0.96f }, // heavy rain
		{ 0.50f, 0.72f }, // thunderstorm (its cells besides)
		{ 0.84f, 0.95f }, // fog
		{ 0.75f, 0.92f }, // snow
		{ 0.88f, 0.97f }, // blizzard
		{ 0.0f, 0.0f },   // heatwave
		{ 0.0f, 0.0f },   // drought
		{ 0.40f, 0.70f }, // showers: towering cumulus and blue between
		{ 0.80f, 0.94f }, // sleet
		{ 0.35f, 0.75f }, // gale: torn, racing cloud
	};
	if (weather < 0 || weather >= WEATHER_COUNT)
		return 0.0f;
	if (centre)
		*centre = 0.5f * (range[weather][0] + range[weather][1]);
	uint32_t h;
	memcpy(&h, &spellSeed, 4);
	h ^= (uint32_t)weather * 0x9E3779B9u;
	h ^= h >> 16; h *= 0x7FEB352Du; h ^= h >> 15; h *= 0x846CA68Bu; h ^= h >> 16;
	const float r = (h & 0xFFFFFF) / 16777216.0f;
	return range[weather][0] + (range[weather][1] - range[weather][0]) * r;
}

bool EnvironmentSettings::apply(const std::string& name, float v)
{
	const int i = (int)v;
	if (name == "dayNight") dayNight = i != 0;
	else if (name == "dayLength") dayLengthMin = std::clamp(i, 1, 24 * 60);
	else if (name == "startHour") startHour = std::clamp(i, 0, 23);
	else if (name == "seasons") seasons = i != 0;
	else if (name == "seasonLength") seasonLengthMin = std::clamp(i, 1, 24 * 60);
	else if (name == "startSeason") startSeason = std::clamp(i, 0, 3);
	else if (name == "tempScale") tempScale = std::clamp(i, 0, 2);
	else if (name == "weatherSpring") severity[0] = std::clamp(i, 0, 3);
	else if (name == "weatherSummer") severity[1] = std::clamp(i, 0, 3);
	else if (name == "weatherAutumn") severity[2] = std::clamp(i, 0, 3);
	else if (name == "weatherWinter") severity[3] = std::clamp(i, 0, 3);
	else if (name == "cloudWeather") skyWeather = std::clamp(i, 0, WEATHER_CLASSIC_COUNT);
	else if (name == "cloudCover") skyCover = std::clamp(i, 0, 100);
	else if (name == "weatherCover") weatherCover = v < 0.0f ? -1 : std::clamp(i, 0, 100);
	else if (name == "weatherStability") weatherStability = std::clamp(i, 0, 4);
	else if (name == "weatherMinChange") weatherMinChange = std::clamp(i, 1, 120);
	else if (name == "weatherMaxChange") weatherMaxChange = std::clamp(i, 1, 120);
	else if (name == "weatherTypes") weatherTypes = i & ((1 << WEATHER_CLASSIC_COUNT) - 1);
	else if (name == "moonPhase") moonPhase = std::clamp(i, 0, 8);
	else if (name == "moonStart") moonStart = v < 0.0f ? -1.0f : Frac(v);
	else if (name == "moonDay") moonStart = Frac(std::clamp(v, 0.0f, 29.53f) / 29.530589f);
	// (below -90: the lobby's "the map's", which keeps the default for the map to set)
	else if (name == "latitude") {
		// (below -90: the lobby's "the map's", the default back)
		if (v >= -90.0f) latitude = std::clamp(v, -75.0f, 75.0f), latitudeChosen = true;
		else latitude = EnvironmentSettings().latitude, latitudeChosen = false;
	}
	else if (name == "climate") climate = std::clamp(i, -1, 11);
	else if (name == "warmCurrent") warmCurrent = i != 0;
	else if (name == "peasantsSleep") peasantsSleep = i != 0;
	else if (name == "farmersWinter") farmersWinter = i != 0;
	else if (name == "riverCurrents") riverCurrents = i != 0;
	else if (name == "breakingIce") breakingIce = i != 0;
	else if (name == "wind") wind = std::clamp(i, 0, 1);
	else if (name == "windFrom") windFrom = std::clamp(i, 0, 16);
	else if (name == "windStrength") windStrength = std::clamp(i, 0, 5);
	else if (name == "windVeers") windVeers = i != 0;
	else if (name == "windEffects") windEffects = i != 0;
	else if (name == "windSeed") windSeed = std::clamp(i, 0, 16777215);
	else if (name == "tides") tides = std::clamp(i, 0, 1);
	else if (name == "tideRange") tideRange = v < 0.0f ? -1.0f : std::min(v, 3.0f);
	else if (name == "tideLag") tideLag = v - std::floor(v);
	else if (name.size() == 10 && name.compare(0, 9, "tideRange") == 0 && name[9] >= '0' && name[9] <= '7')
		tideRegionRange[name[9] - '0'] = v < 0.0f ? -1.0f : std::min(v, 3.0f);
	else if (name.size() == 8 && name.compare(0, 7, "tideLag") == 0 && name[7] >= '0' && name[7] <= '7')
		tideRegionLag[name[7] - '0'] = v < 0.0f ? -1.0f : v - std::floor(v);
	else if (name == "dayShift") dayShift = v;
	else if (name == "yearShift") yearShift = v;
	else return false;
	return true;
}

bool EnvironmentSettings::changeRange(float& lo, float& hi) const
{
	static const float ranges[3][2] = { { 1, 4 }, { 3, 10 }, { 8, 20 } }; // minutes
	if (weatherStability >= 0 && weatherStability < 3) {
		lo = ranges[weatherStability][0] * 60.0f;
		hi = ranges[weatherStability][1] * 60.0f;
		return true;
	}
	if (weatherStability == 4) {
		lo = std::min(weatherMinChange, weatherMaxChange) * 60.0f;
		hi = std::max(weatherMinChange, weatherMaxChange) * 60.0f;
		return true;
	}
	return false;
}

float EnvironmentSettings::moonAge(float time) const
{
	if (moonPhase >= 1 && moonPhase <= 8)
		return (moonPhase - 1) / 8.0f;
	// the game's days so far (with the clock's own start and the debug panel's moves of it)
	const float days = startHour / 24.0f + dayShift + time / std::max(dayLengthS(), 1.0f);
	return Frac((moonStart < 0.0f ? HistoricMoonAge(startSeason) : moonStart) + days / 29.530589f);
}

const char* MoonPhaseName(int p)
{
	static const char* names[9] = { "Natural", "New moon", "Waxing crescent", "First quarter", "Waxing gibbous",
		"Full moon", "Waning gibbous", "Third quarter", "Waning crescent" };
	return (p >= 0 && p < 9) ? names[p] : "?";
}

float HistoricMoonAge(int season)
{
	// the spring equinox of 2000 (20 March, 07:35 UTC, Julian day 2451623.816) a thousand mean
	// tropical years back, the seasons a quarter year apart (14/15 March of the Julian calendar
	// in the year 1000); the mean month from a new moon on 6 January 2000, 18:14 UTC (Julian day
	// 2451550.26). The mean month, not the true new moons: a few hours off, as "roughly" asks.
	// Spring 6.6 days old (near the first quarter), summer 9.3, autumn 12.1, winter 14.8 (full).
	const double year = 365.24219;
	const double jd = 2451623.816 - 1000.0 * year + std::clamp(season, 0, 3) * year / 4.0;
	const double age = (std::floor(jd - 0.5) + 0.5 - 2451550.26) / 29.530588853; // its midnight
	return (float)(age - std::floor(age));
}

float MoonLitFraction(float age)
{
	return 0.5f * (1.0f - dm::cos(2.0f * PI * age));
}

const char* WeatherStabilityName(int s)
{
	static const char* names[5] = { "Frequent", "Normal", "Seldom", "Random", "Custom" };
	return (s >= 0 && s < 5) ? names[s] : "?";
}

const char* WeatherName(int w)
{
	static const char* names[WEATHER_COUNT] = { "Clear", "Cloudy", "Rain", "Heavy rain", "Thunderstorm", "Fog",
		"Snow", "Blizzard", "Heatwave", "Drought", "Showers", "Sleet", "Gale" };
	return (w >= 0 && w < WEATHER_COUNT) ? names[w] : "?";
}

const char* SeasonName(int s)
{
	static const char* names[4] = { "Spring", "Summer", "Autumn", "Winter" };
	return names[((s % 4) + 4) % 4];
}

void EnvironmentState::write(NetPacketWriter& w) const
{
	w.writeFloat(time);
	w.writeFloat(dayFraction);
	w.writeFloat(yearFraction);
	w.writeUint8((uint8_t)season);
	w.writeUint8((uint8_t)severity);
	w.writeUint8((uint8_t)weather);
	for (float f : { temperatureC, cloudCover, rain, snowfall, fog, wetness, snowCover, ice, waterRise, sightFactor, speedFactor })
		w.writeFloat(f);
	w.writeUint32(lightningCount);
	w.writeVector3(lightningPos);
}

void EnvironmentState::read(BinaryReader& r)
{
	time = r.readFloat();
	dayFraction = r.readFloat();
	yearFraction = r.readFloat();
	season = r.readUint8();
	severity = r.readUint8();
	weather = r.readUint8();
	for (float* f : { &temperatureC, &cloudCover, &rain, &snowfall, &fog, &wetness, &snowCover, &ice, &waterRise, &sightFactor, &speedFactor })
		*f = r.readFloat();
	lightningCount = r.readUint32();
	lightningPos = r.readVector3();
}

float EnvDayFraction(const EnvironmentSettings& s, float time)
{
	if (!s.dayNight)
		return 0.5f; // no clock: always noon (the sun as computed, with seasons)
	return Frac(s.startHour / 24.0f + s.dayShift + time / s.dayLengthS());
}

float EnvYearFraction(const EnvironmentSettings& s, float time)
{
	if (!s.seasons)
		return 0.125f; // mid spring
	if (s.unevenSeasons())
		return Frac(s.startSeasonFraction() + s.yearShift + time / (4.0f * s.seasonLengthS()));
	return Frac(s.startSeason * 0.25f + s.yearShift + time / (4.0f * s.seasonLengthS()));
}

float EnvironmentSettings::startSeasonFraction() const
{
	if (!unevenSeasons())
		return startSeason * 0.25f;
	// (a season the climate hasn't: the next one it has)
	for (int k = 0; k < 4; k++) {
		const int season = (startSeason + k) % 4;
		if (seasonShare[season] > 0.0f)
			return ClimateSeasonStart(seasonShare, seasonAnchor, season);
	}
	return seasonAnchor;
}

int EnvironmentSettings::seasonAt(float yearFraction, float* into) const
{
	if (!unevenSeasons()) {
		const float x = yearFraction * 4.0f;
		const int season = std::clamp((int)std::floor(x), 0, 3);
		if (into)
			*into = x - season;
		return season;
	}
	return ClimateSeasonAt(seasonShare, seasonAnchor, yearFraction, into);
}

float SeaIceReach(int severity, float ice)
{
	const float base = severity <= 0 ? 0.0f : severity == 1 ? 6.0f : 16.0f;
	return base * std::clamp((ice - 0.15f) / 0.7f, 0.0f, 1.0f);
}

namespace {
	// an integer hash and value noise the terrain shader has the same of (IceHash, IceValue)
	uint32_t IceHash(int x, int z)
	{
		uint32_t h = (uint32_t)x * 73856093u ^ (uint32_t)z * 19349663u;
		h ^= h >> 13;
		h *= 0x5bd1e995u;
		h ^= h >> 15;
		return h;
	}
	float IceValue(float x, float z)
	{
		const float fx = std::floor(x), fz = std::floor(z);
		const int ix = (int)fx, iz = (int)fz;
		float tx = x - fx, tz = z - fz;
		tx = tx * tx * (3 - 2 * tx);
		tz = tz * tz * (3 - 2 * tz);
		auto v = [](int a, int b) { return (float)IceHash(a, b) / 4294967295.0f; };
		const float a = v(ix, iz) + (v(ix + 1, iz) - v(ix, iz)) * tx;
		const float b = v(ix, iz + 1) + (v(ix + 1, iz + 1) - v(ix, iz + 1)) * tx;
		return a + (b - a) * tz;
	}
}

float SeaIceEdge(float wx, float wz, float reach)
{
	const float n = IceValue(wx / 30.0f, wz / 30.0f) * 0.65f + IceValue(wx / 11.0f + 17.3f, wz / 11.0f + 5.1f) * 0.35f - 0.5f;
	return n * (1.4f * reach + 4.0f);
}

std::vector<uint8_t> BuildCoastDistance(const Terrain* t)
{
	const int W = (int)t->width, H = (int)t->height;
	std::vector<float> d((size_t)W * H, 0.0f);
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++)
			if (const Terrain::Tile* tile = t->getTile(x, z); tile && tile->fullOfWater)
				d[(size_t)z * W + x] = 1e9f;
	// two passes of a chamfer (1, 1.41)
	const float D = 1.41421356f;
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			float& v = d[(size_t)z * W + x];
			if (x > 0) v = std::min(v, d[(size_t)z * W + x - 1] + 1);
			if (z > 0) {
				v = std::min(v, d[(size_t)(z - 1) * W + x] + 1);
				if (x > 0) v = std::min(v, d[(size_t)(z - 1) * W + x - 1] + D);
				if (x + 1 < W) v = std::min(v, d[(size_t)(z - 1) * W + x + 1] + D);
			}
		}
	for (int z = H - 1; z >= 0; z--)
		for (int x = W - 1; x >= 0; x--) {
			float& v = d[(size_t)z * W + x];
			if (x + 1 < W) v = std::min(v, d[(size_t)z * W + x + 1] + 1);
			if (z + 1 < H) {
				v = std::min(v, d[(size_t)(z + 1) * W + x] + 1);
				if (x + 1 < W) v = std::min(v, d[(size_t)(z + 1) * W + x + 1] + D);
				if (x > 0) v = std::min(v, d[(size_t)(z + 1) * W + x - 1] + D);
			}
		}
	std::vector<uint8_t> out((size_t)W * H);
	for (size_t i = 0; i < out.size(); i++)
		out[i] = (uint8_t)std::clamp((int)std::lround(d[i] * 4.0f), 0, 255);
	return out;
}

void KeepOpenSea(const Terrain* t, std::vector<uint8_t>& sea, const std::vector<uint8_t>& coast)
{
	const int W = (int)t->width, H = (int)t->height;
	if (sea.size() != (size_t)W * H || coast.size() != sea.size())
		return;
	std::vector<int> piece((size_t)W * H, -1);
	std::vector<int> stack;
	for (int start = 0; start < W * H; start++) {
		if (!sea[start] || piece[start] >= 0)
			continue;
		std::vector<int> tiles;
		stack.push_back(start);
		piece[start] = start;
		int widest = 0, border = 0;
		while (!stack.empty()) {
			const int i = stack.back();
			stack.pop_back();
			tiles.push_back(i);
			widest = std::max(widest, (int)coast[i]);
			const int x = i % W, z = i / W;
			if (x == 0 || z == 0 || x == W - 1 || z == H - 1)
				border++;
			const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
			for (const auto& q : nb) {
				if (q[0] < 0 || q[1] < 0 || q[0] >= W || q[1] >= H)
					continue;
				const int j = q[1] * W + q[0];
				if (sea[j] && piece[j] < 0) {
					piece[j] = start;
					stack.push_back(j);
				}
			}
		}
		// (a sea along a good stretch of the edge; a river crosses it only over its width)
		const bool isSea = widest >= 8 * 4 && border >= std::max(40, (2 * W + 2 * H) * 12 / 100);
		printf("Open sea: a piece of %zu tiles, %.1f tiles from the shore at most, %d along the edge: %s\n", tiles.size(), widest / 4.0f, border, isSea ? "a sea" : "not a sea");
		if (!isSea)
			for (int i : tiles)
				sea[i] = 0;
	}
}

std::vector<uint8_t> OpenSeaTiles(Terrain* t)
{
	std::vector<uint8_t> sea;
	BuildWaterFlow(t, &sea);
	KeepOpenSea(t, sea, BuildCoastDistance(t));
	for (uint8_t& s : sea)
		s = s ? 1 : 0;
	return sea;
}

void PrepareSeaIce(Terrain* t)
{
	if (!t || t->seaTiles.size() == (size_t)t->width * t->height)
		return;
	// from the map data cache when this terrain's were made before by the same code (the flow map
	// under the open sea took 15 s on 3 Player Fallen City's renderer copy); the same bytes as made
	const auto t0 = std::chrono::steady_clock::now();
	const size_t n = (size_t)t->width * t->height;
	MapDataCache::Key key;
	if (MapDataCache::Enabled()) {
		MapDataCache::Hasher k;
		k.value(MapDataCache::FORMAT_VERSION);
		k.text("sea and coast 1");
		k.text(EnvironmentBuildTime());
		k.text(EnhancedTerrainDataBuildTime());
		k.text(TerrainBuildTime());
		MapDataCache::HashTerrain(k, t);
		key = { k.a, k.b };
		MapDataCache::Entry e;
		std::vector<uint8_t> sea, coast;
		if (MapDataCache::Load("sea and coast", key, e) && e.get("sea", sea) && sea.size() == n && e.get("coast", coast) && coast.size() == n) {
			if (!MapDataCache::Verifying()) {
				t->seaTiles = std::move(sea);
				t->coastTiles = std::move(coast);
				printf("Sea and coast from the cache (%016llx) in %.0f ms\n", (unsigned long long)key.a,
					std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
				return;
			}
			MapDataCache::Entry made;
			made.put("sea", OpenSeaTiles(t));
			made.put("coast", BuildCoastDistance(t));
			MapDataCache::Compare("sea and coast", e, made);
		}
	}
	t->seaTiles = OpenSeaTiles(t);
	t->coastTiles = BuildCoastDistance(t);
	const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
	printf("Sea and coast worked out in %.0f ms\n", ms);
	if (MapDataCache::Enabled()) {
		MapDataCache::Entry e;
		e.put("sea", t->seaTiles);
		e.put("coast", t->coastTiles);
		MapDataCache::Store("sea and coast", key, e, ms);
	}
}

static std::vector<FloodLand> WorkOutFloodLand(const Terrain* t);

// (MapDataCache.h: any rebuild of this file counts as a change of the maps it works out)
const char* EnvironmentBuildTime() { return __DATE__ " " __TIME__; }

// Worked out once per terrain as it stands (its instance, revision and height changes: the server's,
// the client's and the renderer's copy each asked several times while loading), the last few kept
std::vector<FloodLand> FindFloodLand(const Terrain* t)
{
	if (!t)
		return {};
	struct Kept { uint32_t instance, revision; size_t changed; int w, h; std::vector<FloodLand> land; };
	static std::mutex lock;
	static std::deque<Kept> kept;
	const auto [w, h] = t->getNumPlayableTiles();
	{
		std::lock_guard<std::mutex> g(lock);
		for (const Kept& k : kept)
			if (k.instance == t->instanceId && k.revision == t->revision && k.changed == t->changedVertices.size() && k.w == w && k.h == h)
				return k.land;
	}
	std::vector<FloodLand> land = WorkOutFloodLand(t);
	std::lock_guard<std::mutex> g(lock);
	kept.push_front({ t->instanceId, t->revision, t->changedVertices.size(), w, h, land });
	if (kept.size() > 4)
		kept.pop_back();
	return land;
}

static std::vector<FloodLand> WorkOutFloodLand(const Terrain* t)
{
	std::vector<FloodLand> out;
	const auto [w, h] = t->getNumPlayableTiles();
	if (w <= 0 || h <= 0)
		return out;
	const size_t n = (size_t)w * h;
	std::vector<float> ground(n), level(n, -1e30f);
	std::vector<uint8_t> water(n), steps(n, 255);
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++) {
			const TerrainTile* tile = t->getPlayableTile(x, z);
			water[(size_t)z * w + x] = tile && tile->fullOfWater;
			ground[(size_t)z * w + x] = t->getHeight(x * 5.0f + 2.5f, z * 5.0f + 2.5f);
		}
	const int dx[4] = { 1, -1, 0, 0 }, dz[4] = { 0, 0, 1, -1 };
	auto fits = [&](size_t i, float lvl) { return ground[i] - lvl < 4.0f && ground[i] - lvl > -1.5f; };
	std::deque<int> queue;
	// the shores: land beside water
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++) {
			const size_t i = (size_t)z * w + x;
			if (water[i])
				continue;
			for (int k = 0; k < 4; k++) {
				const int ax = x + dx[k], az = z + dz[k];
				if (ax < 0 || az < 0 || ax >= w || az >= h || !water[(size_t)az * w + ax])
					continue;
				const float lvl = t->getPlayableTile(ax, az)->waterLevel;
				if (fits(i, lvl) && lvl > level[i]) {
					level[i] = lvl;
					steps[i] = 1;
				}
			}
			if (steps[i] == 1)
				queue.push_back((int)i);
		}
	// outwards (a tile reached again with higher water spreads again)
	while (!queue.empty()) {
		const int i = queue.front();
		queue.pop_front();
		if (steps[i] >= 10)
			continue;
		const int x = i % w, z = i / w;
		for (int k = 0; k < 4; k++) {
			const int ax = x + dx[k], az = z + dz[k];
			if (ax < 0 || az < 0 || ax >= w || az >= h)
				continue;
			const size_t j = (size_t)az * w + ax;
			if (water[j] || !fits(j, level[i]) || level[j] >= level[i])
				continue;
			level[j] = level[i];
			steps[j] = (uint8_t)(steps[i] + 1);
			queue.push_back((int)j);
		}
	}
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++) {
			const size_t i = (size_t)z * w + x;
			if (level[i] < -1e29f)
				continue;
			const float low = std::min({ t->getVertex(t->edge + x, t->edge + z), t->getVertex(t->edge + x + 1, t->edge + z),
				t->getVertex(t->edge + x, t->edge + z + 1), t->getVertex(t->edge + x + 1, t->edge + z + 1) });
			out.push_back({ x, z, level[i], ground[i], low });
		}
	return out;
}

SunDay SunDayAt(float latitudeDeg, float declinationDeg)
{
	SunDay d;
	const float lat = std::clamp(latitudeDeg, -75.0f, 75.0f) * PI / 180.0f;
	// (south of the equator the game's summer is the south's: the declination turned with it)
	const float decl = (latitudeDeg < 0.0f ? -declinationDeg : declinationDeg) * PI / 180.0f;
	const float h0 = dm::acos(std::clamp(-dm::tan(lat) * dm::tan(decl), -1.0f, 1.0f));
	d.dayHours = h0 * 24.0f / PI;
	d.noonDeg = 90.0f - std::abs(latitudeDeg - (latitudeDeg < 0.0f ? -declinationDeg : declinationDeg));
	for (int i = 0; i <= 24; i++) {
		const float h = (i / 24.0f - 0.5f) * 2.0f * PI;
		d.heightDeg[i] = dm::asin(std::clamp(dm::sin(lat) * dm::sin(decl) + dm::cos(lat) * dm::cos(decl) * dm::cos(h), -1.0f, 1.0f)) * 180.0f / PI;
	}
	return d;
}

SunState ComputeSun(float dayFraction, float yearFraction, bool seasons, float cloudCover, float moonAge, float latitudeDeg)
{
	SunState sun;
	// at the map's latitude (47 degrees north where it sets none); the sun's declination over the
	// year: the equinoxes in the middle of spring and autumn, the solstices in the middle of summer
	// and winter (with the seasons' temperatures). At 47 north the noon sun stands 66 degrees high
	// at midsummer and 20 at midwinter and the days last 15.7 and 8.3 hours of the day's length; a
	// mild 10 degrees without seasons. South of the equator the declination turns with the
	// latitude: the game's summer stays the long days, its noon sun in the north.
	const float lat = std::clamp(latitudeDeg, -75.0f, 75.0f) * PI / 180.0f;
	const float hemi = latitudeDeg < 0.0f ? -1.0f : 1.0f;
	const float decl = hemi * (seasons ? 23.4f * dm::sin(2.0f * PI * (yearFraction - 0.125f)) : 10.0f) * PI / 180.0f;
	const float h = (dayFraction - 0.5f) * 2.0f * PI;
	// the moon: its elongation, how far east of the sun it has moved along the ecliptic (0 new,
	// half a turn full), so it rises and sets that much later; its declination the sun's at that
	// place on the ecliptic (with the seasons: the full moon high in winter, low in summer). Its
	// hour angle lags the sun's by the elongation.
	const float elong = 2.0f * PI * moonAge;
	// (without the seasons the sun's fixed 10 degrees as a point of the ecliptic: the full moon
	// opposite it at -10, the whole disc lit)
	const float moonDecl = hemi * (seasons ? 23.4f * dm::sin(2.0f * PI * (yearFraction - 0.125f) + elong) : 10.0f * dm::cos(elong)) * PI / 180.0f;
	const float hm = h - elong;
	// in a frame of east, south, up
	auto atDecl = [&](float hourAngle, float decl) {
		const float up = dm::sin(lat) * dm::sin(decl) + dm::cos(lat) * dm::cos(decl) * dm::cos(hourAngle);
		const float east = -dm::cos(decl) * dm::sin(hourAngle);
		const float south = -(dm::cos(lat) * dm::sin(decl) - dm::sin(lat) * dm::cos(decl) * dm::cos(hourAngle));
		return Vector3(east, up, south);
	};
	auto at = [&](float hourAngle) { return atDecl(hourAngle, decl); };
	const Vector3 s = at(h);
	const Vector3 mTrue = atDecl(hm, moonDecl);
	sun.elevation = s.y;
	sun.sunTrue = s.normal();
	sun.moonTrue = mTrue.normal();
	// the moon's light: its lit part (none at new moon), and only while it is up
	sun.moonAge = moonAge;
	sun.moonLit = MoonLitFraction(moonAge);
	sun.moonLight = sun.moonLit * Smoothstep(-0.03f, 0.12f, mTrue.y);
	sun.daylight = Smoothstep(-0.10f, 0.20f, s.y);
	// Sunrise and sunset by the season (the hour angle where the sun crosses the horizon at this
	// declination: in winter later and earlier, in summer earlier and later), in the day's hours.
	// The shadows' light by the clock around them (the play test: they jumped at 6 in spring):
	// the moon's fades out from 2 to 1 hours before sunrise, the sun's in from 1 hour before to
	// sunrise; at dusk the sun's out from sunset to 1 hour after, the moon's in from 1 to 2 hours
	// after. The light's direction changes from one to the other while both are faded out.
	const float h0 = dm::acos(std::clamp(-dm::tan(lat) * dm::tan(decl), -1.0f, 1.0f));
	const float hour = dayFraction * 24.0f, rise = 12.0f - h0 * 12.0f / PI, set = 12.0f + h0 * 12.0f / PI;
	auto around = [](float x) { x = std::fmod(x + 12.0f, 24.0f); if (x < 0) x += 24.0f; return x - 12.0f; }; // -12..12 hours
	const float fromRise = around(hour - rise), fromSet = around(hour - set);
	const bool sunLights = hour >= rise - 1.0f && hour <= set + 1.0f;
	sun.sunrise = rise;
	sun.sunset = set;
	// the moon (opposite the sun when full), at least a little up, for the night's shadows
	Vector3 dir = s;
	if (!sunLights) {
		Vector3 m = mTrue;
		m.y = std::max(m.y, 0.25f);
		dir = m;
	}
	dir.y = std::max(dir.y, 0.05f);
	sun.direction = dir.normal();
	// colours: white high up, warm low down, a pale blue moon
	const float warm = Smoothstep(0.0f, 0.45f, s.y);
	const float dayCol[3] = { 1.0f, 0.62f + 0.38f * warm, 0.38f + 0.62f * warm };
	// The moon's light by its phase and height, and the night sky's with it: most of the night's
	// ambient light is the moonlit sky, so a moonless night is about half as light and has no
	// direct light (the play test of 2026-11-10: the sky's unchanged ambient, stronger than the
	// moon's direct light, hid the phase; then 12% down, a little too bright, 2026-11-11; the
	// moonless night darker, 0.36 of the day's sky light instead of 0.5, the phases between by
	// their light, the full moon's kept)
	const float moonCol[3] = { 0.23f * sun.moonLight, 0.27f * sun.moonLight, 0.40f * sun.moonLight };
	const float skyMoon = 0.36f + 0.56f * sun.moonLight;
	const float ambDay[3] = { 1.0f, 0.92f + 0.08f * warm, 0.85f + 0.15f * warm };
	const float ambNight[3] = { 0.30f * skyMoon, 0.35f * skyMoon, 0.50f * skyMoon };
	sun.moon = 1.0f - sun.daylight;
	sun.skyLightScale = 1.0f + (skyMoon - 1.0f) * sun.moon;
	const float sunDim = 1.0f - 0.6f * cloudCover, ambDim = 1.0f - 0.2f * cloudCover;
	// the light's direction jumps from the sun to the moon at daylight 0.5 (and back at dawn):
	// the direct light, and with it every shadow (ray-traced, the shadow maps', the clouds'),
	// fades out before the jump and in after it, the sky's light alone in between
	sun.shadowFade = sunLights ? std::min(Smoothstep(-1.0f, 0.0f, fromRise), Smoothstep(1.0f, 0.0f, fromSet))
		: std::min(Smoothstep(-1.0f, -2.0f, fromRise), Smoothstep(1.0f, 2.0f, fromSet));
	for (int c = 0; c < 3; c++) {
		sun.colour[c] = (moonCol[c] + (dayCol[c] - moonCol[c]) * sun.daylight) * sunDim * sun.shadowFade;
		sun.ambient[c] = (ambNight[c] + (ambDay[c] - ambNight[c]) * sun.daylight) * ambDim;
	}
	if (s.y > -0.07f) {
		sun.cloudDirection = s.normal();
		const float up = Smoothstep(-0.07f, 0.0f, s.y);
		// (not dimmed by the cover: that is the ground's, under them) and not warm: the cloud
		// shaders redden it themselves by the air it passes (DuskTint); the warm day colour on top
		// of that reddened the dawn and dusk clouds twice, to a deep red (the play test of
		// 2026-11-11), so a neutral light of the warm colour's brightness
		const float grey = 0.3f * dayCol[0] + 0.59f * dayCol[1] + 0.11f * dayCol[2];
		for (int c = 0; c < 3; c++)
			sun.cloudColour[c] = grey * up;
	}
	else {
		Vector3 m = mTrue;
		m.y = std::max(m.y, 0.25f);
		sun.cloudDirection = m.normal();
		const float up = Smoothstep(-0.07f, -0.14f, s.y);
		for (int c = 0; c < 3; c++)
			sun.cloudColour[c] = moonCol[c] * sunDim * up;
	}
	return sun;
}

float DiurnalShape(float hour, float sunrise)
{
	const float coldest = sunrise - 0.5f, warmest = 14.5f;
	const float rise = std::clamp(warmest - coldest, 4.0f, 20.0f); // the morning's hours
	float h = hour - coldest;
	h -= 24.0f * std::floor(h / 24.0f); // hours since the coldest, 0..24
	if (h < rise)
		return -dm::cos(PI * h / rise);
	return dm::cos(PI * (h - rise) / (24.0f - rise));
}

float DiurnalAmplitude(float yearFraction, bool seasons, float cloudCover, float fog)
{
	float a = 6.0f;
	if (seasons) {
		// through the seasons' middles (spring 6, summer 7, autumn 5, winter 4.5), as their means
		static const float swing[4] = { 6.0f, 7.0f, 5.0f, 4.5f };
		const float x = yearFraction * 4.0f - 0.5f;
		const int i = (int)std::floor(x);
		const float f = x - i;
		const float lo = swing[(i % 4 + 4) % 4], hi = swing[((i + 1) % 4 + 4) % 4];
		a = lo + (hi - lo) * (1.0f - dm::cos(PI * f)) * 0.5f;
	}
	return a * (1.0f - 0.6f * std::clamp(cloudCover, 0.0f, 1.0f)) * (1.0f - 0.4f * std::clamp(fog, 0.0f, 1.0f));
}

float ConvertTemperature(float c, int scale)
{
	return scale == 1 ? c * 9.0f / 5.0f + 32.0f : scale == 2 ? c + 273.15f : c;
}

std::string FormatTemperature(float c, int scale)
{
	char buf[32];
	snprintf(buf, sizeof(buf), scale == 2 ? "%.0f K" : scale == 1 ? "%.0f \xC2\xB0""F" : "%.0f \xC2\xB0""C", ConvertTemperature(c, scale));
	return buf;
}

void NightSight::rebuild(CommonGameState* gs)
{
	if (!gs->terrain || !gs->gameSet) {
		width = height = 0;
		lit.clear();
		return;
	}
	const auto [aw, ah] = gs->terrain->getPlayableArea();
	width = (int)std::ceil(aw / BLOCK);
	height = (int)std::ceil(ah / BLOCK);
	lit.assign((size_t)width * height, 0);
	auto mark = [&](const Vector3& p, float radius) {
		const int bx0 = std::max(0, (int)((p.x - radius) / BLOCK)), bx1 = std::min(width - 1, (int)((p.x + radius) / BLOCK));
		const int bz0 = std::max(0, (int)((p.z - radius) / BLOCK)), bz1 = std::min(height - 1, (int)((p.z + radius) / BLOCK));
		for (int bz = bz0; bz <= bz1; bz++)
			for (int bx = bx0; bx <= bx1; bx++) {
				// the block's nearest point to p within the radius
				const float nx = std::clamp(p.x, bx * BLOCK, (bx + 1) * BLOCK), nz = std::clamp(p.z, bz * BLOCK, (bz + 1) * BLOCK);
				if ((nx - p.x) * (nx - p.x) + (nz - p.z) * (nz - p.z) <= radius * radius)
					lit[bz * width + bx] = 1;
			}
	};
	for (const auto& [id, obj] : gs->idmap) {
		if (!obj || obj->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || (obj->flags & CommonGameObject::fTerminated))
			continue;
		const std::string& name = obj->blueprint->name;
		if (name.size() >= 10 && name.compare(name.size() - 10, 10, "Foundation") == 0)
			continue;
		mark(obj->position, 20.0f);
	}
	static thread_local const GameSet* aliasSet = nullptr;
	static thread_local int burning = -1;
	if (aliasSet != gs->gameSet.get()) {
		aliasSet = gs->gameSet.get();
		burning = gs->gameSet->aliases.names.getIndex("Burning Buildings");
	}
	if (burning >= 0)
		if (auto it = gs->aliases.find(burning); it != gs->aliases.end())
			for (const CmnGORef& ref : it->second)
				if (CommonGameObject* b = gs->findObject(ref.objid))
					mark(b->position, 40.0f);
}
