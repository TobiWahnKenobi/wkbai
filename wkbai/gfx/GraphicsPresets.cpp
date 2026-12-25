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

// The settings a tier sets: member and wkconfig.json key. The tiers' values are in
// ApplyGraphicsPreset, one line per setting: Original, Low, Medium, High, Very high, Ultra.
#define WKBAI_PRESET_FIELDS(X) \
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
	static const int snow[] =              { 0, 0, 1, 1, 2, 2 };
	static const int ice[] =               { 0, 0, 1, 1, 2, 2 };
	static const bool rainbows[] =         { false, true, true, true, true, true };
	static const bool heatShimmer[] =      { false, false, true, true, true, true };
	static const int clouds[] =            { 0, 1, 3, 3, 3, 3 }; // Original, moving shadows, volumetric
	static const int cloudQuality[] =      { 0, 0, 0, 1, 2, 3 };
	static const int cloudDetail[] =       { 0, 0, 1, 1, 1, 2 };
	static const bool skyGI[] =            { false, false, true, true, true, true };
	static const int dynamicGI[] =         { 0, 0, 0, 1, 2, 3 };
	static const bool skyLight[] =         { false, true, true, true, true, true };
	static const bool modelLighting[] =    { false, true, true, true, true, true }; // per pixel (Original: per vertex)
	static const int modelReflections[] =  { 0, 0, 0, 1, 1, 1 }; // (Ultra: 2 with ray tracing)
	static const int pomModels[] =         { 0, 0, 1, 2, 2, 2 };
	static const int pomTerrain[] =        { 0, 0, 0, 0, 2, 3 };
	static const int tessellation[] =      { 0, 0, 1, 2, 2, 3 };
	static const int extendMap[] =         { 0, 0, 0, 0, 1, 2 }; // Near, Far
	static const bool farLandTextures[] =  { false, false, false, false, false, true };
	static const bool grass[] =            { false, false, true, true, true, true };
	static const float grassDensity[] =    { 3.0f, 3.0f, 1.5f, 3.0f, 3.0f, 4.0f };
	static const float grassDistance[] =   { 80.0f, 80.0f, 60.0f, 80.0f, 120.0f, 160.0f };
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
	rs.skyGI = skyGI[t];
	rs.dynamicGI = dynamicGI[t];
	rs.skyLight = skyLight[t];
	rs.modelLighting = modelLighting[t];
	rs.modelReflections = rt ? 2 : modelReflections[t];
	rs.pomModels = pomModels[t];
	rs.pomTerrain = pomTerrain[t];
	rs.terrainTessellation = tessellation[t];
	rs.extendMap = extendMap[t];
	rs.extendMapDetail = 1;
	rs.extendMapShadows = true;
	rs.farLandTextures = farLandTextures[t];
	rs.farLandTrees = farLandTextures[t]; // (Ultra's, with the far land)
	rs.farLandTreeShadows = farLandTextures[t];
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
	// the fastest cards, for Ultra (with ray tracing and 12 GB or more)
	static const char* const ultraCards[] = { "RTX 4080", "RTX 4090", "RTX 5080", "RTX 5090", "RX 7900", "RX 9070 XT", nullptr };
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
	if (gpu.rayTracing && gpu.vramMB >= 12 * 1024 && nameHas(gpu.name, ultraCards)) {
		tier = PRESET_ULTRA;
		say(Tr("gpu.fastest", "on the list of the fastest cards, with ray tracing and 12 GB or more: Ultra"));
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
