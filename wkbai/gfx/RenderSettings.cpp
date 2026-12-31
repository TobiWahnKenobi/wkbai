// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "RenderSettings.h"
#include "GraphicsPresets.h"

bool g_terrainTessellationActive = false;
bool g_terrainDrawsFlood = false;
#include "../settings.h"
#include <nlohmann/json.hpp>

RenderSettings g_renderSettings;

float RenderSettings::renderScale() const
{
	// FSR's presets: 1.3, 1.5, 1.7 and 2 times smaller per side
	static const float scales[5] = { 1.0f, 1.0f / 1.3f, 1.0f / 1.5f, 1.0f / 1.7f, 0.5f };
	return scales[std::clamp(upscaling, 0, 4)];
}

void RenderSettings::resetPicture()
{
	const RenderSettings def;
	exposure = def.exposure; brightness = def.brightness; contrast = def.contrast; saturation = def.saturation;
	vibrance = def.vibrance; filmicContrast = def.filmicContrast;
	lookTemperature = def.lookTemperature; lookTint = def.lookTint;
	lookShadows = def.lookShadows; lookMidtones = def.lookMidtones; lookHighlights = def.lookHighlights;
	vignette = def.vignette; filmGrain = def.filmGrain;
	bloomThreshold = def.bloomThreshold; bloomIntensity = def.bloomIntensity;
	lightShaftStrength = def.lightShaftStrength;
}

void RenderSettings::load()
{
	const RenderSettings def;
	const float far = g_settings.value<float>("farClip", def.farClip);
	farClipWholeMap = far <= 0.0f;
	farClip = farClipWholeMap ? def.farClip : far;
	fogStart = g_settings.value<float>("fogStart", def.fogStart);
	fogOff = g_settings.value<bool>("fogOff", def.fogOff);
	fogCustom = g_settings.value<bool>("fogCustom", def.fogCustom);
	fogNear = g_settings.value<float>("fogNear", def.fogNear);
	fogFar = g_settings.value<float>("fogFar", def.fogFar);
	edgeFog = g_settings.value<bool>("edgeFog", def.edgeFog);
	edgeFogStart = g_settings.value<float>("edgeFogStart", def.edgeFogStart);
	edgeFogOpaque = g_settings.value<float>("edgeFogOpaque", def.edgeFogOpaque);
	const auto fog = g_settings.value("fogColourOverride", nlohmann::json());
	fogColourOverride = fog.is_array() && fog.size() == 3;
	if (fogColourOverride)
		for (int i = 0; i < 3; i++)
			fogColour[i] = fog[i].get<float>();
	fovYDegrees = g_settings.value<float>("fieldOfView", def.fovYDegrees);
	exposure = g_settings.value<float>("exposure", def.exposure);
	brightness = g_settings.value<float>("brightness", def.brightness);
	contrast = g_settings.value<float>("contrast", def.contrast);
	saturation = g_settings.value<float>("saturation", def.saturation);
	hdrLook = g_settings.value<bool>("hdrLook", def.hdrLook);
	eyeAdaptation = g_settings.value<bool>("eyeAdaptation", def.eyeAdaptation);
	hdrOutput = g_settings.value<bool>("hdrOutput", def.hdrOutput);
	paperWhite = std::clamp(g_settings.value<float>("paperWhite", def.paperWhite), 80.0f, 500.0f);
	hdrPeak = std::clamp(g_settings.value<float>("hdrPeak", def.hdrPeak), 0.0f, 10000.0f);
	vibrance = std::clamp(g_settings.value<float>("vibrance", def.vibrance), 0.0f, 1.0f);
	filmicContrast = std::clamp(g_settings.value<float>("filmicContrast", def.filmicContrast), 0.0f, 2.0f);
	lookTemperature = std::clamp(g_settings.value<float>("lookTemperature", def.lookTemperature), -1.0f, 1.0f);
	lookTint = std::clamp(g_settings.value<float>("lookTint", def.lookTint), -1.0f, 1.0f);
	lookShadows = std::clamp(g_settings.value<float>("lookShadows", def.lookShadows), -1.0f, 1.0f);
	lookMidtones = std::clamp(g_settings.value<float>("lookMidtones", def.lookMidtones), -1.0f, 1.0f);
	lookHighlights = std::clamp(g_settings.value<float>("lookHighlights", def.lookHighlights), -1.0f, 1.0f);
	vignette = std::clamp(g_settings.value<float>("vignette", def.vignette), 0.0f, 1.0f);
	filmGrain = std::clamp(g_settings.value<float>("filmGrain", def.filmGrain), 0.0f, 1.0f);
	sky = g_settings.value<bool>("sky", def.sky);
	skyModel = std::clamp(g_settings.value<int>("skyModel", def.skyModel), 0, 1);
	cloudShadows = g_settings.value<bool>("cloudShadows", def.cloudShadows);
	// "waterSetting" (the eight levels, WATER_*), or migrated so that an older file keeps its look:
	// "waterLevel" (six: Off, the textured water with ripples now called Very low, Low, Medium,
	// High, Ultra), the older "waterQuality" (four: Off, that textured water, Low, High) and the
	// switches "waterSurface" and "waterDetail" before it
	if (g_settings.contains("waterSetting"))
		waterQuality = std::clamp(g_settings.value<int>("waterSetting", def.waterQuality), 0, (int)WATER_LEVELS - 1);
	else {
		static const int fromSix[6] = { WATER_OFF, WATER_VERYLOW, WATER_LOW, WATER_MEDIUM, WATER_HIGH, WATER_ULTRA };
		static const int fromFour[4] = { WATER_OFF, WATER_VERYLOW, WATER_LOW, WATER_HIGH };
		if (g_settings.contains("waterLevel"))
			waterQuality = fromSix[std::clamp(g_settings.value<int>("waterLevel", 4), 0, 5)];
		else if (g_settings.contains("waterQuality"))
			waterQuality = fromFour[std::clamp(g_settings.value<int>("waterQuality", 3), 0, 3)];
		else if (g_settings.contains("waterSurface") || g_settings.contains("waterDetail"))
			waterQuality = !g_settings.value<bool>("waterSurface", true) ? WATER_OFF : !g_settings.value<bool>("waterDetail", true) ? WATER_VERYLOW : def.waterQuality;
		else
			waterQuality = def.waterQuality;
	}
	waterfalls = std::clamp(g_settings.value<int>("waterfalls", def.waterfalls), 0, 4);
	waterFlow = g_settings.value<bool>("waterFlow", def.waterFlow);
	fireLights = g_settings.value<bool>("fireLights", def.fireLights);
	fireQuality = std::clamp(g_settings.value<int>("fireQuality", def.fireQuality), 0, 2);
	weatherEffects = std::clamp(g_settings.value<int>("weatherEffects", def.weatherEffects), 0, 3);
	wetSurfaces = std::clamp(g_settings.value<int>("wetSurfaces", def.wetSurfaces), 0, 2);
	snowQuality = std::clamp(g_settings.value<int>("snowQuality", def.snowQuality), 0, 3);
	farLandCache = g_settings.value<bool>("farLandCache", def.farLandCache);
	farLandCacheMB = std::clamp(g_settings.value<int>("farLandCacheMB", def.farLandCacheMB), 64, 65536);
	iceQuality = std::clamp(g_settings.value<int>("iceQuality", def.iceQuality), 0, 2);
	rainbows = g_settings.value<bool>("rainbows", def.rainbows);
	heatShimmer = g_settings.value<bool>("heatShimmer", def.heatShimmer);
	skyGI = g_settings.value<bool>("skyGI", def.skyGI);
	dynamicGI = std::clamp(g_settings.value<int>("dynamicGI", def.dynamicGI), 0, 3);
	dynamicGIStrength = std::clamp(g_settings.value<float>("dynamicGIStrength", def.dynamicGIStrength), 0.0f, 3.0f);
	emissiveLightStrength = std::clamp(g_settings.value<float>("emissiveLightStrength", def.emissiveLightStrength), 0.0f, 3.0f);
	airFog = g_settings.value<bool>("airFog", def.airFog);
	{
		// (a file from before it: as its tier has it)
		const int tier = GraphicsPresetByName(g_settings.value<std::string>("graphicsPreset", ""));
		fogMap = g_settings.value<bool>("fogMap", tier == PRESET_CUSTOM ? def.fogMap : tier >= PRESET_HIGH);
	}
	nightLightDistance = std::clamp(g_settings.value<float>("nightLightDistance", def.nightLightDistance), 100.0f, 600.0f);
	dynamicClouds = std::clamp(g_settings.value<int>("dynamicClouds", def.dynamicClouds), 0, 3);
	cloudQuality = std::clamp(g_settings.value<int>("cloudQuality", def.cloudQuality), 0, 3);
	cloudDetail = std::clamp(g_settings.value<int>("cloudDetail", def.cloudDetail), 0, 4);
	cloudReuse = g_settings.value<bool>("cloudReuse", def.cloudReuse);
	cloudWeather = std::clamp(g_settings.value<int>("cloudWeather", def.cloudWeather), 0, 10);
	cloudCover = std::clamp(g_settings.value<float>("cloudCover", def.cloudCover), 0.0f, 1.0f);
	lightShaftStrength = std::clamp(g_settings.value<float>("lightShaftStrength", def.lightShaftStrength), 0.0f, 4.0f);
	rtShadows = g_settings.value<bool>("rtShadows", def.rtShadows);
	contactShadows = g_settings.value<bool>("contactShadows", def.contactShadows);
	rtReflections = g_settings.value<bool>("rtReflections", def.rtReflections);
	cloudReflections = g_settings.value<bool>("cloudReflections", def.cloudReflections);
	cloudsFromAbove = g_settings.value<bool>("cloudsFromAbove", def.cloudsFromAbove);
	{
		// (a file from before it: as its tier has it)
		const int tier = GraphicsPresetByName(g_settings.value<std::string>("graphicsPreset", ""));
		cloudLevels = g_settings.value<bool>("cloudLevels", tier == PRESET_CUSTOM ? def.cloudLevels : tier >= PRESET_VERYHIGH);
	}
	ssReflections = g_settings.value<bool>("ssReflections", def.ssReflections);
	modelReflections = std::clamp(g_settings.value<int>("modelReflections", def.modelReflections), 0, 2);
	terrainFresnel = g_settings.value<float>("terrainFresnel", def.terrainFresnel);
	grass = g_settings.value<bool>("grass", def.grass);
	windTrees = std::clamp(g_settings.value<int>("windTrees", def.windTrees), 0, 2);
	leafScattering = g_settings.value<bool>("leafScattering", def.leafScattering);
	grassWind = std::clamp(g_settings.value<int>("grassWind", def.grassWind), 0, 2);
	terrainTessellation = std::clamp(g_settings.value<int>("terrainTessellation", def.terrainTessellation), 0, 3);
	extendMap = std::clamp(g_settings.value<int>("extendMap", def.extendMap), 0, 3);
	extendMapDetail = std::clamp(g_settings.value<int>("extendMapDetail", def.extendMapDetail), 0, 3);
	extendMapShadows = g_settings.value<bool>("extendMapShadows", def.extendMapShadows);
	farLandTextures = g_settings.value<bool>("farLandTextures", def.farLandTextures);
	farLandTrees = g_settings.value<bool>("farLandTrees", def.farLandTrees);
	farLandTreeShadows = g_settings.value<bool>("farLandTreeShadows", def.farLandTreeShadows);
	treeGroundShadows = g_settings.value<bool>("treeGroundShadows", def.treeGroundShadows);
	grassDensity = g_settings.value<float>("grassDensity", def.grassDensity);
	grassHeight = g_settings.value<float>("grassHeight", def.grassHeight);
	motionBlur = std::clamp(g_settings.value<float>("motionBlur", def.motionBlur), 0.0f, 1.0f);
	tiltShift = std::clamp(g_settings.value<float>("tiltShift", def.tiltShift), 0.0f, 1.0f);
	grassDistance = g_settings.value<float>("grassDistance", def.grassDistance);
	bumpMapping = g_settings.value<bool>("bumpMapping", def.bumpMapping);
	pomTerrain = std::clamp(g_settings.value<int>("pomTerrain", def.pomTerrain), 0, 3);
	pomModels = std::clamp(g_settings.value<int>("pomModels", def.pomModels), 0, 2);
	pomModelsDepth = std::clamp(g_settings.value<float>("pomModelsDepth", def.pomModelsDepth), 0.0f, 4.0f);
	pomTerrainDepth = std::clamp(g_settings.value<float>("pomTerrainDepth", def.pomTerrainDepth), 0.0f, 4.0f);
	modelLighting = g_settings.value<bool>("modelLighting", def.modelLighting);
	modelSpecular = g_settings.value<float>("modelSpecular", def.modelSpecular);
	modelDetailNormals = g_settings.value<float>("modelDetailNormals", def.modelDetailNormals);
	skyLight = g_settings.value<bool>("skyLight", def.skyLight);
	terrainOriginalLight = g_settings.value<bool>("terrainOriginalLight", def.terrainOriginalLight);
	characterShadows = g_settings.value<bool>("characterShadows", def.characterShadows);
	realCharacterShadows = g_settings.value<bool>("realCharacterShadows", def.realCharacterShadows);
	wallShadows = g_settings.value<bool>("wallShadows", def.wallShadows);
	stainedGlass = g_settings.value<bool>("stainedGlass", def.stainedGlass);
	fogOfWarBrightness = g_settings.value<float>("fogOfWarBrightness", def.fogOfWarBrightness);
	ssao = g_settings.value<bool>("ssao", def.ssao);
	bloom = g_settings.value<bool>("bloom", def.bloom);
	ssaoRadius = g_settings.value<float>("ssaoRadius", def.ssaoRadius);
	ssaoStrength = g_settings.value<float>("ssaoStrength", def.ssaoStrength);
	bloomThreshold = g_settings.value<float>("bloomThreshold", def.bloomThreshold);
	bloomIntensity = g_settings.value<float>("bloomIntensity", def.bloomIntensity);
	antiAliasing = std::clamp(g_settings.value<int>("antiAliasing", def.antiAliasing), 0, 3);
	upscaling = std::clamp(g_settings.value<int>("upscaling", def.upscaling), 0, 4);
	upscaler = std::clamp(g_settings.value<int>("upscaler", def.upscaler), 0, 2);
	sharpness = std::clamp(g_settings.value<float>("sharpness", def.sharpness), 0.0f, 1.0f);
	displayMode = std::clamp(g_settings.value<int>("displayMode", def.displayMode), 0, 2);
	anisotropy = std::clamp(g_settings.value<int>("anisotropy", def.anisotropy), 1, 16);
	vsync = g_settings.value<bool>("vsync", def.vsync);
	fpsLimit = g_settings.value<int>("fpsLimit", def.fpsLimit);
	fpsLimit = fpsLimit <= 0 ? 0 : std::clamp(fpsLimit, 10, 1000);
	staticShadows = g_settings.value<bool>("staticShadows", def.staticShadows);
	staticShadowLight = g_settings.value<float>("staticShadowLight", def.staticShadowLight);
	shadowResolution = g_settings.value<int>("shadowResolution", def.shadowResolution);
	if (shadowResolution != 2 && shadowResolution != 4)
		shadowResolution = 1;
	const auto meshLighting = g_settings.value("meshLighting", nlohmann::json());
	if (meshLighting.is_array() && meshLighting.size() == 2) {
		meshAmbient = meshLighting[0].get<float>();
		meshDiffuse = meshLighting[1].get<float>();
	}
	scrollSpeed = g_settings.value<float>("scrollSpeed", def.scrollSpeed);
	shiftScrollFactor = g_settings.value<float>("shiftScrollFactor", def.shiftScrollFactor);
	wheelSpeed = g_settings.value<float>("wheelSpeed", def.wheelSpeed);
	mouseLookSensitivity = g_settings.value<float>("mouseLookSensitivity", def.mouseLookSensitivity);
	minHeightAboveGround = g_settings.value<float>("cameraMinHeightAboveGround", def.minHeightAboveGround);
	maxHeight = g_settings.value<float>("cameraMaxHeight", def.maxHeight);
	invertMouseWheel = g_settings.value<bool>("invertMouseWheel", def.invertMouseWheel);
	edgeScroll = g_settings.value<bool>("edgeScroll", def.edgeScroll);
	fixedCamera = g_settings.value<bool>("fixedCamera", def.fixedCamera);
	musicVolume = g_settings.value<float>("musicVolume", def.musicVolume);
	effectsVolume = g_settings.value<float>("effectsVolume", def.effectsVolume);
	ambienceVolume = g_settings.value<float>("ambienceVolume", def.ambienceVolume);
	showFps = g_settings.value<bool>("showFps", def.showFps);
	applyExtendMap();
}

void RenderSettings::save()
{
	g_settings["farClip"] = farClipWholeMap ? 0.0f : farClip;
	g_settings["fogStart"] = fogStart;
	g_settings["fogOff"] = fogOff;
	g_settings["fogCustom"] = fogCustom;
	g_settings["fogNear"] = fogNear;
	g_settings["fogFar"] = fogFar;
	g_settings["edgeFog"] = edgeFog;
	g_settings["edgeFogStart"] = edgeFogStart;
	g_settings["edgeFogOpaque"] = edgeFogOpaque;
	if (fogColourOverride)
		g_settings["fogColourOverride"] = { fogColour[0], fogColour[1], fogColour[2] };
	else
		g_settings.erase("fogColourOverride");
	g_settings["fieldOfView"] = fovYDegrees;
	g_settings["exposure"] = exposure;
	g_settings["brightness"] = brightness;
	g_settings["contrast"] = contrast;
	g_settings["saturation"] = saturation;
	g_settings["hdrLook"] = hdrLook;
	g_settings["eyeAdaptation"] = eyeAdaptation;
	g_settings["hdrOutput"] = hdrOutput;
	g_settings["paperWhite"] = paperWhite;
	g_settings["hdrPeak"] = hdrPeak;
	g_settings["vibrance"] = vibrance;
	g_settings["filmicContrast"] = filmicContrast;
	g_settings["lookTemperature"] = lookTemperature;
	g_settings["lookTint"] = lookTint;
	g_settings["lookShadows"] = lookShadows;
	g_settings["lookMidtones"] = lookMidtones;
	g_settings["lookHighlights"] = lookHighlights;
	g_settings["vignette"] = vignette;
	g_settings["filmGrain"] = filmGrain;
	g_settings["sky"] = sky;
	g_settings["skyModel"] = skyModel;
	g_settings["cloudShadows"] = cloudShadows;
	g_settings["waterSetting"] = waterQuality;
	g_settings["waterfalls"] = waterfalls;
	g_settings.erase("waterLevel");
	g_settings.erase("waterQuality");
	g_settings.erase("waterSurface");
	g_settings.erase("waterDetail");
	g_settings["waterFlow"] = waterFlow;
	g_settings["fireLights"] = fireLights;
	g_settings["fireQuality"] = fireQuality;
	g_settings["weatherEffects"] = weatherEffects;
	g_settings["wetSurfaces"] = wetSurfaces;
	g_settings["snowQuality"] = snowQuality;
	g_settings["farLandCache"] = farLandCache;
	g_settings["farLandCacheMB"] = farLandCacheMB;
	g_settings["iceQuality"] = iceQuality;
	g_settings["rainbows"] = rainbows;
	g_settings["heatShimmer"] = heatShimmer;
	g_settings["skyGI"] = skyGI;
	g_settings["dynamicGI"] = dynamicGI;
	g_settings["dynamicGIStrength"] = dynamicGIStrength;
	g_settings["emissiveLightStrength"] = emissiveLightStrength;
	g_settings["nightLightDistance"] = nightLightDistance;
	g_settings["airFog"] = airFog;
	g_settings["fogMap"] = fogMap;
	g_settings["dynamicClouds"] = dynamicClouds;
	g_settings["cloudQuality"] = cloudQuality;
	g_settings["cloudDetail"] = cloudDetail;
	g_settings["cloudReuse"] = cloudReuse;
	g_settings["cloudWeather"] = cloudWeather;
	g_settings["cloudCover"] = cloudCover;
	g_settings["lightShaftStrength"] = lightShaftStrength;
	g_settings["rtShadows"] = rtShadows;
	g_settings["contactShadows"] = contactShadows;
	g_settings["rtReflections"] = rtReflections;
	g_settings["cloudReflections"] = cloudReflections;
	g_settings["cloudsFromAbove"] = cloudsFromAbove;
	g_settings["cloudLevels"] = cloudLevels;
	g_settings["ssReflections"] = ssReflections;
	g_settings["modelReflections"] = modelReflections;
	g_settings["terrainFresnel"] = terrainFresnel;
	g_settings["grass"] = grass;
	g_settings["windTrees"] = windTrees;
	g_settings["leafScattering"] = leafScattering;
	g_settings["grassWind"] = grassWind;
	g_settings["terrainTessellation"] = terrainTessellation;
	g_settings["extendMap"] = extendMap;
	g_settings["extendMapDetail"] = extendMapDetail;
	g_settings["extendMapShadows"] = extendMapShadows;
	g_settings["farLandTextures"] = farLandTextures;
	g_settings["farLandTrees"] = farLandTrees;
	g_settings["farLandTreeShadows"] = farLandTreeShadows;
	g_settings["treeGroundShadows"] = treeGroundShadows;
	g_settings["grassDensity"] = grassDensity;
	g_settings["grassHeight"] = grassHeight;
	g_settings["motionBlur"] = motionBlur;
	g_settings["tiltShift"] = tiltShift;
	g_settings["grassDistance"] = grassDistance;
	g_settings["bumpMapping"] = bumpMapping;
	g_settings["pomTerrain"] = pomTerrain;
	g_settings["pomModels"] = pomModels;
	g_settings["pomModelsDepth"] = pomModelsDepth;
	g_settings["pomTerrainDepth"] = pomTerrainDepth;
	g_settings["modelLighting"] = modelLighting;
	g_settings["modelSpecular"] = modelSpecular;
	g_settings["modelDetailNormals"] = modelDetailNormals;
	g_settings["skyLight"] = skyLight;
	g_settings["terrainOriginalLight"] = terrainOriginalLight;
	g_settings["characterShadows"] = characterShadows;
	g_settings["realCharacterShadows"] = realCharacterShadows;
	g_settings["wallShadows"] = wallShadows;
	g_settings.erase("fogOfWar"); // (the game option Clear Fog Of War decides it)
	g_settings["stainedGlass"] = stainedGlass;
	g_settings["fogOfWarBrightness"] = fogOfWarBrightness;
	g_settings["ssao"] = ssao;
	g_settings["bloom"] = bloom;
	g_settings["ssaoRadius"] = ssaoRadius;
	g_settings["ssaoStrength"] = ssaoStrength;
	g_settings["bloomThreshold"] = bloomThreshold;
	g_settings["bloomIntensity"] = bloomIntensity;
	g_settings["antiAliasing"] = antiAliasing;
	g_settings["upscaling"] = upscaling;
	g_settings["upscaler"] = upscaler;
	g_settings["sharpness"] = sharpness;
	g_settings["displayMode"] = displayMode;
	g_settings["anisotropy"] = anisotropy;
	g_settings["vsync"] = vsync;
	g_settings["fpsLimit"] = fpsLimit;
	g_settings["staticShadows"] = staticShadows;
	g_settings["staticShadowLight"] = staticShadowLight;
	g_settings["shadowResolution"] = shadowResolution;
	g_settings["meshLighting"] = { meshAmbient, meshDiffuse };
	g_settings["scrollSpeed"] = scrollSpeed;
	g_settings["shiftScrollFactor"] = shiftScrollFactor;
	g_settings["wheelSpeed"] = wheelSpeed;
	g_settings["mouseLookSensitivity"] = mouseLookSensitivity;
	g_settings["cameraMinHeightAboveGround"] = minHeightAboveGround;
	g_settings["cameraMaxHeight"] = maxHeight;
	g_settings["invertMouseWheel"] = invertMouseWheel;
	g_settings["edgeScroll"] = edgeScroll;
	g_settings["fixedCamera"] = fixedCamera;
	g_settings["musicVolume"] = musicVolume;
	g_settings["effectsVolume"] = effectsVolume;
	g_settings["ambienceVolume"] = ambienceVolume;
	g_settings["showFps"] = showFps;
	NoteGraphicsPreset(*this);
	SaveSettings();
}
