// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

// whether the terrain is drawn tessellated this frame (the setting is on and the GPU can):
// the client draws objects on the smooth surface then (Terrain::getSmoothHeight)
extern bool g_terrainTessellationActive;
// the enhanced terrain renderer drew wkbai's flood water this frame in its water shader
// (EnvironmentView's DrawGroundWeather then draws no flat sheet of its own; it clears this)
extern bool g_terrainDrawsFlood;

// Render and camera settings that can change while the game runs (the temporary settings
// window, F10). Loaded from wkconfig.json at startup; the renderers read them every frame.
// The defaults are the original game's values where it has them.
struct RenderSettings {
	// View distance and fog (docs/re/sky-and-fog.md)
	float farClip = 350.0f;          // the original's far_clip; "farClip": 0 in wkconfig.json
	bool farClipWholeMap = false;    // view distance: the whole map
	float fogStart = 0.5f;           // fog start as a fraction of the fog's end
	bool fogOff = false;             // no distance fog at all
	bool fogCustom = false;          // own fog distances instead of the original's (from the view distance)
	float fogNear = 165.75f, fogFar = 331.5f; // the original's values at far_clip 350; far <= view distance
	// Map-edge fog: by distance outside the playable area, opaque before the map mesh ends
	bool edgeFog = true;
	// fractions of the band between playable and mesh edge; the start may lie inside the playable area
	float edgeFogStart = -0.25f, edgeFogOpaque = 0.5f;
	bool fogColourOverride = false;  // instead of the map's fog colour
	float fogColour[3] = { 159 / 255.0f, 197 / 255.0f, 230 / 255.0f };
	float fovYDegrees = 51.566f;     // 0.9 rad, as wkbre2 always had

	// Colour grading of the 3D scene (not the HUD)
	float exposure = 1.0f, brightness = 0.0f, contrast = 1.0f, saturation = 1.0f;
	// The HDR look for SDR screens ("hdrLook"): a filmic curve (toe, contrast, a shoulder to
	// white, the highlights desaturated towards white) on the brightest channel, keeping the hue,
	// instead of each channel clipped alone (the renderers' LookColour/LookCurve); by day (the sun
	// over 10 to 20 degrees) the physical sky's blue kept deep (SkyTone), vibrance in the
	// composite, and the eye's
	// adaptation ("eyeAdaptation"): the exposure follows the frame's mean brightness over a second
	// or two, within 0.85 to 1.15. Dawn, dusk and the night keep their approved look (the physical
	// sky's own adaptation, AtmExposure, and the night's grade).
	// vibrance ("vibrance", 0 none to 1): weak colours raised more than strong ones.
	// filmicContrast ("filmicContrast", 0 none to 2): the HDR look's filmic curve's contrast in
	// bright daylight (1: slope 1.4 about mid-grey; less under cloud and none at night)
	bool hdrLook = true, eyeAdaptation = true;
	// (the scene is always drawn into a float target, RGBA16F, with its light over white kept, and
	// the curve applied once at the end, in the composite, after the bloom, the light shafts and the
	// transparent things. The renderers sum their light in linear light, their textures' and light
	// colours' display values to linear, gamma 2.2, and turn the sum back into display values at
	// their end; the sun's strength raised to the brightness of the plain sum, LinearSun, the light
	// of the windows, the fires and the bounce added as display values. hdrLook off (Original) only
	// leaves out the look's extras, the vibrance, the filmic contrast and the eye's adaptation,
	// whatever their own settings say)
	// The HDR10 output ("hdrOutput", a restart; Direct3D 12, on a screen Windows runs in HDR): the
	// picture sent as HDR10 (PQ, BT.2020), the scene's highlights above the paper white up to the
	// peak (stage 2 of the HDR10 concept). paperWhite ("paperWhite",
	// 80-500 nits): the HUD's white and the scene's diffuse white; hdrPeak ("hdrPeak", nits; 0: the
	// screen's own)
	bool hdrOutput = false;
	float paperWhite = 200.0f, hdrPeak = 0.0f;
	float vibrance = 0.35f, filmicContrast = 1.0f;
	// The picture's own tuning, in the composite (DiligentPostProcess, PS_Composite; with any
	// pipeline, the HDR look on or off; all 0: as before):
	// lookTemperature ("lookTemperature", -1 cool to 1 warm) and lookTint ("lookTint", -1 green
	// to 1 magenta): the white balance, on the light before the HDR look's curve, the brightness
	// kept; lookShadows, lookMidtones, lookHighlights ("lookShadows" ..., -1 to 1): the darks
	// lifted or deepened, the middle brighter or darker (a gamma), the highlights brighter or
	// dimmer (a gain), on the shown colour; vignette ("vignette", 0 to 1): the corners darker;
	// filmGrain ("filmGrain", 0 to 1): a fine moving grain, most in the middle tones
	float lookTemperature = 0.0f, lookTint = 0.0f;
	float lookShadows = 0.0f, lookMidtones = 0.0f, lookHighlights = 0.0f;
	float vignette = 0.0f, filmGrain = 0.0f;

	// The original's sky, shadows and model lighting
	bool sky = true, cloudShadows = true, staticShadows = true;
	// the sky without the original's sky box (the volumetric clouds' physical sky): 0 Normal; 1
	// Physical: the earth's shadow after sunset, ozone's deep blue, the horizon's haze in the
	// sky's own colours (warm towards a low sun), a lower horizon band
	int skyModel = 1;
	// the water (WATER_*; saved as "waterSetting"): 0 Original (the original's two scrolling
	// layers of the map's own water texture, never an HD replacement, and nothing else), 1 Off (a
	// plain colour), 2 Very low (the
	// texture with bump-mapped ripples and a sun glint), 3 Low (with the sky reflected, deeper
	// water darker, cloud shadows, shore foam, separate river and sea looks, short screen-space
	// reflections), 4 Medium (High's ocean look on the flat surface, longer reflections), 5 High
	// (the surface tessellated on the GPU and moved by waves, foam on the crests and in the surf;
	// Medium without a GPU that can tessellate), 6 Very high (between High and Ultra), 7 Ultra
	// (finer tessellation farther out, the longest reflections). Original comes first, so
	// "from Low up" is waterQuality >= WATER_LOW; only Off and Original are below Very low.
	enum { WATER_ORIGINAL = 0, WATER_OFF, WATER_VERYLOW, WATER_LOW, WATER_MEDIUM, WATER_HIGH, WATER_VERYHIGH, WATER_ULTRA, WATER_LEVELS };
	int waterQuality = WATER_HIGH;
	// the waterfalls and the cascades of painted rivers (DiligentWaterfalls), apart from the
	// water: 0 off, 1 Low, 2 Medium, 3 High, 4 Ultra (High's refraction needs the water from Low)
	int waterfalls = 3;
	bool waterFlow = true;          // from Low: rivers flowing downstream (a flow map from the map's water)
	// fires (burning buildings, flaming arrows, fire spells) light the terrain and models around
	// them, up to 16 at once (enhanced renderers on Diligent)
	bool fireLights = true;
	// the fires' look (FireEffects.h; burning buildings, flaming arrows, fire spells, the map's
	// fires): 0 Original (the original's Fire.TGA sprites, unchanged), 1 Low (each fire particle a
	// procedural flame: noise rising through a teardrop, coloured by its temperature along the
	// black-body curve), 2 High (finer, domain-warped flames, a glow around them, the fire lights
	// flickering with them and stronger the more a building is damaged, smoke rising from the
	// flames and the air shimmering above them). Low and High need the enhanced renderers on
	// Diligent (else Original).
	int fireQuality = 2;
	// wkbai's day and night, seasons and weather, how much of it is drawn: 0 Low (a third of the
	// rain and snow), 1 Medium (two thirds; snow on roofs and models, wet models darker), 2 High
	// (all of it; footprints in snow and mud), 3 Ultra (half as much rain and snow again, more
	// footprints that last longer). The flood water, the ground's snow and ice and the light of
	// day and night are drawn at every level: they are part of the game.
	int weatherEffects = 2;
	// the lying snow's look: 0 Low (the first: one white in patches), 1 Medium (softer patches
	// that keep their cover out over the near and far land, bluer where thin), 2 High (and the
	// sun glinting in its crystals), 3 Ultra (and on the models by their surfaces' relief: on the
	// bricks' and stones' tops, the bark's ridges, the hollows filling as it deepens; the
	// normal and height maps sampled once more and the albedo four times on the models)
	int snowQuality = 1;
	// the wet look in and after rain (Environment::wetness, which rises with the rain and dries
	// afterwards): 0 Off (the wet ground and models only darker, as before), 1 Low (and glossy:
	// the ground, the models and the grass blades mirror the sky and the sun), 2 High (and
	// puddles on the flatter ground, the rain's drops ringing in them)
	int wetSurfaces = 2;
	// Extend map's far land kept on disk (FarLandCache.h; the user folder's farlandcache): made
	// again only when the map, the generator or a setting that changes it changed; at most this
	// many MB (every quality setting of the maps played, least recently used dropped first)
	bool farLandCache = true;
	int farLandCacheMB = 4096;
	// the ice's look: 0 Low (a plain grey-blue), 1 Medium (lit, mirroring the sky, cracks),
	// 2 High (and a glossy highlight, frost glittering, bubbles frozen in)
	int iceQuality = 1;
	// rainbows: opposite the sun when it is low and shines while rain falls or has just fallen
	bool rainbows = true;
	// a heatwave's air shimmering over the distance by day (very slight)
	bool heatShimmer = true;
	// grass blades on green ground near the camera (enhanced renderers on Diligent): blades per
	// square unit (0 to TerrainGrassBuilder::MAX_DENSITY), their height (times 0.4-0.85 units)
	// and how far from the camera they are drawn
	// the terrain subdivided on the GPU into a smooth surface through its height points (0 off,
	// 1-3: up to 4, 8, 16 pieces per tile edge near the camera); objects are drawn on that surface
	// (the game's own heights don't change). Only with a GPU that can tessellate.
	int terrainTessellation = 2;
	// wkbai's Extend map (ExtendMap.h): the land continued beyond the map's edge, drawn only (the
	// game never sees it). 0 off, 1 near (64 tiles beyond the mesh's edge), 2 far (and coarser
	// rings to about 3.6 km beyond), 3 horizon (to about 30 km); not in the map editor
	int extendMap = 0;
	// its detail (Low, Medium, High, Ultra): the first far ring's grid 20, 10, 5 or 2.5 units
	// (each ring twice as coarse as the one inside it); Ultra takes longer to build
	int extendMapDetail = 1;
	// the two as the terrain is built with them: changed only by OK in the Options menu, Apply in
	// the F10 panel and loading (building takes seconds, and switching through the choices rebuilt
	// it at each one, the play test of 2026-11-11)
	// the far land's terrain shadows: each far vertex's horizon in 8 directions, worked out as the
	// far land is built (a little longer to build), the sun against it soft-edged as drawn
	bool extendMapShadows = true;
	int appliedExtendMap = 0, appliedExtendMapDetail = 1;
	bool appliedExtendMapShadows = true;
	// the far land's ground pictures (DiligentEnhancedTerrainRenderer PS_Far): the map's grass,
	// forest, sand, rock and snow pictures over the far rings' colours, ever coarser mips with the
	// distance until only the colours are left (a few texture reads a far pixel; off: the colours alone)
	bool farLandTextures = false;
	// the far land's trees (FarTrees.h): its woods as pictures of the level's own tree models, one
	// per tree, from 8 sides, lit as the far land (no cast shadows: the woods' ground is darker);
	// out to about 4 km beyond the near ring, thinning out with the distance. Switched at once.
	bool farLandTrees = false;
	// and their ground shadows: under each a soft dark patch, at its foot and cast away from the
	// sun (as long as the sun is low; fading under clouds, at night and in the terrain's shadow),
	// which sets the trees on the ground (a quad per tree darkening what is drawn, no shadow maps)
	bool farLandTreeShadows = false;
	// the map's trees' ground shadows where the sun's shadow map doesn't reach (it covers a square
	// in front of the camera; the trees farther off stood without shadows): the same soft patches
	// as the far land trees', as dark as the shadow map's; none with ray-traced shadows on
	bool treeGroundShadows = true;
	void applyExtendMap() { appliedExtendMap = extendMap; appliedExtendMapDetail = extendMapDetail; appliedExtendMapShadows = extendMapShadows; }
	bool grass = true;
	// the trees and bushes in the wind (Wind.h): 0 Off (standing still), 1 Sway (the whole tree
	// bends from its foot downwind, swinging; a few instructions a vertex of the trees only),
	// 2 Sway and leaves (also the crowns' twigs and leaves fluttering, faster in the gusts)
	int windTrees = 2;
	// the subsurface light: the sun's light through the leaves (a leaf lit from behind glows
	// yellow-green, brightest looking towards the sun through the crown) and in skin (the light
	// wrapping softly and warm round the form, ears glowing red against it; the materials marked
	// as skin); a few instructions a leaf or skin pixel
	bool leafScattering = true;
	// the grass in the wind (Wind.h): 0 Off (still), 1 Waves (it leans downwind in waves of gusts
	// running with the air), 2 Field (the wind near the ground: calmer in the lee of hills, woods
	// and buildings, faster on crests, gust cells drifting with the air, its way swirling, the
	// blades' tips fluttering; one texture read a blade vertex more)
	int grassWind = 2;
	float grassDensity = 3.0f, grassHeight = 1.0f, grassDistance = 80.0f;
	// camera motion blur (post-processing): the shutter, 0 off to 1 (the whole frame's motion)
	float motionBlur = 0.0f;
	// tilt-shift (post-processing): the map as a model, sharp across the middle, 0 off to 1
	float tiltShift = 0.0f;
	bool bumpMapping = true;         // the terrain's Dot3 bump mapping
	// parallax occlusion mapping (enhanced renderers on Diligent), where an override pack has a
	// <texture>_height map, as two settings because the ground's costs much more (it covers most
	// of the screen): the ground's 0 off, 1 Low, 2 Medium, 3 High (the view ray's steps, the
	// relief's shadow); the models' 0 off, 1 Low, 2 High (the steps before the setting: always on)
	int pomTerrain = 0;
	int pomModels = 2;
	// the depth of the models' relief, times POM_RANGE (6 cm): 0 flat ... 4 (24 cm); 1 the
	// physical depth, which at the game's zoom moves the surface by less than a pixel
	float pomModelsDepth = 1.0f;
	// the same for the ground, times TERRAIN_POM_RANGE (12 cm): 0 ... 4 (48 cm)
	float pomTerrainDepth = 1.0f;
	// the terrain's light vector as the original's: in the slope's tangent frame, but at least
	// 1/3 up, so slopes facing away from the sun stay lit
	bool terrainOriginalLight = true;
	bool characterShadows = true;    // the units' blob shadows
	// the units drawn into the sun's shadow map instead (their real shape; enhanced renderers with
	// building shadows on): the original only has the blobs
	bool realCharacterShadows = true;
	// walls and palisades (SHEAR_MODEL buildings) cast shadows too: the game set gives them
	// HAS_STATIC_SHADOW 0, so the original has none
	bool wallShadows = true;
	// post-processing of the 3D scene (enhanced graphics on Diligent): ambient occlusion and bloom
	// fog of war (the game option Clear Fog Of War off, not a graphics setting): what none of the
	// player's units sees is darker (the original's), by this much
	float fogOfWarBrightness = 0.55f;
	// the lower left panel's stained-glass window as refracting glass (enhanced graphics)
	bool stainedGlass = true;
	bool ssao = true, bloom = true;
	float ssaoRadius = 2.5f, ssaoStrength = 0.7f;      // world units; 0-1
	float bloomThreshold = 0.72f, bloomIntensity = 0.35f;
	// anti-aliasing of the 3D scene: 0 off, 1 FXAA (a pass after the post-processing; works with
	// any renderer, forward or deferred, unlike MSAA, which the water's scene copy can't use),
	// 2 TAA (the camera jittered, the frames blended through their depth; smoother edges and
	// no shimmer, slightly softer, sharpened after), 3 AMD FSR 3.1 at the window's resolution
	// (its temporal anti-aliasing, with motion vectors: the best edges and the least smearing)
	int antiAliasing = 1;
	// upscaling of the 3D scene (enhanced graphics on Diligent): 0 off (the window's resolution),
	// 1 Ultra quality (77%), 2 Quality (67%), 3 Balanced (59%), 4 Performance (50% of the width
	// and height); the HUD stays sharp at the window's size. By upscaler: 0 AMD FSR 1 (spatial,
	// after the anti-aliasing), 1 AMD FSR 3.1 (temporal: anti-aliases and upscales together,
	// replacing the anti-aliasing setting; sharper and steadier), 2 an upscaler plugin's (AMD
	// FSR 4 through AMD's own DLLs, UpscalerPlugin; FSR 3.1 where none is ready)
	int upscaling = 0;
	int upscaler = 1;
	float sharpness = 0.8f;          // FSR's sharpening (and TAA's): 0 soft to 1 sharpest
	float renderScale() const;       // the scene's size by the upscaling, of the window's
	// whether FSR 3.1 renders the scene: as the anti-aliasing, or as the upscaler
	// (or the plugin's in its place)
	bool fsr3() const { return antiAliasing == 3 || (upscaling > 0 && upscaler >= 1); }
	// the window: 0 windowed, 1 borderless fullscreen (the desktop's resolution), 2 fullscreen
	// (the display switched to the desktop's mode); applied at once (window.cpp)
	int displayMode = 0;
	// anisotropic filtering of the terrain's, water's and models' textures: 1 (off) to 16;
	// applied to renderers made after the change (the next map)
	int anisotropy = 16;
	bool vsync = true;               // "vsync" in wkconfig.json, applied on the next frame
	// the frame rate limit: 0 none, else 10 to 1000 frames per second (util/FramePacer.h); with
	// V-sync too the lower of the two counts
	int fpsLimit = 0;
	float staticShadowLight = 0xB4 / 255.0f;
	// static shadow detail: 1 = the original's 4 x 4 points per tile on a 2048² sun shadow map,
	// 2 = 8 x 8 on 4096², 4 = 16 x 16 on 4096² (the map's size takes effect on the next map)
	int shadowResolution = 1;
	float meshAmbient = 97.0f / 255.0f, meshDiffuse = 200.0f / 256.0f;
	// models lit per pixel with the sun's highlight (enhanced renderer on Diligent; the
	// original lights them per vertex, without highlights)
	bool modelLighting = false;
	float modelSpecular = 1.0f;
	// with per-pixel lighting: the strength of the normals derived from the brightness of a
	// texture without a <texture>_normal map (PBR legacy adapter); 0 = flat
	float modelDetailNormals = 2.0f;
	// with per-pixel lighting: the ambient and reflections take the sky box's colours
	bool skyLight = true;
	// global illumination from the sky (enhanced renderers on Diligent): the terrain and the
	// models lit by the sky box's colours as much as they see of the sky (the terrain's and the
	// buildings' horizon around the camera), plus the sun's light bounced off the ground where
	// the sky is hidden; instead of the original's minimum light on slopes away from the sun
	bool skyGI = true;
	// dynamic global illumination (enhanced renderers on Diligent, with skyGI; DiligentGI): the
	// sun's, the moon's, the sky's and the fires' light bounced off the ground, the buildings
	// and (High) the units onto what is around them, in the colour of what it bounced off: a
	// radiosity map of the ground and the roofs seen from above, around the camera. 0 Off (the
	// sky light's plain bounce), 1 Low (the buildings, one bounce), 2 High (the units too, a
	// second bounce, a wider gather), 3 Ultra (High, and the light of the emissive maps comes
	// from the glowing texels themselves: small lights per model where its windows, fires and
	// lamps are, facing as they face, in their colour; instead of the round pool per building)
	int dynamicGI = 0;
	float dynamicGIStrength = 1.0f; // the bounce's strength (0-3)
	// Ultra's lights from the emissive maps (windows, fires, lamps): their strength (0-3), on top
	// of dynamicGIStrength
	float emissiveLightStrength = 1.0f;
	// how far the night's lights reach from the point the camera looks at (100-600 units): the
	// windows', lamps' and torches' light (Ultra's emitter lights, the window pools, the
	// buildings' night lights) at full strength out to 70% of it, faded out at it
	float nightLightDistance = 240.0f;
	// the air's fog (AirFog.h): the haze, the rain's and snow's veil and the fog weather by their
	// extinction through height layers, following the weather, the humidity, the season (wkbai's
	// weather on); off: the original's linear fog, nearer in bad weather, as before
	bool airFog = true;
	// the local fog (the game setting "Kinds of fog": morning fog, sea fog, cloud on the hills)
	// where it lies, banks with their own tops (FogKinds.h, AirFog.h); needs airFog; off: a thin
	// low layer all over the map instead
	bool fogMap = true;
	// dynamic clouds (enhanced renderers on Diligent): 0 the original's (sky_shadow_map.pcx
	// scrolling over the ground), 1 a cloud field drifting with the wind whose shadows follow the
	// sun, 2 with light shafts through the air between the shadows, 3 with the clouds themselves
	// raymarched in the sky (lit through their depth, silver linings towards the sun)
	int dynamicClouds = 3;
	// the volumetric clouds' quality: 0 Low (a quarter of the size, 48 steps), 1 Medium (half,
	// 64), 2 High (the full size, 96), 3 Ultra (the full size, 128, finer light); a quarter more
	// steps from cloudDetail Very high on. The sky and clouds at 1280 x 720, much cloud in view
	// (Radeon RX 6900 XT, 2026-12-30): Low 1.1 ms, High 2.8, Ultra 4.0 (up to 6.5 with the sky
	// filling the view); without cloudReuse High 7.6, Ultra 11.2
	int cloudQuality = 1;
	// the volumetric clouds' detail (their shapes, beside the quality's resolution and steps): 0 Low
	// (the layer's one density, as before 2026-11-09), 1 Medium (the density varying by region
	// within the layer: thick and thin clouds, a deck with denser and thinner parts), 2 High (with
	// finer billows on the tops, the sides bulging with the height, and the cumulonimbus as towers on
	// a flat base under wide anvils), 3 Very high (the billows shading each other, a third octave,
	// a quarter more steps, the ground's light from below), 4 Ultra (with the light scattered many
	// times by the density there); from Medium on the tops are round (no spikes while clouds form)
	int cloudDetail = 1;
	// High and Ultra cloud quality: a quarter of the clouds' pixels marched a frame, the others from the
	// frames before, moved with the camera and the wind (off: every pixel every frame, as before 2026-12-30)
	bool cloudReuse = true;
	// the clouds' weather (enhanced renderers on Diligent): 0 cumulus by the cloud cover below,
	// 1-10 a weather's clouds (clear, cloudy, rain, heavy rain, thunderstorm, fog, snow, blizzard,
	// heatwave, drought); the seasons' weather, when on, sets it itself
	int cloudWeather = 0;
	float cloudCover = 0.45f;        // 0 clear to 1 overcast
	float lightShaftStrength = 1.0f; // the light shafts' brightness
	// ray-traced sun shadows of the buildings, trees and units (enhanced renderers on Diligent,
	// with a GPU that has inline ray tracing): instead of the static shadow map
	bool rtShadows = false;
	// contact shadows (enhanced renderers on Diligent, with the post-processing effects): a short
	// march towards the sun in the depth pre-pass's depth, the small shadows where units' feet,
	// fences and walls meet the ground (with or without the ray-traced shadows)
	bool contactShadows = true;
	// ray-traced reflections of the buildings, trees and units in the water (the same; water Low
	// or better), over the screen-space reflections, which still show the terrain
	bool rtReflections = false;
	// the water's screen-space reflections (water Low or better): the frame behind the water seen
	// along the mirror ray; off, the water mirrors the sky alone (and the ray-traced reflections)
	bool ssReflections = true;
	// the clouds in the water's mirror (the physical sky with its volumetric clouds, water Low or
	// better): the cloud cover where the mirror ray meets the cloud layer, shaped as the clouds
	// drawn in the sky; off, the water mirrors the sky's colours with the clouds' mean grey
	bool cloudReflections = true;
	// the volumetric clouds drawn for a camera above them too, over the land ("cloudsFromAbove"; off:
	// they fade as the camera rises through their layer, and the land below stays clear to play on. The
	// user, 2026-12-26: "Mostly during play you do not want to see them but for screenshots or
	// cinematics it could be important"); a script may hold it for a time (cloudsFromAboveScript:
	// -1 the setting's, 0 off, 1 on)
	bool cloudsFromAbove = false;
	int cloudsFromAboveScript = -1;
	bool cloudsAbove() const { return cloudsFromAboveScript >= 0 ? cloudsFromAboveScript != 0 : cloudsFromAbove; }
	// the low clouds on two levels ("cloudLevels"; the volumetric clouds): flocks of small cumulus lifted
	// over the heaps' bases, as on a fair day. About half a millisecond on Ultra clouds where both are in
	// view; off: one level, as before. The tiers: on from Very high (the user, 2026-12-31: "an additional
	// option that is turned on by default on very high and ultra")
	bool cloudLevels = true;
	// the reflections on buildings and units (models lit per pixel, enhanced renderers on
	// Diligent): 0 Low, the sky and the ground along the reflected view; 1 High, with
	// screen-space reflections (the frame before seen along the mirror ray; needs the
	// post-processing effects' depth pre-pass); 2 Ultra, High and ray-traced rays where the
	// screen has no answer (needs inline ray tracing, else as High)
	int modelReflections = 0;
	// the ground's Fresnel (enhanced terrain renderer on Diligent): its reflection of the sky
	// at grazing angles, as a rough dielectric's (Schlick, F0 0.04) times this; 0 off. The
	// models' per-pixel lighting (modelLighting) has its own Fresnel, PBR packs or not.
	float terrainFresnel = 0.35f;

	// Camera
	float scrollSpeed = 1.0f;        // camera movement: WASD/arrows and the window's edge, multiplier
	float shiftScrollFactor = 3.0f;  // holding Shift (movement and the wheel)
	float wheelSpeed = 1.0f;         // the mouse wheel's camera height (or fixed-camera zoom) step, multiplier
	float mouseLookSensitivity = 0.01f; // radians per pixel, middle mouse button
	float minHeightAboveGround = 3.0f;
	float maxHeight = 1000.0f;

	bool invertMouseWheel = false;
	// the view scrolls while the mouse is at the window's edge (at the scroll speed); off by
	// default: wkbai's camera had none before
	bool edgeScroll = false;
	// The original's two cameras (WKB.exe's "enable_mouse_free_look", off by default): the fixed
	// one keeps its height above the ground and a pitch set by the zoom, the middle mouse button
	// turning it only round; the free one (false) looks anywhere
	bool fixedCamera = false;

	// Sound, 0..1
	float musicVolume = 1.0f, effectsVolume = 1.0f;
	// the ambience (interface/AmbientAudio.cpp: wind, thunder, waterfalls, ...), its own volume;
	// each of its sounds switched on or off in g_settings ("ambienceWind", ...)
	float ambienceVolume = 0.25f;

	bool showFps = false;            // FPS counter in the top-left corner

	void load();  // from g_settings
	// the picture's tuning back to neutral (exposure ... film grain, bloom, light shafts; not the
	// HDR output): Options > Picture's Reset picture
	void resetPicture();
	void save();  // into g_settings and wkconfig.json
	float fovY() const { return fovYDegrees * 3.14159265f / 180.0f; }
};

extern RenderSettings g_renderSettings;
