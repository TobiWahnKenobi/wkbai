// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "MenuOptions.h"
#include "KeyBindings.h"
#include "../UpdateCheck.h"
#include "../gfx/RenderSettings.h"
#include "../gfx/GraphicsPresets.h"
#include "../gfx/UpscalerPlugin.h"
#include "../Environment.h"
#include "../settings.h"
#include "../SoundPlayer.h"
#include "../matchmaking/Matchmaking.h"
#include "../AgentServer.h"
#include "../Localization.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <tuple>
#include <memory>
#include <SDL3/SDL_timer.h>

namespace {
	MenuOption toggle(std::string id, std::string page, std::string label, bool& value)
	{
		MenuOption o;
		o.id = std::move(id); o.page = std::move(page); o.label = std::move(label);
		o.type = MenuOption::TOGGLE;
		o.get = [&value]() { return value ? 1.0f : 0.0f; };
		o.set = [&value](float v) { value = v != 0.0f; };
		return o;
	}

	MenuOption slider(std::string id, std::string page, std::string label, float& value, float min, float max, std::string format = "%.2f")
	{
		MenuOption o;
		o.id = std::move(id); o.page = std::move(page); o.label = std::move(label);
		o.type = MenuOption::SLIDER;
		o.min = min; o.max = max;
		o.format = std::move(format);
		o.get = [&value]() { return value; };
		o.set = [&value](float v) { value = v; };
		return o;
	}

	// A text in wkconfig.json's "matchmaking" (path: its keys under it); empty: the key removed
	MenuOption matchmakingText(std::string id, std::string label, std::vector<std::string> path, std::string hint, int maxLength = 100)
	{
		MenuOption o;
		o.id = std::move(id); o.page = "online"; o.label = std::move(label);
		o.type = MenuOption::TEXT;
		o.hint = std::move(hint);
		o.maxLength = maxLength;
		o.getText = [path]() {
			const nlohmann::json* j = &g_settings;
			std::vector<std::string> keys = { "matchmaking" };
			keys.insert(keys.end(), path.begin(), path.end());
			for (const std::string& key : keys) {
				if (!j->is_object() || !j->contains(key)) return std::string();
				j = &(*j)[key];
			}
			return j->is_string() ? j->get<std::string>() : std::string();
		};
		o.setText = [path](const std::string& text) {
			if (!g_settings["matchmaking"].is_object())
				g_settings["matchmaking"] = nlohmann::json::object();
			nlohmann::json* j = &g_settings["matchmaking"];
			for (size_t i = 0; i + 1 < path.size(); i++) {
				if (!(*j)[path[i]].is_object())
					(*j)[path[i]] = nlohmann::json::object();
				j = &(*j)[path[i]];
			}
			if (text.empty())
				j->erase(path.back());
			else
				(*j)[path.back()] = text;
		};
		return o;
	}

	MenuOption withTip(MenuOption o, std::string tip)
	{
		o.tip = std::move(tip);
		return o;
	}

	MenuOption withEnabled(MenuOption o, std::function<bool()> enabled)
	{
		o.enabled = std::move(enabled);
		return o;
	}

	MenuOption logarithmic(MenuOption o)
	{
		o.logarithmic = true;
		return o;
	}

	std::vector<MenuOption> buildOptions()
	{
		RenderSettings& rs = g_renderSettings;
		std::vector<MenuOption> list;

		// Graphics quality (GraphicsPresets.h): a tier sets the quality settings of the other
		// graphics pages; any of them changed afterwards shows "Custom" (the value PRESET_COUNT).
		// Choosing Custom (the last choice, as a menu button steps through them) is Original.
		// (FrontEndUI.lua draws the Quality page itself: a button per tier, the benchmark.)
		{
			MenuOption o;
			o.id = "graphicsPreset"; o.page = "preset"; o.label = "Graphics quality";
			o.type = MenuOption::CHOICE;
			for (int t = 0; t < PRESET_COUNT; t++)
				o.choices.push_back(GraphicsPresetName(t));
			o.choices.push_back(GraphicsPresetName(PRESET_CUSTOM));
			o.get = [&rs]() {
				const int t = DetectGraphicsPreset(rs, g_gpuInfo.rayTracing);
				return (float)(t == PRESET_CUSTOM ? PRESET_COUNT : t);
			};
			o.set = [&rs](float v) {
				const int t = (int)v;
				ApplyGraphicsPreset(rs, t >= 0 && t < PRESET_COUNT ? t : PRESET_ORIGINAL, g_gpuInfo.rayTracing);
			};
			list.push_back(o);
		}

		// View and fog
		list.push_back(toggle("wholeMapView", "view", "View distance: whole map", rs.farClipWholeMap));
		list.push_back(withEnabled(logarithmic(slider("viewDistance", "view", "View distance", rs.farClip, 100.0f, 50000.0f, "%.0f")),
			[&rs]() { return !rs.farClipWholeMap; }));
		list.push_back(toggle("fogOff", "view", "Fog off", rs.fogOff));
		list.push_back(withEnabled(toggle("fogCustom", "view", "Own fog distances", rs.fogCustom), [&rs]() { return !rs.fogOff; }));
		list.push_back(withEnabled(logarithmic(slider("fogNear", "view", "Fog near", rs.fogNear, 1.0f, 50000.0f, "%.0f")),
			[&rs]() { return !rs.fogOff && rs.fogCustom; }));
		list.push_back(withEnabled(logarithmic(slider("fogFar", "view", "Fog far (opaque)", rs.fogFar, 1.0f, 50000.0f, "%.0f")),
			[&rs]() { return !rs.fogOff && rs.fogCustom; }));
		list.push_back(withEnabled(slider("fogStart", "view", "Fog start (of fog end)", rs.fogStart, 0.0f, 0.99f),
			[&rs]() { return !rs.fogOff && !rs.fogCustom; }));
		list.push_back(toggle("fogColourOverride", "view", "Own fog colour", rs.fogColourOverride));
		static const char* const fogChannels[3] = { "Fog colour: red", "Fog colour: green", "Fog colour: blue" };
		for (int i = 0; i < 3; i++)
			list.push_back(withEnabled(slider(std::string("fogColour") + "RGB"[i], "view", fogChannels[i], rs.fogColour[i], 0.0f, 1.0f),
				[&rs]() { return rs.fogColourOverride; }));
		list.push_back(toggle("edgeFog", "view", "Map-edge fog", rs.edgeFog));
		list.push_back(withEnabled(slider("edgeFogStart", "view", "Edge fog starts", rs.edgeFogStart, -1.0f, 0.95f),
			[&rs]() { return rs.edgeFog; }));
		list.push_back(withEnabled(slider("edgeFogOpaque", "view", "Edge fog opaque at", rs.edgeFogOpaque, 0.0f, 0.95f),
			[&rs]() { return rs.edgeFog; }));
		list.push_back(slider("fieldOfView", "view", "Field of view", rs.fovYDegrees, 20.0f, 100.0f, "%.0f"));
		list.push_back(toggle("sky", "sky", "Sky", rs.sky));
		{
			// (the physical sky: with the volumetric clouds, instead of the sky box)
			MenuOption o;
			o.id = "skyModel"; o.page = "sky"; o.label = "Sky model";
			o.type = MenuOption::CHOICE;
			o.choices = { "Normal", "Physical" };
			o.get = [&rs]() { return (float)rs.skyModel; };
			o.set = [&rs](float v) { rs.skyModel = std::clamp((int)v, 0, 1); };
			list.push_back(withEnabled(o, [&rs]() { return rs.sky && rs.dynamicClouds >= 3; }));
		}

		// Picture (the 3D scene, not the HUD)
		list.push_back(logarithmic(slider("exposure", "picture", "Exposure", rs.exposure, 0.25f, 4.0f)));
		list.push_back(slider("brightness", "picture", "Brightness", rs.brightness, -0.5f, 0.5f));
		list.push_back(slider("contrast", "picture", "Contrast", rs.contrast, 0.25f, 2.0f));
		list.push_back(slider("saturation", "picture", "Saturation", rs.saturation, 0.0f, 2.0f));
		// the HDR look for SDR screens (RenderSettings::hdrLook)
		list.push_back(toggle("hdrLook", "picture", "HDR look", rs.hdrLook));
		list.push_back(withEnabled(slider("vibrance", "picture", "Vibrance", rs.vibrance, 0.0f, 1.0f), [&rs]() { return rs.hdrLook; }));
		list.push_back(withEnabled(slider("filmicContrast", "picture", "Filmic contrast", rs.filmicContrast, 0.0f, 2.0f), [&rs]() { return rs.hdrLook; }));
		list.push_back(withEnabled(toggle("eyeAdaptation", "picture", "Eye adaptation", rs.eyeAdaptation), [&rs]() { return rs.hdrLook; }));
		// the picture's tuning in the composite (RenderSettings::lookTemperature ... filmGrain)
		list.push_back(slider("lookTemperature", "picture", "Colour temperature (cool - warm)", rs.lookTemperature, -1.0f, 1.0f));
		list.push_back(slider("lookTint", "picture", "Tint (green - magenta)", rs.lookTint, -1.0f, 1.0f));
		list.push_back(slider("lookShadows", "picture", "Shadows", rs.lookShadows, -1.0f, 1.0f));
		list.push_back(slider("lookMidtones", "picture", "Midtones", rs.lookMidtones, -1.0f, 1.0f));
		list.push_back(slider("lookHighlights", "picture", "Highlights", rs.lookHighlights, -1.0f, 1.0f));
		list.push_back(slider("vignette", "picture", "Vignette", rs.vignette, 0.0f, 1.0f));
		list.push_back(slider("filmGrain", "picture", "Film grain", rs.filmGrain, 0.0f, 1.0f));
		list.push_back(slider("lightShaftStrength", "picture", "Light shafts", rs.lightShaftStrength, 0.0f, 4.0f));
		{
			// the tuning above back to neutral, the HDR switches below kept (the page's Default puts
			// those back too); Cancel still undoes it
			MenuOption o;
			o.id = "resetPicture"; o.page = "picture"; o.label = "Reset picture";
			o.type = MenuOption::BUTTON;
			o.get = []() { return 0.0f; };
			o.set = [&rs](float v) { if (v != 0) rs.resetPicture(); };
			list.push_back(o);
		}
		{
			// the HDR10 output (RenderSettings::hdrOutput; a restart), its paper white and peak
			// (0: the screen's)
			MenuOption o = toggle("hdrOutput", "picture", "HDR output (HDR10)", rs.hdrOutput);
			o.needsRestart = true;
			list.push_back(o);
			list.push_back(withEnabled(slider("paperWhite", "picture", "HDR paper white (nits)", rs.paperWhite, 80.0f, 500.0f), [&rs]() { return rs.hdrOutput; }));
			list.push_back(withEnabled(slider("hdrPeak", "picture", "HDR peak (nits, 0: the screen's)", rs.hdrPeak, 0.0f, 4000.0f), [&rs]() { return rs.hdrOutput; }));
		}

		// Lighting and shadows
		list.push_back(toggle("cloudShadows", "sky", "Cloud shadows", rs.cloudShadows));
		list.push_back(toggle("buildingShadows", "lighting", "Building shadows", rs.staticShadows));
		list.push_back(withEnabled(slider("staticShadowLight", "lighting", "Light in building shadows", rs.staticShadowLight, 0.0f, 1.0f),
			[&rs]() { return rs.staticShadows; }));
		list.push_back(withEnabled(toggle("wallShadows", "lighting", "Wall shadows", rs.wallShadows), [&rs]() { return rs.staticShadows; }));
		{
			MenuOption o;
			o.id = "shadowResolution"; o.page = "lighting"; o.label = "Building shadow detail";
			o.type = MenuOption::CHOICE;
			o.choices = { "Original", "High", "Very high" };
			o.get = [&rs]() { return rs.shadowResolution == 4 ? 2.0f : rs.shadowResolution == 2 ? 1.0f : 0.0f; };
			o.set = [&rs](float v) { rs.shadowResolution = v >= 2.0f ? 4 : v >= 1.0f ? 2 : 1; };
			o.enabled = [&rs]() { return rs.staticShadows; };
			list.push_back(o);
		}
		list.push_back(toggle("characterShadows", "lighting", "Character shadows", rs.characterShadows));
		list.push_back(withEnabled(toggle("realCharacterShadows", "lighting", "Real character shadows", rs.realCharacterShadows),
			[&rs]() { return rs.characterShadows && rs.staticShadows; }));
		list.push_back(withEnabled(toggle("rtShadows", "lighting", "Ray-traced shadows", rs.rtShadows), [&rs]() { return rs.staticShadows; }));
		list.push_back(toggle("contactShadows", "lighting", "Contact shadows", rs.contactShadows));
		// the trees beyond the shadow map's reach: soft patches at their feet and away from the sun
		list.push_back(toggle("treeGroundShadows", "lighting", "Tree ground shadows", rs.treeGroundShadows));
		{
			MenuOption o;
			o.id = "waterQuality"; o.page = "water"; o.label = "Water";
			o.type = MenuOption::CHOICE;
			o.choices = { "Original", "Off", "Very low", "Low", "Medium", "High", "Very high", "Ultra" }; // RenderSettings::WATER_*
			o.get = [&rs]() { return (float)rs.waterQuality; };
			o.set = [&rs](float v) { rs.waterQuality = std::clamp((int)v, 0, (int)RenderSettings::WATER_LEVELS - 1); };
			list.push_back(o);
		}
		list.push_back(withEnabled(toggle("waterFlow", "water", "Flowing rivers", rs.waterFlow), [&rs]() { return rs.waterQuality >= RenderSettings::WATER_LOW; }));
		{
			MenuOption o;
			o.id = "waterfalls"; o.page = "water"; o.label = "Waterfalls";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Low", "Medium", "High", "Ultra" };
			o.get = [&rs]() { return (float)rs.waterfalls; };
			o.set = [&rs](float v) { rs.waterfalls = std::clamp((int)v, 0, 4); };
			list.push_back(o);
		}
		list.push_back(toggle("fireLights", "lighting", "Light from fires", rs.fireLights));
		{
			// the fires' look (FireEffects.h): Original's sprites, Low's and High's procedural flames
			MenuOption o;
			o.id = "fireQuality"; o.page = "lighting"; o.label = "Fire";
			o.type = MenuOption::CHOICE;
			o.choices = { "Original", "Low", "High" };
			o.get = [&rs]() { return (float)rs.fireQuality; };
			o.set = [&rs](float v) { rs.fireQuality = std::clamp((int)v, 0, 2); };
			list.push_back(o);
		}
		list.push_back(toggle("skyGI", "lighting", "Light from the sky", rs.skyGI));
		{
			// the dynamic GI (DiligentGI): needs the sky light
			MenuOption o;
			o.id = "dynamicGI"; o.page = "lighting"; o.label = "Bounced light (dynamic GI)";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Low", "High", "Ultra" };
			o.get = [&rs]() { return (float)rs.dynamicGI; };
			o.set = [&rs](float v) { rs.dynamicGI = std::clamp((int)v, 0, 3); };
			list.push_back(withEnabled(o, [&rs]() { return rs.skyGI; }));
		}
		list.push_back(withEnabled(slider("dynamicGIStrength", "lighting", "Bounced light strength", rs.dynamicGIStrength, 0.0f, 3.0f),
			[&rs]() { return rs.skyGI && rs.dynamicGI > 0; }));
		list.push_back(withEnabled(slider("emissiveLightStrength", "lighting", "Window light strength (Ultra)", rs.emissiveLightStrength, 0.0f, 3.0f),
			[&rs]() { return rs.skyGI && rs.dynamicGI >= 3; }));
		// how far the windows', lamps' and torches' light reaches (faded out towards it)
		list.push_back(slider("nightLightDistance", "lighting", "Night light distance", rs.nightLightDistance, 100.0f, 600.0f, "%.0f"));
		// the haze and the weather's fog by the air (AirFog.h); off: the original's fog
		list.push_back(toggle("airFog", "lighting", "Weather haze (air fog)", rs.airFog));
		// the local fog where it lies (the game setting "Kinds of fog")
		list.push_back(withEnabled(toggle("fogMap", "lighting", "Fog banks (kinds of fog)", rs.fogMap), [&rs]() { return rs.airFog; }));
		list.push_back(withEnabled(toggle("ssReflections", "water", "Screen-space water reflections", rs.ssReflections), [&rs]() { return rs.waterQuality >= RenderSettings::WATER_LOW; }));
		list.push_back(withEnabled(toggle("rtReflections", "water", "Ray-traced water reflections", rs.rtReflections), [&rs]() { return rs.waterQuality >= RenderSettings::WATER_LOW; }));
		// the clouds' own shapes in the water's mirror (the volumetric clouds; WaterCloudsAlong)
		list.push_back(withEnabled(toggle("cloudReflections", "water", "Clouds in the water", rs.cloudReflections),
			[&rs]() { return rs.waterQuality >= RenderSettings::WATER_LOW && rs.dynamicClouds >= 3; }));
		// the volumetric clouds seen from above them too (off: they fade as the camera rises through them)
		list.push_back(withEnabled(toggle("cloudsFromAbove", "sky", "Clouds from above", rs.cloudsFromAbove), [&rs]() { return rs.dynamicClouds >= 3; }));
		// the low clouds on two levels: small cumulus in flocks over the heaps' bases (off: one level)
		list.push_back(withEnabled(toggle("cloudLevels", "sky", "Two levels of cloud", rs.cloudLevels), [&rs]() { return rs.dynamicClouds >= 3; }));
		// the clouds' reuse between frames; usable where it can act (DiligentSkyRenderer: the volumetric
		// clouds drawn, at High or Ultra). No quality level sets it or minds it (GraphicsPresets)
		list.push_back(withEnabled(withTip(toggle("cloudReuse", "sky", "Faster cloud drawing", rs.cloudReuse),
			"Draws only a quarter of the clouds anew in each picture and takes the rest from the pictures before. This is much faster. Turn it off if clouds smear or flicker. Only for volumetric clouds at High or Ultra cloud quality."),
			[&rs]() { return rs.cloudShadows && rs.dynamicClouds >= 3 && rs.cloudQuality >= 2; }));
		list.push_back(slider("terrainFresnel", "terrain", "Ground Fresnel (sky sheen)", rs.terrainFresnel, 0.0f, 1.0f));
		{
			MenuOption o;
			o.id = "dynamicClouds"; o.page = "sky"; o.label = "Clouds";
			o.type = MenuOption::CHOICE;
			o.choices = { "Original", "Moving shadows", "Light shafts", "Volumetric" };
			o.get = [&rs]() { return (float)rs.dynamicClouds; };
			o.set = [&rs](float v) { rs.dynamicClouds = std::clamp((int)v, 0, 3); };
			list.push_back(withEnabled(o, [&rs]() { return rs.cloudShadows; }));
		}
		{
			MenuOption o;
			o.id = "cloudQuality"; o.page = "sky"; o.label = "Cloud quality"; // (the volumetric clouds' steps; the high clouds' kinds and samples, the stratus' texture)
			o.type = MenuOption::CHOICE;
			o.choices = { "Low", "Medium", "High", "Ultra" };
			o.get = [&rs]() { return (float)rs.cloudQuality; };
			o.set = [&rs](float v) { rs.cloudQuality = std::clamp((int)v, 0, 3); };
			list.push_back(withEnabled(o, [&rs]() { return rs.cloudShadows && rs.dynamicClouds >= 3; }));
		}
		{
			MenuOption o;
			o.id = "cloudDetail"; o.page = "sky"; o.label = "Cloud detail"; // (the volumetric clouds' shapes: Low one density, Medium varying, High billows and cumulonimbus, Very high self-shadowed billows and more steps, Ultra also multiple scattering by density)
			o.type = MenuOption::CHOICE;
			o.choices = { "Low", "Medium", "High", "Very high", "Ultra" };
			o.get = [&rs]() { return (float)rs.cloudDetail; };
			o.set = [&rs](float v) { rs.cloudDetail = std::clamp((int)v, 0, 4); };
			list.push_back(withEnabled(o, [&rs]() { return rs.cloudShadows && rs.dynamicClouds >= 3; }));
		}
		// (the cloud weather and cover: the game settings' now, in the lobby's Weather tab)
		{
			MenuOption o;
			o.id = "weatherEffects"; o.page = "sky"; o.label = "Weather and season effects";
			o.type = MenuOption::CHOICE;
			o.choices = { "Low", "Medium", "High", "Ultra" };
			o.get = [&rs]() { return (float)rs.weatherEffects; };
			o.set = [&rs](float v) { rs.weatherEffects = std::clamp((int)v, 0, 3); };
			list.push_back(o);
		}
		{
			MenuOption o;
			o.id = "snowQuality"; o.page = "sky"; o.label = "Snow quality"; // (Low the first look, Medium softer and the same over the far land, High glinting, Ultra on the models' relief)
			o.type = MenuOption::CHOICE;
			o.choices = { "Low", "Medium", "High", "Ultra" };
			o.get = [&rs]() { return (float)rs.snowQuality; };
			o.set = [&rs](float v) { rs.snowQuality = std::clamp((int)v, 0, 3); };
			list.push_back(o);
		}
		{
			MenuOption o;
			o.id = "iceQuality"; o.page = "sky"; o.label = "Ice quality"; // (Low plain, Medium lit with cracks, High glossy and frosty)
			o.type = MenuOption::CHOICE;
			o.choices = { "Low", "Medium", "High" };
			o.get = [&rs]() { return (float)rs.iceQuality; };
			o.set = [&rs](float v) { rs.iceQuality = std::clamp((int)v, 0, 2); };
			list.push_back(o);
		}
		{
			MenuOption o;
			o.id = "wetSurfaces"; o.page = "sky"; o.label = "Wet surfaces in rain"; // (Low glossy, High and puddles)
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Low", "High" };
			o.get = [&rs]() { return (float)rs.wetSurfaces; };
			o.set = [&rs](float v) { rs.wetSurfaces = std::clamp((int)v, 0, 2); };
			list.push_back(o);
		}
		list.push_back(toggle("rainbows", "sky", "Rainbows", rs.rainbows));
		list.push_back(toggle("heatShimmer", "sky", "Heat shimmer in a heatwave", rs.heatShimmer));
		{
			MenuOption o;
			o.id = "terrainTessellation"; o.page = "terrain"; o.label = "Terrain tessellation";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Low", "Medium", "High" };
			o.get = [&rs]() { return (float)rs.terrainTessellation; };
			o.set = [&rs](float v) { rs.terrainTessellation = std::clamp((int)v, 0, 3); };
			list.push_back(o);
		}
		{
			// parallax occlusion mapping where an override pack has height maps (RenderSettings::
			// pomTerrain, pomModels): two settings, the ground's costs much more
			MenuOption o;
			o.id = "pomTerrain"; o.page = "terrain"; o.label = "Parallax occlusion mapping (terrain)";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Low", "Medium", "High" };
			o.get = [&rs]() { return (float)rs.pomTerrain; };
			o.set = [&rs](float v) { rs.pomTerrain = std::clamp((int)v, 0, 3); };
			list.push_back(o);
		}
		// the relief's depth, times the physical 12 cm (RenderSettings::pomTerrainDepth)
		list.push_back(withEnabled(slider("pomTerrainDepth", "terrain", "Parallax depth (terrain)", rs.pomTerrainDepth, 0.0f, 4.0f, "%.2fx"),
			[&rs]() { return rs.pomTerrain > 0; }));
		{
			// the land continued beyond the map's edge (drawn only; ExtendMap.h)
			MenuOption o;
			o.id = "extendMap"; o.page = "terrain"; o.label = "Extend map";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Near", "Far", "Horizon" };
			o.get = [&rs]() { return (float)rs.extendMap; };
			o.set = [&rs](float v) { rs.extendMap = std::clamp((int)v, 0, 3); };
			list.push_back(o);
		}
		{
			// its far land's detail (the first far ring's grid; Ultra builds slower)
			MenuOption o;
			o.id = "extendMapDetail"; o.page = "terrain"; o.label = "Extend map detail";
			o.type = MenuOption::CHOICE;
			o.choices = { "Low", "Medium", "High", "Ultra" };
			o.get = [&rs]() { return (float)rs.extendMapDetail; };
			o.set = [&rs](float v) { rs.extendMapDetail = std::clamp((int)v, 0, 3); };
			list.push_back(withEnabled(o, [&rs]() { return rs.extendMap >= 2; }));
		}
		{
			// the far land's soft terrain shadows (a little longer to build)
			MenuOption o;
			o.id = "extendMapShadows"; o.page = "terrain"; o.label = "Far land shadows";
			o.type = MenuOption::TOGGLE;
			o.get = [&rs]() { return rs.extendMapShadows ? 1.0f : 0.0f; };
			o.set = [&rs](float v) { rs.extendMapShadows = v != 0.0f; };
			list.push_back(withEnabled(o, [&rs]() { return rs.extendMap >= 2; }));
		}
		{
			// the far land's ground pictures, ever coarser mips into the distance (a few texture
			// reads a far pixel); off: its plain colours
			MenuOption o;
			o.id = "farLandTextures"; o.page = "terrain"; o.label = "Far land textures";
			o.type = MenuOption::TOGGLE;
			o.get = [&rs]() { return rs.farLandTextures ? 1.0f : 0.0f; };
			o.set = [&rs](float v) { rs.farLandTextures = v != 0.0f; };
			list.push_back(withEnabled(o, [&rs]() { return rs.extendMap >= 2; }));
		}
		{
			// the far land's woods: pictures of the level's trees, from 8 sides (FarTrees.h)
			MenuOption o;
			o.id = "farLandTrees"; o.page = "terrain"; o.label = "Far land trees";
			o.type = MenuOption::TOGGLE;
			o.get = [&rs]() { return rs.farLandTrees ? 1.0f : 0.0f; };
			o.set = [&rs](float v) { rs.farLandTrees = v != 0.0f; };
			list.push_back(withEnabled(o, [&rs]() { return rs.extendMap >= 2; }));
		}
		{
			// their soft ground shadows (at the foot and away from the sun)
			MenuOption o;
			o.id = "farLandTreeShadows"; o.page = "terrain"; o.label = "Far land tree shadows";
			o.type = MenuOption::TOGGLE;
			o.get = [&rs]() { return rs.farLandTreeShadows ? 1.0f : 0.0f; };
			o.set = [&rs](float v) { rs.farLandTreeShadows = v != 0.0f; };
			list.push_back(withEnabled(o, [&rs]() { return rs.extendMap >= 2 && rs.farLandTrees; }));
		}
		// the far land kept on disk (FarLandCache.h), and its folder's size
		list.push_back(withEnabled(toggle("farLandCache", "terrain", "Keep the far land on disk", rs.farLandCache), [&rs]() { return rs.extendMap >= 2; }));
		{
			MenuOption o;
			o.id = "farLandCacheMB"; o.page = "terrain"; o.label = "Far land cache size (MB)";
			o.type = MenuOption::SLIDER;
			o.min = 256.0f; o.max = 32768.0f;
			o.format = "%.0f";
			o.get = [&rs]() { return (float)rs.farLandCacheMB; };
			o.set = [&rs](float v) { rs.farLandCacheMB = std::clamp((int)std::lround(v / 256.0f) * 256, 256, 32768); };
			list.push_back(withEnabled(o, [&rs]() { return rs.extendMap >= 2 && rs.farLandCache; }));
		}
		{
			// the trees in the wind (Wind.h): the bend costs a few instructions a vertex of the trees
			MenuOption o;
			o.id = "windTrees"; o.page = "terrain"; o.label = "Trees in the wind";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Sway", "Sway and leaves" };
			o.get = [&rs]() { return (float)rs.windTrees; };
			o.set = [&rs](float v) { rs.windTrees = std::clamp((int)v, 0, 2); };
			list.push_back(o);
		}
		list.push_back(toggle("leafScattering", "terrain", "Light through leaves and skin", rs.leafScattering));
		list.push_back(toggle("grass", "terrain", "Grass", rs.grass));
		{
			// the grass in the wind (Wind.h): Field reads the wind field's texture per blade vertex
			MenuOption o;
			o.id = "grassWind"; o.page = "terrain"; o.label = "Grass in the wind";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Waves", "Field" };
			o.get = [&rs]() { return (float)rs.grassWind; };
			o.set = [&rs](float v) { rs.grassWind = std::clamp((int)v, 0, 2); };
			list.push_back(withEnabled(o, [&rs]() { return rs.grass; }));
		}
		list.push_back(withEnabled(slider("grassDensity", "terrain", "Grass density", rs.grassDensity, 0.0f, 24.0f, "%.1f"),
			[&rs]() { return rs.grass; }));
		list.push_back(withEnabled(slider("grassHeight", "terrain", "Grass height", rs.grassHeight, 0.2f, 3.0f, "%.2f"),
			[&rs]() { return rs.grass; }));
		list.push_back(withEnabled(slider("grassDistance", "terrain", "Grass distance", rs.grassDistance, 10.0f, 250.0f, "%.0f"),
			[&rs]() { return rs.grass; }));
		list.push_back(toggle("ssao", "lighting", "Ambient occlusion", rs.ssao));
		list.push_back(toggle("bloom", "effects", "Bloom", rs.bloom));
		list.push_back(withEnabled(slider("bloomThreshold", "effects", "Bloom threshold", rs.bloomThreshold, 0.3f, 1.0f), [&rs]() { return rs.bloom; }));
		list.push_back(withEnabled(slider("bloomIntensity", "effects", "Bloom intensity", rs.bloomIntensity, 0.0f, 1.5f), [&rs]() { return rs.bloom; }));
		list.push_back(withEnabled(slider("ssaoStrength", "lighting", "Ambient occlusion strength", rs.ssaoStrength, 0.0f, 1.0f), [&rs]() { return rs.ssao; }));
		{
			MenuOption o;
			o.id = "antiAliasing"; o.page = "quality"; o.label = "Anti-aliasing";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "FXAA", "TAA", "AMD FSR 3.1" };
			o.get = [&rs]() { return (float)rs.antiAliasing; };
			o.set = [&rs](float v) { rs.antiAliasing = std::clamp((int)v, 0, 3); };
			// FSR 3.1 (or 4) upscaling anti-aliases by itself
			list.push_back(withEnabled(o, [&rs]() { return !(rs.upscaling > 0 && rs.upscaler >= 1); }));
		}
		{
			MenuOption o;
			o.id = "upscaling"; o.page = "quality"; o.label = "Upscaling (AMD FSR)";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Ultra quality", "Quality", "Balanced", "Performance" };
			o.get = [&rs]() { return (float)rs.upscaling; };
			o.set = [&rs](float v) { rs.upscaling = std::clamp((int)v, 0, 4); };
			list.push_back(o);
		}
		{
			MenuOption o;
			o.id = "upscaler"; o.page = "quality"; o.label = "Upscaler";
			o.type = MenuOption::CHOICE;
			o.choices = { "FSR 1", "FSR 3.1" };
			// and a plugin's (FSR 4 when AMD's DLLs are in plugins\fsr4 and it runs here); without
			// it, its saved choice shows (and works) as FSR 3.1
			o.getChoices = []() {
				std::vector<std::string> c = { "FSR 1", "FSR 3.1" };
				const std::string plugin = UpscalerPluginChoice();
				if (!plugin.empty())
					c.push_back(plugin);
				return c;
			};
			o.get = [&rs]() { return (float)(rs.upscaler == 2 && UpscalerPluginChoice().empty() ? 1 : rs.upscaler); };
			o.set = [&rs](float v) { rs.upscaler = std::clamp((int)v, 0, UpscalerPluginChoice().empty() ? 1 : 2); };
			list.push_back(withEnabled(o, [&rs]() { return rs.upscaling > 0; }));
		}
		list.push_back(withEnabled(slider("sharpness", "quality", "Sharpening", rs.sharpness, 0.0f, 1.0f),
			[&rs]() { return rs.upscaling > 0 || rs.antiAliasing >= 2; }));
		// camera motion blur: 0 off, up to the whole frame's motion
		list.push_back(slider("motionBlur", "effects", "Camera motion blur", rs.motionBlur, 0.0f, 1.0f, "%.2f"));
		// tilt-shift: 0 off, up to the strongest blur outside the sharp band
		list.push_back(slider("tiltShift", "effects", "Tilt-shift", rs.tiltShift, 0.0f, 1.0f, "%.2f"));
		{
			MenuOption o;
			o.id = "anisotropy"; o.page = "quality"; o.label = "Anisotropic filtering";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "2x", "4x", "8x", "16x" };
			o.get = [&rs]() { int k = 0; while ((2 << k) <= rs.anisotropy && k < 4) k++; return (float)k; };
			o.set = [&rs](float v) { const int k = std::clamp((int)v, 0, 4); rs.anisotropy = k == 0 ? 1 : (1 << k); };
			o.needsRestart = true;
			list.push_back(o);
		}
		list.push_back(toggle("bumpMapping", "terrain", "Terrain bump mapping", rs.bumpMapping));
		list.push_back(toggle("modelLighting", "models", "Model highlights", rs.modelLighting));
		{
			// the reflections on buildings and units (RenderSettings::modelReflections): need the
			// models lit per pixel
			MenuOption o;
			o.id = "modelReflections"; o.page = "models"; o.label = "Reflections on buildings and units";
			o.type = MenuOption::CHOICE;
			o.choices = { "Low", "High (screen-space)", "Ultra (+ ray-traced)" };
			o.get = [&rs]() { return (float)rs.modelReflections; };
			o.set = [&rs](float v) { rs.modelReflections = std::clamp((int)v, 0, 2); };
			list.push_back(withEnabled(o, [&rs]() { return rs.modelLighting; }));
		}
		list.push_back(withEnabled(slider("modelDetailNormals", "models", "Model surface detail", rs.modelDetailNormals, 0.0f, 8.0f, "%.1f"),
			[&rs]() { return rs.modelLighting; }));
		{
			// (where an override pack has <texture>_height maps)
			MenuOption o;
			o.id = "pomModels"; o.page = "models"; o.label = "Parallax occlusion mapping (models)";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "Low", "High" };
			o.get = [&rs]() { return (float)rs.pomModels; };
			o.set = [&rs](float v) { rs.pomModels = std::clamp((int)v, 0, 2); };
			list.push_back(withEnabled(o, [&rs]() { return rs.modelLighting; }));
		}
		// the relief's depth, times the physical 6 cm (RenderSettings::pomModelsDepth)
		list.push_back(withEnabled(slider("pomModelsDepth", "models", "Parallax depth (models)", rs.pomModelsDepth, 0.0f, 4.0f, "%.2fx"),
			[&rs]() { return rs.modelLighting && rs.pomModels > 0; }));
		list.push_back(slider("meshAmbient", "models", "Model ambient light", rs.meshAmbient, 0.0f, 1.0f));
		list.push_back(slider("meshDiffuse", "models", "Model sunlight", rs.meshDiffuse, 0.0f, 1.5f));

		// Controls: the keyboard page is the key bindings' own (KeyBindings.h, drawn by the
		// FrontEndUI), the mouse and the camera
		list.push_back(slider("cameraRotationSpeed", "mouse", "Camera rotation speed (middle button)", rs.mouseLookSensitivity, 0.001f, 0.05f, "%.3f"));
		list.push_back(toggle("invertMouseWheel", "mouse", "Invert mouse wheel", rs.invertMouseWheel));
		list.push_back(toggle("edgeScroll", "mouse", "Scroll at the window's edge", rs.edgeScroll));
		// the id scrollSpeed stays (users' wkconfig.json have it): the keys' and the edge's movement
		list.push_back(slider("scrollSpeed", "camera", "Movement speed", rs.scrollSpeed, 0.1f, 5.0f));
		list.push_back(slider("wheelSpeed", "camera", "Scroll speed (mouse wheel)", rs.wheelSpeed, 0.25f, 4.0f));
		list.push_back(slider("shiftScrollFactor", "camera", "Held faster (Shift)", rs.shiftScrollFactor, 1.0f, 10.0f, "%.1f"));
		list.push_back(slider("minHeight", "camera", "Lowest height above ground", rs.minHeightAboveGround, 0.5f, 50.0f, "%.1f"));
		list.push_back(slider("maxHeight", "camera", "Highest camera height", rs.maxHeight, 100.0f, 3000.0f, "%.0f"));
		list.push_back(toggle("fixedCamera", "camera", "Fixed camera (no free look)", rs.fixedCamera));

		// the original's switches kept in the settings (on or off by their default)
		auto settingToggle = [&list](const char* key, const char* page, const char* label, bool byDefault) {
			MenuOption o;
			o.id = key; o.page = page; o.label = label;
			o.type = MenuOption::TOGGLE;
			const std::string k = key;
			o.get = [k, byDefault]() { return g_settings.value(k, byDefault) ? 1.0f : 0.0f; };
			o.set = [k](float v) { g_settings[k] = v != 0.0f; };
			list.push_back(o);
		};
		// WKB.exe's "minimap_camera_snapping" (off by default): a click on the minimap puts the
		// camera there at once; off, it glides there
		settingToggle("cameraSnapping", "camera", "Camera Snapping (minimap)", false);
		// "single_click_selects_all_military_units": off, a single click selects one unit and a
		// double click all of its type nearby, for every unit
		settingToggle("singleClickSelectsAll", "mouse", "Single click selects all units", true);
		// wkbai's improved mixed formations (FormationController.cpp ImprovedFormations): spaced for
		// the widest member, cavalry on the wings, melee in front, ranged behind, archers shooting
		// when the formation fights; off, as the original (from the next game)
		settingToggle("improvedFormations", "mouse", "Improved mixed formations", true);

		// Sound
		{
			MenuOption o;
			o.id = "music"; o.page = "sound"; o.label = "Music";
			o.get = []() { return g_settings.value<bool>("musicEnabled", true) ? 1.0f : 0.0f; };
			o.set = [](float v) { g_settings["musicEnabled"] = v != 0.0f; };
			list.push_back(o);
		}
		list.push_back(slider("musicVolume", "sound", "Music volume", rs.musicVolume, 0.0f, 1.0f, "%.0f%%"));
		list.push_back(slider("effectsVolume", "sound", "Effects volume", rs.effectsVolume, 0.0f, 1.0f, "%.0f%%"));
		{
			// the output (SoundPlayer.cpp followOutput): the system's default, followed when it
			// changes (headphones plugged in), or one of the outputs there are, kept while it is
			// there (back on the default when it goes). The list asked for again every 2 s while
			// the page shows (a device plugged in appears), the one set kept in it while it is gone
			struct Outputs {
				std::vector<std::string> names; // "" first: the default
				uint64_t at = 0;
			};
			auto outputs = std::make_shared<Outputs>();
			auto current = [outputs]() -> const std::vector<std::string>& {
				const uint64_t now = SDL_GetTicks();
				if (outputs->names.empty() || now - outputs->at > 2000) {
					outputs->at = now;
					outputs->names = { std::string() };
					for (auto& n : SoundPlayer::getSoundPlayer()->outputDevices())
						outputs->names.push_back(n);
					const std::string set = g_settings.value("soundDevice", std::string());
					if (!set.empty() && std::find(outputs->names.begin(), outputs->names.end(), set) == outputs->names.end())
						outputs->names.push_back(set);
				}
				return outputs->names;
			};
			MenuOption o;
			o.id = "soundDevice"; o.page = "sound"; o.label = "Output";
			o.type = MenuOption::CHOICE;
			o.getChoices = [current]() {
				std::vector<std::string> labels;
				const auto there = SoundPlayer::getSoundPlayer()->outputDevices();
				for (const std::string& n : current()) {
					if (n.empty()) {
						labels.push_back(Tr("option.soundDevice.system-default", "System default"));
						continue;
					}
					std::string l = n.rfind("OpenAL Soft on ", 0) == 0 ? n.substr(15) : n;
					if (std::find(there.begin(), there.end(), n) == there.end())
						l += " (not connected)";
					labels.push_back(l);
				}
				return labels;
			};
			o.get = [current]() {
				const auto& names = current();
				const auto it = std::find(names.begin(), names.end(), g_settings.value("soundDevice", std::string()));
				return it == names.end() ? 0.0f : (float)(it - names.begin());
			};
			o.set = [current](float v) {
				const auto& names = current();
				const int i = std::clamp((int)v, 0, (int)names.size() - 1);
				g_settings["soundDevice"] = names[i];
			};
			list.push_back(o);
		}
		// the original's 3D Sound: off, the sounds of the world play without direction (louder
		// nearer, as before)
		settingToggle("sound3D", "sound", "3D Sound", true);
		// OpenAL Soft's extras (not in the original, off by default; SoundPlayer.cpp):
		// HRTF for headphones (on speakers it sounds dull), and an open-plain reverb with
		// distance taking the highs away, for the world's sounds only
		settingToggle("soundHRTF", "sound", "Headphone 3D sound (HRTF)", false);
		settingToggle("soundReverb", "sound", "Reverb", false);

		// Ambience (wkbai's own, interface/AmbientAudio.cpp): its volume, and each of its sounds on
		// or off on its own (a quieter world for those who like it so); greyed out at volume 0
		list.push_back(slider("ambienceVolume", "ambience", "Ambience volume", rs.ambienceVolume, 0.0f, 1.0f, "%.0f%%"));
		// beside each switch its own volume (key + "Volume", 0..200 %, 100 % by default: times the
		// ambience volume; AmbientAudio.cpp AmbienceVolume), greyed out with the switch off
		auto ambienceToggle = [&](const char* key, const char* label) {
			settingToggle(key, "ambience", label, true);
			list.back().enabled = []() { return g_renderSettings.ambienceVolume > 0.0f; };
			const std::string k = key, vk = k + "Volume";
			list.back().beside = vk;
			MenuOption o;
			o.id = vk; o.page = "ambience"; o.label = std::string(label) + " volume";
			o.type = MenuOption::SLIDER;
			o.min = 0.0f; o.max = 2.0f; o.format = "%.0f%%";
			o.inRow = true;
			o.get = [vk]() { return std::clamp(g_settings.value(vk, 1.0f), 0.0f, 2.0f); };
			o.set = [vk](float v) { g_settings[vk] = std::clamp(v, 0.0f, 2.0f); };
			o.enabled = [k]() { return g_renderSettings.ambienceVolume > 0.0f && g_settings.value(k, true); };
			list.push_back(o);
		};
		ambienceToggle("ambienceWind", "Wind");
		ambienceToggle("ambienceThunder", "Thunder");
		ambienceToggle("ambienceWaterfalls", "Waterfalls");
		ambienceToggle("ambienceWater", "Sea, lakes and rivers");
		ambienceToggle("ambienceRain", "Rain");
		ambienceToggle("ambienceWildlife", "Birds and insects");
		ambienceToggle("ambienceFire", "Wildfires");
		ambienceToggle("ambienceSettlements", "Buildings and villages");

		// System
		{
			MenuOption o;
			o.id = "renderer"; o.page = "system"; o.label = "Renderer";
			o.type = MenuOption::CHOICE;
			o.choices = { "Direct3D 12", "Vulkan" };
			o.get = []() { return g_settings.value<std::string>("diligentBackend", "d3d12") == "vulkan" ? 1.0f : 0.0f; };
			o.set = [](float v) { g_settings["diligentBackend"] = v != 0.0f ? "vulkan" : "d3d12"; };
			o.needsRestart = true;
			list.push_back(o);
		}
		{
			// the interface's language, each in its own name; shown at once
			MenuOption o;
			o.id = "language"; o.page = "system"; o.label = "Language";
			o.type = MenuOption::CHOICE;
			o.getChoices = []() {
				std::vector<std::string> names;
				for (const Loc::LanguageInfo* l : Loc::AvailableLanguages())
					names.push_back(l->nativeName);
				return names;
			};
			o.get = []() {
				const auto list = Loc::AvailableLanguages();
				const std::string now = Loc::CurrentLanguage();
				for (size_t i = 0; i < list.size(); i++)
					if (now == list[i]->code)
						return (float)i;
				return 0.0f;
			};
			o.set = [](float v) {
				const auto list = Loc::AvailableLanguages();
				const char* code = list[std::clamp((int)v, 0, (int)list.size() - 1)]->code;
				g_settings["language"] = code;
				Loc::SetLanguage(code);
			};
			list.push_back(o);
		}
		{
			// applied at once by the window (window.cpp)
			MenuOption o;
			o.id = "displayMode"; o.page = "system"; o.label = "Display mode";
			o.type = MenuOption::CHOICE;
			o.choices = { "Windowed", "Borderless fullscreen", "Fullscreen" };
			o.get = [&rs]() { return (float)rs.displayMode; };
			o.set = [&rs](float v) { rs.displayMode = std::clamp((int)v, 0, 2); };
			list.push_back(o);
		}
		list.push_back(toggle("vsync", "system", "V-sync", rs.vsync));
		{
			// at once, by the renderer (EndDrawing). Another value of wkconfig.json shows as the
			// nearest choice, and stays until one is picked
			MenuOption o;
			o.id = "fpsLimit"; o.page = "system"; o.label = "Frame rate limit";
			o.type = MenuOption::CHOICE;
			o.choices = { "Off", "30", "60", "90", "120", "144", "165", "240" };
			static const int limits[] = { 0, 30, 60, 90, 120, 144, 165, 240 };
			o.get = [&rs]() {
				if (rs.fpsLimit <= 0)
					return 0.0f;
				int best = 1;
				for (int i = 2; i < 8; i++)
					if (std::abs(limits[i] - rs.fpsLimit) < std::abs(limits[best] - rs.fpsLimit))
						best = i;
				return (float)best;
			};
			o.set = [&rs](float v) { rs.fpsLimit = limits[std::clamp((int)v, 0, 7)]; };
			list.push_back(o);
		}
		list.push_back(toggle("showFps", "system", "Show FPS", rs.showFps));
		// the display's real pixels, and the interface's size (window.h, g_uiScale)
		{
			MenuOption o;
			o.id = "dpiAware"; o.page = "system"; o.label = "Full display resolution (high DPI)";
			o.get = []() { return g_settings.value("dpiAware", false) ? 1.0f : 0.0f; };
			o.set = [](float v) { g_settings["dpiAware"] = v != 0.0f; };
			o.needsRestart = true;
			list.push_back(o);
		}
		{
			MenuOption o;
			o.id = "uiScale"; o.page = "system"; o.label = "Interface size";
			o.type = MenuOption::CHOICE;
			o.choices = { "Automatic", "100%", "125%", "150%", "175%", "200%" };
			static const float scales[] = { 0.0f, 1.0f, 1.25f, 1.5f, 1.75f, 2.0f };
			o.get = []() {
				const float s = g_settings.value("uiScale", 0.0f);
				for (int i = 0; i < 6; i++)
					if (std::abs(scales[i] - s) < 0.01f)
						return (float)i;
				return 0.0f;
			};
			o.set = [](float v) { g_settings["uiScale"] = scales[std::clamp((int)v, 0, 5)]; };
			o.needsRestart = true;
			list.push_back(o);
		}
		// the update check: greyed in a package without it (UpdateCheck.h)
		{
			MenuOption o;
			o.id = "updateCheck"; o.page = "system"; o.label = "Look for new versions once a day";
			o.get = []() { const auto it = g_settings.find("updateCheck"); return it != g_settings.end() && it->is_boolean() && it->get<bool>() ? 1.0f : 0.0f; };
			o.set = [](float v) { g_settings["updateCheck"] = v != 0.0f; };
			o.enabled = []() { return UpdateCheck::Available(); };
			list.push_back(o);
		}
		// wkbai's unit history: the heroes' names over their heads, the name of the unit under
		// the mouse in a tooltip (both on by default)
		for (const auto& [key, label] : { std::pair<const char*, const char*>{ "showHeroNames", "Show hero names" },
			std::pair<const char*, const char*>{ "showUnitNamesOnHover", "Show unit names on hover" },
			std::pair<const char*, const char*>{ "timelineChronicle", "Timeline (F7) told as a chronicle" },
			std::pair<const char*, const char*>{ "buildingHealthBars", "Building health bars" },
			std::pair<const char*, const char*>{ "windGauge", "Wind gauge (direction and strength)" } }) {
			MenuOption o;
			o.id = key; o.page = "interface"; o.label = label;
			o.type = MenuOption::TOGGLE;
			const std::string k = key;
			o.get = [k]() { return g_settings.value(k, true) ? 1.0f : 0.0f; };
			o.set = [k](float v) { g_settings[k] = v != 0.0f; };
			list.push_back(o);
		}
		// Online games (matchmaking/NakamaService.cpp); a changed server takes effect when OK is
		// pressed (Matchmaking::settingsChanged)
		list.push_back(matchmakingText("nakamaServer", "Nakama server", { "nakama", "server" }, "none (e.g. https://games.example.org)"));
		list.push_back(withEnabled(matchmakingText("nakamaServerKey", "Nakama server key", { "nakama", "serverKey" }, "defaultkey"),
			[]() { return !MatchmakingSettings("nakama").value("server", std::string()).empty(); }));
		list.push_back(withEnabled(matchmakingText("nakamaTitle", "Its name in the game list", { "nakama", "title" }, "Nakama", 40),
			[]() { return !MatchmakingSettings("nakama").value("server", std::string()).empty(); }));
		{
			MenuOption o;
			o.id = "nakamaRelay"; o.page = "online"; o.label = "Games through the Nakama server";
			o.type = MenuOption::CHOICE;
			o.choices = { "If direct fails", "Always", "Never" };
			static const char* const modes[] = { "auto", "always", "never" };
			o.get = []() {
				const std::string m = MatchmakingSettings("nakama").value("relay", std::string("auto"));
				return m == "always" ? 1.0f : m == "never" ? 2.0f : 0.0f;
			};
			o.set = [](float v) {
				if (!g_settings["matchmaking"].is_object())
					g_settings["matchmaking"] = nlohmann::json::object();
				if (!g_settings["matchmaking"]["nakama"].is_object())
					g_settings["matchmaking"]["nakama"] = nlohmann::json::object();
				g_settings["matchmaking"]["nakama"]["relay"] = modes[std::clamp((int)v, 0, 2)];
			};
			o.enabled = []() { return !MatchmakingSettings("nakama").value("server", std::string()).empty(); };
			list.push_back(o);
		}
		list.push_back(matchmakingText("stunServer", "STUN server (public address)", { "stun" },
			std::string(DEFAULT_STUN_SERVER) + " (none: off)"));
		// Lockstep multiplayer (Server::LockNet): every computer runs the game, the host only
		// passes on the orders; for the games this computer hosts (on unless switched off)
		{
			MenuOption o;
			o.id = "lockstepMultiplayer"; o.page = "online"; o.label = "Host games in lockstep (every computer runs the game)";
			o.type = MenuOption::TOGGLE;
			o.get = []() { return g_settings.value("lockstepMultiplayer", true) ? 1.0f : 0.0f; };
			o.set = [](float v) { g_settings["lockstepMultiplayer"] = v != 0.0f; };
			list.push_back(o);
		}
		// the spectator relay (relay/, docs/engine/spectator-relay.md) the games this computer hosts
		// send their spectators to (the lobby's "Spectators: through the relay"), and its key
		for (const auto& [key, label, hint, maxLength, secret] : {
			std::tuple<const char*, const char*, const char*, int, bool>{ "spectatorRelay", "Spectator relay (address[:port])", "none (e.g. relay.example.org)", 100, false },
			std::tuple<const char*, const char*, const char*, int, bool>{ "spectatorRelayKey", "Spectator relay key (from its operator)", "none: the relay takes any host", 100, true } }) {
			MenuOption o;
			o.id = key; o.page = "online"; o.label = label;
			o.type = MenuOption::TEXT;
			o.hint = hint;
			o.maxLength = maxLength;
			o.secret = secret;
			const std::string k = key;
			o.getText = [k]() { return g_settings.value(k, std::string()); };
			o.setText = [k](const std::string& text) {
				const size_t first = text.find_first_not_of(' '), last = text.find_last_not_of(' ');
				const std::string t = first == std::string::npos ? std::string() : text.substr(first, last - first + 1);
				if (t.empty()) g_settings.erase(k); else g_settings[k] = t;
			};
			if (k == "spectatorRelayKey")
				o.enabled = []() { return !g_settings.value("spectatorRelay", std::string()).empty(); };
			list.push_back(o);
		}
		// a lockstep game this computer joins: recorded here (Replays), whether the host records it
		// or not (it runs the whole game); off: only when the host records
		{
			MenuOption o;
			o.id = "recordJoinedGames"; o.page = "online"; o.label = "Record the multiplayer games I join (lockstep)";
			o.type = MenuOption::TOGGLE;
			o.get = []() { return g_settings.value("recordJoinedGames", false) ? 1.0f : 0.0f; };
			o.set = [](float v) { g_settings["recordJoinedGames"] = v != 0.0f; };
			list.push_back(o);
		}

		// Agent control (AgentServer.h): a program on this computer plays through the mouse and
		// keyboard's path; off by default, and everyone sees when it is on
		auto agentCfg = []() -> nlohmann::json& {
			if (!g_settings["agentControl"].is_object())
				g_settings["agentControl"] = nlohmann::json::object();
			return g_settings["agentControl"];
		};
		{
			MenuOption o;
			o.id = "agentControl"; o.page = "agent"; o.label = "Agent control (a program on this computer plays as you)";
			o.type = MenuOption::TOGGLE;
			o.get = []() { const nlohmann::json c = g_settings.value("agentControl", nlohmann::json::object()); return c.is_object() && c.value("enabled", false) ? 1.0f : 0.0f; };
			o.set = [agentCfg](float v) { agentCfg()["enabled"] = v != 0.0f; };
			list.push_back(o);
		}
		{
			MenuOption o;
			o.id = "agentPort"; o.page = "agent"; o.label = "Its port (127.0.0.1 only)";
			o.type = MenuOption::TEXT;
			o.hint = "7790";
			o.maxLength = 5;
			o.getText = []() {
				const nlohmann::json c = g_settings.value("agentControl", nlohmann::json::object());
				return c.is_object() && c.contains("port") ? std::to_string(c.value("port", 7790)) : std::string();
			};
			o.setText = [agentCfg](const std::string& text) {
				const int p = atoi(text.c_str());
				if (p >= 1024 && p <= 65535) agentCfg()["port"] = p; else agentCfg().erase("port");
			};
			o.enabled = []() { const nlohmann::json c = g_settings.value("agentControl", nlohmann::json::object()); return c.is_object() && c.value("enabled", false); };
			list.push_back(o);
		}
		// human limits for fair games (AgentInput::SetLimits): actions a minute, reaction delay
		for (const auto& [key, label, hint, maxValue] : { std::tuple<const char*, const char*, const char*, int>{ "apm", "Human limit: actions per minute (empty: none)", "e.g. 300", 2000 },
			std::tuple<const char*, const char*, const char*, int>{ "reactionMs", "Human limit: reaction delay in ms (empty: none)", "e.g. 200", 5000 } }) {
			MenuOption o;
			o.id = std::string("agent_") + key; o.page = "agent"; o.label = label;
			o.type = MenuOption::TEXT;
			o.hint = hint;
			o.maxLength = 5;
			const std::string k = key;
			const int maxV = maxValue;
			o.getText = [k]() {
				const nlohmann::json c = g_settings.value("agentControl", nlohmann::json::object());
				return c.is_object() && c.value(k, 0) > 0 ? std::to_string(c.value(k, 0)) : std::string();
			};
			o.setText = [agentCfg, k, maxV](const std::string& text) {
				const int v = atoi(text.c_str());
				if (v > 0 && v <= maxV) agentCfg()[k] = v; else agentCfg().erase(k);
			};
			o.enabled = []() { const nlohmann::json c = g_settings.value("agentControl", nlohmann::json::object()); return c.is_object() && c.value("enabled", false); };
			list.push_back(o);
		}
		return list;
	}
}

const std::vector<MenuPage>& GetMenuPages()
{
	// the graphics in pages of their own, a row of tabs under the Graphics tab
	static const std::vector<MenuPage> pages = {
		{ "preset", "Quality", "Graphics" },
		{ "view", "View and fog", "Graphics" },
		{ "sky", "Sky and weather", "Graphics" },
		{ "lighting", "Shadows and light", "Graphics" },
		{ "water", "Water", "Graphics" },
		{ "terrain", "Terrain and grass", "Graphics" },
		{ "models", "Models", "Graphics" },
		{ "picture", "Picture", "Graphics" },
		{ "quality", "Anti-aliasing", "Graphics" },
		{ "effects", "Effects", "Graphics" },
		{ "keyboard", "Keyboard", "Controls" },
		{ "mouse", "Mouse", "Controls" },
		{ "camera", "Camera", "Controls" },
		{ "interface", "Interface", "" },
		{ "sound", "General", "Sound" },
		{ "ambience", "Ambience", "Sound" },
		{ "system", "System", "" },
		{ "online", "Online", "" },
		{ "agent", "Agent control", "" },
	};
	return pages;
}

const std::vector<MenuOption>& GetMenuOptions()
{
	static const std::vector<MenuOption> options = buildOptions();
	return options;
}

const MenuOption* FindMenuOption(const std::string& id)
{
	for (const MenuOption& o : GetMenuOptions())
		if (o.id == id)
			return &o;
	return nullptr;
}

void SaveMenuOptions()
{
	SaveKeyBindings(); // (into g_settings, written to wkconfig.json with the rest)
	g_renderSettings.save();
	g_renderSettings.applyExtendMap(); // (the Extend map rebuilt now, if it changed)
	SoundPlayer::getSoundPlayer()->applyVolumes();
	Matchmaking::get().settingsChanged();
	AgentServer::ApplySettings();
}

namespace {
	nlohmann::json g_optionsSnapshot;
	std::string g_optionsLanguage;
}

void BeginEditMenuOptions()
{
	g_optionsSnapshot = g_settings;
	g_optionsLanguage = Loc::CurrentLanguage();
}

bool TakePresetNote()
{
	const char* const key = "graphicsPresetNote";
	if (!g_settings.contains(key))
		return false;
	g_settings.erase(key);
	// (while the Options are open, the file gets the settings as they were when they opened)
	if (g_optionsSnapshot.is_object() && g_optionsSnapshot.contains(key)) {
		g_optionsSnapshot.erase(key);
		std::swap(g_settings, g_optionsSnapshot);
		SaveSettings();
		std::swap(g_settings, g_optionsSnapshot);
	}
	else
		SaveSettings();
	return true;
}

// A page's settings back to their defaults (the Options screen's Default button, the graphics
// pages; all of theirs are RenderSettings): each option's value read from a default
// RenderSettings, then set through the option (its own clamps); saved or reverted with the rest
void ResetMenuPage(const std::string& page)
{
	std::vector<std::pair<const MenuOption*, float>> defaults;
	const RenderSettings current = g_renderSettings;
	g_renderSettings = RenderSettings();
	for (const MenuOption& o : GetMenuOptions())
		if (o.page == page && o.get && o.set && o.type != MenuOption::TEXT && o.type != MenuOption::BUTTON)
			defaults.emplace_back(&o, o.get());
	g_renderSettings = current;
	for (const auto& [o, v] : defaults)
		o->set(v);
}

void RevertMenuOptions()
{
	if (!g_optionsSnapshot.is_null())
		g_settings = g_optionsSnapshot;
	g_renderSettings.load();
	LoadKeyBindings();
	SoundPlayer::getSoundPlayer()->applyVolumes();
	// (the language as it was when the menu opened)
	const std::string before = Loc::CurrentLanguage();
	if (before != g_optionsLanguage && !g_optionsLanguage.empty())
		Loc::SetLanguage(g_optionsLanguage);
}

std::string PageTitleText(const MenuPage& page) { return Tr("page." + page.id, page.title); }
std::string PageGroupText(const MenuPage& page) { return page.group.empty() ? std::string() : Tr("pagegroup." + page.group, page.group); }
std::string OptionLabelText(const MenuOption& option) { return Tr("option." + option.id, option.label); }
std::string OptionHintText(const MenuOption& option) { return option.hint.empty() ? std::string() : Tr("option." + option.id + ".hint", option.hint); }
std::string OptionTipText(const MenuOption& option) { return option.tip.empty() ? std::string() : Tr("option." + option.id + ".tip", option.tip); }
std::string KeyActionText(const std::string& id, const std::string& name) { return Tr("key." + id, name); }
std::string KeyGroupText(const std::string& group) { return Tr("keygroup." + group, group); }

namespace {
	// (a number, a percentage, a product's name: no translation)
	bool hasWords(const std::string& text)
	{
		if (text.rfind("FSR", 0) == 0)
			return false;
		int letters = 0;
		for (const char c : text)
			letters += (c >= 'a' && c <= 'z');
		return letters >= 2 || text == "On" || text == "Off";
	}
}

std::vector<std::string> OptionChoiceTexts(const MenuOption& option)
{
	if (option.getChoices)
		return option.getChoices(); // (names found as the game runs; their own words are translated there)
	std::vector<std::string> out;
	for (const std::string& c : option.choices)
		out.push_back(hasWords(c) ? Tr("option." + option.id + "=" + c, c) : c);
	return out;
}

int WriteInterfaceTexts(const char* path)
{
	FILE* f = fopen(path, "wb");
	if (!f)
		return 1;
	auto line = [f](const std::string& key, const std::string& english) {
		std::string escaped;
		for (const char c : english)
			if (c == '\n') escaped += "\\n"; else escaped += c;
		fprintf(f, "%s\t%s\n", key.c_str(), escaped.c_str());
	};
	std::vector<std::string> groups;
	auto once = [&](const std::string& key, const std::string& english) {
		if (english.empty() || std::find(groups.begin(), groups.end(), key) != groups.end())
			return;
		groups.push_back(key);
		line(key, english);
	};
	for (const MenuPage& p : GetMenuPages()) {
		line("page." + p.id, p.title);
		once("pagegroup." + p.group, p.group);
	}
	for (const MenuOption& o : GetMenuOptions()) {
		line("option." + o.id, o.label);
		if (!o.hint.empty() && hasWords(o.hint))
			line("option." + o.id + ".hint", o.hint);
		if (!o.tip.empty())
			line("option." + o.id + ".tip", o.tip);
		if (!o.getChoices)
			for (const std::string& c : o.choices)
				if (hasWords(c))
					line("option." + o.id + "=" + c, c);
	}
	for (const KeyActionInfo& k : GetKeyActions()) {
		line(std::string("key.") + k.id, k.name);
		once(std::string("keygroup.") + k.group, k.group);
	}
	fclose(f);
	return 0;
}
