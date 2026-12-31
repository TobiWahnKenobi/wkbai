// wkbai - test of the graphics presets, the first start's tier and the player benchmark's rules
// Licensed under the GNU General Public License 3

#include "GraphicsPresets.h"
#include "RenderSettings.h"
#include "../interface/MenuOptions.h"
#include "../interface/PlayerBenchmark.h"
#include "../settings.h"
#include <nlohmann/json.hpp>
#include <cstdio>
#include <fstream>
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
			&& v.shadowResolution == 4 && v.extendMap == 2 && v.farLandTrees && !v.rtShadows && !v.rtReflections,
			"Very high: water Very high, clouds High, GI High, terrain POM, shadow detail 4, Extend map Far with its trees, no ray tracing");
		// (the low clouds on two levels: from Very high)
		check(v.cloudLevels && !h.cloudLevels, "two levels of cloud: Very high on, High off");
		RenderSettings u;
		ApplyGraphicsPreset(u, PRESET_ULTRA, true);
		check(u.waterQuality == RenderSettings::WATER_ULTRA && u.cloudQuality == 3 && u.cloudDetail == 4 && u.dynamicGI == 3 && u.rtShadows
			&& u.rtReflections && u.modelReflections == 2 && u.extendMap == 3 && u.extendMapDetail == 3 && u.snowQuality == 3 && u.grassDistance == 200.0f,
			"Ultra (ray tracing): water, clouds, GI and snow Ultra, RT shadows and reflections, Extend map to the horizon at Ultra detail, grass to 200");
		check(o.farClip == 350.0f && !o.farClipWholeMap && !o.fogOff && !o.fogCustom && o.fogStart == 0.5f && !o.airFog && !o.hdrLook && o.terrainFresnel == 0.0f
			&& o.wetSurfaces == 0 && !o.leafScattering && o.bumpMapping && o.characterShadows,
			"Original: the original's view distance and fog (350, from half way), no weather haze, HDR look, ground sheen, wet surfaces or light through leaves");
		check(l.farClip < m.farClip && m.farClip < h.farClip && h.farClip < v.farClip && !v.farClipWholeMap && !v.fogOff && u.farClipWholeMap && !u.fogOff
			&& !u.fogCustom && u.airFog,
			"the view distance grows from tier to tier; Ultra the whole map, with the weather's haze");
		RenderSettings back = u;
		ApplyGraphicsPreset(back, PRESET_ORIGINAL, true);
		check(!back.farClipWholeMap && !back.fogOff && back.farClip == 350.0f && OwnPresetChoices(back, PRESET_ORIGINAL, true) == 0,
			"Original after Ultra: the original's view distance and fog again");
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
		check(OwnPresetChoices(rs, PRESET_HIGH, false) == PRESET_OWN_VIEW, "its own view distance told");
		ApplyGraphicsPreset(rs, PRESET_HIGH, false);
		check(OwnPresetChoices(rs, PRESET_HIGH, false) == 0, "High chosen again: the tier's view distance and fog");
		rs.fogNear = 20.0f; rs.fogFar = 90.0f;
		check(OwnPresetChoices(rs, PRESET_HIGH, false) == 0, "fog distances that aren't used don't count");
		rs.fogCustom = true; rs.hdrLook = false;
		check(DetectGraphicsPreset(rs, false) == PRESET_HIGH && OwnPresetChoices(rs, PRESET_HIGH, false) == (PRESET_OWN_VIEW | PRESET_OWN_LOOK),
			"High with own fog distances and the HDR look off: still High, both told");
		rs.cloudQuality = 3;
		check(DetectGraphicsPreset(rs, false) == PRESET_CUSTOM, "High with Cloud quality Ultra: Custom");
		ApplyGraphicsPreset(rs, PRESET_HIGH, false);
		rs.grassDistance = 81.0f;
		check(DetectGraphicsPreset(rs, false) == PRESET_CUSTOM, "High with the grass distance moved: Custom");
		check(DetectGraphicsPreset(RenderSettings(), false) == PRESET_CUSTOM,
			"the built-in defaults (a player's file without graphics settings, the test runs): Custom, none of the tiers");
		check(GraphicsPresetFields().size() >= 40 && std::string(GraphicsPresetName(PRESET_CUSTOM)) == "Custom", "the fields and names");
	}
	// "Faster cloud drawing" (cloudReuse) is the player's: on from the start, no tier's setting, never changed
	// by choosing one; usable with volumetric clouds at High or Ultra cloud quality only
	{
		const RenderSettings keep = g_renderSettings;
		check(RenderSettings().cloudReuse, "Faster cloud drawing: on by default");
		bool stays = true;
		for (int t = 0; t < PRESET_COUNT; t++)
			for (const bool on : { true, false }) {
				RenderSettings rs;
				rs.cloudReuse = on;
				ApplyGraphicsPreset(rs, t, false);
				stays = stays && rs.cloudReuse == on && DetectGraphicsPreset(rs, false) == t && OwnPresetChoices(rs, t, false) == 0;
			}
		check(stays, "Faster cloud drawing on or off: every tier chosen leaves it so and is still that tier");
		const MenuOption* o = FindMenuOption("cloudReuse");
		check(o && o->type == MenuOption::TOGGLE && o->page == "sky" && !o->tip.empty() && o->enabled, "the option Faster cloud drawing on the sky page, with a hover text");
		if (o && o->enabled) {
			auto usable = [&](bool shadows, int clouds, int quality) {
				g_renderSettings.cloudShadows = shadows; g_renderSettings.dynamicClouds = clouds; g_renderSettings.cloudQuality = quality;
				return o->enabled();
			};
			check(usable(true, 3, 2) && usable(true, 3, 3) && !usable(true, 3, 1) && !usable(true, 3, 0) && !usable(true, 2, 3) && !usable(false, 3, 3),
				"Faster cloud drawing: usable with volumetric clouds at High and Ultra, greyed out else");
			o->set(0.0f);
			const bool off = !g_renderSettings.cloudReuse && o->get() == 0.0f;
			o->set(1.0f);
			check(off && g_renderSettings.cloudReuse && o->get() == 1.0f, "Faster cloud drawing: the option switches the setting");
		}
		g_renderSettings = keep;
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
			check(DetectGraphicsPreset(g_renderSettings, false) == t && OwnPresetChoices(g_renderSettings, t, false) == 0
				&& g_settings.value("graphicsPresetVersion", 0) == PRESET_VERSION,
				std::string(GraphicsPresetName(t)) + ": saved and loaded, found again");
		}
		// Faster cloud drawing: off is kept in the file; a file from before it has it on
		g_renderSettings.cloudReuse = false;
		g_renderSettings.save();
		g_renderSettings = RenderSettings();
		g_renderSettings.load();
		const bool reuseOff = !g_renderSettings.cloudReuse;
		g_settings.erase("cloudReuse");
		g_renderSettings.load();
		check(reuseOff && g_renderSettings.cloudReuse, "Faster cloud drawing: off saved and loaded; a file without it: on");
		// a file of the tiers' first version (PRESET_VERSION 1): Ultra without ray tracing and High as
		// wkbai saved them until 2026-12-26, written out here so that a change of the tables shows
		const GpuInfo card = g_gpuInfo;
		g_gpuInfo.rayTracing = false;
		const nlohmann::json ultra1 = {
			{ "waterSetting", 7 }, { "waterfalls", 4 }, { "waterFlow", true }, { "ssReflections", true }, { "cloudReflections", true }, { "rtReflections", false },
			{ "fireQuality", 2 }, { "fireLights", true }, { "weatherEffects", 3 }, { "snowQuality", 2 }, { "iceQuality", 2 }, { "rainbows", true }, { "heatShimmer", true },
			{ "cloudShadows", true }, { "dynamicClouds", 3 }, { "cloudQuality", 3 }, { "cloudDetail", 2 }, { "skyGI", true }, { "dynamicGI", 3 }, { "skyLight", true },
			{ "modelLighting", true }, { "modelReflections", 1 }, { "pomModels", 2 }, { "pomTerrain", 3 }, { "terrainTessellation", 3 }, { "extendMap", 2 },
			{ "extendMapDetail", 1 }, { "extendMapShadows", true }, { "farLandTextures", true }, { "grass", true }, { "grassDensity", 4.0 }, { "grassDistance", 160.0 },
			{ "grassWind", 2 }, { "windTrees", 2 }, { "ssao", true }, { "bloom", true }, { "contactShadows", true }, { "antiAliasing", 3 }, { "staticShadows", true },
			{ "wallShadows", true }, { "realCharacterShadows", true }, { "shadowResolution", 4 }, { "rtShadows", false }, { "anisotropy", 16 } };
		nlohmann::json high1 = ultra1;
		high1.update({ { "waterSetting", 5 }, { "waterfalls", 3 }, { "weatherEffects", 2 }, { "snowQuality", 1 }, { "iceQuality", 1 }, { "cloudQuality", 1 }, { "cloudDetail", 1 },
			{ "dynamicGI", 1 }, { "pomTerrain", 0 }, { "terrainTessellation", 2 }, { "extendMap", 0 }, { "farLandTextures", false }, { "grassDensity", 3.0 },
			{ "grassDistance", 80.0 }, { "shadowResolution", 2 }, { "farLandTrees", false }, { "farLandTreeShadows", false }, { "treeGroundShadows", true } });
		auto start = [&](const nlohmann::json& file) {
			g_settings = before;
			g_settings.erase("test"); // (a test's own file is never changed)
			g_settings.update(file);
			g_renderSettings = RenderSettings();
			g_renderSettings.load();
			return UpgradeSavedPreset();
		};
		// (is: the tier after the start; own: what of the player's was kept)
		auto now = [&](int is, unsigned own) {
			return DetectGraphicsPreset(g_renderSettings, false) == is && (is == PRESET_CUSTOM || OwnPresetChoices(g_renderSettings, is, false) == own);
		};
		check(start(ultra1) == PRESET_ULTRA && now(PRESET_ULTRA, 0) && g_renderSettings.farClipWholeMap && !g_renderSettings.fogOff && g_renderSettings.appliedExtendMap == 3
			&& g_settings.value("extendMap", 0) == 3 && g_settings.value("graphicsPreset", "") == "Ultra",
			"a file saved on the first version's Ultra (before the far land trees): today's Ultra, saved");
		// the note about it: once, gone from the file at once, with the page's other changes unsaved
		{
			auto file = []() { std::ifstream in("wkconfig.json"); return nlohmann::json::parse(in, nullptr, false); };
			const bool saved = file().contains("graphicsPresetNote");
			BeginEditMenuOptions();
			g_settings["fogStart"] = 0.33;
			const bool first = TakePresetNote(), second = TakePresetNote();
			const nlohmann::json left = file();
			const bool unsaved = g_settings.value("fogStart", 0.0) == 0.33 && left.is_object() && left.value("fogStart", 0.0) != 0.33;
			RevertMenuOptions();
			check(saved && first && !second && !left.contains("graphicsPresetNote") && unsaved && !TakePresetNote(),
				"moved from Ultra: the note, once, also with the Options cancelled; the unsaved changes not saved with it");
		}
		check(UpgradeSavedPreset() == PRESET_CUSTOM && !TakePresetNote(), "only once, the note too");
		check(start(high1) == PRESET_HIGH && now(PRESET_HIGH, 0) && !TakePresetNote(), "the first version's High: today's High, no note");
		nlohmann::json own = high1;
		own.update({ { "farClip", 2000.0 }, { "fogStart", 0.8 }, { "hdrLook", false } });
		check(start(own) == PRESET_HIGH && now(PRESET_HIGH, PRESET_OWN_VIEW | PRESET_OWN_LOOK) && g_renderSettings.farClip == 2000.0f && g_renderSettings.fogStart == 0.8f
			&& !g_renderSettings.hdrLook && g_renderSettings.cloudDetail == 2, "with a view distance, fog start and HDR look of the player's: those kept, the rest today's High");
		own = high1;
		own["cloudQuality"] = 3;
		check(start(own) == PRESET_CUSTOM && g_renderSettings.cloudQuality == 3 && g_renderSettings.cloudDetail == 1 && !g_settings.contains("graphicsPresetVersion")
			&& !TakePresetNote(), "the player's own mix: untouched, no note");
		own = high1;
		own.erase("waterSetting");
		check(start(own) == PRESET_CUSTOM, "a file with only some of the settings: untouched");
		own = high1;
		own["menuTest"] = nlohmann::json::object();
		check(start(own) == PRESET_CUSTOM && g_renderSettings.cloudDetail == 1, "a test's file: untouched");
		g_gpuInfo = card;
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
			{ "NVIDIA GeForce RTX 4090", GpuInfo::DISCRETE, 24564, true, PRESET_VERYHIGH },
			{ "AMD Radeon RX 7900 XTX", GpuInfo::DISCRETE, 24560, true, PRESET_VERYHIGH },
			{ "NVIDIA GeForce RTX 4080 SUPER", GpuInfo::DISCRETE, 16376, true, PRESET_VERYHIGH },
			{ "NVIDIA GeForce RTX 5080", GpuInfo::DISCRETE, 16303, true, PRESET_VERYHIGH },
			{ "AMD Radeon RX 9070 XT", GpuInfo::DISCRETE, 16304, true, PRESET_VERYHIGH },
			{ "NVIDIA GeForce RTX 5090", GpuInfo::DISCRETE, 32607, true, PRESET_ULTRA },
			{ "NVIDIA GeForce RTX 5090 Laptop GPU", GpuInfo::DISCRETE, 24463, true, PRESET_VERYHIGH },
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
