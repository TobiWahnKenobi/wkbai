// wkbai - graphics presets (quality tiers), the first start's tier from the graphics card
// Licensed under the GNU General Public License 3

#include "GraphicsPresets.h"
#include "RenderSettings.h"
#include "../Localization.h"
#include "../settings.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <set>

GpuInfo g_gpuInfo;

// The settings that make a tier: member and wkconfig.json key. The tiers' values are in
// ApplyGraphicsPreset, one line per setting: Original, Low, Medium, High, Very high, Ultra.
// (V1: those of the tiers' first version, PRESET_VERSION 1, by which older files are recognised)
#define WKBAI_PRESET_FIELDS_V1(X) \
	X(waterQuality, "waterSetting") X(waterfalls, "waterfalls") X(waterFlow, "waterFlow") \
	X(ssReflections, "ssReflections") X(cloudReflections, "cloudReflections") X(rtReflections, "rtReflections") \
	X(fireQuality, "fireQuality") X(fireLights, "fireLights") \
	X(weatherEffects, "weatherEffects") X(snowQuality, "snowQuality") X(iceQuality, "iceQuality") \
	X(rainbows, "rainbows") X(heatShimmer, "heatShimmer") \
	X(cloudShadows, "cloudShadows") X(dynamicClouds, "dynamicClouds") X(cloudQuality, "cloudQuality") X(cloudDetail, "cloudDetail") \
	X(skyGI, "skyGI") X(dynamicGI, "dynamicGI") X(skyLight, "skyLight") X(modelLighting, "modelLighting") \
	X(modelReflections, "modelReflections") X(pomModels, "pomModels") X(pomTerrain, "pomTerrain") \
	X(terrainTessellation, "terrainTessellation") X(extendMap, "extendMap") X(extendMapDetail, "extendMapDetail") \
	X(extendMapShadows, "extendMapShadows") X(farLandTextures, "farLandTextures") X(farLandTrees, "farLandTrees") X(farLandTreeShadows, "farLandTreeShadows") X(treeGroundShadows, "treeGroundShadows") \
	X(grass, "grass") X(grassDensity, "grassDensity") X(grassDistance, "grassDistance") X(grassWind, "grassWind") X(windTrees, "windTrees") \
	X(ssao, "ssao") X(bloom, "bloom") X(contactShadows, "contactShadows") X(antiAliasing, "antiAliasing") \
	X(staticShadows, "staticShadows") X(wallShadows, "wallShadows") X(realCharacterShadows, "realCharacterShadows") \
	X(shadowResolution, "shadowResolution") X(rtShadows, "rtShadows") X(anisotropy, "anisotropy")
#define WKBAI_PRESET_FIELDS_V2(X) \
	X(wetSurfaces, "wetSurfaces") X(leafScattering, "leafScattering") X(nightLightDistance, "nightLightDistance") \
	X(characterShadows, "characterShadows") X(bumpMapping, "bumpMapping")
#define WKBAI_PRESET_FIELDS(X) WKBAI_PRESET_FIELDS_V1(X) WKBAI_PRESET_FIELDS_V2(X)

const char* GraphicsPresetName(int preset)
{
	static const char* const names[PRESET_COUNT] = { "Original", "Low", "Medium", "High", "Very high", "Ultra" };
	return preset >= 0 && preset < PRESET_COUNT ? names[preset] : "Custom";
}

void ApplyGraphicsPreset(RenderSettings& rs, int preset, bool rayTracing)
{
	if (preset < 0 || preset >= PRESET_COUNT)
		return;
	const int t = preset;
	const bool rt = rayTracing && t == PRESET_ULTRA; // (Ultra's ray tracing; else Very high's)
	using R = RenderSettings;
	//                                       Original          Low           Medium           High           Very high         Ultra
	static const int water[] =             { R::WATER_ORIGINAL, R::WATER_LOW, R::WATER_MEDIUM, R::WATER_HIGH, R::WATER_VERYHIGH, R::WATER_ULTRA };
	static const int waterfalls[] =        { 0, 1, 2, 3, 3, 4 };
	static const bool waterFlow[] =        { false, true, true, true, true, true };
	static const bool ssReflections[] =    { false, true, true, true, true, true };
	static const bool cloudReflections[] = { false, false, true, true, true, true };
	static const int fire[] =              { 0, 1, 1, 2, 2, 2 };
	static const bool fireLights[] =       { false, true, true, true, true, true };
	static const int weather[] =           { 0, 0, 1, 2, 2, 3 };
	static const int snow[] =              { 0, 0, 1, 1, 2, 3 };
	static const int ice[] =               { 0, 0, 1, 1, 2, 2 };
	static const bool rainbows[] =         { false, true, true, true, true, true };
	static const bool heatShimmer[] =      { false, false, true, true, true, true };
	static const int clouds[] =            { 0, 1, 3, 3, 3, 3 }; // Original, moving shadows, volumetric
	static const int cloudQuality[] =      { 0, 0, 0, 1, 2, 3 };
	static const int cloudDetail[] =       { 0, 0, 1, 2, 3, 4 };
	static const bool cloudLevels[] =      { false, false, false, false, true, true }; // (not a tier's field: a tier with it changed is still that tier)
	static const bool skyGI[] =            { false, false, true, true, true, true };
	static const int dynamicGI[] =         { 0, 0, 0, 1, 2, 3 };
	static const bool skyLight[] =         { false, true, true, true, true, true };
	static const bool modelLighting[] =    { false, true, true, true, true, true }; // per pixel (Original: per vertex)
	static const int modelReflections[] =  { 0, 0, 0, 1, 1, 1 }; // (Ultra: 2 with ray tracing)
	static const int pomModels[] =         { 0, 0, 1, 2, 2, 2 };
	static const int pomTerrain[] =        { 0, 0, 0, 0, 2, 3 };
	static const int tessellation[] =      { 0, 0, 1, 2, 2, 3 };
	static const int extendMap[] =         { 0, 0, 0, 1, 2, 3 }; // Near, Far, Horizon
	static const int extendMapDetail[] =   { 1, 1, 1, 1, 1, 3 };
	static const bool farLand[] =          { false, false, false, false, true, true }; // its textures, trees and their shadows
	static const bool grass[] =            { false, false, true, true, true, true };
	// (the blades are built in steps of 6 per square unit, TerrainGrassBuilder::BuildDensity: up to 6 no more memory)
	static const float grassDensity[] =    { 3.0f, 3.0f, 1.5f, 3.0f, 4.0f, 6.0f };
	static const float grassDistance[] =   { 80.0f, 80.0f, 60.0f, 80.0f, 120.0f, 200.0f }; // (the slider ends at 250)
	static const int grassWind[] =         { 0, 0, 1, 2, 2, 2 };
	static const int windTrees[] =         { 0, 1, 2, 2, 2, 2 };
	static const bool ssao[] =             { false, false, true, true, true, true };
	static const bool bloom[] =            { false, false, true, true, true, true };
	static const bool contactShadows[] =   { false, false, false, true, true, true };
	static const bool treeGround[] =       { false, true, true, true, true, true };
	static const int antiAliasing[] =      { 0, 1, 2, 3, 3, 3 }; // off, FXAA, TAA, AMD FSR 3.1
	static const bool wallShadows[] =      { false, true, true, true, true, true };
	static const bool realCharacter[] =    { false, false, true, true, true, true };
	static const int shadowResolution[] =  { 1, 1, 1, 2, 4, 4 };
	static const int anisotropy[] =        { 1, 4, 8, 16, 16, 16 };
	static const int wetSurfaces[] =       { 0, 0, 1, 2, 2, 2 };
	static const bool leafScattering[] =   { false, true, true, true, true, true };
	static const float nightLights[] =     { 240.0f, 240.0f, 240.0f, 240.0f, 300.0f, 400.0f };
	// The view and the look (OwnPresetChoices): Original the original's view distance and fog,
	// further with each tier as more is drawn out there; Very high to its far land's end (a fixed
	// distance, so that the giant maps' cost stays bounded), Ultra to the horizon: the whole map, its
	// distance fog so far out that none lies on the map, only the weather's haze (the user's choice,
	// 2026-12-26; not fogOff, which takes the weather's haze away too)
	static const float viewDistance[] =    { 350.0f, 500.0f, 700.0f, 1000.0f, 5000.0f, 0.0f }; // 0: the whole map
	static const float fogStart[] =        { 0.5f, 0.5f, 0.5f, 0.6f, 0.7f, 0.7f };
	static const bool airFog[] =           { false, true, true, true, true, true };
	static const bool fogMap[] =           { false, false, false, true, true, true }; // (not in sameView: a tier with it changed is still that tier)
	static const bool hdrLook[] =          { false, true, true, true, true, true };
	static const float terrainFresnel[] =  { 0.0f, 0.35f, 0.35f, 0.35f, 0.35f, 0.35f };

	rs.waterQuality = water[t];
	rs.waterfalls = waterfalls[t];
	rs.waterFlow = waterFlow[t];
	rs.ssReflections = ssReflections[t];
	rs.cloudReflections = cloudReflections[t];
	rs.rtReflections = rt;
	rs.fireQuality = fire[t];
	rs.fireLights = fireLights[t];
	rs.weatherEffects = weather[t];
	rs.snowQuality = snow[t];
	rs.iceQuality = ice[t];
	rs.rainbows = rainbows[t];
	rs.heatShimmer = heatShimmer[t];
	rs.cloudShadows = true;
	rs.dynamicClouds = clouds[t];
	rs.cloudQuality = cloudQuality[t];
	rs.cloudDetail = cloudDetail[t];
	rs.cloudLevels = cloudLevels[t];
	rs.skyGI = skyGI[t];
	rs.dynamicGI = dynamicGI[t];
	rs.skyLight = skyLight[t];
	rs.modelLighting = modelLighting[t];
	rs.modelReflections = rt ? 2 : modelReflections[t];
	rs.pomModels = pomModels[t];
	rs.pomTerrain = pomTerrain[t];
	rs.terrainTessellation = tessellation[t];
	rs.extendMap = extendMap[t];
	rs.extendMapDetail = extendMapDetail[t];
	rs.extendMapShadows = true;
	rs.farLandTextures = farLand[t];
	rs.farLandTrees = farLand[t];
	rs.farLandTreeShadows = farLand[t];
	rs.treeGroundShadows = treeGround[t];
	rs.grass = grass[t];
	rs.grassDensity = grassDensity[t];
	rs.grassDistance = grassDistance[t];
	rs.grassWind = grassWind[t];
	rs.windTrees = windTrees[t];
	rs.ssao = ssao[t];
	rs.bloom = bloom[t];
	rs.contactShadows = contactShadows[t];
	rs.antiAliasing = antiAliasing[t];
	rs.staticShadows = true;
	rs.wallShadows = wallShadows[t];
	rs.realCharacterShadows = realCharacter[t];
	rs.shadowResolution = shadowResolution[t];
	rs.rtShadows = rt;
	rs.anisotropy = anisotropy[t];
	rs.wetSurfaces = wetSurfaces[t];
	rs.leafScattering = leafScattering[t];
	rs.nightLightDistance = nightLights[t];
	rs.characterShadows = true;
	rs.bumpMapping = true;

	rs.farClipWholeMap = viewDistance[t] <= 0.0f;
	if (!rs.farClipWholeMap)
		rs.farClip = viewDistance[t];
	rs.fogOff = false;
	rs.fogCustom = false; // (the player's own distances kept for when they turn them on again)
	rs.fogStart = fogStart[t];
	rs.airFog = airFog[t];
	rs.fogMap = fogMap[t];
	rs.hdrLook = hdrLook[t];
	rs.terrainFresnel = terrainFresnel[t];
}

namespace {
	bool same(bool a, bool b) { return a == b; }
	bool same(int a, int b) { return a == b; }
	bool same(float a, float b) { return std::fabs(a - b) <= 1e-3f * std::max(1.0f, std::fabs(b)); }
}

bool SamePresetFields(const RenderSettings& a, const RenderSettings& b)
{
#define WKBAI_SAME(member, key) if (!same(a.member, b.member)) return false;
	WKBAI_PRESET_FIELDS(WKBAI_SAME)
#undef WKBAI_SAME
	return true;
}

int DetectGraphicsPreset(const RenderSettings& rs, bool rayTracing)
{
	for (int t = 0; t < PRESET_COUNT; t++) {
		RenderSettings tier = rs;
		ApplyGraphicsPreset(tier, t, rayTracing);
		if (SamePresetFields(tier, rs))
			return t;
	}
	return PRESET_CUSTOM;
}

namespace {
	// the view distance and the fog as drawn: what the other settings make idle doesn't count
	bool sameView(const RenderSettings& a, const RenderSettings& b)
	{
		if (a.farClipWholeMap != b.farClipWholeMap || (!a.farClipWholeMap && !same(a.farClip, b.farClip)) || a.fogOff != b.fogOff)
			return false;
		if (a.fogOff)
			return true;
		if (a.fogCustom != b.fogCustom)
			return false;
		if (a.fogCustom)
			return same(a.fogNear, b.fogNear) && same(a.fogFar, b.fogFar);
		return same(a.fogStart, b.fogStart) && a.airFog == b.airFog;
	}
	bool sameLook(const RenderSettings& a, const RenderSettings& b)
	{
		return a.hdrLook == b.hdrLook && same(a.terrainFresnel, b.terrainFresnel);
	}
	void copyView(RenderSettings& to, const RenderSettings& from)
	{
		to.farClipWholeMap = from.farClipWholeMap; to.farClip = from.farClip;
		to.fogOff = from.fogOff; to.fogCustom = from.fogCustom; to.fogStart = from.fogStart;
		to.fogNear = from.fogNear; to.fogFar = from.fogFar; to.airFog = from.airFog;
	}

	// The tiers of PRESET_VERSION 1 (until 2026-12-26), for the files saved with them: today's but
	// for these. (Change one of today's values and its old one belongs here.)
	void applyPresetV1(RenderSettings& rs, int t, bool rayTracing)
	{
		static const int cloudDetail[] = { 0, 0, 1, 1, 1, 2 }, snow[] = { 0, 0, 1, 1, 2, 2 }, extendMap[] = { 0, 0, 0, 0, 1, 2 };
		static const float grassDensity[] = { 3.0f, 3.0f, 1.5f, 3.0f, 3.0f, 4.0f }, grassDistance[] = { 80.0f, 80.0f, 60.0f, 80.0f, 120.0f, 160.0f };
		ApplyGraphicsPreset(rs, t, rayTracing);
		rs.cloudDetail = cloudDetail[t];
		rs.snowQuality = snow[t];
		rs.extendMap = extendMap[t];
		rs.extendMapDetail = 1;
		rs.farLandTextures = rs.farLandTrees = rs.farLandTreeShadows = t == PRESET_ULTRA;
		rs.grassDensity = grassDensity[t];
		rs.grassDistance = grassDistance[t];
	}

	// the tier of version 1 that wkconfig.json's settings (loaded into rs) are, or PRESET_CUSTOM.
	// A key that came after the first tiers and isn't in the file yet doesn't count; all the
	// others must be there (wkbai's own save, not a file with a few settings by hand)
	int detectPresetV1(const RenderSettings& rs, bool rayTracing)
	{
		static const std::set<std::string> later = { "farLandTrees", "farLandTreeShadows", "treeGroundShadows" };
		for (int t = 0; t < PRESET_COUNT; t++) {
			RenderSettings tier = rs;
			applyPresetV1(tier, t, rayTracing);
			bool match = true;
#define WKBAI_SAME_V1(member, key) \
			if (!g_settings.contains(key)) match = match && later.count(key) != 0; \
			else match = match && same(tier.member, rs.member);
			WKBAI_PRESET_FIELDS_V1(WKBAI_SAME_V1)
#undef WKBAI_SAME_V1
			if (match)
				return t;
		}
		return PRESET_CUSTOM;
	}
}

unsigned OwnPresetChoices(const RenderSettings& rs, int preset, bool rayTracing)
{
	if (preset < 0 || preset >= PRESET_COUNT)
		return 0;
	RenderSettings tier = rs;
	ApplyGraphicsPreset(tier, preset, rayTracing);
	return (sameView(tier, rs) ? 0 : PRESET_OWN_VIEW) | (sameLook(tier, rs) ? 0 : PRESET_OWN_LOOK);
}

int UpgradeSavedPreset()
{
	for (const char* key : { "benchmark", "menuTest", "lobbyTest", "campaignTest", "playerBenchmarkTest" })
		if (g_settings.contains(key))
			return PRESET_CUSTOM;
	if (g_settings.value("test", false) || g_settings.value("graphicsPresetVersion", 1) >= PRESET_VERSION)
		return PRESET_CUSTOM;
	RenderSettings& rs = g_renderSettings;
	const bool rt = g_gpuInfo.rayTracing;
	const int tier = detectPresetV1(rs, rt);
	if (tier == PRESET_CUSTOM)
		return PRESET_CUSTOM; // (the player's own mix, as it is)
	// the tier's settings of today, but what the tiers didn't set then and the player had changed
	// stays (the view and fog as a whole)
	const RenderSettings def, player = rs;
	ApplyGraphicsPreset(rs, tier, rt);
	std::string kept;
	if (!sameView(player, def)) {
		copyView(rs, player);
		kept += " view-and-fog";
	}
	if (player.hdrLook != def.hdrLook) {
		rs.hdrLook = player.hdrLook;
		kept += " hdrLook";
	}
	if (!same(player.terrainFresnel, def.terrainFresnel)) {
		rs.terrainFresnel = player.terrainFresnel;
		kept += " terrainFresnel";
	}
#define WKBAI_KEEP(member, key) if (!same(player.member, def.member)) { rs.member = player.member; kept += " " key; }
	WKBAI_PRESET_FIELDS_V2(WKBAI_KEEP)
#undef WKBAI_KEEP
	rs.applyExtendMap();
	if (tier == PRESET_ULTRA)
		g_settings["graphicsPresetNote"] = "Ultra"; // (the Quality page tells once: TakePresetNote)
	printf("GRAPHICS quality %s: saved by an earlier version, now with this one's settings (the player's own kept:%s)\n",
		GraphicsPresetName(tier), kept.empty() ? " none" : kept.c_str());
	rs.save();
	return tier;
}

void NoteGraphicsPreset(const RenderSettings& rs)
{
	g_settings["graphicsPreset"] = GraphicsPresetName(DetectGraphicsPreset(rs, g_gpuInfo.rayTracing));
	g_settings["graphicsPresetVersion"] = PRESET_VERSION;
}

const std::vector<std::string>& GraphicsPresetFields()
{
#define WKBAI_KEY(member, key) key,
	static const std::vector<std::string> keys = { WKBAI_PRESET_FIELDS(WKBAI_KEY) };
#undef WKBAI_KEY
	return keys;
}

namespace {
	std::string lower(std::string s)
	{
		for (char& c : s)
			c = (char)std::tolower((unsigned char)c);
		return s;
	}

	bool nameHas(const std::string& name, const char* const* list)
	{
		const std::string n = lower(name);
		for (; *list; list++)
			if (n.find(lower(*list)) != std::string::npos)
				return true;
		return false;
	}
}

int GpuPresetTier(const GpuInfo& gpu, std::string* why)
{
	auto say = [why](const std::string& text) { if (why) *why = text; };
	// the one card that starts on Ultra (the user's choice, 2026-12-26: towards the horizon Ultra
	// needs some 1.5 times an RX 6900 XT for 60 fps); its laptop namesake is a much slower chip
	static const char* const ultraCards[] = { "RTX 5090", nullptr };
	static const char* const laptop[] = { "Laptop", "Mobile", "Max-Q", nullptr };
	// integrated graphics fast enough for Medium
	static const char* const strongIntegrated[] = { "Radeon 780M", "Radeon 880M", "Radeon 890M", "Radeon 8050S", "Radeon 8060S",
		"Arc 130V", "Arc 140V", nullptr };
	if (!gpu.known) {
		say(Tr("gpu.unknown", "graphics card unknown: Medium"));
		return PRESET_MEDIUM;
	}
	if (gpu.type == GpuInfo::SOFTWARE) {
		say(Tr("gpu.software", "software renderer: Original"));
		return PRESET_ORIGINAL;
	}
	const std::string n = lower(gpu.name);
	const bool appleStrong = n.find("apple m") != std::string::npos
		&& (n.find(" pro") != std::string::npos || n.find(" max") != std::string::npos || n.find(" ultra") != std::string::npos);
	if (gpu.type == GpuInfo::INTEGRATED) {
		if (appleStrong || nameHas(gpu.name, strongIntegrated)) {
			say(Tr("gpu.strong-integrated", "integrated graphics on the list of strong ones: Medium"));
			return PRESET_MEDIUM;
		}
		say(Tr("gpu.integrated", "integrated graphics: Low"));
		return PRESET_LOW;
	}
	if (gpu.type == GpuInfo::UNKNOWN && gpu.vramMB == 0) {
		say(Tr("gpu.kind-unknown", "graphics card's kind and memory unknown: Medium"));
		return PRESET_MEDIUM;
	}
	int tier;
	if (gpu.vramMB < 3 * 1024) {
		tier = PRESET_LOW;
		say(Tr("gpu.under-3-gb", "under 3 GB of graphics memory: Low"));
	}
	else if (gpu.vramMB < 6 * 1024) {
		tier = PRESET_MEDIUM;
		say(Tr("gpu.3-to-6-gb", "3 to 6 GB of graphics memory: Medium"));
	}
	else if (gpu.vramMB < 10 * 1024) {
		tier = PRESET_HIGH;
		say(Tr("gpu.6-to-10-gb", "6 to 10 GB of graphics memory: High"));
	}
	else {
		tier = PRESET_VERYHIGH;
		say(Tr("gpu.10-gb", "10 GB of graphics memory or more: Very high"));
	}
	if (!gpu.rayTracing && tier > PRESET_HIGH) {
		tier = PRESET_HIGH;
		say(Tr("gpu.no-ray-tracing", "no ray tracing (a card of an earlier generation): at most High"));
	}
	if (gpu.rayTracing && gpu.vramMB >= 12 * 1024 && nameHas(gpu.name, ultraCards) && !nameHas(gpu.name, laptop)) {
		tier = PRESET_ULTRA;
		say(Tr("gpu.rtx-5090", "GeForce RTX 5090 (not the laptop one): Ultra"));
	}
	return tier;
}

int GraphicsPresetByName(const std::string& name)
{
	auto squash = [](const std::string& s) {
		std::string out;
		for (char c : s)
			if (c != ' ' && c != '_' && c != '-')
				out += (char)std::tolower((unsigned char)c);
		return out;
	};
	for (int t = 0; t < PRESET_COUNT; t++)
		if (squash(name) == squash(GraphicsPresetName(t)))
			return t;
	return PRESET_CUSTOM;
}

void ApplyBenchmarkPreset()
{
	const nlohmann::json bm = g_settings.value("benchmark", nlohmann::json());
	if (!bm.is_object() || !bm.contains("preset"))
		return;
	const int t = GraphicsPresetByName(bm.value("preset", std::string()));
	if (t == PRESET_CUSTOM) {
		printf("Benchmark: no graphics quality named \"%s\"\n", bm.value("preset", std::string()).c_str());
		return;
	}
	const bool rt = g_gpuInfo.rayTracing && bm.value("rayTracing", true);
	ApplyGraphicsPreset(g_renderSettings, t, rt);
	g_renderSettings.applyExtendMap();
	printf("Benchmark: graphics quality %s (ray tracing %s)\n", GraphicsPresetName(t), rt ? "on" : "off");
}

bool FirstStartPresetDue()
{
	// (tests: "detectGraphicsPreset": true applies it whatever the file holds)
	if (g_settings.value("detectGraphicsPreset", false))
		return true;
	// any graphics setting of the player's, or one of an older wkbai (the water's former keys)
	for (const std::string& key : GraphicsPresetFields())
		if (g_settings.contains(key))
			return false;
	for (const char* key : { "waterLevel", "waterQuality", "waterSurface", "waterDetail", "graphicsPresetChosen" })
		if (g_settings.contains(key))
			return false;
	// only the keys of a new wkconfig.json (settings.cpp's ResetDefaultSettings, the installer's,
	// the game folder found at the first start): a test's file has keys of its own
	static const std::set<std::string> fresh = { "gamePath", "gameVersion", "musicEnabled", "renderer", "diligentBackend",
		"enhancedGraphics", "vsync", "language" };
	for (const auto& [key, value] : g_settings.items())
		if (!fresh.count(key))
			return false;
	return true;
}

void ApplyFirstStartPreset()
{
	if (!FirstStartPresetDue())
		return;
	std::string why;
	const int tier = GpuPresetTier(g_gpuInfo, &why);
	why = Loc::SourceOf(why); // (the config and the log are in English)
	ApplyGraphicsPreset(g_renderSettings, tier, g_gpuInfo.rayTracing);
	g_renderSettings.applyExtendMap();
	g_settings["graphicsPresetChosen"] = { { "preset", GraphicsPresetName(tier) }, { "rule", why }, { "adapter", g_gpuInfo.name },
		{ "vramMB", g_gpuInfo.vramMB }, { "rayTracing", g_gpuInfo.rayTracing } };
	printf("GRAPHICS first start: adapter \"%s\" (vendor 0x%04X, %s, %llu MB, ray tracing %s, %s) -> %s (%s)\n",
		g_gpuInfo.name.c_str(), g_gpuInfo.vendorId,
		g_gpuInfo.type == GpuInfo::DISCRETE ? "discrete" : g_gpuInfo.type == GpuInfo::INTEGRATED ? "integrated" : g_gpuInfo.type == GpuInfo::SOFTWARE ? "software" : "kind unknown",
		g_gpuInfo.vramMB, g_gpuInfo.rayTracing ? "yes" : "no", g_gpuInfo.backend.empty() ? "no Diligent renderer" : g_gpuInfo.backend.c_str(),
		GraphicsPresetName(tier), why.c_str());
	g_renderSettings.save();
}
