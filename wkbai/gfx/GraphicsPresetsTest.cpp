// wkbai - test of the graphics presets, the first start's tier and the player benchmark's rules
// Licensed under the GNU General Public License 3

#include "GraphicsPresets.h"
#include "RenderSettings.h"
#include "../interface/MenuOptions.h"
#include "../interface/PlayerBenchmark.h"
#include "../settings.h"
#include <nlohmann/json.hpp>
#include <cstdio>
#include <string>

void Test_GraphicsPresets()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok) failures++;
		printf("PRESETS %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
		fflush(stdout);
	};
	char what[512];

	// every tier found again as itself, with and without ray tracing; no two tiers alike
	for (int rt = 0; rt < 2; rt++)
		for (int t = 0; t < PRESET_COUNT; t++) {
			RenderSettings rs;
			ApplyGraphicsPreset(rs, t, rt != 0);
			const int found = DetectGraphicsPreset(rs, rt != 0);
			snprintf(what, sizeof(what), "%s (ray tracing %s) detected as %s", GraphicsPresetName(t), rt ? "yes" : "no", GraphicsPresetName(found));
			check(found == t, what);
			for (int u = 0; u < t; u++) {
				RenderSettings other;
				ApplyGraphicsPreset(other, u, rt != 0);
				if (SamePresetFields(rs, other)) {
					snprintf(what, sizeof(what), "%s and %s differ", GraphicsPresetName(t), GraphicsPresetName(u));
					check(false, what);
				}
			}
		}
	// each tier's settings
	{
		RenderSettings o;
		ApplyGraphicsPreset(o, PRESET_ORIGINAL, true);
		check(o.waterQuality == RenderSettings::WATER_ORIGINAL && o.fireQuality == 0 && o.dynamicClouds == 0 && o.cloudShadows && !o.modelLighting
			&& o.dynamicGI == 0 && !o.skyGI && !o.ssao && !o.bloom && o.antiAliasing == 0 && !o.grass && !o.rtShadows && o.extendMap == 0
			&& o.shadowResolution == 1 && o.waterfalls == 0 && !o.wallShadows && !o.realCharacterShadows && !o.fireLights,
			"Original: the original's water, fire and cloud shadows, per-vertex model light, no GI, no grass, no post effects, no anti-aliasing");
		RenderSettings l;
		ApplyGraphicsPreset(l, PRESET_LOW, true);
		check(l.waterQuality == RenderSettings::WATER_LOW && l.fireQuality == 1 && l.dynamicClouds == 1 && l.modelLighting && l.skyLight
			&& l.antiAliasing == 1 && l.weatherEffects == 0 && !l.grass && !l.ssao, "Low: water Low, fire Low, moving cloud shadows, per-pixel light with the sky's, FXAA, weather Low, no grass");
		RenderSettings m;
		ApplyGraphicsPreset(m, PRESET_MEDIUM, true);
		check(m.waterQuality == RenderSettings::WATER_MEDIUM && m.dynamicClouds == 3 && m.cloudQuality == 0 && m.grass && m.grassDensity < 3.0f
			&& m.ssao && m.bloom && m.antiAliasing == 2 && m.terrainTessellation == 1 && m.weatherEffects == 1,
			"Medium: water Medium, volumetric clouds Low, light grass, SSAO and bloom, TAA, tessellation 1, weather Medium");
		RenderSettings h;
		ApplyGraphicsPreset(h, PRESET_HIGH, true);
		check(h.waterQuality == RenderSettings::WATER_HIGH && h.cloudQuality == 1 && h.grassDensity == 3.0f && h.terrainTessellation == 2
			&& h.dynamicGI == 1 && h.modelReflections == 1 && h.shadowResolution == 2 && h.fireQuality == 2 && h.antiAliasing == 3,
			"High: water High, clouds Medium, full grass, tessellation 2, GI Low, SSR on models, shadow detail 2, fire High, FSR 3.1");
		RenderSettings v;
		ApplyGraphicsPreset(v, PRESET_VERYHIGH, true);
		check(v.waterQuality == RenderSettings::WATER_VERYHIGH && v.cloudQuality == 2 && v.dynamicGI == 2 && v.pomTerrain > 0
			&& v.shadowResolution == 4 && v.extendMap == 1 && !v.rtShadows && !v.rtReflections,
			"Very high: water Very high, clouds High, GI High, terrain POM, shadow detail 4, Extend map Near, no ray tracing");
		RenderSettings u;
		ApplyGraphicsPreset(u, PRESET_ULTRA, true);
		check(u.waterQuality == RenderSettings::WATER_ULTRA && u.cloudQuality == 3 && u.cloudDetail == 2 && u.dynamicGI == 3 && u.rtShadows
			&& u.rtReflections && u.modelReflections == 2 && u.extendMap == 2,
			"Ultra (ray tracing): water Ultra, clouds Ultra with High detail, GI Ultra, RT shadows and reflections, model reflections Ultra, Extend map Far");
		RenderSettings un;
		ApplyGraphicsPreset(un, PRESET_ULTRA, false);
		check(!un.rtShadows && !un.rtReflections && un.modelReflections == v.modelReflections && un.waterQuality == RenderSettings::WATER_ULTRA
			&& un.cloudQuality == 3, "Ultra without ray tracing: Very high's shadows and reflections, the rest Ultra");
		check(DetectGraphicsPreset(un, true) == PRESET_CUSTOM && DetectGraphicsPreset(u, false) == PRESET_CUSTOM,
			"Ultra's settings of one card are Custom on a card the other way round (ray tracing or not)");
	}
	// Custom: one of a tier's settings changed; the settings no tier sets don't matter
	{
		RenderSettings rs;
		ApplyGraphicsPreset(rs, PRESET_HIGH, false);
		rs.exposure = 1.4f; rs.vsync = false; rs.farClip = 900.0f; rs.upscaling = 2; rs.motionBlur = 0.3f; rs.displayMode = 1;
		check(DetectGraphicsPreset(rs, false) == PRESET_HIGH, "High with the picture, view distance, V-sync, upscaling and display changed: still High");
		rs.cloudQuality = 3;
		check(DetectGraphicsPreset(rs, false) == PRESET_CUSTOM, "High with Cloud quality Ultra: Custom");
		ApplyGraphicsPreset(rs, PRESET_HIGH, false);
		rs.grassDistance = 81.0f;
		check(DetectGraphicsPreset(rs, false) == PRESET_CUSTOM, "High with the grass distance moved: Custom");
		check(DetectGraphicsPreset(RenderSettings(), false) == PRESET_CUSTOM,
			"the built-in defaults (a player's file without graphics settings, the test runs): Custom, none of the tiers");
		check(GraphicsPresetFields().size() >= 40 && std::string(GraphicsPresetName(PRESET_CUSTOM)) == "Custom", "the fields and names");
	}
	// a tier's settings survive wkconfig.json: saved and loaded again (the test's own folder's file,
	// put back after)
	{
		const nlohmann::json before = g_settings;
		const RenderSettings keep = g_renderSettings;
		for (int t = 0; t < PRESET_COUNT; t++) {
			ApplyGraphicsPreset(g_renderSettings, t, false);
			g_renderSettings.save();
			g_renderSettings = RenderSettings();
			g_renderSettings.load();
			check(DetectGraphicsPreset(g_renderSettings, false) == t, std::string(GraphicsPresetName(t)) + ": saved and loaded, found again");
		}
		g_renderSettings = keep;
		g_settings = before;
		SaveSettings();
	}
	// the Options screen's option: a tier chosen, Custom shown, Custom stepped to Original
	{
		const RenderSettings keep = g_renderSettings;
		const MenuOption* o = FindMenuOption("graphicsPreset");
		check(o && o->type == MenuOption::CHOICE && o->choices.size() == PRESET_COUNT + 1 && o->page == "preset", "the option graphicsPreset on the Quality page");
		if (o) {
			o->set((float)PRESET_HIGH);
			const bool high = (int)o->get() == PRESET_HIGH;
			g_renderSettings.cloudQuality = 3;
			const bool custom = (int)o->get() == PRESET_COUNT;
			o->set((float)PRESET_COUNT);
			const bool original = (int)o->get() == PRESET_ORIGINAL;
			check(high && custom && original, "set High, shown High; a setting changed, shown Custom; Custom stepped on is Original");
		}
		bool pageFirst = false;
		for (const MenuPage& p : GetMenuPages())
			if (p.group == "Graphics") { pageFirst = p.id == "preset"; break; }
		check(pageFirst, "Quality is the first graphics page");
		g_renderSettings = keep;
	}

	// the first start's tier from the graphics card
	{
		struct Case { const char* name; GpuInfo::Type type; unsigned long long mb; bool rt; int expect; };
		const Case cases[] = {
			{ "Intel(R) UHD Graphics 770", GpuInfo::INTEGRATED, 128, false, PRESET_LOW },
			{ "AMD Radeon 780M Graphics", GpuInfo::INTEGRATED, 512, true, PRESET_MEDIUM },
			{ "Apple M2 Max", GpuInfo::INTEGRATED, 0, false, PRESET_MEDIUM },
			{ "Apple M1", GpuInfo::INTEGRATED, 0, false, PRESET_LOW },
			{ "Microsoft Basic Render Driver", GpuInfo::SOFTWARE, 0, false, PRESET_ORIGINAL },
			{ "NVIDIA GeForce GT 1030", GpuInfo::DISCRETE, 2048, false, PRESET_LOW },
			{ "NVIDIA GeForce GTX 1650", GpuInfo::DISCRETE, 4096, false, PRESET_MEDIUM },
			{ "NVIDIA GeForce GTX 1080 Ti", GpuInfo::DISCRETE, 11264, false, PRESET_HIGH },
			{ "NVIDIA GeForce RTX 4060", GpuInfo::DISCRETE, 8188, true, PRESET_HIGH },
			{ "NVIDIA GeForce RTX 3060", GpuInfo::DISCRETE, 12288, true, PRESET_VERYHIGH },
			{ "AMD Radeon RX 6900 XT", GpuInfo::DISCRETE, 16368, true, PRESET_VERYHIGH },
			{ "NVIDIA GeForce RTX 4090", GpuInfo::DISCRETE, 24564, true, PRESET_ULTRA },
			{ "AMD Radeon RX 7900 XTX", GpuInfo::DISCRETE, 24560, true, PRESET_ULTRA },
			{ "NVIDIA GeForce RTX 4080 SUPER", GpuInfo::DISCRETE, 16376, true, PRESET_ULTRA },
			{ "NVIDIA GeForce RTX 5090 (no ray tracing reported)", GpuInfo::DISCRETE, 32607, false, PRESET_HIGH },
			{ "Some card", GpuInfo::UNKNOWN, 0, false, PRESET_MEDIUM },
		};
		for (const Case& c : cases) {
			GpuInfo g;
			g.known = true; g.name = c.name; g.type = c.type; g.vramMB = c.mb; g.rayTracing = c.rt;
			std::string why;
			const int t = GpuPresetTier(g, &why);
			snprintf(what, sizeof(what), "%s, %llu MB, ray tracing %s: %s (%s), expected %s", c.name, c.mb, c.rt ? "yes" : "no",
				GraphicsPresetName(t), why.c_str(), GraphicsPresetName(c.expect));
			check(t == c.expect && !why.empty(), what);
		}
		check(GpuPresetTier(GpuInfo()) == PRESET_MEDIUM, "no graphics card known (another renderer): Medium");
	}
	// when the first start's tier is due: a new wkconfig.json only
	{
		const nlohmann::json before = g_settings;
		g_settings = { { "gamePath", "C:\\Games\\WKB" }, { "musicEnabled", true }, { "renderer", "diligent" }, { "diligentBackend", "d3d12" },
			{ "enhancedGraphics", true }, { "vsync", true }, { "gameVersion", 2 } };
		const bool fresh = FirstStartPresetDue();
		g_settings["waterSetting"] = 5;
		const bool player = FirstStartPresetDue();
		g_settings.erase("waterSetting");
		g_settings["waterLevel"] = 4;
		const bool older = FirstStartPresetDue();
		g_settings.erase("waterLevel");
		g_settings["menuTest"] = nlohmann::json::object();
		const bool test = FirstStartPresetDue();
		g_settings["detectGraphicsPreset"] = true;
		const bool forced = FirstStartPresetDue();
		g_settings = before;
		check(fresh && !player && !older && !test && forced,
			"due for a new wkconfig.json; not with a graphics setting of the player's or an older wkbai's, nor a test's file; forced by detectGraphicsPreset");
	}

	// the player benchmark's rules
	{
		using namespace PlayerBenchmark;
		check(Holds(15.0, 12.0, 16.667) && Holds(16.9, -1.0, 16.667) && !Holds(18.0, 10.0, 16.667) && !Holds(12.0, 20.0, 16.667) && !Holds(0.0, -1.0, 16.667),
			"holds the target: the frames' p95 and the GPU's within it (2 % allowance), unknown GPU times ignored");
		std::vector<TierResult> r(3);
		r[0].tier = PRESET_LOW; r[0].passed = true;
		r[1].tier = PRESET_MEDIUM; r[1].passed = true;
		r[2].tier = PRESET_HIGH; r[2].passed = false;
		check(Suggest(r) == PRESET_MEDIUM, "suggested: the highest tier that held (Medium)");
		r.resize(1); r[0].passed = false;
		check(Suggest(r) == PRESET_ORIGINAL && Suggest({}) == PRESET_ORIGINAL, "none held: Original");
		check(NextTier(PRESET_LOW, true) == PRESET_MEDIUM && NextTier(PRESET_LOW, false) == PRESET_ORIGINAL && NextTier(PRESET_ORIGINAL, true) == PRESET_CUSTOM
			&& NextTier(PRESET_HIGH, false) == PRESET_CUSTOM && NextTier(PRESET_ULTRA, true) == PRESET_CUSTOM && NextTier(PRESET_VERYHIGH, true) == PRESET_ULTRA,
			"the order: Low up until one misses; a missed Low tries Original; after Ultra, done");
		check(SceneLevel({ "a.sav", "8 Player Continent.lvl", "2 player 4 peaks.LVL" }) == "2 player 4 peaks.LVL"
			&& SceneLevel({ "x.sav", "Other.lvl" }) == "Other.lvl" && SceneLevel({ "x.sav", "m.wkbai" }).empty(),
			"the scene's level: 4 Peaks first, else another original level, none without one");
		check(!Active(), "not running unless asked");
	}

	if (failures)
		printf("PRESETS FAILED (%d)\n", failures);
	else
		printf("PRESETS passed\n");
}
