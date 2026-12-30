// wkbai - the client's day and night, seasons and weather: the sun and the scene's grade from
// the server's state, the HUD's readout, the rain, snow and lightning drawn (Environment.h)
// Licensed under the GNU General Public License 3

#include "EnvironmentView.h"
#include <functional>
#include "AmbientAudio.h"
#include "../Climate.h"
#include "../FogKinds.h"
#include "../client.h"
#include "../terrain.h"
#include "../scene.h"
#include "../tags.h"
#include "../gameset/GameObjBlueprint.h"
#include "../gameset/gameset.h"
#include "../Camera.h"
#include "../gfx/renderer.h"
#include "../gfx/bitmap.h"
#include "../gfx/RenderSettings.h"
#include "../gfx/DiligentWaterfalls.h"
#include "../SoundPlayer.h"
#include "../Wind.h"
#include "../Tide.h"
#include "../Localization.h"
#include "../server.h"
#include "../imgui/imgui.h"
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <cfloat>
#include <cstdlib>
#include <cmath>
#include <cstdio>
#include <memory>
#include <unordered_map>
#include <chrono>
#include <future>

namespace {
	// the map's own sun and fog, put back when the environment goes
	struct MapLook { const Terrain* terrain = nullptr; Vector3 sun; uint32_t sunColor = 0, fogColor = 0; bool changed = false; };
	MapLook g_mapLook;
	uint32_t g_lightningSeen = 0;
	bool g_lightningKnown = false;
	uint64_t g_flashStart = 0;
	// the share of the precipitation and lightning drawn: the front's arrival, while the cloud
	// renderer sets it (else all of it)
	float PrecipitationShown()
	{
		if (g_cloudFrontArrivalTicks == 0 || SDL_GetTicksNS() - g_cloudFrontArrivalTicks > 500000000ull)
			return 1.0f;
		return std::clamp(g_cloudFrontArrival, 0.0f, 1.0f);
	}
	Vector3 g_boltPos;
	uint32_t g_boltSeed = 0;

	uint32_t Scale(uint32_t colour, const float* by) {
		uint32_t out = 0;
		for (int c = 0; c < 3; c++) {
			const float v = ((colour >> (16 - 8 * c)) & 255) * by[c];
			out |= (uint32_t)std::clamp((int)std::lround(v), 0, 255) << (16 - 8 * c);
		}
		return out;
	}
	float Hash(uint32_t n) {
		n = (n << 13) ^ n;
		n = n * (n * n * 15731u + 789221u) + 1376312589u;
		return (float)(n & 0x7fffffffu) / (float)0x7fffffff;
	}
	// A strike's light over its time (seconds, 0 to 1): one to three return strokes down the same
	// channel, each there at once and gone again in a twentieth of a second, the channel glowing on
	// between them, the last one's fading slowest. From the strike's seed: no two flicker alike.
	// (never more than three flashes within a second: more can harm people sensitive to flicker)
	float StrikeLight(uint32_t seed, float t) {
		const int strokes = 1 + std::min(2, (int)(Hash(seed + 101u) * 3.6f)); // (mostly two or three)
		float light = 0.0f, at = 0.0f;
		for (int i = 0; i < strokes && t >= at; i++) {
			const float power = i == 0 ? 1.0f : 0.45f + 0.5f * Hash(seed + 110u + i);
			const float s = t - at;
			light = std::max(light, power * (0.7f * std::exp(-s / (i == strokes - 1 ? 0.12f : 0.05f)) + 0.3f * std::exp(-s / 0.17f)));
			at += 0.07f + 0.12f * Hash(seed + 120u + i);
		}
		return light > 0.03f ? light : 0.0f;
	}
}

// The wind drawn (Wind.h, g_wind): the server's (once a game second) eased between its messages,
// this frame's gust on it, and its clocks. Without the lobby's wind the fixed one from before,
// steady. Every frame, whatever the day and night and the seasons.
static void UpdateWindView(Client* client)
{
	WindView& w = g_wind;
	static uint64_t last = 0;
	const uint64_t now = SDL_GetTicksNS();
	const float dt = last != 0 ? std::min((now - last) / 1e9f, 0.25f) : 0.0f;
	last = now;
	const bool on = client->windActive;
	if (!on) {
		w.dir = Vector3(WIND_DEFAULT_X, 0.0f, WIND_DEFAULT_Z);
		w.speed = WIND_REFERENCE_SPEED;
		w.gustiness = 0.0f;
		w.gust = 1.0f;
	}
	else {
		const WindState& s = client->wind;
		if (!w.on) { // (its first message: at once)
			w.dir = s.direction();
			w.speed = s.speed;
			w.gustiness = s.gustiness;
		}
		else {
			const float k = 1.0f - std::exp(-dt / 1.5f);
			Vector3 d = w.dir + (s.direction() - w.dir) * k;
			w.dir = d.sqlen2xz() > 1e-6f ? d.normal() : s.direction();
			w.speed += (s.speed - w.speed) * k;
			w.gustiness += (s.gustiness - w.gustiness) * k;
		}
		const float seconds = (float)std::fmod(now / 1e9, 86400.0);
		w.gust = WindGust(seconds, w.gustiness, (uint32_t)client->environmentSettings.windSeed * 2654435761u);
	}
	w.on = on;
	w.prevailing = on ? WindPrevailing(client->environmentSettings) : Vector3(WIND_DEFAULT_X, 0.0f, WIND_DEFAULT_Z);
	const float v = w.now();
	w.driftX = std::fmod(w.driftX + w.dir.x * v * dt, 100000.0);
	w.driftZ = std::fmod(w.driftZ + w.dir.z * v * dt, 100000.0);
	w.along = std::fmod(w.along + v * dt, 100000.0);
	// the wind field's still part (WindShelterMap: the lee of hills, woods and buildings), for the
	// grass's Field level: again for a new map, when the wind has turned 10 degrees, every 10 s
	// (gathered here, worked out on a worker thread: 7 ms for a 128-tile map, a dropped frame every
	// 10 s on the main thread; the gathering 0.3 ms)
	static std::future<WindShelterMap> pendingShelter;
	if (pendingShelter.valid() && pendingShelter.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
		WindShelterMap m = pendingShelter.get();
		m.revision = g_windShelter.revision + 1;
		g_windShelter = std::move(m);
	}
	if (on && g_renderSettings.grassWind >= 2 && client->terrain && !pendingShelter.valid()) {
		static const Terrain* shelterFor = nullptr;
		static uint64_t shelterAt = 0;
		if (shelterFor != client->terrain || w.dir.dot(g_windShelter.dir) < 0.985f || now - shelterAt > 10000000000ull) {
			const uint64_t t0 = SDL_GetTicksNS();
			WindShelterInput in = GatherWindShelter(client, w.dir);
			static bool told = false;
			if (!told) {
				told = true;
				printf("wind field: gathered %d x %d tiles in %.2f ms\n", in.width, in.height, (SDL_GetTicksNS() - t0) / 1e6);
			}
			pendingShelter = std::async(std::launch::async, [in = std::move(in)]() { WindShelterMap m; ComputeWindShelter(in, m); return m; });
			shelterFor = client->terrain;
			shelterAt = now;
		}
	}
	const Vector3 pv = w.particle();
	w.particleX = std::fmod(w.particleX + pv.x * dt, 100000.0);
	w.particleZ = std::fmod(w.particleZ + pv.z * dt, 100000.0);
	w.flagClock = std::fmod(w.flagClock + dt * w.flagRate(), 3600.0);
	// the trees' sway: a little quicker in a strong wind (their own swing stays slow)
	w.swayClock = std::fmod(w.swayClock + dt * (0.7f + 0.03f * v), 3600.0);
}

// The tide (Tide.h): its map of the client's terrain (again for a new terrain or new settings),
// the regions' levels at the client's own game time, onto the client's terrain (not a local
// server's: the server sets its own once a game second)
static void UpdateTideView(Client* client)
{
	TideView& v = g_tide;
	Terrain* t = client->terrain;
	const bool shared = Server::instance && Server::instance->terrain == t;
	if (!client->tideActive || !t) {
		if (v.map && t && !shared && t->tide)
			t->tide.reset();
		v = TideView();
		return;
	}
	const EnvironmentSettings& es = client->environmentSettings;
	// (again only when what the map is made of changed: its ranges and lags. The server sends the
	// tide's settings with every change in the F9 panel (the clock, the moon, the weather...), and
	// each new map also made the terrain renderer build its own again: a hang after every click,
	// the play test of 2026-11-29)
	static std::vector<float> mapKey;
	std::vector<float> key = { es.tideRange, es.tideLag };
	for (int r = 0; r < 8; r++) {
		key.push_back(es.tideRegionRange[r]);
		key.push_back(es.tideRegionLag[r]);
	}
	// (the terrain's open sea kept for the next map of it: a new range in the panel builds the map
	// again, the flow solve under it not)
	static std::vector<uint8_t> seaCache;
	if (!v.map || v.terrainInstance != t->instanceId || (v.serial != client->tideSerial && key != mapKey)) {
		if (v.terrainInstance != t->instanceId)
			seaCache.clear();
		v.map = std::make_shared<TideMap>(BuildTideMap(t, es, nullptr, &seaCache));
		v.terrainInstance = t->instanceId;
		mapKey = key;
	}
	v.serial = client->tideSerial;
	v.on = v.map->any();
	const float time = client->timeManager.currentTime;
	TideShapes(*v.map, es, time, v.shape);
	for (int r = 0; r < TIDE_REGIONS; r++) {
		v.range[r] = r < v.map->regions ? v.map->range[r] : 0.0f;
		v.level[r] = v.range[r] * v.shape[r];
		v.rate[r] = r < v.map->regions ? v.range[r] * TideShapeRate(es, time, v.map->lag[r]) : 0.0f;
	}
	v.spring = TideSpringFactor(es, time);
	// (the next turns: worked out twice a second, a search over a day)
	static uint64_t turnsAt = 0;
	if (const uint64_t ticks = SDL_GetTicks(); ticks - turnsAt > 500) {
		turnsAt = ticks;
		v.nextHigh = TideNextTurn(es, time, v.map->lag[0], true);
		v.nextLow = TideNextTurn(es, time, v.map->lag[0], false);
	}
	if (!shared) {
		t->tide = v.on ? v.map : nullptr;
		std::copy(std::begin(v.shape), std::end(v.shape), t->tideShape);
	}
}

void UpdateEnvironmentView(Client* client, Scene* scene)
{
	UpdateWindView(client);
	UpdateTideView(client);
	Terrain* terrain = client->terrain;
	if (g_mapLook.terrain != terrain) {
		g_mapLook = MapLook();
		g_mapLook.terrain = terrain;
		if (terrain) {
			g_mapLook.sun = terrain->sunVector;
			g_mapLook.sunColor = terrain->sunColor;
			g_mapLook.fogColor = terrain->fogColor;
		}
		g_lightningKnown = false;
	}
	if (!client->environmentActive || !terrain) {
		if (g_mapLook.changed && terrain) {
			terrain->sunVector = g_mapLook.sun;
			terrain->sunColor = g_mapLook.sunColor;
			terrain->fogColor = g_mapLook.fogColor;
			g_mapLook.changed = false;
		}
		g_environment = EnvironmentView();
		g_fogGrid.on = false;
		g_environment.wind = g_wind.particle();
		if (client->environmentSkyKnown && terrain) {
			g_environment.skyWeather = client->environmentSettings.skyWeather;
			g_environment.skyCover = client->environmentSettings.skyCover / 100.0f;
		}
		return;
	}
	const EnvironmentSettings& es = client->environmentSettings;
	const EnvironmentState& st = client->environment;
	EnvironmentView& v = g_environment;
	v.active = true;
	v.wind = g_wind.particle();
	// day and night without the seasons: the game's sky (the server's weather stays clear)
	v.skyWeather = es.seasons ? -1 : es.skyWeather;
	v.skyCover = es.skyCover / 100.0f;
	// the clock from the client's own time (smooth between the server's updates)
	const float t = client->timeManager.currentTime;
	v.dayFraction = EnvDayFraction(es, t);
	v.yearFraction = EnvYearFraction(es, t);
	// the rest eased towards the server's state (it comes once a second)
	auto ease = [](float& x, float target) { x += (target - x) * 0.05f; };
	v.weather = es.seasons ? st.weather : -1;
	// the spell's cloud cover; the sun dimmed by it (the server's cover the kind's, more or less
	// as far as this one is from the middle of the kind's range)
	float coverShift = 0.0f;
	if (v.weather >= 0) {
		float centre = 0.0f;
		const float random = WeatherCoverFor(v.weather, client->environmentWeatherEnds, &centre);
		v.weatherCover = es.weatherCover >= 0 ? es.weatherCover / 100.0f : random;
		coverShift = v.weatherCover - centre;
		v.weatherBanks = es.weatherBanks >= 0 ? es.weatherBanks / 100.0f : WeatherBanksFor(v.weather, client->environmentWeatherEnds);
	}
	else {
		v.weatherCover = -1.0f;
		v.weatherBanks = 1.0f;
	}
	const float stCloud = std::clamp(st.cloudCover + coverShift, 0.0f, 1.0f);
	// the air's humidity: the weather's, the season's shift, dew from night to mid-morning, the
	// wet ground; eased like the rest
	{
		static const float byWeather[WEATHER_COUNT] = { 0.40f, 0.55f, 0.85f, 0.95f, 0.80f, 1.0f, 0.70f, 0.75f, 0.15f, 0.10f, 0.75f, 0.90f, 0.45f };
		static const float bySeason[4] = { 0.05f, -0.10f, 0.10f, 0.0f }; // spring, summer, autumn, winter
		float h = v.weather >= 0 ? byWeather[v.weather] : 0.45f;
		// while a weather front passes (the volumetric clouds' front, g_cloudFrontArrival below
		// 1 at the camera) the more humid of both weathers: rain coming in or clearing leaves
		// moist air under the broken clouds between them (the server's weather changes at once,
		// the clouds come later)
		static int weatherNow = -1, weatherBefore = -1;
		if (v.weather != weatherNow) {
			weatherBefore = weatherNow;
			weatherNow = v.weather;
		}
		if (weatherBefore >= 0 && v.weather >= 0 && g_cloudFrontArrival < 0.999f)
			h = std::max(h, byWeather[weatherBefore]);
		if (es.seasons)
			h += bySeason[std::clamp((int)st.season, 0, 3)];
		const float hour = EnvDayFraction(es, client->timeManager.currentTime) * 24.0f;
		h += 0.18f * (hour < 5.0f ? 0.6f : hour < 7.0f ? 0.6f + 0.4f * (hour - 5.0f) / 2.0f : 1.0f - std::clamp((hour - 7.0f) / 4.0f, 0.0f, 1.0f))
			+ 0.08f * std::clamp((hour - 19.0f) / 3.0f, 0.0f, 1.0f); // dew: before dawn, the morning, the evening
		h += 0.12f * st.wetness;
		h = std::clamp(h, 0.0f, 1.0f);
		static bool humidityKnown = false;
		if (!humidityKnown || !g_lightningKnown)
			v.humidity = h;
		else
			v.humidity += (h - v.humidity) * 0.01f;
		humidityKnown = true;
		v.humidityShift = std::clamp(v.humidity - (v.weather >= 0 ? byWeather[v.weather] : 0.45f), -0.3f, 0.3f);
	}
	if (!g_lightningKnown) {
		v.cloudCover = stCloud; v.rain = st.rain; v.snowfall = st.snowfall; v.fog = st.fog;
		v.wetness = st.wetness; v.snowCover = st.snowCover; v.ice = st.ice; v.waterRise = st.waterRise;
		v.severity = st.severity;
	}
	ease(v.cloudCover, stCloud);
	ease(v.rain, st.rain);
	ease(v.snowfall, st.snowfall);
	const float shown = PrecipitationShown();
	v.rainShown = v.rain * shown;
	v.snowShown = v.snowfall * shown;
	ease(v.fog, st.fog);
	// the local fogs (FogKinds.h): their own eased copy, and the grid the shaders draw them from,
	// worked out again up to ten times a second while something changes
	static EnvironmentState fogs;
	static const Terrain* fogsOf = nullptr;
	const FogMap* fogMap = st.fogKinds ? PrepareFogMap(terrain) : nullptr;
	const bool fogBanks = fogMap && g_renderSettings.fogMap && g_renderSettings.airFog;
	float thinFog = 0.0f; // without the banks: a low layer all over, about as strong as half of them
	if (!fogMap) {
		g_fogGrid.on = false;
		fogsOf = nullptr;
	}
	else {
		static uint64_t filled = 0;
		static float last[5] = {};
		const bool snap = fogsOf != terrain || !g_lightningKnown;
		float* const mine[5] = { &fogs.morningFog, &fogs.seaFog, &fogs.seaReach, &fogs.hillFog, &fogs.cloudBase };
		const float theirs[5] = { st.morningFog, st.seaFog, st.seaReach, st.hillFog, st.cloudBase };
		static const float SMALL[5] = { 0.002f, 0.002f, 0.5f, 0.002f, 0.2f };
		bool changed = snap;
		for (int i = 0; i < 5; i++) {
			if (snap)
				*mine[i] = theirs[i];
			else
				ease(*mine[i], theirs[i]);
			if (theirs[i] <= 0.0f && *mine[i] < SMALL[i])
				*mine[i] = theirs[i];
			changed |= std::fabs(*mine[i] - last[i]) >= SMALL[i] || (*mine[i] == 0.0f) != (last[i] == 0.0f);
		}
		fogsOf = terrain;
		if (!fogBanks) {
			g_fogGrid.on = false;
			filled = 0;
			thinFog = std::max(fogs.morningFog, 0.8f * fogs.seaFog);
		}
		else if (const uint64_t ms = SDL_GetTicks(); snap || filled == 0 || (changed && ms - filled >= 100)) {
			filled = std::max<uint64_t>(ms, 1);
			for (int i = 0; i < 5; i++)
				last[i] = *mine[i];
			FillFogGrid(g_fogGrid, *fogMap, fogs);
		}
	}
	ease(v.wetness, st.wetness);
	ease(v.snowCover, st.snowCover);
	static const char* testSnow = getenv("WKB_TEST_SNOWCOVER"); // (a test hook: the snow lying, 0-1)
	if (testSnow)
		v.snowCover = (float)atof(testSnow);
	ease(v.ice, st.ice);
	static const char* testIce = getenv("WKB_TEST_ICE"); // (a test hook: the ice, 0-1)
	if (testIce)
		v.ice = (float)atof(testIce);
	ease(v.waterRise, st.waterRise);
	static const bool levelNow = getenv("WKB_LEVEL_NOW") != nullptr; // (test runs: the water at its level at once)
	if (levelNow)
		v.waterRise = st.waterRise;
	v.temperatureC = st.temperatureC;
	static const char* testMoon = getenv("WKB_TEST_MOONAGE"); // (a test hook: the moon's phase, 0-1)
	const float moonAge = testMoon ? (float)atof(testMoon) : es.moonAge(t);
	v.sun = ComputeSun(v.dayFraction, v.yearFraction, es.seasons, v.cloudCover, moonAge, es.latitude);
	// the low clouds' base and growth (the look only): by the air and the day's heating, eased as the
	// humidity; or held
	{
		const float hour = v.dayFraction * 24.0f;
		const float amplitude = DiurnalAmplitude(v.yearFraction, es.seasons, v.cloudCover, v.fog);
		const float mean = v.temperatureC - amplitude * DiurnalShape(hour, v.sun.sunrise);
		v.cloudBaseHeld = es.weatherBase >= 0;
		v.cloudGrowthHeld = es.weatherGrowth >= 0;
		const float base = v.cloudBaseHeld ? (float)es.weatherBase : CloudBaseFor(v.temperatureC, mean, std::clamp(0.30f + 0.68f * v.humidity, 0.2f, 0.985f));
		const float growth = v.cloudGrowthHeld ? es.weatherGrowth / 100.0f : CloudGrowthFor(hour, v.sun.sunrise, amplitude);
		const float k = g_lightningKnown ? 0.02f : 1.0f; // (at once on a new map)
		v.cloudBase += (base - v.cloudBase) * k;
		v.cloudGrowth += (growth - v.cloudGrowth) * k;
	}
	g_renderSettings.cloudsFromAboveScript = client->environmentCloudsAbove; // (a script's hold on the setting)
	// the high veils ahead of the next weather: over the spell's last minutes (the clouds ease them
	// in, UpdateCloudBuffer), or held
	if (v.weather < 0)
		v.veils = 0.0f;
	else if (es.weatherVeils >= 0)
		v.veils = es.weatherVeils / 100.0f;
	else {
		const float left = client->environmentWeatherEnds - t;
		v.veils = WeatherVeilsFor(client->environmentWeatherNext, v.weather) * std::clamp(1.0f - left / WEATHER_VEILS_LEAD_S, 0.0f, 1.0f);
	}
	// a lightning flash's light in the night's air: the haze, the fog, the water's sky and the sky's
	// light on the land blue-white with it (the flash of the frame before: this frame's comes below)
	{
		const float flash = std::max(v.lightningFlash, 0.5f * v.cloudGlow) * (1.0f - v.sun.daylight);
		const float blue[3] = { 0.30f, 0.36f, 0.50f };
		for (int c = 0; c < 3; c++)
			v.sun.ambient[c] += blue[c] * flash;
		v.sun.skyLightScale += 0.8f * flash;
	}
	// the sun's frame: the compass of the minimap (north up: +z, east to the right: +x), so the sun
	// rises in the east, stands in the south at noon and sets in the west, at 47 degrees north
	// as in central Europe (ComputeSun: north-east to south-east by the season). It had followed
	// the map's own sun as south, a different compass on every map (on the continent map it rose
	// in the south, the play test of 2026-11-09).
	const Vector3 south(0.0f, 0.0f, -1.0f), east(1.0f, 0.0f, 0.0f);
	const Vector3& d = v.sun.direction; // (east, up, south)
	terrain->sunVector = (east * d.x + Vector3(0, 1, 0) * d.y + south * d.z).normal();
	auto toWorld = [&](const Vector3& e) { return (east * e.x + Vector3(0, 1, 0) * e.y + south * e.z).normal(); };
	v.sunWorld = toWorld(v.sun.sunTrue);
	v.moonWorld = toWorld(v.sun.moonTrue);
	{
		// the celestial pole: north, as high as the map's latitude (ComputeSun's); south of the
		// equator the south pole, in the south. The sky turns about it with the sun, once a day.
		const float lat = std::abs(es.latitude) * 3.14159265f / 180.0f;
		const Vector3 pole = (south * (es.latitude < 0.0f ? std::cos(lat) : -std::cos(lat)) + Vector3(0, 1, 0) * std::sin(lat)).normal();
		const Vector3 e1 = east, e2 = pole.cross(e1).normal();
		const float a = v.dayFraction * 2.0f * 3.14159265f;
		v.starX = e1 * std::cos(a) + e2 * std::sin(a);
		v.starY = e2 * std::cos(a) - e1 * std::sin(a);
		v.starZ = pole;
	}
	terrain->sunColor = Scale(g_mapLook.sunColor, v.sun.colour);
	g_cloudSunDirection = toWorld(v.sun.cloudDirection);
	g_cloudSunColor = Scale(g_mapLook.sunColor, v.sun.cloudColour);
	// With the Physical sky model the clouds see a low sun from below: high above the ground they
	// see it longer, and once it is under their own horizon its light comes up at their bases
	// (lit from beneath at dawn and dusk, their tops in shade; the play test of 2026-11-09). The
	// light about 2 degrees lower while the sun is low; its strength kept until the sun is 1 degree
	// under the horizon, gone 6 under.
	if (g_renderSettings.skyModel >= 1 && g_renderSettings.sky && g_renderSettings.dynamicClouds >= 3) {
		const float y = v.sun.sunTrue.y;
		if (y > -0.105f && y < 0.25f) {
			Vector3 d = toWorld(v.sun.sunTrue);
			const float low = 1.0f - std::clamp((y - 0.08f) / 0.17f, 0.0f, 1.0f);
			d.y -= 0.035f * low;
			g_cloudSunDirection = d.normal();
			const float t = std::clamp((y + 0.105f) / 0.087f, 0.0f, 1.0f), up = t * t * (3.0f - 2.0f * t);
			const float dayCol[3] = { 0.71f, 0.71f, 0.71f }; // (ComputeSun's cloud light with the sun low: neutral, DuskTint reddens it)
			float col[3];
			for (int c = 0; c < 3; c++)
				col[c] = std::max(v.sun.cloudColour[c], dayCol[c] * up);
			g_cloudSunColor = Scale(g_mapLook.sunColor, col);
		}
	}
	g_cloudSunValid = true;
	{
		// the fog: the map's, in the sky's light, greyer in fog and under clouds
		float grey[3] = { 0.62f, 0.64f, 0.68f };
		const float toGrey = std::clamp(v.fog * 0.8f + v.cloudCover * 0.35f + std::max(v.rainShown, v.snowShown) * 0.3f, 0.0f, 1.0f);
		uint32_t fog = 0;
		for (int c = 0; c < 3; c++) {
			const float map = ((g_mapLook.fogColor >> (16 - 8 * c)) & 255) / 255.0f;
			const float value = (map + (grey[c] - map) * toGrey) * v.sun.ambient[c];
			fog |= (uint32_t)std::clamp((int)std::lround(value * 255.0f), 0, 255) << (16 - 8 * c);
		}
		terrain->fogColor = fog | (g_mapLook.fogColor & 0xFF000000u);
	}
	g_mapLook.changed = true;
	// lightning: a flash and a bolt for each new strike (none for the ones before this client knew)
	if (!g_lightningKnown || st.lightningCount < g_lightningSeen) {
		g_lightningSeen = st.lightningCount;
		g_lightningKnown = true;
	}
	else if (st.lightningCount != g_lightningSeen) {
		g_lightningSeen = st.lightningCount;
		g_flashStart = SDL_GetTicks();
		g_boltPos = st.lightningPos;
		g_boltSeed = st.lightningCount * 7919u;
		AmbientThunder(st.lightningPos); // (its thunder, AmbientAudio.cpp)
	}
	const float since = (SDL_GetTicks() - g_flashStart) / 1000.0f;
	v.lightningFlash = g_flashStart && since < 1.2f ? StrikeLight(g_boltSeed, since) : 0.0f;
	v.lightningFlash *= shown; // (no strike before the storm's clouds)
	v.lightningPos = g_boltPos;
	// Between the strikes the thunderclouds light up from inside, without a bolt (most of a storm's
	// lightning never reaches the ground): every 3 to 11 seconds somewhere in the clouds around,
	// mostly where the player looks. The look only: no strike, nothing the simulation knows of
	{
		// (when the next one comes by the game's time, none while it is paused; its flicker by real time)
		static float glowStart = -10.0f, glowNext = 0.0f, glowPower = 0.0f;
		const float game = CloudOld(13) ? t : client->timeManager.currentTime;
		if (glowNext > game + 12.0f) // (an earlier game's: loaded again)
			glowNext = game;
		static uint32_t glowSeed = 1;
		const float t = SDL_GetTicks() / 1000.0f;
		if (v.active && v.weather == WEATHER_THUNDERSTORM && game >= glowNext) {
			glowSeed = glowSeed * 2654435761u + 77u;
			const float looking = std::atan2(client->camera.direction.z, client->camera.direction.x);
			const float a = looking + (Hash(glowSeed) - 0.5f) * (Hash(glowSeed + 1u) < 0.7f ? 2.0f : 6.2831853f);
			const float d = 250.0f + 1500.0f * Hash(glowSeed + 2u);
			v.cloudGlowPos = client->camera.position + Vector3(std::cos(a), 0.0f, std::sin(a)) * d;
			glowPower = 0.45f + 0.55f * Hash(glowSeed + 3u);
			glowStart = t;
			glowNext = game + 3.0f + 8.0f * Hash(glowSeed + 4u);
			if (shown > 0.5f && Hash(glowSeed + 5u) < 0.35f)
				AmbientCloudThunder(v.cloudGlowPos + Vector3(0.0f, g_cloudBaseDrawn + 200.0f, 0.0f)); // (its rumble)
		}
		const float age = t - glowStart;
		v.cloudGlow = age < 1.2f ? glowPower * StrikeLight(glowSeed, age) * shown : 0.0f;
	}
	// tests (environment variable WKB_TEST_LIGHTNING="seed,distance,flash", each optional): a bolt
	// held that far (75 m) in front of the camera, its shape from the seed (12345), that bright (0.35);
	// a fourth value 1: a flash inside the cloud there instead, no bolt
	static const char* const testBolt = getenv("WKB_TEST_LIGHTNING");
	if (testBolt) {
		unsigned seed = 12345;
		float distance = 75.0f, flash = 0.35f;
		int inside = 0;
		sscanf(testBolt, "%u,%f,%f,%d", &seed, &distance, &flash, &inside);
		const Vector3 ahead = client->camera.position + Vector3(client->camera.direction.x, 0, client->camera.direction.z).normal() * distance;
		v.lightningPos = Vector3(ahead.x, terrain->getHeight(ahead.x, ahead.z), ahead.z);
		v.lightningFlash = inside ? 0.0f : flash;
		v.cloudGlow = inside ? flash : 0.0f;
		v.cloudGlowPos = v.lightningPos;
		g_boltSeed = seed;
	}
	// the grade: darker and paler at night and under heavy cloud, brighter in a flash. With the
	// Physical sky model by the true sun: the day's grade until it reaches the horizon, the night's
	// from 8 degrees under it (by the daylight, 0.38 with the sun on the horizon, a sunset was
	// graded as the early night: dark and grey, the play test of 2026-11-09)
	const bool physicalSky = g_renderSettings.skyModel >= 1 && g_renderSettings.sky && g_renderSettings.dynamicClouds >= 3;
	const float gradeT = std::clamp((v.sun.sunTrue.y + 0.14f) / 0.16f, 0.0f, 1.0f);
	const float gradeLight = physicalSky ? gradeT * gradeT * (3.0f - 2.0f * gradeT) : v.sun.daylight;
	// (a flash lights up the night; by day only a little, the bolt itself stands out. One inside the
	// clouds lights the land a little over half as much)
	v.flashLight = (1.2f - 1.0f * gradeLight) * std::max(v.lightningFlash, 0.6f * v.cloudGlow);
	v.exposure = (0.42f + 0.58f * gradeLight) * (1.0f - 0.18f * v.cloudCover) * (1.0f + v.flashLight);
	v.saturation = (0.50f + 0.50f * gradeLight) * (1.0f - 0.2f * v.fog);
	v.saturation += (0.9f - v.saturation) * std::clamp(v.flashLight / 1.2f, 0.0f, 1.0f) * (1.0f - gradeLight); // (the night's grey grade gives way: a flash is blue)
	v.fogDistance = std::clamp(1.0f - 0.95f * std::max(v.fog, 0.5f * thinFog) - 0.35f * std::max(v.rainShown, v.snowShown * 1.3f), 0.08f, 1.0f);
	// The air (EnvironmentView::Air; the haze-fog-weather concept of 2026-12-14, after the user's
	// play test 18 of 17.9: "should the horizon haze be dependent on the cloud cover (and rain and
	// snow)? ... research what is needed to make the horizon look as realistically as possible").
	// Visibility ~ 3.9 / extinction (Koschmieder): a normal clear day 25-40 km, the cleanest air
	// after rain 60-100 km, summer haze 8-15 km, a heatwave's or a drought's dust less; the
	// aerosol swells with the humidity, f(RH) = (1 - RH)^-0.45 (Zieger et al. 2013: x2.3 at 85%,
	// x3.8 at 95%); rain takes 0.16 R^0.74 per km at R mm/h, snow much more for its water; the
	// fog weather a low layer of 100-300 m visibility at the ground. A strong wind mixes the haze
	// away. All of it eased: the weather's changes come over a minute or so, as the clouds'.
	{
		EnvironmentView::Air& a = v.air;
		a.on = true;
		const float rh = std::clamp(0.30f + 0.68f * v.humidity, 0.2f, 0.985f);
		const int w = v.weather;
		const float season = es.seasons ? v.yearFraction * 4.0f : 0.5f; // 0 spring .. 4 (a smooth year)
		// summer's deeper, hazier air (most in midsummer), winter's clearer (cos over the year,
		// 1 in midsummer: the year fraction's 0.375)
		const float summer = 0.5f + 0.5f * std::cos((season - 1.5f) * 1.5707963f);
		float dry = 0.07f + 0.06f * summer; // per km: 0.07 winter .. 0.13 summer
		if (w == WEATHER_HEATWAVE) dry = 0.35f;
		else if (w == WEATHER_DROUGHT) dry = 0.5f;
		// washed air after rain under a clear or broken sky: the cleanest of all
		if ((w == WEATHER_CLEAR || w == WEATHER_CLOUDY) && v.wetness > 0.2f)
			dry *= 1.0f - 0.35f * std::clamp((v.wetness - 0.2f) / 0.5f, 0.0f, 1.0f);
		const float wind = std::max(g_wind.speed, 0.0f);
		dry /= 1.0f + 0.05f * std::max(wind - 3.0f, 0.0f);
		const float swell = std::min(std::pow(1.0f - rh, -0.45f), 6.5f);
		float haze = dry * swell;
		// the falling rain (mm/h from what is drawn: light ~3, heavy ~25, a cloudburst ~40) and snow
		// (the plain rain's 6 mm/h, a moderate rain: at the downpour's 30 it had veiled its clouds as
		// heavily, the weather matrix of 2026-12-15)
		const float rainRate = (w == WEATHER_HEAVY_RAIN ? 30.0f : w == WEATHER_THUNDERSTORM ? 42.0f : 6.0f) * std::pow(std::clamp(v.rainShown, 0.0f, 1.0f), 1.5f);
		const float precip = (rainRate > 0.01f ? 0.16f * std::pow(rainRate, 0.74f) : 0.0f)
			+ std::clamp(v.snowShown, 0.0f, 1.0f) * (w == WEATHER_BLIZZARD ? 14.0f : 2.5f);
		// the fog weather: the low layer, 12 per km at its full strength (330 m)
		float low = std::clamp(v.fog, 0.0f, 1.0f) * 12.0f;
		float lowHeight = 90.0f;
		if (st.fogKinds) {
			// (with the kinds of fog: from mist, 1.1 km of sight, to dense fog, 140 m; the spell's own depth)
			const float s = std::clamp(v.fog, 0.0f, 1.0f), in = std::clamp(s / 0.2f, 0.0f, 1.0f);
			low = in * in * (3.0f - 2.0f * in) * 3.5f * std::exp(std::max(s - 0.25f, 0.0f) / 0.75f * 2.0794f);
			lowHeight = std::clamp(st.fogDepth, 25.0f, 200.0f);
			if (thinFog * 6.0f > low) { // the morning's or the sea's fog without its banks
				low = thinFog * 6.0f;
				lowHeight = 30.0f;
			}
		}
		// the haze layer's depth: shallower in winter's inversions, deeper on a summer afternoon
		const float hour = v.dayFraction * 24.0f;
		const float afternoon = std::clamp(1.0f - std::abs(hour - 15.0f) / 6.0f, 0.0f, 1.0f);
		const float height = (900.0f + 500.0f * summer) * (1.0f + 0.3f * afternoon * summer);
		auto ease = [](float& x, float target) { x += (target - x) * 0.02f; };
		ease(a.rh, rh);
		ease(a.hazeBeta, (haze + precip) * 1e-3f);
		ease(a.hazeHeight, height);
		ease(a.lowBeta, low * 1e-3f);
		if (st.fogKinds)
			ease(a.lowHeight, lowHeight);
		else
			a.lowHeight = lowHeight;
		// the sky's aerosol: the haze against a normal clear day's (0.1 per km), dust and smoke
		// absorbing (warm: the blue most), the swollen droplets not
		ease(a.mieScale, std::clamp(haze / 0.10f, 0.5f, 8.0f));
		const float dust = w == WEATHER_DROUGHT ? 1.0f : w == WEATHER_HEATWAVE ? 0.5f : 0.0f;
		// (mineral dust's single-scattering albedo about 0.9, a little lower in the blue: as dark as
		// 0.5 in the blue, the drought's sky had gone a dark slate with a brown-grey horizon, the
		// weather matrix of 2026-12-15)
		const float absorb[3] = { 0.1f + 0.04f * dust, 0.1f + 0.1f * dust, 0.1f + 0.22f * dust };
		for (int c = 0; c < 3; c++)
			ease(a.mieAbsorb[c], absorb[c] * (1.0f - 0.5f * std::clamp((rh - 0.7f) / 0.25f, 0.0f, 1.0f)));
	}
	// the land's look by the season, the rivers in floods, the frozen falls: slow changes (a few
	// seconds to a minute), by the real time between frames
	{
		static uint64_t lastTicks = 0;
		const uint64_t ticks = SDL_GetTicks();
		const float dt = lastTicks ? std::min(0.25f, (ticks - lastTicks) / 1000.0f) : 0.0f;
		lastTicks = ticks;
		// a new map or a loaded game: straight to the state (no slow change from nothing)
		static const Terrain* settled = nullptr;
		const bool snap = settled != terrain;
		settled = terrain;
		auto approach = [&](float& x, float target, float perSecond) {
			x = snap ? target : x + std::clamp(target - x, -perSecond * dt, perSecond * dt);
		};
		const int season = es.seasons ? st.season : -1;
		float dry = season == 1 ? 0.25f + 0.08f * st.severity : season == 0 || season == 2 ? 0.05f : 0.0f;
		if (st.weather == WEATHER_HEATWAVE) dry = std::max(dry, 0.85f);
		if (st.weather == WEATHER_DROUGHT) dry = std::max(dry, 0.7f);
		dry = std::clamp(dry - 0.6f * st.wetness, 0.0f, 1.0f);
		approach(v.dryness, dry, 0.02f);
		// autumn: the leaves turn over the first third of autumn and stay, fading in early winter
		float autumn = 0.0f;
		if (es.seasons) {
			const float into = v.yearFraction * 4.0f - std::floor(v.yearFraction * 4.0f);
			const int s = (int)std::floor(v.yearFraction * 4.0f) % 4;
			// in winter the trees still in leaf keep their colours until they drop them (TreeBareInWinter)
			autumn = s == 2 ? std::clamp(into / 0.35f, 0.0f, 1.0f) : s == 3 && into < 0.15f ? 1.0f : 0.0f;
		}
		approach(v.autumn, autumn, 0.05f);
		approach(v.mud, std::clamp(st.waterRise / 1.2f, 0.0f, 1.0f) * 0.85f + 0.1f * std::min(st.rain, 1.0f) * (st.waterRise > 0.2f ? 1.0f : 0.0f), 0.02f);
		// (test runs: the flood's mud at once, WKB_MUD_NOW)
		static const bool mudNow = getenv("WKB_MUD_NOW") != nullptr;
		if (mudNow)
			v.mud = std::clamp(st.waterRise / 1.2f, 0.0f, 1.0f) * 0.85f;
		approach(v.flow, EnvWaterFlowFactor(st.waterRise, st.rain), 0.05f);
		if (st.rain > 0.02f)
			approach(v.wetLook, 1.0f, std::min(st.rain, 1.0f) / 40.0f);
		else
			approach(v.wetLook, 0.0f, 1.0f / 150.0f);
		v.wetLook = std::max(v.wetLook, st.wetness);
		// the falls freeze in a harsh winter's hard cold (below -5 degrees), and thaw above -1
		// and whenever the water itself is frozen (Terrain::waterFrozen, the server's: a falling
		// sheet over ice had kept flowing, the user's play test of 3 Player Fallen City, 2026-11-28)
		const bool waterIced = terrain && terrain->waterFrozen;
		const bool freezing = waterIced || (es.seasons && st.season == 3 && st.severity >= 2 && st.temperatureC < -5.0f);
		const bool thawing = !waterIced && (st.temperatureC > -1.0f || st.season != 3);
		if (freezing)
			approach(v.fallsFrozen, 1.0f, 0.03f);
		else if (thawing || snap)
			approach(v.fallsFrozen, 0.0f, 0.05f);
		v.riverClock = std::fmod(v.riverClock + dt * v.flow, 3600.0f);
		v.fallClock = std::fmod(v.fallClock + dt * (1.0f - v.fallsFrozen) * (0.7f + 0.3f * std::min(v.flow, 2.0f)), 3600.0f);
	}
	if (scene) {
		scene->sunDirection = terrain->sunVector;
		scene->sunColor = terrain->sunColor;
	}
}

// The environment's names in the player's language (the simulation, the packets and the log keep
// the English ones: Environment.cpp, Climate.cpp, Wind.cpp)
std::string LocalNumber(double value, int digits, bool sign)
{
	char buf[48];
	snprintf(buf, sizeof(buf), sign ? "%+.*f" : "%.*f", digits, value);
	std::string out = buf;
	if (const size_t point = out.find('.'); point != std::string::npos)
		out.replace(point, 1, Tr("number.point", "."));
	return out;
}

std::string WeatherText(int weather)
{
	switch (weather) {
	case 0: return Tr("weather.clear", "Clear");
	case 1: return Tr("weather.cloudy", "Cloudy");
	case 2: return Tr("weather.rain", "Rain");
	case 3: return Tr("weather.heavy-rain", "Heavy rain");
	case 4: return Tr("weather.thunderstorm", "Thunderstorm");
	case 5: return Tr("weather.fog", "Fog");
	case 6: return Tr("weather.snow", "Snow");
	case 7: return Tr("weather.blizzard", "Blizzard");
	case 8: return Tr("weather.heatwave", "Heatwave");
	case 9: return Tr("weather.drought", "Drought");
	case 10: return Tr("weather.showers", "Showers");
	case 11: return Tr("weather.sleet", "Sleet");
	case 12: return Tr("weather.gale", "Gale");
	}
	return WeatherName(weather);
}

std::string SeasonText(int climate, int season)
{
	if (ClimateTwoSeasons(climate)) {
		if (season == 1) return Tr("season.dry", "Dry season");
		if (season == 2) return Tr("season.wet", "Wet season");
	}
	switch (((season % 4) + 4) % 4) {
	case 0: return Tr("season.spring", "Spring");
	case 1: return Tr("season.summer", "Summer");
	case 2: return Tr("season.autumn", "Autumn");
	default: return Tr("season.winter", "Winter");
	}
}

std::string MoonPhaseText(int setting)
{
	switch (setting) {
	case 0: return Tr("moon.natural", "Natural");
	case 1: return Tr("moon.new-moon", "New moon");
	case 2: return Tr("moon.waxing-crescent", "Waxing crescent");
	case 3: return Tr("moon.first-quarter", "First quarter");
	case 4: return Tr("moon.waxing-gibbous", "Waxing gibbous");
	case 5: return Tr("moon.full-moon", "Full moon");
	case 6: return Tr("moon.waning-gibbous", "Waning gibbous");
	case 7: return Tr("moon.third-quarter", "Third quarter");
	case 8: return Tr("moon.waning-crescent", "Waning crescent");
	default: return MoonPhaseName(setting);
	}
}

std::string WindSpeedText(float speed)
{
	const std::string name = WindSpeedName(speed);
	if (name == "calm") return Tr("wind.calm", "calm");
	if (name == "light air") return Tr("wind.light-air", "light air");
	if (name == "light breeze") return Tr("wind.light-breeze", "light breeze");
	if (name == "gentle breeze") return Tr("wind.gentle-breeze", "gentle breeze");
	if (name == "moderate breeze") return Tr("wind.moderate-breeze", "moderate breeze");
	if (name == "fresh breeze") return Tr("wind.fresh-breeze", "fresh breeze");
	if (name == "strong breeze") return Tr("wind.strong-breeze", "strong breeze");
	if (name == "near gale") return Tr("wind.near-gale", "near gale");
	if (name == "gale") return Tr("wind.gale", "gale");
	if (name == "strong gale") return Tr("wind.strong-gale", "strong gale");
	if (name == "storm") return Tr("wind.storm", "storm");
	return name;
}

std::string CompassText(const std::string& point)
{
	if (point == "N") return Tr("compass.n", "N");
	if (point == "NNE") return Tr("compass.nne", "NNE");
	if (point == "NE") return Tr("compass.ne", "NE");
	if (point == "ENE") return Tr("compass.ene", "ENE");
	if (point == "E") return Tr("compass.e", "E");
	if (point == "ESE") return Tr("compass.ese", "ESE");
	if (point == "SE") return Tr("compass.se", "SE");
	if (point == "SSE") return Tr("compass.sse", "SSE");
	if (point == "S") return Tr("compass.s", "S");
	if (point == "SSW") return Tr("compass.ssw", "SSW");
	if (point == "SW") return Tr("compass.sw", "SW");
	if (point == "WSW") return Tr("compass.wsw", "WSW");
	if (point == "W") return Tr("compass.w", "W");
	if (point == "WNW") return Tr("compass.wnw", "WNW");
	if (point == "NW") return Tr("compass.nw", "NW");
	if (point == "NNW") return Tr("compass.nnw", "NNW");
	return point;
}

// the tide's part of the HUD's line (Tide.h): which way it goes, the next turn, springs or neaps
static std::string TideHudText()
{
	if (!g_tide.on)
		return std::string();
	const bool rising = g_tide.rate[0] > 0.0f;
	const std::string hours = LocalNumber(rising ? g_tide.nextHigh : g_tide.nextLow, 1);
	std::string out = rising ? Tr("tide.rising", "Tide rising, high in {hours} h", { { "hours", hours } })
		: Tr("tide.falling", "Tide falling, low in {hours} h", { { "hours", hours } });
	if (g_tide.spring > 0.85f)
		out += " " + Tr("tide.springs", "(springs)");
	else if (g_tide.spring < 0.5f)
		out += " " + Tr("tide.neaps", "(neaps)");
	return out;
}

std::string EnvironmentHudText(Client* client)
{
	if (!client)
		return std::string();
	if (!client->environmentActive || !g_environment.active)
		return TideHudText();
	const EnvironmentSettings& es = client->environmentSettings;
	const EnvironmentState& st = client->environment;
	std::string out;
	auto add = [&](const std::string& part) {
		if (!out.empty())
			out += "  ";
		out += part;
	};
	char buf[64];
	if (es.dayNight) {
		const int minutes = (int)(g_environment.dayFraction * 1440.0f) % 1440;
		snprintf(buf, sizeof(buf), "%02d:%02d", minutes / 60, minutes % 60);
		add(buf);
	}
	if (es.seasons) {
		// the season, with its severity only when it isn't the normal one
		const std::string season = SeasonText(es.climateClass, st.season);
		if (st.severity <= 0)
			add(Tr("season.gentle", "{season} (gentle)", { { "season", season } }));
		else if (st.severity >= 2)
			add(Tr("season.harsh", "{season} (harsh)", { { "season", season } }));
		else
			add(season);
		// (with the kinds of fog the local ones there now: "Clear, morning fog")
		std::string weather = WeatherText(st.weather);
		if (st.fogKinds) {
			if (st.morningFog >= FOG_NAMED)
				weather = Tr("weather.with-morning-fog", "{weather}, morning fog", { { "weather", weather } });
			if (st.seaFog >= FOG_NAMED)
				weather = Tr("weather.with-sea-fog", "{weather}, sea fog", { { "weather", weather } });
			if (st.hillFog >= FOG_NAMED)
				weather = Tr("weather.with-hill-cloud", "{weather}, cloud on the hills", { { "weather", weather } });
		}
		add(weather);
		add(FormatTemperature(st.temperatureC, es.tempScale));
		if (st.waterRise > 0.3f)
			add(Tr("hud.flood", "Flood {metres} m", { { "metres", LocalNumber(st.waterRise, 1, true) } }));
		else if (st.waterRise < -0.3f)
			add(Tr("hud.low-water", "Low water {metres} m", { { "metres", LocalNumber(st.waterRise, 1) } }));
		if (st.ice > 0.6f)
			add(Tr("hud.frozen", "Frozen"));
		if (st.season == 3)
			add(Tr("hud.fields-fallow", "Fields fallow"));
		// the farmers wintering indoors (PeasantLodging): their crafts' bonus on wood and gold
		if (client->gameSet && client->clientPlayer.get()) {
			static uint64_t of = 0; // (the serial: another game set can be made at the same address)
			static int bonusItem = -1;
			if (of != client->gameSet->serial) {
				of = client->gameSet->serial;
				bonusItem = client->gameSet->items.names.getIndex("Winter Crafts Bonus");
			}
			const float bonus = bonusItem >= 0 ? client->clientPlayer.get()->getItem(bonusItem) : 0.0f;
			if (bonus > 0.0f)
				add(Tr("hud.crafts", "Crafts {percent}%", { { "percent", LocalNumber(bonus * 100.0f, 1, true) } }));
		}
	}
	if (const std::string tide = TideHudText(); !tide.empty())
		add(tide);
	return out;
}

namespace {
	// the season and how far into it (0..1), -1 without seasons
	int SeasonNow(Client* client, float& into)
	{
		into = 0.0f;
		if (!client->environmentActive || !client->environmentSettings.seasons || !g_environment.active)
			return -1;
		const float y = g_environment.yearFraction * 4.0f;
		into = y - std::floor(y);
		return (int)std::floor(y) % 4;
	}
	// how many leaves fall: through autumn, more as it goes on; heavy in early winter from the
	// trees still in leaf
	float LeafFall(Client* client)
	{
		float into;
		const int s = SeasonNow(client, into);
		return s == 2 ? 0.3f + 0.7f * into : s == 3 && into < 0.15f ? 1.6f : 0.0f;
	}
	struct LeafTree { Vector3 centre; float radius; uint32_t id; };
	std::vector<LeafTree> g_leafTrees;
}

bool TreeBareInWinter(Client* client, uint32_t id)
{
	float into;
	if (SeasonNow(client, into) != 3)
		return false;
	return into >= 0.005f + 0.115f * Hash(id * 2654435761u ^ 0x5EEDu);
}

bool TreeSnowLaden(Client* client, uint32_t id)
{
	if (!client->environmentActive || !g_environment.active)
		return false;
	return g_environment.snowCover >= 0.15f + 0.3f * Hash(id * 2246822519u ^ 0x5A0Bu);
}

void AddLeafTree(Client* client, const Vector3& centre, float radius, uint32_t id)
{
	if (g_leafTrees.size() < 4096 && LeafFall(client) > 0.0f)
		g_leafTrees.push_back({ centre, radius, id });
}

namespace {
	// a snowflake: six arms with a short branch each, white, its shape in the alpha (16 x 16)
	texture SnowflakeTexture(IRenderer* gfx)
	{
		static texture tex = nullptr;
		if (!tex) {
			constexpr int N = 8;
			Bitmap bmp;
			bmp.width = bmp.height = N;
			bmp.format = BMFORMAT_R8G8B8A8;
			bmp.pixels.resize(N * N * 4);
			auto segment = [](float px, float py, float ax, float ay, float bx, float by) {
				const float dx = bx - ax, dy = by - ay;
				const float t = std::clamp(((px - ax) * dx + (py - ay) * dy) / (dx * dx + dy * dy), 0.0f, 1.0f);
				const float ex = px - (ax + dx * t), ey = py - (ay + dy * t);
				return std::sqrt(ex * ex + ey * ey);
			};
			const float c = (N - 1) * 0.5f;
			for (int y = 0; y < N; y++)
				for (int x = 0; x < N; x++) {
					float d = std::sqrt((x - c) * (x - c) + (y - c) * (y - c)) - 0.6f; // the middle
					for (int k = 0; k < 6; k++) {
						const float a = k * 1.0471976f, ca = std::cos(a), sa = std::sin(a);
						d = std::min(d, segment((float)x, (float)y, c, c, c + ca * 3.5f, c + sa * 3.5f));
						// a branch off each side, two thirds out
						const float bx = c + ca * 2.3f, by = c + sa * 2.3f;
						for (const float side : { -0.7f, 0.7f })
							d = std::min(d, segment((float)x, (float)y, bx, by, bx + std::cos(a + side) * 1.1f, by + std::sin(a + side) * 1.1f));
					}
					const float alpha = std::clamp(1.2f - d / 0.6f, 0.0f, 1.0f);
					uint8_t* p = &bmp.pixels[(y * N + x) * 4];
					p[0] = p[1] = p[2] = 255;
					p[3] = (uint8_t)std::lround(alpha * 255.0f);
				}
			tex = gfx->CreateTexture(bmp, 1);
		}
		return tex;
	}
}

void DrawWeather(IRenderer* gfx, Client* client, const Camera& camera)
{
	const EnvironmentView& v = g_environment;
	std::vector<LeafTree> trees;
	trees.swap(g_leafTrees); // this frame's (the next frame adds its own)
	if (!v.active || !client->terrain)
		return;
	const bool raining = v.rainShown > 0.02f, snowing = v.snowShown > 0.02f, bolt = v.lightningFlash > 0.0f;
	const float leafFall = trees.empty() ? 0.0f : LeafFall(client);
	if (!raining && !snowing && !bolt && leafFall <= 0.0f)
		return;
	static std::unique_ptr<RBatch> batch;
	if (!batch)
		batch.reset(gfx->CreateBatch(4 * 1024, 6 * 1024));
	gfx->NoTexture(0);
	gfx->SetTransformMatrix(&camera.sceneMatrix);
	const float time = SDL_GetTicks() / 1000.0f;
	// the box of falling drops: around the point the camera looks at, its grid fixed in the world
	const Vector3 dir = camera.direction.normal();
	// (continuous in the pitch: with a step at a level view, a degree's turn moved the boxes)
	const float aboveGround = std::max(camera.position.y - client->terrain->getHeight(camera.position.x, camera.position.z), 1.0f);
	const float reach = std::clamp(aboveGround / std::max(-dir.y, 0.05f), 20.0f, 90.0f);
	const Vector3 centre = camera.position + dir * (reach * 0.6f);
	const float box = 70.0f, height = 40.0f;
	const Vector3 camside = camera.direction.cross(Vector3(0, 1, 0)).normal();
	auto quad = [&](const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& d, uint32_t colour) {
		batchVertex* verts; uint16_t* indices; uint32_t first;
		batch->next(4, 6, &verts, &indices, &first);
		const Vector3* p[4] = { &a, &b, &c, &d };
		for (int i = 0; i < 4; i++) {
			verts[i].x = p[i]->x; verts[i].y = p[i]->y; verts[i].z = p[i]->z;
			verts[i].color = colour; verts[i].u = (i == 1 || i == 2) ? 1.0f : 0.0f; verts[i].v = (i >= 2) ? 1.0f : 0.0f;
		}
		const uint16_t order[6] = { 0, 3, 1, 1, 3, 2 };
		for (int i = 0; i < 6; i++)
			indices[i] = (uint16_t)(first + order[i]);
	};
	auto wrap = [](float x, float origin, float size) { return origin + x - std::floor((x) / size) * size; };
	// (fallen: how far the drops have fallen, metres: time x a fixed speed, or the near rain's own
	// clock, whose speed follows the camera's height without a jump)
	auto placeIn = [&](int i, float fallen, float sway, const Vector3& centre, float box, float height, Vector3& out) {
		const float hx = Hash(i * 3 + 1) * box, hz = Hash(i * 3 + 2) * box, hy = Hash(i * 3 + 3);
		const float fall = std::fmod(hy * height + fallen, height);
		// (drifting with the wind: its way integrated, so a change of the wind never jumps them)
		const float x = hx + (float)g_wind.particleX - (centre.x - box * 0.5f);
		const float z = hz + (float)g_wind.particleZ - (centre.z - box * 0.5f);
		out.x = wrap(x, centre.x - box * 0.5f, box) + std::sin(time * 1.3f + i) * sway;
		out.z = wrap(z, centre.z - box * 0.5f, box) + std::cos(time * 1.1f + i * 0.7f) * sway;
		const float ground = client->terrain->getHeight(out.x, out.z);
		out.y = ground + height - fall;
		return out.y > ground;
	};
	auto place = [&](int i, float fallen, float sway, Vector3& out) { return placeIn(i, fallen, sway, centre, box, height, out); };
	// The far layer: over the ground the camera sees beyond the near box (from the RTS camera's
	// height the near box is a small patch in the middle of the screen), sparser and larger so
	// that it reads at that distance: about as many again for the whole view
	// around the camera itself, 900 units across, from the ground to well above the camera: a box
	// around the point looked at ended in a line across the view, with no snow above it
	const float farReach = std::clamp(aboveGround / std::max(-dir.y, 0.05f), 30.0f, 400.0f);
	// (looking down, around the ground looked at and about as wide as the view there: around the
	// camera most of it lay outside the view, a few drops on the screen)
	const float lookDown = std::clamp((-dir.y - 0.35f) / 0.45f, 0.0f, 1.0f);
	Vector3 farCentre = camera.position;
	{
		const Vector3 flat = Vector3(dir.x, 0.0f, dir.z);
		const float ahead = aboveGround * std::sqrt(flat.sqlen3()) / std::max(-dir.y, 0.05f);
		if (flat.sqlen3() > 1e-6f)
			farCentre = farCentre + flat.normal() * (ahead * lookDown);
	}
	const float farBox = 900.0f + (std::max(aboveGround * 2.6f, 260.0f) - 900.0f) * lookDown;
	const float farHeight = std::max(aboveGround + 80.0f, 120.0f);
	// The near box and the far layer cross-fade over the box's outer third: a far drop inside the
	// box is kept by its hash as the near ones thin out towards the edge, so the two meet with no
	// line between them (a far layer cut off at the box had left a hard edge round a patch of
	// rain-less ground, the user's play test 13 of 17.9, 2026-12-05: "Lower rain has a distinct
	// very visible border when scrolling up")
	auto edgeShare = [&](const Vector3& p) {
		const float r = std::max(std::abs(p.x - centre.x), std::abs(p.z - centre.z)) / (box * 0.5f);
		const float t = std::clamp((r - 0.6f) / 0.4f, 0.0f, 1.0f);
		return t * t * (3.0f - 2.0f * t);
	};
	// (drop i at p is the near box's: a near drop is drawn, a far one left out)
	auto nearOwns = [&](const Vector3& p, int i) { return Hash(i * 7 + 5) >= edgeShare(p); };
	auto inFront = [&](const Vector3& p) { return (p - camera.position).dot(dir) > 0.0f; };
	// how much of it, by the graphics setting (RenderSettings::weatherEffects)
	static const float amount[4] = { 0.35f, 0.65f, 1.0f, 1.5f };
	const float share = amount[std::clamp(g_renderSettings.weatherEffects, 0, 3)];
	// from high up the far layer covers more ground: more of it (the play test: from higher up
	// it did not seem to rain at all), and each drop and flake at least about 1.5 pixels across
	const float farMore = std::clamp(farHeight / 60.0f, 2.0f, 3.5f);
	const float pixel = 2.0f * std::tan(std::max(camera.fovY, 0.2f) * 0.5f) / std::max(768.0f, 1.0f); // a pixel's size a unit away (at 768 lines)
	// A drop's streak on the screen at least minPx long: seen from above a falling streak is
	// foreshortened to a dot (the play test: looking down from high up, no rain at all; looking
	// up, rain), so it is drawn out radially from the point below the camera as well, as rain
	// looks from above
	const float down = std::clamp((-dir.y - 0.3f) / 0.5f, 0.0f, 1.0f);
	auto lengthen = [&](const Vector3& p, Vector3 streak, float minPx) {
		Vector3 ray = p - camera.position;
		const float dist = std::sqrt(ray.sqlen3());
		if (dist < 1e-3f)
			return streak;
		ray = ray * (1.0f / dist);
		const Vector3 onScreen = streak - ray * streak.dot(ray);
		const float px = std::sqrt(onScreen.sqlen3()) / (dist * pixel);
		if (px >= minPx)
			return streak;
		Vector3 radial = ray - dir * ray.dot(dir);
		radial = radial.sqlen3() > 1e-8f ? radial.normal() : camside;
		return streak + radial * ((minPx - px) * dist * pixel);
	};
	if (raining) {
		// far: longer, fainter streaks
		const int farDrops = (int)(1800 * share * farMore * std::min(1.0f, v.rainShown));
		const Vector3 vel = Vector3(v.wind.x, -14.0f, v.wind.z);
		const Vector3 along = vel.normal() * 1.1f;
		const Vector3 farAlong = along * 3.0f;
		const uint32_t farAlpha = (uint32_t)(40 + 40 * v.sun.daylight + 35 * down);
		const uint32_t farColour = farAlpha << 24 | 0xB4BED2;
		// The near box from high up: as far off as the far layer's drops, so drawn as they are (their
		// width, at least about a pixel, their length, speed and brightness) and as dense as they
		// are: its 2.5 cm streaks, a fifth of a pixel there, had all but vanished, a patch of dry
		// ground in the middle of the far layer's rain (play test 13). Low down, as before: a dense
		// patch of fine streaks around the point looked at.
		const float high = std::clamp((aboveGround - 30.0f) / 90.0f, 0.0f, 1.0f);
		const float nearShare = std::clamp(1.0f - (aboveGround - 60.0f) / 140.0f, 0.2f, 1.0f);
		const float nearLow = 2600 * share * nearShare * std::min(1.0f, v.rainShown);
		const float nearHigh = farDrops * (box * box) / (farBox * farBox);
		const int drops = (int)(nearLow + (nearHigh - nearLow) * high);
		// (its own clock: the speed by the height, 14 m/s low down, the far layer's 3.2 times as
		// fast from high up)
		static float nearFallen = 0.0f, nearClock = -1.0f;
		const float nearSpeed = 14.0f * (1.0f + 2.2f * high);
		if (nearClock >= 0.0f)
			nearFallen = std::fmod(nearFallen + std::clamp(time - nearClock, 0.0f, 0.25f) * nearSpeed, height);
		nearClock = time;
		const uint32_t nearAlpha = (uint32_t)(70 + 60 * v.sun.daylight);
		const uint32_t colour = (uint32_t)(nearAlpha + ((float)farAlpha - (float)nearAlpha) * high) << 24 | 0xB4BED2;
		const float nearLong = 1.0f + 2.0f * high;
		for (int i = 0; i < drops; i++) {
			Vector3 p;
			if (!place(i, nearFallen, 0.0f, p) || (p - camera.position).sqlen3() < 8.0f * 8.0f || !nearOwns(p, i))
				continue;
			const float dist = std::sqrt((p - camera.position).sqlen3());
			const float width = std::max(0.025f, dist * pixel * 0.75f * high);
			const Vector3 streak = lengthen(p, along * nearLong * std::max(1.0f, width / 0.08f * 0.35f), (12.0f - 3.0f * high) * down);
			Vector3 across = streak.cross(p - camera.position);
			across = across.sqlen3() > 1e-8f ? across.normal() * width : camside * width;
			quad(p + across, p - across, p - streak - across, p - streak + across, colour);
		}
		// (three times as fast: its streaks three times as long and far off, at the near drops'
		// speed they had crawled down the screen, the user's play test 12 of 17.9, 2026-12-05:
		// "Upper Rain is much slower than lower rain"; as f883e6e on claude/water-17-9)
		for (int i = 0; i < farDrops; i++) {
			Vector3 p;
			// (three times as fast: its streaks three times as long and far off, at the near drops'
			// speed they had crawled down the screen, the user's play test 12 of 17.9, 2026-12-05:
			// "Upper Rain is much slower than lower rain")
			// (none within 20 units of the camera: a far drop there, outside the near box when it lies
			// ahead of the camera, was drawn at its far width and length, a pale bar a few dozen
			// pixels wide down the screen, the weather matrix of 2026-12-15)
			if (!placeIn(i + 200000, time * 14.0f * 3.2f, 0.0f, farCentre, farBox, farHeight, p) || nearOwns(p, i + 200000) || !inFront(p)
				|| (p - camera.position).sqlen3() < 20.0f * 20.0f)
				continue;
			const float dist = std::sqrt((p - camera.position).sqlen3());
			const float width = std::max(0.08f, dist * pixel * 0.75f);
			const Vector3 streak = lengthen(p, farAlong * std::max(1.0f, width / 0.08f * 0.35f), 9.0f * down);
			Vector3 across = streak.cross(p - camera.position);
			across = across.sqlen3() > 1e-8f ? across.normal() * width : camside * width;
			quad(p + across, p - across, p - streak - across, p - streak + across, farColour);
		}
	}
	if (snowing) {
		// snowflake sprites (the rain's quads are untextured): drawn apart, then the texture off
		batch->flush();
		gfx->SetTexture(0, SnowflakeTexture(gfx));
		const int flakes = (int)(2200 * share * std::min(1.0f, v.snowShown));
		const Vector3 up = camside.cross(camera.direction).normal();
		const uint32_t colour = (uint32_t)(150 + 80 * v.sun.daylight) << 24 | 0xF2F4FA;
		for (int i = 0; i < flakes; i++) {
			Vector3 p;
			if (!place(i + 50000, time * 1.4f, 0.6f, p) || (p - camera.position).sqlen3() < 15.0f * 15.0f || !nearOwns(p, i + 50000))
				continue;
			const float s = (0.06f + 0.05f * Hash(i + 777)) * 0.9f;
			quad(p + (camside + up) * s, p + (camside - up) * s, p + (-camside - up) * s, p + (-camside + up) * s, colour);
		}
		// far: larger flakes (a pixel or two at that distance), as many again over the whole view
		const int farFlakes = (int)(2400 * share * farMore * std::min(1.0f, v.snowShown));
		for (int i = 0; i < farFlakes; i++) {
			Vector3 p;
			if (!placeIn(i + 300000, time * 1.4f, 1.2f, farCentre, farBox, farHeight, p) || nearOwns(p, i + 300000) || !inFront(p)
				|| (p - camera.position).sqlen3() < 20.0f * 20.0f) // (as the far drops)
				continue;
			const float dist = std::sqrt((p - camera.position).sqlen3());
			const float s = std::max((0.2f + 0.15f * Hash(i + 4321)) * std::clamp(dist / 120.0f, 0.6f, 2.0f) * 0.75f, dist * pixel * 0.8f);
			quad(p + (camside + up) * s, p + (camside - up) * s, p + (-camside - up) * s, p + (-camside + up) * s, colour);
		}
		batch->flush();
		gfx->NoTexture(0);
	}
	if (leafFall > 0.0f) {
		// the falling leaves: from the crowns of the nearest trees in leaf, drifting with the wind,
		// swaying and tumbling (each a small quad turning about), gold, orange, red and brown
		static const int perTree[4] = { 4, 8, 14, 22 };
		const int each = std::max(1, (int)std::lround(perTree[std::clamp(g_renderSettings.weatherEffects, 0, 3)] * leafFall));
		const size_t nearest = std::min<size_t>(trees.size(), 48);
		std::partial_sort(trees.begin(), trees.begin() + nearest, trees.end(), [&](const LeafTree& a, const LeafTree& b) {
			return (a.centre - centre).sqlen2xz() < (b.centre - centre).sqlen2xz();
		});
		const Vector3 up = camside.cross(camera.direction).normal();
		static const uint32_t palette[5] = { 0xF2C21A, 0xF07818, 0xD8461A, 0xB82A14, 0x9A6A26 };
		const float light = 0.35f + 0.65f * v.sun.daylight;
		for (size_t t = 0; t < nearest; t++) {
			const LeafTree& tr = trees[t];
			for (int k = 0; k < each; k++) {
				const uint32_t seed = tr.id * 97u + (uint32_t)k * 7919u;
				// from the crown's outer edge, below its middle (not inside the foliage), down at
				// 0.5-0.9 m a second, swaying; then a few seconds lying on the ground, fading
				const float around = Hash(seed + 3) * 6.2831853f, out = tr.radius * (0.45f + 0.35f * Hash(seed + 4));
				const float x0 = tr.centre.x + std::cos(around) * out, z0 = tr.centre.z + std::sin(around) * out;
				const float ground0 = client->terrain->getHeight(x0, z0);
				const float startY = std::max(tr.centre.y - tr.radius * (0.05f + 0.3f * Hash(seed + 5)), ground0 + 2.0f);
				const float speed = 0.5f + 0.4f * Hash(seed + 1);
				const float fallTime = (startY - ground0) / speed, rest = 4.0f + 3.0f * Hash(seed + 9);
				const float period = fallTime + rest;
				const float tl = std::fmod(time + Hash(seed + 2) * period, period);
				const float tf = std::min(tl, fallTime); // how long it has fallen
				Vector3 p(x0 + v.wind.x * tf * 0.3f + std::sin(tf * 1.1f + seed * 0.013f) * 0.9f, 0.0f,
					z0 + v.wind.z * tf * 0.3f + std::cos(tf * 0.9f + seed * 0.029f) * 0.9f);
				const float ground = client->terrain->getHeight(p.x, p.z);
				const bool landed = tl >= fallTime;
				p.y = landed ? ground + 0.05f : std::max(startY - tf * speed, ground + 0.05f);
				if ((p - camera.position).sqlen3() < 6.0f * 6.0f)
					continue;
				const float s = 0.25f + 0.15f * Hash(seed + 7); // larger than a leaf: seen from the RTS camera
				Vector3 a, b;
				if (landed) {
					// lying flat on the ground
					const float turnTo = seed * 0.37f;
					a = Vector3(std::cos(turnTo), 0, std::sin(turnTo)) * s;
					b = Vector3(-std::sin(turnTo), 0, std::cos(turnTo)) * (s * 0.7f);
				}
				else {
					// tumbling: a slow spin, and turning edge-on now and then
					const float spin = tf * (0.8f + 1.2f * Hash(seed + 6)) + seed * 0.01f;
					const float flip = 0.25f + 0.75f * std::abs(std::cos(tf * 1.6f + seed * 0.11f));
					a = (camside * std::cos(spin) + up * std::sin(spin)) * s;
					b = (up * std::cos(spin) - camside * std::sin(spin)) * (s * flip);
				}
				const uint32_t rgb = palette[(int)(Hash(seed + 8) * 4.999f)];
				const float shade = light * (landed ? 0.8f : 1.0f);
				const uint32_t r = (uint32_t)(((rgb >> 16) & 255) * shade), g = (uint32_t)(((rgb >> 8) & 255) * shade), bl = (uint32_t)((rgb & 255) * shade);
				const float fade = std::min(1.0f, tl * 2.0f) * std::min(1.0f, (period - tl) / 2.0f);
				quad(p + a + b, p - a + b, p - a - b, p + a - b, (uint32_t)(235 * fade) << 24 | r << 16 | g << 8 | bl);
			}
		}
	}
	if (bolt) {
		// A jagged bolt from inside the storm's cloud base (as drawn: g_cloudBaseDrawn,
		// absolute) to the strike: its path by midpoint displacement (each half's
		// middle moved aside by a share of its length: big bends and small kinks), its light by the
		// bolt's own shader (BeginBolt). Most strikes fork: a few branches off the channel, reaching
		// down and out and ending in the air, thinner and fainter, some forking again. All from the
		// strike's seed, so a bolt keeps its shape while it flickers.
		// (at nearly full strength through the flicker's dips, until the flash fades)
		const float flash = std::min(1.0f, v.lightningFlash * 3.0f);
		batch->flush();
		gfx->BeginBolt();
		const Vector3 ground = v.lightningPos;
		const float top = std::max(g_cloudBaseDrawn + 25.0f, ground.y + 80.0f);
		// (beyond the camera's far plane it was cut away, thunder without a bolt: drawn nearer and as
		// much smaller, just inside it, the same on the screen; what stands nearer still hides it)
		const float reach = std::max((ground - camera.position).len3(), (Vector3(ground.x, top, ground.z) - camera.position).len3()) + 60.0f;
		const float nearer = camera.orthoMode ? 1.0f : std::min(1.0f, camera.farDist * 0.95f / reach);
		uint32_t next = g_boltSeed * 2654435761u + 17u;
		auto rnd = [&]() { return Hash(next++); };
		std::function<void(std::vector<Vector3>&, const Vector3&, const Vector3&, float)> jag;
		jag = [&](std::vector<Vector3>& pts, const Vector3& a, const Vector3& b, float disp) {
			if ((b - a).sqlen3() < 10.0f) { // (3 m steps)
				pts.push_back(b);
				return;
			}
			const Vector3 m = (a + b) * 0.5f + Vector3((rnd() - 0.5f) * disp, (rnd() - 0.5f) * disp * 0.3f, (rnd() - 0.5f) * disp);
			jag(pts, a, m, disp * 0.55f);
			jag(pts, m, b, disp * 0.55f);
		};
		// A path as ribbons facing the camera, each joint's sides shared by the steps either side of
		// it (no notches or overlaps at the kinks): the glow, wide, along the smoothed path (along the
		// kinks it would fold over itself, in bright bars), then the core with its sheath. Never
		// thinner than about two pixels, so a far strike is as bright. fadeIn: the share of the path
		// from its start over which it comes out of the cloud.
		auto draw = [&](const std::vector<Vector3>& pts, float w0, float w1, float alpha, float fadeIn) {
			const int n = (int)pts.size();
			if (n < 2)
				return;
			auto ribbon = [&](const std::vector<Vector3>& line, float scale, float kind) {
				std::vector<Vector3> side(n);
				std::vector<uint32_t> colour(n);
				for (int i = 0; i < n; i++) {
					const float f = (float)i / (float)(n - 1);
					const Vector3 view = line[i] - camera.position;
					const Vector3 c = (line[std::min(i + 1, n - 1)] - line[std::max(i - 1, 0)]).cross(view);
					const float w = std::max(w0 + (w1 - w0) * f, view.len3() * 0.0013f) * scale;
					side[i] = (c.sqlen3() > 1e-8f ? c.normal() : camside) * w;
					const float in = fadeIn > 0.0f ? std::min(1.0f, f / fadeIn) : 1.0f;
					colour[i] = (uint32_t)(255 * std::clamp(flash * alpha * in, 0.0f, 1.0f)) << 24 | 0xFFFFFF;
				}
				for (int i = 1; i < n; i++)
					for (const float sgn : { 1.0f, -1.0f }) {
						batchVertex* verts; uint16_t* indices; uint32_t first;
						batch->next(4, 6, &verts, &indices, &first);
						Vector3 at[4] = { line[i - 1], line[i - 1] + side[i - 1] * sgn, line[i] + side[i] * sgn, line[i] };
						for (Vector3& p : at)
							p = camera.position + (p - camera.position) * nearer;
						for (int k = 0; k < 4; k++) {
							verts[k].x = at[k].x; verts[k].y = at[k].y; verts[k].z = at[k].z;
							verts[k].color = colour[k < 2 ? i - 1 : i];
							verts[k].u = k == 1 || k == 2 ? 1.0f : 0.0f; verts[k].v = kind;
						}
						const uint16_t order[6] = { 0, 1, 2, 0, 2, 3 };
						for (int k = 0; k < 6; k++)
							indices[k] = (uint16_t)(first + order[k]);
					}
			};
			std::vector<Vector3> smooth(n);
			for (int i = 0; i < n; i++) {
				const int r = std::min({ 8, i, n - 1 - i }); // (its ends kept)
				Vector3 sum(0, 0, 0);
				for (int k = i - r; k <= i + r; k++)
					sum += pts[k];
				smooth[i] = sum * (1.0f / (float)(2 * r + 1));
			}
			ribbon(smooth, 14.0f, 1.0f);
			ribbon(pts, 3.5f, 0.0f);
		};
		int startDepth = 0;
		std::function<void(const Vector3&, const Vector3&, float, float, float, int)> channel;
		channel = [&](const Vector3& a, const Vector3& b, float w0, float w1, float alpha, int depth) {
			const float length = (b - a).len3();
			std::vector<Vector3> pts{ a };
			jag(pts, a, b, length * (depth == 0 ? 0.3f : 0.4f));
			draw(pts, w0, w1, alpha, depth == startDepth ? 0.22f : 0.0f);
			// branches: from the upper three quarters, more often higher up (none where
			// the channel still comes out of the cloud: they hung in the air, brighter than it)
			if (depth >= 2)
				return;
			for (size_t i = 1; i + 2 < pts.size(); i++) {
				const float f = (float)i / (float)pts.size();
				if (f > 0.75f || rnd() > (depth == 0 ? 0.075f : 0.035f) * (1.3f - f) || (depth == 0 && f < 0.12f))
					continue;
				const float len = length * (1.0f - f) * (0.25f + 0.4f * rnd()) * (depth == 0 ? 1.0f : 0.6f);
				const float ang = rnd() * 6.2831853f;
				// down and out: between about 30 and 60 degrees from straight down
				const Vector3 dir = (Vector3(0, -1, 0) + Vector3(std::cos(ang), 0.0f, std::sin(ang)) * (0.6f + 1.1f * rnd())).normal();
				const float w = w0 + (w1 - w0) * f;
				channel(pts[i], pts[i] + dir * len, w * 0.7f, 0.35f, alpha * 0.8f, depth + 1);
			}
		};
		// (one strike in four doesn't fork: it starts as deep as branches go)
		const bool forks = rnd() > 0.25f;
		const Vector3 start(ground.x + (rnd() - 0.5f) * 40.0f, top, ground.z + (rnd() - 0.5f) * 40.0f);
		startDepth = forks ? 0 : 2;
		channel(start, ground, 1.1f, 0.7f, 1.0f, startDepth);
		batch->flush();
		gfx->BeginParticles();
	}
	batch->flush();
}

namespace {
	// The land that floods, as the server's (FindFloodLand)
	struct FloodMap { const Terrain* terrain = nullptr; std::vector<FloodLand> tiles; };
	FloodMap g_floodMap;

	void PrepareFloodMap(const Terrain* t)
	{
		g_floodMap.terrain = t;
		g_floodMap.tiles = FindFloodLand(t);
	}

	// footprints: where, which way, when, in snow (1) or mud (0)
	struct Print { float x, z, dx, dz, born; uint8_t snow; };
	std::vector<Print> g_prints;
	size_t g_printNext = 0;
	struct Walker { Vector3 last; bool left = false; float seen = 0; };
	std::unordered_map<uint32_t, Walker> g_walkers;
	const Terrain* g_printTerrain = nullptr;

	// a boot's print: the sole and the heel, soft-edged (alpha), white (tinted by the vertex colour)
	texture PrintTexture(IRenderer* gfx)
	{
		static texture tex = nullptr;
		if (tex)
			return tex;
		Bitmap bmp;
		bmp.width = 16; bmp.height = 32;
		bmp.format = BMFORMAT_R8G8B8A8;
		bmp.pixels.resize(16 * 32 * 4);
		for (int y = 0; y < 32; y++)
			for (int x = 0; x < 16; x++) {
				const float u = (x + 0.5f) / 16.0f - 0.5f, v = (y + 0.5f) / 32.0f;
				// the sole (front two thirds), the heel (the back quarter)
				const float sole = 1.0f - std::hypot(u / 0.42f, (v - 0.36f) / 0.33f);
				const float heel = 1.0f - std::hypot(u / 0.34f, (v - 0.84f) / 0.14f);
				const float a = std::clamp(std::max(sole, heel) * 4.0f, 0.0f, 1.0f);
				uint8_t* p = &bmp.pixels[(y * 16 + x) * 4];
				p[0] = p[1] = p[2] = 255;
				p[3] = (uint8_t)(a * 255.0f);
			}
		tex = gfx->CreateTexture(bmp, 1);
		return tex;
	}
	// the burnt ground: where, how wide, since when
	struct Burnt { float x, z, radius, born; uint32_t id; };
	std::vector<Burnt> g_burnt;
	std::unordered_map<uint32_t, size_t> g_burntIds;
	const Client* g_burntClient = nullptr;
	const float BURNT_LIFE = 900.0f;

	// a scorched spot: ragged, its edge eaten by noise, soft (alpha), white (tinted by the vertices)
	texture BurntTexture(IRenderer* gfx)
	{
		static texture tex = nullptr;
		if (tex)
			return tex;
		constexpr int N = 64;
		auto hash = [](int x, int y) {
			uint32_t h = (uint32_t)x * 0x8da6b343u ^ (uint32_t)y * 0xd8163841u;
			h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x297a2d39u; h ^= h >> 15;
			return (h & 0xffff) / 65535.0f;
		};
		auto noise = [&](float x, float y) {
			const int ix = (int)std::floor(x), iy = (int)std::floor(y);
			float fx = x - ix, fy = y - iy;
			fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
			const float a = hash(ix, iy) + (hash(ix + 1, iy) - hash(ix, iy)) * fx, b = hash(ix, iy + 1) + (hash(ix + 1, iy + 1) - hash(ix, iy + 1)) * fx;
			return a + (b - a) * fy;
		};
		Bitmap bmp;
		bmp.width = bmp.height = N;
		bmp.format = BMFORMAT_R8G8B8A8;
		bmp.pixels.resize(N * N * 4);
		for (int y = 0; y < N; y++)
			for (int x = 0; x < N; x++) {
				const float u = (x + 0.5f) / N, v = (y + 0.5f) / N;
				const float r = std::hypot(u * 2 - 1, v * 2 - 1);
				const float n = 0.5f * noise(u * 4, v * 4) + 0.3f * noise(u * 9 + 20, v * 9) + 0.2f * noise(u * 19, v * 19 + 40);
				float a = std::clamp((1.0f - r) * 2.2f - (1.0f - n) * 0.9f, 0.0f, 1.0f);
				a = a * a * (3 - 2 * a) * (0.7f + 0.3f * n);
				uint8_t* p = &bmp.pixels[(y * N + x) * 4];
				p[0] = p[1] = p[2] = 255;
				p[3] = (uint8_t)(a * 255.0f);
			}
		tex = gfx->CreateTexture(bmp, 1);
		return tex;
	}
	texture WhiteTexture(IRenderer* gfx)
	{
		static texture tex = nullptr;
		if (!tex) {
			Bitmap bmp;
			bmp.width = bmp.height = 1;
			bmp.format = BMFORMAT_R8G8B8A8;
			bmp.pixels.resize(4);
			for (int i = 0; i < 4; i++)
				bmp.pixels[i] = 255;
			tex = gfx->CreateTexture(bmp, 1);
		}
		return tex;
	}
}

void AddBurntGround(Client* client, uint32_t id, const Vector3& at, float radius)
{
	if (g_burntClient != client) {
		g_burnt.clear();
		g_burntIds.clear();
		g_burntClient = client;
	}
	if (g_burnt.size() >= 1500 || !g_burntIds.try_emplace(id, g_burnt.size()).second)
		return;
	g_burnt.push_back({ at.x, at.z, radius, (float)client->timeManager.currentTime, id });
}

void DrawGroundWeather(IRenderer* gfx, Client* client, const Camera& camera)
{
	const EnvironmentView& v = g_environment;
	const Terrain* terrain = client->terrain;
	if (!v.active || !terrain)
		return;
	const int quality = std::clamp(g_renderSettings.weatherEffects, 0, 3);
	// (the enhanced terrain renderer draws the flood in its water shader)
	const bool flooding = v.waterRise > 0.05f && !g_terrainDrawsFlood;
	g_terrainDrawsFlood = false;
	const bool printing = quality >= 2 && (v.snowCover > 0.12f || v.wetness > 0.35f);
	const bool burnt = g_burntClient == client && !g_burnt.empty() && v.snowCover < 0.9f;
	if (!flooding && !printing && g_prints.empty() && !burnt)
		return;
	static std::unique_ptr<RBatch> batch;
	if (!batch)
		batch.reset(gfx->CreateBatch(4 * 1024, 6 * 1024));
	gfx->BeginParticles();
	gfx->BeginBatchDrawing();
	gfx->SetBlendColor(-1);
	gfx->SetTransformMatrix(&camera.sceneMatrix);
	auto surface = [terrain](float x, float z) { return g_terrainTessellationActive ? terrain->getSmoothHeight(x, z) : terrain->getHeight(x, z); };
	// where the camera looks
	const Vector3 dir = camera.direction.normal();
	const float reach = std::clamp(dir.y < -0.05f ? (camera.position.y - terrain->getHeight(camera.position.x, camera.position.z)) / -dir.y : 150.0f, 30.0f, 400.0f);
	const Vector3 look = camera.position + dir * reach;
	const float time = SDL_GetTicks() / 1000.0f;

	// the flood: a sheet of muddy water at the risen level over the land that floods, hidden by
	// the depth test where the ground stands higher; it meets the lakes' raised surface (the
	// terrain renderer's WaterLevelPos) at the same height
	if (flooding) {
		if (g_floodMap.terrain != terrain)
			PrepareFloodMap(terrain);
		gfx->SetTexture(0, WhiteTexture(gfx));
		batch->begin();
		const float range = std::max(160.0f, reach * 1.4f);
		const float light = 0.35f + 0.65f * v.sun.daylight;
		for (const FloodLand& f : g_floodMap.tiles) {
			const float level = f.water + v.waterRise * f.riseScale;
			if (level <= f.low + 0.02f)
				continue;
			const float cx = f.x * 5.0f + 2.5f, cz = f.z * 5.0f + 2.5f;
			if (std::abs(cx - look.x) > range || std::abs(cz - look.z) > range)
				continue;
			batchVertex* verts; uint16_t* indices; uint32_t first;
			batch->next(4, 6, &verts, &indices, &first);
			const float corners[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
			for (int i = 0; i < 4; i++) {
				const float x = (f.x + corners[i][0]) * 5.0f, z = (f.z + corners[i][1]) * 5.0f;
				// a slow shimmer, the same at a shared corner
				const float s = 0.9f + 0.1f * std::sin(time * 0.8f + x * 0.21f + z * 0.17f);
				const int r = (int)(78 * light * s), g = (int)(92 * light * s), b = (int)(96 * light * s);
				verts[i].x = x; verts[i].y = level; verts[i].z = z;
				verts[i].u = verts[i].v = 0.5f;
				verts[i].color = 0xD0000000u | (uint32_t)std::min(r, 255) << 16 | (uint32_t)std::min(g, 255) << 8 | (uint32_t)std::min(b, 255);
			}
			for (const int& c : { 0, 2, 1, 0, 3, 2 })
				*(indices++) = (uint16_t)(first + c);
		}
		batch->flush();
		batch->end();
	}

	// the burnt ground: each spot a sheet of 4 x 4 over the ground, darkening over 20 s as it burns
	if (burnt) {
		gfx->SetTexture(0, BurntTexture(gfx));
		batch->begin();
		const float nowGame = client->timeManager.currentTime;
		const float range = std::clamp(reach * 1.6f, 200.0f, 500.0f);
		for (const Burnt& b : g_burnt) {
			const float age = nowGame - b.born;
			if (age < 0 || age > BURNT_LIFE || std::abs(b.x - look.x) > range || std::abs(b.z - look.z) > range)
				continue;
			const float fade = std::min(age / 20.0f, 1.0f) * std::min((BURNT_LIFE - age) / 300.0f, 1.0f) * (1.0f - v.snowCover);
			if (fade <= 0.01f)
				continue;
			const uint32_t colour = (uint32_t)(fade * 205.0f) << 24 | 0x14100Cu;
			// (each its own turn and size)
			const float turn = (b.id * 2654435761u >> 16) / 65536.0f * 6.2832f, size = b.radius * (0.9f + 0.4f * (b.id * 40503u % 1024) / 1023.0f);
			const float cs = std::cos(turn) * size, sn = std::sin(turn) * size;
			batchVertex* verts; uint16_t* indices; uint32_t first;
			batch->next(25, 96, &verts, &indices, &first);
			for (int j = 0; j < 5; j++)
				for (int i = 0; i < 5; i++) {
					const float u = i / 4.0f, w = j / 4.0f, dx = u * 2 - 1, dz = w * 2 - 1;
					batchVertex& p = verts[j * 5 + i];
					p.x = b.x + dx * cs - dz * sn;
					p.z = b.z + dx * sn + dz * cs;
					p.y = surface(p.x, p.z) + 0.1f;
					p.u = u; p.v = w;
					p.color = colour;
				}
			for (int j = 0; j < 4; j++)
				for (int i = 0; i < 4; i++)
					for (const int& c : { 0, 6, 1, 0, 5, 6 })
						*(indices++) = (uint16_t)(first + j * 5 + i + c);
		}
		batch->flush();
		batch->end();
		// (the faded ones forgotten when half the room is used)
		if (g_burnt.size() > 750) {
			std::erase_if(g_burnt, [&](const Burnt& b) {
				if (nowGame - b.born <= BURNT_LIFE)
					return false;
				g_burntIds.erase(b.id);
				return true;
			});
		}
	}

	// footprints (High and Ultra): every walking unit near the camera leaves one every 0.75 m,
	// left and right of its path, in snow or in wet ground; they fade over their life and with
	// the snow or the mud
	const size_t maxPrints = quality >= 3 ? 8192 : 2048;
	const float life = quality >= 3 ? 150.0f : 50.0f;
	const float now = client->timeManager.currentTime;
	if (g_printTerrain != terrain || quality < 2) {
		g_prints.clear(); g_printNext = 0; g_walkers.clear();
		g_printTerrain = terrain;
	}
	if (printing) {
		const bool snow = v.snowCover > 0.12f;
		const auto [tw, th] = terrain->getNumPlayableTiles();
		for (const auto& [id, obj] : client->idmap) {
			if (!obj || obj->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER || obj->blueprint->canWalkOnWater()
				|| (obj->flags & CommonGameObject::fTerminated))
				continue;
			const Vector3& p = obj->position;
			if (std::abs(p.x - look.x) > 160.0f || std::abs(p.z - look.z) > 160.0f)
				continue;
			Walker& w = g_walkers[id];
			w.seen = now;
			const Vector3 d = p - w.last;
			const float moved = std::sqrt(d.x * d.x + d.z * d.z);
			if (moved > 6.0f || w.last.sqlen3() == 0) { w.last = p; continue; }
			if (moved < 0.75f)
				continue;
			w.last = p;
			// not on the water (frozen or not)
			const Terrain::Tile* tile = terrain->getPlayableTile((int)(p.x / 5.0f), (int)(p.z / 5.0f));
			if (!tile || tile->fullOfWater || p.x < 0 || p.z < 0 || p.x >= tw * 5.0f || p.z >= th * 5.0f)
				continue;
			const float fx = d.x / moved, fz = d.z / moved;
			const float side = w.left ? 0.2f : -0.2f;
			w.left = !w.left;
			Print pr{ p.x - fz * side, p.z + fx * side, fx, fz, now, (uint8_t)(snow ? 1 : 0) };
			if (g_prints.size() < maxPrints)
				g_prints.push_back(pr);
			else
				g_prints[g_printNext++ % maxPrints] = pr;
		}
		// the units gone or far away for a while
		if ((int)now % 10 == 0)
			for (auto it = g_walkers.begin(); it != g_walkers.end();)
				it = now - it->second.seen > 5.0f ? g_walkers.erase(it) : std::next(it);
	}
	if (!g_prints.empty()) {
		gfx->SetTexture(0, PrintTexture(gfx));
		batch->begin();
		const float snowFade = std::clamp((v.snowCover - 0.05f) * 6.0f, 0.0f, 1.0f);
		const float mudFade = std::clamp((v.wetness - 0.2f) * 4.0f, 0.0f, 1.0f);
		size_t alive = 0;
		for (const Print& pr : g_prints) {
			const float age = now - pr.born;
			if (age > life || age < 0)
				continue;
			alive++;
			if (std::abs(pr.x - look.x) > 170.0f || std::abs(pr.z - look.z) > 170.0f)
				continue;
			const float fade = (1.0f - age / life) * (pr.snow ? snowFade : mudFade);
			if (fade <= 0.01f)
				continue;
			// snow: blue-grey hollows; mud: dark brown
			const uint32_t rgb = pr.snow ? 0x6A7488u : 0x2E2216u;
			const uint32_t colour = (uint32_t)(fade * (pr.snow ? 200.0f : 190.0f)) << 24 | rgb;
			batchVertex* verts; uint16_t* indices; uint32_t first;
			batch->next(4, 6, &verts, &indices, &first);
			// 0.2 m wide, 0.42 m long (a little larger than a boot, to read from the game's camera), heel behind
			const float ax = pr.dx * 0.21f, az = pr.dz * 0.21f, sx = -pr.dz * 0.1f, sz = pr.dx * 0.1f;
			const float px[4] = { pr.x + ax - sx, pr.x + ax + sx, pr.x - ax + sx, pr.x - ax - sx };
			const float pz[4] = { pr.z + az - sz, pr.z + az + sz, pr.z - az + sz, pr.z - az - sz };
			const float uv[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
			const float y = surface(pr.x, pr.z) + 0.07f;
			for (int i = 0; i < 4; i++) {
				verts[i].x = px[i]; verts[i].y = y; verts[i].z = pz[i];
				verts[i].u = uv[i][0]; verts[i].v = uv[i][1];
				verts[i].color = colour;
			}
			for (const int& c : { 0, 2, 1, 0, 3, 2 })
				*(indices++) = (uint16_t)(first + c);
		}
		batch->flush();
		batch->end();
		if (alive == 0)
			g_prints.clear(), g_printNext = 0;
	}
}

void DrawMinimapWeather(IRenderer* gfx, Client* client, void* drawListPtr, float x0, float y0, float x1, float y1)
{
	const EnvironmentView& v = g_environment;
	const Terrain* terrain = client->terrain;
	if (!v.active || !terrain || (v.snowCover < 0.02f && v.ice < 0.05f))
		return;
	// the masks, once per map: the snow where the land is flat enough to hold it (as the terrain
	// renderer's SnowShare, in patches), the water's tiles; row 0 is the north edge (largest z)
	static const Terrain* maskTerrain = nullptr;
	static texture snowMask = nullptr, iceMask = nullptr;
	if (maskTerrain != terrain) {
		if (snowMask) gfx->FreeTexture(snowMask);
		if (iceMask) gfx->FreeTexture(iceMask);
		snowMask = iceMask = nullptr;
		maskTerrain = terrain;
		const auto [w, h] = terrain->getNumPlayableTiles();
		if (w > 0 && h > 0) {
			Bitmap snow, ice;
			for (Bitmap* b : { &snow, &ice }) {
				b->width = w; b->height = h;
				b->format = BMFORMAT_R8G8B8A8;
				b->pixels.resize((size_t)w * h * 4);
			}
			for (int z = 0; z < h; z++)
				for (int x = 0; x < w; x++) {
					const Terrain::Tile* tile = terrain->getPlayableTile(x, z);
					const size_t at = ((size_t)(h - 1 - z) * w + x) * 4;
					const bool water = tile && tile->fullOfWater;
					const Vector3 n = terrain->getNormal(x + terrain->edge, z + terrain->edge);
					const float flat = std::clamp((n.y - 0.72f) / 0.2f, 0.0f, 1.0f) * (0.85f + 0.15f * Hash((uint32_t)(z * w + x)));
					for (int c = 0; c < 3; c++)
						snow.pixels[at + c] = ice.pixels[at + c] = 255;
					snow.pixels[at + 3] = water ? 0 : (uint8_t)(flat * 255.0f);
					ice.pixels[at + 3] = water ? 255 : 0;
				}
			snowMask = gfx->CreateTexture(snow, 1);
			iceMask = gfx->CreateTexture(ice, 1);
		}
	}
	ImDrawList* dl = (ImDrawList*)drawListPtr;
	const ImVec2 a(x0, y0), b(x1, y1);
	if (snowMask && v.snowCover >= 0.02f)
		dl->AddImage(snowMask, a, b, ImVec2(0, 0), ImVec2(1, 1), IM_COL32(242, 246, 252, (int)(std::min(1.0f, v.snowCover * 1.3f) * 235)));
	if (iceMask && v.ice >= 0.05f)
		dl->AddImage(iceMask, a, b, ImVec2(0, 0), ImVec2(1, 1), IM_COL32(214, 230, 242, (int)(std::min(1.0f, v.ice) * 210)));
}

int MinimapTreeSnow()
{
	const EnvironmentView& v = g_environment;
	if (!v.active || v.snowCover < 0.02f)
		return 0;
	return (int)std::lround(std::min(1.0f, v.snowCover * 1.3f) * 16.0f);
}

void AddNightLights(Client* client, const Vector3& camera, const Vector3& target, float reach, std::vector<std::pair<float, std::array<float, 7>>>& list)
{
	const EnvironmentView& v = g_environment;
	const float dark = 1.0f - v.sun.daylight;
	// a lightning strike lights the land around it from its channel, blue-white, at night far
	// more than by day; before every fire and window (the list's nearest first)
	if (v.active && v.lightningFlash > 0.0f) {
		const float s = v.lightningFlash * (0.5f + 5.5f * dark);
		list.push_back({ 0.0f, { v.lightningPos.x, v.lightningPos.y + 90.0f, v.lightningPos.z, 900.0f, 0.72f * s, 0.85f * s, 1.15f * s } });
	}
	if (!v.active || dark < 0.05f)
		return;
	// The lit buildings (not walls, palisades, gates, towers, farms or foundations), gathered from
	// every object only when the objects change (their count) or every second (a foundation
	// finished, a building destroyed), not every frame: buildings don't move. Each frame only
	// these, by their distance from the point the camera looks at
	struct Lit { uint32_t id; Vector3 pos; };
	static std::vector<Lit> lit;
	static const Client* litClient = nullptr;
	static size_t litObjects = ~(size_t)0;
	static uint32_t litAt = 0;
	const uint32_t now = SDL_GetTicks();
	if (litClient != client || litObjects != client->idmap.size() || now - litAt > 1000) {
		litClient = client;
		litObjects = client->idmap.size();
		litAt = now;
		lit.clear();
		for (const auto& [id, obj] : client->idmap) {
			if (!obj || obj->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || (obj->flags & CommonGameObject::fTerminated))
				continue;
			const std::string& name = obj->blueprint->name;
			if (name.size() >= 10 && name.compare(name.size() - 10, 10, "Foundation") == 0)
				continue;
			// walls and palisades: no windows
			if (name.find("Stockade") != std::string::npos || name.find("Wall") != std::string::npos || name.find("Paling") != std::string::npos
				|| name.find("Gate") != std::string::npos || name.find("Tower") != std::string::npos || name.find("Farm") != std::string::npos)
				continue;
			// the ruins and an abandoned city's buildings (the Neutral Player's): nobody lives there
			// (as SceneEntity::SEFLAG_DARK; the user's play test 18 of 17.9, 2026-12-14: "The game
			// you loaded still had lights for ruined buildings")
			if (name.rfind("Ruined ", 0) == 0 || (name.size() > 10 && name.compare(name.size() - 10, 10, " Destroyed") == 0))
				continue;
			if (const CommonGameObject* owner = obj->getPlayer(); owner && owner->blueprint && owner->blueprint->name == "Neutral Player")
				continue;
			lit.push_back({ id, obj->position });
		}
	}
	// (each light out to the night light distance, faded over its last 30% as Ultra's lights;
	// it had ended at 220 units from the camera at full strength)
	const float fadeFrom = reach * 0.7f;
	for (const Lit& b : lit) {
		const float dx = b.pos.x - target.x, dz = b.pos.z - target.z;
		const float far = std::sqrt(dx * dx + dz * dz);
		if (far >= reach)
			continue;
		const float t = std::clamp((far - fadeFrom) / (reach - fadeFrom), 0.0f, 1.0f);
		const float fade = 1.0f - t * t * (3.0f - 2.0f * t);
		const float s = 1.4f * dark * fade;
		// a little flicker, steady per building
		const float flicker = 0.9f + 0.1f * std::sin(now / 1000.0f * 3.1f + b.id * 1.7f);
		std::array<float, 7> l = { b.pos.x, b.pos.y + 5.0f, b.pos.z, 30.0f,
			1.0f * s * flicker, 0.68f * s * flicker, 0.34f * s * flicker };
		list.push_back({ 1e7f + (b.pos - camera).sqlen3(), l });
	}
}
