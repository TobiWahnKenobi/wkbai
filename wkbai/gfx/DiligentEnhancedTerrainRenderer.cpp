// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

// Port of the former D3D11EnhancedTerrainRenderer to Diligent: same shader, same culling of tiles, tiles
// drawn grouped by texture from one vertex buffer of the whole map, then lakes through
// IRenderer. The packed normals/tangents are unpacked in the vertex shader.

#include "AirFog.h"
#include "DiligentEnhancedTerrainRenderer.h"
#include "ShaderCache.h"
#include "../util/LoadingProgress.h"
#include "GpuProfiler.h"
#include <SDL3/SDL_timer.h>
#include "EnhancedTerrainData.h"
#include "renderer_diligent.h"
#include "DiligentClouds.h"
#include "TextureCache.h"
#include "../terrain.h"
#include "../Camera.h"
#include "../util/util.h"
#include "../file.h"
#include "../settings.h"
#include <nlohmann/json.hpp>
#include "bitmap.h"
#include "RenderSettings.h"
#include "../Environment.h"
#include <chrono>
#include <future>
#include "DiligentWaterfalls.h"
#include "DiligentRayShadows.h"
#include "FarTrees.h"
#include "Forest.h"
#include "../MapDataCache.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <map>
#include <memory>
#include <queue>
#include "../Wind.h"
#include "../WindWaves.h"
#include "../Tide.h"
#include "../WaterDesign.h"
#include <tuple>
#include <utility>
#include <vector>

using namespace Diligent;

static const char tshaderCode[] = R"---(
Texture2D inpTexture;
Texture2D normalTexture;
// override packs (docs/engine/terrain-pbr.md in the RE repository): <atlas>_orm (occlusion,
// roughness, metalness), else 1, 0.65, 0; <atlas>_height (the relief for parallax occlusion
// mapping: 1 the surface, 0 TerrainPom.w below), else a 1 x 1 white (no relief)
Texture2D ormTexture;
Texture2D reliefTexture;
// the tile texture's maps: x 1 its normal map is an override pack's (tangent space, +z out:
// x along u, y along v), 0 the shader's own layout (x along u, y up, z along v); y 1 it has a
// height map; z 1 an ORM map (the PBR terms; without, the ground is lit as before)
cbuffer TerrainMaterial
{
	float4 TerrainMat;
};
SamplerState inpSampler;
Texture2D cloudTexture;
SamplerState cloudSampler;
Texture2D<float> shadowTexture;
SamplerComparisonState shadowSampler;
Texture2D<float> blobTexture;
Texture2D flowTexture; // the water's flow per tile (BuildWaterFlow)
Texture2D<float> seaTexture; // per tile: 1 in a sea's open water, 0 elsewhere (lakes; BuildWaterFlow)
Texture2D<float4> rapidsTexture; // per tile: r 0 no sloped river, else 0.1 + 0.9 x its rapids (0 gentle to 1 steep, SlopedRapids); g the designed current (WaterDesign speed/speeds: g x 12.75 m/s, 0 none); b the flood's reach (softened: buildWaterMaps)
// per playable tile... of the renderer's grid (terrain width x height): the wind field's still
// part (WindShelterMap: the factor on the wind's speed / 1.5), for the grass's Field level
Texture2D<float> windShelter;
// per tile corner ((width + 1) x (height + 1)): r 1 where the flood's water is drawn on all four tiles
// round it, else 0 (FloodCover); g the share of the rise the water there takes (FloodRiseScale: none
// at the open sea; VS_Lake); b 1 at the corners of the water's own tiles and banks, 0 elsewhere
// (ShoreMask: the rings round the water fade out by it)
Texture2D<float4> floodCoverTexture;
// per tile corner: the level of the flood a sloped river runs into there (the flooded land's or
// the rising level water's, within 4 tiles, at or under its surface; -1e6 none): VS_Lake raises
// the river up to that flood's risen level, no higher
Texture2D<float4> backwaterTexture;
// per tile corner: how far a sloped river's surface was lowered to the ground there / 8 m
// (Terrain::slopedCut: a stream along a hillside, its corners down the slope), spread one corner
// out over the land round it (BankCut)
Texture2D<float> bankCutTexture;
Texture2D<float> coastTexture; // per tile: the distance to the land in quarter tiles / 255 (BuildCoastDistance; the sea's ice)
Texture2D riverTexture; // the rivers' coordinates, 4 texels per tile (BuildRiverField)
Texture2D<float> riverWidth; // and their half width
// The rivulets over a lake's bed (BuildRivulets), 4 texels per tile: r the distance to the nearest
// one / 4 m (1: none within 4 m), g 1 where the tile corner at the texel block's corner is a lake's
// only (no river, no sea round it: VS_Lake, a dry spell)
Texture2D<float4> rivuletTexture; // (b, a: a sloped stream's course, CourseOutside: b * 16 - 8 m outside it, a over 0.5 near one: 0.5 + its half width / 32 m)
Texture2D<float> lakeLevelTexture; // per tile: a lake's water level (-1e30: none), for the rivulets' end at its water
// per tile corner: how far the water must rise before a flood can reach the flooded land there from
// its river, over the lowest way across the land between (buildWaterMaps; 0 beside the river, 20
// without flooded land)
Texture2D<float> floodReachTexture;
// The water as one level field (WKB_WATER_FIELD, BuildWaterField): per tile corner the level at the
// current rise (x), the flood's share of its water (y, as the quads' Flood), the ground as drawn (z),
// the tide's weight (w)
Texture2D<float4> waterFieldTexture;
Texture2D sceneTexture; // the frame behind the water, for its refraction and reflections (from Low)
Texture2D<float> depthTexture; // its depth, for the reflections' rays
Texture2D rtReflectTexture; // the ray-traced reflections of the flat water (WaterMode.w; DiligentRayShadows)
Texture2D<float> rtWaterSunTexture; // the terrain's shadow on the water's surface, made with them (WaterMode.w 2)
Texture2D skyFront; // the sky box (ShadowEnvironment::skyFaces), reflected from Low
Texture2D skyRight;
Texture2D skyBack;
Texture2D skyLeft;
Texture2D skyTop;

cbuffer TransformBuffer
{
	matrix Transform;
};

cbuffer FogBuffer
{
	float4 FogColor;
	float FogStartDist;
	float FogEndDist;
	float HdrLook;    // RenderSettings::hdrLook: 1 on (LookColour), 0 off
	float HdrContrast; // the HDR look's filmic contrast (LookCurve): 0 none (night) to 1 (day)
	float4 FogCamera; // camera position: the fog grows with the distance to it, as in the original
	float4 Grade; // exposure, brightness, contrast, saturation
	float4 EdgeFog; // playable area width and depth, edge fog start and opaque distance outside it
	float4 LightMasks; // the depth pre-pass's: ray-traced shadows on, ambient occlusion strength, a pixel's size
	float4 FogSun;        // the haze's tint (DiligentSkyRenderer): towards the true sun (unit), its weight (0 off)
	float4 FogSunColour;  // the sun's disc through the air (rgb, the sky's tone), its glow's strength
	float4 FogHorizon[32]; // the sky's colour 2 degrees up, by the bearing (atan2(z, x), 32 steps from 0)
	float4 FogSky[50];     // the live sky for reflections (SkyReflect): 16 bearings at 4, 22, 50 degrees up, the zenith (w: 1 on), the ground below
	float4 FarGround; // Extend map's ground beyond its last ring: its level, the last ring's end outside the playable area, 1 sea, on
	float4 FarLand;   // its land's colour (0-1), the air's length over it (world units)
	float4 FarArea;   // the playable area's width and depth, how far outside it the near ring ends, the far clip
	float4 FarSun;    // the sun's direction (unit)
)---" WKB_AIR_FOG_FIELDS R"---(
};

// The haze's colour along a direction (the distance and edge fog's, the sky's horizon band): at
// dawn and dusk the physical sky's own horizon there, warm and bright towards the low sun,
// dimmer away from it, instead of the haze's one grey all round, dimmed with the night's ambient
// (the sun set in smog, the play test of 2026-11-09); FogColor by day
float3 FogTintDir(float3 d)
{
	if (FogSun.w == 0 || dot(d, d) < 1e-10)
		return FogColor.rgb;
	d = normalize(d);
	// the sky's own horizon along the bearing (its band and the fogged land meet it without a seam)
	float b = frac(atan2(d.z, d.x) / 6.2831853 + 1) * 32;
	uint i0 = (uint)b & 31, i1 = (i0 + 1) & 31; // (unsigned: no sign fix-up, X3556)
	float3 horizon = lerp(FogHorizon[i0].rgb, FogHorizon[i1].rgb, frac(b));
	float3 c = lerp(FogColor.rgb, horizon, FogSun.w);
	// the sun over the haze, cut by the true horizon: it rises out of the fogged sea and land as
	// out of the sky (the band hid it high above the horizon, the play test of 2026-11-09)
	float mu = dot(d, FogSun.xyz);
	if (mu > 0.99 && d.y > -0.004) {
		// (the moon illusion: the disc up to half as wide again near the horizon, as the eye sees it)
		const float ill = lerp(2.25, 1, smoothstep(0, 0.3, FogSun.y));
		float disc = smoothstep(1 - 1.5e-4 * ill, 1 - 4e-5 * ill, mu);
		float glow = pow(saturate(mu), 2500) * 0.38 + pow(saturate(mu), 300) * 0.03; // (a quarter less, the disc half again: the user, play test 18 of 17.9)
		c += FogSunColour.rgb * (disc * 1.5 + glow * FogSunColour.w) * FogSun.w * saturate((d.y + 0.004) / 0.002);
	}
	return c;
}
float3 FogRatioDir(float3 d)
{
	return min(FogTintDir(d) / max(FogColor.rgb, 1e-3), 2.5);
}
float3 FogTint(float3 worldPos)
{
	return FogTintDir(worldPos - FogCamera.xyz);
}

// The live sky along a reflected ray (FogSky, DiligentSkyRenderer): the physical sky as drawn
// (by the clock, the clouds' grey, the night's air), between its rings by the bearing and the
// height; below the horizon into the ground's colour. Only with FogSky[48].w (else the callers
// keep the sky box's light).
float3 SkyRing(int ring, float b)
{
	uint i0 = (uint)b & 15, i1 = (i0 + 1) & 15;
	return lerp(FogSky[ring * 16 + i0].rgb, FogSky[ring * 16 + i1].rgb, frac(b));
}
float3 SkyReflect(float3 d)
{
	d = normalize(d);
	float b = frac(atan2(d.z, d.x) / 6.2831853 + 1) * 16;
	float3 low = SkyRing(0, b);
	if (d.y <= 0.0698) // (4 degrees)
		return lerp(low, FogSky[49].rgb, saturate(-d.y * 3));
	float e = asin(d.y) * 57.29578;
	if (e < 22)
		return lerp(low, SkyRing(1, b), (e - 4) / 18);
	if (e < 50)
		return lerp(SkyRing(1, b), SkyRing(2, b), (e - 22) / 28);
	return lerp(SkyRing(2, b), FogSky[48].rgb, (e - 50) / 40);
}
// Extend map's ground beyond its last ring, out to the true horizon (FarGround): flat at its
// level, the sea or land; drawn by the sky under the horizon (DiligentSkyRenderer), and the last
// ring's outer part goes over into it (PS_Far, PS_FarSea: the same function there), so the land
// and the sea reach the horizon at eye level from any height and the sun stays where it is above
// them (the far rings had ended a few kilometres out: from higher up a band of the sky's colour
// opened under the horizon, the play test of 2026-11-10). rd: the unit ray from the camera, t
// the distance along it. The sea: its deep body under the horizon's colour by Fresnel, the
// sun's glint along the mirror ray; the land: its colour in the sun and the horizon's light.
// Both go into the horizon's colour with the real air's depth over them (FarLand.w: two thirds
// of the way over that length; at the horizon all of it, so they meet the sky without a line).
// Ungraded and unfogged.
// The sun's path on the sea beyond the last ring: the glitter of its wave faces as SunPath's far
// out, where the ripple map resolves none of them, so the wind's whole slope spread (a fresh
// breeze's: the sky has no wind), brighter and wider with the sun low; v towards the eye, l the
// sun. (The ground beyond had had only the mirror's highlight: with the sun low the near water's
// long path ended at the last ring, the user's play test 7 of 17.9, 2026-11-29, item 14.)
float FarSunPath(float3 v, float3 l)
{
	const float s2 = 0.003 + 0.00512 * 5;
	float low = smoothstep(0.25, 0.05, l.y);
	float3 hv = normalize(v + l);
	float c = max(hv.y, 1e-2), c2 = c * c;
	float slopes = exp(-(1 - c2) / (c2 * s2)) / (3.14159 * s2 * c2 * c2);
	float hf = 0.02 + 0.98 * pow(1 - saturate(dot(hv, v)), 5);
	return min(slopes * hf / (4 * max(v.y, 0.06)) * 0.035 * lerp(1, 2, low), lerp(1.6, 2.2, low));
}
// the glint FarGroundColour left in its colour, for its callers to take through their fog as the
// water's (GlintThroughFog: the sun's path seen in the evening haze, as the sun's disc is)
static float3 sFarGroundGlint = float3(0, 0, 0);
float3 FarGroundColour(float3 rd, float t)
{
	float3 hz = FogTintDir(rd);
	float3 l = FarSun.xyz;
	float3 c;
	if (FarGround.z > 0.5) {
		float fresnel = 0.02 + 0.98 * pow(1 - saturate(-rd.y), 5);
		float3 body = float3(0.015, 0.15, 0.26) * (0.6 + 0.4 * saturate(l.y)) * saturate(dot(hz, float3(0.3, 0.59, 0.11)) * 2);
		float3 r = float3(rd.x, -rd.y, rd.z);
		// (the water's glints' light, GlintLight: the sun's from the moment it rises, all of it a few
		// degrees up, in the sun's colour; a third of it had stayed after the sun had set, a column
		// of glare out on the horizon after the near water's had gone, the play test of 2026-11-29)
		float3 tint = FogSunColour.rgb / max(max(FogSunColour.r, FogSunColour.g), max(FogSunColour.b, 1e-3));
		float glint = max(pow(saturate(dot(r, l)), 160) * 0.45, FarSunPath(-rd, l)) * smoothstep(-0.01, 0.05, l.y);
		c = lerp(body, hz, fresnel);
		float3 gt = dot(FogSunColour.rgb, FogSunColour.rgb) > 1e-6 ? tint : 1;
		sFarGroundGlint = gt * glint / (1 + glint * saturate(1 - min(gt.g, gt.b)) * 1.5); // (golden, as GlintColour)
	}
	else {
		c = FarLand.rgb * (hz * 0.45 + saturate(l.y) * 0.55 * saturate(l.y * 6)); // (as dark as the rings' land under ShadeTerrain)
		sFarGroundGlint = 0;
	}
	// (the glint through the air's depth as through the fog: a quarter of it taken)
	float air = 1 - exp(-t / max(FarLand.w, 1));
	sFarGroundGlint *= 1 - 0.25 * air;
	return lerp(c, hz, air) + sFarGroundGlint;
}
// how far into the ground beyond a world position is, 0 to 1: the last ring's outer part, and
// whatever lies near the camera's far clip (cut off there, the rings ended in a line under the
// ground beyond, the sea's darker than its mirror of the sky)
float FarGroundShare(float3 world)
{
	if (FarGround.w == 0)
		return 0;
	float2 outside = max(-world.xz, world.xz - FarArea.xy);
	// (from halfway out: seen at a grazing angle the last tenth of the reach was two or three
	// pixels, a line under the ground beyond)
	// (round: by the distance from the playable area, as the rings end; their square had shown
	// as a quad on the horizon, the play test of 2026-11-13)
	float r = length(max(outside, 0)) / max(FarGround.y, 1);
	float k = smoothstep(0.55, 0.99, r) * smoothstep(0.55, 0.99, r);
	if (FarArea.w > 0)
		k = max(k, smoothstep(0.8, 0.97, distance(world, FogCamera.xyz) / FarArea.w));
	return k;
}


// The depth pre-pass's masks at a pixel (DiligentGfx::FinishLightingPrepass): the ray-traced
// shadows' (on the sun's light; 1 sunlit) and the ambient occlusion (on the ambient light; half
// size, four bilinear taps as the composite took them; 1 open)
Texture2D<float> lightRtMask;
Texture2D<float> lightAoMask;
SamplerState lightMaskSampler;
// How much of the masks applies (0 in Extend map's far rings: they are not in the ray-traced
// scene, and the masks rebuilt from the depth kilometres out shadowed the low sun's land in bands;
// the near ring's last part goes over to none, so near and far meet under the same light, the
// play tests of 2026-11-10)
static float ScreenMasks = 1;
// the far rings' own terrain shadow (VS_Far: the sun against the vertex's horizon; 1 lit)
static float FarShadow = 1;
float RtSunMask(float4 pos)
{
	return (LightMasks.x != 0 && ScreenMasks > 0 ? lerp(1, lightRtMask.Load(int3(pos.xy, 0)), ScreenMasks) : 1) * FarShadow;
}
float AoMask(float4 pos)
{
	if (LightMasks.y <= 0 || ScreenMasks <= 0)
		return 1;
	float2 uv = pos.xy * LightMasks.zw, h = LightMasks.zw * 2;
	float ao = (lightAoMask.SampleLevel(lightMaskSampler, uv + float2(-h.x, -h.y), 0) + lightAoMask.SampleLevel(lightMaskSampler, uv + float2(h.x, -h.y), 0)
		+ lightAoMask.SampleLevel(lightMaskSampler, uv + float2(-h.x, h.y), 0) + lightAoMask.SampleLevel(lightMaskSampler, uv + float2(h.x, h.y), 0)) * 0.25;
	return lerp(1, ao, LightMasks.y * ScreenMasks);
}

// Fog of a world position: the distance fog, or the map-edge fog where that is stronger. The edge
// fog follows the signed distance to the playable area's border (negative inside; the larger of x
// and z, so that it follows the square band of the map's edge): it may start inside the playable
// area and is opaque before the map mesh ends.
)---" WKB_FOG_AMOUNT_HLSL R"---(

// Colour grading of the 3D scene (the settings window's exposure/brightness/contrast/saturation)
// The HDR look (RenderSettings::hdrLook): a filmic curve on the graded colour instead of clipping
// each channel at 1 (a channel over 1 cut off alone lost the colour's hue and saturation). The
// curve runs on the brightest channel and the others are scaled with it (the hue kept), in the
// display's own values (the scene is shaded and authored in them): a power toe under 0.2, a
// straight middle through mid-grey (0.46) with the contrast HdrContrast gives (slope 1.4 in
// bright daylight at the default; 1 at night and under heavy cloud, where the grade stays as it
// was), and from 0.75 an exponential shoulder that reaches white smoothly (1.0 -> 0.96 in full sun).
// (Slope 1.12 was hardly different from the composite's old S-curve, 1.5 began to clip the sand.) Near white the colour
// goes on towards white (the highlights' desaturation, as on film and in the eye). Off: the
// clipping as before. (wkbai's own curve, no outside code.)
float LookCurve(float m, float s)
{
	const float P = 0.46, X0 = 0.2, X1 = 0.75;
	if (m < X0) {
		const float y0 = P + s * (X0 - P);
		return y0 * pow(m / X0, s * X0 / y0);
	}
	if (m < X1)
		return P + s * (m - P);
	const float y1 = P + s * (X1 - P);
	return 1 - (1 - y1) * exp(-(m - X1) * s / (1 - y1));
}
float3 LookColour(float3 c)
{
	if (HdrLook <= 0)
		return saturate(c);
	c = max(c, 0);
	// (the HDR pipeline, HdrLook 2: into the float target as it is, the curve in the composite)
	if (HdrLook > 1.5)
		return c;
	const float m = max(c.r, max(c.g, c.b));
	if (m < 1e-5)
		return 0;
	const float y = LookCurve(m, 1 + 0.4 * HdrContrast);
	const float3 r = c * (y / m);
	const float t = saturate((y - 0.88) / 0.12);
	return lerp(r, y.xxx, t * t * 0.7);
}

float3 GradeColour(float3 c)
{
	c *= Grade.x;
	c = lerp(dot(c, float3(0.299, 0.587, 0.114)).xxx, c, Grade.w);
	return LookColour((c - 0.5) * Grade.z + 0.5 + Grade.y);
}

// Linear lighting (RenderSettings::linearLighting, HdrLook 3), as the models'
// (DiligentEnhancedSceneRenderer): Lin a display value to linear light (gamma 2.2), Unlin back at
// the shader's end; both nothing without it. (The sign kept: the grade's pushes, CastLightOn.)
bool LinearLight()
{
	return HdrLook > 2.5;
}
float3 Lin(float3 c)
{
	return LinearLight() ? sign(c) * pow(abs(c), 2.2) : c;
}
float3 Unlin(float3 c)
{
	return LinearLight() ? sign(c) * pow(abs(c), 1 / 2.2) : c;
}
// The sun's (at night the moon's) strength for the sum in linear light: s as tuned for the sum of
// display values, sky the sky's light there in linear light (Lin). Two lights summed in linear light
// come out darker than their display values added up (the ground at noon 0.67 instead of 0.92), so the
// sun is raised until a surface at the n.l given (at) is as bright as that sum, at most top. The
// shade keeps the sky's light as it is. Without linear lighting s itself.
// What lets only a part of a light through (the clouds, the shadows, how much of the sky a point
// sees, the occlusion) was tuned on display values, and in linear light 0.75 only takes off as much
// as 0.88 did: under a rain's clouds the ground had come out 13 % lighter, the walls' occluded
// sides 13 % at any time of day. So s and sky come here with those shares already taken off, as
// display values; what linear light still shapes is the surface's angle to the sun.
float3 LinearSun(float3 s, float3 sky, float at, float top)
{
	return LinearLight() ? max(Lin(min(s * at + Unlin(sky), top)) - sky, 0) / at : s;
}

// Ultra's cast light from the lamps, fires and windows (DirectWindowLight) under the night's
// grade. CastLightOn: a surface's share of it (its colour times the light, the light with a soft
// shoulder, so a strong lamp rolls off instead of clipping flat yellow where it adds to the sun or
// to another lamp), made up for the grade: half its darkening (the square root of the exposure:
// all of it overexposed the night) and all of its desaturation, the colour pushed out about its
// brightness. The push may go below 0 in a channel (an orange fire's blue): the grade is linear
// and takes it back to what it was; clamped there, a fire at night came out pale, its blue raised
// towards grey (the user's furnace shots). On the surface's colour times the light, not on the
// light alone: the grade desaturates the product. CastLight: the light alone, for the vertex-lit
// models (their colour is multiplied in later).
float3 CastShoulder(float3 c)
{
	return c / (1 + dot(c, float3(0.299, 0.587, 0.114)) * 0.3);
}
float3 Ungraded(float3 c)
{
	c /= sqrt(max(Grade.x, 0.35));
	float lum = dot(c, float3(0.299, 0.587, 0.114));
	return lum + (c - lum) / max(Grade.w, 0.4);
}
float3 CastLightOn(float3 surface, float3 light)
{
	return Ungraded(surface * CastShoulder(light));
}
float3 CastLight(float3 light)
{
	return Ungraded(CastShoulder(light));
}

cbuffer SunBuffer
{
	float3 SunDirection;
	int BumpOn;
	matrix ShadowMatrix; // world -> static shadow map clip space
	float4 CloudParams; // UV offset, UV per world unit, on
	float4 ShadowParams; // on, light left in the shadow, w: the direct light's strength (SunState::directLight; the sky light's paths)
	float4 LakeColour; // water surface: the map's fog colour, half transparent (as in wkbre2 before)
	float4 WaterLayers; // UV offsets of the two texture layers
	float4 WaterRipples; // UV offsets of the two ripple layers
	float4 WaterParams; // 0 plain colour, 1 textured, 2 the Original level; UV per world unit, ripple UV per world unit, refraction on
	float4 BlobParams; // on, 1 / map width, 1 / map depth, map edge in world units
	// from RenderSettings::WATER_LOW: the sky box's colour above (w: on) and at the horizon, for
	// the water's reflection (ShadowEnvironment::skyLight), else the fog colour
	float4 WaterSkyUp;
	float4 WaterSkyHorizon;
	float4 FireLightCount; // x: how many of FireLights are in use
	float4 FireLights[32]; // per light: position and radius, colour
	float4 GrassParams; // grass: on, distance, a steady clock in seconds (the waves', flow's and sway's)
	float4 WaterFlowParams; // on, speed in units per second at full flow; High water: most pieces per tile edge, distance of full detail
	float4 GrassLook; // grass: the share of the blades drawn (density / maximum), height factor; High water: the target's pixels per half NDC height, pixels per piece
	float4 TessParams; // terrain tessellation: on, most pieces per tile edge, distance of full detail, map edge in tiles
	float4 TessGrid;   // the height grid's last indices (width, height)
	// the water's reflections (from Low): steps along the ray (0: none), the projection's z terms
	// (depth = A + B / view z), the ray's longest reach in world units
	float4 ReflectParams;
	float4 WaterMode; // refinement steps of a hit, x; y: Medium (High's look on the flat surface); z: the sky box is bound;
	                  // w: the ray-traced reflections are drawn (RenderSettings::rtReflections)
	float4 WeatherParams; // wkbai's weather (Environment.h): snow cover, wetness, water level change (m), ice; all 0 without
	float4 WeatherParams2; // dryness, the rivers' mud, their clock, their speed factor (0: none, the clock is GrassParams.z)
	float4 WeatherParams3; // the sea's ice: how far out from the coasts, tiles (SeaIceReach; 0: none); the snow's and the ice's quality (0 Low, 1 Medium, 2 High); the glints' light (GlintLight)
	float4 WeatherParams4; // the glints' colour (the sun's by its height, warm low down; the moon's cool), at most 1; w: set
	// the lobby's wind (Wind.h): the way it blows (xy), its strength now (z, 0..1 of a gale; 0
	// without it: the grass as before), how far the air has moved along it (w, m, wrapped)
	float4 WindParams;
	// the grass in the wind (RenderSettings::grassWind): x 0 off, 1 waves, 2 field; y the gusts'
	// clock (s, wrapped); the wet look in rain (RenderSettings::wetSurfaces): z the wetness (0:
	// off), w High's puddles: 1 + the rain falling now (0: none)
	float4 WindParams2;
	// the holes artillery broke in the ice (Terrain::iceHoles, ServerEnvironment::iceStruck): x how
	// many of IceHoles are in use (the nearest the camera); each x, z (playable world), the open
	// radius, the widest it was (the new ice thinner out to there)
	float4 IceHoleInfo;
	float4 IceHoles[32];
	// the ground's parallax occlusion mapping (RenderSettings::pomTerrain): the view ray's most
	// steps (0: off) and fewest (seen from straight above), the sun ray's steps (0: no relief
	// shadows), how deep a height map's 0 lies (world units)
	float4 TerrainPom;
	// the light on white water (WhiteWaterLight, the falls' too: their whites match the rapids'); w 1
	float4 WhiteWater;
};

Texture2D<float> heightTexture; // the terrain's vertex heights, (width + 1) x (height + 1)
Texture2D<float> cornerCutTexture; // the same grid: Terrain::cornerCutVertex (0 everywhere on originals)
Texture2D nearColourTexture; // Extend map: the copy's vertices' material colours, smoothed (FarTerrain::nearColour; else 1 x 1)
// Extend map's far land pictures (FarDetailPictures: grass, forest, sand, rock, snow, full mips;
// else 1 x 1 x 1), shown with FarSun.w (RenderSettings::farLandTextures)
Texture2DArray farDetailTexture;
// The far land's ground pictures over its colour (FarSun.w; 1: none): the pictures of the kinds
// of ground whose colour is nearest the vertex colour (the far vertices know only the colour their
// grounds mixed to), each over its own mean, so the colour stays as it is and only the picture's
// light and dark show; a picture a tile wide (as the map's) near, one over 8 tiles farther out, at
// the mips the screen asks for, until the coarse one's last level, the mean alone, is left (the
// user's wish of 2026-11-29: the far land into ever coarser mips rather than no texture at all)
float3 FarDetail(float3 pos, float3 colour)
{
	if (FarSun.w == 0)
		return 1;
	uint w, h, n, levels;
	farDetailTexture.GetDimensions(0, w, h, n, levels);
	if (n < 5 || w < 2)
		return 1;
	// two scales: a picture a tile wide (as the map's) near, one over 8 tiles farther out (from 250
	// units over 1,500), each at the mip the screen asks for: ever coarser into the distance, the
	// coarse one's last levels going over into the plain colour
	float2 uv = pos.xz / 5, uvB = pos.xz / 40;
	float lod = farDetailTexture.CalculateLevelOfDetail(cloudSampler, uv);
	float lodB = farDetailTexture.CalculateLevelOfDetail(cloudSampler, uvB);
	float m = saturate((distance(pos, FogCamera.xyz) - 250) / 1500);
	float none = saturate(lodB - (levels - 3)) * m;
	if (none >= 1)
		return 1;
	float3 means[5];
	float dd[5], nearest = 1e9;
	[unroll] for (int i = 0; i < 5; i++) {
		means[i] = farDetailTexture.SampleLevel(cloudSampler, float3(0.5, 0.5, i), levels - 1).rgb;
		// (as the far vertices' colours are made: more saturated and a little darker than the mean)
		float lum = dot(means[i], float3(0.299, 0.587, 0.114));
		float3 d = colour - saturate((lum + (means[i] - lum) * 1.35) * 0.86);
		dd[i] = dot(d, d);
		nearest = min(nearest, dd[i]);
	}
	// (the nearest kind always, the others as near as they are: a colour between two shows both)
	float3 sum = 0;
	float wsum = 0;
	[unroll] for (int j = 0; j < 5; j++) {
		float wj = exp(-(dd[j] - nearest) * 150);
		if (wj < 0.05)
			continue;
		float3 near = farDetailTexture.SampleLevel(cloudSampler, float3(uv, j), lod).rgb;
		float3 coarse = m > 0 ? farDetailTexture.SampleLevel(cloudSampler, float3(uvB, j), lodB).rgb : near;
		sum += wj * lerp(near, coarse, m) / max(means[j], 0.02);
		wsum += wj;
	}
	return lerp(sum / wsum, 1, none);
}
// the copy's vertices' horizons over the land 8 tiles out and farther (FarTerrain::nearHorizon: directions 0-3, 4-7; else 1 x 1 of 255: none)
Texture2D nearHorizonA;
Texture2D nearHorizonB;
float SunOverHorizon(float b0, float b1, float t)
{
	float horizon = lerp(b0, b1, t) / 254.0 * 1.5707963;
	float sun = asin(clamp(FarSun.y, -1, 1));
	return smoothstep(horizon - 0.035, horizon + 0.035, sun);
}
void SunCompass(out uint i0, out uint i1, out float t)
{
	float a = atan2(FarSun.z, FarSun.x) / 0.78539816; // 0 along +x, a step per 45 degrees
	a = a < 0 ? a + 8 : a;
	i0 = (uint)floor(a) & 7;
	i1 = (i0 + 1) & 7;
	t = frac(a);
}
float FarSunLight(uint h0, uint h1)
{
	if (h0 == 0xffffffffu && h1 == 0xffffffffu)
		return 1;
	uint i0, i1;
	float t;
	SunCompass(i0, i1, t);
	uint b0 = ((i0 < 4 ? h0 : h1) >> ((i0 & 3) * 8)) & 255, b1 = ((i1 < 4 ? h0 : h1) >> ((i1 & 3) * 8)) & 255;
	return SunOverHorizon((float)b0, (float)b1, t);
}
// the same over the copy (the map, the near ring): its vertices' horizons, interpolated
float NearFarShadow(float3 world)
{
	float2 g = world.xz / 5 + TessParams.w;
	float2 uv = (g + 0.5) / (TessGrid.xy + 1);
	float4 a = nearHorizonA.SampleLevel(inpSampler, uv, 0) * 255, b = nearHorizonB.SampleLevel(inpSampler, uv, 0) * 255;
	if (a.x > 254.5)
		return 1; // (none worked out)
	uint i0, i1;
	float t;
	SunCompass(i0, i1, t);
	float h[8] = { a.x, a.y, a.z, a.w, b.x, b.y, b.z, b.w };
	return SunOverHorizon(h[i0], h[i1], t);
}

// The tessellated terrain's surface: a Catmull-Rom spline through the vertex heights in both
// directions (exact at the vertices); Terrain::getSmoothHeight is the same on the CPU
float GridHeight(int2 g)
{
	return heightTexture.Load(int3(clamp(g, int2(0, 0), (int2)TessGrid.xy), 0));
}

float CatmullRom(float a, float b, float c, float d, float t)
{
	// kept between its two middle points: at a sheer drop (a cliff's edge) the spline overshot, a
	// ridge of bumps along every cliff top and a trench at its foot (the user's play test, step 17.9);
	// Terrain::getSmoothHeight clamps the same
	const float s = 0.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t * t * t);
	return clamp(s, min(b, c), max(b, c));
}

// wkbai's own maps (Terrain::adaptiveDiagonals; else all 0): how much the surface keeps to the
// tiles' flat triangles, bilinear over the vertices' weights (Terrain::cornerCutWeight)
float CornerCutAt(float2 g)
{
	g = clamp(g, float2(0, 0), TessGrid.xy);
	int2 i = min((int2)floor(g), (int2)TessGrid.xy - 1);
	float2 f = g - i;
	float a = cornerCutTexture.Load(int3(i, 0)), b = cornerCutTexture.Load(int3(i + int2(1, 0), 0));
	float c = cornerCutTexture.Load(int3(i + int2(0, 1), 0)), d = cornerCutTexture.Load(int3(i + int2(1, 1), 0));
	return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
}

// the tile's flat triangle under a point of the grid, cut as the tile is drawn (Terrain::tileCut02)
float FlatHeight(float2 g)
{
	int2 t = clamp((int2)floor(g), int2(0, 0), (int2)TessGrid.xy - 1);
	float2 f = saturate(g - t);
	float a = GridHeight(t), b = GridHeight(t + int2(1, 0)), c = GridHeight(t + int2(1, 1)), d = GridHeight(t + int2(0, 1));
	if (abs(a - c) + 0.05 < abs(b - d))
		return f.x >= f.y ? a + (b - a) * f.x + (c - b) * f.y : a + (d - a) * f.y + (c - d) * f.x;
	return f.x + f.y <= 1 ? a + (b - a) * f.x + (d - a) * f.y : c + (d - c) * (1 - f.x) + (b - c) * (1 - f.y);
}

float SmoothHeight(float2 xz)
{
	float2 g = xz / 5 + TessParams.w;
	int2 i = (int2)floor(g);
	float2 f = g - i;
	float row[4];
	[unroll] for (int k = -1; k <= 2; k++)
		row[k + 1] = CatmullRom(GridHeight(i + int2(-1, k)), GridHeight(i + int2(0, k)), GridHeight(i + int2(1, k)), GridHeight(i + int2(2, k)), f.x);
	float s = CatmullRom(row[0], row[1], row[2], row[3], f.y);
	// a diagonal cliff: the spline would round it into a staircase along the grid's lines
	float w = CornerCutAt(g);
	if (w > 0)
		s += (FlatHeight(g) - s) * w;
	return s;
}

// The terrain's tiles as plain quads (bilinear between their corners): where tessellation is off
// or far, the ground is drawn so, up to metres over the spline (SmoothHeight) on a steep bank;
// FloodShore fades the flood out before that ground cuts it, not before the spline's
float TileHeight(float2 xz)
{
	const float2 g = xz / 5 + TessParams.w;
	const int2 i = (int2)floor(g);
	const float2 f = g - i;
	return lerp(lerp(GridHeight(i), GridHeight(i + int2(1, 0)), f.x), lerp(GridHeight(i + int2(0, 1)), GridHeight(i + int2(1, 1)), f.x), f.y);
}

// The terrain's heights blurred over three tiles (a 3 x 3 mean of the corners round each corner,
// bilinear between them): the original maps' heights come in steps of 0.3 m, terraces along the
// tiles' sides that every contour of the surface follows, and the rising flood's edge with them,
// staircases (the user's flood play test of 17.9, 2026-12-03: "NO staircases"); FloodShore
float BlurHeight(float2 xz)
{
	const float2 g = xz / 5 + TessParams.w;
	const int2 i = (int2)floor(g);
	const float2 f = g - i;
	float h[4][4];
	[unroll] for (int k = 0; k < 4; k++)
		[unroll] for (int l = 0; l < 4; l++)
			h[k][l] = GridHeight(i + int2(l - 1, k - 1));
	float box[2][2];
	[unroll] for (int b = 0; b < 2; b++)
		[unroll] for (int a = 0; a < 2; a++) {
			float s = 0;
			[unroll] for (int k2 = 0; k2 < 3; k2++)
				[unroll] for (int l2 = 0; l2 < 3; l2++)
					s += h[b + k2][a + l2];
			box[b][a] = s / 9;
		}
	return lerp(lerp(box[0][0], box[0][1], f.x), lerp(box[1][0], box[1][1], f.x), f.y);
}

// The frame's fire lights (ShadowEnvironment::fireLights): each a warm point light that fades
// out over its radius, half wrapped around the surface so that fires also light the ground
// beside them
float3 FireLight(float3 pos, float3 n)
{
	float3 sum = float3(0, 0, 0);
	for (int i = 0; i < (int)FireLightCount.x; i++) {
		float4 at = FireLights[2 * i];
		float3 d = at.xyz - pos;
		float dist = length(d);
		float fade = saturate(1 - dist / at.w);
		float wrap = saturate(dot(n, d / max(dist, 1e-3))) * 0.7 + 0.3;
		sum += FireLights[2 * i + 1].rgb * (fade * fade * wrap);
	}
	return sum;
}

// wkbai's weather on the ground (WeatherParams; nothing when all 0): snow lying on the flatter
// ground in patches that close up as it deepens, wet ground darker and a little glossier-blue
float WeatherNoise(float2 p)
{
	float2 i = floor(p), f = frac(p);
	float2 u = f * f * (3 - 2 * f);
	float a = frac(sin(dot(i, float2(127.1, 311.7))) * 43758.5);
	float b = frac(sin(dot(i + float2(1, 0), float2(127.1, 311.7))) * 43758.5);
	float c = frac(sin(dot(i + float2(0, 1), float2(127.1, 311.7))) * 43758.5);
	float d = frac(sin(dot(i + float2(1, 1), float2(127.1, 311.7))) * 43758.5);
	return lerp(lerp(a, b, u.x), lerp(c, d, u.x), u.y);
}

// the snow's patches (Medium and High): three sizes, each fading to its mean where it is smaller
// than a pixel (about a thousandth of the distance), so the snow neither shimmers nor changes its
// cover from the map out over the near ring to the far land
float SnowPatches(float3 pos)
{
	float px = distance(pos, FogCamera.xyz) * 0.0012;
	float fine = lerp(WeatherNoise(pos.xz * 0.43), 0.5, saturate(px * 0.43 * 1.5));
	float mid = lerp(WeatherNoise(pos.xz * 0.11), 0.5, saturate(px * 0.11 * 1.5));
	float broad = lerp(WeatherNoise(pos.xz * 0.023 + 3.7), 0.5, saturate(px * 0.023 * 1.5));
	return broad * 0.35 + mid * 0.4 + fine * 0.25;
}
float TideAtCorner(float3 pos, int reach);
float TideOn();
// how deep the water stands over a point (the water field's level, BuildWaterField, and the tide
// now; below 0: dry)
// whether the water's level falls over a cliff within a tile (its corners' levels, a b along x, c d
// the next row): 6 m and more along one of its sides, as the falls count it (SLOPED_STEP_DROP)
bool CliffTile(float a, float b, float c, float d)
{
	return max(max(abs(a - b), abs(c - d)), max(abs(a - c), abs(b - d))) > 6;
}
// the slope of the water field's level at a point (its bilinear between the corners; 0 without one,
// and on a cliff tile's upper water, flat at its top corner's level, DS_Lake)
float FieldSlope(float3 world)
{
	const float2 xz = world.xz;
	uint fw, fh;
	waterFieldTexture.GetDimensions(fw, fh);
	if (fw < 2 || fh < 2)
		return 0;
	const float2 g = xz / 5 + TessParams.w;
	const int2 i = clamp((int2)floor(g), 0, int2(fw, fh) - 2);
	const float2 t = saturate(g - i);
	const float a = waterFieldTexture.Load(int3(i, 0)).x, b = waterFieldTexture.Load(int3(i + int2(1, 0), 0)).x;
	const float c = waterFieldTexture.Load(int3(i + int2(0, 1), 0)).x, d = waterFieldTexture.Load(int3(i + int2(1, 1), 0)).x;
	// (the shelf out by its end, before the ground falls 1.5 m under it and the surface drops down the
	// face, DS_Lake: its end had stood on the lip as an upright dark slab behind the fall's sheet)
	const float top = max(max(a, b), max(c, d));
	if (CliffTile(a, b, c, d) && world.y > top - 0.2)
		return 2 * smoothstep(0.6, 1.2, top - SmoothHeight(xz));
	return length(float2(lerp(b - a, d - c, t.y), lerp(c - a, d - b, t.x))) / 5;
}
float FieldWaterOver(float3 pos)
{
	uint fw, fh;
	waterFieldTexture.GetDimensions(fw, fh);
	if (fw < 2 || fh < 2)
		return -1;
	const float2 g = pos.xz / 5 + TessParams.w;
	const int2 i = clamp((int2)floor(g), 0, int2(fw, fh) - 2);
	const float2 t = saturate(g - i);
	const float4 fa = waterFieldTexture.Load(int3(i, 0)), fb = waterFieldTexture.Load(int3(i + int2(1, 0), 0));
	const float4 fc = waterFieldTexture.Load(int3(i + int2(0, 1), 0)), fd = waterFieldTexture.Load(int3(i + int2(1, 1), 0));
	float a = fa.x, b = fb.x, c = fc.x, d = fd.x;
	const float still = lerp(lerp(a, b, t.x), lerp(c, d, t.x), t.y) - pos.y;
	// (with the tide as it stands now, as VS_Lake draws the water: at the field's still level, a
	// falling tide's uncovered beach had kept no snow, a bare band metres wide along the coast, the
	// user's play test 18 of 17.9, 2026-12-16, W10; the tide moves a sea's level 1.5 m at most)
	if (TideOn() > 0 && abs(still) < 4 && max(max(fa.w, fb.w), max(fc.w, fd.w)) > 0) {
		const float2 o = (i - TessParams.w) * 5;
		a += fa.w * TideAtCorner(float3(o.x, a, o.y), 1);
		b += fb.w * TideAtCorner(float3(o.x + 5, b, o.y), 1);
		c += fc.w * TideAtCorner(float3(o.x, c, o.y + 5), 1);
		d += fd.w * TideAtCorner(float3(o.x + 5, d, o.y + 5), 1);
		return lerp(lerp(a, b, t.x), lerp(c, d, t.x), t.y) - pos.y;
	}
	return still;
}
float SnowShare(float3 pos, float3 n)
{
	if (WeatherParams.x <= 0)
		return 0;
	// (none under the water: the snow on a river's bed had shone through the clear shallows, the
	// dark water's edge following the bed's depth, in the tiles' steps where a channel is cut, the
	// user's play test 18 of 17.9, 2026-12-15: "Frozen coast is bad as well")
	// (but under frozen water, yes, by the freeze's strength: the ice fades out over its last 0.3 m,
	// IceEdge, and the bare bed under it had drawn a tan rim round every frozen lake and stream, and
	// where the field's tiles cut it, a stepped line, W11 of the same play test)
	if (FieldWaterOver(pos) > 0.02 && WeatherParams.w < 0.5)
		return 0;
	if (WeatherParams3.y < 0.5) {
		// Low: the first look
		float patches = WeatherNoise(pos.xz * 0.11) * 0.6 + WeatherNoise(pos.xz * 0.43) * 0.4;
		float flat = saturate((n.y - 0.55) * 3);
		return saturate((WeatherParams.x * 1.5 - patches) * 4) * flat;
	}
	// Medium, High: softer edges, a thin cover on steeper slopes too (none on the steepest)
	float flat = saturate((n.y - 0.42) * 2.6);
	return saturate((WeatherParams.x * 1.6 - SnowPatches(pos)) * 3) * flat;
}
// the snow's colour: Low one white; Medium and High a little bluer where it lies thin and in
// broad drifts, so the white fields are not flat
float3 SnowColour(float3 pos, float share)
{
	if (WeatherParams3.y < 0.5)
		return float3(1.30, 1.33, 1.40);
	// (a little less bright than Low's, so the sun's sheen and glints show on it: a white at its
	// brightest left them nothing to add, the play test of 2026-11-13)
	float drift = WeatherNoise(pos.xz * 0.05 + 11.3);
	return lerp(float3(1.00, 1.06, 1.18), float3(1.15, 1.17, 1.21), saturate(share * 0.7 + drift * 0.5));
}

// how strong the light that glints is: the sun's by day, the moon's at night, as much as it is lit
// and up (a new moon: none, a full moon high: all); 1 without the weather
float GlintLight() { return WeatherParams3.w; }
float3 GlintTint() { return WeatherParams4.w > 0 ? WeatherParams4.rgb : float3(1, 1, 1); }
// A glint in the sun's colour: the warmer the sun, the more its brightness is held under the
// tone map's white, so a low sun's path stays golden (at full strength the green and blue had
// clipped to white, a white and blue column under an orange sun, the user's play test 8 of
// 17.9, 2026-11-30: "Glint ... does not correlate to sun color"); a white sun's unchanged
float3 GlintColour(float glint)
{
	float3 t = GlintTint();
	float warm = saturate(1 - min(t.g, t.b));
	return t * glint / (1 + glint * warm * 1.5);
}

// White water in the falls' light (WhiteWater: the sky's and the sun's or the moon's, about 1 by
// day): all foam, the rapids', the shores' and the sea's. Unlit, the rapids had stayed one white,
// grey at night and cold at dusk, beside a fall lit pink by the low sun, the user's play test 18
// of 17.9, 2026-12-13: "Both should depend on sun AND moon and tint themselves realistically";
// and the shores' foam had glowed at new moon, "Shore waves at new moon are overly bright"
// How many of the sea's crests break, 0 (none, up to a gentle breeze) to 1 (a storm's), by the wind
// in m/s: slowly at first, then ever more, as the share of a real sea that is white grows; more by
// the shores (near 0..1), where the waves steepen on the rising bed and break in less wind (the user,
// 2026-12-22: "more crests near shores and less on the open ocean. Less still when calmer, more
// when more stormy sea")
float WhitecapsBy(float windU, float near)
{
	const float open = pow(saturate((windU - 4) / 17), 1.4);
	return saturate(open * lerp(0.8, 1.2, near) + near * 0.22 * smoothstep(3, 8, windU));
}
// thick foam: up to so many times as bright, never over white (at night, where the light on white
// water is near 1 and the frame's grade darkens it, it stays as it is: no glow)
float3 ThickFoam(float3 c, float times) { return c * clamp(1.05 / max(max(c.r, max(c.g, c.b)), 1e-3), 1, times); }
float3 WhiteWaterLit(float share) { return lerp(float3(1, 1, 1), WhiteWater.w > 0 ? WhiteWater.rgb : float3(1, 1, 1), saturate(share)); }

// the rivers' current (wkbai's floods): how much faster, and the clock that runs with it
float FloodFlow() { return WeatherParams2.w > 0 ? WeatherParams2.w : 1; }
float FlowClock() { return WeatherParams2.w > 0 ? WeatherParams2.z : GrassParams.z; }

// a flood's mud in the water: greenish brown on the rivers and lakes, never on the sea (fresh 0..1:
// FreshShare, smooth where a river runs into the sea, so there is no edge; the sea had turned
// brown with the rivers, the play test of 2026-11-12)
float3 MuddyWater(float3 c, float fresh)
{
	float m = WeatherParams2.y * fresh;
	float lum = dot(c, float3(0.299, 0.587, 0.114));
	return lerp(c, float3(0.40, 0.37, 0.22) * (0.55 + lum * 1.1), m);
}

float3 WeatherGround(float3 albedo, float3 pos, float3 n)
{
	// summer, heatwave, drought: green grass and ground dried towards straw (the greener, the more)
	if (WeatherParams2.x > 0) {
		float green = saturate((albedo.g - max(albedo.r, albedo.b)) * 7 + 0.15) * saturate(albedo.g * 4);
		float lum = dot(albedo, float3(0.299, 0.587, 0.114));
		// (burnt: a saturated straw yellow on the bright texels, a warm brown on the dark ones, in
		// patches some 30 m across; the one straw tone at the grass's brightness had come out a
		// greyish olive, red no higher than green, "rather undersaturated instead of burned
		// brownish/yellowish grass", the user's play test 18 of 17.9, 2026-12-11)
		const float patch = 0.5 + 0.25 * sin(pos.x * 0.21 + 1.7 * sin(pos.z * 0.17)) + 0.25 * sin(pos.z * 0.23 + 1.3 * sin(pos.x * 0.13));
		const float tone = saturate(lum * 4.5 - 0.35 + (patch - 0.5) * 0.6);
		float3 straw = lerp(float3(1.4, 0.86, 0.36), float3(1.58, 1.14, 0.3), tone) * lum * (1.05 + 0.1 * WeatherParams2.x);
		// (the grass's greens all of it: a blade's olive had counted half green, and stayed olive)
		albedo = lerp(albedo, straw, WeatherParams2.x * saturate(green * 1.7));
	}
	if (WeatherParams.y > 0)
		albedo *= lerp(float3(1, 1, 1), float3(0.62, 0.64, 0.70), WeatherParams.y * (1 - SnowShare(pos, n)));
	float s = SnowShare(pos, n);
	return lerp(albedo, SnowColour(pos, s), s);
}

// The water design's sea regions (WaterDesign::seas, BuildWaveRegions) and the sea state the
// wind makes (WindWaves.h, WaveField): per region the way each of the two wind seas runs (x, z)
// and the design's height (z), each sea's height and length scale on the original's waves, the
// lakes'; and the tide (Tide.h): each region's level now (m below the map's water), its rate
// (m a game second: above 0 the flood)
cbuffer WaveBuffer
{
	float4 WaveRegions[8];   // slot 0's way (x, z), the design's height, -
	float4 WaveRegionsB[8];  // the second wind sea's way (x, z)
	float4 WaveGain[8];      // per region: the first sea's height (1: the original's) and length scale, the second's
	float4 LakeGain;         // the lakes' the same
	float4 TideLevel[2];     // the regions' levels now
	float4 TideRate[2];      // their rates
	float4 TideParams;       // on; the wet sand left above the water as it falls (m); the largest spring range on the map (m); -
};
Texture2D waveRegions0; // regions 1-4
Texture2D waveRegions1; // regions 5-8
// the tide's map (Tide.h, TideMap) per tile: the share of its region's range (0: no tide), the
// high water's level (also on the land beside the tidal water; below -1e29: none)
Texture2D<float2> tideTexture;

// the regions' shares at a point: per texel fetches, bilinear between tiles (the domain shader
// has no sampler)
void RegionsAtTexel(float2 xz, out float4 r0, out float4 r1)
{
	float2 g = xz / 5 + TessParams.w - 0.5;
	int2 i = (int2)floor(g);
	float2 f = g - i;
	int2 last = (int2)TessGrid.xy - 1;
	int3 p00 = int3(clamp(i, 0, last), 0), p10 = int3(clamp(i + int2(1, 0), 0, last), 0);
	int3 p01 = int3(clamp(i + int2(0, 1), 0, last), 0), p11 = int3(clamp(i + int2(1, 1), 0, last), 0);
	r0 = lerp(lerp(waveRegions0.Load(p00), waveRegions0.Load(p10), f.x), lerp(waveRegions0.Load(p01), waveRegions0.Load(p11), f.x), f.y);
	r1 = lerp(lerp(waveRegions1.Load(p00), waveRegions1.Load(p10), f.x), lerp(waveRegions1.Load(p01), waveRegions1.Load(p11), f.x), f.y);
}
// the tide's map at a point, bilinear (the high water's level from the nearest tiles that have one;
// TideMapCover: their share of the four, 0 a tile out from the last, for a fade)
static float TideMapCover = 0;
static float TideMapMost = 0; // (and the largest factor of the four)
float2 TideMapAt(float2 xz)
{
	float2 g = xz / 5 + TessParams.w - 0.5;
	int2 i = (int2)floor(g);
	float2 f = g - i;
	int2 last = (int2)TessGrid.xy - 1;
	float2 a = tideTexture.Load(int3(clamp(i, 0, last), 0)), b = tideTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0));
	float2 c = tideTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)), d = tideTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0));
	float factor = lerp(lerp(a.x, b.x, f.x), lerp(c.x, d.x, f.x), f.y);
	TideMapMost = max(max(a.x, b.x), max(c.x, d.x));
	// (none beyond the playable map: fading out over 150 units outside it, so the water out there
	// stays at the map's level and meets the far sea, drawn at it, without a step, and Extend
	// map's sea floor, often only a metre or two deep, never falls dry: a rectangular sand bank
	// had shown round the map at low water, the play test of 2026-11-28)
	if (FarArea.x > 0) {
		float2 outside = max(-xz, xz - FarArea.xy);
		factor *= 1 - smoothstep(0, 150, max(max(outside.x, outside.y), 0));
		TideMapMost *= 1 - smoothstep(0, 150, max(max(outside.x, outside.y), 0));
	}
	float4 hw = float4(a.y, b.y, c.y, d.y);
	float4 has = step(-1e29, hw);
	float4 wt = has * float4((1 - f.x) * (1 - f.y), f.x * (1 - f.y), (1 - f.x) * f.y, f.x * f.y);
	float total = dot(wt, 1);
	TideMapCover = total;
	return float2(factor, total > 1e-4 ? dot(wt, hw) / total : -1e30);
}
// the regions' level (or rate) by their shares (the first takes what the others leave)
float RegionValue(float4 r0, float4 r1, float4 v0, float4 v1)
{
	float rest = saturate(1 - dot(r0, 1) - dot(r1, 1));
	return dot(r0, v0) + dot(r1, v1) + rest * v0.x;
}
// how far the tide has lowered the water at a point now (m, 0 .. -3; 0 without the tides)
float TideAt(float2 xz)
{
	if (TideParams.x <= 0)
		return 0;
	float4 r0, r1;
	RegionsAtTexel(xz, r0, r1);
	return TideMapAt(xz).x * RegionValue(r0, r1, TideLevel[0], TideLevel[1]);
}

// The tide at a corner of the water's quads: by the largest share of the tiles round it (reach 1:
// the four it touches; 2: the sixteen out to a tile beyond, for a ring round the water). Bilinear
// between the tiles' centres, a corner of the sea beside land had taken half its tide or less, and
// a ring's corners on the land none: at low water they had stayed up at the high water's mark, a
// strip of water along the cliffs and a notch in the sea where a fall lands, the user's play test 17
// of 17.9, 2026-12-08, drought: "the water surface stops in a straight-sided notch")
// (only the tiles whose high water lies at the corner's own level: a river's lip over a sea fall
// keeps its level whatever the sea at the foot of the cliff does)
float TideOn() { return TideParams.x; }
float TideAtCorner(float3 pos, int reach)
{
	if (TideParams.x <= 0)
		return 0;
	const float2 xz = pos.xz;
	const int2 v = (int2)round(xz / 5 + TessParams.w);
	const int2 last = (int2)TessGrid.xy - 1;
	float most = 0;
	for (int dz = -reach; dz < reach; dz++)
		for (int dx = -reach; dx < reach; dx++)
		{
			const float2 t = tideTexture.Load(int3(clamp(v + int2(dx, dz), 0, last), 0));
			if (abs(t.y - pos.y) < 0.6)
				most = max(most, t.x);
		}
	if (FarArea.x > 0) {
		float2 outside = max(-xz, xz - FarArea.xy);
		most *= 1 - smoothstep(0, 150, max(max(outside.x, outside.y), 0));
	}
	float4 r0, r1;
	RegionsAtTexel(xz, r0, r1);
	return most * RegionValue(r0, r1, TideLevel[0], TideLevel[1]);
}

// the water's level up (flood) or down (drought), and its ice; and the tide (TideAt)
float3 WaterLevelPos(float3 pos)
{
	return pos + float3(0, WeatherParams.z + TideAt(pos.xz), 0);
}

// The sea's ice edge (Environment.cpp's SeaIceEdge, the same hash and noise, so the drawn ice is
// where the boats are held): how far it wanders in or out at a world position, tiles
uint IceHash(int2 p)
{
	uint h = (uint)p.x * 73856093u ^ (uint)p.y * 19349663u;
	h ^= h >> 13;
	h *= 0x5bd1e995u;
	h ^= h >> 15;
	return h;
}
float IceValue(float2 p)
{
	float2 fl = floor(p);
	int2 i = (int2)fl;
	float2 t = p - fl;
	t = t * t * (3 - 2 * t);
	float a = IceHash(i) / 4294967295.0, b = IceHash(i + int2(1, 0)) / 4294967295.0;
	float c = IceHash(i + int2(0, 1)) / 4294967295.0, d = IceHash(i + int2(1, 1)) / 4294967295.0;
	return lerp(lerp(a, b, t.x), lerp(c, d, t.x), t.y);
}
// The sun on the snow (Medium and High): a broad sheen, brighter looking towards the sun and
// along its mirror direction, a little darker looking away from it (snow scatters forwards); High
// also glints, the sun caught by single crystals: a facet per cell of a twentieth of a unit (the
// cells grow with the distance in steps of two, never under about half a pixel, and stay put as
// the camera moves), one in five, turned only a little from the snow's slope, so the glints
// gather where the sun's mirror lies (turned anyhow, they had lit up the same everywhere, the
// play test of 2026-11-13). Light added (or taken) on the lit ground, times the sun's light there.
float SnowGlint(float3 pos, float3 n)
{
	if (WeatherParams3.y < 0.5 || WeatherParams.x <= 0)
		return 0;
	float s = SnowShare(pos, n);
	if (s <= 0.05)
		return 0;
	float3 l = normalize(SunDirection);
	float3 v = normalize(FogCamera.xyz - pos);
	float up = saturate(l.y * 20 + 0.2) * GlintLight(); // (from the horizon up: GlintLight fades the sun in)
	float3 r = reflect(-v, n);
	float sheen = (pow(saturate(dot(r, l)), 6) * 0.22 + pow(saturate(dot(-v, l)), 4) * 0.12 - 0.06) * s;
	if (WeatherParams3.y < 1.5)
		return sheen * up;
	float dist = distance(pos, FogCamera.xyz);
	float size = 0.05 * exp2(ceil(log2(max(dist * 0.0006 / 0.05, 1))));
	uint h = IceHash((int2)floor(pos.xz / size));
	float glint = 0;
	if ((h >> 24) >= 204) {
		float3 facet = normalize(n + (float3(h & 255, (h >> 8) & 255, (h >> 16) & 255) / 255.0 - 0.5) * 0.6);
		glint = pow(saturate(dot(facet, normalize(v + l))), 120) * 4 * saturate(1 - dist / 900);
	}
	return (sheen + glint * s) * up;
}
float SeaIceEdge(float2 xz, float reach)
{
	float n = IceValue(xz / 30.0) * 0.65 + IceValue(xz / 11.0 + float2(17.3, 5.1)) * 0.35 - 0.5;
	return n * (1.4 * reach + 4.0);
}
// how much of the water is ice: rivers and lakes freeze over whole, the sea (sea 1) only from its
// coasts out (coast: the distance to the land, tiles) as far as the winter is hard
float IceShare(float3 world, float sea, float coast)
{
	if (WeatherParams.w <= 0)
		return 0;
	float fresh = saturate(WeatherParams.w * 1.4 - 0.2);
	float reach = WeatherParams3.x;
	float atSea = reach > 0 ? fresh * smoothstep(0.6, -0.6, coast + SeaIceEdge(world.xz, reach) - reach) : 0;
	return lerp(fresh, atSea, saturate(sea));
}

// The holes artillery broke in the ice (IceHoles), as broken ice: the ice ICE_THICK thick, its top
// at the water's plane, the open water that much below it. The ice lies in plates (IceFloeCell,
// about ICE_PLATE wide): a plate whose centre is inside the hole (its radius, each plate's
// own a little more or less) is gone, so the hole's edge runs along the plates' edges, angular;
// floes (smaller cells) drift in it, low in the water, tilted. Round it, out to 0.45 times the
// radius and a plate more, the plates are broken off: each sunk and tilted its own way (more so
// nearer the hole), open water in the cracks between them. While the hole freezes again the
// plates round it freeze in (back up to the plane, the cracks closed). IceBreakHit marches down
// the view ray through the ice's thickness, so the eye meets a plate's top, its side (a wall of
// ice) or the water below. Tops and sides alike are shaded as the rest of the ice (IceOver: its
// colours, light, mirror and High's screen-space reflections), only darker where wet.
static const float ICE_THICK = 0.45, ICE_PLATE = 1.8, ICE_OPEN = -10;
// a plate at p (cell units): its id; twice the distance to its nearest edge (cell units) and its
// middle (cell units). The cells of a grid laid in brick bond (every other row shifted along by
// its own amount: joints meeting three ways, as cracks in ice do), turned 30 degrees, bent by two
// octaves of noise, two cells in three cut in two along a diagonal of their own: uneven three- to
// five-sided plates, no grid to be seen. No loops (a 3 x 3 cell search inside the ray march had
// made FXC take 100 s longer over the water's shaders).
float2 IceFloeCell(float2 p, out float edgeDist, out float2 centre)
{
	const float2x2 turn = float2x2(0.866, -0.5, 0.5, 0.866);
	float2 t = mul(turn, p);
	float2 w = t + (float2(IceValue(t * 0.43 + 3.1), IceValue(t * 0.43 + float2(7.7, 1.3))) - 0.5) * 1.1
		+ (float2(IceValue(t * 1.3 + 5.3), IceValue(t * 1.3 + float2(2.9, 9.1))) - 0.5) * 0.35;
	float row = floor(w.y);
	uint rh = IceHash(int2((int)row, 977));
	float shift = (rh & 1023) / 1023.0;
	w.x += shift;
	float2 id = floor(w);
	float2 f = w - id;
	edgeDist = 2 * min(min(f.x, 1 - f.x), min(f.y, 1 - f.y));
	float2 mid = float2(0.5, 0.5);
	uint ch = IceHash((int2)id + int2(401, 73));
	if ((ch & 3) != 0) {
		// cut in two: along one diagonal or the other, the line moved a little off the corner
		float off = (((ch >> 2) & 255) / 255.0 - 0.5) * 0.5;
		float side = (ch & 4) ? f.x + f.y - 1 - off : f.x - f.y - off;
		edgeDist = min(edgeDist, abs(side) * 1.414);
		bool second = side > 0;
		id = id * 2 + float2(second ? 1 : 0, 0.5);
		mid = (ch & 4) ? (second ? float2(0.67, 0.67) : float2(0.33, 0.33)) : (second ? float2(0.67, 0.33) : float2(0.33, 0.67));
	}
	// (from the id alone, so the same all over the plate: whether it is gone goes by it; the
	// noise's bend left out, off by at most 0.7)
	float2 cw = float2(floor(w.x) + mid.x - shift, row + mid.y);
	centre = mul(cw, turn); // (turned back: the transpose)
	return id;
}
// one hole's ice at a point of the plane: its top's height (0 the ice as it lies, below 0 a sunk
// plate or a floe, ICE_OPEN the open water) and the plate's slope
float IceTopOne(float2 p, float4 h, out float2 slope)
{
	slope = 0;
	float big = max(h.z, h.w);
	if (big <= 0 || distance(p, h.xy) > big * 1.45 + ICE_PLATE * 2)
		return 0;
	float gap;
	float2 centre;
	float2 cell = IceFloeCell(p / ICE_PLATE, gap, centre);
	uint hh = IceHash((int2)cell + int2(17, 29));
	float j1 = (hh & 255) / 255.0, j2 = ((hh >> 8) & 255) / 255.0, j3 = ((hh >> 16) & 255) / 255.0, j4 = (hh >> 24) / 255.0;
	float2 cw = centre * ICE_PLATE;
	float dc = distance(cw, h.xy);
	// the open water: its plates gone
	float rr = h.z > 0 ? h.z + (j1 - 0.5) * ICE_PLATE * 0.9 : -1;
	if (dc < rr) {
		float g2;
		float2 c2;
		float2 sub = IceFloeCell(p / 0.8 + 31.7, g2, c2);
		uint sh = IceHash((int2)sub + int2(5, 811));
		float k = (sh & 1023) / 1023.0;
		float edge = saturate(dc / max(rr, 0.5)); // (0 the middle, 1 the edge)
		if (k < 0.1 + 0.35 * edge && g2 > 0.14) {
			slope = (float2(((sh >> 10) & 255) / 255.0, ((sh >> 18) & 255) / 255.0) - 0.5) * 0.5;
			return min(-ICE_THICK * 0.62 + dot(slope, p - (c2 - 31.7) * 0.8), -ICE_THICK * 0.3);
		}
		return ICE_OPEN;
	}
	// the broken plates round it (frozen in again as the hole closes)
	float ring = big * 0.45 + ICE_PLATE;
	float f = saturate(1 - (dc - max(rr, h.w * 0.85)) / ring);
	float frozenIn = h.z > 0 ? saturate((h.w - h.z) / max(h.w * 0.35, 0.5)) : 1;
	f *= 1 - frozenIn;
	if (f <= 0)
		return 0;
	if (gap < 0.03 + 0.09 * f)
		return ICE_OPEN;
	slope = (float2(j2, j3) - 0.5) * 0.8 * f;
	return min(-ICE_THICK * f * (0.1 + 0.75 * j4) + dot(slope, p - cw), 0);
}
// the ice at a point: the lowest top of the holes near it
float IceTopAt(float2 p, out float2 slope)
{
	float top = 0;
	slope = 0;
	int n = (int)IceHoleInfo.x;
	[loop] for (int i = 0; i < n; i++) {
		float2 s;
		float t = IceTopOne(p, IceHoles[i], s);
		if (t < top) {
			top = t;
			slope = s;
		}
	}
	return top;
}
bool NearIceHole(float2 xz)
{
	int n = (int)IceHoleInfo.x;
	[loop] for (int i = 0; i < n; i++) {
		float4 h = IceHoles[i];
		if (distance(xz, h.xy) < max(h.z, h.w) * 2.2 + 3)
			return true;
	}
	return false;
}
// what the eye meets at a point of the water's plane among broken ice (down the view ray through
// the ice's thickness): x 0 a top (y its depth below the plane), 1 a plate's side (y the depth hit),
// 2 the open water (y ICE_THICK); slope the plate's
float2 IceBreakHit(float3 world, out float2 slope)
{
	float3 v = normalize(FogCamera.xyz - world);
	float2 dir = -v.xz / max(v.y, 0.25);
	float prev = 0;
	[loop] for (int i = 0; i <= 4; i++) {
		float d = ICE_THICK * i / 4.0;
		float t = IceTopAt(world.xz + dir * d, slope);
		if (t >= -d - 1e-3) {
			if (i == 0 || -t > prev) // (its top crossed since the last step: a top; else its side)
				return float2(0, -t);
			return float2(1, d);
		}
		prev = d;
	}
	slope = 0;
	return float2(2, ICE_THICK);
}
// beyond the broken plates: y how thin the ice (1: just frozen again, darker and clearer), z the
// cracks running out from a hole into the ice (to 2.2 times its radius)
float3 IceHoleAt(float2 xz)
{
	float3 r = 0;
	int n = (int)IceHoleInfo.x;
	[loop] for (int i = 0; i < n; i++) {
		float4 h = IceHoles[i];
		float big = max(h.z, h.w);
		float dist = distance(xz, h.xy);
		if (dist > big * 2.2 + 1.5)
			continue;
		float rag = (IceValue(xz * 0.8 + h.xy * 0.37) - 0.5) * 0.9;
		if (h.z > 0) {
			float2 d = xz - h.xy;
			float a = atan2(d.y, d.x) / 6.2831853 * 9 + IceValue(xz * 0.35 + h.xy) * 1.6 + h.x * 0.17;
			// (thin lines where the angle's fraction wraps; their angular width shrinking outwards)
			float width = clamp(0.12 * max(h.z, 1) / max(dist, 1), 0.02, 0.12);
			float crackLine = smoothstep(1 - width, 1, abs(frac(a) - 0.5) * 2);
			float reach = saturate((h.z * 2.2 - dist) / max(h.z * 0.8, 0.5)) * step(h.z * 1.3, dist);
			r.z = max(r.z, saturate(crackLine) * reach);
		}
		// the new ice where it froze again: thinnest at the open water
		if (h.w > h.z && dist > h.z - 0.3)
			r.y = max(r.y, saturate((h.w + rag - dist) / max(h.w - max(h.z, 0), 0.3)));
	}
	return r;
}


// The unit blob shadows, drawn into a map-sized texture of the light they leave
float BlobLight(float3 pos)
{
	float light = 1;
	if (BlobParams.x != 0)
		light = blobTexture.Sample(inpSampler, (pos.xz + BlobParams.w) * BlobParams.yz);
	return light;
}

// Blob shadows: one quad per blob, from its corners p1, p2 = p1 + u, p3 = p1 + v in map space,
// into the blob texture (u = 0 at the left, v = 0 at the top). Each multiplies the light by
// 1 - its alpha, as the original's blobs alpha-blend black onto the ground.
cbuffer BlobBuffer
{
	float4 BlobScale; // 1 / map width, 1 / map depth
};

struct BLOB_OUTPUT
{
	float4 Pos : SV_POSITION;
	float2 Uv : TEXCOORD0;
};

BLOB_OUTPUT VS_Blob(float2 P1 : ATTRIB0, float2 P2 : ATTRIB1, float2 P3 : ATTRIB2, uint id : SV_VertexID)
{
	BLOB_OUTPUT output;
	output.Uv = float2(id & 1, id >> 1);
	float2 m = P1 + output.Uv.x * (P2 - P1) + output.Uv.y * (P3 - P1);
	output.Pos = float4(m.x * BlobScale.x * 2 - 1, 1 - m.y * BlobScale.y * 2, 0, 1);
	return output;
}

float4 PS_Blob(BLOB_OUTPUT input) : SV_Target
{
	return float4(0, 0, 0, inpTexture.Sample(inpSampler, input.Uv).r);
}

// The original's terrain shadows (docs/re/shadows.md): the light is scaled by the scrolling
// sky_shadow_map.pcx, and buildings with HAS_STATIC_SHADOW darken the ground under them to
// 0.706 with soft edges. wkbre2 draws the static shadows from a sun shadow map.
float CloudLight(float3 pos)
{
	float light = 1;
	if (CloudSun.w > 0) // the dynamic clouds (RenderSettings::dynamicClouds)
		light = CloudShadow(pos);
	else if (CloudParams.w != 0)
		light = cloudTexture.Sample(cloudSampler, pos.xz * CloudParams.z + CloudParams.xy).r;
	return light;
}

// One static shadow texel of the original: in or out of shadow at its sample point, seen along
// the sun from the ground (here: the depth test against the sun shadow map).
float StaticShadowSample(float2 xz, float y)
{
	float4 sp = mul(float4(xz.x, y, xz.y, 1), ShadowMatrix);
	float2 uv = sp.xy * float2(0.5, -0.5) + 0.5;
	float lit = 1;
	if (all(uv >= 0) && all(uv <= 1) && sp.z <= 1)
		lit = shadowTexture.SampleCmpLevelZero(shadowSampler, uv, sp.z);
	return lit;
}

// The original ray-casts 4x4 points per 5-unit tile, 1 unit apart starting 1 unit in, to the
// sun against the casters' triangles, stores each as fully lit or shadowed in a texture of 4
// texels per tile (1.25 units), and draws that bilinearly filtered: the soft edge is that filter.
float StaticShadowLight(float3 pos)
{
	float light = 1;
	if (ShadowParams.x != 0) {
		// n points per tile side (ShadowParams.z: 4 as the original, more with
		// RenderSettings::shadowResolution), 5 / (n + 1) apart starting that far in
		float n = ShadowParams.z;
		float2 t = pos.xz * (n / 5) - 0.5; // texel space, texel centres at whole numbers
		float2 t0 = floor(t), f = t - t0;
		float lit[4];
		for (int i = 0; i < 4; i++) {
			float2 k = t0 + float2(i & 1, i >> 1);
			float2 tile = floor(k / n);
			lit[i] = StaticShadowSample(tile * 5 + (k - tile * n + 1) * (5 / (n + 1)), pos.y);
		}
		float l = lerp(lerp(lit[0], lit[1], f.x), lerp(lit[2], lit[3], f.x), f.y);
		light = lerp(ShadowParams.y, 1, l);
	}
	return light;
}

struct VS_OUTPUT
{
	float4 Pos : SV_POSITION;
	float3 FragPos : COLOR1;
	float3 Norm: NORMAL;
	float4 Color : COLOR0;
	float2 Texcoord : TEXCOORD0;
	float Fog : FOG;
	float3 Tangent : TANGENT0;
	float3 Bitangent : TANGENT1;
};

// R10G10B10A2_UNORM
float4 Unpack1010102(uint p)
{
	return float4(float3(p & 1023, (p >> 10) & 1023, (p >> 20) & 1023) / 1023.0, (p >> 30) / 3.0);
}

VS_OUTPUT VS(float3 Pos3 : ATTRIB0, uint NormalPacked : ATTRIB1, uint TangentPacked : ATTRIB2, uint BitangentPacked : ATTRIB3, float2 Texcoord : ATTRIB4)
{
	float4 Pos = float4(Pos3, 1);
	float4 Normal = Unpack1010102(NormalPacked);
	float3 Tangent = Unpack1010102(TangentPacked).xyz;
	float3 Bitangent = Unpack1010102(BitangentPacked).xyz;
	VS_OUTPUT output = (VS_OUTPUT)0;
	output.Pos = mul(Pos, Transform);
	output.FragPos = Pos.xyz;
	output.Norm = Normal.xyz * 2 - float3(1,1,1);
	output.Color = float4((Normal.w * 0.5 + 0.5).xxx, 1);
	output.Texcoord = Texcoord;
	output.Fog = FogAmount(Pos.xyz, distance(Pos.xyz, FogCamera.xyz));
	output.Tangent = Tangent * 2 - float3(1,1,1);
	output.Bitangent = Bitangent * 2 - float3(1,1,1);
	return output;
}

// Terrain tessellation (RenderSettings::terrainTessellation): each triangle is cut into up to
// TessParams.y pieces per edge near the camera, fewer further out (an edge's factor from its
// midpoint, so neighbours always agree and no cracks open), and every new point is put on the
// smooth surface, with the normal from its slope
VS_OUTPUT VS_Tess(float3 Pos3 : ATTRIB0, uint NormalPacked : ATTRIB1, uint TangentPacked : ATTRIB2, uint BitangentPacked : ATTRIB3, float2 Texcoord : ATTRIB4)
{
	return VS(Pos3, NormalPacked, TangentPacked, BitangentPacked, Texcoord);
}

struct TESS_FACTORS
{
	float Edges[3] : SV_TessFactor;
	float Inside : SV_InsideTessFactor;
};

float TessFactorAt(float3 p)
{
	float d = distance(p, FogCamera.xyz);
	return clamp(TessParams.y * saturate(1 - (d - TessParams.z * 0.25) / TessParams.z), 1, TessParams.y);
}

TESS_FACTORS HS_Const(InputPatch<VS_OUTPUT, 3> p)
{
	TESS_FACTORS o;
	o.Edges[0] = TessFactorAt(0.5 * (p[1].FragPos + p[2].FragPos));
	o.Edges[1] = TessFactorAt(0.5 * (p[2].FragPos + p[0].FragPos));
	o.Edges[2] = TessFactorAt(0.5 * (p[0].FragPos + p[1].FragPos));
	o.Inside = max(o.Edges[0], max(o.Edges[1], o.Edges[2]));
	return o;
}

[domain("tri")]
[partitioning("fractional_odd")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(3)]
[patchconstantfunc("HS_Const")]
VS_OUTPUT HS(InputPatch<VS_OUTPUT, 3> p, uint i : SV_OutputControlPointID)
{
	return p[i];
}

[domain("tri")]
VS_OUTPUT DS(TESS_FACTORS factors, float3 b : SV_DomainLocation, const OutputPatch<VS_OUTPUT, 3> p)
{
	VS_OUTPUT o;
	float3 pos = p[0].FragPos * b.x + p[1].FragPos * b.y + p[2].FragPos * b.z;
	pos.y = SmoothHeight(pos.xz);
	const float e = 0.6;
	float3 n = normalize(float3(SmoothHeight(pos.xz - float2(e, 0)) - SmoothHeight(pos.xz + float2(e, 0)), 2 * e,
		SmoothHeight(pos.xz - float2(0, e)) - SmoothHeight(pos.xz + float2(0, e))));
	float3 t = p[0].Tangent * b.x + p[1].Tangent * b.y + p[2].Tangent * b.z;
	float3 bt = p[0].Bitangent * b.x + p[1].Bitangent * b.y + p[2].Bitangent * b.z;
	o.Pos = mul(float4(pos, 1), Transform);
	o.FragPos = pos;
	o.Norm = n;
	o.Color = p[0].Color * b.x + p[1].Color * b.y + p[2].Color * b.z;
	o.Texcoord = p[0].Texcoord * b.x + p[1].Texcoord * b.y + p[2].Texcoord * b.z;
	o.Fog = FogAmount(pos, distance(pos, FogCamera.xyz));
	o.Tangent = normalize(t - n * dot(t, n));
	o.Bitangent = normalize(bt - n * dot(bt, n));
	return o;
}

struct LAKE_OUTPUT
{
	float4 Pos : SV_POSITION;
	float3 World : COLOR1;
	float Depth : TEXCOORD0;
	float Fog : FOG;
	float3 Normal : NORMAL;  // High water: the waves' normal (else 0)
	float Crest : TEXCOORD1; // High water: how near the top of a wave (0-1)
	float2 Base : TEXCOORD2; // the point on the still water (High water's waves move it)
	float Flood : TEXCOORD3; // 1 on the flooded land's water (Impl::addFloodWater), up to 2 toward its open edge (fading out there); else up to 0.25 as the water rises (VS_Lake: FloodShore fades its risen edge), 0 still
};

// wkbai's floods: the flooded land's water fades out over its last 0.5 units of depth (a soft
// shore instead of the tiles' squares) and in as the water rises, and out over the last tile of
// its reach (rapidsTexture's b, softened): where the flood ends over land lying under it, its
// corners had been pulled under the ground, its edge a staircase of tiles (the user's flood play
// test of 17.9, 2026-12-02: "Many many edge cases")
// (tests: WKB_WATER_TINT=3, the flood's fade factors: red its depth, green the blurred ground, blue its reach)
float4 FloodFactors(float flood, float depth, float3 world)
{
#ifdef MARK_TILE_A // (tests: WKB_MARK_TILES "xa za xb zb": tile a magenta, b cyan)
	const float2 tile = world.xz / 5 + TessParams.w;
	if (all(floor(tile) == MARK_TILE_A))
		return float4(1, 0, 1, 1);
	if (all(floor(tile) == MARK_TILE_B))
		return float4(0, 1, 1, 1);
#endif
	if (flood <= 0.5) { // (the water's own: red its risen mark, green the field's fade)
		const float field = rapidsTexture.SampleLevel(inpSampler, (world.xz + BlobParams.w) * BlobParams.yz, 0).a * 5 - 0.5;
		return float4(saturate(flood * 4), smoothstep(0, 0.5, WeatherParams.z - field), 0.2, 1);
	}
	const float reach = rapidsTexture.SampleLevel(inpSampler, (world.xz + BlobParams.w) * BlobParams.yz, 0).b;
	depth = min(depth, world.y - TileHeight(world.xz));
	const float overBlur = max(world.y - BlurHeight(world.xz), depth - 1.0);
#ifndef MARK_TILE_A
	const float2 tile = world.xz / 5 + TessParams.w;
#endif
	const float2 fr = frac(tile);
	if (min(fr.x, fr.y) < 0.04) // (the tiles' grid; every 8th tile's side white in x, black in z)
		return fmod(floor(tile.x), 8) == 0 && fr.x < 0.04 ? float4(1, 1, 1, 1) : fmod(floor(tile.y), 8) == 0 && fr.y < 0.04 ? float4(0, 0, 0, 1) : float4(0.5, 0.5, 0.5, 1);
	return float4(smoothstep(0, 0.5, depth), smoothstep(0.3, 0.8, overBlur), smoothstep(0.1, 0.6, WeatherParams.z - (rapidsTexture.SampleLevel(inpSampler, (world.xz + BlobParams.w) * BlobParams.yz, 0).a * 5 - 0.5)), 1);
}

// The flood's fade (FloodShore): out over its last 0.5 m of depth, its reach, the blurred ground,
// the smooth field. Water that rises takes the same, so a risen river and its flood up the bank
// meet at one alpha (with only its own depth fade, the risen river had shown its tiles' steps
// against the flood, the user's flood play test of 17.9, 2026-12-03: "fix the remaining soft
// step on the Tribes river too")
float FloodFade(float depth, float3 world)
{
	const float4 maps = rapidsTexture.SampleLevel(inpSampler, (world.xz + BlobParams.w) * BlobParams.yz, 0);
	// (its depth over the ground as drawn either way: the spline's, or the plain tiles' where the
	// bank stands higher than the spline: the user's flood play test of 17.9, 2026-12-03, Forking
	// River's lakes, the flood ending at full depth along the banks' steps)
	depth = min(depth, world.y - TileHeight(world.xz));
	// (and out where the risen water reaches the smooth field of the ground over its level,
	// rapidsTexture's a: its edge a curve round a bank carved in steps, not along them)
	const float overField = WeatherParams.z - (maps.a * 5 - 0.5);
	// (and out where it lies under 0.3 to 0.8 m over the ground blurred over three tiles, unless
	// deeper than 1 m over the ground itself: its edge a smooth line round the terraces of the
	// original maps' heights, not along them; BlurHeight)
	const float overBlur = max(world.y - BlurHeight(world.xz), depth - 1.0);
	// (the reach only where the water would stand deep, over 1 m: shallow, it runs on until the
	// ground meets it, its edge along the ground's contour; cut by the reach there too, the flood
	// had ended in a straight line across a valley where the game's flooded land ends, the user's
	// play test 13 of 17.9, 2026-12-05)
	const float reach = lerp(1, smoothstep(0.45, 0.85, maps.b), saturate(depth - 1.0));
	return smoothstep(0, 0.5, depth) * reach * smoothstep(0.3, 0.8, overBlur) * smoothstep(0.0, 0.5, overField);
}

// The flood's cover: its water drawn round each corner (floodCoverTexture), filtered between the
// corners. 0 all along the edge of its quads, so it fades out inside them, its edge a curve
// across the tiles. Its open corners had carried the fade instead (Flood 2), the water
// interpolated over each triangle: a tile with one corner inside had kept a triangle of
// water, the flood's edge a sawtooth of them (the user's flood play test of 17.9, 2026-12-03,
// heavy rain: "Staircases")
float FloodCover(float3 world)
{
	uint w, h;
	floodCoverTexture.GetDimensions(w, h);
	const float2 g = (world.xz + BlobParams.w) / 5;
	const int2 i = (int2)floor(g), last = int2(w, h) - 1;
	const float2 f = g - i;
	const float a = floodCoverTexture.Load(int3(clamp(i, 0, last), 0)).r, b = floodCoverTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0)).r;
	const float c = floodCoverTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)).r, d = floodCoverTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0)).r;
	return smoothstep(0.0, 0.6, lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y));
}

// The water's outline: the corners of its own tiles and banks 1, the rest 0, filtered between the
// corners (as FloodCover). The rings round the water (WaterPins::addRings) fade out by it, so the
// water's edge over ground lower than it runs half a tile out from its tiles, cut across their
// steps (the 0.5 line of the filtered corners: a diagonal across a diagonal row of tiles). The
// water's corners beside such ground had been pinned under it instead, the edge a sawtooth of
// tiles along every bank and beach (the user's play test 13 of 17.9, 2026-12-05: "Severe
// staircasing", the water level field)
float ShoreMask(float3 world)
{
	uint w, h;
	floodCoverTexture.GetDimensions(w, h);
	const float2 g = (world.xz + BlobParams.w) / 5;
	const int2 i = (int2)floor(g), last = int2(w, h) - 1;
	const float2 f = g - i;
	// (b: 0 none of the water's own round the corner, a half beside the flood's land, 1 else: OwnCover)
	const float a = step(0.25, floodCoverTexture.Load(int3(clamp(i, 0, last), 0)).b), b = step(0.25, floodCoverTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0)).b);
	const float c = step(0.25, floodCoverTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)).b), d = step(0.25, floodCoverTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0)).b);
	return smoothstep(0.3, 0.7, lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y));
}

// The water's own outline toward the flood's land: 0 at a corner of its own tiles beside the flooded
// land, 1 at the rest, filtered between the corners (as FloodCover). Where the flood's quads there
// are faded out (FloodFade), the water fades out toward them by it, within its own tiles
float OwnCoverAt(int2 i, int2 last)
{
	const float v = floodCoverTexture.Load(int3(clamp(i, 0, last), 0)).b;
	return v > 0.25 && v < 0.75 ? 0 : 1;
}
float OwnCover(float3 world)
{
	uint w, h;
	floodCoverTexture.GetDimensions(w, h);
	const float2 g = (world.xz + BlobParams.w) / 5;
	const int2 i = (int2)floor(g), last = int2(w, h) - 1;
	const float2 f = g - i;
	return smoothstep(0.0, 0.6, lerp(lerp(OwnCoverAt(i, last), OwnCoverAt(i + int2(1, 0), last), f.x), lerp(OwnCoverAt(i + int2(0, 1), last), OwnCoverAt(i + int2(1, 1), last), f.x), f.y));
}

// How near the water's outline a point lies (the flood cover map's a, filtered between the
// corners): 1 on it, 0 eight tiles off
float NearWater(float3 world)
{
	uint w, h;
	floodCoverTexture.GetDimensions(w, h);
	const float2 g = (world.xz + BlobParams.w) / 5;
	const int2 i = (int2)floor(g), last = int2(w, h) - 1;
	const float2 f = g - i;
	const float a = floodCoverTexture.Load(int3(clamp(i, 0, last), 0)).a, b = floodCoverTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0)).a;
	const float c = floodCoverTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)).a, d = floodCoverTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0)).a;
	return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
}

// How far the risen flood round a point drowns the water there (backwaterTexture's w, VS_Lake): 1
// where the water stands at the flood's level, 0 from 0.4 m over it or without one
float DrownedRapids(float3 world)
{
	if (WeatherParams.z <= 0.05)
		return 0;
	uint w, h;
	backwaterTexture.GetDimensions(w, h);
	const float2 g = (world.xz + BlobParams.w) / 5;
	const int2 i = (int2)floor(g), last = int2(w, h) - 1;
	const float2 f = g - i;
	float sum = 0, wsum = 0;
	for (int k = 0; k < 4; k++) {
		const int2 o = int2(k & 1, k >> 1);
		const float v = backwaterTexture.Load(int3(clamp(i + o, 0, last), 0)).w;
		const float wk = (o.x ? f.x : 1 - f.x) * (o.y ? f.y : 1 - f.y);
		if (v > 0.5) {
			const float q = floor(v / 1000);
			sum += wk * (v - 1000 * q + WeatherParams.z * q / 20);
			wsum += wk;
		}
	}
	if (wsum < 0.01)
		return 0;
	return saturate(wsum * 2) * saturate((sum / wsum - world.y + 0.4) / 0.4);
}

// A stream along a hillside: its corners down the slope were lowered to the ground there, metres
// under its surface, and each tile's water had tipped down the slope, slabs with the hill between
// them (the user's play test 15 of 17.9, 2026-12-07: "Lots of problems", "Why does the water go
// over the edge?"). It fades out toward them, ending where the ground starts to fall away.
float BankCut(float3 world)
{
	uint w, h;
	bankCutTexture.GetDimensions(w, h);
	const float2 g = (world.xz + BlobParams.w) / 5;
	const int2 i = (int2)floor(g), last = int2(w, h) - 1;
	const float2 f = g - i;
	const float a = bankCutTexture.Load(int3(clamp(i, 0, last), 0)), b = bankCutTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0));
	const float c = bankCutTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)), d = bankCutTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0));
	return 1 - smoothstep(0.25, 1.0, 8 * lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y));
}

// How far the risen water reaches the flood's land at a point (floodReachTexture, filtered between
// the corners): 1 where the rise is enough to cross the land between it and its river, out over the
// last 0.3 m. FindFloodLand spreads the flood's land over ground up to FLOOD_MAX_RISE over the water,
// ridges too, and a hollow beyond a ridge had filled with the first centimetres of rise: ponds on the
// high grass the river could not reach, the user's play test 17 of 17.9, 2026-12-08, flood 7: "Water
// on the far side of a mountain"
float FloodReach(float3 world)
{
	uint w, h;
	floodReachTexture.GetDimensions(w, h);
	const float2 g = (world.xz + BlobParams.w) / 5;
	const int2 i = (int2)floor(g), last = int2(w, h) - 1;
	const float2 f = g - i;
	const float a = floodReachTexture.Load(int3(clamp(i, 0, last), 0)), b = floodReachTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0));
	const float c = floodReachTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)), d = floodReachTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0));
	const float needed = lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
	uint cw, ch;
	floodCoverTexture.GetDimensions(cw, ch);
	const float rise = WeatherParams.z * floodCoverTexture.Load(int3(clamp((int2)round(g), 0, int2(cw, ch) - 1), 0)).g;
	return saturate((rise - needed) / 0.3 + 1);
}

float FloodShoreOf(float flood, float depth, float3 world)
{
	// (the water as one field, WaterMode.z +2: its levels already end on the ground, the flood's
	// thinned out to it; the quads' fades below, by the flood maps and the blurred ground, had faded
	// a lake's shallow edge and every stream round it out to bare beds at a small flood, and drawn the
	// flood's edge as a pale, blotchy film, the user's play test 18 of 17.9, 2026-12-12: "WHERE THE
	// FUCK ARE ALL THOSE RIVERS???", "Whats with the coast blend???")
	if (WaterMode.z >= 2)
		return 1;
	// (a ring round the water, Flood -1 down to -1.25 as it rises: out by the water's outline, and
	// over the flooded land as the flood's own water comes in there)
	if (flood < -0.5)
		return ShoreMask(world) * (1 - saturate((-1 - flood) * 4) * FloodCover(world));
	// (risen water, a river's or a lake's, VS_Lake: the flood's fade, by how far it has risen;
	// risen along its own tiles beside dry land, its edge had followed them, steps along the
	// rivers and coasts, the user's flood play test of 17.9, 2026-12-03: "NO staircases")
	// (and in a flood, out toward the flooded land beside it as far as the flood's own water there is
	// faded out: the flood's cover counts that land as covered, and where its quads lay faded under
	// 0.3 m over the blurred ground, a stream risen to the flood's level had stood out to its tiles'
	// sides over the land, opaque in the flood's mud, steps along the streams, the user's play test 16
	// of 17.9, 2026-12-07: "Staircases")
	if (flood <= 0.5) {
		const float fade = FloodFade(depth, world);
		const float toLand = lerp(1, lerp(OwnCover(world), 1, fade), saturate((WeatherParams.z - 0.05) * 4));
		return (flood <= 0.01 ? 1 : lerp(1, fade * FloodCover(world), saturate(flood * 4))) * toLand;
	}
#ifdef NO_FLOOD_ALPHA // (tests: WKB_WATER_TINT=0)
	return 0;
#endif
	// (and in as the water rises, and out toward its open edge, where its quads end over ground
	// lying under the water: FloodCover)
	return FloodFade(depth, world) * saturate((WeatherParams.z - 0.05) * 4) * FloodCover(world) * FloodReach(world);
}

float FloodShore(float flood, float depth, float3 world)
{
	// (not the flood's own water over the land: risen, it covers the hillside as it is)
	// (nor a surface steeper than rapids run, over 50 degrees: a stream's tiles down a cliff, each
	// under a fall's drop, had stood on the cliff's face beside the fall's sheets as a pale plate, the
	// user's play test 15 of 17.9, 2026-12-07: "Small cut in waterfall"; and a flood's quad between a
	// corner risen to it and one held under the ground, a mirror standing up in the flood)
	// (on the water field by its own level's slope, smooth between the corners: by the triangle's
	// plane from the pixel derivatives, the tessellation's thin slivers along the pieces' edges, their
	// corners moved by the waves, had stood steep and faded out to holes, dashes along the tiles'
	// sides out in the sea, the user's play test 18 of 17.9, W13)
	float slope;
	if (WaterMode.z >= 2)
		slope = FieldSlope(world);
	else {
		const float3 n = cross(ddx(world), ddy(world));
		slope = length(n.xz) / max(abs(n.y), 1e-4);
	}
	const float steep = 1 - smoothstep(1.1, 1.6, slope);
	if (flood > 0.5)
		return FloodShoreOf(flood, depth, world) * steep;
	return FloodShoreOf(flood, depth, world) * BankCut(world) * steep;
}

// Off's and Original's transparency: half at the shore (the original's 0x80), opaque from a
// depth of 4 units, so a deep sea doesn't show its bed (the HD ground's relief read as bumps on
// the water, and its sand turned the sea brown)
float PlainWaterAlpha(float flood, float depth, float3 world)
{
	return lerp(LakeColour.a, 1.0, saturate(depth / 4)) * FloodShore(flood, depth, world);
}

LAKE_OUTPUT VS_Lake(float3 Pos : ATTRIB0, float Depth : ATTRIB1)
{
	LAKE_OUTPUT output;
	// (the water as one field, BuildWaterField: +500000; its level, flood and ground from the field,
	// computed on the CPU for the rise now; one vertex per corner shared by all the tiles round it)
	if (Depth > 400000) {
		uint fw, fh;
		waterFieldTexture.GetDimensions(fw, fh);
		const float4 wf = waterFieldTexture.Load(int3(clamp((int2)round(Pos.xz / 5 + TessParams.w), 0, int2(fw, fh) - 1), 0));
		Pos.y = wf.x;
		Pos.y += wf.w * TideAtCorner(Pos, 1);
		output.Flood = wf.y;
		output.Pos = mul(float4(Pos, 1), Transform);
		output.World = Pos;
		output.Depth = Pos.y - wf.z;
		output.Fog = FogAmount(Pos, distance(Pos, FogCamera.xyz));
		output.Normal = float3(1, 0, 0); // (the domain shader samples the field between the corners)
		output.Crest = 0;
		output.Base = Pos.xz;
		return output;
	}
	// (a ring round the water, WaterPins::addRings: +200000)
	const bool ring = Depth > 150000;
	if (ring)
		Depth -= 200000;
	// (a corner pinned under the ground beside dry land carries +3000, beside land that floods
	// +6000: WaterPins; the flooded land's quads carry their depth plus 1000)
	// (a sloped river's share of the water round the corner, in steps of 10000: PushWaterQuad)
	const float slopedSteps = floor((Depth + 2000) / 10000);
	Depth -= slopedSteps * 10000;
	const float slopedShare = slopedSteps / 8;
	const float pin = Depth > 5000 ? 2 : Depth > 2000 ? 1 : 0;
	Depth -= pin == 2 ? 6000 : pin * 3000;
	// (+1500: a corner on the flood's open edge, AddFloodWater)
	const float floodMark = Depth > 1250 ? 1500 : Depth > 500 ? 1000 : 0;
	output.Flood = floodMark == 1500 ? 2 : floodMark > 0 ? 1 : 0;
	Depth -= floodMark;
	// (where the terrain is tessellated, the ground as drawn there: its banks smoothed,
	// SmoothDrawnBanks; the water's corners are held under that)
	const float ground = TessParams.x != 0 ? GridHeight((int2)round(Pos.xz / 5 + TessParams.w)) : Pos.y - Depth;
	// (a flood raises the level water, not a river running down a slope: risen there it had
	// filled its narrow channel up to its pinned banks, per-tile diamonds and cuts down the
	// stream, the user's play test 7 of 17.9, 2026-11-29: "This slope is still fucked up")
	// (none toward the open sea, which never rises: FloodRiseScale, as the server's floods; a
	// river's flood had stood over the sandbanks of its mouth, metres over the sea, the user's
	// flood play test of 17.9, 2026-12-03)
	// (a sloped river only up to the risen level of the flood it runs into: backwaterTexture)
	float weatherRise, cap, floodFloor = -1e30;
	bool atItsWater = false;
	float backLevel = -1e6; // (tests: MOUTH_DEBUG)
	{
		uint cw, ch;
		floodCoverTexture.GetDimensions(cw, ch);
		const int3 c = int3(clamp((int2)round((Pos.xz + BlobParams.w) / 5), 0, int2(cw, ch) - 1), 0);
		const float levelRise = WeatherParams.z * floodCoverTexture.Load(c).g;
		const float4 back = backwaterTexture.Load(c);
		weatherRise = levelRise > 0 ? lerp(levelRise, max(clamp(back.x + levelRise - Pos.y, 0, levelRise), levelRise * back.y), slopedShare) : levelRise * (1 - slopedShare);
		cap = back.z;
		// (a course's corner lying at the level of the level water it runs into, a stream's tail at a
		// lake's level: risen with that water, not held by its banks' room, which is none there; held
		// at its level under the risen lake, it had shown through it as a pale plate at the mouth,
		// the play test 17 of 17.9, 2026-12-09)
		atItsWater = slopedShare > 0 && back.x > -1e5 && abs(Pos.y - back.x) < 0.15;
		backLevel = back.x;
		// (the risen flood round it, backwaterTexture's w: no water there lower than that)
		if (back.w > 0.5 && WeatherParams.z > 0.05) {
			const float q = floor(back.w / 1000);
			floodFloor = back.w - 1000 * q + WeatherParams.z * q / 20;
		}
	}
	// (a dry spell never takes a river below a trickle, 0.25 m: its shallow streams had broken
	// into pools and stopped short of a fall's lip, the user's play test 9 of 17.9, 2026-12-01)
	// (over the ground as drawn: the tessellated bed, smoothed, lies higher than the corners'
	// own, and a stream sunk by its raw depth had stopped short of a sea fall's lip, a dry
	// gap in it, the user's play test 12 of 17.9, 2026-12-05: "Gap in river")
	// (a river, the flow map's alpha, sinks 0.3 m at most: a full metre down its flat reaches while
	// its sloped ones kept their level had left a dry stretch of bed just above a sea fall's lip)
	// (both a river's only, by its share: a lake's level sinks as a whole, its shoals coming out as
	// islands; held a trickle over each shoal's ground, the lake's surface had bulged up over them
	// as the rest of it sank, the user's play test 17 of 17.9, 2026-12-08, drought: "mountains of
	// water")
	// (a lake's corner: every water tile round it the lake's, rivuletTexture's g; by the flow map's river
	// share, which fades out over a few tiles into the lake, a stream's last tiles had sunk with the
	// lake and broken into pools short of it)
	if (weatherRise < 0) {
		uint fw, fh;
		rivuletTexture.GetDimensions(fw, fh);
		const float lakeCorner = rivuletTexture.Load(int3(clamp((int2)round((Pos.xz + BlobParams.w) / 5) * 4, 0, int2(fw, fh) - 1), 0)).g;
		const float river = max(1 - lakeCorner, saturate(slopedShare * 2));
		const float trickle = max(max(weatherRise, -max(min(Depth, Pos.y - ground) - 0.25, 0)), -0.3);
		weatherRise = lerp(weatherRise, trickle, river);
	}
	// (and no higher than the ground at the edge of the water drawn round it holds, backwaterTexture's
	// b: risen over a stream's low banks where no flood land lies beside it, the water had ended at
	// its quads' sides, rectangles down the rapids and steps along the banks; a flood whose land
	// ends where the ground falls away under it sinks toward that ground instead of ending in the
	// air, the user's play test 11 of 17.9, 2026-12-05: "staistepping en mass")
	else if (weatherRise > 0) {
		// (a stream's or a river's: a lake's level water rises whole, its edge faded by the flood
		// round it; held by the room over the low banks of a stream running into it, the lake round
		// the stream's mouth had stayed at its level under the risen lake beside it, a pale plate in
		// the flood, the play test 17 of 17.9, 2026-12-09)
		uint rw2, rh2;
		flowTexture.GetDimensions(rw2, rh2);
		const float riverHere = flowTexture.Load(int3(clamp((int2)round((Pos.xz + BlobParams.w) / 5), 0, int2(rw2, rh2) - 1), 0)).a;
#ifdef LAKE_CAP // (tests: WKB_LAKE_CAP, the cap on every corner as before)
		if (!atItsWater)
#else
		if (!atItsWater && max(slopedShare, riverHere) > 0.25)
#endif
			weatherRise = min(weatherRise, cap);
		if (output.Flood < 0.5)
			weatherRise = max(weatherRise, 0);
	}
	// (a sloped river's corner there: at its own surface or the risen flood, the higher, no rise of
	// its own; risen by its own rules too it had stood over the flood beside it in steps)
	if (!ring && floodFloor > -1e29)
		weatherRise = lerp(max(weatherRise, floodFloor - Pos.y), max(floodFloor - Pos.y, 0), slopedShare);
	// (the course's tail at its water's level: the level water's whole rise, whatever its own rules give)
	if (atItsWater && WeatherParams.z > 0) {
		uint aw, ah;
		floodCoverTexture.GetDimensions(aw, ah);
		weatherRise = max(weatherRise, WeatherParams.z * floodCoverTexture.Load(int3(clamp((int2)round((Pos.xz + BlobParams.w) / 5), 0, int2(aw, ah) - 1), 0)).g);
	}
	const float rise = weatherRise + TideAtCorner(Pos, ring ? 2 : 1);
	Pos.y += rise;
	// a pinned corner stays under the ground as the water rises (beside land that floods, only
	// until the flood rises over it)
	// (a corner pinned beside dry land takes no rise from the rain: risen up to just under the
	// ground, the water's edge had cut across each tile, a sawtooth along rivers and coasts
	// where no flooded land lies beside them, the user's flood play test of 17.9, 2026-12-02;
	// the flooded land's own water spreads over that land instead)
	// In the rain, a corner beside dry land whose ground lies under the risen water rises with it
	// and the water fades out toward it (Flood down to -1, FloodShore): held there, the shores of a
	// lake or river with no flooded land beside them had followed the tiles' sides, staircases
	// along every diagonal shore (the user's flood play test of 17.9, 2026-12-03: "NO staircases").
	// Where the ground stands over the risen water, it cuts the water as before.
	if (pin == 1) {
		const float held = min(Pos.y - max(weatherRise, 0), ground - 0.05);
		// (only where its ground lies about at the water's own level: a bank's corner down a cliff
		// beside a fall, far under it, let go had hung its quad from the lip as a dark plate in the
		// fall's sheet, the user's play test 11 of 17.9, 2026-12-05)
		const float released = Pos.y > ground ? saturate((weatherRise - 0.05) * 4) * saturate((ground - (Pos.y - max(weatherRise, 0)) + 1.5) / 0.75) : 0;
		Pos.y = lerp(held, Pos.y, released);
	}
	if (ring) {
		output.Flood = -1 - 0.25 * saturate((weatherRise - 0.05) * 4);
		// (over the land the flood covers, under the ground as its own water comes in: drawn at
		// about its level, a ring had hidden the flood behind it, holes of grass in the flood in the
		// rain, the user's play test 13 of 17.9, 2026-12-05)
		// (by the rise the water there takes, its share g: by the whole rise, the rings of a delta's
		// channels near the sea, which take a tenth of it, had sunk under their banks while the
		// flood's quads there stayed under the sand, the water ending at its tiles' sides in steps
		// and a sandbar's tile a dark square in it, the user's play test 16 of 17.9, 2026-12-07,
		// flood: "Staircases", "a dark square")
		uint rw, rh;
		floodCoverTexture.GetDimensions(rw, rh);
		const float4 rc = floodCoverTexture.Load(int3(clamp((int2)round((Pos.xz + BlobParams.w) / 5), 0, int2(rw, rh) - 1), 0));
		const float drown = rc.r * saturate((WeatherParams.z * rc.g - 0.05) * 4);
		Pos.y = lerp(Pos.y, min(Pos.y, ground - 0.3), drown);
	}
	else if (output.Flood == 0) { // (the water's own, risen: FloodShore)
		output.Flood = 0.25 * saturate((weatherRise - 0.05) * 4);
		// (a sloped river's corner beside the flood's land, held under the ground there as beside
		// dry land until the flood comes: the hold below is never reached by the water's own
		// corners, and a rapids sheet half a metre to a metre up had ended at its tiles' sides in the
		// air, steps and tongues at its foot, the play test 15 of 17.9, 2026-12-07: "a straight hard
		// edge ... at one end of a rapids sheet")
		if (pin == 2 && slopedShare > 0 && (WeatherParams.z <= 0.05 || weatherRise <= 0.05))
			Pos.y = lerp(Pos.y, min(Pos.y, ground - 0.05), saturate(slopedShare * 2));
		// (and as the flood rises, let go only as far as the flood's risen water there reaches it,
		// backwaterTexture's w: a stream standing higher than the flood beside it had risen out to its
		// tiles' sides over the land and ended there, opaque in the flood's mud, steps along the
		// streams, the user's play test 16 of 17.9, 2026-12-07: "Staircases")
		else if (pin == 2 && WeatherParams.z > 0.05)
			Pos.y = lerp(Pos.y, min(Pos.y, ground - 0.05), saturate((Pos.y - (floodFloor > -1e29 ? floodFloor : -1e30) - 0.1) / 0.3));
	}
	// (and only water that rises: the sea's corners beside flooded land had been let go in the rain,
	// the sea out to its tiles' sides over the beach, steps along the coast)
	else if (pin == 2 && (WeatherParams.z <= 0.05 || weatherRise <= 0.05))
		Pos.y = min(Pos.y, ground - 0.05);
	Depth = Pos.y - ground;
	output.Pos = mul(float4(Pos, 1), Transform);
	output.World = Pos;
	output.Depth = Depth;
	output.Fog = FogAmount(Pos, distance(Pos, FogCamera.xyz));
	output.Normal = float3(0, 0, 0);
#ifdef MOUTH_DEBUG // (tests: WKB_WATER_TINT=8, a course's corners: red at its water's level, blue sloped with a water below known, yellow sloped without, green not sloped)
	output.Flood = atItsWater ? 3 : slopedShare > 0 ? (backLevel > -1e5 ? 4 : 5) : 2;
#endif
#ifdef PIN_DEBUG // (tests: WKB_WATER_TINT=6, each corner's pin: red beside the flood's land, blue beside dry land, green none; over the ground by its height there)
	output.Flood = ring ? 0 : pin == 2 ? 3 : pin == 1 ? 4 : 2;
	output.Normal = float3(Pos.y - ground, 0, 0);
#endif
	output.Crest = 0;
	output.Base = Pos.xz;
	return output;
}

// High water (RenderSettings::WATER_HIGH and up; Medium draws PS_LakeHigh on the flat
// surface without the tessellation). The water's tiles are patches cut into up to
// WaterFlowParams.z pieces per edge near the camera and moved by twelve gentle Gerstner
// waves (38 to 4.2 units long, GerstnerSet): on seas and lakes they roll in towards the shore along the flow map
// (0.3 units high in deep water, less in the shallows), on rivers they are small and follow
// the current. The pixel shader adds finer ripples, foam on the waves' crests and the surf.
float4 FlowAtTexel(float2 xz)
{
	// the flow map by texel fetches (no sampler in the domain shader), bilinear between tiles
	float2 g = xz / 5 + TessParams.w - 0.5;
	int2 i = (int2)floor(g);
	float2 f = g - i;
	int2 last = (int2)TessGrid.xy - 1;
	float4 a = flowTexture.Load(int3(clamp(i, 0, last), 0)), b = flowTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0));
	float4 c = flowTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)), d = flowTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0));
	return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
}

// the same for seaTexture
float SeaAtTexel(float2 xz)
{
	float2 g = xz / 5 + TessParams.w - 0.5;
	int2 i = (int2)floor(g);
	float2 f = g - i;
	int2 last = (int2)TessGrid.xy - 1;
	float a = seaTexture.Load(int3(clamp(i, 0, last), 0)), b = seaTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0));
	float c = seaTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)), d = seaTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0));
	return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
}
// and coastTexture, in tiles
float CoastAtTexel(float2 xz)
{
	float2 g = xz / 5 + TessParams.w - 0.5;
	int2 i = (int2)floor(g);
	float2 f = g - i;
	int2 last = (int2)TessGrid.xy - 1;
	float a = coastTexture.Load(int3(clamp(i, 0, last), 0)), b = coastTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0));
	float c = coastTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)), d = coastTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0));
	return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y) * 255.0 / 4.0;
}
// the map's (and the near ring's) water: its ice by its kind, and how much of it is fresh (a
// river's, a lake's: its share of the flow map's river, or not the sea's)
// the distance to the land for the sea's ice, its tiles' staircase smoothed: the land is whole
// tiles in it (BuildCoastDistance), and the ice's edge, so far out, had run in their steps, a ragged
// staircase along the frozen coast, the user's play test 18 of 17.9, 2026-12-15: "Frozen coast is
// bad as well". The mean of a ring 1.5 tiles round, and the point itself.
float CoastForIce(float2 xz)
{
	float c = CoastAtTexel(xz) * 2;
	[unroll] for (int k = 0; k < 6; k++) {
		const float a = k * 1.0471976;
		c += CoastAtTexel(xz + float2(cos(a), sin(a)) * 7.5);
	}
	return c / 8;
}
float MapIceShare(float3 world)
{
	if (WeatherParams.w <= 0)
		return 0;
	const float sea = SeaAtTexel(world.xz);
	return IceShare(world, sea, sea > 0 && WeatherParams3.x > 0 ? CoastForIce(world.xz) : CoastAtTexel(world.xz));
}
float MapCoast(float3 world)
{
	return WeatherParams.w <= 0 ? 0 : CoastAtTexel(world.xz);
}
float FreshShare(float river, float3 world)
{
	return max(river, 1 - SeaAtTexel(world.xz));
}

// A lake's waves, of the sea's: a short fetch, so a light chop without whitecaps or a swell
static const float LAKE_WAVES = 0.3;

// lod: 1 where the water is tessellated finest, falling to 0 with the detail (WaterLod)
// Smooth value noise in 0..1, two channels
float2 Hash2(float2 p)
{
	p = float2(dot(p, float2(127.1, 311.7)), dot(p, float2(269.5, 183.3)));
	return frac(sin(p) * 43758.5453);
}
// The same with its slope, for the waves: slope.xy the first's along x and y, zw the second's (by
// whole-number hashes: cheaper than the sines above, and as good hundreds of units out)
float2 WaveHash(int2 c)
{
	uint h = (uint)c.x * 0x9E3779B1u ^ (uint)c.y * 0x85EBCA77u;
	h = (h ^ (h >> 15)) * 0x2C1B3C6Du;
	h = (h ^ (h >> 12)) * 0x297A2D39u;
	h ^= h >> 15;
	return float2(h & 0xffff, h >> 16) / 65535.0;
}
float2 WaveNoise(float2 p, out float4 slope)
{
	const float2 i = floor(p), f = p - i;
	const int2 c = (int2)i;
	const float2 u = f * f * (3 - 2 * f), du = 6 * f * (1 - f);
	const float2 a = WaveHash(c), b = WaveHash(c + int2(1, 0)), d = WaveHash(c + int2(0, 1)), e = WaveHash(c + int2(1, 1));
	const float2 l = lerp(a, b, u.x), h = lerp(d, e, u.x);
	const float2 sx = lerp(b - a, e - d, u.y) * du.x, sy = (h - l) * du.y;
	slope = float4(sx.x, sy.x, sx.y, sy.y);
	return lerp(l, h, u.y);
}
float2 ValueNoise2(float2 p)
{
	float2 i = floor(p), f = p - i;
	float2 u = f * f * (3 - 2 * f);
	return lerp(lerp(Hash2(i), Hash2(i + float2(1, 0)), u.x), lerp(Hash2(i + float2(0, 1)), Hash2(i + float2(1, 1)), u.x), u.y);
}

// The depth the waves see: the deepest of the point's and the ground's 5 m round it. At a cliff's
// foot the water's outer ring has its corners on the wall, its depth there 0, and the waves had
// died out over a metre or two: in a gale the ring stood flat at the sea's level over the troughs
// beside it, pale plates and a sawtooth along the wall (the diagonal cuts' depth zigzagging), the
// user's play test 18 of 17.9, 2026-12-12: "Cuts in the ocean water at cliffs". With the deep water
// a few metres out the waves run on up to the wall, which cuts them. On a beach, a few cm deeper.
float WaveDepth(float2 xz, float level, float depth)
{
	[branch] if (depth >= 6)
		return depth;
	const float h = min(min(TileHeight(xz + float2(2.5, 0)), TileHeight(xz - float2(2.5, 0))), min(TileHeight(xz + float2(0, 2.5)), TileHeight(xz - float2(0, 2.5))));
	// (the wall's foot: only where the ground round it falls 4 m and more under the point's within
	// 2.5 m, a cliff; a lake's steep bank, 3 m in 5, had kept its waves up to the waterline, and the
	// swash's line had come and gone with every wave, the user's play test 18 of 17.9, 2026-12-13:
	// the lake's shore foam pulsing on and off every few frames in a strong wind)
	return max(depth, (level - h) * smoothstep(4, 7, (level - depth) - h));
}

// One wind sea's waves, its share of them added. By the wind (WindWaves.h): len scales their lengths
// (a wind sea's own, fixed while it blows: a change starts a new sea, so no phase ever slides) and
// amp their height.
// Twelve waves of lengths that share no measure, as high together in each length as the original's
// five (34 to 5.6 units), spread round the wind as a wind sea's are: the long ones within half a
// radian of it, the short ones ever wider. Five, the long ones all but one way, had stood in rows as
// far as one could see (the user, 2026-12-22: "Make the wave pattern in ultra less repeating"). And
// the water they run through bent by a broad, still noise (up to WAVE_BEND units a way), the same for
// all twelve: the crests curve, run together and part, and no spot looks like another; the noise's
// slope goes into the normals. Higher and lower over 150 units, drifting with the wind.
// (cv: the crests' speed along their way, w / k, by each wave's share of them, its weight in z:
// the whitecaps ride with it)
static const float WAVE_BEND = 11, WAVE_BEND_SIZE = 90;
void GerstnerSet(float2 xz, float2 dir, float amp, float len, float weight, float crestWeight, inout float3 offset, inout float3 n, inout float crest, inout float3 cv)
{
	const float lengths[12] = { 38, 31, 26, 21, 17.5, 14.2, 11.5, 9.4, 7.6, 6.2, 5.1, 4.2 };
	const float share[12] = { 0.6, 0.58, 0.55, 0.42, 0.36, 0.25, 0.21, 0.15, 0.13, 0.08, 0.07, 0.05 };
	const float turn[12] = { 0.05, -0.5, 0.45, -0.15, 0.8, -0.85, 0.25, 1.2, -0.45, -1.3, 0.75, 0 };
	// (the crests, where the whitecaps ride, by the long waves: the five sets' sum, crossing at up
	// to 75 degrees, had peaked only where they met, for a second, and the whitecaps had blinked in
	// and out in place, the user's play test 18 of 17.9, 2026-12-12: "Ocean waves now blink in and
	// out of existence"; along the long waves' ridges a cap rides for seconds)
	const float crestShare[12] = { 0.85, 0.7, 0.65, 0.46, 0.4, 0.14, 0.14, 0.04, 0.04, 0, 0, 0 };
	const float t = GrassParams.z;
	float4 bs;
	const float2 bend = (WaveNoise(xz / (WAVE_BEND_SIZE * len) + 7.3, bs) - 0.5) * (2 * WAVE_BEND * len);
	bs *= 2 * WAVE_BEND / WAVE_BEND_SIZE; // (the bend's slope: x along x and z, then z along x and z)
	const float2 at = xz + bend;
	float4 unused;
	amp *= 0.65 + 0.7 * WaveNoise(xz / 150 - dir * (t * 0.012), unused).x;
	[unroll] for (int i = 0; i < 12; i++) {
		const float cs = cos(turn[i]), sn = sin(turn[i]);
		const float2 d = float2(dir.x * cs - dir.y * sn, dir.x * sn + dir.y * cs);
		const float k = 6.2831853 / (lengths[i] * len);
		const float w = sqrt(9.8 * k) * 0.6;
		const float a = amp * share[i];
		const float q = min(0.075 / max(k * a, 1e-5), 1.0);
		float sp, cp;
		sincos(k * dot(d, at) - w * t + i * i * 1.7, sp, cp);
		const float2 kd = k * (d + float2(d.x * bs.x + d.y * bs.z, d.x * bs.y + d.y * bs.w)); // (the phase's slope on the water)
		offset += weight * float3(q * a * d.x * cp, a * sp, q * a * d.y * cp);
		n -= weight * float3(kd.x * a * cp, q * k * a * sp, kd.y * a * cp);
		crest += crestWeight * crestShare[i] * sp;
		cv += crestWeight * crestShare[i] * float3(d * (w / k), 1);
	}
}

void GerstnerWaves(float2 xz, float depth, float4 flow, float sea, float4 r0, float4 r1, float lod, out float3 offset, out float3 normal, out float crest, out float2 crestVel)
{
	// seas and lakes only (rivers get flowing ripples), fading in from the shore over 6 units of
	// depth and out with the distance (lod). Each sea region's waves run along its own way, and
	// where regions meet their whole wave sets blend by the regions' shares (not their
	// directions: the phase is direction . position, hundreds of units out, so turning it from
	// tile to tile shifted the waves by whole wavelengths, terraced chevrons). The first region
	// takes what the others leave (lakes, and every map without a design: the default wind).
	// Near the shore the surf's bands run in along the depth. The waves' sideways movement is
	// shared out so that the surface never folds (sum of k * a * q 0.6): the folds had drawn spikes.
	// The wind (WindWaves.h, WaveGain): per region two wind seas (the one it blows now and the one
	// dying down after a veer, a change of strength or a storm, as a swell), each its height and
	// length; the lakes' by their short fetch (LakeGain)
	float river = flow.a;
	float amp = 0.55 * smoothstep(0.5, 6, depth) * (1 - river) * lod;
	float weights[8] = { r0.x, r0.y, r0.z, r0.w, r1.x, r1.y, r1.z, r1.w };
	weights[0] += saturate(1 - dot(r0, 1) - dot(r1, 1));
	offset = float3(0, 0, 0);
	float3 n = float3(0, 1, 0);
	crest = 0;
	float3 cv = float3(0, 0, 0);
	float height = 0;
	// The waves no higher than the water is deep allows (a wave breaks at a height of about
	// three quarters of the depth; here its crests summed over the sets stay under a third of
	// it): with the wind's height alone, a storm sea in a shallow cove had its troughs cut off at
	// the bed, terraces along the depth's octagonal contours with foam on every step, rings
	// round a waterfall's pool, the user's play test 8 of 17.9, 2026-11-30: "Waves from
	// waterfall are MUCH too strong displaced")
	if (amp > 1e-4) {
		float tall = 0;
		[unroll] for (int h = 0; h < 8; h++)
			if (weights[h] > 0.004)
				tall += weights[h] * WaveRegions[h].z * max(lerp(LAKE_WAVES * LakeGain.x, WaveGain[h].x, sea), lerp(LAKE_WAVES * LakeGain.z, WaveGain[h].z, sea));
		float peak = amp * tall * 3.5; // (the five waves' shares and their groups' rise, added up)
		amp *= saturate(0.3 * depth / max(peak, 1e-4));
	}
	if (amp > 1e-4) {
		// (the sea's sets and the lake's each at its own length, blended by the sea's share: the
		// length blended per pixel, the phase k . position hundreds of units out had sheared into
		// tight bands where a river's water meets the sea, the user's play test 10 of 17.9,
		// 2026-12-04: "The blending waves (river to sea) are too high frequency")
		// (loops, not unrolled: 32 copies of the waves had made this shader most of a megabyte)
		[loop] for (int r = 0; r < 8; r++) {
			const float wr0 = weights[r];
			[branch] if (wr0 > 0.004) {
				// the sea's now and dying, the lake's now and dying
				[loop] for (int part = 0; part < 4; part++) {
					const bool ocean = part < 2, dying = (part & 1) != 0;
					const float g0 = ocean ? WaveGain[r].x : LAKE_WAVES * LakeGain.x, g1 = ocean ? WaveGain[r].z : LAKE_WAVES * LakeGain.z;
					const float wr = wr0 * (ocean ? sea : 1 - sea), g = dying ? g1 : g0;
					if (!dying && wr > 0.004 * wr0)
						// (each sea's crests by its share of the height, as the original's one set's)
						height += wr * WaveRegions[r].z * max(g0, g1);
					[branch] if (wr > 0.004 * wr0 && g > 1e-3)
						GerstnerSet(xz, dying ? WaveRegionsB[r].xy : WaveRegions[r].xy, amp * WaveRegions[r].z * g,
							ocean ? (dying ? WaveGain[r].w : WaveGain[r].y) : (dying ? LakeGain.w : LakeGain.y), wr, wr * g / max(g0 + g1, 1e-4), offset, n, crest, cv);
				}
			}
		}
	}
	offset.y = max(offset.y, -0.7 * depth);
	normal = normalize(n);
	// 0 in the troughs, 1 at the highest crests (where the waves add up), none without waves
	float a = amp * height;
	crest = a > 1e-3 ? saturate(0.5 + 0.5 * crest / 1.4) * saturate(a / 0.25) : 0;
	crestVel = cv.z > 1e-4 ? cv.xy / cv.z : float2(0, 0);
}

// How much of the tessellation's detail is left at a point (as HS_LakeConst's factors): the
// waves shrink with it, so that the coarser pieces far out don't show them as jagged triangles
float WaterLod(float3 p)
{
	float d = distance(p, FogCamera.xyz);
	return saturate(1 - (d - WaterFlowParams.w * 0.25) / WaterFlowParams.w);
}

LAKE_OUTPUT VS_LakeTess(float3 Pos : ATTRIB0, float Depth : ATTRIB1)
{
	return VS_Lake(Pos, Depth);
}

// an edge's pieces by its length on the screen (GrassLook.w pixels each): the distance's factors
// alone cut the near water into pieces of a pixel or two, whose quads shaded the costly water's
// pixels many times over (the play test of 2026-11-08: High and Ultra water too slow). Edges
// behind the camera keep the distance's.
float WaterEdgePieces(float3 a, float3 b)
{
	float4 ca = mul(float4(a, 1), Transform), cb = mul(float4(b, 1), Transform);
	float2 d = (ca.xy / max(ca.w, 0.1) - cb.xy / max(cb.w, 0.1)) * GrassLook.z;
	float pieces = length(d) / max(GrassLook.w, 0.5);
	return (GrassLook.w <= 0 || ca.w <= 0.1 || cb.w <= 0.1) ? WaterFlowParams.z : pieces;
}

TESS_FACTORS HS_LakeConst(InputPatch<LAKE_OUTPUT, 3> p)
{
	TESS_FACTORS o;
	float3 m[3] = { 0.5 * (p[1].World + p[2].World), 0.5 * (p[2].World + p[0].World), 0.5 * (p[0].World + p[1].World) };
	const float screen[3] = { WaterEdgePieces(p[1].World, p[2].World), WaterEdgePieces(p[2].World, p[0].World), WaterEdgePieces(p[0].World, p[1].World) };
	o.Edges[0] = clamp(min(WaterFlowParams.z * WaterLod(m[0]), screen[0]), 1, WaterFlowParams.z);
	o.Edges[1] = clamp(min(WaterFlowParams.z * WaterLod(m[1]), screen[1]), 1, WaterFlowParams.z);
	o.Edges[2] = clamp(min(WaterFlowParams.z * WaterLod(m[2]), screen[2]), 1, WaterFlowParams.z);
	o.Inside = max(o.Edges[0], max(o.Edges[1], o.Edges[2]));
	return o;
}

[domain("tri")]
[partitioning("fractional_odd")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(3)]
[patchconstantfunc("HS_LakeConst")]
LAKE_OUTPUT HS_Lake(InputPatch<LAKE_OUTPUT, 3> p, uint i : SV_OutputControlPointID)
{
	return p[i];
}

// how near a sloped stream's course a point lies: 1 within 6 m of its side, 0 from 7.5 m on
// (rivuletTexture's b, a, bilinear between its texels)
float StreamNear(float2 xz)
{
	uint fw, fh;
	rivuletTexture.GetDimensions(fw, fh);
	const float2 p = (xz + BlobParams.w) * BlobParams.yz * float2(fw, fh) - 0.5;
	const int2 i = (int2)floor(p), last = int2(fw, fh) - 1;
	const float2 t = p - i;
	const float2 a = rivuletTexture.Load(int3(clamp(i, 0, last), 0)).ba, b = rivuletTexture.Load(int3(clamp(i + int2(1, 0), 0, last), 0)).ba;
	const float2 c = rivuletTexture.Load(int3(clamp(i + int2(0, 1), 0, last), 0)).ba, d = rivuletTexture.Load(int3(clamp(i + int2(1, 1), 0, last), 0)).ba;
	const float2 m = lerp(lerp(a, b, t.x), lerp(c, d, t.x), t.y);
	return saturate(m.y * 2) * smoothstep(7.5, 6, m.x * 16 - 8);
}

[domain("tri")]
LAKE_OUTPUT DS_Lake(TESS_FACTORS factors, float3 b : SV_DomainLocation, const OutputPatch<LAKE_OUTPUT, 3> p)
{
	LAKE_OUTPUT o;
	float3 pos = p[0].World * b.x + p[1].World * b.y + p[2].World * b.z;
	float nearer = 0;
	// (the water field, BuildWaterField: its level by the field's bilinear between the corners, so the
	// shore where it meets the ground follows a smooth surface, not each triangle's plane: a sawtooth
	// along the tiles' diagonals)
	if (p[0].Normal.x > 0.5) {
		uint fw, fh;
		waterFieldTexture.GetDimensions(fw, fh);
		const float2 g = pos.xz / 5 + TessParams.w;
		const int2 i = clamp((int2)floor(g), 0, int2(fw, fh) - 2);
		const float2 t = saturate(g - i);
		const float4 a = waterFieldTexture.Load(int3(i, 0)), bb = waterFieldTexture.Load(int3(i + int2(1, 0), 0));
		const float4 c = waterFieldTexture.Load(int3(i + int2(0, 1), 0)), d = waterFieldTexture.Load(int3(i + int2(1, 1), 0));
		// (in a tile with water over its ground at some corners, a dry corner stands no higher than
		// the highest of them: a cliff's top corners, held 0.3 m under their ground 15 m up, had
		// pulled the sea's surface at its foot up the face, a slope inside the rock that stood out as
		// humps wherever the drawn cliff sags, the user's play test 18 of 17.9, 2026-12-14: "Still
		// some sort of standing waves there". Tiles all dry or all wet as they were)
		const float tideNow = TideAtCorner(pos, 1);
		float4 lv = float4(a.x + a.w * tideNow, bb.x + bb.w * tideNow, c.x + c.w * tideNow, d.x + d.w * tideNow);
		const bool4 wet = lv > float4(a.z, bb.z, c.z, d.z);
		const float wetTop = max(max(wet.x ? lv.x : -1e30, wet.y ? lv.y : -1e30), max(wet.z ? lv.z : -1e30, wet.w ? lv.w : -1e30));
		const float stream = CliffTile(lv.x, lv.y, lv.z, lv.w) ? 0 : StreamNear(pos.xz);
		if (wetTop > -1e29)
			lv = lerp(min(lv, wetTop), lv, stream);
		pos.y = lerp(lerp(lv.x, lv.y, t.x), lerp(lv.z, lv.w, t.x), t.y);
		// (beside a sloped stream's course its depth is the corners' own, even between them: the drawn
		// ground is a spline, up to a metre off the corners' bilinear in a stream's narrow bed, and
		// had cut the level water in an arc at every tile, SmoothStreamBanks; none where it is deep)
		if (stream > 0) {
			const float even = lerp(lerp(a.z, bb.z, t.x), lerp(c.z, d.z, t.x), t.y);
			pos.y += clamp(SmoothHeight(pos.xz) - even, -1, 1) * stream * smoothstep(1.5, 0.75, pos.y - even);
		}
		// (down a slope drawn up to 0.35 m nearer the eye than it lies, as the falls' sheets are: a
		// stream runs a few hand's breadths deep there, and the drawn ground's relief had stood through
		// it in brown specks and spikes, the user, 2026-12-22)
		nearer = 0.35 * smoothstep(0.1, 0.3, length(float2(lerp(lv.y - lv.x, lv.w - lv.z, t.y), lerp(lv.z - lv.x, lv.w - lv.y, t.x))) / 5);
		// (a tile across a cliff's lip, its corners 3 m and more apart: the upper water flat at its
		// level as far as the ground holds it up, then down the face. Sloped across the tile from its
		// last corner, it had faded out as too steep there, a stream ending square metres short of the
		// edge in a dry spell, its fall's sheet gone, the user's play test 18 of 17.9, W14)
		// (only over a cliff, 6 m and more within the tile as the falls count it, SLOPED_STEP_DROP, and
		// where water stands at two of its top corners: from 3 m on, every tile of a steep stream had
		// been one, its water flat out to the next tile's side and then broken off: stairs down all the
		// rapids, and loose plates over the grass beside them, the user, 2026-12-22: "Water rapids are
		// broken, all of them", "Water on grass - why?")
		const float lipTop = max(max(lv.x, lv.y), max(lv.z, lv.w));
		if (CliffTile(lv.x, lv.y, lv.z, lv.w) && dot(float4(wet && lv > lipTop - 1.5), 1) >= 2 && SmoothHeight(pos.xz) > lipTop - 1.5)
			pos.y = lipTop;
		// (a tile all of whose corners lie dry keeps its water under the drawn ground: the field's
		// bilinear surface between corners held under their ground had stood over the ground's
		// spline where it sags across a step, a pond at the foot of a rock step in dry weather, the
		// user's play test 18 of 17.9, 2026-12-13: "Why is there a puddle of water??")
		if (max(max(a.x - a.z, bb.x - bb.z), max(c.x - c.z, d.x - d.z)) < 0 && a.w + bb.w + c.w + d.w == 0)
			pos.y = min(pos.y, SmoothHeight(pos.xz) - 0.05);
	}
	// the depth from the water level and the terrain's smooth surface: from the tiles' corners
	// it bent at every triangle's edge, and the waves, surf and foam drew a sawtooth along them
	const float over = pos.y - SmoothHeight(pos.xz);
	float depth = max(over, 0);
	// (only water that stands over the ground is drawn nearer the eye: the water field's surface runs on
	// just under the dry ground beside it, and drawn nearer too it had stood out of the slopes, pale
	// tongues beside a stream's spring and a loose patch on a hillside, Tilted Water in flood, 2026-12-25)
	nearer *= smoothstep(0, 0.05, over);
	float3 offset, n;
	float crest;
	float2 crestVel;
	o.Base = pos.xz;
	float4 r0, r1;
	RegionsAtTexel(pos.xz, r0, r1);
	GerstnerWaves(pos.xz, WaveDepth(pos.xz, pos.y, depth), FlowAtTexel(pos.xz), SeaAtTexel(pos.xz), r0, r1, WaterLod(pos), offset, n, crest, crestVel);
	o.Flood = p[0].Flood * b.x + p[1].Flood * b.y + p[2].Flood * b.z;
	// the shallow flood: hardly any waves (by the depth over the ground at the point, which every
	// patch along an edge agrees on: by the patch's own Flood, the flood's quads had moved less than
	// the lake's own beside them, and the two had parted along their shared edges, a hairline crack
	// with the ground showing through, the play test 17 of 17.9, 2026-12-09)
	const float shallowFlood = WeatherParams.z > 0.05 ? saturate(1 - depth / 1.5) * saturate((WeatherParams.z - 0.05) * 4) : 0;
	// (Extend map: the waves settle over the last tiles before the far rings' water, which lies flat:
	// a wave's crest or trough along the edge had left a slit there, the sand showing through)
	float settled = 1;
	if (FarGround.w != 0 && FarArea.z > 0) {
		const float2 outside = max(-pos.xz, pos.xz - FarArea.xy);
		settled = smoothstep(0, 60, FarArea.z - max(outside.x, outside.y));
	}
	pos += offset * settled * (1 - 0.7 * shallowFlood)
		* (1 - MapIceShare(pos)); // (no waves under the ice: the frozen coast had still moved, the user's play test 10 of 17.9, 2026-12-04)
	o.Pos = mul(float4(pos + normalize(FogCamera.xyz - pos) * nearer, 1), Transform);
	o.World = pos;
	o.Depth = depth;
	o.Fog = FogAmount(pos, distance(pos, FogCamera.xyz));
	o.Normal = n;
	o.Crest = crest;
	return o;
}

// The water surface (docs/re/water.md). The original scrolls its texture layers along two wind
// vectors and lights each tile corner with a sun glint off a scrolling field of normals. Here
// per pixel: the map's Water_Surface.tga in two scrolling layers, two layers of a ripple normal
// map, a sun glint, the sky (fog) colour reflected at grazing angles, and more transparency
// where the water is shallow. From RenderSettings::WATER_LOW also: the sky box's colours
// reflected along the view, a darker colour with depth, cloud shadows (on all but the glint)
// and foam along the shore, broken up by the ripples. And with RenderSettings::waterFlow: the
// ripples in three octaves, moving along the map's flow map (rivers downstream into their lake,
// sea or off the map), in two phases half a cycle apart, blended so that neither stretches for
// long; white water where narrow rivers run fast; a sharper sun sparkle.
float2 FlowSlope(float2 ruv, float2 offset)
{
	return (normalTexture.Sample(cloudSampler, ruv + WaterRipples.xy + offset).xy - 0.5)
		+ (normalTexture.Sample(cloudSampler, ruv * 2.3 + WaterRipples.zw + offset * 2.3).yx - 0.5) * 0.6
		+ (normalTexture.Sample(cloudSampler, ruv * 0.43 - WaterRipples.yx + offset * 0.43).xy - 0.5) * 0.35;
}

// The same with the ripple map's derivatives given (inside branches)
float2 RippleGrad(float2 uv, float2 dx, float2 dy) { return normalTexture.SampleGrad(cloudSampler, uv, dx, dy).xy - 0.5; }
float2 FlowSlopeGrad(float2 ruv, float2 offset, float2 dx, float2 dy)
{
	return RippleGrad(ruv + WaterRipples.xy + offset, dx, dy)
		+ RippleGrad(ruv * 2.3 + WaterRipples.zw + offset * 2.3, dx * 2.3, dy * 2.3).yx * 0.6
		+ RippleGrad(ruv * 0.43 - WaterRipples.yx + offset * 0.43, dx * 0.43, dy * 0.43) * 0.35;
}

// Slight refraction (Low and High): the ground under the water seen through it, shifted by the
// surface's slope, more in deeper water. The water's own colour goes over it by its alpha;
// both are graded and fogged (the frame behind it already is), so the result is opaque.
float4 WithRefraction(float4 svpos, float3 n, float depth, float3 waterGraded, float alpha)
{
	if (WaterParams.w == 0)
		return float4(waterGraded, alpha);
	float2 size;
	sceneTexture.GetDimensions(size.x, size.y);
	// (shifted and blurred by the water's alpha too: the flood faded out over its edge had still
	// drawn the ground there shifted and blurred, a pale haze where no water shows)
	const float seen = saturate(alpha * 2);
	float2 suv = svpos.xy / size + n.xz * (0.03 * saturate(depth / 1.5) * seen);
	// (what the shifted pixel shows must lie behind the water's surface: else the shore and the
	// hills were drawn into the water in jagged shards, close to the camera most; 0: no depth copy)
	float bd = depthTexture.Load(int3(saturate(suv) * size, 0));
	if (bd > 0 && bd < svpos.z)
		suv = svpos.xy / size;
	// blurred with the depth, as water scatters the light from the bed (up to 6 pixels; a
	// sharp bed showed its tiles' edges through clear rivers)
	float2 r = saturate(depth / 3) * 6 * seen / size;
	float3 behind = (sceneTexture.Sample(inpSampler, saturate(suv)).rgb * 2
		+ sceneTexture.Sample(inpSampler, saturate(suv + float2(r.x, r.y * 0.4))).rgb
		+ sceneTexture.Sample(inpSampler, saturate(suv + float2(-r.x * 0.4, r.y))).rgb
		+ sceneTexture.Sample(inpSampler, saturate(suv + float2(-r.x, -r.y * 0.4))).rgb
		+ sceneTexture.Sample(inpSampler, saturate(suv + float2(r.x * 0.4, -r.y))).rgb) / 6;
	// (and itself out as the water fades out: opaque, faded water had drawn the copied frame over
	// what came after it, a dark plate over a sea fall's sheet, the user's play test 11 of 17.9,
	// 2026-12-05)
	return float4(lerp(behind, waterGraded, alpha), saturate(alpha * 6));
}

// The sky seen along a reflected ray (from Low): the sky box as DiligentSkyRenderer draws it
// (sky_front.tga towards +z, sky_right.tga towards +x), fading into the fog colour over its
// lowest rows as the original's; without the sky box its mean colours above and at the horizon
float3 SkyAlong(float3 r)
{
	// the physical sky: the live sky's colours (the sky box isn't what is drawn)
	if (FogSky[48].w != 0)
		return SkyReflect(r);
	if (fmod(WaterMode.z, 2) == 0)
		return WaterSkyUp.w != 0 ? lerp(WaterSkyHorizon.rgb * FogRatioDir(r), WaterSkyUp.rgb, saturate(r.y)) : FogTintDir(r);
	float a = r.z, b = r.x, c = max(r.y, 0);
	float horizontal = sqrt(a * a + b * b);
	float t = c / max(horizontal, 1e-6);
	float fog = t <= 1.0 / 81 ? 1 : t <= 4.0 / 81 ? lerp(1, 1 - 40.0 / 255, (t - 1.0 / 81) / (3.0 / 81))
		: t <= 9.0 / 81 ? lerp(1 - 40.0 / 255, 1 - 180.0 / 255, (t - 4.0 / 81) / (5.0 / 81))
		: t <= 16.0 / 81 ? lerp(1 - 180.0 / 255, 0, (t - 9.0 / 81) / (7.0 / 81)) : 0;
	float3 tex;
	if (c >= max(abs(a), abs(b)))
		tex = skyTop.SampleLevel(cloudSampler, float2(0.5 + 0.5 * b / c, 0.5 + 0.5 * a / c), 0).rgb;
	else if (abs(a) >= abs(b)) {
		if (a > 0) tex = skyFront.SampleLevel(inpSampler, float2(0.5 + 0.5 * b / a, 0.5 - 0.5 * c / a), 0).rgb;
		else       tex = skyBack.SampleLevel(inpSampler, float2(0.5 + 0.5 * b / a, 0.5 + 0.5 * c / a), 0).rgb;
	}
	else {
		if (b > 0) tex = skyRight.SampleLevel(inpSampler, float2(0.5 - 0.5 * a / b, 0.5 - 0.5 * c / b), 0).rgb;
		else       tex = skyLeft.SampleLevel(inpSampler, float2(0.5 - 0.5 * a / b, 0.5 + 0.5 * c / b), 0).rgb;
	}
	return lerp(tex, FogTintDir(r), fog);
}

// The clouds in the water's mirror (RenderSettings::cloudReflections; the physical sky with its
// volumetric clouds, CloudLightColour.w): the live sky's rings (SkyReflect) hold the sky greyed
// evenly by the clouds' mean cover, no clouds' shapes, as the volumetric clouds are marched for
// the screen's own view only. Here the mirror ray from world goes up to the cloud layer and takes
// the cover there (CloudCover, as the ground's shadows: the same clouds, drifting with them).
// The rings' colour m is split back into the clear sky and the clouds' colour (as the sky
// renderer mixed them, CloudReflSun / CloudReflDir), and mixed again by that cover: white
// clouds over the deep blue between them, thick ones darker beneath. Far out towards the horizon
// (the clouds smaller than a pixel) and below it, the rings' mean as before.
float3 WaterCloudsAlong(float3 world, float3 r, float3 m)
{
	if (CloudLightColour.w == 0 || FogSky[48].w == 0 || r.y < 0.005)
		return m;
	// The clouds' lower part, what is seen of them from below; down to the horizon, as the sky
	// draws them. Looked up along the ray halfway to the flat water's mirror ray: the full
	// ripples scattered the clouds into a fine grey noise (the waves still sway and break them).
	float3 v = normalize(world - FogCamera.xyz);
	float3 rc = normalize(lerp(r, float3(v.x, abs(v.y), v.z), 0.5));
	float t = max(CloudShape.z + CloudShape.w * 0.3 - world.y, 1) / max(rc.y, 0.005);
	float near = exp(-t / 25000) * smoothstep(0.005, 0.04, min(r.y, rc.y));
	if (near < 0.02)
		return m;
	float2 xz = world.xz + rc.xz * t;
	CloudAt(xz);
	float lod = log2(max(t * 0.0012 / max(r.y, 0.05) * 256 * CloudScale.x, 1)) + 0.5;
	float cc = CloudCover(xz, lod);
	// (as the sky's clouds: they form where the cover is over about a quarter, the 3D shape's cells
	// cutting their edges, here the cover noise's own cells; an overcast's relief all over, a
	// storm's low deck in its thin parts too, the towers)
	float cells = cloudNoise.SampleLevel(cloudNoiseSampler, xz * CloudScale.y + CloudWind.zw, lod).b;
	float dens = lerp(smoothstep(0.2, 0.5, cc + (cells - 0.5) * 0.25), cc, saturate((cShape.x - 0.55) / 0.25));
	dens = lerp(dens, saturate(cc * 1.4), cWeather.y);
	if (CloudStorm.x > 0) {
		float4 st = StormStage();
		float2 cb = StormCells(xz, 0.9, lod, st.w * 0.05);
		dens = max(dens, max(cb.x, cb.y * 0.75 * st.z) * st.y * StormRegion(cWeather.y));
	}
	// the rings' grey by the height (DiligentSkyRenderer: 0.5 at 4 degrees, 0.7 at 22, 0.85 at 50,
	// 0.8 at the zenith) times their cover
	float e = asin(saturate(r.y)) * 57.29578;
	float g = e < 22 ? lerp(0.5, 0.7, saturate((e - 4) / 18)) : e < 50 ? lerp(0.7, 0.85, (e - 22) / 28) : lerp(0.85, 0.8, (e - 50) / 40);
	float a = g * CloudReflSun.w;
	// the clouds' colour (the rings'): the sky's grey inside them, the sun's light scattered
	// forward towards it
	float sd = saturate(dot(r, CloudReflDir.xyz));
	float3 sunPart = CloudReflSun.rgb * (0.6 + 0.4 * sd * sd + 0.3 * pow(sd, 8));
	float3 clear = m;
	float3 cloudCol = (dot(m, float3(0.3, 0.59, 0.11)) + m) * CloudReflDir.w + sunPart;
	if (a > 0.01) { // (the clear sky behind the mean: one step back from it)
		clear = max((m - a * cloudCol) / max(1 - a, 0.15), 0);
		cloudCol = (dot(clear, float3(0.3, 0.59, 0.11)) + clear) * CloudReflDir.w + sunPart;
	}
	// thick clouds darker beneath (their shadowed bases), thin ones lighter
	cloudCol *= lerp(1.1, 0.78, saturate(cc * 1.2 - 0.2)) * lerp(1, 0.75, cWeather.y);
	// (the difference from the rings' mean twice as strong: the water mirrors a tenth of the sky
	// or less at the game's views, and the clouds at their own brightness hardly showed in it, a
	// level or two; now they read as they do in a photograph of a lake)
	float3 shaped = max(m + (lerp(clear, cloudCol, saturate(dens) * 0.95) - m) * 2.2, 0);
	if (CloudLightColour.w > 1.5) // (the test hook WKBAI_CLOUD_REFLECT_TEST: the clouds in green, the gaps in red, the cover in blue)
		return float3(1 - dens, dens, saturate(cc * 2)) * 3;
	return lerp(m, shaped, near);
}
// The sky along r from the water at world: SkyAlong with the clouds (WaterCloudsAlong)
float3 SkyAlongAt(float3 world, float3 r)
{
	return WaterCloudsAlong(world, r, SkyAlong(r));
}

// Reflections (from Low): the frame behind the water seen along the reflected ray. The ray
// is marched in world units, the steps growing with the distance (jittered per pixel), and
// projected; it hits where it passes behind the depth in the frame (by less than its step).
// Medium and up refine a hit by halving the last step. rgb: what is seen, a: how sure (fading
// towards the screen's edges and the ray's end, none for the sky or off the screen).
float4 ScreenReflection(float4 svpos, float3 world, float3 r)
{
	if (ReflectParams.x == 0 || WaterParams.w == 0 || r.y < -0.2)
		return float4(0, 0, 0, 0);
	float2 size;
	sceneTexture.GetDimensions(size.x, size.y);
	const int steps = (int)ReflectParams.x;
	// (at least as far as the water is from the camera: far water had reached only 140 units,
	// short of the far land's mountains it should mirror, the play test of 2026-11-12)
	const float reach = max(ReflectParams.w, distance(world, FogCamera.xyz));
	float jitter = frac(52.9829189 * frac(dot(svpos.xy, float2(0.06711056, 0.00583715))));
	float tPrev = 0;
	// (three samples running on the sky: the ray climbs the screen into the sky, where nothing
	// lies further on; the open sea's rays all went the whole way, the play test of 2026-11-08)
	int skyRun = 0;
	[loop] for (int i = 1; i <= steps; i++) {
		float k = (i - 1 + jitter) / steps;
		float t = 0.4 + reach * k * k;
		float3 q = world + r * t;
		// (under the surface the ray would find the bed: no reflection)
		if (q.y < world.y - 0.2)
			break;
		float4 clip = mul(float4(q, 1), Transform);
		if (clip.w <= 0.05)
			break;
		float2 uv = clip.xy / clip.w * float2(0.5, -0.5) + 0.5;
		if (any(uv < 0) || any(uv > 1))
			break;
		float d = depthTexture.Load(int3(uv * size, 0));
		skyRun = d >= 1 ? skyRun + 1 : 0;
		if (skyRun >= 3)
			break;
		float sceneZ = ReflectParams.z / (d - ReflectParams.y);
		float behind = clip.w - sceneZ;
		if (d < 1 && behind > 0 && behind < max(1.5, (t - tPrev) * 2)) {
			// refine between the last two points
			float lo = tPrev, hi = t;
			[loop] for (int j = 0; j < (int)WaterMode.x; j++) {
				float m = 0.5 * (lo + hi);
				float4 c = mul(float4(world + r * m, 1), Transform);
				float2 u = c.xy / c.w * float2(0.5, -0.5) + 0.5;
				float dm = depthTexture.Load(int3(saturate(u) * size, 0));
				if (c.w > ReflectParams.z / (dm - ReflectParams.y))
					hi = m;
				else
					lo = m;
			}
			float4 c = mul(float4(world + r * hi, 1), Transform);
			uv = saturate(c.xy / c.w * float2(0.5, -0.5) + 0.5);
			float2 edge = min(uv, 1 - uv);
			float sure = saturate(min(edge.x, edge.y) * 12) * saturate((1 - hi / reach) * 4);
			return float4(sceneTexture.SampleLevel(inpSampler, uv, 0).rgb, sure);
		}
		tPrev = t;
	}
	return float4(0, 0, 0, 0);
}

// The water's: with the ray-traced reflections the terrain's shadow on its surface
// (rtWaterSunTexture), not the mask's, which holds the bed under it (the shallows took the
// bed's shadow, the rest none: a dark rim along a bank in shadow, the user's play test 18 of
// 17.9, 2026-12-09); depth: how deep the water is, for the mask's use without them
float RtWaterSun(float4 pos, float depth)
{
	if (WaterMode.w < 1.5)
		return lerp(RtSunMask(pos), 1, smoothstep(0.1, 0.6, depth));
	uint w, h;
	rtWaterSunTexture.GetDimensions(w, h);
	if (w < 2)
		return lerp(RtSunMask(pos), 1, smoothstep(0.1, 0.6, depth));
	return (LightMasks.x != 0 && ScreenMasks > 0 ? lerp(1, rtWaterSunTexture.Load(int3(pos.xy, 0)), ScreenMasks) : 1) * FarShadow;
}

// What the water reflects along r: with the ray-traced reflections (RenderSettings::rtReflections)
// the buildings, trees and units the flat water's mirror ray hit (rtReflectTexture, shifted by
// how far the waves and ripples bend r from the flat mirror's), over the screen-space ray's
// result (which still finds the terrain, not in the ray-tracing scene)
float4 WaterReflection(float4 svpos, float3 world, float3 r)
{
	float4 seen = ScreenReflection(svpos, world, r);
	if (WaterMode.w == 0)
		return seen;
	// (the shift on the screen between where the flat mirror's ray and the waves' ray reach,
	// some way out: the world's xz bend added to the screen's uv, a hundredth of it, had left
	// the mirror image still on rippled water, the play test of 2026-11-12)
	float3 v = normalize(world - FogCamera.xyz);
	float3 r0 = float3(v.x, -v.y, v.z);
	float reachOut = clamp(0.3 * distance(world, FogCamera.xyz), 4, 40);
	float4 c1 = mul(float4(world + r * reachOut, 1), Transform), c0 = mul(float4(world + r0 * reachOut, 1), Transform);
	float2 shift = c1.w > 0.05 && c0.w > 0.05 ? (c1.xy / c1.w - c0.xy / c0.w) * float2(0.5, -0.5) : float2(0, 0);
	float2 size;
	rtReflectTexture.GetDimensions(size.x, size.y);
	float4 rt = rtReflectTexture.SampleLevel(inpSampler, saturate(svpos.xy / size + clamp(shift, -0.08, 0.08)), 0);
	return float4(lerp(seen.a > 0 ? seen.rgb : rt.rgb, rt.rgb, rt.a), max(seen.a, rt.a));
}

// The ice over the water (share of it: IceShare). Near the shore (coast: the distance to the land,
// tiles) and in drifts the snow lies on it, so the frozen water goes over into the snowy land
// without a line (the play test of 2026-11-12). Its look by RenderSettings::iceQuality
// (WeatherParams3.z): Low a plain grey-blue with faint cracks, as at first; Medium lit by the sun
// and the sky, mirroring the sky, its surface uneven (the ripple map, frozen) with darker cracks;
// High also the cracks and bubbles inside it, a little under the surface (shifted with the view,
// a parallax), the frame mirrored in it (the water's screen-space ray), a glossy highlight of the
// sun and frost glittering. (Medium and High: a flat surface had looked painted on, the play test
// of 2026-11-13.)
// (shore: the flood's fade at its edge, FloodShore: the ice as opaque as the water's own edge
// allows. Opaque to its last tile, a frozen flood had shown its tiles' steps, the user's play
// test 10 of 17.9, 2026-12-04: "Frozen staircase flood water")
// The light on flat open ground at a point, as the ground and the grass take it (their sun, sky,
// bounce and static shadow terms; PS_Grass): for the ice, so frozen water is lit as the snowy land
// round it. x < 0: no sky light's map (the original's light)
float3 FlatGroundLight(float3 world)
{
	if (SkyOccRegion.w == 0)
		return -1;
	const float3 up = float3(0, 1, 0);
	const float skyVis = SkyVisibility(world, false);
	const float stat = StaticShadowLight(world);
	const float lit = ShadowParams.x != 0 ? saturate((stat - ShadowParams.y) / max(1 - ShadowParams.y, 1e-3)) : 1;
	const float blob = BlobLight(world);
	const float fill = saturate(normalize(float3(-SunDirection.x, 1.3, -SunDirection.z)).y);
	const float3 skyLight = SkyAmbient(up) * skyVis * (0.25 + 0.85 * fill);
	const float3 bounce = GIRegion.w != 0 ? BounceLight(world, up, skyVis)
		: 0.8 * 1.4 * saturate(SunDirection.y) * (1 - skyVis) * SkyOccLight.y * ShadowParams.w;
	const float sunVis = CloudLight(world) * lerp(SkyOccLight.z, 1, lit) * blob * (1 - SkyOccLight.x) * 1.05 * ShadowParams.w;
	return sunVis * saturate(SunDirection.y) + SkyOccLight.x * skyLight * lerp(1, blob, 0.5) + bounce;
}
float4 IceOverAll(float4 c, float3 world, float share, float coast, float4 svpos, float shore)
{
	if (share <= 0)
		return c;
	float q = WeatherParams3.z;
	// the holes artillery broke in it (IceBreakHit: broken plates, their sides, the open water
	// below; IceHoleAt: the new ice thin, cracks beyond)
	float3 hole = 0;
	float2 hit = 0, plate = 0;
	if (IceHoleInfo.x > 0 && NearIceHole(world.xz)) {
		hole = IceHoleAt(world.xz);
		hit = IceBreakHit(world, plate);
	}
	if (hit.x > 1.5) {
		// the open water: dark and nearly opaque, as water in ice looks (the water's own
		// transparency had shown the snowy bed under it, as pale as the ice)
		float4 open = float4(lerp(c.rgb, GradeColour(float3(0.035, 0.075, 0.10)), 0.65), max(c.a, 0.94));
		return lerp(c, float4(open.rgb, open.a * shore), share);
	}
	// a plate's side (a wall of clear blue-white ice, darker down towards the water): shaded as the
	// rest of the ice below, its normal facing the eye (it mirrors the sky and, High, the frame)
	const bool wallHit = hit.x > 0.5;
	const float wallDepth = wallHit ? saturate(hit.y / ICE_THICK) : 0;
	if (wallHit) {
		float3 toEye = normalize(FogCamera.xyz - world);
		plate = -normalize(float2(toEye.x, toEye.z) + 1e-4) * 2.5; // (a steep face towards the eye)
	}
	// a broken plate's top: the lower, the wetter and darker; lit along its own slope
	float sunk = wallHit ? 0 : saturate(hit.y / ICE_THICK * 1.6);
	float3 plateN = normalize(float3(-plate.x, 1, -plate.y));
	// the snow on it: along the shore (over its first tile or so, a wandering edge) and in drifts
	float edge = coast + (WeatherNoise(world.xz * 0.21) - 0.5) * 1.2;
	// (the drifts the wider the deeper the snow: in a snowy winter most of the ice lies under it,
	// as the land does, the user's play test 18 of 17.9, 2026-12-15: "Why is the frozen water so
	// dark? All is white and bright but the frozen water is dark")
	// (and a dusting over all of it, thicker in broad, soft drifts: the drifts alone, cut out by a
	// steep threshold on the noise, had laid round white and dark slate patches over the lakes like a
	// camouflage, much darker than the snow round them, the user's play test 18 of 17.9, 2026-12-16,
	// W11: "Ice still seems quite dark during bright environment")
	const float drift = smoothstep(0.25, 0.8, WeatherNoise(world.xz * 0.035 + 7.1) * 0.7 + WeatherNoise(world.xz * 0.11 + 2.3) * 0.3);
	// (coast: on the map's lakes and rivers the callers pass the water's depth too, so the shallow ice
	// along every shore lies under snow, its edge wandering: the ice's own edge, faded out over the
	// last 0.3 m, had followed the field's tiles in a stepped line against the snow, W11)
	float onIce = WeatherParams.x * max(smoothstep(1.5, 0.3, edge), lerp(0.65, 0.9, drift));
	onIce *= (1 - max(hole.y, hole.z * 0.5)) * (1 - 0.75 * sunk) * (wallHit ? 0 : 1);
	// the ice's own colour everywhere (its plates' sides, sunk plates and the new ice too), only
	// darker: wet towards the water line, the new ice thin (the water showing through)
	const float wet = 1 - 0.45 * max(wallDepth, sunk) - 0.55 * hole.y;
	if (q < 0.5) {
		float cracks = WeatherNoise(world.xz * 0.6) * 0.15;
		float3 ice = lerp(float3(0.80, 0.87, 0.93) - cracks, float3(1.0, 1.02, 1.06), onIce);
		ice *= wet * (1 - 0.4 * hole.z);
		ice *= 0.8 + 0.25 * saturate(dot(plateN, normalize(SunDirection))) / max(normalize(SunDirection).y, 0.3);
		return float4(lerp(c.rgb, GradeColour(lerp(ice, FogTint(world), FogAmount(world, distance(world, FogCamera.xyz)))), share), lerp(c.a, shore, share));
	}
	float3 v = normalize(FogCamera.xyz - world);
	float dist = distance(world, FogCamera.xyz);
	float near = saturate(1 - dist / 400);
	// the surface: the ripple map frozen, at two sizes, gentle
	float2 s1 = normalTexture.Sample(cloudSampler, world.xz * 0.045).xy - 0.5;
	float2 s2 = normalTexture.Sample(cloudSampler, world.xz * 0.17 + 0.37).yx - 0.5;
	float2 slope = (s1 * 0.35 + s2 * 0.18) * near - plate;
	float3 n = normalize(float3(slope.x, 1, slope.y));
	// what lies in it: cracks and (High) bubbles, a little under the surface
	float2 inner = world.xz;
	if (q > 1.5)
		inner -= v.xz / max(v.y, 0.15) * 0.3;
	float cn = WeatherNoise(inner * 0.35) * 0.6 + WeatherNoise(inner * 1.1 + 3.3) * 0.4;
	float crack = (1 - smoothstep(0.0, 0.035, abs(cn - 0.5))) * saturate(1 - dist / 300);
	// (pale, as lake ice under a grey sky: grey-white, a little blue, not slate)
	float3 albedo = lerp(float3(0.80, 0.86, 0.92), float3(0.88, 0.92, 0.96), WeatherNoise(world.xz * 0.09));
	albedo *= 1 - 0.35 * crack;
	// (the new ice of a hole closing: dark, the water showing through; the cracks round a hole)
	albedo *= wet * (1 - 0.45 * hole.z);
	if (q > 1.5) {
		float b = WeatherNoise(inner * 2.7 + 1.9);
		albedo = lerp(albedo, float3(0.86, 0.92, 0.97), smoothstep(0.82, 0.9, b) * 0.6 * saturate(1 - dist / 120));
	}
	albedo = lerp(albedo, SnowColour(world, onIce), onIce);
	float cloud = CloudLight(world);
	float3 l = normalize(SunDirection);
	float sun = saturate(dot(n, l)) * cloud;
	// (lit as the open ground round it, FlatGroundLight; without the sky light's map by the white
	// water's light, its brightness only. A fixed 0.42 of ambient had left it a dark slate under a
	// snowy sky beside the white land, play test 18 of 17.9, W7/W8; the white water's light, with
	// a low winter sun's warmth in it, had turned it brown)
	const float3 ground = FlatGroundLight(world);
	float3 lit = ground.x >= 0 ? albedo * ground * (0.9 + 0.2 * saturate(dot(n, l)))
		: albedo * dot(WhiteWaterLit(1), float3(0.299, 0.587, 0.114)) * lerp(1, cloud, 0.5) * (0.8 + 0.45 * sun);
	// the sky in it and (High) the frame along the mirror ray (smooth ice mirrors; snow does not)
	float3 r = reflect(-v, n);
	float fresnel = (0.03 + 0.97 * pow(1 - saturate(dot(n, v)), 5)) * (1 - onIce);
	float3 mirror = SkyAlongAt(world, r) * lerp(1, cloud, 0.5);
	if (q > 1.5) {
		float4 seen = ScreenReflection(svpos, world, r);
		mirror = lerp(mirror, seen.rgb, seen.a);
		fresnel = max(fresnel, 0.12 * seen.a * (1 - onIce));
	}
	lit = lerp(lit, mirror, saturate(fresnel * 0.7));
	if (q > 1.5) {
		lit += pow(saturate(dot(r, l)), 220) * 1.2 * cloud * (1 - onIce) * GlintLight() * GlintTint();
		// frost glittering: a facet per small cell, as the snow's glints
		float size = 0.06 * exp2(ceil(log2(max(dist * 0.0006 / 0.06, 1))));
		uint h = IceHash((int2)floor(world.xz / size) + int2(911, 37));
		if ((h >> 24) > 220) {
			float3 facet = normalize(n + float3(((h & 255) / 255.0 - 0.5) * 0.6, 0, (((h >> 8) & 255) / 255.0 - 0.5) * 0.6));
			lit += pow(saturate(dot(facet, normalize(v + l))), 160) * 3 * cloud * saturate(l.y * 20 + 0.2) * saturate(1 - dist / 600) * GlintLight() * GlintTint();
		}
	}
	// (in the haze as the land round it: unhazed, the far ice had stood out dark from the white
	// distance, W11)
	return float4(lerp(c.rgb, GradeColour(lerp(lit, FogTint(world), FogAmount(world, dist))), share), lerp(c.a, shore, share));
}
// the ice's edge: faded out over its last 0.3 m of depth, as the water's own edge fades in the
// shallows. Opaque to the water mesh's end, the frozen rivers and the sea's frozen coast had shown
// the tiles' staircase where the mesh ends with the ground a little under the water, the user's
// play test 18 of 17.9, 2026-12-15: "Frozen coast is bad as well"
float IceEdge(float depth) { return smoothstep(0.0, 0.3, depth); }
// (the water wholly faded out drawn not at all: its depth had hidden what is drawn after it, a
// sea fall's sheet, behind a dark plate of the frame copied under the water, the user's play test
// 11 of 17.9, 2026-12-05)
float4 IceOver(float4 c, float3 world, float share, float coast, float4 svpos, float shore = 1)
{
	const float4 r = IceOverAll(c, world, share, coast, svpos, shore);
	if (r.a < 0.004)
		discard;
	return r;
}

// The far sea: High water's open sea as it looks from afar (PS_LakeHigh, deep, its waves smaller
// than a pixel): the deep body with a little of the water texture, lit by the sun through the
// surface, under the sky along the mirror ray by Fresnel, the sun's highlight. Its normal: a few
// broad ripples (the ripple map at a third of its scale, two layers), fading out with the
// distance (a flat blue surface, the play test of 2026-11-10). Far out it mirrors the sky wholly
// at the grazing view, as the sea does towards the horizon, so it meets the sky in the sky's own
// colours, dawn's and dusk's too. Ungraded, unfogged. With the water's binding: the water
// texture, the ripple map and the sky box (PS_FarSea, and the near water at the near ring's end).
// What it mirrors of the frame: traced here (PS_FarSea, drawn after the frame's copy) or the near
// water's own (seenIn).
// The sun's (or the moon's) path on the sea far out, where the waves are smaller than a pixel:
// not a mirror's single highlight (the far sea's had been: the reflection a point that vanished
// as soon as it moved out from the near water, at sunset, the user's play test of 2026-11-28)
// but the glitter of all the wave faces a pixel holds, the Cox-Munk slope distribution (variance
// 0.003 + 0.00512 U, U the wind's speed in m/s), its peak where the half way between the view
// and the light stands upright: the long column of a low sun. v towards the eye, l the light.
float SunPath(float3 v, float3 l, float3 world)
{
	float windU = WindParams.z > 0 ? WindParams.z * 20 : 5;
	float s2 = 0.003 + 0.00512 * windU;
	// The wave faces the ripple map resolves at this pixel bend the surface (normal mapping):
	// two layers drifting against each other, squeezed along the view (short streaks across
	// it, as a low sun's path breaks up), scaled to the sea's slopes. What the map does not
	// resolve (its mips average the slopes away far out) stays the distribution's spread, so
	// the total slope variance is the wind's: glints flickering near the shore, the even glow
	// of the horizon far out. (A steady column had not looked like water, the user's play test
	// of 2026-11-28.)
	float2 across = normalize(float2(-v.z, v.x) + 1e-4), along = float2(across.y, -across.x);
	float2 p = float2(dot(world.xz, across), dot(world.xz, along) * 2.5) * 0.09;
	// (three mip levels sharper than the screen asks: the glints shimmer on out to the horizon
	// instead of averaging into a steady stripe; their flicker is the glitter's own)
	// (back to the plain filtering where a pixel covers more than a texel or two: sharpened there,
	// the map had aliased into vertical stripes and blocks at the horizon, a blocky glare square
	// at a low sun, the user's play test 7 of 17.9, 2026-11-29)
	float bias = -3 * saturate(1.5 - length(fwidth(p)) * 256 * 0.5);
	float2 ma = normalTexture.SampleBias(cloudSampler, p + WaterRipples.xy * 1.7, bias).xy - 0.5;
	float2 mb = normalTexture.SampleBias(cloudSampler, p * 1.37 + WaterRipples.zw * 2.3 + 0.37, bias).yx - 0.5;
	float2 slope = (ma + mb * 0.7) * sqrt(s2) * 1.5;
	float2 sxz = slope.x * across + slope.y * along;
	float3 n = normalize(float3(-sxz.x, 1, -sxz.y));
	// (with the sun low, a wider, brighter path: the sun's light is many times the sky's, and its
	// path runs long and bright over a rough sea at sunset; narrow and dim it had read as no
	// reflection at all, the user's play test 7 of 17.9, 2026-11-29)
	float low = smoothstep(0.25, 0.05, l.y);
	// (not widened with the sun low: the path as wide as a fresh breeze's sea makes it, no wider;
	// widened it had run broader than the sun's disc, the user's play test 8: "Size of water glint
	// does not correlate with sun size")
	float rest = max(s2 - dot(slope, slope), s2 * 0.3);
	float3 hv = normalize(v + l);
	float c = max(dot(hv, n), 1e-2);
	float c2 = c * c;
	float slopes = exp(-(1 - c2) / (c2 * rest)) / (3.14159 * rest * c2 * c2);
	float hf = 0.02 + 0.98 * pow(1 - saturate(dot(hv, v)), 5);
	// (not capped flat: the glints' differences show, a steady white stripe had hidden them)
	return min(slopes * hf / (4 * max(v.y, 0.06)) * 0.035 * lerp(1, 1.6, low), lerp(1.6, 2.2, low)) * step(-0.02, l.y);
}

// The sun's glint on the water, through the haze and fog as the sun's disc itself is (the water's
// colour fogged, the glint less: the sun's reflection had gone in the evening haze with the sun
// still shining over the horizon, the user's play test 7 of 17.9, 2026-11-29: "Sun reflection
// gone way before the sun has set!!"). FarSeaColour leaves its glint here for its callers.
static float3 sFarGlint = float3(0, 0, 0);
float3 GlintThroughFog(float3 glint, float fog) { return glint * fog * 0.75; }
// what the mirrored scene takes of the glint: none with the sun low (the reflected rays skim the
// horizon and find the far land and sea in the frame, which do not stand in front of the sun)
float GlintSeen(float seenA, float3 l) { return 1 - seenA * 0.7 * smoothstep(0.03, 0.15, l.y); }

// The far sea's ripples (their slope, about -1 to 1): the ripple map at the scale a pixel can hold,
// twice as coarse with every doubling of the pixel's footprint, blended between two such scales,
// so they stay as fine on the screen out to the horizon and drift with the wind at a wave's pace
// (longer waves faster). At one scale they had aliased into a grid of lines running to the horizon
// (the user's play test of 2026-11-28); weakened against that, they broke off in a line where the
// near water ends, a flat dark band beyond it (the play test of 2026-12-20: "waves end rather
// abruptly in far land").
float2 FarRipples(float2 xz)
{
	const float scale = WaterParams.z * 0.33;
	const float2 ddxXz = ddx(xz), ddyXz = ddy(xz);
	const float2 gx = ddxXz * scale, gy = ddyXz * scale;
	// (by the footprint's short side, or an eighth of its long one, which the anisotropic filter
	// takes in: by the long one, seen from higher up the ripples had smeared into broad bands)
	float a = length(gx), b = length(gy);
	float oct = clamp(log2(max(max(min(a, b), max(a, b) / 8), 1e-6) * 40), 0, 7);
	float o0 = floor(oct);
	// (the two wind seas the near waves are, WaveBuffer: each its own way, fixed while it shows, the
	// new one growing as the old one dies down. By the wind's way now, times the clock, the whole
	// pattern had slid sideways as the wind veered, and its ripples lay every way whatever the wind,
	// the user, 2026-12-22: "Far land waves sometimes do not follow the wind direction")
	const float2 gains = float2(WaveGain[0].x, WaveGain[0].z);
	float2 slope = 0;
	[loop] for (int sea = 0; sea < 2; sea++) {
		const float share = gains.x + gains.y > 1e-3 ? gains[sea] / (gains.x + gains.y) : 1 - sea;
		if (share < 0.01)
			continue;
		const float2 way = sea ? WaveRegionsB[0].xy : WaveRegions[0].xy;
		[unroll] for (int k = 0; k < 2; k++) {
			// (each scale's two layers a little off the wind to either side, their crests drawn out
			// across their way, bent and made stronger and weaker by broad gusts: lying alike, the
			// map's repeats had shown as rows of scales from high up; and no stronger than the near
			// water's waves, which average out over a pixel there)
			const float o = o0 + k, m = exp2(-o) * scale;
			const float run = GrassParams.z * 3 * exp2(0.5 * o);
			float s1, c1, s2, c2;
			sincos(0.32 + 0.12 * sin(o * 2.1), s1, c1);
			sincos(-0.45 + 0.12 * sin(o * 1.3 + 2), s2, c2);
			const float2 w1 = float2(way.x * c1 - way.y * s1, way.x * s1 + way.y * c1), w2 = float2(way.x * c2 - way.y * s2, way.x * s2 + way.y * c2);
			// (the frame along the layer's way and across it)
			const float2x2 r1 = float2x2(w1, float2(-w1.y, w1.x) * 0.5) * m, r2 = float2x2(w2, float2(-w2.y, w2.x) * 0.5) * m * 1.73;
			const float2 px = ddxXz, py = ddyXz;
			const float2 gust = normalTexture.SampleGrad(cloudSampler, mul(r2, xz) * 0.11 - float2(frac(run * m * 0.095), 0), mul(r2, px) * 0.11, mul(r2, py) * 0.11).xy - 0.5;
			// (and patches of the map each moved to another place on it, as the near water's ripples
			// are, PS_LakeHigh: at the finest settings its repeats had still shown as a fine lattice)
			float4 unused;
			const float place = WaveNoise(mul(r1, xz) * 0.16 + o * 7.7, unused).x * 7;
			const float pi = floor(place), pf = smoothstep(0.15, 0.85, place - pi);
			const float2 q1 = mul(r1, xz) + gust * 0.8 - float2(frac(run * m), 0), q2 = mul(r2, xz) - gust.yx * 0.8 - float2(frac(run * m * 1.73), 0) + 0.37;
			float2 waves = 0;
			[unroll] for (int j = 0; j < 2; j++) {
				const float2 at = WaveHash(int2(pi + j, 37 + o));
				const float2 h1 = normalTexture.SampleGrad(cloudSampler, q1 + at, mul(r1, px), mul(r1, py)).xy - 0.5;
				const float2 h2 = normalTexture.SampleGrad(cloudSampler, q2 + at.yx, mul(r2, px), mul(r2, py)).xy - 0.5;
				waves += (j ? pf : 1 - pf) * (w1 * h1.x + float2(-w1.y, w1.x) * h1.y * 0.6 + (w2 * h2.x + float2(-w2.y, w2.x) * h2.y * 0.6) * 0.6);
			}
			slope += share * (k ? oct - o0 : 1 - (oct - o0)) * 0.5 * saturate(0.85 + gust.x * 1.5) * waves / sqrt(pf * pf + (1 - pf) * (1 - pf));
		}
	}
	return slope;
}

float3 FarSeaColour(float3 world, float4 svpos, bool trace, float4 seenIn, float fresh)
{
	float3 v = normalize(FogCamera.xyz - world);
	float3 l = normalize(SunDirection);
	float far = saturate((distance(world, FogCamera.xyz) - 1500) / 10000);
	const float2 ripples = FarRipples(world.xz);
	float2 slope = ripples * 0.4;
	// the wind in it: the ripples as steep as the wind makes them, and the waves too small for a
	// pixel out here as roughness, by the same slope variance as the sun's path (SunPath). Seen at
	// a grazing angle the faces turned to the viewer fill the view (the others hide behind them),
	// so the sea mirrors the sky higher up, and less of it, and the mirror image of the land breaks
	// up. The same calm mirror in any wind, it had lain flat beyond the near water's storm waves,
	// the user's play test of 2026-12-20: "the reflection in far land is completely undisturbed
	// even when the wind is strong".
	float windU = WindParams.z > 0 ? WindParams.z * 20 : 5;
	float rough = smoothstep(2, 14, windU) * (1 - 0.6 * fresh);
	slope *= lerp(1, 1.8, rough);
	float sigma = sqrt(max(0.5 * (0.003 + 0.00512 * windU) - dot(slope, slope), 0));
	slope += v.xz / max(length(v.xz), 1e-3) * sigma * 0.2 * rough * saturate(1 - v.y / max(3 * sigma, 1e-3));
	float3 n = normalize(float3(slope.x, 1, slope.y));
	float cloud = CloudLight(world);
	float2 uv = world.xz * WaterParams.y;
	float3 tex = 0.5 * (inpTexture.Sample(cloudSampler, uv + WaterLayers.xy).rgb + inpTexture.Sample(cloudSampler, uv + WaterLayers.zw).rgb);
	float3 body = lerp(float3(0.015, 0.15, 0.26), tex * float3(0.55, 0.75, 0.85), 0.25);
	body *= (0.6 + 0.4 * saturate(l.y)) * cloud * (0.9 + 0.25 * (slope.x + slope.y));
	// (the waves' tilt towards the viewer near the seam, where they still show; none far out)
	float fresnel = 0.02 + 0.98 * pow(1 - saturate(dot(n, v) + 0.06 * (1 - far)), 5);
	float3 r = reflect(-v, n);
	r.y = abs(r.y);
	float3 sky = SkyAlongAt(world, r) * lerp(1, cloud, 0.5);
	// (the far land's mountains mirrored in it: it had mirrored the sky alone, the play test of
	// 2026-11-12)
	float4 seen = trace ? ScreenReflection(svpos, world, r) : seenIn;
	// (the frame's mirror image less far out, where its few steps at the grazing view drew the
	// clouds as stretched blocks)
	seen.a *= (1 - 0.6 * far) * (1 - 0.8 * rough);
	sky = lerp(sky, seen.rgb, seen.a);
	float glint = max(pow(saturate(dot(r, l)), 160) * 0.45, SunPath(v, l, world)) * cloud * GlintSeen(seen.a, l) * GlintLight();
	sFarGlint = GlintColour(glint);
	// (a flood's mud on the rivers out there too: they had stayed blue, the play test of 2026-11-12)
	body = MuddyWater(body, fresh);
	// (whitecaps out there too: flecks on the steepest fronts, as many as the wind makes)
	const float2 capWay = WaveGain[0].x >= WaveGain[0].z ? WaveRegions[0].xy : WaveRegionsB[0].xy;
	const float capsBy = WhitecapsBy(windU, 0);
	const float capLean = lerp(0.36, 0.13, capsBy);
	const float caps = smoothstep(capLean, capLean + 0.16, dot(ripples, capWay)) * smoothstep(0, 0.08, capsBy) * 0.8 * (1 - fresh) * (1 - 0.7 * far);
	body = lerp(body, max(ThickFoam(float3(0.92, 0.95, 0.97) * WhiteWaterLit(1) * lerp(1, cloud, 0.5), 1.45), body), caps);
	fresnel *= 1 - caps;
	// (linear lighting: the sea's own light and the sky's it mirrors summed in linear light, as the
	// near water's, which fades into this)
	return Unlin(lerp(Lin(body), Lin(sky), fresnel * lerp(0.8, 1.0, far) * (1 - 0.6 * WeatherParams2.y * fresh))) + sFarGlint;
}
// Extend map: how far into the near ring's last part a world position is (its water goes over
// into the far sea's look there, its ground into the far rings' plain colours, so they meet
// without a line), 0 to 1
float NearToFarSea(float3 world)
{
	if (FarGround.w == 0 || FarArea.z <= 0)
		return 0;
	float2 outside = max(-world.xz, world.xz - FarArea.xy);
	return smoothstep(0.45, 0.97, max(outside.x, outside.y) / FarArea.z);
}
// the textures' fade towards the far rings' colours: over nearly the whole near ring (its last
// 55% had looked abrupt, the play test of 2026-11-11)
float NearTexFade(float3 world)
{
	if (FarGround.w == 0 || FarArea.z <= 0)
		return 0;
	float2 outside = max(-world.xz, world.xz - FarArea.xy);
	return smoothstep(0.08, 0.97, max(outside.x, outside.y) / FarArea.z);
}
#ifndef TINT_WATER // (tests: WKB_WATER_TINT)
#define TINT_WATER(c, f) (c)
#endif
// The plain water (Original, Very low and Low) before the ice: its colour and alpha at each of its
// levels. The ice is laid over it once, in PS_Lake: written out at each of these returns, the ice's
// code was compiled three times, and FXC took 296 s for this shader alone at a new player's first
// start (67 s with the one call).
float4 PlainWaterSeen(LAKE_OUTPUT input)
{
	float2 uv = input.World.xz * WaterParams.y;
	if (WaterParams.x > 1.5) {
		// the Original level (RE repository, docs/re/water.md; Two_textures_per_pass_water_surface,
		// 0x5F4190): two layers of Water_Surface.tga, half the texture per tile, each scrolled along
		// its wind with the surge, averaged, under the landscape's light at the tile corners (the
		// flat ground's: the sun's height, at least a third) times the cloud value; half
		// transparent, fogged. No ripples, glint, sky or depth.
		float3 otex = 0.5 * (inpTexture.Sample(cloudSampler, uv + WaterLayers.xy).rgb + inpTexture.Sample(cloudSampler, uv + WaterLayers.zw).rgb);
		// the texture's faint noise (a few levels out of 255) stretched around its mean (the
		// smallest mip), so that the two layers drifting across each other show as they do in
		// the original; and twice the light, as the landscape's colour stage, which brings the
		// sea to the brightness of the other levels
		float3 omean = inpTexture.SampleLevel(cloudSampler, float2(0.5, 0.5), 12).rgb;
		float3 grain = max(1 + (otex / max(omean, 1e-3) - 1) * 3.0, 0);
		// the shallow colour (the texture's mean) to the deep one (LakeColour) with the depth,
		// and large soft patches drifting across: the original's grid of random normals, read at
		// the tile corners, here the ripple map at a coarse scale on the normal field's wind
		float2 puv = input.World.xz * 0.006 + WaterRipples.xy * 0.15;
		float drift = normalTexture.Sample(cloudSampler, puv).x + normalTexture.Sample(cloudSampler, puv * 0.47 + 0.31).y
			- normalTexture.SampleLevel(cloudSampler, float2(0.5, 0.5), 12).x - normalTexture.SampleLevel(cloudSampler, float2(0.5, 0.5), 12).y;
		float deep = saturate(saturate(input.Depth / 6) * 0.9 + drift * 1.5);
		otex = lerp(omean, LakeColour.rgb, deep) * grain;
		float olight = 2.0 * max(SunDirection.y, 1.0 / 3.0) * CloudLight(input.World);
		return float4(GradeColour(lerp(otex * olight, FogTint(input.World), input.Fog)), PlainWaterAlpha(input.Flood, input.Depth, input.World));
	}
	float3 tex = 0.5 * (inpTexture.Sample(cloudSampler, uv + WaterLayers.xy).rgb + inpTexture.Sample(cloudSampler, uv + WaterLayers.zw).rgb);
	float2 ruv = input.World.xz * WaterParams.z;
	float2 slope = normalTexture.Sample(cloudSampler, ruv + WaterRipples.xy).xy + normalTexture.Sample(cloudSampler, ruv * 1.7 + WaterRipples.zw).yx;
	float rush = 0, river = 0, swellPhase = 0, swell = 0, rapids = 0;
	if (WaterFlowParams.x != 0 && WaterSkyUp.w != 0) {
		float4 f = flowTexture.Sample(inpSampler, (input.World.xz + BlobParams.w) * BlobParams.yz);
		float2 fdir = f.xy * 2 - 1;
		// (a sloped river's rapids: up to three and a half times as fast, all rushing)
		rapids = saturate((rapidsTexture.Sample(inpSampler, (input.World.xz + BlobParams.w) * BlobParams.yz).r - 0.1) / 0.9);
		float2 flow = fdir * f.z * WaterFlowParams.y * FloodFlow() * (1 + 2.5 * rapids); // units per second
		river = f.a;
		rush = max(f.z * saturate(length(fdir) * 1.5) * river * min(FloodFlow(), 1.5), rapids * 1.6);
		const float cycle = 2.0;
		float p0 = frac(FlowClock() / cycle), p1 = frac(FlowClock() / cycle + 0.5);
		float w0 = 1 - abs(2 * p0 - 1);
		float2 off0 = -flow * (p0 * cycle) * WaterParams.z, off1 = -flow * (p1 * cycle) * WaterParams.z;
		// the river look: finer, smaller ripples carried by the current. (Not turned along the
		// flow: turning the world-scale ripple coordinates tore the texture wherever the direction
		// changed, and stretching them drew streaks.)
		float2 along = normalize(fdir + float2(1e-4, 0));
		float2 sRiver = (FlowSlope(ruv * 1.8, off0 * 1.8) * w0 + FlowSlope(ruv * 1.8, off1 * 1.8) * (1 - w0)) * 0.55;
		// the sea's (and a lake's) look: larger waves, and a swell rolling in over the shallows
		// towards the shore (bands along the depth's contours, as waves follow the bed)
		float2 sSea = (FlowSlope(ruv * 0.7, off0 * 0.7) * w0 + FlowSlope(ruv * 0.7, off1 * 0.7) * (1 - w0)) * 0.8;
		swellPhase = input.Depth * 2.2 + GrassParams.z * 1.3;
		swell = saturate(1 - input.Depth / 5) * saturate(input.Depth * 3) * (1 - river)
			* seaTexture.Sample(inpSampler, (input.World.xz + BlobParams.w) * BlobParams.yz); // at sea only
		sSea -= along * cos(swellPhase) * swell * 0.55;
		float2 s = lerp(sSea, sRiver, river);
		slope = s * 0.9 + 1; // as the two-sample sum: centred on 1
		// the texture moves half as far: at its larger scale the full shift smeared it
		float2 tuv0 = uv - flow * (p0 * cycle) * WaterParams.y * 0.5, tuv1 = uv - flow * (p1 * cycle) * WaterParams.y * 0.5;
		tex = lerp(inpTexture.Sample(cloudSampler, tuv1 + WaterLayers.xy).rgb, inpTexture.Sample(cloudSampler, tuv0 + WaterLayers.xy).rgb, w0) * 0.5
			+ 0.5 * inpTexture.Sample(cloudSampler, uv + WaterLayers.zw).rgb;
	}
	float3 n = normalize(float3(slope.x - 1, 1, slope.y - 1));
	float3 v = normalize(FogCamera.xyz - input.World);
	float3 r = reflect(-v, n);
	float glint = pow(saturate(dot(r, SunDirection)), 64) * 0.7 + pow(saturate(dot(r, SunDirection)), 3) * 0.06;
	if (WaterFlowParams.x != 0 && WaterSkyUp.w != 0)
		glint += pow(saturate(dot(r, SunDirection)), 600) * 1.5;
	// the ray-traced shadows on the sun's glint and its light on the water (a third left)
	const float rtSun = WaterMode.w > 1.5 ? RtWaterSun(input.Pos, 0) : RtSunMask(input.Pos);
	glint *= rtSun * GlintLight();
	float fresnel = 0.02 + 0.98 * pow(1 - saturate(dot(n, v)), 5);
	float3 sky = FogColor.rgb;
	float foam = 0;
	if (WaterSkyUp.w != 0) {
		sky = SkyAlongAt(input.World, r);
		tex *= lerp(1.0, float3(0.55, 0.7, 0.8), saturate(input.Depth / 6));
		float cloud = CloudLight(input.World) * lerp(0.35, 1, rtSun);
		tex *= cloud;
		sky *= lerp(1, cloud, 0.5);
		// foam: a band where the water is shallower than 0.8 units, its edge moved by the ripples
		// (with the flow map, in the sea only where it is shallower than 0.5)
		float edge = input.Depth + (slope.x + slope.y - 2) * 0.35;
		foam = saturate(1 - edge / 0.8) * saturate(input.Depth * 4) * 0.55;
		if (WaterFlowParams.x != 0) // the sea's broad shallows: foam only right at the waterline
			foam *= lerp(saturate(1 - input.Depth / 0.5), 1, river);
		// white water where a narrow river runs fast, on the ripples' crests
		foam = max(foam, saturate((slope.x + slope.y - 2) * 3 - 0.6) * rush * rush * 0.35);
		// rapids: broken white water all over, the more the steeper
		// (thinning out over the last 15 cm to the waterline: all white, it had drawn a hard edge)
		foam = max(foam, saturate((slope.x + slope.y - 2) * 2.5 + rapids * 1.3 - 0.45) * rapids * 0.85 * saturate(input.Depth / 0.15));
		// the swell breaking: foam on its crests in the last 1.2 units of depth
		foam = max(foam, saturate((sin(swellPhase) - 0.7) * 4) * saturate(1 - input.Depth / 0.8) * swell * 0.7);
		foam *= 1 - 0.85 * saturate(input.Flood * 2 - 1); // still water over the fields: no surf ring at its edge
		// open water darker and bluer farther out
		tex *= lerp(float3(1, 1, 1), float3(0.8, 0.9, 1.0), (1 - river) * saturate(input.Depth / 10) * WaterFlowParams.x);
	}
	tex = MuddyWater(tex, FreshShare(river, input.World));
	float3 glintC = GlintColour(glint);
	// (linear lighting: the water's own light and the sky's it mirrors summed in linear light)
	const float3 waterSeen = Unlin(lerp(Lin(tex), Lin(sky), fresnel * 0.6));
	float3 c = lerp(waterSeen, max(float3(0.92, 0.95, 0.97) * WhiteWaterLit(1), waterSeen * 1.35 + 0.01), foam) + glintC; // (never darker than its water: PS_LakeHigh)
	float alpha = saturate(lerp(0.3, 0.8, saturate(input.Depth / 3)) + fresnel * 0.3 + glint + foam);
	alpha = lerp(alpha, max(alpha, 0.92 * smoothstep(0.0, 0.4, input.Depth)), WeatherParams2.y * FreshShare(river, input.World)); // muddy water is opaque (as the Ultra water's below)
	float4 seen = float4(0, 0, 0, 0);
	if (WaterSkyUp.w != 0) {
		seen = WaterReflection(input.Pos, input.World, r);
		float share = seen.a * max(fresnel * 0.6, 0.3) * (1 - foam);
		c = Unlin(lerp(Lin(c), Lin(seen.rgb), share));
		alpha = max(alpha, share);
	}
	alpha *= FloodShore(input.Flood, input.Depth, input.World);
	// Extend map: towards the near ring's end, the far sea's look (no line where they meet)
	float toFar = NearToFarSea(input.World);
	if (toFar > 0) {
		c = lerp(c, FarSeaColour(input.World, input.Pos, false, seen, FreshShare(river, input.World)), toFar);
		alpha = lerp(alpha, 1, toFar);
	}
	float3 hazeGlint = GlintThroughFog(lerp(glintC, sFarGlint, toFar), input.Fog);
	if (WaterSkyUp.w != 0)
		return WithRefraction(input.Pos, n, input.Depth, GradeColour(lerp(c, FogTint(input.World), input.Fog) + hazeGlint), alpha);
	return float4(GradeColour(lerp(c, FogTint(input.World), input.Fog) + hazeGlint), alpha);
}

float4 PS_Lake(LAKE_OUTPUT input) : SV_Target
{
	// from Low up, the depth from the terrain's smooth surface (not bent at the triangles' edges)
	if (WaterSkyUp.w != 0 || input.Flood > 0.5)
		input.Depth = max(input.World.y - SmoothHeight(input.World.xz), 0);
	if ((WeatherParams.z < 0 || input.Flood > 0.5) && input.World.y < SmoothHeight(input.World.xz))
		discard;
	if (WaterParams.x == 0)
		return TINT_WATER(float4(GradeColour(lerp(LakeColour.rgb, FogTint(input.World), input.Fog)), PlainWaterAlpha(input.Flood, input.Depth, input.World)), input.Flood);
	return TINT_WATER(IceOver(PlainWaterSeen(input), input.World, MapIceShare(input.World), min(MapCoast(input.World), input.Depth * 0.5), input.Pos, FloodShore(input.Flood, input.Depth, input.World) * IceEdge(input.Depth)), input.Flood);
}

// The rivers' ripples at (s, d): s the distance to the mouth along the channel, d the distance
// to the bank. Small, round waves (the same scale along and across; drawn out along the flow
// their ridges caught the sun as white lines, which no river has), in two sizes. Slopes along
// and across.
float2 RiverSlope(float s, float d, float2 dx, float2 dy)
{
	float2 c = RippleGrad(float2(s, d) * 0.09 + float2(0.71, 0.13), dx * 0.09, dy * 0.09);
	float2 a = RippleGrad(float2(s, d) * 0.22, dx * 0.22, dy * 0.22);
	float2 b = RippleGrad(float2(s, d) * 0.5 + float2(0.31, 0.63), dx * 0.5, dy * 0.5).yx;
	return c * 0.8 + a + b * 0.5;
}

float RiverNoise(float2 uv, float2 dx, float2 dy)
{
	return saturate(length(RippleGrad(uv, dx, dy)) * 2.5);
}

// High water's pixels: the waves' normal with finer ripples on it (carried by the flow), the
// sky and sun as on Low, and foam on the crests and in the surf, broken up by the ripple map
// The surf and the swash with the lobby's wind (WaveRegions[0].w): on the shores the waves run
// onto (their way against the way to the shore, from the coast distance's slope) and as strong as
// the waves are there (the regions' heights by the wind, WaveGain); a shore in the lee, or a calm,
// only a thin lap at the waterline. Without the wind as before (1, 1). The user's play test of
// 2026-11-28: the shore waves had run in on every shore, whatever the wind.
float2 ShoreSurf(float2 base, float2 tuv, out float2 wayOut)
{
	wayOut = WindParams.z > 0 ? WindParams.xy : float2(0.8, 0.6);
	if (WaveRegions[0].w <= 0)
		return float2(1, 1);
	float4 r0 = waveRegions0.SampleLevel(inpSampler, tuv, 0), r1 = waveRegions1.SampleLevel(inpSampler, tuv, 0);
	float weights[8] = { r0.x, r0.y, r0.z, r0.w, r1.x, r1.y, r1.z, r1.w };
	weights[0] += saturate(1 - dot(r0, 1) - dot(r1, 1));
	float2 way = float2(0, 0);
	float height = 0;
	[unroll] for (int r = 0; r < 8; r++) {
		way += weights[r] * (WaveGain[r].x * WaveRegions[r].xy + WaveGain[r].z * WaveRegionsB[r].xy);
		height += weights[r] * max(WaveGain[r].x, WaveGain[r].z) * WaveRegions[r].z;
	}
	// the way to the shore: down the coast distance (larger out at sea)
	float du = 2.5 * BlobParams.y, dv = 2.5 * BlobParams.z;
	float2 g = float2(coastTexture.SampleLevel(inpSampler, tuv + float2(du, 0), 0) - coastTexture.SampleLevel(inpSampler, tuv - float2(du, 0), 0),
		coastTexture.SampleLevel(inpSampler, tuv + float2(0, dv), 0) - coastTexture.SampleLevel(inpSampler, tuv - float2(0, dv), 0));
	float facing = dot(g, g) > 1e-8 && dot(way, way) > 1e-6 ? dot(normalize(way), -normalize(g)) : 0;
	if (dot(way, way) > 1e-6)
		wayOut = way;
	float exposed = smoothstep(-0.05, 0.5, facing);
	float strength = saturate(height) * (0.6 + 0.4 * saturate(height - 1));
	return float2(exposed * strength * 1.15, lerp(0.25, 1, exposed * saturate(height)));
}

float4 PS_LakeHigh(LAKE_OUTPUT input) : SV_Target
{
	float2 base = input.Base;
	float depth = input.Depth;
	if (WaterMode.y != 0 || input.Flood > 0.5) // Medium (and the flood): the depth from the terrain's smooth surface
		depth = max(input.World.y - SmoothHeight(base), 0);
	// (in the shallows and on the rings round the water, the depth per pixel from the drawn
	// ground too: the corners' depth, interpolated over a ring's tile whose outer corners lie on
	// the ground, had drawn the swash and the banks' foam in tile-long dashes, stepped, the user's
	// play test 14 of 17.9, 2026-12-06: "Staircases of a new kind")
	else
		depth = lerp(max(input.World.y - SmoothHeight(base), 0), depth, input.Flood < -0.5 ? 0 : saturate((input.Depth - 1.0) / 1.5));
	if (input.Flood > 0.5 && input.World.y < SmoothHeight(base) - 0.05)
		discard;
	float4 f = flowTexture.Sample(inpSampler, (base + BlobParams.w) * BlobParams.yz);
	float2 fdir = f.xy * 2 - 1;
	float river = f.a;
	float sea = seaTexture.Sample(inpSampler, (base + BlobParams.w) * BlobParams.yz);
	// (a flood's water over the land a river's as far as it rose from one: the flow map's river is
	// per tile, its edge in the tiles' steps along the old bank, and the flooded strip beside it had
	// been drawn as a lake's still water, paler, its own ripples and sun path, a stepped line between,
	// the user's play test 18 of 17.9, 2026-12-16, W9: "why is the river coastline differently
	// shaded?". The most river round the point out to three tiles, weighed by the flood's share.)
	if (input.Flood > 0.01 && river < 0.99) {
		const float2 fuvR = (base + BlobParams.w) * BlobParams.yz;
		float near = 0;
		[unroll] for (int k = 0; k < 8; k++) {
			const float a = k * 0.7853982;
			const float2 d = float2(cos(a), sin(a)) * BlobParams.yz;
			near = max(near, max(flowTexture.SampleLevel(inpSampler, fuvR + d * 7, 0).a, flowTexture.SampleLevel(inpSampler, fuvR + d * 14, 0).a));
		}
		river = max(river, near * saturate(input.Flood));
	}
	// the waves' normal and crest again here, per pixel, from the same function (per vertex
	// they were faceted)
	float3 offset, wn;
	float crest;
	float2 crestVel;
	float2 tuv = (base + BlobParams.w) * BlobParams.yz;
	GerstnerWaves(base, WaveDepth(base, input.World.y, depth), f, sea, waveRegions0.Sample(inpSampler, tuv), waveRegions1.Sample(inpSampler, tuv), WaterLod(input.World), offset, wn, crest, crestVel);
	// fine ripples on them, drifting with the wind: the sparkles
	// (not one sheet of the ripple map, which repeats every few units: patches of it, each moved to
	// another place on the map by a broad noise and blended into the next, as strong in the blend as
	// in the patches; and stronger and weaker by gusts, darker and lighter stretches of water)
	const float2 ruv = base * WaterParams.z * 3.0;
	const float2 baseDx = ddx(base), baseDy = ddy(base);
	const float2 ruvDx = baseDx * WaterParams.z * 3.0, ruvDy = baseDy * WaterParams.z * 3.0;
	float2 seaDetail;
	{
		float4 unused;
		const float place = WaveNoise(base / 17, unused).x * 7;
		const float pi = floor(place), pf = smoothstep(0.15, 0.85, place - pi);
		const float2 pa = WaveHash(int2(pi, 71)) * 5, pb = WaveHash(int2(pi + 1, 71)) * 5;
		const float2 ra = FlowSlopeGrad(ruv, pa, ruvDx, ruvDy) * 0.3 + RippleGrad(ruv * 3.7 + WaterRipples.zw * 4 + pa, ruvDx * 3.7, ruvDy * 3.7) * 0.22;
		const float2 rb = FlowSlopeGrad(ruv, pb, ruvDx, ruvDy) * 0.3 + RippleGrad(ruv * 3.7 + WaterRipples.zw * 4 + pb, ruvDx * 3.7, ruvDy * 3.7) * 0.22;
		const float2 gustWay = dot(WindParams.xy, WindParams.xy) > 1e-6 ? normalize(WindParams.xy) : float2(0.95, 0.32);
		const float gust = WaveNoise(base / 70 - gustWay * (GrassParams.z * 0.03), unused).x * 0.65 + WaveNoise(base / 23 - gustWay * (GrassParams.z * 0.06) + 5.3, unused).x * 0.35;
		seaDetail = lerp(ra, rb, pf) / sqrt(pf * pf + (1 - pf) * (1 - pf)) * lerp(0.6, 1.4, gust);
	}
	// the rivers' own look (BuildRiverField): ripples laid along the channel, following its
	// bends from bank to bank, carried downstream by the current (faster where narrower), in
	// two phases half a cycle apart so that speed changes along it never stretch them for long
	float4 rf = riverTexture.Sample(inpSampler, (base + BlobParams.w) * BlobParams.yz);
	float2 along = dot(rf.zw, rf.zw) > 0.01 ? normalize(rf.zw) : float2(1, 0);
	float2 across = float2(-along.y, along.x);
	// the current by the river's width: 3.5 units a second where it is 8 wide or less,
	// slowing to 0.6 where it is 50 wide and more
	float halfWidth = max(riverWidth.Sample(inpSampler, (base + BlobParams.w) * BlobParams.yz), 1.5);
	// (for the current, the width over 6 units round: the speed by the exact width changed along
	// its octagonal contours across a pool, and the ripples carried at those speeds sheared into
	// rings round them, play test 5 of 17.9)
	float2 wuv = (base + BlobParams.w) * BlobParams.yz, wstep = 6.0 * BlobParams.yz;
	float wideWidth = max((riverWidth.Sample(inpSampler, wuv) * 2 + riverWidth.Sample(inpSampler, wuv + float2(wstep.x, 0)) + riverWidth.Sample(inpSampler, wuv - float2(wstep.x, 0))
		+ riverWidth.Sample(inpSampler, wuv + float2(0, wstep.y)) + riverWidth.Sample(inpSampler, wuv - float2(0, wstep.y))) / 6, 1.5);
	float tight = saturate((17 - halfWidth) / 11); // 1 where it is 12 units wide or less, 0 from 34
	// a sloped river's rapids (SlopedRapids): faster, up to three and a half times, and tight
	float2 rapidsMark = rapidsTexture.Sample(inpSampler, (base + BlobParams.w) * BlobParams.yz).rg;
	float slopedMark = rapidsMark.r, designed = rapidsMark.g * 12.75;
	float sloped = smoothstep(0.0, 0.1, slopedMark), rapids = saturate((slopedMark - 0.1) / 0.9);
	// (under a flood that drowns them, no rapids: their white water had ended at the tiles' sides
	// against the flood's still water, steps along the drowned stream, the user's play test 15 of
	// 17.9, 2026-12-06: "Flood produces hard edges/staircases again!")
	{
		// (nor out in the sea: a delta's course runs on under it, sloped on the map, and had drawn its
		// own depth there, a lighter, clearer V with straight edges 200 m out from the mouth, the user's
		// play test 18 of 17.9, W13)
		const float drowned = (1 - DrownedRapids(input.World)) * (1 - sea);
		sloped *= drowned;
		rapids *= drowned;
		slopedMark *= drowned;
	}
	// a sloped river's waterline from the terrain's smooth surface at each pixel: the corners'
	// depth had drawn its edge in a zigzag along the triangles (Fallen City play test 4)
	if (sloped > 0.01)
		depth = lerp(depth, max(input.World.y - SmoothHeight(base), 0), sloped);
	// The map's designed current (its waterway's speed, m/s = units a second) where it has one,
	// steeper stretches still a little faster; else the current by the river's width
	// (blended over the soft edge of the designed water, not switched: per tile, the switch had
	// drawn the tiles with a designed current as octagons of other ripples, play test 5 of 17.9)
	float current = lerp(clamp(14.0 / wideWidth, 0.6, 3.5) * (1 + 2.5 * rapids), max(designed, 0.2) * (1 + rapids), saturate(designed / 0.3));
	current *= WaterFlowParams.x * FloodFlow(); // units per second
	// the ripples' drift: the same without the rapids' speed-up. Carried at speeds that change
	// from place to place, the ripples shear along the lines of equal speed in every cycle: where
	// the rapids' speed ran out into a pool, rings round its inlet, and circles in the rapids (the
	// user's play test 6 of 17.9, 2026-11-29: "You are still drawing circles in rapids, not some
	// indication of flow"). The rapids get their own streaks below, at one speed.
	// (one speed on undesigned water, not by its width: speeds changing from place to place
	// shear the ripples into marks, the user's play test 7 of 17.9: "water disturbances still in
	// the streams")
	float rippleDrift = lerp(1.6, max(designed, 0.2), saturate(designed / 0.3)) * WaterFlowParams.x * FloodFlow();
	// (a fast designed river: as tight and broken as rapids, from 2 m/s on)
	tight = max(tight, max(rapids, saturate((designed - 2) / 3)));
	const float rcycle = 3.0;
	float q0 = frac(FlowClock() / rcycle), q1 = frac(FlowClock() / rcycle + 0.5);
	float v0 = 1 - abs(2 * q0 - 1);
	float s0 = rf.x + rippleDrift * q0 * rcycle, s1 = rf.x + rippleDrift * q1 * rcycle + 7.3;
	// (all of the running water's ripples only where some shows: over the open sea they had been
	// worked out for every pixel and thrown away. No implicit derivatives inside the branch.)
	const bool runs = river * (1 - sea) > 0 || sloped > 0;
	const float2 rfDx = ddx(rf.xy), rfDy = ddy(rf.xy);
	const float perUnit = max(length(baseDx) + length(baseDy), 1e-4);
	const float turn = (length(ddx(along)) + length(ddy(along))) / perUnit;
	const float fl = length(fdir);
	const float2 fway = fdir / max(fl, 1e-4);
	// (the flow map's own way down to where it all but ends: beside dry tiles the filter only
	// shortens it, it does not turn it. Blended to the channel's way below half its length as the
	// ripples above, it passed through nothing at a bank, where BuildRiverField's way points up
	// the stream or across it, and the streaks smeared along it wound into a swirl beside the
	// bank's straight edge, the play test 15 of 17.9, 2026-12-07: "a straight hard edge with a
	// swirl beside it at one end of a rapids sheet". The channel's way turned to the flow's side
	// first, so the blend never passes through nothing.)
	float2 dn = lerp(dot(along, fway) < 0 ? -along : along, fway, smoothstep(0.0, 0.05, fl));
	dn /= max(length(dn), 1e-4);
	// (not where the flow turns within a few metres, in the pool at a fall's or a rapid's foot: the
	// streaks along it had curled into white arcs there, the user's play test 17 of 17.9, 2026-12-08,
	// flood: "a swirl at the foot of the fall"; the turn per world unit from the pixel derivatives,
	// out from a radius of 8 units down to 5)
	const float flowTurn = (length(ddx(dn)) + length(ddy(dn))) / perUnit;
	// (and faded out from a gentler turn: carried 10 units along a way that turns, the streaks on
	// either side of a bend had parted along a seam, the user's play test 18 of 17.9, 2026-12-13:
	// "Rapids above that fall show strange edges")
	const float unswirled = saturate((0.12 - flowTurn) / 0.06);
	float2 riverDetail = 0, rs1 = 0, rs2 = 0;
	float rclump = 0.5, bankNoise = 0;
	[branch] if (runs) {
	const float2 rs = RiverSlope(s0, rf.y, rfDx, rfDy) * v0 + RiverSlope(s1, rf.y, rfDx, rfDy) * (1 - v0);
	const float2 fine = RippleGrad(ruv * 3.7 + WaterRipples.zw * 4, ruvDx * 3.7, ruvDy * 3.7);
	// (the user, Tribes Unite: star bursts and a herringbone on the rivers. The ripples had been
	// laid along the channel's coordinates: the distance to the mouth fans out from a point where
	// a river widens or branches meet, and the distance to the banks folds at the middle. Now
	// they are the sea's ripples in world space, carried downstream at the current's speed, in
	// the same two phases. At the flow map's speed alone, up to 1.3 units a second, they hardly
	// moved: "flowing rivers don't work anymore".)
	// Drawn out into streaks along the current, as running water looks (and as the channel
	// ripples were): each sample the mean of three, 1.2 units apart downstream (no turned
	// coordinates, which had torn or fanned). Round ripples at the 0.6 units a second of a wide
	// river looked like standing water (the user, still static), so at least 1.2 there.
	// (from the flow's way to the channel's where the flow fades out, blended, not switched at a
	// tenth: where the tiles' flows cancel, the switch had cut octagons of other ripples into a
	// pool, sharp-edged, the user's play test 5 of 17.9, 2026-11-29)
	float2 downstream = lerp(along, fway, smoothstep(0.1, 0.5, fl));
	// (and along the banks near them: the way along the nearest bank, across the slope of the
	// distance to it, turned downstream, from the banks in to half the way to the middle. The flow
	// map follows the waterway's course, and where the banks wind round a straighter course its
	// ripples and streaks had run straight across the bends, the user's play test 16 of 17.9,
	// 2026-12-07: "Shader texture does not follow the shape of the river")
	{
		const float2 fuv = (base + BlobParams.w) * BlobParams.yz, fst = 1.25 * BlobParams.yz;
		const float2 bg = float2(riverTexture.SampleLevel(inpSampler, fuv + float2(fst.x, 0), 0).y - riverTexture.SampleLevel(inpSampler, fuv - float2(fst.x, 0), 0).y,
			riverTexture.SampleLevel(inpSampler, fuv + float2(0, fst.y), 0).y - riverTexture.SampleLevel(inpSampler, fuv - float2(0, fst.y), 0).y) / 2.5;
		float2 bankWay = float2(-bg.y, bg.x) / max(length(bg), 1e-4);
		bankWay = dot(bankWay, downstream) < 0 ? -bankWay : bankWay;
		// (on wide water only, 12 units and more: down a narrow stream the bank distance's slope turns
		// from cell to cell, and the rapids' streaks along it had marbled into swirls)
		const float nearBank = saturate(1.5 - 2 * rf.y / max(halfWidth, 1.5)) * smoothstep(0.3, 0.7, length(bg)) * saturate((halfWidth - 6) / 3) * (1 - sloped);
		downstream = normalize(lerp(downstream, bankWay, nearBank * 0.85) + 1e-5);
	}
	float2 rflow = downstream * max(rippleDrift, 1.2 * WaterFlowParams.x);
	float2 roff0 = -rflow * (q0 * rcycle) * WaterParams.z * 3.0, roff1 = -rflow * (q1 * rcycle) * WaterParams.z * 3.0;
	float2 streak = downstream * 1.2 * WaterParams.z * 3.0;
	float2 carried = (FlowSlopeGrad(ruv - streak, roff0, ruvDx, ruvDy) + FlowSlopeGrad(ruv, roff0, ruvDx, ruvDy) + FlowSlopeGrad(ruv + streak, roff0, ruvDx, ruvDy)) / 3 * v0
		+ (FlowSlopeGrad(ruv - streak, roff1, ruvDx, ruvDy) + FlowSlopeGrad(ruv, roff1, ruvDx, ruvDy) + FlowSlopeGrad(ruv + streak, roff1, ruvDx, ruvDy)) / 3 * (1 - v0);
	// The channel ripples (laid along the channel, following its bends, carried downstream: the
	// rivers' look the user wants back) where the channel's field is clean, the carried streaks
	// where it is not: where its direction turns fast (where a river widens or branches meet:
	// the star bursts) and along the middle, where the distance to the banks folds (the
	// herringbone). The turn per world unit from the pixel derivatives.
	float2 channel = (rs.x * along + rs.y * across) * 0.5;
	// (and not where the channel widens into a pool: the distance along it, measured over the
	// tiles, has octagonal rings there round its inlet, play test 5 of 17.9)
	float clean = saturate(1 - (turn - 0.04) * 10) * saturate((halfWidth - rf.y) / 3) * smoothstep(0.1, 0.3, length(rf.zw)) * saturate((14 - halfWidth) / 6);
	riverDetail = lerp(carried * 0.6 + fine * 0.15, channel, clean);
	// Rapids: streaks running down the stream, after the waterfall shader the user pointed at
	// (godotshaders.com "Waterfall Shader" by BluePhoenix1, CC0; the technique only, written
	// here): the noise drawn out along the flow and moved down it at one speed, so it never
	// shears into rings. Drawn out by smearing each sample over seven points along the local
	// flow (6 units), moved along it in two phases half a cycle apart: the streaks follow the
	// stream round its bends. (Its first version turned the world's coordinates into the flow's
	// frame round the map's origin: where the flow turned a little, those coordinates swung by
	// hundreds of units, and the streaks lay across the stream and in arcs, play test 7 of
	// 17.9, 2026-11-29: "Red line is where the flow - and therefore the streaks - should go!")
	// Not its flat colour bands and cut-out edges: the streaks are the surface's slopes, lit,
	// reflecting and refracting as the rest of the water (the user: "realistical, not
	// stylized"), with a finer, faster chop over them.
	const float RAPID_SPEED = 6.5, RAPID_CYCLE = 1.7, RAPID_SMEAR = 0.6; // (finer and shorter: the user, play test 7: "a bit finer/higher res ... the one very long looks too long") // units a second; seconds; units
	float rclk = FlowClock() * WaterFlowParams.x;
	float rp0 = frac(rclk / RAPID_CYCLE), rp1 = frac(rclk / RAPID_CYCLE + 0.5);
	float rw0 = 1 - abs(2 * rp0 - 1);
	float2 roffA = -dn * (rp0 * RAPID_CYCLE * RAPID_SPEED), roffB = -dn * (rp1 * RAPID_CYCLE * RAPID_SPEED) + float2(17.3, 5.1);
	// (the streaks' coordinates warped and their white water clumped by two octaves of noise carried
	// in the same two phases, at the same speed down the flow: the ripple map repeats every four
	// units, and down a long stream its streaks had stood in the same chevrons at the same spacing
	// all the way, the user's play test 18 of 17.9, 2026-12-12: "The rapids foam has too visible a
	// tiling")
	const float2 rqA = base + roffA, rqB = base + roffB;
	const float2 rwarpA = (ValueNoise2(rqA / 6.3 + 1.9) - 0.5) * 2.2, rwarpB = (ValueNoise2(rqB / 6.3 + 1.9) - 0.5) * 2.2;
	rclump = (ValueNoise2(rqA / 9.0 + 4.4).x * 0.65 + ValueNoise2(rqA / 3.4 + 7.7).y * 0.35) * rw0
		+ (ValueNoise2(rqB / 9.0 + 4.4).x * 0.65 + ValueNoise2(rqB / 3.4 + 7.7).y * 0.35) * (1 - rw0);
	[unroll] for (int rk = -3; rk <= 3; rk++) {
		float2 pk = base + dn * (rk * RAPID_SMEAR);
		rs1 += (RippleGrad((pk + roffA + rwarpA) * 0.24, baseDx * 0.24, baseDy * 0.24)) * rw0
			+ (RippleGrad((pk + roffB + rwarpB) * 0.24, baseDx * 0.24, baseDy * 0.24)) * (1 - rw0);
	}
	rs1 /= 7;
	[unroll] for (int rc = -1; rc <= 1; rc++) {
		float2 pc = base + dn * (rc * 0.3);
		rs2 += (RippleGrad((pc + roffA * 1.4) * 0.6 + 0.37, baseDx * 0.6, baseDy * 0.6).yx) * rw0
			+ (RippleGrad((pc + roffB * 1.4) * 0.6 + 0.61, baseDx * 0.6, baseDy * 0.6).yx) * (1 - rw0);
	}
	rs2 /= 3;
	// (averaged samples are flatter than one: stretched back)
	// (and more relief: the streaks' slopes lit and reflecting, "Normals/height")
	float2 rapidRipple = (rs1 * 3.0 + rs2 * 1.2) * lerp(0.6, 1.25, rclump);
	// (on all sloped water, gentle or steep: the channel's ripples lie across the flow, and down a
	// slope they had read as bands across the stream, rings where it widened; the user, play test
	// 6 of 17.9: "not some indication of flow")
	float rapidShare = sloped * unswirled;
	riverDetail = lerp(riverDetail, rapidRipple * lerp(0.45, 1.1, rapids), rapidShare); // (gentle water: fainter streaks)
	bankNoise = RiverNoise(float2(s0, rf.y) * 0.3, rfDx * 0.3, rfDy * 0.3) * v0 + RiverNoise(float2(s1, rf.y) * 0.3 + 0.5, rfDx * 0.3, rfDy * 0.3) * (1 - v0);
	}
	float2 slope = lerp(seaDetail, riverDetail, river * (1 - sea)); // (the river's carried streaks not out in the sea: the swirl off its mouth)
	float3 n = normalize(wn + float3(slope.x, 0, slope.y));
	float3 v = normalize(FogCamera.xyz - input.World);
	float3 l = normalize(SunDirection);
	float3 r = reflect(-v, n);
	float fresnel = 0.02 + 0.98 * pow(1 - saturate(dot(n, v)), 5);
	// the sun's light: the clouds' shadow and the shadows of what stands between the sun and the
	// water's surface. The ray-traced mask is the depth pre-pass's, which holds the bed under the
	// water, not its surface: at a low sun the bed's own bumps shaded it in tile-sized blocks over
	// the sea (the user's play test of 2026-11-28, "harsh blocky ocean shadows"). So the surface
	// is looked up in the sun's shadow map (four samples a unit apart: soft), and the mask counts
	// only where the water is so shallow that the bed is the surface; a third of the light left.
	float sunSeen = 1;
	if (ShadowParams.x != 0)
		sunSeen = (StaticShadowSample(input.World.xz + float2(0.7, 0.3), input.World.y) + StaticShadowSample(input.World.xz - float2(0.7, 0.3), input.World.y)
			+ StaticShadowSample(input.World.xz + float2(-0.3, 0.7), input.World.y) + StaticShadowSample(input.World.xz + float2(0.3, -0.7), input.World.y)) * 0.25;
	sunSeen *= RtWaterSun(input.Pos, depth);
	float cloud = CloudLight(input.World) * lerp(0.35, 1, sunSeen);
	// (the clouds' and the scene's shadows by as much sun as comes through, GlintLight: under heavy
	// rain's overcast the cover's patches had lain on the flood as darker and lighter blotches with
	// hard edges, 17.9's play test 18 of Fallen City at +2.4 m, 2026-12-12; no sun, no shadows)
	cloud = lerp(1, cloud, lerp(0.3, 1, saturate(GlintLight())));
	// the water's own colour: turquoise in the shallows to a deep blue, a little of the map's
	// water texture, lit by the sun through the surface
	float2 uv = base * WaterParams.y;
	float3 tex = 0.5 * (inpTexture.Sample(cloudSampler, uv + WaterLayers.xy).rgb + inpTexture.Sample(cloudSampler, uv + WaterLayers.zw).rgb);
	// (a flood's water turbid, rivers' and lakes': its colour the same however deep from half a metre
	// on. By the depth, the flooded strips over the land had been drawn in the shallows' light green
	// beside the channels' dark water, their edge the old bank's, stepped along the tiles where the
	// channel is cut, the user's play test 18 of 17.9, 2026-12-16, W9: "why is the river coastline
	// differently shaded?")
	const float turbid = saturate((WeatherParams.z - 0.05) * 4) * FreshShare(river, input.World);
	float3 body = lerp(float3(0.07, 0.38, 0.42), float3(0.015, 0.15, 0.26), smoothstep(0.5, 8, lerp(depth, 8, turbid * smoothstep(0.0, 0.6, depth))));
	body = lerp(body, tex * float3(0.55, 0.75, 0.85), 0.25);
	body *= (0.6 + 0.4 * saturate(dot(wn, l))) * cloud;
	// light through the waves' faces: they glow turquoise as they rise, most against the sun
	float through = crest * saturate(dot(-v, l) * 0.4 + 0.7);
	body = Unlin(Lin(body) + Lin(float3(0.04, 0.32, 0.28) * through * 0.55 * cloud));
	// (rapids: the water full of bubbles where it tumbles, paler and greener, dark in the tongues)
	body = lerp(body, float3(0.2, 0.42, 0.42) * (0.6 + 0.4 * saturate(dot(wn, l))) * cloud, rapids * 0.55 * smoothstep(0.3, 0.75, rclump));
	body = MuddyWater(body, FreshShare(river, input.World));
	float3 rr = reflect(-v, normalize(wn + (n - wn) * 0.35));
	float3 sky = SkyAlongAt(input.World, rr) * lerp(1, cloud, 0.5);
	// the sun: a broad highlight off the waves, many small sparkles off the ripples
	float sw = saturate(dot(reflect(-v, wn), l)), sr = saturate(dot(r, l));
	// (with the sun low, also the sun's path as the far sea draws it: the facets' sparkle alone
	// hardly reaches a sun a few degrees up, and its reflection had gone long before it set, the
	// user's play test 7 of 17.9, 2026-11-29; from 11 degrees down, the near water's own look
	// above that as the user approved it)
	float lowPath = SunPath(v, l, input.World) * smoothstep(0.2, 0.06, l.y) * (1 - 0.7 * river);
	float glint = max(pow(sw, 160) * 0.45 + pow(sr, 1400) * lerp(2.2, 0.5, river), lowPath) * cloud * GlintLight();
	const float2 windWay = WindParams.z > 0 && dot(WindParams.xy, WindParams.xy) > 1e-6 ? normalize(WindParams.xy) : float2(0.8, 0.6);
	// (more of it in some stretches than others, by a slow noise: no regular pattern)
	// (the crests foam at a height that varies by region too, so the rows of whitecaps differ)
	float crestAt = lerp(0.66, 0.82, ValueNoise2(base / 57 + 3.3).x);
	// (whitecaps and surf at sea only: a lake laps at its shore)
	// (the whitecaps' pattern rides with the crests, at their speed along their way, w / k: drifting
	// with the wind at a quarter of the crests' speed, each crest had swept over a pattern that stood
	// nearly still, a whitecap slid forward with it, went out and the next lit up behind it, forward
	// and back over and over, the user's play test 18 of 17.9, 2026-12-12: "Ever since I asked you to
	// make the foam move in the direction of the waves you fucked up the foam". Two layers carried
	// along for a cycle of 12 s each, half a cycle apart, each laid out anew where its whitecaps
	// have died away: no layer is carried far enough to shear, and a whitecap rides its crest for
	// several seconds; with a cycle of 3.6 s each cap had lived a second and a half in place, the
	// user's play test 18 of 17.9, 2026-12-12: "Ocean waves now blink in and out of existence")
	// (each crest whitens only now and then, by a noise of the size of a whitecap: on every crest of
	// the few long waves, the whitecaps had stood in rows of the same blobs over the whole sea, the
	// user's play test 18 of 17.9, 2026-12-09: "Wave foam shader on ocean is equally broken")
	// A whitecap as the sea makes it: the breaker, a dense white lip tumbling down the front of the
	// highest crests, and behind it, up the back of the wave, the foam it leaves, thinning into a
	// torn lace; more and longer of both the harder it blows (none under a gentle breeze). The same
	// noises as before, read twice
	// (the user, 2026-12-22: "the wave crest foam on ocean waves is a bit lacking").
	// The breaker's middle (crestCore) is thick foam, opaque and white; what it leaves is a web of
	// threads with the water between them, that water pale with bubbles (crestMilk): all of one
	// thickness, half the water through it, the caps had been grey at noon (the user, 2026-12-22:
	// "shouldnt wave crests be more white in their center?")
	float crestFoam = 0, crestCore = 0, crestMilk = 0, crestShade = 1;
	const float windU = WindParams.z > 0 ? WindParams.z * 20 : 9;
	const float2 capUv = (base + BlobParams.w) * BlobParams.yz;
	float capNear = smoothstep(150, 25, coastTexture.SampleLevel(inpSampler, capUv, 0) * 255 * 1.25);
	float capsBy = WhitecapsBy(windU, capNear);
	const float capMask = smoothstep(-0.75, 0, crest - crestAt - lerp(0.14, -0.08, capsBy)) * sea * smoothstep(0, 0.06, capsBy);
	const float2 bdx = ddx(base), bdy = ddy(base);
	[branch] if (capMask > 0) {
		const float capCycle = 12.0;
		// (the foam's own texture churning as before play test 17: its noise drifting slowly one way
		// over the world, warped by a slower noise, so the crests run through it and it seems to boil
		// on them; carried with the crests, as the caps are, it had only slid along with them, the
		// user's play test 18 of 17.9, 2026-12-13: "its noise no longer animates like real foam")
		float2 cq = base - float2(0.8, 0.6) * GrassParams.z * 0.6;
		cq += (ValueNoise2(base / 31 + GrassParams.z * 0.02) - 0.5) * 14;
		const float cf = ValueNoise2(cq / 7.0).x * 0.4 + ValueNoise2(cq / 3.1 + 5.3).y * 0.35 + ValueNoise2(cq / 1.3 + 9.7).x * 0.25;
		const float cl = saturate(length(normalTexture.SampleGrad(cloudSampler, cq * 0.21, bdx * 0.21, bdy * 0.21).xy - 0.5) * 3) * 0.5
			+ saturate(length(normalTexture.SampleGrad(cloudSampler, cq * 0.47 + 0.3, bdx * 0.47, bdy * 0.47).xy - 0.5) * 3) * 0.5;
		// (the front of the wave: its normal leans the way it runs)
		const float2 capWay = crestVel / max(length(crestVel), 1e-3);
		const float front = smoothstep(-0.06, 0.08, dot(wn.xz, capWay));
		// (the shores the waves run onto, not those they run away from)
		if (capNear > 0) {
			const float2 cd = 7.5 * BlobParams.yz;
			const float2 cg = float2(coastTexture.SampleLevel(inpSampler, capUv + float2(cd.x, 0), 0) - coastTexture.SampleLevel(inpSampler, capUv - float2(cd.x, 0), 0),
				coastTexture.SampleLevel(inpSampler, capUv + float2(0, cd.y), 0) - coastTexture.SampleLevel(inpSampler, capUv - float2(0, cd.y), 0));
			if (dot(cg, cg) > 1e-10)
				capNear *= smoothstep(-0.4, 0.4, dot(capWay, -normalize(cg)));
			capsBy = WhitecapsBy(windU, capNear);
		}
		const float capAt = crestAt + lerp(0.14, -0.08, capsBy);
		float lip = 0, left = 0;
		[unroll] for (int layer = 0; layer < 2; layer++) {
			const float ct = GrassParams.z / capCycle + layer * 0.5;
			const float cyc = floor(ct), ph = ct - cyc;
			float2 q = base - crestVel * (ph * capCycle) + Hash2(float2(cyc, layer * 17.3)) * 97;
			q += (ValueNoise2(q / 31) - 0.5) * 14;
			const float where = ValueNoise2(q / 11).x * 0.75 + ValueNoise2(q / 4.3 + 2.9).y * 0.25;
			const float capFrom = lerp(0.78, 0.5, capsBy);
			// (rising over a couple of seconds, riding, then dying away slowly: a whitecap's life; the
			// crest's own height, capMask, makes it come and go as its crest does; the foam it leaves
			// outlives the breaker)
			const float rise = smoothstep(0, 0.25, ph);
			lip = max(lip, smoothstep(capFrom, capFrom + 0.16, where) * rise * (1 - smoothstep(0.5, 0.85, ph)));
			left = max(left, smoothstep(capFrom - 0.12, capFrom + 0.2, where) * rise * (1 - smoothstep(0.65, 1, ph)));
		}
		// (the breaker, its edge torn by the noise, thick in the middle)
		lip *= smoothstep(capAt - 0.14, capAt + 0.08, crest + (cf - 0.5) * 0.45) * lerp(0.6, 1, front);
		const float bubbles = ValueNoise2(cq / 0.45 + 3.9).x * 0.6 + ValueNoise2(cq / 0.19 + 6.2).y * 0.4;
		const float torn = cf * 0.6 + cl * 0.25 + bubbles * 0.15;
		crestCore = smoothstep(0.62, 1.0, lip + (torn - 0.45) * 0.9);
		lip = smoothstep(0.3, 0.62, lip * 0.75 + (torn - 0.45) * 1.1) * saturate(lip * 3);
		// (the foam left: threads round cells of clear water, thinner and further apart as it ages
		// down the wave's back, by the ridges of two warped noises)
		const float2 lq = cq + (ValueNoise2(cq / 2.7 + 1.7) - 0.5) * 2.6 + (ValueNoise2(cq / 0.9 + 4.4) - 0.5) * 0.7;
		const float web = max(1 - abs(ValueNoise2(lq / 1.9 + 4.1).x * 2 - 1), (1 - abs(ValueNoise2(lq / 0.8 + 8.3).y * 2 - 1)) * 0.96);
		const float foamPatch = smoothstep(0.25, 0.75, ValueNoise2(base / 45 - windWay * GrassParams.z * 0.015 + 9.7).y);
		const float thin = left * smoothstep(capAt - 0.75, capAt + 0.05, crest) * lerp(1, 0.6, front) * lerp(0.6, 1, foamPatch);
		left = smoothstep(1 - 0.3 * thin, 1.02 - 0.12 * thin, web + (bubbles - 0.5) * 0.12) * saturate(thin * 1.8) * smoothstep(0.3, 0.55, cf + (thin - 0.5) * 0.3);
		crestMilk = saturate(max(thin * 0.6, lip)) * sea;
		crestFoam = max(max(lip * 0.85, crestCore), left * 0.8) * sea;
		crestCore *= sea;
		// (its relief: the bubbles' heaps and the side turned to the sun)
		crestShade = lerp(0.82, 1.12, bubbles) * lerp(0.9, 1.1, front);
	}
	// the surf: bands that run in with the swell where the waves break, 1.2 to 0.15 units deep,
	// and the swash at the waterline
	// (with the lobby's wind: on the shores the waves run onto, as strong as they are, ShoreSurf)
	float2 waveWay;
	float2 surfBy = 1;
	float openShore = 1, surf = 0;
	// (all of it only in the shallows, on the rings and near them: out at sea it never shows)
	float coastD = 0;
	[branch] if (depth < 1.3 || input.Flood < -0.5) {
	surfBy = ShoreSurf(base, tuv, waveWay);
	waveWay = normalize(waveWay + 1e-5);
	// (the bands run in with the waves: along their way too, so where the waves come in at a slant
	// the bands slant and run along the shore with them, and they break into patches carried with
	// the waves; bands along the depth's contours alone had stood in place as straight lines, the
	// user's play test 17 of 17.9, 2026-12-08: "The coastal foam animation does not follow the wind
	// or the waves")
	// (toward the shore and nowhere else, slowly: by the distance from the land as well as the depth,
	// and the waves' way only as far as it runs in; on a flat beach the depth hardly changes, so the
	// waves' way had set the bands' movement, out to sea or along the shore with the wind, and at
	// 1.6 rad/s they had swept a sand beach many metres a second, the user's play test 18 of 17.9,
	// 2026-12-12: "Shore waves still move frentically back and forth". Now a band every 7 s, about
	// a metre a second.)
	float2 shoreIn = float2(0, 0);
	{
		const float du = 2.5 * BlobParams.y, dv = 2.5 * BlobParams.z;
		const float2 cg = float2(coastTexture.SampleLevel(inpSampler, tuv + float2(du, 0), 0) - coastTexture.SampleLevel(inpSampler, tuv - float2(du, 0), 0),
			coastTexture.SampleLevel(inpSampler, tuv + float2(0, dv), 0) - coastTexture.SampleLevel(inpSampler, tuv - float2(0, dv), 0));
		shoreIn = dot(cg, cg) > 1e-10 ? -normalize(cg) : float2(0, 0);
		coastD = coastTexture.SampleLevel(inpSampler, tuv, 0) * 255 * 1.25;
	}
	const float2 wayIn = waveWay - shoreIn * min(dot(waveWay, shoreIn), 0);
	const float surfT = GrassParams.z * 0.9;
	const float surfPhase = depth * 1.5 + coastD * 0.75 + surfT - dot(base, wayIn) * 0.1;
	const float surfPatch = smoothstep(0.15, 0.85, ValueNoise2((base - wayIn * GrassParams.z * 0.45) / 9 + 4.1).x * 0.7 + ValueNoise2((base - wayIn * GrassParams.z * 0.55) / 3.3 + 1.7).y * 0.3);
	surf = saturate((sin(surfPhase) - 0.6) * 2.5) * smoothstep(1.2, 0.5, depth) * smoothstep(0.05, 0.15, depth) * sea * surfBy.x * lerp(0.25, 1, surfPatch);
	// (only on a shore open to the water the waves come over: 15 m out from it, the water lies 8 m
	// and more from any land; in a stream's shallow mouth, its far bank that near, the bands had swept
	// along its length, coming and going, the user's play test 18 of 17.9, 2026-12-09: "What the fuck
	// is wrong with the lake foam???"; nor on a river's water)
	{
		const float du = 2.5 * BlobParams.y, dv = 2.5 * BlobParams.z;
		const float2 cg = float2(coastTexture.SampleLevel(inpSampler, tuv + float2(du, 0), 0) - coastTexture.SampleLevel(inpSampler, tuv - float2(du, 0), 0),
			coastTexture.SampleLevel(inpSampler, tuv + float2(0, dv), 0) - coastTexture.SampleLevel(inpSampler, tuv - float2(0, dv), 0));
		const float2 out15 = dot(cg, cg) > 1e-10 ? normalize(cg) * 15 : float2(0, 0);
		const float open = coastTexture.SampleLevel(inpSampler, tuv + out15 * BlobParams.yz, 0) * 255 * 1.25;
		surf *= smoothstep(5, 9, open) * (1 - river);
		openShore = smoothstep(2, 6, open);
	}
	}
	// (on a ring the water fades out by its outline, ShoreMask, often before the ground comes up to
	// it: the swash and the banks' foam by the depth alone had shown only where the ground did, in
	// dashes along a bank, the rest of its waterline bare, play test 14: "Staircases of a new
	// kind". There the foam keeps to the faded edge too, as if the ground rose to it.)
	const float edgeDepth = input.Flood < -0.5 ? min(depth, max(ShoreMask(input.World) - 0.55, 0) * 1.2) : depth;
	// the waterline laps: it runs up and back with the waves, by a noise carried with them, so it is
	// never the depth's smooth contour (the user's play test 17 of 17.9, 2026-12-08: "Add noisy,
	// animated blending to the shoreline so it is not a perfect line, for both the foam and the
	// water"). How far the water draws back from the ground's line, 0 to 0.2 m of depth; the swash
	// foam rides on the new line.
	// (calmly: a lap every 8 s or so, its noise drifting slowly; at 1.1 rad/s, its noise carried
	// a metre a second and four radians deep in the phase, the line had flickered up and back,
	// play test 18 of 17.9, 2026-12-12)
	// (one line, lapping up the beach and back as a whole every few seconds; the wind only a little
	// faster and higher. Its noise multiplied into the lap's height, fine-grained and carried a third
	// of a metre a second, and the foam on it broken by the drifting whitecap noise, carried with
	// the wind at metres a second, the waterline foam had flickered in dashes running sideways along a
	// lake's shore, the user's play test 18 of 17.9, 2026-12-12: "Lake shore foam has the same
	// problem... it behaves completely wrong". The lap's phase now slides only slowly along the
	// shore, by a broad noise standing almost still.)
	const float windAmt = WindParams.z > 0 ? saturate(WindParams.z) : 0.3;
	float lap = 0;
	[branch] if (edgeDepth < 0.6) {
	const float lapNoise = ValueNoise2(base / 14 + GrassParams.z * 0.004 + 3.7).x;
	// (at one pace: its pace by the wind's strength now, which gusts, times the clock, had jumped its
	// phase with every gust and the line had pulsed on and off, play test 18 of 17.9, 2026-12-13; the
	// wind sets only how far it runs up, lap)
	const float lapRun = 0.5 + 0.5 * sin(GrassParams.z * 0.9 + coastD * 0.25 + lapNoise * 2.5);
	// (not on a flood's edge: lapping over the risen water's edge across the land, it had drawn a
	// scalloped rim along it, the user's play test 18 of 17.9, 2026-12-09: "New wavy pattern on
	// shore.. UGLY!")
	// (and a fine, still noise of a metre or two in it, so the line wanders at that scale over a beach
	// rather than in the ground's tile-sized bulges alone, the user's play test 18 of 17.9,
	// 2026-12-14: "Shore noise is so big scale it looks broken")
	const float lapFine = 0.035 * ValueNoise2(base / 1.6 + 9.1).x + 0.02 * ValueNoise2(base / 0.7 + 3.3).y;
	lap = (abs(input.Flood) < 0.5 || input.Flood < -0.5) && river < 0.5 ? (0.03 + lapFine + lerp(0.09, 0.16, windAmt) * lapRun) * (1 - sloped) * (1 - saturate((WeatherParams.z - 0.05) * 4)) : 0;
	}
	// (within a couple of metres of the waterline, measured across the ground: by the depth alone,
	// over a stream's flat, shallow mouth all of it under 0.25 m, the whole strip had turned white
	// and gone again as the line lapped, bands along its bank, the user's play test 18 of 17.9,
	// 2026-12-09: "What the fuck is wrong with the lake foam???")
	float nearLine;
	float2 edgeGrad = float2(0, 0); // (the depth's slope across the ground: down into the water)
	{
		const float2 wdx = ddx(input.World.xz), wdy = ddy(input.World.xz);
		const float wdet = wdx.x * wdy.y - wdx.y * wdy.x;
		const float ex = ddx(edgeDepth), ey = ddy(edgeDepth);
		const float2 eg = abs(wdet) > 1e-8 ? float2(wdy.y * ex - wdx.y * ey, wdx.x * ey - wdy.x * ex) / wdet : float2(0, 0);
		nearLine = smoothstep(3.0, 1.2, (edgeDepth - lap) / max(length(eg), 0.03));
		edgeGrad = eg;
	}
	// (nor on a small pool of the sea's water left on a beach: its whole rim had foamed, a white ring on
	// the sand, 17.9's view of 3 Player Fallen City, 2026-12-11)
	// (a lake's swash along all its shores, wind or none: by the waves' way only at sea, a lake's
	// shore in the lee of a strong wind had kept a quarter of it, the line all but gone, play test 18
	// of 17.9, 2026-12-13: "on a lake, a gentle swash ... as one continuous line")
	float surfNoise = 0;
	[branch] if (surf > 0) {
	// foam: streaks on the highest crests, broken up by value noise in three octaves, its
	// coordinates warped by a slower noise and drifting with the wind: nothing repeats (the
	// ripple map had, every 24 units, and its shapes showed again and again over a wide sea)
	// (downwind, as fast as the wind blows: drifting one way whatever the wind, the foam had not
	// followed it, the user's play test 17 of 17.9, 2026-12-08: "The coastal foam animation does
	// not follow the wind or the waves")
	// (at a fixed pace one fixed way, as before play test 17: the clock times the wind's strength now,
	// which gusts from frame to frame, had jumped the noise metres a frame, the shore's foam flickering
	// on and off in a strong wind, the user's play test 18 of 17.9, 2026-12-13; the wind's way, which
	// veers, times the clock slid it too. The surf follows the waves by its bands, wayIn.)
	float2 drift = float2(0.8, 0.6) * GrassParams.z * 0.6;
	float2 wp = base - drift + (ValueNoise2(base / 31 + GrassParams.z * 0.02) - 0.5) * 14;
	float fbm = ValueNoise2(wp / 7.0).x * 0.55 + ValueNoise2(wp / 3.1 + 5.3).y * 0.3 + ValueNoise2(wp / 1.3 + 9.7).x * 0.15;
	// lacy edges from two fine layers of the ripple map (too small to show a pattern)
	float lace = saturate(length(RippleGrad(wp * 0.21, bdx * 0.21, bdy * 0.21)) * 3) * 0.6
		+ saturate(length(RippleGrad(wp * 0.47 + 0.3, bdx * 0.47, bdy * 0.47)) * 3) * 0.4;
	surfNoise = saturate((fbm - 0.22) * 1.9) * lerp(0.35, 1.25, lace);
	}
	float swash = smoothstep(0.25 + lap, lap, edgeDepth) * lerp(1, surfBy.y, sea) * nearLine * lerp(1, openShore, sea);
	// A lake's swash only where the wind blows onto its shore, by the wind's strength and the open
	// water it has crossed (the fetch: the distance to land 25 m up the wind), none in a calm, and
	// broken into small patches of lapping waves: all round a lake, an even bright band, it had
	// drawn every curve of the beach like a neon outline, the user's play test 18 of 17.9,
	// 2026-12-13: "can we have a bit of noise in the lake foam texture. Also not so white?" and
	// "it should only appear on the shores that are in the wind's direction". (Without the lobby's
	// wind, no way to blow from: a faint lap all round.)
	// (the way up the shore from the depth's slope across the ground: the coast distance is the
	// sea's, none on a lake)
	const float lakeSide = (1 - sea) * (1 - river);
	float lakeBy = 0.15;
	if (WindParams.z > 0 && dot(edgeGrad, edgeGrad) > 1e-4) {
		const float2 wway = normalize(WindParams.xy + 1e-5);
		const float onto = smoothstep(0.15, 0.7, dot(wway, -normalize(edgeGrad)));
		lakeBy = onto * smoothstep(0.02, 0.2, WindParams.z);
	}
	swash *= lerp(1, lakeBy, lakeSide);
	// (the swash's foam broken by its own noise, broad and slow: gaps that stay where they are for
	// seconds, not the whitecaps' noise that drifts with the wind; on a lake into patches, grained
	// finer, thin)
	float swashFoam = 0;
	[branch] if (swash > 0) {
	// (its noise turned off the map's axes and torn by the ripple map's fine lace: along them its
	// cells had shown as squares of foam)
	const float2 sq = float2(base.x * 0.8 - base.y * 0.6, base.x * 0.6 + base.y * 0.8);
	const float swashLace = saturate(length(RippleGrad(sq * 0.41 + GrassParams.z * 0.004, bdx * 0.41, bdy * 0.41)) * 3);
	const float swashBreak = ValueNoise2(sq / 2.7 + GrassParams.z * 0.03 + 6.1).y * 0.45 + ValueNoise2(sq / 1.1 + GrassParams.z * 0.05 + 2.3).x * 0.25 + swashLace * 0.3;
	const float swashGrain = ValueNoise2(sq / 0.45 + GrassParams.z * 0.06 + 8.3).x;
	swashFoam = swash * smoothstep(lerp(0.15, 0.3, lakeSide), lerp(0.55, 0.62, lakeSide), swashBreak) * lerp(1, 0.85 * saturate(0.55 + swashGrain), lakeSide);
	}
	float shoreFoam = max(surf * smoothstep(0.1, 0.7, surfNoise), swashFoam) * (1 - 0.6 * river);
#ifdef LAKE_SWASH_DEBUG // (tests: WKB_LAKE_SWASH: red the lake's swash by the wind, green the wind's strength x 5, blue its foam x 4)
	return float4(lakeBy * lakeSide, WindParams.z * 5, swashFoam * 4, 1);
#endif
	// (how much of the foam is a lake's swash: off-white, grey-brown where thin, below)
	const float lakeSwashShare = lakeSide * saturate(swashFoam * 4) * (1 - saturate(crestFoam * 3));
	// the rivers' foam: a thin, broken edge along the banks, carried with the current
	// (in a flood the river has risen over its banks: the river field's distance to them is the
	// old bank's, so the foam keeps to the new waterline by the depth instead; it had drawn a pale
	// band over the whole flooded strip)
	// (and always since the rings carry the water past the tiles' edges, where that distance is
	// 0: the foam had lain inside the water along the old tile edges, stepped, play test 14)
	float bankEdge = saturate(1 - edgeDepth / 0.5) * nearLine;
	float bankFoam = saturate(bankEdge * 1.4 - bankNoise * 1.2) * 0.55;
	// (neither on a sloped river: running a few centimetres deep down its bed, its depth and bank
	// distance dip at every tile row, and the surf's and the banks' foam lay across it in light
	// bands, the user's play test 6 of 17.9, 2026-11-29: "light blue lines dividing the stream";
	// its white water is the rapids' and the film's)
	shoreFoam *= 1 - sloped;
	bankFoam *= 1 - sloped;
	// small white crests on the ripples where the river runs tight, carried with them
	// (the user: the ripple map's crests made "an ugly repeating pattern"). Each is its own: the
	// river's (along, across) coordinates in cells of 2.4 x 1.8 units, carried with the current;
	// a cell has a crest only by its hash (more of them where tighter), at a random place, size,
	// angle and time, rising and fading over a random 0.8-1.6 s of a 2.5-5 s cycle. Two such
	// layers, offset by half a cell.
	float riverCrest = 0;
	// (the flood's speed by its own clock: the current times the clock would jump as it changed)
	float sAdv = rf.x + current / FloodFlow() * FlowClock();
	[branch] if (runs && tight > 0) [unroll] for (int layer = 0; layer < 2; layer++) {
		float2 q = float2(sAdv / 2.4, rf.y / 1.8) + layer * float2(0.5, 0.37);
		float2 cell = floor(q), fr = q - cell;
		float2 h1 = Hash2(cell + layer * 17.1), h2 = Hash2(cell + 41.7 + layer * 9.3);
		if (h1.x > tight * 0.55)
			continue;
		float period = 2.5 + 2.5 * h2.x;
		float life = 0.8 + 0.8 * h2.y;
		float at = frac(FlowClock() / period + h1.y) * period;
		float rise = saturate(at / (life * 0.3)) * saturate((life - at) / (life * 0.7));
		float2 c = 0.25 + 0.5 * Hash2(cell + 7.7 + layer);
		float2 dq = (fr - c) * float2(2.4, 1.8);
		float ang = h2.x * 3.1;
		float2 rq = float2(dq.x * cos(ang) - dq.y * sin(ang), dq.x * sin(ang) + dq.y * cos(ang));
		float size = (0.25 + 0.35 * h1.y) * rise;
		float shape = length(rq / float2(size * 1.6 + 1e-3, size * 0.7 + 1e-3));
		riverCrest = max(riverCrest, saturate((1 - shape) * 3) * rise);
	}
	riverCrest *= tight * saturate(rf.y / 0.8);
	riverCrest *= 1 - sloped; // (not on a sloped river: lone crests read as white stickers on its streaks)
	// (nor on the risen water of a flood: white flecks scattered over the still brown water, the user's
	// play test 17 of 17.9, 2026-12-08, flood 5)
	riverCrest *= 1 - saturate((WeatherParams.z - 0.05) * 2);
	float riverFoam = max(bankFoam, riverCrest) * river;
	// rapids: streaks of white water carried down with the current, all white where it is steepest
	// (the streaks of the rapids' ripples, in the flow's frame: white where they rise)
	float rapidNoise = saturate(0.5 + (rs1.x + rs1.y) * 2.0 + rs2.y * 0.8);
	// (thinning out over the last 15 cm to the waterline: all white, it had drawn a hard edge)
	// (in streaks, the clearer water between them even where steepest: all white over a steep
	// stretch, it had read as a flat milky sheet)
	// (in clumps of white water and calmer stretches, carried down: rclump)
	// (three kinds of it, as a steep stream has: tumbling white heads where the clumps are thickest,
	// long threads of foam drawn out along the flow between the strands, where the surface tilts
	// neither way across it, and dark, glassy tongues of water left clear between; one threshold on
	// one noise had read as flat, faint stripes, the user, 2026-12-22: "The water rapids flowing effect
	// could be much more beautiful and natural")
	{
		const float acrossTilt = dot(rs1, float2(-dn.y, dn.x)) + rs2.x * 0.05;
		const float thread = pow(saturate(1 - abs(acrossTilt) * 20), 2) * smoothstep(0.35, 0.65, rclump);
		const float heads = smoothstep(lerp(0.8, 0.6, rapids), lerp(1.05, 0.92, rapids), rclump * 0.7 + rapidNoise * 0.6);
		const float white = max(heads, thread * lerp(0.35, 0.75, rapids)) * (0.75 + 0.25 * saturate(0.5 + rs2.y * 4));
		riverFoam = max(riverFoam, white * saturate(rapids * 1.6) * saturate(depth / 0.15) * lerp(0.3, 1, unswirled));
	}
	// (and white water where the rapids break, their steepness changing sharply over a few metres:
	// at the lip, the foot and every step between, where the sheet's slope turns at a tile's edge
	// and had shown a dark seam or a gap, the user's play test 13 of 17.9, 2026-12-05: "Can we have
	// white foam at such gaps?")
	if (sloped > 0.01) {
		const float2 ruv = (base + BlobParams.w) * BlobParams.yz, rh = 2.5 * BlobParams.yz;
		const float2 rg = float2(rapidsTexture.Sample(inpSampler, ruv + float2(rh.x, 0)).r - rapidsTexture.Sample(inpSampler, ruv - float2(rh.x, 0)).r,
			rapidsTexture.Sample(inpSampler, ruv + float2(0, rh.y)).r - rapidsTexture.Sample(inpSampler, ruv - float2(0, rh.y)).r);
		const float breaking = saturate(length(rg) * 3.0 - 0.15) * sloped;
		riverFoam = max(riverFoam, saturate((rapidNoise - lerp(0.62, 0.3, breaking)) * 3.0) * breaking * saturate(depth / 0.1) * lerp(0.3, 1, unswirled));
	}
	// (rapids drowned by risen water, deeper than any stream runs, foam no more: at a stream's mouth
	// under the flood at +1.5 m, a patch of white flecks had lain on the still water, 17.9's view of
	// 3 Player Fallen City, 2026-12-11)
	riverFoam *= lerp(1, smoothstep(2.2, 1.2, depth), sloped);
	// (a sloped river's white water as white as a fall's sheet beside it: capped at 0.9 and a tenth of
	// the water through it, the rapids' brightest whites had stood at 0.84 of the sheet's in every
	// light, play test 18 of 17.9, 2026-12-13: "The waterfall white should always match the rapids color")
	float foam = saturate(max(max(crestFoam, shoreFoam), riverFoam)) * lerp(0.9, 1.0, sloped) * (1 - 0.85 * saturate(input.Flood * 2 - 1));
	// what the waves reflect: the frame along the ray (bent by the waves, less by the ripples),
	// else the sky
	// (the mirror image bent by the ripples nearly fully, the sky's colour less: it had shown the
	// trees as in a still pond on rippled water, the play test of 2026-11-12)
	float4 seen = WaterReflection(input.Pos, input.World, reflect(-v, normalize(wn + (n - wn) * 0.8)));
	float mirror = fresnel * 0.8;
	float3 reflected = lerp(sky, seen.rgb, seen.a);
	mirror = lerp(mirror, max(mirror, 0.4), seen.a);
	// (the foam lit by the surface it rides on: its bumps catch the sun, the far sides of them
	// shade; flat white, the rapids had no relief)
	// (its bumps against the smooth surface's: a stream's slope towards the sun or away made the
	// whole of its white water brighter or darker than a fall's beside it, the play test 18 of 17.9)
	float foamLight = lerp(1, clamp(1 + 0.45 * (dot(n, l) - dot(wn, l)), 0.6, 1.25), sloped);
	float3 glintC = GlintColour(glint * (1 - foam) * GlintSeen(seen.a, l));
	// (never darker than the water it lies on: the water isn't dimmed by the night's light as the foam
	// is, and in the moonlight the foam had drawn a dark line round the lakes, the user's play test
	// of 2026-12-14: "the shore foam does not look good, much too dark")
	// (linear lighting: the water's own light and what it mirrors summed in linear light)
	// (the water round a breaker pale and green with the bubbles beaten into it)
	const float3 milk = float3(0.16, 0.42, 0.46) * WhiteWaterLit(1) * lerp(1, cloud, 0.5);
	const float3 waterSeen = lerp(Unlin(lerp(Lin(body), Lin(reflected), mirror)), milk, crestMilk * 0.45);
	// (a lake's swash not white: off-white, grey-brown where it is thin, the water and the sand
	// through it; real loch shores, the user's photos of 2026-12-13)
	const float3 foamWhite = lerp(float3(0.92, 0.95, 0.97), lerp(float3(0.7, 0.68, 0.62), float3(0.84, 0.83, 0.79), saturate(foam * 2.2)), lakeSwashShare);
	// (thick foam at sea, a breaker's middle, the brightest of all: white in the sun, and grey, not
	// dark, under a cloud, whose light comes from the whole sky)
	const float thick = max(crestCore, smoothstep(0.55, 0.95, shoreFoam) * sea);
	const float3 foamC = max(ThickFoam(foamWhite * WhiteWaterLit(1) * lerp(1, 1.06, sloped) * lerp(1, cloud, lerp(0.5, 0.35, thick)) * foamLight,
		lerp(1, lerp(1.2, 1.8, thick), sea * (1 - sloped))) * lerp(1, crestShade, sea * step(1e-3, crestFoam)), waterSeen * 1.35 + 0.01);
	float3 c = lerp(waterSeen, foamC, foam) + glintC;
	float clear = lerp(lerp(0.35, 0.95, saturate(depth / 2.5)), clamp(1 - exp(-1.3 * depth), 0.2, 0.96), river);
	// muddy water is opaque, from 0.4 m deep (opaque right to its edge, the stream's water ending at
	// its tiles' sides a little over the ground, which clear water shows faintly there, had stood
	// out as steps along every stream in a flood's rain, the user's play test 16 of 17.9, 2026-12-07:
	// "Staircases", "Why is the water ending at a hard edge??")
	// (by the depth over the ground's smooth surface too: a ring's corners' depth, a tile's side
	// over ground lower than the smooth surface, had kept it opaque in steps along the bank)
	clear = lerp(clear, max(clear, 0.92 * smoothstep(0.0, 0.4, min(depth, max(input.World.y - SmoothHeight(base), 0)))), WeatherParams2.y * FreshShare(river, input.World));
	// (and opaque from half a metre: clear, the flooded strips had shown the grass under them, W9)
	clear = lerp(clear, max(clear, 0.96 * smoothstep(0.0, 0.5, depth)), turbid);
	// (the foam lies over the water and what shows through it: thin foam lets the bed through as the
	// clear water round it does. Its share added to the water's opacity, it had put the water's own
	// deep blue over the pale sand: dark slivers along a lake's windward shores, the user,
	// 2026-12-22: "Some lake coast problems")
	const float waterA = saturate(clear + mirror * 0.25 + glint);
	const float withFoam = waterA + (1 - waterA) * foam;
	c = lerp(waterSeen, foamC, foam / max(withFoam, 1e-3)) + glintC;
	float alpha = withFoam * FloodShore(input.Flood, depth, input.World);
	alpha *= smoothstep(lap * 0.6, lap + 0.02, edgeDepth + 0.02 * (1 - step(1e-4, lap)));
	// a sloped river reads as running water however thin (a stream 0.3 m deep over a grass bed had
	// been nearly clear: the stream in pieces), soft only right at its waterline
	// (and out by the flood's fade as all water: past it the risen rapids had stayed, their quads
	// ending in steps along the tiles, the user's play test 15 of 17.9, 2026-12-06: "Flood produces
	// hard edges/staircases again!")
	alpha = max(alpha, 0.6 * sloped * saturate(depth / 0.15) * FloodShore(input.Flood, depth, input.World));
	// in a dry spell a river shrinks to a trickle down the middle of its bed, a metre or two wide,
	// wandering a little (by the distance to its nearest bank, BuildRiverField, against its half
	// width): sunk 0.3 m at most, the streams had stayed at full width to a fall's lip, the user's
	// play test 18 of 17.9, 2026-12-16, W14: "Why are the rivers still full strength in drought?"
	// (not near the sea, whose tide feeds a river's mouth: there the wide water's tiles had been cut
	// away in steps, the estuary and the sea beside it, by bank distances that mean nothing out in
	// the wide water; a wide river down to a third of its width, not a thread)
	if (WeatherParams.z < -0.05) {
		float dry = saturate((-WeatherParams.z - 0.05) / 0.8) * (1 - sea);
		if (dry > 0.001) {
			const float2 suv = (base + BlobParams.w) * BlobParams.yz;
			// (by the sea's level there too, the water field's: a stream on a cliff over the sea runs on
			// as a trickle to its fall's lip, W14 on the map regenerated for W13)
			uint sfw, sfh;
			waterFieldTexture.GetDimensions(sfw, sfh);
			float nearSea = 0, seaLv = -1e30;
			[unroll] for (int k = 0; k < 16; k++) {
				const float2 dw = float2(cos((k & 7) * 0.7853982), sin((k & 7) * 0.7853982)) * (k < 8 ? 30 : 60);
				const float sv = seaTexture.SampleLevel(inpSampler, suv + dw * BlobParams.yz, 0);
				nearSea = max(nearSea, sv);
				if (sv > 0.5 && sfw > 1)
					seaLv = max(seaLv, waterFieldTexture.Load(int3(clamp((int2)round((base + dw) / 5 + TessParams.w), 0, int2(sfw, sfh) - 1), 0)).x);
			}
			if (seaLv > -1e29)
				nearSea *= smoothstep(2.5, 1.0, input.World.y - seaLv);
			// (and not on wide water, a pool or an estuary out of the river's banks, by its width over 6 m
			// round: its bank distance there is the nearest river texel's. A sloped stream runs on to its
			// fall's lip however near the sea, W14)
			dry *= max(river * (1 - nearSea), sloped) * smoothstep(32, 24, wideWidth);
			// (a sloped stream's trickle widens to its whole bed over the last 12 m to a lake, and flares
			// out past it over the last 6 m)
			float flare = 0;
			if (sloped > 0.01) {
				uint lw, lh;
				lakeLevelTexture.GetDimensions(lw, lh);
				const float2 at = suv * float2(lw, lh);
				float lake = 12;
				[unroll] for (int j = 0; j < 25; j++) {
					const int2 tile = (int2)floor(at) + int2(j % 5, j / 5) - 2;
					if (lakeLevelTexture.Load(int3(clamp(tile, 0, int2(lw, lh) - 1), 0)) > -1e29)
						lake = min(lake, length(max(abs(at - tile - 0.5) - 0.5, 0)) * 5);
				}
				dry *= lerp(1, smoothstep(0, 12, lake), sloped);
				flare = sloped * max(6 - lake, 0) * 2;
			}
			float fromMid = max(halfWidth - rf.y, 0), half = halfWidth;
			// (a sloped stream's middle is its course's, rivuletTexture: by the banks' distances, which
			// follow the tiles, the rapids' trickle had broken into stepped patches, 2026-12-24)
			const float4 mid = rivuletTexture.Sample(inpSampler, suv);
			if (mid.a > 0.5 && sloped > 0.01) {
				const float designed = (mid.a - 0.5) * 32;
				fromMid = lerp(fromMid, max(mid.b * 16 - 8 + designed, 0), sloped);
				half = lerp(half, max(designed, 1.5), sloped);
			}
			const float keep = lerp(half + 1, max(0.7 + 0.5 * ValueNoise2(base / 7 + 1.3).x, half * 0.35), dry) + flare;
			alpha *= smoothstep(keep + 0.45, keep, fromMid);
		}
	}

	// (a sloped stream only along its designed course, out over 0.75 to 2.25 m past its side: its
	// tiles are wider than it, and a tile's spur beside a bend had shown as rapids standing out
	// beside the stream, the user's play test 17 of 17.9, 2026-12-09: "rapids beside the stream";
	// not under a flood, which drowns it, sloped 0 there)
	{
		const float4 cm = rivuletTexture.Sample(inpSampler, (base + BlobParams.w) * BlobParams.yz);
		// (only in shallow water off the sea: a delta's course runs on out under the sea, 2 m deep, and
		// there the cut beside it had faded the sea along the course's outline, a V of the ground
		// through it, the user's play test 18 of 17.9, W13; but down rapids at any depth: the tiles'
		// corners had notched their edge)
		if (cm.a > 0.5 && sloped > 0.01)
			alpha *= 1 - sloped * (1 - sea) * max(smoothstep(1.5, 0.8, depth), smoothstep(0.1, 0.3, rapids)) * smoothstep(0.5, 1.75, cm.b * 16 - 8);
	}
	// (out over the last metre to the waterline, measured across the ground, not down: where a sheet
	// a metre deep ran into a steep bank or a dune, the waterline was a hard straight line, the play
	// test 15 of 17.9, 2026-12-07: "a straight hard edge ... at one end of a rapids sheet"; the depth's
	// slope from the pixel derivatives)
	{
		const float2 dx = ddx(input.World.xz), dy = ddy(input.World.xz);
		const float det = dx.x * dy.y - dx.y * dy.x;
		// (over the smooth surface, on a river's bank tiles too, outside the rapids' mark)
		const float sdepth = max(input.World.y - SmoothHeight(base), 0);
		const float ddd = ddx(sdepth), ddyd = ddy(sdepth);
		const float2 grad = abs(det) > 1e-8 ? float2(dy.y * ddd - dx.y * ddyd, dx.x * ddyd - dy.x * ddd) / det : float2(0, 0);
		const float toShore = sdepth / max(length(grad), 1e-3);
		// (only where the water meets the ground steeply: a shallow stream's depth wavers over its
		// bed, and read as a shore everywhere it had faded the stream away)
		// (and only in shallow water, under 1.5 m: the depth's slope from the pixel derivatives spikes
		// along the tessellated pieces' edges, and where a river's course runs on out under the sea, 2 m
		// deep, it had faded the water along the course's outline, W13)
		alpha *= lerp(1, smoothstep(0.0, 1.0, toShore), max(sloped, river * (1 - sea)) * (abs(input.Flood) < 0.5 ? 1 : 0) * smoothstep(0.2, 0.4, length(grad)) * smoothstep(1.5, 0.8, sdepth));
		// (a ring round the water: out over its first 0.12 m over the ground's smooth surface; risen a
		// little in a flood over a delta's sand, its quads had shown as pale plates and triangles where
		// the drawn ground dips, reflecting the sky, the user's play test 16 of 17.9, 2026-12-07)
		if (input.Flood < -0.5)
			alpha *= smoothstep(0.0, 0.12, sdepth);
	}
	// Extend map: towards the near ring's end, the far sea's look (no line where they meet)
	// (and as far out as the waves settle with the distance, WaterLod, wherever the map ends: past
	// them the sea had lain as a flat mirror up to the far sea's rough water, and the two met in the
	// map's straight sides, the user, 2026-12-22: "When ultra water gets LODed it loses its roughness",
	// "the transition visible the the edges of the map since it is rectangular". The far sea holds
	// the waves too small for the distance as ripples and roughness by the wind.)
	const float toEnd = NearToFarSea(input.World);
	const float toFar = max(toEnd, smoothstep(0.8, 0.25, WaterLod(input.World)) * sea * (1 - river) * smoothstep(3, 9, depth));
	if (toFar > 0) {
		c = lerp(c, FarSeaColour(input.World, input.Pos, false, seen, FreshShare(river, input.World)), toFar);
		alpha = lerp(alpha, 1, toFar);
	}
	float3 hazeGlint = GlintThroughFog(lerp(glintC, sFarGlint, toFar), input.Fog);
	return TINT_WATER(IceOver(WithRefraction(input.Pos, n, depth, GradeColour(lerp(c, FogTint(input.World), input.Fog) + hazeGlint), alpha), input.World, MapIceShare(input.World), min(MapCoast(input.World), depth * 0.5), input.Pos, FloodShore(input.Flood, depth, input.World) * IceEdge(depth)), input.Flood);
}

// The ground's Fresnel (RenderSettings::terrainFresnel; the terrain's textures have no
// material maps): a rough dielectric's reflection of the sky, Schlick's term with F0 0.04 times
// the setting's strength (CloudSkyUp.w, 0: off), towards the sky's colour along the mirror
// direction, as much as the point sees of the sky. Grazing slopes and the far ground take a
// sheen of the sky; ground seen from above keeps its colour.
// (the far rings' share of it: their coarse faces seen edge-on on the steep slopes had mirrored
// the sky in thin pale streaks down the mountains, like falls, the play test of 2026-11-28; rough
// ground far off hardly mirrors anything)
static float FresnelShare = 1;
float3 TerrainFresnel(float3 c, float3 pos, float3 n, float vis)
{
	if (CloudSkyUp.w == 0)
		return c;
	float3 v = normalize(FogCamera.xyz - pos);
	float f = (0.04 + 0.96 * pow(1 - saturate(dot(n, v)), 5)) * CloudSkyUp.w * FresnelShare;
	float3 r = reflect(-v, n);
	float3 sky = FogSky[48].w != 0 ? SkyReflect(r) : lerp(CloudSkyHorizon.rgb, CloudSkyUp.rgb, saturate(r.y));
	return lerp(c, sky * vis, f);
}

// Grass (RenderSettings::grass): one instance per blade, three triangles from SV_VertexID (a
// base, a narrower middle, the tip), leaning its own way and swaying in the wind, shrinking to
// nothing over the last 30% of the grass distance. A blade is drawn while its random value
// (the colour's alpha) is below the density share, so the density slider works at once.
// A blade's colour is the ground's under it (TerrainGrassBuilder::groundColour) and its light
// the ground's (PS_Grass), shaped a little along and across the blade: a sunny side, a root
// shaded by the blades around, light through it looking into the sun, a faint GGX highlight of
// the waxy cuticle (F0 0.04, roughness 0.6), fires.
struct GRASS_OUTPUT
{
	float4 Pos : SV_POSITION;
	float3 World : COLOR1;
	float4 Colour : COLOR0;
	float3 Normal : NORMAL;
	float Up : TEXCOORD0; // 0 at the root, 1 at the tip
	float Fog : FOG;
	float Above : TEXCOORD1; // the height above the ground
};

// The ray-traced shadow on a blade: the depth pre-pass's mask (which has the ground, not the
// blades) where the sun's ray through this point meets the ground: lit there, the ray to the
// sun passes the blade, which is lit too. Each blade gets its own edge, as when the blades were
// in the mask's depth (the ground's mask under the blade cut them in a straight line).
float GrassRtSun(GRASS_OUTPUT input)
{
	if (LightMasks.x == 0)
		return 1;
	float3 l = normalize(SunDirection);
	float3 g = input.World - l * (input.Above / max(l.y, 0.2));
	float4 c = mul(float4(g, 1), Transform);
	if (c.w <= 0)
		return RtSunMask(input.Pos);
	float2 uv = float2(c.x / c.w * 0.5 + 0.5, 0.5 - c.y / c.w * 0.5);
	if (any(uv < 0) || any(uv > 1))
		return RtSunMask(input.Pos);
	return lightRtMask.Load(int3(uv / LightMasks.zw, 0));
}

GRASS_OUTPUT VS_Grass(float3 Root : ATTRIB0, float4 Colour : ATTRIB1, float2 YawHeight : ATTRIB2, uint VertexId : SV_VertexID)
{
	static const float2 shape[9] = { float2(-1, 0), float2(1, 0), float2(-0.7, 0.55), float2(1, 0), float2(0.7, 0.55),
		float2(-0.7, 0.55), float2(-0.7, 0.55), float2(0.7, 0.55), float2(0, 1) };
	float2 s = shape[VertexId];
	if (TessParams.x != 0)
		Root.y = SmoothHeight(Root.xz);
	float dist = distance(Root, FogCamera.xyz);
	// each blade ends at its own distance, from 55% of the grass distance to all of it, and
	// shrinks over the last 40% of its reach: the meadow thins out instead of ending in a line
	float reach = GrassParams.y * (0.55 + 0.45 * frac(sin(dot(Root.xz, float2(12.9898, 78.233))) * 43758.5453));
	// wkbai's snow: the blades thin out as the cover rises (none from 0.7 up, the ground fully
	// white) and are buried where the snow lies (its patches, on the flatter ground)
	float thin = saturate(1 - WeatherParams.x * 1.43);
	float buried = SnowShare(Root, float3(0, 1, 0));
	float grow = saturate((reach - dist) / (reach * 0.4)) * step(Colour.a, GrassLook.x * thin) * (thin > 0 ? 1 : 0) * saturate(1 - buried * 1.6);
	// (none under the water nor at its edge: dry blades on a stream's bed at a fall's lip had stood
	// in front of the falling sheet, sand-coloured specks in it, the user's play test 18 of 17.9,
	// 2026-12-15: "Waterfall artifacts")
	grow *= FieldWaterOver(Root) < -0.1 ? 1 : 0;
	float height = YawHeight.y * grow * GrassLook.y;
	float2 dir = float2(cos(YawHeight.x), sin(YawHeight.x));
	float2 side = float2(-dir.y, dir.x);
	float sway = sin(GrassParams.z * 1.7 + Root.x * 0.35 + Root.z * 0.23) * 0.5 + 0.5;
	float bend = (0.15 + 0.25 * sway) * height * s.y * s.y;
	float3 p = Root + float3(side.x, 0, side.y) * (s.x * 0.07 * grow) + float3(dir.x, 0, dir.y) * bend + float3(0, s.y * height, 0);
	// the lobby's wind (WindParams, Wind.h): the blades lean downwind, in waves of gusts running
	// over the meadow with the air (every 14 m or so), held to their length
	if (WindParams.z > 0 && WindParams2.x > 0.5) {
		float2 wdir = WindParams.xy;
		float gust, flutter = 0;
		if (WindParams2.x < 1.5) {
			// Waves: one wave of gusts every 14 m along the wind
			float gustWave = sin((dot(Root.xz, wdir) - WindParams.w) * 0.45 + Root.x * 0.05) * 0.5 + 0.5;
			gust = 0.35 + 0.65 * gustWave * gustWave;
		}
		else {
			// Field: the wind near the ground. Its still part from the map (the lee of hills, woods
			// and buildings calmer, crests faster: windShelter); gust cells drifting with the air
			// (noise in the wind's frame, 20-40 m and 10 m across, moving along it), the wind's way
			// swirling by up to 25 degrees over 70 m, and the blades' tips fluttering in a strong wind
			int2 last = (int2)TessGrid.xy - 1;
			float2 g = (Root.xz + BlobParams.w) / 5.0 - 0.5;
			int2 i = (int2)floor(g);
			float2 f = g - i;
			float a = windShelter.Load(int3(clamp(i, 0, last), 0)), b = windShelter.Load(int3(clamp(i + int2(1, 0), 0, last), 0));
			float c = windShelter.Load(int3(clamp(i + int2(0, 1), 0, last), 0)), d = windShelter.Load(int3(clamp(i + int2(1, 1), 0, last), 0));
			float shelter = lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y) * 1.5;
			float2 side = float2(-wdir.y, wdir.x);
			float2 q = float2(dot(Root.xz, wdir) - WindParams.w, dot(Root.xz, side));
			float cells = WeatherNoise(q * float2(1.0 / 36, 1.0 / 24)) * 0.65 + WeatherNoise(q * (1.0 / 11) + 5.3) * 0.35;
			float swirl = (WeatherNoise(q * (1.0 / 70) + 17.3) - 0.5) * 0.9;
			float cs = cos(swirl), sn = sin(swirl);
			wdir = float2(wdir.x * cs - wdir.y * sn, wdir.x * sn + wdir.y * cs);
			gust = shelter * (0.3 + 1.15 * cells * cells);
			flutter = sin(WindParams2.y * (8 + 10 * WindParams.z) + Root.x * 1.7 + Root.z * 1.1) * 0.08 * saturate(WindParams.z * shelter * 1.6);
		}
		float lean = WindParams.z * gust * 1.2 * height * s.y * s.y;
		p.xz += wdir * lean + float2(-wdir.y, wdir.x) * (flutter * height * s.y * s.y);
		p.y -= lean * lean / max(2 * s.y * height, 0.05);
	}
	GRASS_OUTPUT output;
	output.Pos = mul(float4(p, 1), Transform);
	output.World = p;
	// Near the camera each blade gets a colour of its own on the ground's: up to 24% lighter or
	// darker, yellower or bluer, in lighter and darker patches a few metres across, its root darker
	// than its tip; all of it fading out from 15 m to 70 m, so further off the meadow is the ground's colour
	// (the 17.9 play test of 2026-11-29: with the ground's colour alone the blades were hard to see
	// at all up close; with the texture's single texels, the first version, a dark carpet far off)
	float closeBy = 1 - saturate((dist - 15) / 55);
	float3 tint = 1;
	if (closeBy > 0) {
		float h1 = frac(sin(dot(Root.xz, float2(39.346, 11.135))) * 43758.5453);
		float h2 = frac(sin(dot(Root.xz, float2(73.156, 52.235))) * 24634.6345);
		float clump = WeatherNoise(Root.xz * (1.0 / 3.5));
		float t = (h2 - 0.5) * 2;
		tint = (0.76 + 0.48 * h1) * (0.88 + 0.24 * clump) * lerp(0.72, 1.08, s.y) * float3(1 + 0.16 * t, 1 + 0.03 * t, 1 - 0.24 * t);
		tint = lerp(1, tint, closeBy);
	}
	output.Colour = float4(Colour.rgb * tint, 1);
	// the blade's face: towards its lean, turning up as it bends, rounded across its width
	output.Normal = float3(dir.x, 0, dir.y) + float3(0, 0.5 + 0.9 * s.y, 0) + float3(side.x, 0, side.y) * (s.x * 0.35);
	output.Up = s.y;
	output.Fog = FogAmount(p, dist);
	output.Above = s.y * height;
	return output;
}

float4 PS_Grass(GRASS_OUTPUT input) : SV_Target
{
	// the blade's normal, bent towards the ground's (up): seen from above, a meadow's blades
	// face the sky more than their shape alone says
	FarShadow = NearFarShadow(input.World);
	float3 n = normalize(lerp(normalize(input.Normal), float3(0, 1, 0), 0.55));
	float3 v = normalize(FogCamera.xyz - input.World);
	if (dot(n, v) < 0)
		n = -n; // both sides of the blade
	float3 l = normalize(SunDirection);
	// (the depth pre-pass's: the ground's along the sun's ray, GrassRtSun)
	float rtSun = GrassRtSun(input);
	float shadow = CloudLight(input.World) * StaticShadowLight(input.World) * BlobLight(input.World);
	if (SnowShare(input.World, float3(0, 1, 0)) > 0.4)
		discard;
	float3 albedo = WeatherGround(input.Colour.rgb, input.World, float3(0, 1, 0));
	// the wet look (WindParams2.z, RenderSettings::wetSurfaces): wet blades a deeper green
	const float wet = WindParams2.z;
	if (wet > 0) {
		float lum = dot(albedo, float3(0.299, 0.587, 0.114));
		albedo = max(lerp(lum.xxx, albedo, 1 + 0.35 * wet), 0);
	}
	float nl = saturate(dot(n, l)), nv = max(dot(n, v), 1e-3);
	float wrapped = saturate((dot(n, l) + 0.25) / 1.25);
	// The blades are lit with the ground's own light (ShadeTerrain's terms for flat ground: its
	// sun, sky, bounce, masks and Fresnel), only shaped a little along and across the blade, so
	// a meadow and the ground between and beyond its blades read as one surface at any distance.
	// With a light of their own (the sun through the blade's normal, a third of a fog-coloured
	// sky) they had come out far darker than the ground, worst under an overcast sky (the 17.9
	// play test of 2026-11-28).
	const float3 up = float3(0, 1, 0);
	float sunVis, groundSun;
	// (display values, added up as they are: LinearSun makes the flat ground's sum in linear light
	// the same)
	float3 sunD, ambient = 0;
	float skyVis = 1;
	if (SkyOccRegion.w != 0) {
		skyVis = SkyVisibility(input.World, false);
		float stat = StaticShadowLight(input.World);
		float lit = ShadowParams.x != 0 ? saturate((stat - ShadowParams.y) / max(1 - ShadowParams.y, 1e-3)) : 1;
		float blob = BlobLight(input.World);
		float fill = saturate(normalize(float3(-SunDirection.x, 1.3, -SunDirection.z)).y);
		float3 bounce = GIRegion.w != 0 ? BounceLight(input.World, up, skyVis)
			: albedo * 1.4 * saturate(SunDirection.y) * (1 - skyVis) * SkyOccLight.y * ShadowParams.w;
		const float sunK = (1 - SkyOccLight.x) * 1.05 * ShadowParams.w;
		const float shown = CloudLight(input.World) * lerp(SkyOccLight.z, 1, lit) * blob * rtSun;
		sunVis = shown * sunK;
		groundSun = saturate(SunDirection.y);
		sunD = sunVis * groundSun;
		ambient = (SkyOccLight.x * SkyAmbient(up) * ((0.25 + 0.85 * fill) * skyVis * lerp(1, blob, 0.5)) + bounce) * AoMask(input.Pos);
	}
	else {
		// the original's light: no ambient, faces away from the sun keep a third (BumpOn & 2)
		sunVis = shadow * lerp(ShadowParams.y, 1, rtSun) * AoMask(input.Pos);
		groundSun = (BumpOn & 2) ? max(SunDirection.y, 1.0 / 3.0) : saturate(SunDirection.y);
		sunD = sunVis * groundSun;
	}
	// the blade's shape on the ground's light: its sunny side up to 15% brighter, its other side
	// as much darker, the root a little shaded by the blades around; light through the blade when
	// looking towards the sun through it
	float sunShape = lerp(0.85, 1.15, wrapped) * lerp(0.85, 1.05, input.Up) + pow(saturate(dot(-v, l)), 3) * 0.15;
	float ambShape = lerp(0.75, 1.05, input.Up);
	// GGX highlight of the cuticle: F0 0.04, roughness 0.6, faint (the ground's sheen is its
	// Fresnel); wet, a film of water on it: down to roughness 0.3, as strong as the ground's
	const float rough = lerp(0.6, 0.3, wet), a = rough * rough, a2 = a * a, k = a / 2;
	float3 h = normalize(l + v);
	float nh = saturate(dot(n, h)), vh = saturate(dot(v, h));
	float d = a2 / (3.14159265 * pow(nh * nh * (a2 - 1) + 1, 2));
	float gvis = 1 / ((nl * (1 - k) + k) * (nv * (1 - k) + k));
	float f = 0.04 + 0.96 * pow(1 - vh, 5);
	float specular = d * gvis * f * nl / 4 * lerp(0.5, 1, wet);
	float3 c = albedo * (sunD * sunShape + ambient * ambShape + FireLight(input.World, n)) + specular * sunVis;
	c = TerrainFresnel(c, input.World, up, skyVis);
	// wet: the sky's sheen off the blade itself (its own normal, so the meadow glistens blade by
	// blade; the sky box alone, without the clouds' march: cheap enough for every blade)
	if (wet > 0)
		c += SkyAlong(reflect(-v, n)) * (0.03 + 0.97 * pow(1 - nv, 5)) * 0.45 * wet * skyVis;
	// Ultra's lamps and windows (DirectWindowLight), not in the sun's shadow
	if (GIRegion.w != 0)
		c += CastLightOn(albedo, DirectWindowLight(input.World, n));
	c = lerp(c, FogTint(input.World), input.Fog);
	return float4(GradeColour(c), 1);
}

// The tile's material terms in this pixel (PS): its ORM map's occlusion, roughness and
// metalness (TerrainPbr 1 with one: without, the ground is lit as before), the parallax relief's
// shadow on the sun's light
static float3 TerrainOrm = float3(1, 0.65, 0);
static float TerrainPbr = 0;
static float TerrainPomShadow = 1;

// The sun's highlight off the ground with an ORM map, as on the models (GGX, Schlick's Fresnel,
// Smith's visibility): n the surface, v towards the eye, f0 its reflectance
float3 TerrainSpecular(float3 n, float3 v, float roughness, float3 f0)
{
	const float3 l = normalize(SunDirection);
	const float3 h = normalize(l + v);
	const float nl = saturate(dot(n, l)), nv = max(dot(n, v), 1e-3), nh = saturate(dot(n, h)), vh = saturate(dot(v, h));
	const float a = roughness * roughness, a2 = a * a;
	const float d = a2 / (3.14159265 * pow(nh * nh * (a2 - 1) + 1, 2));
	const float k = a / 2;
	const float gvis = 1 / ((nl * (1 - k) + k) * (nv * (1 - k) + k));
	const float3 f = f0 + (1 - f0) * pow(1 - vh, 5);
	return d * gvis * f * nl / 4;
}

// The wet look in and after rain (RenderSettings::wetSurfaces; WindParams2.z the wetness, 0:
// off). RainWet: the film of water on the ground, for the sheen (more on the flatter ground,
// less on grass, which takes the water in); RainPuddle: High's puddles (WindParams2.w >= 1) on
// the flatter ground, in the hollows of a noise, spreading as the ground soaks (fewer on grass);
// RainTilt: the rain's drops ringing in them (a world-space tilt of the normal, near the camera).
// Performance over faithfulness: no real hollows, no reflections of the buildings, only the sky's.
static float RainWet = 0, RainPuddle = 0;
static float3 RainTilt = 0;
// the ground's normal with its bump map (ShadeTerrain), for the rain's and the tide's mirror (PS)
static float3 TerrainBumpN = float3(0, 1, 0);
float2 RainRings(float2 xz, float rain)
{
	// two offset grids of 0.6 m cells, one drop each, ringing out to 15 cm over its turn (the
	// ring kept inside its cell); as many cells ringing as the rain is heavy
	float2 tilt = 0;
	[unroll] for (int k = 0; k < 2; k++) {
		float2 g = xz / 0.6 + k * 0.5;
		float2 i = floor(g), f = g - i;
		float2 h = Hash2(i + k * 17.3);
		float phase = frac(GrassParams.z * 1.1 + h.x * 7.1);
		float2 d = f - (0.25 + 0.5 * h.yx);
		float r = length(d);
		float x = clamp((r - phase * 0.25) / 0.04, -1, 1);
		float on = step(frac(h.x * 13.7 + h.y * 3.1), rain * 0.9 + 0.1);
		tilt += d / max(r, 1e-3) * sin(x * 3.14159265) * (1 - phase) * on;
	}
	return tilt * 0.35;
}
float RainGroundShare(float3 pos, float3 n, float3 albedo)
{
	RainWet = 0;
	RainPuddle = 0;
	RainTilt = 0;
	const float w = WindParams2.z;
	if (w <= 0)
		return 0;
	const float flat = saturate((n.y - 0.8) * 7);
	const float green = saturate((albedo.g - max(albedo.r, albedo.b)) * 7 + 0.15) * saturate(albedo.g * 4);
	const float snow = SnowShare(pos, n);
	RainWet = w * lerp(0.35, 0.8, flat) * (1 - 0.45 * green) * (1 - snow);
	if (WindParams2.w >= 1) {
		const float dist = distance(pos, FogCamera.xyz);
		const float px = dist * 0.0012;
		// (gathering toward the water, by the flood cover map's nearness to its outline: placed by
		// a noise alone, a puddle had lain beside a river's overflow with dry grass between, the
		// user's play test 14 of 17.9, 2026-12-06: "Puddle and overflow should connect")
		const float near = NearWater(pos);
		const float noise = ValueNoise2(pos.xz / 6.5).x * 0.6 + ValueNoise2(pos.xz / 2.1 + 7.3).y * 0.4 + near * near * 0.55;
		const float cover = saturate((w - 0.25) / 0.6) * lerp(0.3, 0.08, green);
		const float edge = 0.025 + px * 0.5;
		// (gone between 150 and 400 m: further off they would blur into a darker blanket)
		RainPuddle = cover > 0 ? max(flat, near * 0.8) * (1 - snow) * smoothstep(1 - cover - edge, 1 - cover + edge, noise) * saturate((400 - dist) / 250) : 0;
		const float rain = WindParams2.w - 1;
		if (RainPuddle > 0.01 && rain > 0.02 && dist < 45) {
			const float2 t = RainRings(pos.xz, rain) * RainPuddle * saturate((45 - dist) / 15);
			RainTilt = float3(t.x, 0, t.y);
		}
	}
	return RainPuddle;
}
float3 RainGround(float3 albedo)
{
	if (RainWet <= 0 && RainPuddle <= 0)
		return albedo;
	// wet: the colours deeper (WeatherGround has made it darker); a puddle: a film of water,
	// darker and a little bluer, the sky's sheen does the rest
	float lum = dot(albedo, float3(0.299, 0.587, 0.114));
	albedo = max(lerp(lum.xxx, albedo, 1 + 0.3 * RainWet), 0);
	albedo = lerp(albedo, albedo * float3(0.36, 0.4, 0.45), RainPuddle * 0.85);
	if (TerrainPbr != 0) {
		// the film of water smooths the ground, the hollows (the ORM map's occlusion) most, but
		// keeps the texture's own rough and smooth parts: clamped to one roughness (at most 0.28)
		// the shine lay flat over a whole slope, the user's play test 17 of 17.9, 2026-12-08:
		// "will the shine of rain on the ground follow the normal/height map and the PBR roughness?"
		const float hollow = saturate((1 - TerrainOrm.r) * 2.5);
		TerrainOrm.g = lerp(TerrainOrm.g, TerrainOrm.g * lerp(0.45, 0.3, hollow), RainWet);
		TerrainOrm.g = lerp(TerrainOrm.g, 0.04, RainPuddle);
	}
	return albedo;
}

// The tide's shore (Tide.h): the ground between the high water's mark and the water now (the
// flats the ebb has left: damp, darker, with shallow pools in their hollows) and the wet sand
// just above the water while it falls (TideParams.y: the band it leaves, wider the faster it
// falls). TideWet: how wet for the sheen (PS, the ground without an ORM map; with one, its
// roughness lower)
static float TideWet = 0;
float3 TideGround(float3 albedo, float3 pos)
{
	TideWet = 0;
	if (TideParams.x <= 0)
		return albedo;
	float2 tm = TideMapAt(pos.xz);
	if (tm.y < -1e29)
		return albedo;
	float4 r0, r1;
	RegionsAtTexel(pos.xz, r0, r1);
	// (the water's level now by the largest share of the tiles round the point, as the water's own
	// corners take it, TideAtCorner: by the share filtered between the tiles' centres, on a cliff
	// that falls into the sea it had lain near the high water's mark, and the wet band just above
	// the water had drawn a dark zigzag line along the cliff there at low water, the user's play test
	// 17 of 17.9, 2026-12-08, drought)
	float level = tm.y + TideMapMost * RegionValue(r0, r1, TideLevel[0], TideLevel[1]);
	float above = pos.y - level;
	// (the flats on the tidal water's own tiles only: the land beside it gets the wet band)
	float flats = smoothstep(0.08, -0.05, pos.y - tm.y) * saturate(tm.x * 4);
	float fresh = smoothstep(0.12 + TideParams.y, 0, above) * step(-0.6, above);
	// (out over the last tile the high water's mark reaches, the share of the tiles round the point
	// that have one: it had ended at those tiles' sides, a dark rectangle of wet sand at the head of
	// a creek, the user's play test 13 of 17.9, 2026-12-05)
	const float reach = smoothstep(0.25, 0.75, TideMapCover);
	// (not under the snow: the flats' wet darkening, laid over the snow, had drawn the ebb's beach as a
	// grey band metres wide between the sea and the white land, the user's play test 18 of 17.9,
	// 2026-12-16, W10: "Coast does not get snowed on - why?")
	const float snowed = 1 - SnowShare(pos, float3(0, 1, 0));
	flats *= reach * snowed;
	fresh *= reach * snowed;
	float wet = max(flats * 0.55, fresh);
	// pools in the flats' hollows (noise, more where the ground lies lower)
	float poolNoise = ValueNoise2(pos.xz / 6).x * 0.7 + ValueNoise2(pos.xz / 2.3 + 4.1).y * 0.3;
	float pool = flats * smoothstep(0.7, 0.76, poolNoise + 0.06 * saturate(1 - above)) * step(0.02, above);
	TideWet = saturate(wet + pool);
	float lum = dot(albedo, float3(0.299, 0.587, 0.114));
	float3 wetColour = max(lerp(lum.xxx, albedo, 1.25), 0) * 0.58;
	// (the flats' sand and mud a touch grey-green where the sea lies on them twice a day)
	wetColour = lerp(wetColour, float3(0.30, 0.31, 0.27) * (0.5 + lum), flats * 0.25);
	albedo = lerp(albedo, wetColour, wet);
	// (a pool: a film of water over the sand, a little darker and bluer; the sheen does the rest)
	albedo = lerp(albedo, albedo * float3(0.62, 0.72, 0.78), pool * 0.6);
	if (TerrainPbr != 0)
		TerrainOrm.g = lerp(TerrainOrm.g, 0.12, TideWet);
	return albedo;
}

// The rivulets over a lake's bed in a dry spell (BuildRivulets): a thin run of water, a little wider
// and narrower by a noise along it, with damp ground either side, glinting as the tide's wet sand
// (TideWet). Out as the dry spell eases (WeatherParams.z, the water's fall).
float3 LakeBedRivulets(float3 albedo, float3 pos)
{
	const float dry = saturate(-WeatherParams.z / 0.4);
	if (dry <= 0)
		return albedo;
	// (winding: looked up through a slow noise, the course's straight runs between its points bent
	// a metre or two either way)
	const float2 warp = (ValueNoise2(pos.xz / 11 + 5.1) - 0.5) * 3.5 + (ValueNoise2(pos.xz / 4.3 + 1.9) - 0.5) * 1.2;
	const float d = rivuletTexture.Sample(inpSampler, (pos.xz + warp + BlobParams.w) * BlobParams.yz).r * 4;
	if (d >= 3.9)
		return albedo;
	// (ending at the lake's water as it is now: under it, seen through the clear shallows, the run had
	// gone on as a dark line in the water; down to 0.3 m under its level, where its edge fades out over
	// the shallows)
	uint lw, lh;
	lakeLevelTexture.GetDimensions(lw, lh);
	const int2 lt = clamp((int2)floor((pos.xz + BlobParams.w) / 5), 0, int2(lw, lh) - 1);
	const float lakeAt = lakeLevelTexture.Load(int3(lt, 0));
	// (out right at the waterline: running on 0.3 m under it, the run had shown through the clear
	// shallows as a dark tongue into the lake, the user's play test 18 of 17.9, 2026-12-09: "Why do the
	// trickle waters protrude darkly into the lake??")
	const float overWater = lakeAt > -1e29 ? smoothstep(-0.12, 0.05, pos.y - (lakeAt + WeatherParams.z)) : 1;
	if (overWater <= 0)
		return albedo;
	const float wob = ValueNoise2(pos.xz / 5.5 + 2.7).x;
	// (at least 0.7 m wide: the map's texels are 1.25 m, and a thinner run had broken into dashes)
	const float core = 0.7 + 0.45 * wob, damp = core + 0.8 + 0.8 * ValueNoise2(pos.xz / 3.1 + 7.3).y;
	const float water = smoothstep(core, core * 0.4, d) * dry * overWater;
	const float wet = smoothstep(damp, core, d) * dry * overWater;
	albedo = lerp(albedo, albedo * 0.78, wet);
	albedo = lerp(albedo, float3(0.36, 0.42, 0.44) * (0.85 + 0.3 * ValueNoise2(pos.xz / 1.7 + GrassParams.z * float2(0.4, 0.3)).x), water * 0.75);
	TideWet = max(TideWet, max(wet * 0.5, water));
	if (TerrainPbr != 0)
		TerrainOrm.g = lerp(TerrainOrm.g, 0.08, water);
	return albedo;
}

// The ground with an ORM map, as the models' ModelLight puts it together: light the light on
// the point (sun, sky, bounce; no albedo), sunVis how much of the sun reaches it (for the
// highlight), vis how much it sees of the sky. A metal's reflectance its albedo's hue (at least
// 0.62 bright, as the models'); the sky's reflection by the roughness: a smooth surface mirrors
// the sky along the reflected view, a rough one the light its hemisphere gets.
float3 TerrainPbrLight(float3 light, float3 albedo, float3 pos, float3 n, float sunVis, float vis)
{
	const float roughness = clamp(TerrainOrm.g, 0.05, 1), metal = TerrainOrm.b, a = roughness * roughness;
	const float3 v = normalize(FogCamera.xyz - pos);
	const float nv = max(dot(n, v), 1e-3);
	// (light and albedo in linear light with linear lighting, Lin; the metal's hue from the
	// albedo's display value, as tuned)
	const float3 albedoD = Unlin(albedo);
	const float lum = dot(albedoD, float3(0.299, 0.587, 0.114));
	const float3 metalF0 = saturate(albedoD * clamp(0.62 / max(lum, 1e-3), 1, 6));
	const float3 f0 = lerp((0.04).xxx, metalF0, metal);
	const float3 fv = f0 + (max(1 - roughness, f0) - f0) * pow(1 - nv, 5);
	const float3 r = reflect(-v, n);
	const float3 rd = normalize(lerp(r, n, a) + n * 1e-3);
	const float3 sky = Lin(FogSky[48].w != 0 ? SkyReflect(rd) : lerp(CloudSkyHorizon.rgb, CloudSkyUp.rgb, saturate(rd.y)));
	const float blur = saturate(a * 1.6);
	const float3 reflected = lerp(sky * Lin(vis * TerrainOrm.r), light, blur);
	// (display values out: the diffuse part from linear light, Unlin; the highlight and the
	// reflection's share on display values, as tuned, as the models' ModelLight)
	return Unlin(light * albedo) * (1 - metal) * (1 - fv) + 1.05 * TerrainSpecular(n, v, roughness, f0) * sunVis + Unlin(reflected) * fv;
}

// The original lights the terrain with a Dot3 bump-mapping pass and no ambient term: the
// per-vertex light vector (the sun direction in tangent space, shortened by the cloud
// shadows) dotted with the normal map, clamped, times the texture.
// See docs/re/lighting.md.
float4 ShadeTerrain(VS_OUTPUT input, float4 tex, float3 nrm, float3 tangent, float3 bitangent)
{
	float lum = 0;
	// lying snow (wkbai's weather) and the rain's puddles hide the texture's bumps
	const float puddle = RainGroundShare(input.FragPos, normalize(input.Norm), tex.rgb);
	nrm = lerp(nrm, float3(0, 1, 0), max(SnowShare(input.FragPos, normalize(input.Norm)), puddle));
	{
		const float3 n0 = normalize(input.Norm);
		const float3 t0 = normalize(tangent - n0 * dot(tangent, n0));
		const float3 b0 = normalize(bitangent - n0 * dot(bitangent, n0) - t0 * dot(bitangent, t0));
		TerrainBumpN = (BumpOn & 1) ? normalize(nrm.x * t0 + nrm.y * n0 + nrm.z * b0) : n0;
	}
	// the weather's ground colour (snow, wet, dry) before either light path: the sky light's
	// branch below returns early
	tex.rgb = WeatherGround(tex.rgb, input.FragPos, normalize(input.Norm));
	tex.rgb = TideGround(tex.rgb, input.FragPos);
	tex.rgb = LakeBedRivulets(tex.rgb, input.FragPos);
	tex.rgb = RainGround(tex.rgb);

	// The sky light (RenderSettings::skyGI, DiligentClouds): the sun's light with its shadows
	// (the clouds' and static shadows only on it, deeper than the original's), the sky box's
	// colours as much as the point sees of the sky (darker in the bump map's hollows), and the
	// sun's light bounced off the ground around where the sky is hidden. Instead of the
	// original's minimum light on slopes turned away from the sun.
	if (SkyOccRegion.w != 0) {
		float3 n = normalize(input.Norm);
		float3 t = normalize(tangent - n * dot(tangent, n));
		float3 b = normalize(bitangent - n * dot(bitangent, n) - t * dot(bitangent, t));
		// the filtered normal as it is (rough bump maps darken in the distance, as the original's)
		float3 wn = (BumpOn & 1) ? nrm.x * t + nrm.y * n + nrm.z * b : n;
		wn = normalize(wn + RainTilt);
		float sunLight = saturate(dot(wn, SunDirection));
		// the sky's light mostly from above and from the side away from the sun (the bright sky
		// opposite the shadow): the bump map's relief shows in the shade too
		float3 fillDir = normalize(float3(-SunDirection.x, 1.3, -SunDirection.z));
		float fill = saturate(dot(wn, fillDir));
		float vis = SkyVisibility(input.FragPos, false);
		float stat = StaticShadowLight(input.FragPos);
		float lit = ShadowParams.x != 0 ? saturate((stat - ShadowParams.y) / max(1 - ShadowParams.y, 1e-3)) : 1;
		float blob = BlobLight(input.FragPos);
		// the bounce: the dynamic GI's (RenderSettings::dynamicGI) light of the ground and the
		// buildings around, in their colours; else the sun's off the ground's own colour
		float3 bounce = GIRegion.w != 0 ? BounceLight(input.FragPos, n, vis)
			: tex.rgb * 1.4 * saturate(SunDirection.y) * (1 - vis) * SkyOccLight.y * ShadowParams.w;
		float share = SkyOccLight.x;
		// the depth pre-pass's masks: the ray-traced shadow on the sun's light, the occlusion on
		// the sky's and the bounce
		// (the parallax relief's own shadow on the sun's, the ORM map's occlusion on the sky's and
		// the bounce: 1 without them)
		const float shown = CloudLight(input.FragPos) * lerp(SkyOccLight.z, 1, lit) * blob * RtSunMask(input.Pos) * TerrainPomShadow;
		const float sunVis = shown * ShadowParams.w;
		// (linear lighting: the sun's and the sky's light to linear light, Lin, with the clouds, the
		// shadows, the visibility and the occlusion already on them; the sun as strong as flat ground
		// in the same shade needs to be as bright as with the display values added up, LinearSun. The bounce, the windows' pools in it
		// and the fires are added to that sum as display values: in linear light a faint glow next to
		// any other light all but vanished. The sum times the texture's linear colour; back at the
		// end, Unlin)
		const float skySeen = share * vis * lerp(1, blob, 0.5) * AoMask(input.Pos) * TerrainOrm.r;
		const float3 skyFlat = Lin(SkyAmbient(float3(0, 1, 0)) * (skySeen * (0.25 + 0.85 * fillDir.y)));
		const float3 sunL = LinearSun((1 - share) * 1.05 * sunVis, skyFlat, max(SunDirection.y, 0.15), 1e4);
		const float3 sunSky = sunL * sunLight + Lin(SkyAmbient(n) * (skySeen * (0.25 + 0.85 * fill)));
		const float3 l3 = Lin((Unlin(sunSky) + bounce * (AoMask(input.Pos) * TerrainOrm.r) + FireLight(input.FragPos, n)) * input.Color.rgb);
		float4 lc = float4(l3 * Lin(tex.rgb), input.Color.a * tex.a);
		// an ORM map: the models' PBR terms in place of the plain Fresnel (the light already holds
		// the occlusion; the sun's highlight under the same shadows as its light)
		lc.rgb = Unlin(lc.rgb);
		if (TerrainPbr != 0)
			lc.rgb = TerrainPbrLight(l3, Lin(tex.rgb), input.FragPos, normalize(wn), (1 - share) * sunVis, vis * AoMask(input.Pos));
		// Ultra's lamps and windows (DirectWindowLight): direct light, past the occlusion
		if (GIRegion.w != 0)
			lc.rgb += CastLightOn(input.Color.rgb * tex.rgb * (1 - TerrainOrm.b * TerrainPbr), DirectWindowLight(input.FragPos, n));
		if (TerrainPbr == 0)
			lc.rgb = TerrainFresnel(lc.rgb, input.FragPos, normalize(wn), vis);
		lc.rgb += SnowGlint(input.FragPos, n) * GlintTint() * CloudLight(input.FragPos) * RtSunMask(input.Pos) * lerp(SkyOccLight.z, 1, lit) * FarShadow;
		float4 gc = lerp(lc, float4(FogTint(input.FragPos), FogColor.a), input.Fog);
		return float4(GradeColour(gc.rgb), gc.a);
	}

	// BumpOn & 2 (RenderSettings::terrainOriginalLight): the original's per-vertex Dot3 light
	// vector. It is the sun in the slope's tangent frame, but its up component is at least 1/3
	// (the sides shortened to keep it unit length), so faces turned away from the sun keep a
	// third of the light (fitted to its traced vertices; RE repository,
	// docs/engine/original-comparison.md)
	float3 vertexNormal = input.Norm;
	if (BumpOn & 2) {
		float3 n = normalize(vertexNormal);
		float3 t = normalize(tangent - n * dot(tangent, n));
		float3 b = normalize(bitangent - n * dot(bitangent, n) - t * dot(bitangent, t));
		float3 l = float3(dot(SunDirection, t), dot(SunDirection, n), dot(SunDirection, b));
		if (l.y < 1.0 / 3.0) {
			l.xz *= 0.9428090 / max(length(l.xz), 1e-5); // sqrt(8/9)
			l.y = 1.0 / 3.0;
		}
		// the filtered normal as it is, as the original's DOTPRODUCT3 stage: rough bump maps
		// average to a shorter normal in the distance, which darkens them
		lum = (BumpOn & 1) ? dot(nrm, l) : l.y;
		lum = clamp(lum, 0, 1);
	}
	else if(BumpOn & 1) {
		float3 actnorm = nrm.xxx * tangent + nrm.yyy * vertexNormal + nrm.zzz * bitangent;
		lum += clamp(dot(normalize(actnorm), SunDirection), 0, 1);
		lum = clamp(lum, 0, 1);
	}
	else {
		lum += clamp(dot(vertexNormal, SunDirection), 0, 1);
		lum = clamp(lum, 0, 1);
	}
	const float sunVis = CloudLight(input.FragPos) * StaticShadowLight(input.FragPos) * lerp(ShadowParams.y, 1, RtSunMask(input.Pos)) * AoMask(input.Pos)
		* BlobLight(input.FragPos) * TerrainPomShadow;
	lum *= sunVis;
	float3 light = (lum * TerrainOrm.r).xxx + FireLight(input.FragPos, normalize(input.Norm));
	float4 lc = float4(light, 1) * input.Color * tex;
	if (TerrainPbr != 0) {
		float3 n = normalize(input.Norm);
		if (BumpOn & 1) {
			float3 t = normalize(tangent - n * dot(tangent, n));
			float3 b = normalize(bitangent - n * dot(bitangent, n) - t * dot(bitangent, t));
			n = normalize(nrm.x * t + nrm.y * n + nrm.z * b);
		}
		lc.rgb = TerrainPbrLight(Lin(light * input.Color.rgb), Lin(tex.rgb), input.FragPos, n, sunVis, 1);
	}
	else
		lc.rgb = TerrainFresnel(lc.rgb, input.FragPos, normalize(input.Norm), 1);
	lc.rgb += SnowGlint(input.FragPos, normalize(input.Norm)) * GlintTint() * CloudLight(input.FragPos) * lerp(ShadowParams.y, 1, RtSunMask(input.Pos)) * FarShadow;
	float4 c = lerp(lc, float4(FogTint(input.FragPos), FogColor.a), input.Fog);
	return float4(GradeColour(c.rgb), c.a);
}

// The tile's own picture: its texel in the 4 x 4 atlas, not bleeding into the neighbours
float2 AtlasUV(float2 texcoord)
{
	// Compute the length of a half pixel in the current mipmap
	float lod = inpTexture.CalculateLevelOfDetail(inpSampler, texcoord);
	uint aw, ah, levels; // the atlas: 256 texels, or more in a high-resolution mod
	inpTexture.GetDimensions(0, aw, ah, levels);
	float ha = 0.5 / max(aw >> (int)ceil(lod), 1u);

	float2 stc = clamp(texcoord, float2(ha,ha), float2(1.0-ha,1.0-ha));
	float2 tile = floor(stc / float2(0.25,0.25)); // tile index in the 4x4 atlas
	float2 subuv = fmod(stc, float2(0.25,0.25)); // coords inside the used tile

	return clamp(subuv, float2(ha,ha), float2(0.25-ha,0.25-ha)) + tile*0.25;
}

// The ground's parallax occlusion mapping (RenderSettings::pomTerrain, tiles with a height map),
// as the models' PrepareSurface: the relief is metric (the UV's world gradients from the screen
// derivatives, so the atlas cell's turn and flips come with them); the view ray steps down until
// it meets the relief, refined between the last two steps; from there a ray towards the sun
// finds whether relief above shades the point (TerrainPomShadow). The ray stays inside the
// tile's own 64-texel cell of the atlas (wrapped inside it, half a texel of the mip in): it never reads the
// neighbouring cells' pictures. Skipped where the relief is under a third of a pixel deep.
float PomGroundDepth(float2 uv, float2 dx, float2 dy)
{
	return (1 - reliefTexture.SampleGrad(inpSampler, uv, dx, dy).r) * TerrainPom.w;
}

// A ray that leaves its cell wraps round inside it (the cells' pictures tile): clamped at the
// cell's edge, it had smeared the edge's texels into stretched strips along every tile's border
float2 CellWrap(float2 p, float2 cell0, float2 lo, float2 hi)
{
	return clamp(cell0 + frac((p - cell0) * 4) * 0.25, lo, hi);
}

float2 TerrainParallax(VS_OUTPUT input, float2 uv, float2 dx, float2 dy)
{
	const float range = TerrainPom.w;
	float3 n = normalize(input.Norm);
	float3 dp1 = ddx(input.FragPos), dp2 = ddy(input.FragPos);
	if (range < max(length(dp1), length(dp2)) * 0.33)
		return uv;
	float3 dp2perp = cross(dp2, n), dp1perp = cross(n, dp1);
	float det = dot(dp1, dp2perp);
	if (abs(det) < 1e-14)
		return uv;
	float3 gu = (dp2perp * dx.x + dp1perp * dy.x) / det; // du per world unit
	float3 gv = (dp2perp * dx.y + dp1perp * dy.y) / det;
	// the cell's bounds, half a texel of the mip in (as AtlasUV)
	float lod = reliefTexture.CalculateLevelOfDetail(inpSampler, uv);
	uint aw, ah, levels;
	reliefTexture.GetDimensions(0, aw, ah, levels);
	const float ha = 0.5 / max(aw >> (int)ceil(max(lod, 0)), 1u);
	const float2 cell0 = floor(saturate(uv) * 4 - 1e-4) * 0.25;
	const float2 lo = cell0 + ha, hi = lo - 2 * ha + 0.25;
	float3 e = normalize(input.FragPos - FogCamera.xyz);
	float en = max(-dot(e, n), 0.15);
	float3 lat = (e + n * en) / en;
	float2 uvPerDepth = float2(dot(gu, lat), dot(gv, lat));
	const int steps = max((int)lerp(TerrainPom.x, TerrainPom.y, en), 1);
	const float stepDepth = range / steps;
	// the heights the ray reads blurred to its step (a step's UV travel against a pixel's): at a
	// grazing view a step jumps several texels, and sharp heights then came out as square
	// terraces; read at the mip of the step, the relief stays smooth
	const float stepUv = length(uvPerDepth) * stepDepth;
	const float blur = max(1, stepUv / max(max(length(dx), length(dy)), 1e-8));
	const float2 mdx = dx * blur, mdy = dy * blur;
	// (the ray's UV unwrapped, so the refinement between two steps never spans a wrap; wrapped
	// for each read and at the end)
	float2 start = uv;
	float d = 0;
	float gap = PomGroundDepth(uv, mdx, mdy);
	[loop] for (int i = 1; i <= steps && gap > 0; i++) {
		float nd = stepDepth * i;
		float2 nuv = start + uvPerDepth * nd;
		float ngap = PomGroundDepth(CellWrap(nuv, cell0, lo, hi), mdx, mdy) - nd;
		if (ngap <= 0) {
			float t = gap / (gap - ngap);
			uv = lerp(uv, nuv, t);
			d = lerp(d, nd, t);
			gap = 0;
			break;
		}
		uv = nuv; d = nd; gap = ngap;
	}
	uv = CellWrap(uv, cell0, lo, hi);
	float3 l = normalize(SunDirection);
	float ln = dot(l, n);
	const int sh = (int)TerrainPom.z;
	if (sh > 0 && ln > 0.02 && d > 1e-4) {
		float3 latl = (l - n * ln) / ln;
		float2 uvPerRise = float2(dot(gu, latl), dot(gv, latl));
		float occl = 0;
		[loop] for (int j = 1; j <= sh; j++) {
			float rise = d * j / sh;
			float above = (d - rise) - PomGroundDepth(CellWrap(uv + uvPerRise * rise, cell0, lo, hi), mdx, mdy);
			occl = max(occl, saturate(above / range * 6 * (1 - (float)j / (sh + 1))));
		}
		TerrainPomShadow = 1 - occl;
	}
	return uv;
}

float4 PS(VS_OUTPUT input) : SV_Target
{
	FarShadow = NearFarShadow(input.FragPos);
	float2 fuv = AtlasUV(input.Texcoord);
	float4 tex, ns;
	if (TerrainMat.y != 0 && TerrainPom.x > 0) {
		// (the triangle's own UV derivatives: the relief's steps make no seams in the mips)
		const float2 dx = ddx(input.Texcoord), dy = ddy(input.Texcoord);
		fuv = TerrainParallax(input, fuv, dx, dy);
		tex = inpTexture.SampleGrad(inpSampler, fuv, dx, dy);
		ns = normalTexture.SampleGrad(inpSampler, fuv, dx, dy);
		if (TerrainMat.z != 0)
			TerrainOrm = ormTexture.SampleGrad(inpSampler, fuv, dx, dy).rgb;
	}
	else {
		tex = inpTexture.Sample(inpSampler, fuv);
		ns = normalTexture.Sample(inpSampler, fuv);
		if (TerrainMat.z != 0)
			TerrainOrm = ormTexture.Sample(inpSampler, fuv).rgb;
	}
	TerrainPbr = TerrainMat.z;
	float3 nrm = ns.xyz * 2 - 1;
	// an override pack's normal map (+z out; z from x and y, as a BC5 map has only those) into
	// the shader's layout (x along u, y up, z along v): the tile's tangent and bitangent follow
	// its cell's turn and flips (BuildEnhancedTerrainVertices)
	if (TerrainMat.x != 0) {
		nrm.z = sqrt(saturate(1 - dot(nrm.xy, nrm.xy)));
		nrm = nrm.xzy;
	}
	// Extend map: over the near ring's last part its tiles' pictures give way to their mean
	// colours (the atlas' 4 x 4 mip, a texel per tile) and flat normals, as the far rings beyond
	// show them (the textured ground had stopped short against the plain one, the play test of
	// 2026-11-10)
	// (in two steps: first the picture's own coarser mips, at most 4 texels per tile, then the
	// smooth field of the materials' colours the far rings show: the tiles' own mean colours had
	// drawn blocks, the play test of 2026-11-11)
	float k = NearToFarSea(input.FragPos), kt = NearTexFade(input.FragPos);
	if (kt > 0) {
		uint aw, ah, levels;
		inpTexture.GetDimensions(0, aw, ah, levels);
		float lod = min(inpTexture.CalculateLevelOfDetail(inpSampler, input.Texcoord) + 4 * smoothstep(0, 0.7, kt), max((float)levels - 5, 0));
		float ha = 0.5 / max(aw >> (int)ceil(lod), 1u);
		float2 stc = clamp(input.Texcoord, ha, 1 - ha);
		float2 tile = floor(stc / 0.25);
		float2 cuv = clamp(fmod(stc, 0.25), ha, 0.25 - ha) + tile * 0.25;
		tex.rgb = lerp(tex.rgb, inpTexture.SampleLevel(inpSampler, cuv, lod).rgb, smoothstep(0, 0.5, kt));
		float2 g = input.FragPos.xz / 5 + TessParams.w;
		float3 field = nearColourTexture.SampleLevel(inpSampler, (g + 0.5) / (TessGrid.xy + 1), 0).rgb;
		// (with the far land's pictures, the field with them too, as the far rings show it)
		field = saturate(field * FarDetail(input.FragPos, field));
		tex.rgb = lerp(tex.rgb, field, smoothstep(0.35, 1, kt));
		nrm = normalize(lerp(nrm, float3(0, 1, 0), kt));
		ScreenMasks = 1 - k;
	}
	float4 c = ShadeTerrain(input, tex, nrm, input.Tangent, input.Bitangent);
	// the tide's wet sand and pools: the sky and the sun mirrored (the ground without an ORM map;
	// with one the lighting's own, by its roughness)
	// (and the rain's: its wet ground a weaker film, its puddles as the tide's pools, rippled)
	// The rain's mirror: the camera looks down on the ground, where the Fresnel alone leaves a
	// puddle as dark as the soil; a puddle mirrors at least 30 % of the sky, the wet ground 6 %
	// (the ground with an ORM map too: its own Fresnel is as small)
	const float sheen = TerrainPbr == 0 ? max(TideWet, max(RainPuddle, RainWet * 0.6)) : 0;
	// (the wet ground's by its roughness: its smoother parts mirror more)
	const float rainMirror = max(RainPuddle * 0.3, RainWet * 0.06 * (TerrainPbr != 0 ? saturate(1.35 - 1.7 * TerrainOrm.g) : 1));
	if (max(sheen, rainMirror) > 0.01) {
		float3 v = normalize(FogCamera.xyz - input.FragPos);
		// (the bump map's normal, the slope's a third levelled: the film lies flatter than the
		// ground's grain; with the vertex normal alone the sheen had no relief at all, play test 17)
		float3 wn = normalize(lerp(TerrainBumpN, float3(0, 1, 0), 0.35) + RainTilt);
		float fres = 0.02 + 0.98 * pow(1 - saturate(dot(wn, v)), 5);
		float3 r = reflect(-v, wn);
		float cloud = CloudLight(input.FragPos);
		float3 sky = SkyAlongAt(input.FragPos, r) * lerp(1, cloud, 0.5);
		float glint = pow(saturate(dot(r, normalize(SunDirection))), 240) * GlintLight() * cloud;
		c.rgb += GradeColour((sky * fres * 0.55 + glint * GlintTint() * 0.6) * sheen + sky * rainMirror * 0.55 * (1 - fres)) * (1 - input.Fog);
	}
	return c;
}

// The dynamic GI's terrain albedo (DiligentGI): the whole map from straight above, the tiles'
// colours at the coarse mip the bake's few texels per tile pick, times the vertex shade
float4 PS_Albedo(VS_OUTPUT input) : SV_Target
{
	float4 tex = inpTexture.Sample(inpSampler, AtlasUV(input.Texcoord));
	return float4(tex.rgb * input.Color.rgb, 1);
}

// Extend map's far rings (ExtendMap.h, FarTerrain): a colour and a normal per vertex, lit and
// hazed by the terrain's own ShadeTerrain (a flat normal map: the vertex normal); the colour's
// alpha is 0 on water (Texcoord.x 1: a flat surface). Only the scene's own fog (FogAmount, FogTint):
// no haze of their own, so dawn, dusk and the sun over the haze look on them as on the map
// The far land's terrain shadow at a vertex: its horizon's height (an angle, a byte per 45
// degrees of the compass, FarVertex::horizon; all 255: none worked out) towards the sun, the sun's
// height against it over a few degrees, so the shadows' edges stay soft at the rings' coarse grid

VS_OUTPUT VS_Far(float3 Pos3 : ATTRIB0, uint NormalPacked : ATTRIB1, uint ColourPacked : ATTRIB2, uint Horizon0 : ATTRIB3, uint Horizon1 : ATTRIB4, uint Water : ATTRIB5)
{
	VS_OUTPUT o = (VS_OUTPUT)0;
	o.Pos = mul(float4(Pos3, 1), Transform);
	o.FragPos = Pos3;
	float3 n = normalize(Unpack1010102(NormalPacked).xyz * 2 - 1);
	o.Norm = n;
	o.Color = float4(float3(ColourPacked & 255, (ColourPacked >> 8) & 255, (ColourPacked >> 16) & 255) / 255.0, 1);
	o.Texcoord = float2((ColourPacked >> 24) < 128 ? 1 : 0, FarSunLight(Horizon0, Horizon1));
	o.Fog = FogAmount(Pos3, distance(Pos3, FogCamera.xyz));
	// (the water's kind and coast distance in the tangent: PS_Far works its tangents out again)
	o.Tangent = float3((Water & 255) / 255.0, (Water >> 16) / 4.0, 0);
	o.Bitangent = float3(0, 0, 0);
	return o;
}
float4 PS_Far(VS_OUTPUT input) : SV_Target
{
	// (the far sea is drawn by PS_FarSea, with the water's resources)
	if (input.Texcoord.x > 0.5)
		discard;
	ScreenMasks = 0;
	FresnelShare = 0.25;
	FarShadow = saturate(input.Texcoord.y);
	float3 n = normalize(input.Norm);
	float3 t = normalize(cross(n, float3(0, 0, 1)));
	// (its colour as the texture, so the weather's snow, wet and dry ground go over it: on a white
	// texture times the colour the snow had stayed green, the play test of 2026-11-12)
	float4 albedo = float4(saturate(input.Color.rgb * FarDetail(input.FragPos, input.Color.rgb)), 1);
	input.Color = float4(1, 1, 1, 1);
	float4 c = ShadeTerrain(input, albedo, float3(0, 1, 0), t, cross(t, n));
	// the last ring's outer part going over into the ground beyond (to the horizon)
	float k = FarGroundShare(input.FragPos);
	if (k > 0) {
		float3 d = input.FragPos - FogCamera.xyz;
		float t = max(length(d), 1e-3);
		c.rgb = lerp(c.rgb, GradeColour(lerp(FarGroundColour(d / t, t), FogTint(input.FragPos), input.Fog) + sFarGroundGlint * input.Fog * 0.75), k);
	}
	return c;
}
float4 PS_FarSea(VS_OUTPUT input) : SV_Target
{
	if (input.Texcoord.x <= 0.5)
		discard;
	float3 world = input.FragPos;
	float fresh = saturate(input.Tangent.x);
	float3 c = FarSeaColour(world, input.Pos, true, float4(0, 0, 0, 0), fresh);
	// the last ring's outer part going over into the ground beyond (to the horizon)
	float k = FarGroundShare(world);
	float3 groundGlint = 0; // (the ground beyond's, through the fog: sFarGroundGlint)
	if (k > 0) {
		float3 d = world - FogCamera.xyz;
		float t = max(length(d), 1e-3);
		c = lerp(c, FarGroundColour(d / t, t), k);
		groundGlint = sFarGroundGlint * k;
	}
	float4 o = float4(GradeColour(lerp(c, FogTint(world), input.Fog) + GlintThroughFog(sFarGlint, input.Fog) * (1 - k)), 1);
	// its ice: the rivers' and lakes' whole, the sea's out from the coasts
	return IceOver(o + float4(groundGlint * input.Fog * 0.75, 0), world, IceShare(world, 1 - fresh, input.Tangent.y) * (1 - k), input.Tangent.y, input.Pos);
}

// Extend map's far land trees (RenderSettings::farLandTrees, FarTrees.h): a quad per tree facing
// the camera (turning about the upright), the picture of its model from the side nearest the
// camera's, lit as the far land (ShadeTerrain with the picture's crown normal: the sun, its
// terrain shadow at the tree's far vertex, the sky, the weather's snow, the haze). Beyond
// FarTreeParams.y they thin out, the ones left bigger (as much of the wood covered at any
// distance, fewer and fewer of them).
cbuffer FarTreeBuffer
{
	float4 FarTreeSize[16]; // per model: the picture's width, height and foot (world units)
	float4 FarTreeMix[4];   // the models' shares, summed up (16)
	float4 FarTreeParams;   // x the models, y the distance all trees stand to, z their reach
};
Texture2DArray farTreeColour;
Texture2DArray farTreeNormal;
SamplerState farTreeSampler;

// A far tree's model (its layer), its size (times the model's) and whether it is drawn (thinned
// out with the distance: the ones left bigger), the same for the tree and its shadow
bool FarTreeShape(float3 Root, uint Packed, out int layer, out float s)
{
	float size = 0.75 + ((Packed >> 8) & 255) / 255.0 * 0.6;
	float pick = ((Packed >> 16) & 255) / 255.0;
	layer = 0;
	[unroll] for (int i = 0; i < 15; i++)
		layer += pick > FarTreeMix[i / 4][i % 4] ? 1 : 0;
	layer = min(layer, (int)FarTreeParams.x - 1);
	float dist = length((FogCamera.xyz - Root).xz);
	float keep = saturate(FarTreeParams.y / max(dist, 1));
	float thin = frac(sin(dot(Root.xz, float2(12.9898, 78.233))) * 43758.5453);
	s = size * min(rsqrt(max(keep, 1e-3)), 1.6);
	return thin <= keep;
}

// The trees' ground shadows (RenderSettings::farLandTreeShadows): a quad on the ground per tree,
// darkening what is drawn (multiplied in): a soft blob at its foot, and its crown's shadow cast
// away from the sun, the longer the lower the sun (up to 2.5 times the tree's height), its ellipse
// stretched along it. Fading as the sun goes down, under clouds, in the terrain's shadow, in the
// haze. Tangent: the pixel along and across the shadow; Bitangent: the crown shadow's centre and
// radii along and across.
// A tree's ground shadow quad (the far trees' and the near ones'): corner VertexId of the quad
// under a tree standing at Root, h high with a crown of radius r, on a ground of the given slope
// (height per unit along x and z). The foot's patch is at least a fifth of the height across and
// two pixels or so, so that thin trees (pines, cedars) keep one too, lighter (Tangent.z: its
// radius; Norm.x: its strength, 1 for a patch as wide as the crown). Returns false when the sun
// is down.
bool TreeShadowCorner(float3 Root, float h, float r, float2 slope, uint VertexId, inout VS_OUTPUT o)
{
	static const float2 corner[6] = { float2(0, -1), float2(1, -1), float2(1, 1), float2(0, -1), float2(1, 1), float2(0, 1) };
	float3 l = normalize(SunDirection);
	float dist = length((FogCamera.xyz - Root).xz);
	float hc = 0.62 * h;                  // the crown centre's height
	float tanE = max(l.y / max(length(l.xz), 1e-3), 0.25);
	float2 away = length(l.xz) > 1e-3 ? -normalize(l.xz) : float2(1, 0);
	float2 side = float2(-away.y, away.x);
	float d = min(hc / tanE, 2.5 * h);    // the crown shadow's centre along the ground
	float a = min(r / max(l.y, 0.25), 2.5 * r) ; // its radius along (stretched as the sun gets low)
	float footN = 0.75 * r;               // the foot's patch as the crown is wide
	float footR = max(footN, max(0.1 * h, 0.0022 * dist));
	float w = max(r, footR);
	float2 c = corner[VertexId];
	float u = lerp(-1.07 * footR, d + a, c.x), v = c.y * w;
	// (on the ground's slope under the tree, a little above it: more the farther, for the depth's
	// precision)
	float2 off = away * u + side * v;
	float lift = 0.4 + 0.0008 * dist;
	float3 p = Root + float3(off.x, dot(slope, off) + lift, off.y);
	o.Pos = mul(float4(p, 1), Transform);
	o.FragPos = p;
	o.Norm = float3(lerp(0.45, 1, saturate(footN / footR)), 0, 0);
	o.Color = float4(1, 1, 1, 1);
	o.Fog = FogAmount(p, distance(p, FogCamera.xyz));
	o.Tangent = float3(u, v, footR);
	o.Bitangent = float3(d, a, r);
	return l.y > 0.02;
}
// How much a tree's ground shadow darkens this pixel: the foot's patch in any light (the crown
// hides the sky there: as occlusion, footDark at most), the crown's shadow with the sun alone
// (crownDark at most, times sun)
float TreeShadowDark(VS_OUTPUT input, float sun, float crownDark, float footDark)
{
	float u = input.Tangent.x, v = input.Tangent.y;
	float d = input.Bitangent.x, a = input.Bitangent.y, r = input.Bitangent.z;
	float2 q = float2((u - d) / a, v / r);
	float crown = saturate(1 - dot(q, q));
	float2 f = float2(u, v) / input.Tangent.z;
	float foot = saturate(1 - dot(f, f));
	float dark = max(crown * crown * crownDark * sun, foot * foot * footDark * input.Norm.x);
	return dark * (1 - input.Fog);
}

VS_OUTPUT VS_FarTreeShadow(float3 Root : ATTRIB0, uint Packed : ATTRIB1, uint Horizon0 : ATTRIB2, uint Horizon1 : ATTRIB3, uint VertexId : SV_VertexID)
{
	VS_OUTPUT o = (VS_OUTPUT)0;
	int layer;
	float s;
	if (!FarTreeShape(Root, Packed, layer, s)) {
		o.Pos = float4(0, 0, -1, 1);
		return o;
	}
	float4 sz = FarTreeSize[layer];
	float2 slope = (float2((Packed >> 24) & 15, (Packed >> 28) & 15) - 8) / 7 * 0.6;
	if (!TreeShadowCorner(Root, (sz.z + sz.y) * s, 0.4 * sz.x * s, slope, VertexId, o)) {
		o.Pos = float4(0, 0, -1, 1);
		return o;
	}
	o.Texcoord = float2(saturate(normalize(SunDirection).y * 5), FarSunLight(Horizon0, Horizon1));
	return o;
}
float4 PS_FarTreeShadow(VS_OUTPUT input) : SV_Target
{
	// (test runs: "WKB_FARTREE_SHADOWTEST": the whole quad red, as drawn)
	if (FarTreeParams.w != 0)
		return float4(1, 0, 0, 1);
	float sun = input.Texcoord.x * saturate(input.Texcoord.y) * CloudLight(input.FragPos);
	return float4((1 - TreeShadowDark(input, sun, 0.55, 0.55)).xxx, 1);
}

// The near trees' ground shadows (RenderSettings::treeGroundShadows): the forest's trees (Forest.h)
// where the sun's shadow map doesn't reach (it covers a square in front of the camera) and no
// ray-traced shadows are on: the same quads as the far trees' (TreeShadowCorner), as dark as the
// shadow map's shadows, fading in at the map's edge. Per tree: its foot, height, crown radius and
// the ground's slope (x and z, 16 bits each, 1/4096 steps).
VS_OUTPUT VS_NearTreeShadow(float3 Root : ATTRIB0, float2 Size : ATTRIB1, uint Slope : ATTRIB2, uint VertexId : SV_VertexID)
{
	VS_OUTPUT o = (VS_OUTPUT)0;
	// (in the shadow map's square: its own shadows there, the patch fading in over its edge)
	float inMap = 0;
	if (ShadowParams.x != 0) {
		float4 sp = mul(float4(Root, 1), ShadowMatrix);
		inMap = 1 - saturate((max(abs(sp.x), abs(sp.y)) - 0.8) / 0.2);
	}
	float2 slope = (float2(Slope & 0xFFFF, Slope >> 16) - 32768) / 4096;
	if (Size.x <= 0 || inMap >= 1 || !TreeShadowCorner(Root, Size.x, Size.y, slope, VertexId, o)) {
		o.Pos = float4(0, 0, -1, 1);
		return o;
	}
	o.Texcoord = float2(saturate(normalize(SunDirection).y * 5), 1 - inMap);
	return o;
}
float4 PS_NearTreeShadow(VS_OUTPUT input) : SV_Target
{
	float sun = input.Texcoord.x * CloudLight(input.FragPos);
	float shade = 1 - ShadowParams.y; // the shadow map's darkness (staticShadowLight)
	return float4((1 - TreeShadowDark(input, sun, shade, 0.4) * input.Texcoord.y).xxx, 1);
}

VS_OUTPUT VS_FarTree(float3 Root : ATTRIB0, uint Packed : ATTRIB1, uint Horizon0 : ATTRIB2, uint Horizon1 : ATTRIB3, uint VertexId : SV_VertexID)
{
	static const float2 corner[6] = { float2(-1, 0), float2(1, 0), float2(1, 1), float2(-1, 0), float2(1, 1), float2(-1, 1) };
	VS_OUTPUT o = (VS_OUTPUT)0;
	float yaw = (Packed & 255) / 256.0 * 6.2831853;
	int layer;
	float s;
	if (!FarTreeShape(Root, Packed, layer, s)) {
		o.Pos = float4(0, 0, -1, 1); // (all six corners in one point: nothing drawn)
		return o;
	}
	float3 toCam = FogCamera.xyz - Root;
	float4 sz = FarTreeSize[layer];
	float2 d = normalize(toCam.xz + float2(1e-4, 0));
	float3 right = float3(-d.y, 0, d.x);
	float2 c = corner[VertexId];
	float3 p = Root + right * (c.x * 0.5 * sz.x * s) + float3(0, (sz.z + c.y * sz.y) * s, 0);
	// the side nearest the camera's (the world's angle plus the tree's turn: the model's angle)
	float th = atan2(d.y, d.x) + yaw;
	float view = fmod(round(th / (6.2831853 / 8)) + 64, 8);
	o.Pos = mul(float4(p, 1), Transform);
	o.FragPos = p;
	o.Norm = float3(d.x, 0, d.y);
	o.Color = float4(1, 1, 1, 1);
	o.Texcoord = float2(0, FarSunLight(Horizon0, Horizon1));
	o.Fog = FogAmount(p, distance(p, FogCamera.xyz));
	o.Tangent = float3((view + c.x * 0.5 + 0.5) / 8, 1 - c.y, layer);
	o.Bitangent = right;
	return o;
}
float4 PS_FarTree(VS_OUTPUT input) : SV_Target
{
	float4 tex = farTreeColour.Sample(farTreeSampler, input.Tangent);
	if (tex.a < 0.5)
		discard;
	float3 nv = farTreeNormal.Sample(farTreeSampler, input.Tangent).xyz * 2 - 1;
	float3 toCam = normalize(input.Norm);
	float3 right = normalize(input.Bitangent);
	float3 n = normalize(right * nv.x + float3(0, 1, 0) * nv.y + toCam * nv.z);
	ScreenMasks = 0;
	FresnelShare = 0;
	FarShadow = saturate(input.Texcoord.y);
	input.Norm = n;
	float3 t = normalize(cross(n, abs(n.z) < 0.9 ? float3(0, 0, 1) : float3(1, 0, 0)));
	return ShadeTerrain(input, float4(tex.rgb, 1), float3(0, 1, 0), t, cross(t, n));
}
)---";

// A tile's two triangles as corners of its four vertices (0 (x, z), 1 (x + 1, z), 2 (x + 1, z + 1),
// 3 (x, z + 1)): cut from 1 to 3 as the original, or from 0 to 2 where wkbai's own map has its
// tile cut that way (Terrain::tileCut02: a cliff across the diagonal drawn straight)
static std::array<int, 6> TileCorners(const Terrain* terrain, int x, int z)
{
	if (terrain->tileCut02(x, z))
		return { 0, 3, 2, 0, 2, 1 };
	return { 0, 3, 1, 1, 3, 2 };
}

// The corner-cut weights at the vertices (Terrain::cornerCutVertex), for the tessellated surface
static std::vector<float> CornerCutWeights(const Terrain* terrain, int x0, int z0, int x1, int z1)
{
	std::vector<float> w((size_t)(x1 - x0 + 1) * (z1 - z0 + 1), 0.0f);
	if (!terrain->adaptiveDiagonals)
		return w;
	size_t i = 0;
	for (int z = z0; z <= z1; z++)
		for (int x = x0; x <= x1; x++)
			w[i++] = terrain->cornerCutVertex(x, z);
	return w;
}

// A near tree's ground shadow (VS_NearTreeShadow): its foot, height and crown radius (0: none,
// the slot is free or the tree gone), the ground's slope under it (x, z: 16 bits each, 1/4096
// steps around 32768)
struct NearTreeShadow {
	float x, y, z;
	float height, radius;
	uint32_t slope;
};
static_assert(sizeof(NearTreeShadow) == 24);

// The water as one level field (WKB_WATER_FIELD; the user's play test 18 of 17.9, 2026-12-10: seams,
// straight edges and plates in the air where the water's own quads, its banks, rings and the
// flood's quads met): one vertex per tile corner, shared by every tile round it, so the surface
// has no cracks; its level per corner by the rise now (base + rise x share, the flood's level +
// rise x its share, the higher), on the CPU (updateWaterField); a margin of one tile all round
// whose corners lie under the ground, so the water never ends in the air: the terrain cuts the
// shore per pixel. (BuildWaterField; tests: WKB_FIELD_CHECK prints the walls and any boundary over
// the ground, WKB_FIELD_DUMP writes the field for tools/waterscan.py)
struct WaterFieldData {
	uint32_t VW = 0, VH = 0;
	std::vector<float> base, share, dshare, dryMin, flood, floodShare, ground;
	std::vector<uint8_t> mesh; // per corner: 1 a corner of the field's tiles
	std::vector<uint8_t> boundary; // per corner: on the field's outer edge
	std::vector<uint8_t> step; // per corner: beside a tile over a cliff (its fall's sheet there)
	std::vector<float> courseOut; // per corner: how far outside a sloped stream's course (CourseOutside)
	std::vector<uint32_t> bank; // the corners near a sloped stream's course (SmoothStreamBanks)
	std::vector<uint8_t> level; // per corner: beside level water (a lake's, the sea's)
	std::vector<float> out; // RGBA per corner, as uploaded
	float builtRise = -1e30f;
	int edge = 0;
	bool farLand = false; // Extend map's far rings lie beyond the terrain's edge, their water at its levels
	bool on = false;
};

struct DiligentEnhancedTerrainRenderer::Impl {
	WaterFieldData field;
	RefCntAutoPtr<ITexture> waterFieldMap; // the field (waterFieldTexture, updateWaterField)
	void updateWaterField(IDeviceContext* ctx, float rise);
	// (the field worked out on a worker thread as the water rises and falls, ComputeWaterField: on the
	// render thread it had stalled every centimetre for 150-350 ms at +2.4 m; the last field drawn
	// meanwhile. Waited for before the field is rebuilt; its future waits on destruction.)
	std::vector<float> fieldJobOut;
	std::future<void> fieldJob;
	void waitWaterField() { if (fieldJob.valid()) fieldJob.get(); }
	RefCntAutoPtr<IPipelineResourceSignature> signature;
	RefCntAutoPtr<IPipelineState> pipeline;
	RefCntAutoPtr<ITexture> flowMap; // the water's flow, one texel per tile
	RefCntAutoPtr<ITexture> seaMap; // and where it is a sea's open water
	RefCntAutoPtr<ITexture> rapidsMap; // and a sloped river's rapids (SlopedRapids)
	RefCntAutoPtr<ITexture> coastMap; // and each tile's distance to the land (the sea's ice)
	RefCntAutoPtr<ITexture> backwaterMap; // and the flood a sloped river runs into (backwaterTexture)
	RefCntAutoPtr<ITexture> bankCutMap; // and how far a sloped river was lowered to the ground at its corners (bankCutTexture)
	RefCntAutoPtr<ITexture> floodCoverMap; // and the flood's cover at each tile corner (FloodCover)
	RefCntAutoPtr<ITexture> riverField; // the rivers' coordinates (BuildRiverField)
	RefCntAutoPtr<ITexture> riverWidth; // and their half width
	RefCntAutoPtr<ITexture> rivuletMap; // the rivulets over the lakes' beds (BuildRivulets)
	RefCntAutoPtr<ITexture> lakeLevelMap; // and the lakes' levels
	RefCntAutoPtr<ITexture> floodReachMap; // the rise each flooded corner needs to be reached (floodReachTexture)
	RefCntAutoPtr<ITexture> heightMap; // the vertex heights, for the tessellated terrain's surface
	RefCntAutoPtr<ITexture> cornerCutMap; // the vertices' corner-cut weights (Terrain::cornerCutVertex)
	// the corner-cut weights and, on wkbai's own maps, the tiles' cuts again (the editor changed
	// heights x0-x1, z0-z1, vertices of the drawn terrain)
	void updateCornerCuts(DiligentGfx* dgfx, Terrain* terrain, int x0, int z0, int x1, int z1);
	std::vector<uint8_t> tileCuts; // per tile: Terrain::tileCut02 when its indices were made
	bool cutsDirty = false;        // a tile's cut changed: the index lists again (rebuildIndices)
	// each chunk's index lists per texture pair again, as init made them
	bool rebuildIndices(Terrain* terrain);
	// wkbai's own maps: the cliff tiles whose flat half takes a level neighbour's picture
	// (FindTileDonors; their vertices after the tiles' own) and per tile its place among them or -1
	std::vector<TileDonor> donors;
	std::vector<int> donorSlot;
	void setDonors(Terrain* terrain, std::vector<TileDonor> list) {
		donors = std::move(list);
		donorSlot.assign(donors.empty() ? 0 : (size_t)terrain->width * terrain->height, -1);
		for (size_t i = 0; i < donors.size(); i++)
			donorSlot[donors[i].tile] = (int)i;
	}
	// tile (x, z)'s two triangles into perTexture (pairOf: a picture's texture pair index); a
	// donor tile's flat half with its donor's picture, from its own vertices after the tiles'
	template <class PairOf>
	void addTileIndices(Terrain* terrain, int x, int z, const PairOf& pairOf, std::map<int, std::vector<uint32_t>>& perTexture) const {
		const std::array<int, 6> k = TileCorners(terrain, x, z);
		const size_t t = (size_t)z * terrain->width + x;
		const uint32_t first = (uint32_t)(4 * t);
		auto& own = perTexture[pairOf(terrain->getTile(x, z)->texture)];
		const int slot = t < donorSlot.size() ? donorSlot[t] : -1;
		if (slot < 0) {
			for (const int c : k)
				own.push_back(first + c);
			return;
		}
		const TileDonor& d = donors[slot];
		for (int i = 0; i < 3; i++)
			own.push_back(first + k[(1 - d.half) * 3 + i]);
		const uint32_t alt = (uint32_t)(4 * ((size_t)terrain->width * terrain->height + slot));
		auto& other = perTexture[pairOf(terrain->getTile(d.donor % terrain->width, d.donor / terrain->width)->texture)];
		for (int i = 0; i < 3; i++)
			other.push_back(alt + k[d.half * 3 + i]);
	}
	RefCntAutoPtr<ITexture> nearColourMap; // Extend map's colour field (FarTerrain::nearColour)
	RefCntAutoPtr<ITexture> farDetailMap; // and the far land's pictures (FarDetailPictures)
	RefCntAutoPtr<ITexture> nearHorizonMap[2]; // and the copy's horizons (FarTerrain::nearHorizon)
	bool nearHorizonReal = false; // (not the 1 x 1 stand-in)
	bool tessellation = false; // the GPU can tessellate
	RefCntAutoPtr<IPipelineState> tessPipeline;
	// the depth pre-pass's (renderDepth, renderWaterDepth); depthOnly while it draws; prepared
	// after it, until the shading's render(); blobsOn: whether it drew the blob shadows' map
	RefCntAutoPtr<IPipelineState> depthPipeline, tessDepthPipeline, lakeDepthPipeline;
	bool depthOnly = false, prepared = false, blobsOn = false;
	ITextureView* depthTarget = nullptr; // renderDepth's
	RefCntAutoPtr<IPipelineState> highWaterPipeline; // RenderSettings::WATER_HIGH and up (High, Very high, Ultra)
	RefCntAutoPtr<IPipelineState> mediumWaterPipeline; // 3 (Medium): High's pixels on the flat surface
	RefCntAutoPtr<ITexture> sceneCopy; // the frame before the water, for its refraction and reflections
	bool rtReflections = false; // the ray-traced reflections are drawn this frame
	ITextureView* boundReflections = nullptr;
	ITextureView* boundWaterSun = nullptr;
	RefCntAutoPtr<ITexture> depthCopy; // and its depth
	static constexpr const char* SKY_NAMES[5] = { "skyFront", "skyRight", "skyBack", "skyLeft", "skyTop" };
	texture boundSky[5] = {}; // ShadowEnvironment::skyFaces as bound to lakeBinding
	bool refraction = false; // this frame
	RefCntAutoPtr<IBuffer> sunBuffer;
	float glintLight = 1.0f; // the glints' light this frame (WeatherParams3.w), for the falls' shadows
	RefCntAutoPtr<IBuffer> trnVertexBuffer;

	// a tile texture's maps: diffuse, normal map, and the override pack's ORM and height maps
	// (nullptr: the defaults below), the normal map's layout (native: +z out)
	struct TexturePair {
		texture first = nullptr, second = nullptr, orm = nullptr, height = nullptr;
		bool nativeNormal = false;
		bool operator<(const TexturePair& o) const { return std::tie(first, second, orm, height, nativeNormal) < std::tie(o.first, o.second, o.orm, o.height, o.nativeNormal); }
	};
	std::map<TerrainTexture*, TexturePair> textures;
	std::map<TexturePair, RefCntAutoPtr<IShaderResourceBinding>> bindings;
	// the material maps' defaults (no ORM: 1, 0.65, 0; no relief: a 1 x 1 white) and each
	// binding's TerrainMaterial buffer (native normal, height map, ORM map), by its three flags
	texture defaultOrm = nullptr, noHeight = nullptr;
	std::map<int, RefCntAutoPtr<IBuffer>> materialBuffers;
	// The terrain in chunks of CHUNK x CHUNK tiles, with their index lists per texture and their
	// water quads prebuilt, all in two index buffers on the GPU (landIndices, lakeIndices: per
	// texture chunk after chunk, the water chunk after chunk): each frame only the chunks'
	// bounding boxes are tested against the view, and the visible chunks' ranges drawn (one
	// multi-draw per texture, one for the water; neighbouring chunks' ranges joined). Until
	// 2026-11-22 the visible chunks' lists were copied into one list and streamed to the GPU every
	// frame, twice (depth and shading): ~10 ms of a frame on a big map.
	struct IndexRange { uint32_t first = 0, count = 0; };
	struct Chunk {
		Vector3 low, high;
		uint32_t grassFirst = 0, grassCount = 0; // its blades in grassBuffer
		int grassSlot = -1;                      // streamed grass: its slot in the pool (-1: none)
		std::vector<std::pair<int, std::vector<uint32_t>>> indicesPerTexture; // texture pair index
		std::vector<uint32_t> lakeIndices;
		std::vector<uint32_t> floodIndices; // the water over its land that floods (drawn while wkbai's floods rise)
		// their places in landIndices (per texture pair, as indicesPerTexture) and lakeIndices
		std::vector<std::pair<int, IndexRange>> landRanges;
		IndexRange lakeRange, floodRange;
	};
	std::vector<Chunk> chunks;
	bool chunksFullHeight = false; // their boxes widened to every height (updateHeightsIn, once)
	std::vector<TexturePair> texturePairs;
	RefCntAutoPtr<IBuffer> landIndices, lakeIndices;
	bool indicesDirty = true; // the chunks' lists changed: the index buffers made again
	void uploadIndices(IRenderDevice* device);
	std::vector<std::vector<MultiDrawIndexedItem>> frameIndices; // per texture pair, this frame
	std::vector<MultiDrawIndexedItem> frameLakeIndices;
	RefCntAutoPtr<IBuffer> lakeVertexBuffer;
	RefCntAutoPtr<IPipelineState> lakePipeline;
	RefCntAutoPtr<IPipelineState> grassPipeline;
	// Extend map's far rings (FarTerrain): their mesh, blocks and pipelines
	RefCntAutoPtr<IBuffer> farVertexBuffer, farIndexBuffer;
	std::vector<FarBlock> farBlocks;
	RefCntAutoPtr<IPipelineState> farPipeline, farDepthPipeline, farSeaPipeline;
	// the far land's trees (FarTrees.h): their instances (per far block a range), pictures, sizes
	RefCntAutoPtr<IBuffer> farTreeBuffer, farTreeConstants;
	std::vector<FarTreeRange> farTreeRanges;
	size_t farTreeTotal = 0;
	RefCntAutoPtr<IPipelineResourceSignature> farTreeSignature;
	RefCntAutoPtr<IShaderResourceBinding> farTreeBinding;
	RefCntAutoPtr<IPipelineState> farTreePipeline, farTreeShadowPipeline;
	RefCntAutoPtr<ITexture> farTreeColour, farTreeNormal;
	bool farTreesReady = false; // the pictures are in
	// the near trees' ground shadows (RenderSettings::treeGroundShadows): one per forest slot,
	// rebuilt when the forest changed (at most twice a second)
	RefCntAutoPtr<IBuffer> nearTreeBuffer;
	RefCntAutoPtr<IPipelineState> nearTreeShadowPipeline;
	size_t nearTreeCount = 0, nearTreeCapacity = 0;
	const void* nearTreeForest = nullptr;
	uint64_t nearTreeVersion = 0;
	uint32_t nearTreeBuiltAt = 0;
	std::vector<NearTreeShadow> nearTrees;
	void buildNearTreeShadows(IRenderDevice* device, IDeviceContext* ctx, const Forest& forest, const Terrain* terrain);
	RefCntAutoPtr<IBuffer> grassBuffer; // GrassBlade instances, chunk after chunk
	float grassBuiltDensity = 0; // the blades per square unit in grassBuffer (TerrainGrassBuilder::BuildDensity)
	void buildGrass(IRenderDevice* device, Terrain* terrain, float density);
	// A large map's grass doesn't fit one buffer (a 1024-tile map at 18 a square unit: 210 million
	// blades, 5 GB): above GRASS_BUDGET blades the grass is streamed instead. The buffer is a pool
	// of slots, each one chunk's blades at the built density; a chunk within the grass distance
	// gets a slot (the one used longest ago) and its blades built when it first needs them, a few
	// chunks a frame, nearest first.
	static constexpr size_t GRASS_BUDGET = 16u << 20;
	static constexpr int GRASS_SLOTS = 96;
	bool grassStreaming = false;
	uint32_t grassSlotCapacity = 0;
	std::vector<int> grassSlotChunk;       // per slot: the chunk in it (-1: free)
	std::vector<uint64_t> grassSlotUsed;   // per slot: the frame it was last drawn in
	uint64_t grassFrame = 0;
	TerrainGrassBuilder grassStream;       // keeps the pictures and the tiles' shares between chunks
	Terrain* grassTerrain = nullptr;
	void streamGrass(IDeviceContext* ctx, std::vector<const Chunk*>& wanted, const Vector3& cam);
	// the waves' parameters into WaveBuffer (made with device the first time), every frame: the
	// original's waves per region, with the lobby's wind each of its two seas' way, height and
	// length (WindWaves.h, waveField: by the wind and the fetch); and the tide's levels (g_tide)
	void writeWaves(IRenderDevice* device, IDeviceContext* ctx, const Terrain* terrain);
	WaveField waveField;
	WaveWaters waveWaters;
	uint64_t wavesTicks = 0;
	// the tide's map on the renderer's terrain (Tide.h: its own tiles, the server's ranges), made
	// again when the client's changes (g_tide.serial, its map)
	RefCntAutoPtr<ITexture> tideMap;
	const TideMap* tideBuiltFrom = nullptr;
	float tideMostRange = 0.0f;
	std::vector<uint8_t> tideSea; // (the terrain's open sea, BuildTideMap's seaCache; cleared for a new terrain)
	void buildTideMap(IDeviceContext* ctx, Terrain* terrain);
	// the wind field's shelter on the renderer's grid (g_windShelter sampled per tile), its revision
	RefCntAutoPtr<ITexture> windShelterMap;
	uint32_t windShelterRevision = ~0u;
	// a new map blended in over 2 s from the one shown (on the CPU, uploaded about 8 times a
	// second while it blends: no cost on the GPU, ~0.05 ms here), so the grass's calm and windy
	// patches move over instead of jumping
	std::vector<float> shelterFrom, shelterTo, shelterShown;
	uint64_t shelterBlendStart = 0, shelterLastUpload = 0;
	// the HD ripple layers' offsets with the lobby's wind (integrated: its speed changes never jump them)
	double ripple[4] = {};
	// the water's maps from the terrain and its water design: made the first time, written again
	// afterwards (the signature's static variables keep the same textures)
	void buildWaterMaps(IRenderDevice* device, IDeviceContext* ctx, Terrain* terrain);
	// the map whose tile textures the renderer has (KeepTileTextures)
	std::string tileTexturesMap;
	RefCntAutoPtr<ITexture> waveRegions[2]; // the sea regions' shares (BuildWaveRegions), 4 per texture
	RefCntAutoPtr<IBuffer> waveBuffer;      // cbuffer WaveBuffer
	RefCntAutoPtr<IShaderResourceBinding> lakeBinding;
	texture cloudMap = nullptr;
	// waterTexture: the map's Water_Surface (an HD pack's replacement if there is one);
	// originalWaterTexture: the original file for the Original level; boundWater: the one bound
	texture waterTexture = nullptr, originalWaterTexture = nullptr, rippleTexture = nullptr;
	ITextureView* boundWater = nullptr;
	// the Original level's deep colour: Water_Surface_DiffuseMap2's mean (originalWaterTexture
	// holds DiffuseMap1's, the shallow colour); deepColour[3] = 0 without the file
	float deepColour[4] = {};
	RefCntAutoPtr<ITexture> shadowMap;
	// Blob shadows: their own pipeline, drawing into blobMap
	RefCntAutoPtr<IPipelineResourceSignature> blobSignature;
	RefCntAutoPtr<IPipelineState> blobPipeline;
	RefCntAutoPtr<IShaderResourceBinding> blobBinding;
	RefCntAutoPtr<IBuffer> blobBuffer;
	RefCntAutoPtr<ITexture> blobMap;
	texture blobSprite = nullptr;
	std::unique_ptr<DiligentWaterfalls> waterfalls; // where the water drops (from Low water)
	// the dynamic GI's terrain albedo (DiligentGI): ShadowEnvironment::giAlbedo, baked again
	// after the tiles change (albedoDirty)
	RefCntAutoPtr<IPipelineState> albedoPipeline;
	RefCntAutoPtr<ITexture> albedoMap;
	bool albedoDirty = true;
	IShaderResourceBinding* binding(DiligentGfx* dgfx, size_t pairIndex);
	void bakeAlbedo(DiligentGfx* dgfx, Terrain* terrain, Camera* camera);
};

// A texture pair's binding (made the first time)
IShaderResourceBinding* DiligentEnhancedTerrainRenderer::Impl::binding(DiligentGfx* dgfx, size_t t)
{
	const TexturePair& pair = texturePairs[t];
	auto& srb = bindings[pair];
	if (!srb) {
		signature->CreateShaderResourceBinding(&srb, true);
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "inpTexture")->Set(dgfx->GetTextureView(pair.first));
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "normalTexture")->Set(dgfx->GetTextureView(pair.second));
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "ormTexture")->Set(dgfx->GetTextureView(pair.orm ? pair.orm : defaultOrm));
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "reliefTexture")->Set(dgfx->GetTextureView(pair.height ? pair.height : noHeight));
		const int flags = (pair.nativeNormal ? 1 : 0) | (pair.height ? 2 : 0) | (pair.orm ? 4 : 0);
		auto& mb = materialBuffers[flags];
		if (!mb) {
			const float mat[4] = { (flags & 1) ? 1.0f : 0.0f, (flags & 2) ? 1.0f : 0.0f, (flags & 4) ? 1.0f : 0.0f, 0.0f };
			BufferDesc bd;
			bd.Name = "Terrain material";
			bd.Size = sizeof(mat);
			bd.BindFlags = BIND_UNIFORM_BUFFER;
			bd.Usage = USAGE_IMMUTABLE;
			BufferData init{ mat, sizeof(mat) };
			dgfx->device->CreateBuffer(bd, &init, &mb);
		}
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "TerrainMaterial")->Set(mb);
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "sceneTexture")->Set(dgfx->GetTextureView(nullptr));
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "depthTexture")->Set(dgfx->GetTextureView(nullptr));
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "rtReflectTexture")->Set(dgfx->GetTextureView(nullptr));
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "rtWaterSunTexture")->Set(dgfx->GetTextureView(nullptr));
		for (const char* name : SKY_NAMES)
			srb->GetVariableByName(SHADER_TYPE_PIXEL, name)->Set(dgfx->GetTextureView(nullptr));
	}
	return srb;
}

// The whole map's tiles from straight above, 2 texels per tile (at most 2048 per side), into
// the dynamic GI's terrain albedo
void DiligentEnhancedTerrainRenderer::Impl::bakeAlbedo(DiligentGfx* dgfx, Terrain* terrain, Camera* camera)
{
	albedoDirty = false;
	if (!albedoPipeline)
		return;
	IRenderDevice* device = dgfx->device;
	IDeviceContext* ctx = dgfx->ctx;
	const int w = std::clamp((int)terrain->width * 2, 2, 2048), h = std::clamp((int)terrain->height * 2, 2, 2048);
	if (!albedoMap || (int)albedoMap->GetDesc().Width != w || (int)albedoMap->GetDesc().Height != h) {
		albedoMap.Release();
		TextureDesc desc;
		desc.Name = "Terrain albedo (dynamic GI)";
		desc.Type = RESOURCE_DIM_TEX_2D;
		desc.Width = w;
		desc.Height = h;
		desc.Format = TEX_FORMAT_RGBA8_UNORM;
		desc.BindFlags = BIND_SHADER_RESOURCE | BIND_RENDER_TARGET;
		desc.MipLevels = 0; // (the clouds see the ground blurred, DiligentSkyRenderer)
		desc.MiscFlags = MISC_TEXTURE_FLAG_GENERATE_MIPS;
		device->CreateTexture(desc, nullptr, &albedoMap);
		if (!albedoMap)
			return;
	}
	constexpr float tilesize = 5.0f;
	const float x0 = -(float)terrain->edge * tilesize, z0 = -(float)terrain->edge * tilesize;
	const float width = terrain->width * tilesize, depth = terrain->height * tilesize;
	const Vector3 centre(x0 + width * 0.5f, 0, z0 + depth * 0.5f);
	using Env = DiligentGfx::ShadowEnvironment;
	Matrix view = Matrix::getLHLookAtViewMatrix(Vector3(centre.x, Env::SKY_OCC_TOP, centre.z), centre, Vector3(0, 0, 1));
	Matrix ortho = Matrix::getZeroMatrix();
	ortho._11 = 2.0f / width;
	ortho._22 = 2.0f / depth;
	ortho._33 = 1.0f / Env::SKY_OCC_RANGE;
	ortho._44 = 1.0f;
	const Matrix topDown = view * ortho;
	ITextureView* rtv = albedoMap->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
	const float grey[4] = { 0.35f, 0.38f, 0.3f, 1 };
	ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->SetViewports(1, nullptr, 0, 0);
	ctx->ClearRenderTarget(rtv, grey, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	dgfx->SetTransformMatrix(&topDown);
	IBuffer* vb = trnVertexBuffer;
	const Uint64 vbOffset = 0;
	ctx->SetVertexBuffers(0, 1, &vb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
	ctx->SetPipelineState(albedoPipeline);
	std::vector<std::vector<uint32_t>> perPair(texturePairs.size());
	for (const Chunk& chunk : chunks)
		for (const auto& [index, list] : chunk.indicesPerTexture)
			perPair[index].insert(perPair[index].end(), list.begin(), list.end());
	constexpr size_t maxIndicesPerDraw = 6 * 8192;
	for (size_t t = 0; t < perPair.size(); t++) {
		const auto& indices = perPair[t];
		if (indices.empty())
			continue;
		ctx->CommitShaderResources(binding(dgfx, t), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		for (size_t first = 0; first < indices.size(); first += maxIndicesPerDraw) {
			const size_t count = std::min(indices.size() - first, maxIndicesPerDraw);
			uint64_t ibOffset = 0;
			IBuffer* ib = dgfx->StreamIndexData(indices.data() + first, count * sizeof(uint32_t), ibOffset);
			ctx->SetIndexBuffer(ib, ibOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			ctx->DrawIndexed(DrawIndexedAttribs{ (Uint32)count, VT_UINT32, DRAW_FLAG_VERIFY_ALL });
		}
	}
	dgfx->SetTransformMatrix(&camera->sceneMatrix);
	dgfx->RestoreRenderTargets();
	ctx->GenerateMips(albedoMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	auto& env = dgfx->shadows;
	env.giAlbedo = albedoMap;
	{
		// the water per tile, for the clouds over it (their bases lit by the sea's reflection of a
		// low sun, darker over open water than over land): a tile's share of its corners under
		// its water level; mips by a box filter
		const int tw = (int)terrain->width, th = (int)terrain->height;
		std::vector<std::vector<uint8_t>> levels(1, std::vector<uint8_t>((size_t)tw * th, 0));
		for (int z = 0; z < th; z++)
			for (int x = 0; x < tw; x++) {
				const Terrain::Tile& tile = terrain->tiles[z * tw + x];
				int under = 0;
				if (tile.fullOfWater)
					under = 4;
				else if (tile.waterLevel >= 0)
					for (int c = 0; c < 4; c++)
						under += terrain->getVertex(x + (c & 1), z + (c >> 1)) < tile.waterLevel;
				levels[0][(size_t)z * tw + x] = (uint8_t)(under * 255 / 4);
			}
		std::vector<int> lw(1, tw), lh(1, th);
		while (lw.back() > 1 || lh.back() > 1) {
			const int pw = lw.back(), ph = lh.back(), nw = std::max(pw / 2, 1), nh = std::max(ph / 2, 1);
			const std::vector<uint8_t>& p = levels.back();
			std::vector<uint8_t> n((size_t)nw * nh);
			for (int z = 0; z < nh; z++)
				for (int x = 0; x < nw; x++) {
					int sum = 0;
					for (int c = 0; c < 4; c++)
						sum += p[(size_t)std::min(z * 2 + (c >> 1), ph - 1) * pw + std::min(x * 2 + (c & 1), pw - 1)];
					n[(size_t)z * nw + x] = (uint8_t)(sum / 4);
				}
			levels.push_back(std::move(n));
			lw.push_back(nw);
			lh.push_back(nh);
		}
		TextureDesc wd;
		wd.Name = "Water per tile (clouds)";
		wd.Type = RESOURCE_DIM_TEX_2D;
		wd.Width = tw;
		wd.Height = th;
		wd.MipLevels = (Uint32)levels.size();
		wd.Format = TEX_FORMAT_R8_UNORM;
		wd.BindFlags = BIND_SHADER_RESOURCE;
		wd.Usage = USAGE_IMMUTABLE;
		std::vector<TextureSubResData> subs(levels.size());
		for (size_t i = 0; i < levels.size(); i++)
			subs[i] = TextureSubResData{ levels[i].data(), (Uint64)lw[i] };
		TextureData wdata{ subs.data(), (Uint32)subs.size() };
		RefCntAutoPtr<ITexture> water;
		device->CreateTexture(wd, &wdata, &water);
		if (water)
			env.cloudWater = water;
	}
	env.giAlbedoRegion[0] = x0;
	env.giAlbedoRegion[1] = z0;
	env.giAlbedoRegion[2] = 1.0f / width;
	env.giAlbedoRegion[3] = 1.0f / depth;
}

// Texels of the blob shadow texture per world unit (at most 4096 per side)
static constexpr float BLOB_TEXELS_PER_UNIT = 2.0f;

// Water edges beside dry land (the user's play test 4 of 3 Player Fallen City, 2026-11-29: "Why
// are the water tile edges squares??? ... The water is floating! ... Rough edges, zigzag!"). A
// water quad is a whole tile: where its surface stood above the ground at a corner beside a tile
// without water, the water ended there in mid air, along the tile's square edge (a staircase of
// teeth beside a diagonal stream, squares round a flood). Such a corner is pinned under the ground
// (PinWaterCorner), so the ground cuts the water along the real shore inside the tile, and the
// vertex shader keeps it there as the water rises (VS_Lake): pin 1 always, pin 2 (only flooded
// land beside it) until a flood rises over that land. The depth carries the pin: +3000, +6000.
//
// Before any pin, the water goes on over its bank tiles (BankTile: dry tiles beside it where the
// ground rises through its surface within the tile), so the ground cuts it along the real shore
// and most corners need no pin at all. Pinning every corner beside dry land had pulled a narrow
// stream's water under its banks at all four corners of every tile: only a blob in each tile's
// middle showed, a chain of scales down the slope, and the steep skirts caught the sun as bright
// triangles (the user's play test 5 of 17.9, 2026-11-29: "patches where rectangular or triangle
// shapes show").
static bool BankTileRaw(const Terrain* terrain, int x, int z, float s[4], float g[4]);

// A water tile's corners on a cliff's lip (beside a tile over the cliff, SlopedStepTile): at the
// water on the lip (its other corners', down to the ground there and 0.15 m), never down at the
// cliff's foot: the sloped surface there had pulled them down, the tile hanging down the cliff face
// as a tilted plate between the sheets, the user's play test 14 of 17.9, 2026-12-06: "Hard edges
// all around"
static void LipCorners(const Terrain* terrain, int x, int z, float& w00, float& w10, float& w11, float& w01)
{
	const int cxs[4] = { x, x + 1, x + 1, x }, czs[4] = { z, z, z + 1, z + 1 };
	float* ws[4] = { &w00, &w10, &w11, &w01 };
	bool lip[4];
	float ref = -1e30f;
	for (int k = 0; k < 4; k++) {
		lip[k] = false;
		for (int dz = -1; dz <= 0 && !lip[k]; dz++)
			for (int dx = -1; dx <= 0 && !lip[k]; dx++)
				lip[k] = SlopedStepTile(terrain, cxs[k] + dx, czs[k] + dz);
		if (!lip[k])
			ref = std::max(ref, *ws[k]);
	}
	if (ref > -1e29f)
		for (int k = 0; k < 4; k++)
			if (lip[k])
				*ws[k] = std::max(*ws[k], std::min(ref, terrain->getVertex(cxs[k], czs[k]) + 0.15f));
}

// A surface over a tile beside the water (a bank's or a ring's; s at the corners x, z; x + 1, z;
// x + 1, z + 1; x, z + 1) that would show a pool of its own: water over the drawn ground
// (getSmoothHeight) on 7 x 7 points of the tile that no wet path joins to its sides along the
// water (seed: per side z-, x+, z+, x-). The ground cuts such a surface per pixel; over a hollow
// beyond a rise beside the stream it had shown as a loose plate of water on the grass (the user's
// play test 14 of 17.9, 2026-12-06: "Staircases and river gaps with hard edges")
static bool LoosePool(const Terrain* terrain, int x, int z, const float s[4], const bool seed[4])
{
	constexpr int N = 7;
	bool wet[N][N], seen[N][N] = {};
	const float x0 = (x - (int)terrain->edge) * 5.0f, z0 = (z - (int)terrain->edge) * 5.0f;
	for (int j = 0; j < N; j++)
		for (int i = 0; i < N; i++) {
			const float u = i / (N - 1.0f), v = j / (N - 1.0f);
			const float w = (s[0] * (1 - u) + s[1] * u) * (1 - v) + (s[3] * (1 - u) + s[2] * u) * v;
			wet[j][i] = w > terrain->getSmoothHeight(x0 + u * 5.0f, z0 + v * 5.0f) + 0.03f;
		}
	std::vector<std::pair<int, int>> stack;
	for (int k = 0; k < N; k++) {
		const std::pair<int, int> at[4] = { { k, 0 }, { N - 1, k }, { k, N - 1 }, { 0, k } };
		for (int e = 0; e < 4; e++)
			if (seed[e] && wet[at[e].second][at[e].first] && !seen[at[e].second][at[e].first]) {
				seen[at[e].second][at[e].first] = true;
				stack.push_back(at[e]);
			}
	}
	while (!stack.empty()) {
		const auto [i, j] = stack.back();
		stack.pop_back();
		const int nb[4][2] = { { i + 1, j }, { i - 1, j }, { i, j + 1 }, { i, j - 1 } };
		for (const auto& q : nb)
			if (q[0] >= 0 && q[1] >= 0 && q[0] < N && q[1] < N && wet[q[1]][q[0]] && !seen[q[1]][q[0]]) {
				seen[q[1]][q[0]] = true;
				stack.push_back({ q[0], q[1] });
			}
	}
	int loose = 0, joined = 0;
	for (int j = 0; j < N; j++)
		for (int i = 0; i < N; i++) {
			loose += wet[j][i] && !seen[j][i];
			joined += seen[j][i];
		}
	// (and none whose water joined to the sides lies under the ground all over: drawn, it shows only
	// where the ground as drawn dips under it, loose plates again)
	return loose >= 2 || joined == 0;
}

// BankTileRaw, but none that would show a loose pool (LoosePool)
static bool BankTile(const Terrain* terrain, int x, int z, float s[4], float g[4])
{
	if (!BankTileRaw(terrain, x, z, s, g))
		return false;
	const int ndx[4] = { 0, 1, 0, -1 }, ndz[4] = { -1, 0, 1, 0 };
	bool seed[4];
	for (int e = 0; e < 4; e++) {
		const TerrainTile* n = terrain->getTile(x + ndx[e], z + ndz[e]);
		seed[e] = n && n->fullOfWater;
	}
	return !LoosePool(terrain, x, z, s, seed);
}

// The water's banks smoothed where the terrain is tessellated (Terrain::drawnVertices: the height
// texture and getSmoothHeight, which the units stand on there): the vertices within three tiles
// of level water and within 3.5 m of its level, blurred (1-2-1, three passes, the heights about
// them kept within 3.5 m of the water), fully within a tile of it, less farther out (the risen
// water's line lies up the bank). On the original maps the
// banks were carved in the tiles' steps, every waterline along them a staircase, dry or flooded
// (the user's flood play test of 17.9, 2026-12-03: "Yes, smooth them too", "wont terrain
// tesselation take care of that?"). Cliff tops and the beds stay; the game's heights too.
static void SmoothDrawnBanks(const Terrain* t)
{
	if (std::getenv("WKB_NO_BANK_SMOOTH")) { // (tests: the banks as they are)
		t->drawnVertices.clear();
		return;
	}
	const int VW = (int)t->width + 1, VH = (int)t->height + 1;
	std::vector<float> h((size_t)VW * VH), level((size_t)VW * VH, 1e30f), weight((size_t)VW * VH, 0.0f);
	std::vector<float> keepLo((size_t)VW * VH, 1e30f), keepHi((size_t)VW * VH, 1e30f); // (the levels of the waters whose side a vertex keeps: not a flood's)
	for (int z = 0; z < VH; z++)
		for (int x = 0; x < VW; x++)
			h[(size_t)z * VW + x] = t->getVertex(x, z);
	// (each vertex: the water nearest it, within three tiles; a sloped stream's at its surface
	// there, falls not: its channel had been carved in tile steps, the flood risen in it up to their
	// rim, its edge a staircase down the slope, the user's flood play test of 17.9, 2026-12-03)
	auto surface = [&](int x, int z, const TerrainTile* tile) {
		if (!tile->slopedWater)
			return tile->waterLevel;
		float sum = 0.0f;
		int n = 0;
		for (int k = 0; k < 4; k++)
			if (const float v = t->slopedSurfaceAt(x + (k & 1), z + (k >> 1)); v != Terrain::NO_SLOPED_SURFACE)
				sum += v, n++;
		return n ? sum / n : 1e30f;
	};
	// (and the land a flood covers, at its level: out on the flood plain its terraces had cut the
	// risen flood in straight lines along the tiles, the user's flood play test of 17.9, 2026-12-03)
	std::vector<float> floodLevel((size_t)t->width * t->height, 1e30f);
	for (const FloodLand& f : FindFloodLand(t)) {
		const int x = f.x + (int)t->edge, z = f.z + (int)t->edge;
		if (x >= 0 && z >= 0 && x < (int)t->width && z < (int)t->height)
			floodLevel[(size_t)z * t->width + x] = std::min(floodLevel[(size_t)z * t->width + x], f.water);
	}
	for (int z = 0; z < VH; z++)
		for (int x = 0; x < VW; x++) {
			int best = 99;
			float lv = 1e30f;
			bool flooded = false;
			for (int dz = -1; dz <= 0; dz++) // (a corner of the flood's land)
				for (int dx = -1; dx <= 0; dx++) {
					const int tx = x + dx, tz = z + dz;
					if (tx >= 0 && tz >= 0 && tx < (int)t->width && tz < (int)t->height && floodLevel[(size_t)tz * t->width + tx] < 1e29f) {
						best = 0;
						flooded = true;
						lv = std::min(lv, floodLevel[(size_t)tz * t->width + tx]);
					}
				}
			int own = 99;
			float ownLv = 1e30f, nearLo = 1e30f, nearHi = -1e30f; // (and the lowest and highest within a tile)
			for (int dz = -4; dz <= 3; dz++)
				for (int dx = -4; dx <= 3; dx++) {
					const TerrainTile* tile = t->getTile(x + dx, z + dz);
					if (!tile || !tile->fullOfWater || SlopedStepTile(t, x + dx, z + dz) || surface(x + dx, z + dz, tile) > 1e29f)
						continue;
					// (the tile's distance from the vertex: 0 when the vertex is its corner)
					const int d = std::max(std::max(dx < -1 ? -1 - dx : dx > 0 ? dx : 0, 0), std::max(dz < -1 ? -1 - dz : dz > 0 ? dz : 0, 0));
					if (d < own || (d == own && surface(x + dx, z + dz, tile) < ownLv))
						own = d, ownLv = surface(x + dx, z + dz, tile);
					if (d <= 1)
						nearLo = std::min(nearLo, surface(x + dx, z + dz, tile)), nearHi = std::max(nearHi, surface(x + dx, z + dz, tile));
				}
			if (!flooded)
				best = own, lv = ownLv;
			const size_t i = (size_t)z * VW + x;
			// (a sloped stream's bed stays: raised by its banks, it had come up through the water)
			bool bed = false;
			for (int dz = -1; dz <= 0 && !bed; dz++)
				for (int dx = -1; dx <= 0 && !bed; dx++)
					if (const TerrainTile* w = t->getTile(x + dx, z + dz))
						bed = w->fullOfWater && w->slopedWater;
			if (best <= 3 && !bed && h[i] - lv < FLOOD_MAX_RISE && h[i] - lv > -3.5f) {
				level[i] = lv;
				weight[i] = best <= 1 ? 1.0f : best == 2 ? 0.6f : 0.3f;
				// (and on the flood's land too within a tile of the water's own tiles: the lake's shore and its rings)
				// (each of the waters within a tile: a shore vertex between a lake and the stream
				// under its dam, kept over the stream's level only, had sagged under the lake's,
				// whose ring carries it over that tile, the play test 16 of 17.9, 2026-12-08)
				if (own <= 1)
					keepLo[i] = nearLo, keepHi[i] = nearHi;
				else if (!flooded)
					keepLo[i] = keepHi[i] = ownLv;
			}
		}
	std::vector<float> out = h;
	bool any = false;
	for (size_t i = 0; i < weight.size(); i++)
		any = any || weight[i] > 0.0f;
	if (any) {
		std::vector<float> a = h, b = h;
		for (int pass = 0; pass < 3; pass++) {
			for (int z = 0; z < VH; z++)
				for (int x = 0; x < VW; x++) {
					const size_t i = (size_t)z * VW + x;
					if (weight[i] <= 0.0f)
						continue;
					const float lv = level[i];
					float sum = 0.0f, wsum = 0.0f;
					for (int dz = -1; dz <= 1; dz++)
						for (int dx = -1; dx <= 1; dx++) {
							const int ax = std::clamp(x + dx, 0, VW - 1), az = std::clamp(z + dz, 0, VH - 1);
							const float k = (dx ? 1.0f : 2.0f) * (dz ? 1.0f : 2.0f);
							sum += k * std::clamp(a[(size_t)az * VW + ax], lv - 3.5f, lv + FLOOD_MAX_RISE);
							wsum += k;
						}
					b[i] = sum / wsum;
				}
			a = b;
		}
		for (size_t i = 0; i < out.size(); i++)
			if (weight[i] > 0.0f) {
				out[i] = h[i] + (a[i] - h[i]) * weight[i];
				// (each vertex kept on its side of its water's level: a dry shore corner 0.2 m over a
				// lake, pulled 0.47 m down by the deep floor beside it, had let the lake show past its
				// tiles and end along their side in a straight line, Fallen City's lake mouth, play
				// test 16 of 17.9, 2026-12-08; so the waterline is only smoothed along its tile side.
				// The flood's land keeps its blur: its terraces had cut the risen flood in straight lines)
				if (keepLo[i] < 1e29f) {
					float lo = -1e30f, hi = 1e30f; // (h itself lies within: it keeps every side)
					for (const float lv : { keepLo[i], keepHi[i] })
						if (h[i] >= lv)
							lo = std::max(lo, std::min(h[i], lv + 0.05f));
						else
							hi = std::min(hi, std::max(h[i], lv - 0.05f));
					out[i] = std::clamp(out[i], lo, hi);
					// (a corner under its water raised by the blur no more than 30% of its depth: a
					// stream's channel one corner wide, 0.8 m deep between banks 0.3 m over its level,
					// had been filled up to 5 cm under the water, a film fading to wet sand, the stream
					// ending 35 m short of the sea, 17.9's play test 18 of Fallen City, 2026-12-12)
					// (and by no more than 10 cm: 30% of a 2.6 m channel out of the lake, 0.8 m, had
					// raised its bed over the lake sunk 2.2 m in a drought, the lake ending 60 m short of
					// its river, the user's play test 18 of 17.9, 2026-12-12: "Small river connection in
					// drought is incomplete")
					if (h[i] < hi && hi < 1e29f)
						out[i] = std::min(out[i], h[i] + std::min(0.3f * (hi + 0.05f - h[i]), 0.1f));
				}
			}
	}
	t->drawnVertices = any ? out : std::vector<float>();
}
// Ground a flood at a level may lie on: none of it falling more than 1.5 m under that level (as
// the game's flood land: FindFloodLand). On a mountainside beside a stream, the flood had stood as
// a flat plate out over the slope falling away, its edge in the air (the user's play test 9 of
// 17.9, 2026-12-01: "This is of huge concern as well!"); ground rising steeply above it is fine,
// it cuts the water along the shore.
// (the corners under water left out: a river's bank tiles reach down into its bed, deeper than
// that, and had been left out, grass teeth and holes along the river in the flood)
// (only water about at the flood's level: a corner in the sea at a cliff's foot, 30 m under the
// flood on its top, left out, had let the flood's banks and rings hang down the cliff, a dark
// plate at the top of a sea fall's sheet, the user's play test 11 of 17.9, 2026-12-05)
static float LowestDryCorner(const Terrain* t, int x, int z, float level = -1e30f)
{
	float low = 1e30f;
	for (int k = 0; k < 4; k++) {
		const int vx = x + (k & 1), vz = z + (k >> 1);
		bool wet = false;
		for (int dz = -1; dz <= 0 && !wet; dz++)
			for (int dx = -1; dx <= 0 && !wet; dx++)
				if (const TerrainTile* w = t->getTile(vx + dx, vz + dz))
					wet = w->fullOfWater && w->waterLevel > level - 3.0f;
		if (!wet)
			low = std::min(low, t->getVertex(vx, vz));
	}
	return low;
}
// (land lying more than 1.2 m under its water's level is the land below a lip, beside the rapids
// running down from a pool: the pool's flood had stood over it as a flat plate in the air, ending in
// straight dark edges over the slope, the user's play test 18 of 17.9, 2026-12-09: "Flood
// staircases", "dark triangle shards"; the water below floods it)
static bool FloodableTile(const Terrain* t, int x, int z, float level)
{
	return LowestDryCorner(t, x, z, level) > level - 1.2f;
}
// How far outside its designed course (the map's sloped waterways, WaterDesign) a point lies: the
// distance to the nearest course's line less its half width, sampled on a grid of res points per
// tile (centred: at the cells' middles, else at the tile corners, W * res + 1 of them), 1e30 more
// than COURSE_NEAR metres from any. The tiles a stream's water stands on are wider than the stream
// (a 4 m stream on 5 m tiles: two of them where it crosses a tile edge, a spur of one beside a
// bend): its own course says where the stream is (the user, play test 17 of 17.9, 2026-12-08:
// "You already HAVE the flow maps and path of the real river!! ... Use what you have").
constexpr float COURSE_NEAR = 12.0f;
// A sloped course's ends run on to the level water ahead of them (a lake's, a level river's), 20 m at
// most: a course ends up to a tile or two before it, and its trickle in a dry spell had ended there
// too, a dry gap before the lake (2026-12-25)
static void RunOnToLevelWater(const Terrain* t, std::vector<Vector3>& points)
{
	if (points.size() < 2)
		return;
	auto run = [&](Vector3& end, const Vector3& before) {
		const float dx = end.x - before.x, dz = end.z - before.z, len = std::hypot(dx, dz);
		if (len < 0.01f)
			return;
		for (float s = 0; s <= 20.0f; s += 1.25f) {
			const int tx = (int)std::floor((end.x + dx / len * s) / 5.0f) + t->edge, tz = (int)std::floor((end.z + dz / len * s) / 5.0f) + t->edge;
			if (tx < 0 || tz < 0 || tx >= (int)t->width || tz >= (int)t->height)
				return;
			const TerrainTile* tile = t->getTile(tx, tz);
			if (!tile->fullOfWater)
				return; // (dry land first: no mouth)
			if (!tile->slopedWater) {
				end.x += dx / len * s;
				end.z += dz / len * s;
				return;
			}
		}
	};
	const Vector3 second = points[1], last = points[points.size() - 2];
	run(points.front(), second);
	run(points.back(), last);
}
static std::vector<float> CourseOutside(const Terrain* t, int res, bool centred, std::vector<float>* half = nullptr) // (half: that course's half width, its ends run on to the level water)
{
	const int GW = (int)t->width * res + (centred ? 0 : 1), GH = (int)t->height * res + (centred ? 0 : 1);
	std::vector<float> out((size_t)GW * GH, 1e30f);
	if (half)
		half->assign(out.size(), 0.0f);
	const WaterDesign* design = t->waterDesign.get();
	if (!design)
		return out;
	const float edge = (float)t->edge, off = centred ? 0.5f : 0.0f;
	for (const auto& way : design->waterways) {
		if (!way.sloped())
			continue;
		const float hw = way.width * 0.5f;
		std::vector<Vector3> points = way.points;
		if (half)
			RunOnToLevelWater(t, points);
		for (size_t k = 0; k + 1 < points.size(); k++) {
			const Vector3 &a = points[k], &b = points[k + 1];
			const float r = hw + COURSE_NEAR;
			const int x0 = std::max(0, (int)std::floor(((std::min(a.x, b.x) - r) / 5.0f + edge) * res - off));
			const int x1 = std::min(GW - 1, (int)std::ceil(((std::max(a.x, b.x) + r) / 5.0f + edge) * res - off));
			const int z0 = std::max(0, (int)std::floor(((std::min(a.z, b.z) - r) / 5.0f + edge) * res - off));
			const int z1 = std::min(GH - 1, (int)std::ceil(((std::max(a.z, b.z) + r) / 5.0f + edge) * res - off));
			const float ux = b.x - a.x, uz = b.z - a.z, len2 = std::max(ux * ux + uz * uz, 1e-6f);
			for (int gz = z0; gz <= z1; gz++)
				for (int gx = x0; gx <= x1; gx++) {
					const float px = ((gx + off) / res - edge) * 5.0f, pz = ((gz + off) / res - edge) * 5.0f;
					const float f = std::clamp(((px - a.x) * ux + (pz - a.z) * uz) / len2, 0.0f, 1.0f);
					const float d = std::hypot(px - a.x - ux * f, pz - a.z - uz * f) - hw;
					if (d < COURSE_NEAR) {
						float& o = out[(size_t)gz * GW + gx];
						if (d < o) {
							o = d;
							if (half)
								(*half)[(size_t)gz * GW + gx] = hw;
						}
					}
				}
		}
	}
	return out;
}

struct WaterPins {
	const Terrain* terrain;
	std::vector<uint8_t> drawn; // per tile: 1 water drawn on it (its own, a bank), 2 land that floods
	std::map<size_t, std::array<float, 4>> banks; // a bank tile's surface at its corners (BankTile)
	std::map<size_t, std::array<float, 4>> floodBanks; // the flood's banks: its level at their corners
	// per tile: water a flood raises (a river's: on a map with designed waterways, the water along
	// them; a pond, a lake or the sea stays at its level, the user's play test 9 of 17.9,
	// 2026-12-01: "Flood without a river! Why??")
	std::vector<uint8_t> rises;
	// per corner (z * (width + 1) + x): the highest level a water tile's quad gives it
	// (PushWaterQuad), which the flood's quads take there (AddFloodWater)
	mutable std::map<size_t, float> waterCorner;
	// the corners on a fall's lip with water on both sides of them upstream (sorted): never pinned.
	// Held under the ground beside the dry tile under the sheet, the stream's last tile had faded
	// out short of the lip, a dry strip between the stream and the sheet's top, the user's play
	// test 17 of 17.9, 2026-12-09: "gaps in the streams"
	std::vector<std::pair<int, int>> freeLips;
	// per corner: how far outside a sloped stream's designed course (CourseOutside). A corner of a
	// sloped tile within a tile of the course is never pinned: the water's shader fades the stream
	// out past its course's side, and held under the ground beside a dry tile, such a corner had
	// pulled the stream's surface down under the ground's triangle from a bank, a dark notch of
	// ground in the stream, the user's play test 17 of 17.9, 2026-12-09 ("A staircase edge, and
	// rapids beside the stream")
	std::vector<float> courseOut;
	void freeFallLips(const std::vector<Waterfall>& falls)
	{
		const int vx0off = (int)terrain->edge;
		for (const Waterfall& w : falls) {
			const int vx = (int)std::lround(w.x0 / 5.0f) + vx0off, vz = (int)std::lround(w.z0 / 5.0f) + vx0off;
			for (int e = 0; e <= w.edges; e++) {
				const int cx = w.dx != 0 ? vx : vx + e, cz = w.dx != 0 ? vz + e : vz;
				// the two tiles upstream of the line that touch the corner
				int ax, az, bx, bz;
				if (w.dx != 0) {
					ax = bx = w.dx > 0 ? cx - 1 : cx;
					az = cz - 1;
					bz = cz;
				}
				else {
					az = bz = w.dz > 0 ? cz - 1 : cz;
					ax = cx - 1;
					bx = cx;
				}
				const TerrainTile* a = terrain->getTile(ax, az);
				const TerrainTile* b = terrain->getTile(bx, bz);
				if (a && b && a->fullOfWater && b->fullOfWater)
					freeLips.push_back({ cx, cz });
			}
		}
		std::sort(freeLips.begin(), freeLips.end());
	}
	explicit WaterPins(const Terrain* t) : terrain(t), drawn((size_t)t->width * t->height, 0), rises((size_t)t->width * t->height, 1)
	{
		rises = FloodRisingWater(t); // (a lake a river runs through too; never the open sea, on any map)
		courseOut = CourseOutside(t, 1, false);
		for (int z = 0; z < (int)t->height; z++)
			for (int x = 0; x < (int)t->width; x++)
				if (t->getTile(x, z)->fullOfWater && !SlopedStepTile(t, x, z)) // (over a cliff: its fall, no surface)
					drawn[(size_t)z * t->width + x] = 1;
		const std::vector<FloodLand> land = FindFloodLand(t);
		const int VW = (int)t->width + 1;
		std::vector<float> sum((size_t)VW * (t->height + 1), 0.0f), lowest(sum.size(), 1e30f), highest(sum.size(), -1e30f);
		std::vector<int> count(sum.size(), 0);
		for (const FloodLand& f : land) {
			const int x = f.x + (int)t->edge, z = f.z + (int)t->edge;
			if (x >= 0 && z >= 0 && x < (int)t->width && z < (int)t->height && !drawn[(size_t)z * t->width + x] && FloodableTile(t, x, z, f.water))
				drawn[(size_t)z * t->width + x] = 2;
			for (int k = 0; k < 4; k++) {
				const int vx = x + (k & 1), vz = z + (k >> 1);
				if (vx >= 0 && vz >= 0 && vx < VW && vz <= (int)t->height) {
					sum[(size_t)vz * VW + vx] += f.water;
					count[(size_t)vz * VW + vx]++;
					lowest[(size_t)vz * VW + vx] = std::min(lowest[(size_t)vz * VW + vx], f.water);
					highest[(size_t)vz * VW + vx] = std::max(highest[(size_t)vz * VW + vx], f.water);
				}
			}
		}
		// (a corner between the floods of different waters, a cliff's top and its foot: none of
		// theirs; their mean had pulled the tiles there up into tall sheets, the user's play test
		// 9 of 17.9, 2026-12-01: "Flood cliffs")
		// (and not each tile's own either: where the floods of two rivers meet, the tiles of the
		// higher had stood as squares beside the lower, the user's flood play test of 17.9,
		// 2026-12-02: the lower one's level, the higher sloping down to it)
		for (size_t vi = 0; vi < count.size(); vi++)
			if (count[vi] && highest[vi] - lowest[vi] > 2.0f)
				sum[vi] = lowest[vi] * count[vi];
		// The flood's banks: a dry tile beside the flooded land, low enough for a flood to reach,
		// drawn with the flood (its level at their corners: the flooded
		// tiles' there, else their mean), so the ground cuts the flood along the real shore. The
		// flood's corners beside dry land had been pinned under the ground: notches and openings
		// along its edges (the user's play test 7 of 17.9, 2026-11-29: "Flooded terrain
		// sometimes leaves water edges with openings").
		for (int z = 0; z < (int)t->height; z++)
			for (int x = 0; x < (int)t->width; x++) {
				if (drawn[(size_t)z * t->width + x] != 0)
					continue;
				const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
				float lv[4], known = 0;
				int nk = 0;
				for (int k = 0; k < 4; k++) {
					const size_t vi = (size_t)cz[k] * VW + cx[k];
					lv[k] = count[vi] ? sum[vi] / count[vi] : -1e30f;
					if (count[vi]) {
						known += lv[k];
						nk++;
					}
				}
				if (!nk)
					continue;
				// (the flood's level at its corners is the water's normal one, risen in VS_Lake: a bank
				// where the ground at a corner lies within FLOOD_MAX_RISE above it, the most a flood rises)
				std::array<float, 4> level;
				float lowest = 1e30f, top = -1e30f;
				for (int k = 0; k < 4; k++) {
					level[k] = lv[k] > -1e29f ? lv[k] : known / nk;
					lowest = std::min(lowest, t->getVertex(cx[k], cz[k]));
					top = std::max(top, level[k]);
				}
				if (lowest < top + FLOOD_MAX_RISE && FloodableTile(t, x, z, top))
					floodBanks[(size_t)z * t->width + x] = level;
				else if (const char* d = std::getenv("WKB_FLOOD_DUMP")) {
					float a0, b0, a1, b1;
					const float wx = (x - (int)t->edge) * 5.0f, wz = (z - (int)t->edge) * 5.0f;
					if (sscanf(d, "%f %f %f %f", &a0, &b0, &a1, &b1) == 4 && wx >= a0 && wx <= a1 && wz >= b0 && wz <= b1)
						printf("NOBANK %d %d: nk %d lowest %.2f top %.2f lowDry %.2f\n", x, z, nk, lowest, top, LowestDryCorner(t, x, z));
				}
			}
		for (const auto& [i, lv] : floodBanks)
			drawn[i] = 2;
		for (int z = 0; z < (int)t->height; z++)
			for (int x = 0; x < (int)t->width; x++) {
				float s[4], g[4];
				if (drawn[(size_t)z * t->width + x] == 0 && BankTile(t, x, z, s, g))
					banks[(size_t)z * t->width + x] = { s[0], s[1], s[2], s[3] };
			}
		for (const auto& [i, s] : banks)
			drawn[i] = 1;
		// The rise's banks: rings of dry tiles round all level water (its tiles, its banks, the
		// flooded land), drawn with the flood (risen with it, cut by the ground per pixel), out
		// to where the ground stands over the highest a flood rises (FLOOD_MAX_RISE; at most 32 rings). The
		// water's own corners beside dry land stayed pinned under the ground as it rose in the
		// rain, its edge a straight cut across every tile, a sawtooth along the rivers, staircases
		// round the floods (the user's play test 8 of 17.9, 2026-11-30: "Rain and sawtooth",
		// "More tile patterns instead of smooth water edges"). drawn 3: no pin either side.
		{
			std::vector<float> vlev((size_t)VW * (t->height + 1), -1e30f);
			for (size_t vi = 0; vi < vlev.size(); vi++)
				if (count[vi])
					vlev[vi] = sum[vi] / count[vi];
			auto seed = [&](int vx, int vz, float lv) {
				float& v = vlev[(size_t)vz * VW + vx];
				v = std::max(v, lv);
			};
			// (only from the flooded land, as the game floods it (FindFloodLand): seeded from all
			// level water, mountain lakes and ponds too, the rings had spread their levels down over
			// the valleys, flat plates of water in the air, walls where they ended, the user's play
			// test 9 of 17.9, 2026-12-01: "Flood cliffs", "Flooderfall")
			for (const auto& [i, lv] : floodBanks) {
				const int x = (int)(i % t->width), z = (int)(i / t->width);
				const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
				for (int k = 0; k < 4; k++)
					seed(cx[k], cz[k], lv[k]);
			}
			// (and from the level water that rises, its tiles and their banks: where its banks were
			// too steep for flooded land, the risen river had ended at its own tiles' sides, a
			// sawtooth along it, the user's flood play test of 17.9, 2026-12-03: "fix the remaining
			// soft step on the Tribes river too"; its rings carry it up the bank, cut there by the
			// ground, and fade out beyond it by the flood's reach)
			for (int z = 0; z < (int)t->height; z++)
				for (int x = 0; x < (int)t->width; x++) {
					const size_t i = (size_t)z * t->width + x;
					const TerrainTile* tile = t->getTile(x, z);
					const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
					if (tile->fullOfWater) {
						if (rises[i] && !tile->slopedWater && drawn[i] == 1)
							for (int k = 0; k < 4; k++)
								seed(cx[k], cz[k], tile->waterLevel);
						continue;
					}
					const auto b = banks.find(i);
					if (b == banks.end())
						continue;
					bool besideRising = false;
					for (int dz = -1; dz <= 1 && !besideRising; dz++)
						for (int dx = -1; dx <= 1 && !besideRising; dx++) {
							const TerrainTile* n = t->getTile(x + dx, z + dz);
							besideRising = n && n->fullOfWater && !n->slopedWater && rises[(size_t)(z + dz) * t->width + x + dx];
						}
					if (besideRising)
						for (int k = 0; k < 4; k++)
							seed(cx[k], cz[k], b->second[k]);
				}
			// Two passes. The first grows the rings out from the flood. Where the rings of two floods
			// at different levels met over low ground, the tiles between took the higher level, their
			// ground 3 m under it, too deep (FloodableTile): a diagonal line of dry squares across the
			// flood (the user's flood play test of 17.9, 2026-12-03: "a lot of staircases"). The second
			// fills the tiles the rings enclose, their corners at the levels round them (the higher
			// water sloping down to the lower over the tile), tested by the lowest of them; not between
			// waters more than 3 m apart (a fall between them).
			// (the rings' corners sunk toward the lower water instead had pulled them under the ground
			// at a fall, the flood's edge a staircase of tiles there)
			for (int pass = 0; pass < 2; pass++) {
			for (int ring = 0; ring < (pass ? 64 : 8); ring++) { // (the flood's own land reaches 30 tiles out, down into lowland: FindFloodLand)
				std::vector<std::pair<size_t, std::array<float, 4>>> added;
				for (int z = 0; z < (int)t->height; z++)
					for (int x = 0; x < (int)t->width; x++) {
						if (drawn[(size_t)z * t->width + x] != 0)
							continue;
						const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
						float known = 0, lowest = 1e30f, top = -1e30f;
						int nk = 0;
						for (int k = 0; k < 4; k++) {
							const float v = vlev[(size_t)cz[k] * VW + cx[k]];
							if (v > -1e29f) {
								known += v;
								nk++;
							}
							lowest = std::min(lowest, t->getVertex(cx[k], cz[k]));
						}
						if (!nk || (pass == 1 && nk < 4)) // (the second pass: only the tiles enclosed)
							continue;
						std::array<float, 4> level;
						float bottom = 1e30f;
						for (int k = 0; k < 4; k++) {
							const float v = vlev[(size_t)cz[k] * VW + cx[k]];
							level[k] = v > -1e29f ? v : known / nk;
							top = std::max(top, level[k]);
							bottom = std::min(bottom, level[k]);
						}
						// (ground about at the water: up to the FLOOD_MAX_RISE a flood rises, and no lower than the
						// game's flood land reaches below its level, 1.5 m)
						if (lowest < top + FLOOD_MAX_RISE && (pass == 0 ? FloodableTile(t, x, z, top) : top - bottom <= 3.0f && FloodableTile(t, x, z, bottom)))
							added.push_back({ (size_t)z * t->width + x, level });
						else if (const char* d = std::getenv("WKB_FLOOD_DUMP")) {
							float a0, b0, a1, b1;
							const float wx = (x - (int)t->edge) * 5.0f, wz = (z - (int)t->edge) * 5.0f;
							if (sscanf(d, "%f %f %f %f", &a0, &b0, &a1, &b1) == 4 && wx >= a0 && wx <= a1 && wz >= b0 && wz <= b1)
								printf("NORING %d %d ring %d: nk %d lowest %.2f top %.2f lowDry %.2f lv %.2f %.2f %.2f %.2f\n", x, z, ring, nk, lowest, top, LowestDryCorner(t, x, z),
									vlev[(size_t)cz[0] * VW + cx[0]], vlev[(size_t)cz[1] * VW + cx[1]], vlev[(size_t)cz[2] * VW + cx[2]], vlev[(size_t)cz[3] * VW + cx[3]]);
						}
					}
				if (added.empty())
					break;
				for (const auto& [i, level] : added) {
					floodBanks[i] = level;
					drawn[i] = 3;
					const int x = (int)(i % t->width), z = (int)(i / t->width);
					const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
					for (int k = 0; k < 4; k++) {
						float& v = vlev[(size_t)cz[k] * VW + cx[k]];
						if (v <= -1e29f)
							v = level[k];
					}
				}
			}
			}
		}
		if (const char* d = std::getenv("WKB_FLOOD_DUMP")) { // (shots: x0 z0 x1 z1 in world units)
			float a0, b0, a1, b1;
			if (sscanf(d, "%f %f %f %f", &a0, &b0, &a1, &b1) == 4)
				for (int z = (int)(b0 / 5) + (int)t->edge; z <= (int)(b1 / 5) + (int)t->edge; z++) {
					std::string row;
					for (int x = (int)(a0 / 5) + (int)t->edge; x <= (int)(a1 / 5) + (int)t->edge; x++) {
						if (x < 0 || z < 0 || x >= (int)t->width || z >= (int)t->height)
							continue;
						const TerrainTile* tile = t->getTile(x, z);
						const size_t i = (size_t)z * t->width + x;
						char c = tile->fullOfWater ? (!rises[i] ? 'n' : SteepSloped(x, z) ? 'T' : tile->slopedWater ? 'S' : 'W') : banks.count(i) ? 'b' : floodBanks.count(i) ? (drawn[i] == 3 ? 'r' : 'f') : drawn[i] == 2 ? 'L' : '.';
						row += c;
					}
					printf("FLOODDUMP z %d: %s\n", z, row.c_str());
					std::string hs;
					for (int x = (int)(a0 / 5) + (int)t->edge; x <= (int)(a1 / 5) + (int)t->edge; x++) {
						char b[16];
						snprintf(b, sizeof b, " %5.1f", t->getVertex(x, z));
						hs += b;
					}
					printf("FLOODHEIGHT z %d:%s\n", z, hs.c_str());
				}
		}
	}
	// a sloped river tile running down more than 0.25 m within it (as FindFloodLand: a gentler one
	// floods the land beside it, so it rises with that flood; held, a town's river had lain 1.5 m
	// under its flooded banks, grass teeth along it, the user's play test 9 of 17.9, 2026-12-01),
	// (a steeper one rises only as the flood it runs into drowns it: backwaterTexture, VS_Lake.
	// Risen whole within 4 tiles of the flooded land, it had stood in tile blocks over the ground
	// beside it and dropped 3 m where that ended, the user's flood play test of 17.9, 2026-12-03,
	// heavy rain: "Staircases and gap in river")
	bool SteepSloped(int x, int z) const
	{
		const TerrainTile* t = terrain->getTile(x, z);
		if (!t || !t->slopedWater)
			return false;
		float lo = 1e30f, hi = -1e30f;
		for (int k = 0; k < 4; k++) {
			const float v = terrain->slopedSurfaceAt(x + (k & 1), z + (k >> 1));
			if (v == Terrain::NO_SLOPED_SURFACE)
				return true;
			lo = std::min(lo, v);
			hi = std::max(hi, v);
		}
		return hi - lo > 0.25f;
	}
	// a corner's share of sloped river among the water tiles round it, in eighths (VS_Lake: the
	// flood raises it only up to the flood it runs into, backwaterTexture)
	int slopedSteps(int vx, int vz) const
	{
		int water = 0, sloped = 0;
		for (int dz = -1; dz <= 0; dz++)
			for (int dx = -1; dx <= 0; dx++) {
				const int tx = vx + dx, tz = vz + dz;
				const TerrainTile* t = terrain->getTile(tx, tz);
				if (!t)
					continue;
				if (t->fullOfWater) {
					water++;
					sloped += SteepSloped(tx, tz) ? 1 : 0;
				}
				else if (bank(tx, tz)) { // (a bank: as the sloped river beside it, if one is)
					water++;
					for (int k = 0; k < 4; k++) {
						if (SteepSloped(tx + (k == 0) - (k == 1), tz + (k == 2) - (k == 3))) {
							sloped++;
							break;
						}
					}
				}
			}
		// (water no flood raises round the corner, none that does: as a sloped river, never risen)
		bool anyRises = false;
		for (int dz = -1; dz <= 0; dz++)
			for (int dx = -1; dx <= 0; dx++) {
				const int tx = vx + dx, tz = vz + dz;
				if (tx >= 0 && tz >= 0 && tx < (int)terrain->width && tz < (int)terrain->height)
					anyRises = anyRises || rises[(size_t)tz * terrain->width + tx];
			}
		if (water && !anyRises)
			return 8;
		return water ? (sloped * 8 + water / 2) / water : 0;
	}
	// The rings round the water: each tile beside its own tiles or banks (not over a cliff's fall,
	// nor beside one), its corners at the water's level where they are the water's, the rest at
	// the mean of those, down to the ground where it lies lower. Drawn as the water, unpinned, and
	// faded out by its outline (ShoreMask): its edge a curve half a tile out from its tiles over
	// ground lower than it, cut by the ground per pixel where it is higher. The water's corners
	// beside such ground had been pinned under it, their edges a staircase of tiles along every
	// bank and beach at every level and tide (the user's play test 13 of 17.9, 2026-12-05,
	// "Severe staircasing ... it is river": the water level field). None where the ground falls
	// away more than 1.5 m under the water (a cliff's top: its corners stay pinned, no sheet down
	// it) or lies 0.5 m over it all round (hidden).
	std::vector<uint8_t> ringed; // per tile: 1 a ring
	std::map<size_t, std::array<float, 4>> rings;
	void addRings(const DrawnWaterCorners& ramps)
	{
		const Terrain* t = terrain;
		const int W = (int)t->width, H = (int)t->height, VW = W + 1;
		ringed.assign((size_t)W * H, 0);
		std::vector<float> level((size_t)VW * (H + 1), -1e30f);
		auto put = [&](int vx, int vz, float v) {
			float& l = level[(size_t)vz * VW + vx];
			l = std::max(l, v);
		};
		auto step = [&](int x, int z) {
			const TerrainTile* n = t->getTile(x, z);
			return n && n->fullOfWater && SlopedStepTile(t, x, z);
		};
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				const TerrainTile* tile = t->getTile(x, z);
				const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
				if (tile->fullOfWater) {
					if (!step(x, z))
						for (int k = 0; k < 4; k++)
							put(cx[k], cz[k], ramps.corner(x, z, cx[k], cz[k]));
				}
				else if (const auto* b = bank(x, z))
					for (int k = 0; k < 4; k++)
						put(cx[k], cz[k], (*b)[k]);
			}
		for (int z = 0; z < H; z++)
			for (int x = 0; x < W; x++) {
				const size_t i = (size_t)z * W + x;
				if (t->getTile(x, z)->fullOfWater || drawn[i] == 1)
					continue;
				bool nearFall = false;
				for (int dz = -1; dz <= 1 && !nearFall; dz++)
					for (int dx = -1; dx <= 1 && !nearFall; dx++)
						nearFall = step(x + dx, z + dz);
				if (nearFall)
					continue;
				const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
				float sum = 0, top = -1e30f, low = 1e30f;
				int nk = 0;
				for (int k = 0; k < 4; k++) {
					const float v = level[(size_t)cz[k] * VW + cx[k]];
					if (v > -1e29f)
						sum += v, nk++, top = std::max(top, v);
					low = std::min(low, t->getVertex(cx[k], cz[k]));
				}
				if (!nk || low > top + 0.5f)
					continue;
				// (an unknown corner carries on the level of the known corners beside it along the
				// tile's edges, not the mean of all: beside a sloped river the mean had laid the
				// ring's outer edge level across the slope, its downstream half a plate standing over
				// the stream, sawtooth plates down every rapids, the user's play test 14 of 17.9,
				// 2026-12-06: "Staircases and river gaps with hard edges")
				float known[4];
				for (int k = 0; k < 4; k++)
					known[k] = level[(size_t)cz[k] * VW + cx[k]];
				std::array<float, 4> lv;
				bool cliff = false;
				for (int k = 0; k < 4; k++) {
					const float v = known[k];
					const float g = std::min(t->getVertex(cx[k], cz[k]), t->getDrawnVertex(cx[k], cz[k]));
					if (v > -1e29f)
						lv[k] = v;
					else {
						const float a = known[(k + 3) & 3], b = known[(k + 1) & 3];
						float ext = sum / nk;
						if (a > -1e29f && b > -1e29f)
							ext = 0.5f * (a + b);
						else if (a > -1e29f)
							ext = a;
						else if (b > -1e29f)
							ext = b;
						cliff = cliff || g < ext - 1.5f;
						lv[k] = std::min(ext, g);
					}
				}
				if (cliff)
					continue;
				{
					const int ndx[4] = { 0, 1, 0, -1 }, ndz[4] = { -1, 0, 1, 0 };
					bool seed[4];
					for (int e = 0; e < 4; e++) {
						const int nx = x + ndx[e], nz = z + ndz[e];
						const TerrainTile* n = t->getTile(nx, nz);
						seed[e] = n && n->fullOfWater && !step(nx, nz); // (not through a bank: its own water may lie under the ground between)
					}
					const float sv[4] = { lv[0], lv[1], lv[2], lv[3] };
					const bool loose = LoosePool(t, x, z, sv, seed);
					if (const char* rd = std::getenv("WKB_RING_DUMP")) {
						float a0, b0, a1, b1;
						const float wx = (x - (int)t->edge) * 5.0f, wz = (z - (int)t->edge) * 5.0f;
						if (sscanf(rd, "%f %f %f %f", &a0, &b0, &a1, &b1) == 4 && wx >= a0 && wx <= a1 && wz >= b0 && wz <= b1)
							printf("RING %.0f %.0f lv %.2f %.2f %.2f %.2f g %.2f %.2f %.2f %.2f seed %d%d%d%d loose %d\n", wx, wz, sv[0], sv[1], sv[2], sv[3], t->getVertex(x, z), t->getVertex(x + 1, z), t->getVertex(x + 1, z + 1), t->getVertex(x, z + 1), seed[0], seed[1], seed[2], seed[3], (int)loose);
					}
					if (loose)
						continue;
				}
				rings[i] = lv;
				ringed[i] = 1;
			}
	}
	const std::array<float, 4>* ring(int x, int z) const
	{
		const auto it = rings.find((size_t)z * terrain->width + x);
		return it == rings.end() ? nullptr : &it->second;
	}
	bool isRinged(int x, int z) const
	{
		return !ringed.empty() && x >= 0 && z >= 0 && x < (int)terrain->width && z < (int)terrain->height && ringed[(size_t)z * terrain->width + x];
	}
	// a bank tile's surface at its corners, else null
	const std::array<float, 4>* bank(int x, int z) const
	{
		const auto it = banks.find((size_t)z * terrain->width + x);
		return it == banks.end() ? nullptr : &it->second;
	}
	// a tile's state (beyond the terrain: as water, the sea goes on out there)
	int at(int x, int z) const
	{
		return (x < 0 || z < 0 || x >= (int)terrain->width || z >= (int)terrain->height) ? 1 : drawn[(size_t)z * terrain->width + x];
	}
	// a corner's pin; flood: for the flood's own quads (flooded land beside it counts as theirs)
	int pin(int vx, int vz, bool flood) const
	{
		if (std::binary_search(freeLips.begin(), freeLips.end(), std::make_pair(vx, vz)))
			return 0;
		// (only where all the water round it is the stream's: a lake's corners beside a river's sloped
		// head, let go, had stood over the land in squares, the swash in blocks round its shore)
		if (!courseOut.empty() && courseOut[(size_t)vz * (terrain->width + 1) + vx] < 5.0f) {
			bool sloped = false, level = false;
			for (int dz = -1; dz <= 0; dz++)
				for (int dx = -1; dx <= 0; dx++)
					if (const TerrainTile* t = terrain->getTile(vx + dx, vz + dz); t && t->fullOfWater)
						(t->slopedWater ? sloped : level) = true;
			if (sloped && !level)
				return 0;
		}
		int p = 0;
		for (int dz = -1; dz <= 0; dz++)
			for (int dx = -1; dx <= 0; dx++) {
				const int s = at(vx + dx, vz + dz);
				if (isRinged(vx + dx, vz + dz)) // (the ring carries the water on over it)
					continue;
				if (s == 0)
					return 1;
				// (beside the rise's banks, 3: pinned in dry weather as beside dry land, so the
				// water's look is as before; risen with them in a flood)
				if ((s == 2 || s == 3) && !flood)
					p = 2;
			}
		return p;
	}
};

// (debug, WKB_CORNER_DUMP "x0 z0 x1 z1" in world units: corners whose quads' risen levels differ)
static std::map<std::pair<int, int>, std::string>* g_cornerDbg = nullptr;
static void CornerDbg(const WaterPins& pins, int vx, int vz, float w, char kind, bool flood, int share)
{
	if (!g_cornerDbg)
		return;
	const int p = pins.pin(vx, vz, flood);
	const float g = pins.terrain->getVertex(vx, vz);
	float r = w + 1.5f * (flood ? 1.0f : 1.0f - share / 8.0f);
	const bool cut = p == 1 && r > g - 0.05f; // (held under the ground the flood stands over)
	if (p == 1)
		r = std::min(r, g - 0.05f);
	char buf[96];
	snprintf(buf, sizeof(buf), " %c%.2f(p%d s%d%s g%.2f d%.2f)", kind, r, p, share, cut ? " CUT" : "", g, pins.terrain->getDrawnVertex(vx, vz));
	(*g_cornerDbg)[{ vx, vz }] += buf;
}

// A water corner's level (w) and depth over the ground (g) at it, pinned: the depth's +3000 or +6000
static std::pair<float, float> PinWaterCorner(const WaterPins& pins, int vx, int vz, float w, float g, bool flood)
{
	// (the flood's own quads never: their edge fades out by the flood's reach, FloodShore)
	const int p = flood ? 0 : pins.pin(vx, vz, flood);
	if (p == 0)
		return { w, w - g };
	// (pin 1 keeps its level: VS_Lake holds it under the ground, or in the rain lets it rise
	// with the water where its ground lies under it)
	return { w, w - g + (p == 1 ? 3000.0f : 6000.0f) };
}

// a water tile's quad (corners x, z; x + 1, z; x + 1, z + 1; x, z + 1 at the levels w), pinned
// a ring's quad (WaterPins::addRings): unpinned, marked +200000 (VS_Lake)
template <class V>
static void PushRingQuad(std::vector<V>& vertices, const WaterPins& pins, int x, int z, float lx, float lz, const std::array<float, 4>& w)
{
	constexpr float tilesize = 5.0f;
	const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
	// (all its corners as sloped as the most sloped of them: its outer corners, beside no water,
	// had risen with a flood while those on the rapids beside it kept their level, the ring tilted
	// up into flaps along every stream, the user's play test 14 of 17.9, 2026-12-06: "Worse in
	// flood")
	int steps = 0;
	for (int k = 0; k < 4; k++)
		steps = std::max(steps, pins.slopedSteps(cx[k], cz[k]));
	for (int k = 0; k < 4; k++)
		vertices.push_back(V{ Vector3(lx + (k == 1 || k == 2) * tilesize, w[k], lz + (k >= 2) * tilesize), w[k] - pins.terrain->getVertex(cx[k], cz[k]) + 200000.0f + 10000.0f * steps });
}

template <class V>
static void PushWaterQuad(std::vector<V>& vertices, const WaterPins& pins, int x, int z, float lx, float lz, std::array<float, 4> w)
{
	constexpr float tilesize = 5.0f;
	const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
	for (int k = 0; k < 4; k++) {
		const auto [level, depth] = PinWaterCorner(pins, cx[k], cz[k], w[k], pins.terrain->getVertex(cx[k], cz[k]), false);
		if (pins.terrain->getTile(x, z)->fullOfWater) {
			auto [it, isNew] = pins.waterCorner.try_emplace((size_t)cz[k] * (pins.terrain->width + 1) + cx[k], w[k]);
			it->second = std::max(it->second, w[k]);
		}
		if (g_cornerDbg)
			CornerDbg(pins, cx[k], cz[k], level, pins.terrain->getTile(x, z)->fullOfWater ? 'w' : 'b', false, pins.slopedSteps(cx[k], cz[k]));
		vertices.push_back(V{ Vector3(lx + (k == 1 || k == 2) * tilesize, level, lz + (k >= 2) * tilesize), depth + 10000.0f * pins.slopedSteps(cx[k], cz[k]) });
	}
}

// wkbai's floods: a water quad at the normal water level over every tile of the land that floods
// (FindFloodLand, as the server's), into its chunk's floodIndices. The vertex shader raises it
// with the rivers' water (WaterLevelPos), so it spreads from them as their own surface, in their
// shader; its depth carries +1000 to mark it (VS_Lake's Flood). The corners take the level of
// the water next to them (WaterLevelAtCorner), so the flood meets the river without a step, else
// the mean of the flooded tiles round them, shared by all of them (each tile's own level had made
// steps between them: squares over the flooded fields, play test 4 of 17.9); pinned beside dry land.
// The water as one level field (WaterFieldData): from the water's quads as built (its own tiles,
// its banks: their levels at the corners; the flood's quads: the flood's level), per corner its
// base and flood levels and their shares of the rise; then one vertex per corner of every tile with
// water at any level and a margin of one tile round them, two triangles per tile into its chunk's
// lakeIndices (the quads' lists cleared: the field draws them all, the flood's too).
template <class V, class C>
static void BuildWaterField(const Terrain* terrain, std::vector<V>& vertices, std::vector<C>& chunks, int chunkSize, const WaterPins& pins, WaterFieldData& f)
{
	const int W = (int)terrain->width, H = (int)terrain->height, VW = W + 1, VH = H + 1, edge = (int)terrain->edge;
	const size_t NC = (size_t)VW * VH;
	f = WaterFieldData();
	f.VW = VW;
	f.VH = VH;
	f.on = true;
	f.edge = edge;
	f.base.assign(NC, -1e30f);
	f.flood.assign(NC, -1e30f);
	f.share.assign(NC, 0.0f);
	f.dshare.assign(NC, 0.0f);
	f.dryMin.assign(NC, -1e30f);
	f.floodShare.assign(NC, 0.0f);
	f.ground.assign(NC, 0.0f);
	f.mesh.assign(NC, 0);
	f.boundary.assign(NC, 0);
	f.step.assign(NC, 0);
	f.level.assign(NC, 0);
	f.courseOut = CourseOutside(terrain, 1, false);
	for (size_t c = 0; c < NC; c++)
		if (f.courseOut[c] < COURSE_NEAR - 0.5f)
			f.bank.push_back((uint32_t)c);
	auto cornerOf = [&](const V& v) -> size_t {
		const int cx = (int)std::lround(v.pos.x / 5.0f) + edge, cz = (int)std::lround(v.pos.z / 5.0f) + edge;
		if (cx < 0 || cz < 0 || cx >= VW || cz >= VH)
			return (size_t)-1;
		return (size_t)cz * VW + cx;
	};
	for (C& ch : chunks) {
		for (const uint32_t i : ch.lakeIndices) {
			const V& v = vertices[i];
			if (v.depth > 150000.0f) // (a ring: the margin carries the water on over the land)
				continue;
			const size_t c = cornerOf(v);
			if (c != (size_t)-1)
				f.base[c] = std::max(f.base[c], v.pos.y);
		}
		for (const uint32_t i : ch.floodIndices) {
			const size_t c = cornerOf(vertices[i]);
			if (c != (size_t)-1)
				f.flood[c] = std::max(f.flood[c], vertices[i].pos.y);
		}
	}
	// the shares of the rise: the rising water's (FloodRiseScale: none toward the open sea), less on a
	// steep stream (its banks hold it); in a dry spell every water but the sea sinks, a stream at most
	// 0.3 m
	const std::vector<float> scale = FloodRiseScale(terrain);
	// (the rivers, the flow map's alpha: in a dry spell they sink 0.3 m at most, a trickle left, as the
	// quads' water; sunk with the lakes, they had broken into a chain of pools)
	std::vector<uint8_t> seaTiles;
	const std::vector<uint8_t> flowMap = BuildWaterFlow(const_cast<Terrain*>(terrain), &seaTiles);
	for (int cz = 0; cz < VH; cz++)
		for (int cx = 0; cx < VW; cx++) {
			const size_t c = (size_t)cz * VW + cx;
			f.ground[c] = terrain->getDrawnVertex(cx, cz);
			float rise = 0, sink = 0, land = 0;
			bool sloped = false;
			for (int dz = -1; dz <= 0; dz++)
				for (int dx = -1; dx <= 0; dx++) {
					const int tx = cx + dx, tz = cz + dz;
					if (tx < 0 || tz < 0 || tx >= W || tz >= H)
						continue;
					const size_t t = (size_t)tz * W + tx;
					const TerrainTile* tile = terrain->getTile(tx, tz);
					if (tile->fullOfWater) {
						rise = std::max(rise, pins.rises[t] ? scale[t] : 0.0f);
						sink = std::max(sink, scale[t]);
						sloped = sloped || tile->slopedWater;
						if (!tile->slopedWater)
							f.level[c] = 1;
						if (SlopedStepTile(terrain, tx, tz))
							f.step[c] = 1;
					}
					else
						land = std::max(land, scale[t]);
				}
			f.share[c] = rise * (1.0f - 0.75f * pins.slopedSteps(cx, cz) / 8.0f);
			f.dshare[c] = sink;
			f.floodShare[c] = std::max(land, rise);
			bool river = false;
			for (int dz = -1; dz <= 0; dz++)
				for (int dx = -1; dx <= 0; dx++) {
					const int tx = cx + dx, tz = cz + dz;
					if (tx >= 0 && tz >= 0 && tx < W && tz < H && terrain->getTile(tx, tz)->fullOfWater && flowMap[((size_t)tz * W + tx) * 4 + 3] >= 128)
						river = true;
				}
			if ((sloped || river) && f.base[c] > -1e29f)
				f.dryMin[c] = f.base[c] - 0.3f;
		}
	// (a river's mouth sinks no more than the sea it runs into, which doesn't sink in a dry spell: the
	// drought's fall eased in over the four corners up from the sea. Sunk 0.3 m to the sea's edge, the
	// river's water had lain as its own sheet out over the sea, a tongue with a dashed outline in the
	// tiles' steps, and light wedges along its banks, the user's play test 18 of 17.9, 2026-12-16, W13:
	// "There are still river mouth problems")
	if (!seaTiles.empty()) {
		std::vector<uint8_t> toSea(NC, 255);
		std::vector<size_t> ring;
		for (int cz = 0; cz < VH; cz++)
			for (int cx = 0; cx < VW; cx++) {
				bool sea = false;
				for (int dz = -1; dz <= 0 && !sea; dz++)
					for (int dx = -1; dx <= 0; dx++) {
						const int tx = cx + dx, tz = cz + dz;
						if (tx >= 0 && tz >= 0 && tx < W && tz < H && seaTiles[(size_t)tz * W + tx]) {
							sea = true;
							break;
						}
					}
				if (sea) {
					toSea[(size_t)cz * VW + cx] = 0;
					ring.push_back((size_t)cz * VW + cx);
				}
			}
		for (uint8_t d = 1; d <= 4 && !ring.empty(); d++) {
			std::vector<size_t> next;
			for (const size_t c : ring) {
				const int cx = (int)(c % VW), cz = (int)(c / VW);
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if (nx < 0 || nz < 0 || nx >= VW || nz >= VH)
							continue;
						const size_t n = (size_t)nz * VW + nx;
						if (toSea[n] == 255 && f.base[n] > -1e29f) {
							toSea[n] = d;
							next.push_back(n);
						}
					}
			}
			ring.swap(next);
		}
		for (size_t c = 0; c < NC; c++)
			if (toSea[c] < 4 && f.dryMin[c] > -1e29f) {
				const float k = toSea[c] / 4.0f;
				f.dshare[c] *= k;
				f.dryMin[c] = f.base[c] - 0.3f * k;
			}
	}
	// the field's tiles: every tile with a corner of water at some level, and a margin of one tile
	std::vector<uint8_t> core((size_t)W * H, 0), tiles((size_t)W * H, 0);
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++)
			for (int k = 0; k < 4; k++) {
				const size_t c = (size_t)(z + (k >> 1)) * VW + x + (k & 1);
				if (f.base[c] > -1e29f || f.flood[c] > -1e29f)
					core[(size_t)z * W + x] = 1;
			}
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			bool any = false;
			for (int dz = -1; dz <= 1 && !any; dz++)
				for (int dx = -1; dx <= 1 && !any; dx++) {
					const int nx = x + dx, nz = z + dz;
					any = nx >= 0 && nz >= 0 && nx < W && nz < H && core[(size_t)nz * W + nx];
				}
			tiles[(size_t)z * W + x] = any;
		}
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			if (!tiles[(size_t)z * W + x])
				continue;
			for (int k = 0; k < 4; k++)
				f.mesh[(size_t)(z + (k >> 1)) * VW + x + (k & 1)] = 1;
			// (a side beside a tile not in the field, or the map's edge: its corners on the boundary)
			const int nx[4] = { x - 1, x + 1, x, x }, nz[4] = { z, z, z - 1, z + 1 };
			const int ca[4][2] = { { 0, 2 }, { 1, 3 }, { 0, 1 }, { 2, 3 } }; // corner k: x + (k & 1), z + (k >> 1)
			for (int s = 0; s < 4; s++) {
				const bool outside = nx[s] < 0 || nz[s] < 0 || nx[s] >= W || nz[s] >= H || !tiles[(size_t)nz[s] * W + nx[s]];
				if (outside)
					for (const int k : ca[s])
						f.boundary[(size_t)(z + (k >> 1)) * VW + x + (k & 1)] = 1;
			}
		}
	// one vertex per corner, the triangles into the tiles' chunks
	for (C& ch : chunks) {
		ch.lakeIndices.clear();
		ch.floodIndices.clear();
	}
	std::vector<uint32_t> vid(NC, UINT32_MAX);
	const int chunksX = (W + chunkSize - 1) / chunkSize;
	for (int z = 0; z < H; z++)
		for (int x = 0; x < W; x++) {
			if (!tiles[(size_t)z * W + x])
				continue;
			uint32_t v[4];
			float hi = -1e30f, lo = 1e30f;
			for (int k = 0; k < 4; k++) {
				const int cx = x + (k & 1), cz = z + (k >> 1);
				const size_t c = (size_t)cz * VW + cx;
				if (vid[c] == UINT32_MAX) {
					vid[c] = (uint32_t)vertices.size();
					const float y = f.base[c] > -1e29f ? f.base[c] : f.ground[c] - 1.0f;
					vertices.push_back(V{ Vector3((cx - edge) * 5.0f, y, (cz - edge) * 5.0f), 500000.0f });
				}
				v[k] = vid[c];
				hi = std::max({ hi, f.base[c], f.flood[c] + 3.0f, f.ground[c] });
				lo = std::min(lo, f.ground[c] - 3.0f);
			}
			const size_t ci = (size_t)(z / chunkSize) * chunksX + x / chunkSize;
			if (ci >= chunks.size())
				continue;
			C& ch = chunks[ci];
			// corners 0 (x, z), 1 (x + 1, z), 3 (x + 1, z + 1), 2 (x, z + 1) as the quads' 0, 1, 2, 3
			const uint32_t q[4] = { v[0], v[1], v[3], v[2] };
			for (const int& c : { 0, 3, 1, 1, 3, 2 })
				ch.lakeIndices.push_back(q[c]);
			ch.high.y = std::max(ch.high.y, hi + 3.0f);
			ch.low.y = std::min(ch.low.y, lo);
		}
	printf("Water field: %zu corners, %zu vertices\n", NC, vertices.size());
}

template <class V, class C>
static void AddFloodWater(const Terrain* terrain, std::vector<V>& vertices, std::vector<C>& chunks, int chunkSize, const WaterPins& pins)
{
	constexpr float tilesize = 5.0f;
	const int chunksX = ((int)terrain->width + chunkSize - 1) / chunkSize;
	for (C& chunk : chunks)
		chunk.floodIndices.clear();
	if (std::getenv("WKB_NO_FLOOD_QUADS")) // (tests: what water the flood's quads are not)
		return;
	const std::vector<FloodLand> land = FindFloodLand(terrain);
	const int VW = (int)terrain->width + 1;
	std::vector<float> sum((size_t)VW * (terrain->height + 1), 0.0f), lowest(sum.size(), 1e30f), highest(sum.size(), -1e30f);
	std::vector<int> count(sum.size(), 0);
	for (const FloodLand& f : land)
		for (int k = 0; k < 4; k++) {
			const int vx = f.x + (int)terrain->edge + (k & 1), vz = f.z + (int)terrain->edge + (k >> 1);
			if (vx < 0 || vz < 0 || vx >= VW || vz > (int)terrain->height)
				continue;
			sum[(size_t)vz * VW + vx] += f.water;
			count[(size_t)vz * VW + vx]++;
			lowest[(size_t)vz * VW + vx] = std::min(lowest[(size_t)vz * VW + vx], f.water);
			highest[(size_t)vz * VW + vx] = std::max(highest[(size_t)vz * VW + vx], f.water);
		}
	// The flood's open edge: the corners of its quads touching a tile with no water drawn (side or
	// corner). Where its quads ended over ground lying under the water (a ring running down a
	// gully, the end of the rings over low ground), the water stopped at the tiles' sides at full
	// depth: staircases across the floods (the user's flood play test of 17.9, 2026-12-03: "optimize
	// until there are NO staircases left!"). (tests: WKB_FLOOD_VDUMP marks them; the water fades out
	// toward them by the flood's cover, FloodCover: marked +1500, the fade had run over each
	// triangle, a sawtooth)
	std::vector<uint8_t> quad((size_t)terrain->width * terrain->height, 0), open((size_t)VW * (terrain->height + 1), 0);
	for (const FloodLand& f : land) {
		const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
		if (x >= 0 && z >= 0 && x < (int)terrain->width && z < (int)terrain->height && FloodableTile(terrain, x, z, f.water))
			quad[(size_t)z * terrain->width + x] = 1;
	}
	for (const auto& [i, lv] : pins.floodBanks)
		quad[i] = 1;
	// Each corner's one level, shared by all the flood's quads round it: the flooded land's (the
	// river's surface beside it, else the mean of the floods round it), else its banks' (the lowest
	// of theirs). The banks' and rings' quads had kept levels of their own at the corners they
	// share with the flooded land, the water stepping down there by up to metres, its edge cut
	// along the tiles' sides: staircases (the user's flood play test of 17.9, 2026-12-03: "NO
	// staircases").
	std::vector<float> cornerLevel((size_t)VW * (terrain->height + 1), -1e30f);
	for (const FloodLand& f : land) {
		const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
		if (x < 0 || z < 0 || x >= (int)terrain->width || z >= (int)terrain->height || !FloodableTile(terrain, x, z, f.water))
			continue;
		const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
		for (int k = 0; k < 4; k++) {
			const size_t vi = (size_t)cz[k] * VW + cx[k];
			if (cornerLevel[vi] > -1e29f)
				continue;
			const float mean = !count[vi] ? f.water : highest[vi] - lowest[vi] <= 2.0f ? sum[vi] / count[vi] : lowest[vi]; // (the mean only where the floods round the corner are of one water, else the lower: see WaterPins)
			// (beside the river, its own surface's level there: the water tile's flat level had stood
			// up to 0.4 m off its sloped surface, dark slivers along the flooded rivers, the user's
			// flood play test of 17.9, 2026-12-02)
			// (only water at about the flood's level: a lake below a fall beside it had pulled its
			// corners down by metres, the water under the ground at the tile's side, a staircase)
			const auto wc = pins.waterCorner.find(vi);
			cornerLevel[vi] = wc != pins.waterCorner.end() && std::abs(wc->second - mean) < WATERFALL_MIN_DROP ? wc->second : WaterLevelAtCorner(terrain, cx[k], cz[k], mean);
		}
	}
	{
		std::vector<float> bankLevel(cornerLevel.size(), 1e30f);
		for (const auto& [i, lv] : pins.floodBanks) {
			const int x = (int)(i % terrain->width), z = (int)(i / terrain->width);
			const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
			for (int k = 0; k < 4; k++) {
				const size_t vi = (size_t)cz[k] * VW + cx[k];
				bankLevel[vi] = std::min(bankLevel[vi], lv[k]);
			}
		}
		for (size_t vi = 0; vi < cornerLevel.size(); vi++)
			if (cornerLevel[vi] <= -1e29f && bankLevel[vi] < 1e29f) {
				const auto wc = pins.waterCorner.find(vi);
				cornerLevel[vi] = wc != pins.waterCorner.end() && std::abs(wc->second - bankLevel[vi]) < WATERFALL_MIN_DROP ? wc->second : bankLevel[vi];
			}
	}
	// The flood's surface falls at most FLOOD_MAX_FALL per tile from corner to corner (the corners
	// beside the water's own tiles stay at its level): where the floods of two waters metres apart
	// met, the higher had dropped to the lower within a tile, a wall along their tiles' sides,
	// teeth along a diagonal (the user's flood play test of 17.9, 2026-12-03, heavy rain:
	// "Staircases"); it runs down to the lower over a few tiles instead, cut by the ground
	{
		constexpr float FLOOD_MAX_FALL = 0.75f;
		std::vector<size_t> corners;
		for (size_t vi = 0; vi < cornerLevel.size(); vi++)
			if (cornerLevel[vi] > -1e29f)
				corners.push_back(vi);
		for (int pass = 0; pass < 24; pass++) {
			bool changed = false;
			for (const size_t vi : corners) {
				if (pins.waterCorner.count(vi))
					continue;
				const int x = (int)(vi % VW), z = (int)(vi / VW);
				float lv = cornerLevel[vi];
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = x + dx, nz = z + dz;
						if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz > (int)terrain->height)
							continue;
						const float n = cornerLevel[(size_t)nz * VW + nx];
						if (n > -1e29f)
							lv = std::min(lv, n + FLOOD_MAX_FALL * (dx && dz ? 1.4142f : 1.0f));
					}
				if (lv < cornerLevel[vi] - 0.001f) {
					cornerLevel[vi] = lv;
					changed = true;
				}
			}
			if (!changed)
				break;
		}
	}
	for (int z = 0; z < (int)terrain->height; z++)
		for (int x = 0; x < (int)terrain->width; x++) {
			if (!quad[(size_t)z * terrain->width + x])
				continue;
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int nx = x + dx, nz = z + dz;
					if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= (int)terrain->width || nz >= (int)terrain->height)
						continue;
					const size_t n = (size_t)nz * terrain->width + nx;
					if (quad[n])
						continue;
					// (the corners this tile shares with it; beside water that rises, only where its
					// surface lies off the flood's there: a lake below a fall, still water)
					for (int k = 0; k < 4; k++) {
						const int vx = x + (k & 1), vz = z + (k >> 1);
						if (vx < nx || vx > nx + 1 || vz < nz || vz > nz + 1)
							continue;
						const size_t vi = (size_t)vz * VW + vx;
						const auto wc = pins.waterCorner.find(vi);
						if (!terrain->getTile(nx, nz)->fullOfWater || !pins.rises[n] || wc == pins.waterCorner.end() || std::abs(wc->second - cornerLevel[vi]) >= WATERFALL_MIN_DROP)
							open[vi] = 1;
					}
				}
		}
	if (const char* vd = std::getenv("WKB_FLOOD_VDUMP")) { // (tests: tiles x0 z0 x1 z1: each tile's water)
		int a0, b0, a1, b1;
		if (sscanf(vd, "%d %d %d %d", &a0, &b0, &a1, &b1) == 4)
			for (int z = b0; z <= b1; z++)
				for (int x = a0; x <= a1; x++) {
					if (x < 0 || z < 0 || x >= (int)terrain->width || z >= (int)terrain->height)
						continue;
					const size_t i = (size_t)z * terrain->width + x;
					const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
					std::string s;
					for (int k = 0; k < 4; k++) {
						const size_t vi = (size_t)cz[k] * VW + cx[k];
						char b[64];
						snprintf(b, sizeof b, " [%.2f g%.2f%s%s]", cornerLevel[vi], terrain->getVertex(cx[k], cz[k]), open[vi] ? " open" : "",
							pins.waterCorner.count(vi) ? " wc" : "");
						s += b;
					}
					printf("VDUMP %d %d quad %d drawn %d water %d rises %d bank %d:%s\n", x, z, (int)quad[i], (int)pins.drawn[i], (int)terrain->getTile(x, z)->fullOfWater,
						(int)pins.rises[i], (int)pins.floodBanks.count(i), s.c_str());
				}
	}
	for (const FloodLand& f : land) {
		const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
		const size_t c = (size_t)(z / chunkSize) * chunksX + (size_t)(x / chunkSize);
		if (c >= chunks.size() || x < 0 || z < 0 || !FloodableTile(terrain, x, z, f.water))
			continue;
		const float lx = f.x * tilesize, lz = f.z * tilesize;
		const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
		const uint32_t v0 = (uint32_t)vertices.size();
		float high = -1e30f;
		for (int k = 0; k < 4; k++) {
			const float lv = cornerLevel[(size_t)cz[k] * VW + cx[k]];
			const auto [w, d] = PinWaterCorner(pins, cx[k], cz[k], lv, terrain->getVertex(cx[k], cz[k]), true);
			CornerDbg(pins, cx[k], cz[k], w, 'L', true, 0);
			vertices.push_back(V{ Vector3(lx + (k == 1 || k == 2) * tilesize, w, lz + (k >= 2) * tilesize), d + 1000.0f + 10000.0f * pins.slopedSteps(cx[k], cz[k]) });
			high = std::max(high, w);
		}
		for (const int& k : { 0,3,1,1,3,2 })
			chunks[c].floodIndices.push_back(v0 + k);
		chunks[c].high.y = std::max(chunks[c].high.y, high + 2.5f); // the highest flood
	}
	// its banks (WaterPins::floodBanks), the same way
	for (const auto& [i, lv] : pins.floodBanks) {
		const int x = (int)(i % terrain->width), z = (int)(i / terrain->width);
		const size_t c = (size_t)(z / chunkSize) * chunksX + (size_t)(x / chunkSize);
		if (c >= chunks.size())
			continue;
		const float lx = (x - (int)terrain->edge) * tilesize, lz = (z - (int)terrain->edge) * tilesize;
		const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
		const uint32_t v0 = (uint32_t)vertices.size();
		float high = -1e30f;
		for (int k = 0; k < 4; k++) {
			const auto [w, d] = PinWaterCorner(pins, cx[k], cz[k], cornerLevel[(size_t)cz[k] * VW + cx[k]], terrain->getVertex(cx[k], cz[k]), true);
			CornerDbg(pins, cx[k], cz[k], w, 'f', true, 0);
			vertices.push_back(V{ Vector3(lx + (k == 1 || k == 2) * tilesize, w, lz + (k >= 2) * tilesize), d + 1000.0f + 10000.0f * pins.slopedSteps(cx[k], cz[k]) });
			high = std::max(high, w);
		}
		for (const int& k : { 0,3,1,1,3,2 })
			chunks[c].floodIndices.push_back(v0 + k);
		chunks[c].high.y = std::max(chunks[c].high.y, high + 2.5f);
	}
	// (tests: WKB_FLOOD_EDGES=<rise>: the flood's open edges, where its quad ends at a tile's side
	// with its water over the ground there and no water drawn beyond: a staircase in the shots)
	if (const char* fe = std::getenv("WKB_FLOOD_EDGES")) {
		const float rise = (float)atof(fe);
		std::map<size_t, std::array<float, 4>> quads;
		auto put = [&](int x, int z, const std::array<float, 4>& w) { quads[(size_t)z * terrain->width + x] = w; };
		for (const FloodLand& f : land) {
			const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
			if (x < 0 || z < 0 || x >= (int)terrain->width || z >= (int)terrain->height || !FloodableTile(terrain, x, z, f.water))
				continue;
			const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
			std::array<float, 4> w;
			for (int k = 0; k < 4; k++) {
				const size_t vi = (size_t)cz[k] * VW + cx[k];
				const float mean = !count[vi] ? f.water : highest[vi] - lowest[vi] <= 2.0f ? sum[vi] / count[vi] : lowest[vi];
				const auto wc = pins.waterCorner.find(vi);
				w[k] = wc != pins.waterCorner.end() ? wc->second : WaterLevelAtCorner(terrain, cx[k], cz[k], mean);
			}
			put(x, z, w);
		}
		for (const auto& [i, lv] : pins.floodBanks)
			put((int)(i % terrain->width), (int)(i / terrain->width), lv);
		int open = 0;
		std::string where;
		for (const auto& [i, w] : quads) {
			const int x = (int)(i % terrain->width), z = (int)(i / terrain->width);
			// edges: k -> (corner a, corner b, neighbour dx, dz)
			const int ea[4] = { 0, 1, 2, 3 }, eb[4] = { 1, 2, 3, 0 }, ndx[4] = { 0, 1, 0, -1 }, ndz[4] = { -1, 0, 1, 0 };
			const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
			for (int e = 0; e < 4; e++) {
				const int nx = x + ndx[e], nz = z + ndz[e];
				if (nx < 0 || nz < 0 || nx >= (int)terrain->width || nz >= (int)terrain->height)
					continue;
				const size_t n = (size_t)nz * terrain->width + nx;
				if (quads.count(n) || (terrain->getTile(nx, nz)->fullOfWater && pins.rises[n]))
					continue;
				const float da = w[ea[e]] + rise - terrain->getVertex(cx[ea[e]], cz[ea[e]]);
				const float db = w[eb[e]] + rise - terrain->getVertex(cx[eb[e]], cz[eb[e]]);
				if (std::max(da, db) > 0.25f) {
					if (open < 40) {
						char b[64];
						snprintf(b, sizeof b, " (%d %d %.1f)", (x - (int)terrain->edge) * 5, (z - (int)terrain->edge) * 5, std::max(da, db));
						where += b;
					}
					open++;
				}
			}
		}
		printf("FLOODEDGES %d open of %zu flood quads at rise %.2f:%s\n", open, quads.size(), rise, where.c_str());
	}
	if (g_cornerDbg) {
		float a0, b0, a1, b1;
		if (sscanf(std::getenv("WKB_CORNER_DUMP"), "%f %f %f %f", &a0, &b0, &a1, &b1) == 4)
			for (const auto& [v, str] : *g_cornerDbg) {
				const float wx = (v.first - (int)terrain->edge) * 5.0f, wz = (v.second - (int)terrain->edge) * 5.0f;
				if (wx < a0 || wx > a1 || wz < b0 || wz > b1)
					continue;
				float lo = 1e30f, hi = -1e30f;
				for (size_t q = str.find_first_of("wbLf"); q != std::string::npos; q = str.find_first_of("wbLf", q + 1)) {
					const float r = (float)atof(str.c_str() + q + 1);
					lo = std::min(lo, r), hi = std::max(hi, r);
				}
				if (hi - lo > 0.1f || str.find("CUT") != std::string::npos || std::getenv("WKB_CORNER_ALL"))
					printf("CORNER %d %d (%.0f %.0f):%s\n", v.first, v.second, wx, wz, str.c_str());
			}
		g_cornerDbg->clear();
	}
}

// A tileable map of ripple slopes for the water: smoothed random heights, their slope in x and
// z in red and green (0.5 = flat). It stands in for the original's grid of random normals.
static texture CreateRippleTexture(IRenderer* gfx)
{
	// four octaves of wrapping value noise (cells of 64, 32, 16 and 8 texels, each half as
	// strong as the one before) over 256 texels; the slopes are scaled so that 99% of them fit
	constexpr int N = 256;
	std::vector<float> h(N * N, 0.0f);
	uint32_t seed = 12345;
	float amplitude = 1.0f;
	for (int cell = 64; cell >= 8; cell /= 2, amplitude *= 0.5f) {
		const int G = N / cell;
		std::vector<float> grid(G * G);
		for (float& v : grid) {
			seed = seed * 1664525u + 1013904223u;
			v = (seed >> 8) / 16777216.0f;
		}
		for (int y = 0; y < N; y++)
			for (int x = 0; x < N; x++) {
				const float fx = (float)x / cell, fy = (float)y / cell;
				const int x0 = (int)fx, y0 = (int)fy;
				float tx = fx - x0, ty = fy - y0;
				tx = tx * tx * tx * (tx * (tx * 6 - 15) + 10);
				ty = ty * ty * ty * (ty * (ty * 6 - 15) + 10);
				auto g = [&](int gx, int gy) { return grid[((gy + G) % G) * G + (gx + G) % G]; };
				const float top = g(x0, y0) + (g(x0 + 1, y0) - g(x0, y0)) * tx;
				const float bottom = g(x0, y0 + 1) + (g(x0 + 1, y0 + 1) - g(x0, y0 + 1)) * tx;
				h[y * N + x] += (top + (bottom - top) * ty) * amplitude * cell;
			}
	}
	std::vector<float> sx(N * N), sz(N * N), mags;
	for (int y = 0; y < N; y++)
		for (int x = 0; x < N; x++) {
			sx[y * N + x] = h[y * N + (x + 1) % N] - h[y * N + (x + N - 1) % N];
			sz[y * N + x] = h[((y + 1) % N) * N + x] - h[((y + N - 1) % N) * N + x];
			mags.push_back(std::max(std::abs(sx[y * N + x]), std::abs(sz[y * N + x])));
		}
	std::nth_element(mags.begin(), mags.begin() + mags.size() * 99 / 100, mags.end());
	const float scale = 110.0f / std::max(mags[mags.size() * 99 / 100], 1e-6f);
	Bitmap bmp;
	bmp.width = bmp.height = N;
	bmp.format = BMFORMAT_R8G8B8A8;
	bmp.pixels.resize(N * N * 4);
	for (int i = 0; i < N * N; i++) {
		uint8_t* px = &bmp.pixels[i * 4];
		px[0] = (uint8_t)std::clamp(128.0f + sx[i] * scale, 0.0f, 255.0f);
		px[1] = (uint8_t)std::clamp(128.0f + sz[i] * scale, 0.0f, 255.0f);
		px[2] = 128;
		px[3] = 255;
	}
	return gfx->CreateTexture(bmp, 0);
}

// The tile textures of the last terrain renderer, kept when it goes (a restart of the map, the map
// editor's renderer made again, Extend map switched): the next one of the same map and renderer
// takes them (those whose file changed since are loaded again), another map's frees them. (They
// were loaded again on every restart, 9 to 45 s, and never freed.)
namespace {
struct KeptTileTextures {
	IRenderer* gfx = nullptr;
	std::string map;
	TextureCache* cache = nullptr;
	void free()
	{
		if (cache)
			cache->freeAll();
		delete cache;
		cache = nullptr;
	}
};
KeptTileTextures g_keptTileTextures;

TextureCache* TakeTileTextures(IRenderer* gfx, const std::string& map)
{
	KeptTileTextures& k = g_keptTileTextures;
	TextureCache* cache = nullptr;
	if (k.cache && k.gfx == gfx && !map.empty() && k.map == map) {
		cache = k.cache;
		k.cache = nullptr;
		const int dropped = cache->dropChanged();
		printf("Tile textures: %zu kept from the last load of the map, %d changed since\n", cache->loadedTextures.size(), dropped);
	}
	else if (k.gfx == gfx)
		k.free();
	return cache ? cache : new TextureCache(gfx, "Maps\\Map_Textures\\");
}

void KeepTileTextures(IRenderer* gfx, const std::string& map, TextureCache* cache)
{
	KeptTileTextures& k = g_keptTileTextures;
	if (k.cache != cache && k.gfx == gfx)
		k.free();
	k.gfx = gfx;
	k.map = map;
	k.cache = cache;
	if (map.empty() || !MapDataCache::SettingOn())
		k.free();
}
}

// The static shadow map: 2048² texels over the square drawn by the scene renderer, 4096² with
// a higher RenderSettings::shadowResolution
static constexpr Uint32 STATIC_SHADOW_MAP_SIZE = 2048;


DiligentEnhancedTerrainRenderer::DiligentEnhancedTerrainRenderer(IRenderer* gfx, Terrain* terrain, Camera* camera, int extendTiles, int farRings, int extendDetail, bool extendShadows)
	: TerrainRenderer(gfx, terrain, camera), mapTerrain(terrain), farRingCount(farRings), farDetail(extendDetail), farShadows(extendShadows)
{
	// Extend map: everything below draws the bigger copy (the same world coordinates)
	if (terrain && extendTiles > 0) {
		LoadingDetail("extending the map");
		const uint32_t t0 = SDL_GetTicks();
		extended = BuildExtendedTerrain(*terrain, extendTiles, &trees, farRings, &far, extendDetail, extendShadows);
		this->terrain = extended.get();
		printf("Extend map: built in %u ms\n", (unsigned)(SDL_GetTicks() - t0));
	}
	init();
}

size_t DiligentEnhancedTerrainRenderer::farTreeCount() const
{
	return _impl && _impl->farTreePipeline ? _impl->farTreeTotal : 0;
}

void DiligentEnhancedTerrainRenderer::setFarTreePictures(const FarTreePictures& p, const std::vector<float>& shares)
{
	if (!_impl || !_impl->farTreePipeline || !_impl->farTreeSignature || p.layers <= 0)
		return;
	IRenderDevice* device = ((DiligentGfx*)gfx)->device;
	IDeviceContext* ctx = ((DiligentGfx*)gfx)->ctx;
	constexpr int CW = FarTreePictures::CELL_W, CH = FarTreePictures::CELL_H;
	const int w = CW * FarTreePictures::VIEWS, h = CH;
	const int layers = std::min(p.layers, 16);
	// the mips: 2 x 2 boxes; the coverage's alpha scaled at each level so that as much of the
	// picture stays over the shader's 0.5 as at the full size (the trees don't thin into
	// nothing as they get smaller)
	int levels = 1;
	while ((CW >> levels) >= 2)
		levels++;
	std::vector<std::vector<uint32_t>> mipsC((size_t)layers * levels), mipsN((size_t)layers * levels);
	std::vector<TextureSubResData> subsC, subsN;
	for (int l = 0; l < layers; l++) {
		const size_t off = (size_t)l * w * h;
		mipsC[(size_t)l * levels].assign(p.colour.begin() + off, p.colour.begin() + off + (size_t)w * h);
		mipsN[(size_t)l * levels].assign(p.normal.begin() + off, p.normal.begin() + off + (size_t)w * h);
		auto coverage = [](const std::vector<uint32_t>& px, float s) {
			size_t n = 0;
			for (uint32_t c : px)
				n += (c >> 24) * s >= 127.5f;
			return (double)n / std::max<size_t>(px.size(), 1);
		};
		const double c0 = coverage(mipsC[(size_t)l * levels], 1.0f);
		for (int m = 1; m < levels; m++) {
			const int pw = std::max(w >> (m - 1), 1), ph = std::max(h >> (m - 1), 1), mw = std::max(w >> m, 1), mh = std::max(h >> m, 1);
			const std::vector<uint32_t>& upC = mipsC[(size_t)l * levels + m - 1];
			const std::vector<uint32_t>& upN = mipsN[(size_t)l * levels + m - 1];
			std::vector<uint32_t>& dnC = mipsC[(size_t)l * levels + m];
			std::vector<uint32_t>& dnN = mipsN[(size_t)l * levels + m];
			dnC.resize((size_t)mw * mh);
			dnN.resize((size_t)mw * mh);
			std::vector<float> alpha((size_t)mw * mh);
			for (int y = 0; y < mh; y++)
				for (int x = 0; x < mw; x++) {
					uint32_t c[4] = { 0, 0, 0, 0 }, n[4] = { 0, 0, 0, 0 };
					for (int k = 0; k < 4; k++) {
						const size_t s = (size_t)std::min(y * 2 + k / 2, ph - 1) * pw + std::min(x * 2 + (k & 1), pw - 1);
						for (int q = 0; q < 4; q++) {
							c[q] += (upC[s] >> (8 * q)) & 255;
							n[q] += (upN[s] >> (8 * q)) & 255;
						}
					}
					dnC[(size_t)y * mw + x] = ((c[0] + 2) / 4) | (((c[1] + 2) / 4) << 8) | (((c[2] + 2) / 4) << 16);
					dnN[(size_t)y * mw + x] = ((n[0] + 2) / 4) | (((n[1] + 2) / 4) << 8) | (((n[2] + 2) / 4) << 16) | (255u << 24);
					alpha[(size_t)y * mw + x] = c[3] / 4.0f;
				}
			// (the scale that keeps the full size's coverage, found by halving)
			float lo = 1.0f, hi = 4.0f;
			for (int it = 0; it < 16; it++) {
				const float s = 0.5f * (lo + hi);
				size_t n = 0;
				for (float a : alpha)
					n += a * s >= 127.5f;
				if ((double)n / alpha.size() < c0)
					lo = s;
				else
					hi = s;
			}
			for (size_t i = 0; i < alpha.size(); i++)
				dnC[i] |= (uint32_t)std::clamp((int)std::lround(alpha[i] * hi), 0, 255) << 24;
		}
		for (int m = 0; m < levels; m++) {
			subsC.push_back(TextureSubResData{ mipsC[(size_t)l * levels + m].data(), (Uint64)std::max(w >> m, 1) * 4 });
			subsN.push_back(TextureSubResData{ mipsN[(size_t)l * levels + m].data(), (Uint64)std::max(w >> m, 1) * 4 });
		}
	}
	TextureDesc td;
	td.Type = RESOURCE_DIM_TEX_2D_ARRAY;
	td.Width = w;
	td.Height = h;
	td.ArraySize = layers;
	td.MipLevels = levels;
	td.BindFlags = BIND_SHADER_RESOURCE;
	td.Usage = USAGE_IMMUTABLE;
	td.Name = "Extend map far tree pictures";
	td.Format = TEX_FORMAT_RGBA8_UNORM; // (in the shaders' gamma space, as the far land's pictures)
	TextureData dc{ subsC.data(), (Uint32)subsC.size() };
	_impl->farTreeColour.Release();
	device->CreateTexture(td, &dc, &_impl->farTreeColour);
	td.Name = "Extend map far tree normals";
	td.Format = TEX_FORMAT_RGBA8_UNORM;
	TextureData dn{ subsN.data(), (Uint32)subsN.size() };
	_impl->farTreeNormal.Release();
	device->CreateTexture(td, &dn, &_impl->farTreeNormal);
	if (!_impl->farTreeColour || !_impl->farTreeNormal)
		return;
	// the sizes, the models' shares (summed up) and the distances
	float consts[16 * 4 + 4 * 4 + 4] = {};
	for (int l = 0; l < layers; l++) {
		consts[l * 4] = p.sizes[l].width;
		consts[l * 4 + 1] = p.sizes[l].height;
		consts[l * 4 + 2] = p.sizes[l].bottom;
	}
	float sum = 0, total = 0;
	for (int l = 0; l < layers; l++)
		total += l < (int)shares.size() ? shares[l] : 0.0f;
	for (int l = 0; l < 16; l++) {
		sum += l < layers && l < (int)shares.size() && total > 0 ? shares[l] / total : 0.0f;
		consts[64 + l] = l < layers - 1 ? sum : 2.0f;
	}
	consts[80] = (float)layers;
	consts[81] = 1200.0f; // (the trees all there out to this distance, then thinning out)
	consts[82] = 4000.0f;
	consts[83] = getenv("WKB_FARTREE_SHADOWTEST") ? 1.0f : 0.0f;
	ctx->UpdateBuffer(_impl->farTreeConstants, 0, sizeof(consts), consts, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	_impl->farTreeBinding.Release();
	_impl->farTreeSignature->CreateShaderResourceBinding(&_impl->farTreeBinding, true);
	if (!_impl->farTreeBinding)
		return;
	_impl->farTreeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "farTreeColour")->Set(_impl->farTreeColour->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->farTreeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "farTreeNormal")->Set(_impl->farTreeNormal->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->farTreesReady = true;
	printf("Extend map: far tree pictures of %d models, %zu trees\n", layers, _impl->farTreeTotal);
}

int DiligentEnhancedTerrainRenderer::extendedTiles() const
{
	return extended ? extended->extendedTiles : 0;
}

// A sloped river's bank tile (beside its water, not water itself, its surface known at all four
// corners) where the ground rises through that surface within the tile: its surface (s) and
// ground (g) at the corners (x, z; x + 1, z; x + 1, z + 1; x, z + 1). The water is drawn on over
// it, so the ground cuts it along the real shore: the river's own tiles had ended at their edges
// with the surface still above the bank there, a saw-toothed edge along the stream (the user's
// play test of 3 Player Fallen City, 2026-11-28: "Hard edges where polygons intersect"). Not
// where the ground stays below the surface all over the tile (it would float).
// BankTile: the same beside level water too (its corners as the water tile beside it has them,
// TileWaterCorner; the lowest such water where several touch, so it never floats), on maps with
// sloped rivers, whose narrow streams run between banks a tile wide (WaterPins).
static bool BankTileRaw(const Terrain* terrain, int x, int z, float s[4], float g[4])
{
	if (terrain->slopedSurface.empty() || terrain->getTile(x, z)->fullOfWater)
		return false;
	const int cx[4] = { x, x + 1, x + 1, x }, cz[4] = { z, z, z + 1, z + 1 };
	auto cuts = [&]() {
		bool under = false, over = false;
		for (int k = 0; k < 4; k++) {
			g[k] = terrain->getVertex(cx[k], cz[k]);
			under = under || s[k] <= g[k];
			over = over || s[k] > g[k];
		}
		return under && over;
	};
	bool sloped = false;
	int levelBeside = -1;
	float lowest = 1e30f;
	for (int k = 0; k < 4; k++) {
		const int nx = x + (k == 0) - (k == 1), nz = z + (k == 2) - (k == 3);
		const TerrainTile* n = terrain->getTile(nx, nz);
		if (!n || !n->fullOfWater)
			continue;
		if (n->slopedWater && SlopedStepTile(terrain, nx, nz))
			return false; // (beside a cliff's fall: no surface on it either)
		if (n->slopedWater)
			sloped = true;
		else if (n->waterLevel < lowest) {
			lowest = n->waterLevel;
			levelBeside = k;
		}
	}
	if (sloped) {
		// The surface at the corners the sloped water has, the others continued from them (the
		// plane through three, across from two, else their mean): beside a stream running
		// diagonally over the tiles only three corners of a side tile are the water's, so no side
		// tile had been a bank, every water tile's corners were pinned under the ground and only a
		// blob in each tile's middle showed, a chain of them down the stream (the user's play test 8
		// of 17.9, 2026-11-30: "That stream is still a blocky mess", "holes in the water rapids")
		bool known[4];
		int count = 0;
		for (int k = 0; k < 4; k++) {
			s[k] = terrain->slopedSurfaceAt(cx[k], cz[k]);
			known[k] = s[k] != Terrain::NO_SLOPED_SURFACE;
			count += known[k];
		}
		if (count >= 2) {
			if (count == 3) {
				for (int k = 0; k < 4; k++)
					if (!known[k])
						s[k] = s[(k + 1) & 3] + s[(k + 3) & 3] - s[(k + 2) & 3];
			}
			else if (count == 2) {
				for (int k = 0; k < 4; k++)
					if (known[k] && known[(k + 1) & 3]) {
						s[(k + 3) & 3] = s[k];
						s[(k + 2) & 3] = s[(k + 1) & 3];
					}
				if (known[0] == known[2]) // (across from each other: too little to go on, stray pools)
					return false;
			}
			// (a continued corner no higher than the ground there: continued down a hillside past the
			// channel, it had stood over the lower ground, little pools beside the stream; nor over
			// the ground as drawn, smoothed lower along the banks: plates of water had stood on the
			// grass beside the rapids, the user's play test 13 of 17.9, 2026-12-05)
			// (and a known corner beside no water as well: the surface reaches a tile past the
			// stream's own tiles, over the ground there on a hillside, blobs of water on the bank
			// apart from the stream, the user's play test 15 of 17.9, 2026-12-07: "Small problems")
			for (int k = 0; k < 4; k++) {
				bool wet = false;
				for (int d = 0; d < 4 && !wet; d++)
					if (const TerrainTile* w = terrain->getTile(cx[k] - 1 + (d & 1), cz[k] - 1 + (d >> 1)))
						wet = w->fullOfWater;
				if (!known[k] || !wet)
					s[k] = std::min(s[k], std::min(terrain->getVertex(cx[k], cz[k]), terrain->getDrawnVertex(cx[k], cz[k])) - 0.02f);
			}
			if (cuts())
				return true;
			// (and a tile of the stream's carved bed, its ground just under the surface all over:
			// the water goes on over it as it does in the channel)
			float most = 0;
			bool under = true;
			for (int k = 0; k < 4; k++) {
				under = under && g[k] < s[k];
				most = std::max(most, s[k] - g[k]);
			}
			if (under && most < 1.0f && count >= 3)
				return true;
		}
	}
	if (levelBeside < 0)
		return false;
	const int nx = x + (levelBeside == 0) - (levelBeside == 1), nz = z + (levelBeside == 2) - (levelBeside == 3);
	for (int k = 0; k < 4; k++)
		s[k] = TileWaterCorner(terrain, nx, nz, cx[k], cz[k]);
	return cuts();
}

void DiligentEnhancedTerrainRenderer::init()
{
	DiligentGfx* dgfx = (DiligentGfx*)gfx;
	IRenderDevice* device = dgfx->device;
	_impl = new Impl;
	_impl->tileTexturesMap = mapTerrain ? mapTerrain->mapFile : terrain->mapFile;
	texcache = TakeTileTextures(gfx, _impl->tileTexturesMap);

	std::map<TerrainTexture*, EnhancedTerrainTexture> textures;
	LoadEnhancedTerrainTextures(terrain, texcache, textures);
	for (const auto& [trntex, et] : textures)
		_impl->textures[trntex] = { et.diffuseMap, et.normalMap, et.ormMap, et.heightMap, et.nativeNormal };
	{
		auto pixel = [&](uint8_t r, uint8_t g, uint8_t b) {
			Bitmap bmp;
			bmp.width = bmp.height = 1;
			bmp.format = BMFORMAT_R8G8B8A8;
			bmp.pixels.resize(4);
			bmp.pixels[0] = r; bmp.pixels[1] = g; bmp.pixels[2] = b; bmp.pixels[3] = 255;
			return gfx->CreateTexture(bmp, 1);
		};
		_impl->defaultOrm = pixel(255, 166, 0);
		_impl->noHeight = pixel(255, 255, 255);
	}

	LoadingDetail("tile donors and vertices");
	const uint64_t donorsStart = SDL_GetTicksNS();
	_impl->setDonors(terrain, FindTileDonors(terrain));
	const uint64_t donorsDone = SDL_GetTicksNS();
	std::vector<EnhancedTerrainVertex> trnVertices = BuildEnhancedTerrainVertices(terrain, &_impl->donors);
	printf("Terrain: tile donors %.0f ms, vertices %.0f ms\n", (donorsDone - donorsStart) / 1e6, (SDL_GetTicksNS() - donorsDone) / 1e6);
	BufferDesc vbDesc;
	vbDesc.Name = "Terrain vertices";
	vbDesc.Size = trnVertices.size() * sizeof(EnhancedTerrainVertex);
	vbDesc.BindFlags = BIND_VERTEX_BUFFER;
	vbDesc.Usage = USAGE_DEFAULT; // updateHeights writes it again
	BufferData vbData{ trnVertices.data(), vbDesc.Size };
	device->CreateBuffer(vbDesc, &vbData, &_impl->trnVertexBuffer);
	if (!_impl->trnVertexBuffer)
		ferr("Diligent: could not create the terrain vertex buffer.");

	BufferDesc cbDesc;
	cbDesc.Name = "Terrain sun";
	cbDesc.Size = 960 + 16 + 32 * 16 + 16 + 16; // (the ice holes from 960, TerrainPom at 1488, WhiteWater at 1504)
	cbDesc.BindFlags = BIND_UNIFORM_BUFFER;
	cbDesc.Usage = USAGE_DYNAMIC;
	cbDesc.CPUAccessFlags = CPU_ACCESS_WRITE;
	device->CreateBuffer(cbDesc, nullptr, &_impl->sunBuffer);

	// the hull and domain shaders of the tessellated terrain, where the GPU has them
	_impl->tessellation = device->GetDeviceInfo().Features.Tessellation == DEVICE_FEATURE_STATE_ENABLED;
	const SHADER_TYPE tessStages = _impl->tessellation ? (SHADER_TYPE_HULL | SHADER_TYPE_DOMAIN) : SHADER_TYPE_UNKNOWN;
	const PipelineResourceDesc resources[] = {
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL | tessStages, "TransformBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL | tessStages, "FogBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VS_PS | tessStages, "SunBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL | tessStages, "heightTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL | tessStages, "cornerCutTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "nearColourTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "farDetailTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "nearHorizonA", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "nearHorizonB", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "inpTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "normalTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "ormTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "reliefTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "TerrainMaterial", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "sceneTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "depthTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "rtReflectTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "rtWaterSunTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "skyFront", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "skyRight", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "skyBack", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "skyLeft", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "skyTop", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "cloudTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "shadowTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "blobTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VS_PS | tessStages, "flowTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL | tessStages, "seaTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "rapidsTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL | tessStages, "coastTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "floodCoverTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "backwaterTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "bankCutTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "windShelter", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VS_PS | tessStages, "waveRegions0", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VS_PS | tessStages, "waveRegions1", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VS_PS | tessStages, "WaveBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VS_PS | tessStages, "tideTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "riverTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "riverWidth", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VS_PS | tessStages, "rivuletTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "lakeLevelTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "floodReachTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VS_PS | tessStages, "waterFieldTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		// the dynamic clouds and the sky light (DiligentClouds)
		{ SHADER_TYPE_PIXEL, "CloudBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "cloudNoise", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "cloudCoverMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "skyOccTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "giTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "giEmitTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "giLights", 1, SHADER_RESOURCE_TYPE_BUFFER_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "giLightGrid", 1, SHADER_RESOURCE_TYPE_BUFFER_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		// the depth pre-pass's masks (DiligentGfx::FinishLightingPrepass), the frame's
		{ SHADER_TYPE_PIXEL, "lightRtMask", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
		{ SHADER_TYPE_PIXEL, "lightAoMask", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
	};
	SamplerDesc sampler; // D3D11's default sampler: trilinear, clamped
	sampler.AddressU = sampler.AddressV = sampler.AddressW = TEXTURE_ADDRESS_CLAMP;
	SamplerDesc cloudSampler; // the cloud map tiles the map
	cloudSampler.AddressU = cloudSampler.AddressV = cloudSampler.AddressW = TEXTURE_ADDRESS_WRAP;
	// anisotropic (RenderSettings::anisotropy): the ground and the water are seen at low angles
	const int aniso = std::clamp(g_renderSettings.anisotropy, 1, 16);
	if (aniso > 1)
		for (SamplerDesc* d : { &sampler, &cloudSampler }) {
			d->MinFilter = d->MagFilter = d->MipFilter = FILTER_TYPE_ANISOTROPIC;
			d->MaxAnisotropy = aniso;
		}
	SamplerDesc shadowSampler;
	shadowSampler.MinFilter = shadowSampler.MagFilter = shadowSampler.MipFilter = FILTER_TYPE_COMPARISON_POINT;
	shadowSampler.ComparisonFunc = COMPARISON_FUNC_LESS_EQUAL;
	shadowSampler.AddressU = shadowSampler.AddressV = shadowSampler.AddressW = TEXTURE_ADDRESS_CLAMP;
	SamplerDesc noiseSampler; // the cloud noise tiles; the sky light's map is clamped
	noiseSampler.AddressU = noiseSampler.AddressV = noiseSampler.AddressW = TEXTURE_ADDRESS_WRAP;
	SamplerDesc occSampler;
	occSampler.AddressU = occSampler.AddressV = occSampler.AddressW = TEXTURE_ADDRESS_CLAMP;
	const ImmutableSamplerDesc samplers[] = { { SHADER_TYPE_PIXEL, "inpSampler", sampler },
		{ SHADER_TYPE_PIXEL, "cloudSampler", cloudSampler }, { SHADER_TYPE_PIXEL, "shadowSampler", shadowSampler },
		{ SHADER_TYPE_PIXEL, "cloudNoiseSampler", noiseSampler }, { SHADER_TYPE_PIXEL, "skyOccSampler", occSampler },
		{ SHADER_TYPE_PIXEL, "lightMaskSampler", occSampler } };
	PipelineResourceSignatureDesc sigDesc;
	sigDesc.Name = "Enhanced terrain resources";
	sigDesc.Resources = resources;
	sigDesc.NumResources = (Uint32)std::size(resources);
	sigDesc.ImmutableSamplers = samplers;
	sigDesc.NumImmutableSamplers = (Uint32)std::size(samplers);
	device->CreatePipelineResourceSignature(sigDesc, &_impl->signature);
	if (!_impl->signature)
		ferr("Diligent: could not create the enhanced terrain resource signature.");
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "TransformBuffer")->Set(dgfx->transformBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "TransformBuffer")->Set(dgfx->transformBuffer); // the reflections' rays
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "FogBuffer")->Set(dgfx->fogBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "FogBuffer")->Set(dgfx->fogBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "SunBuffer")->Set(_impl->sunBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "CloudBuffer")->Set(dgfx->shadows.cloudBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudNoise")->Set(dgfx->shadows.cloudNoise->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudCoverMap")->Set(dgfx->shadows.cloudCoverMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "skyOccTexture")->Set(dgfx->shadows.skyOcc->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "giTexture")->Set(dgfx->shadows.giRadiance->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "giEmitTexture")->Set(dgfx->shadows.giEmission->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "giLights")->Set(dgfx->shadows.giLights->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "giLightGrid")->Set(dgfx->shadows.giLightGrid->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));

	// The vertex heights, for the tessellated terrain (updateHeights writes them again)
	{
		const uint64_t banksStart = SDL_GetTicksNS();
		SmoothDrawnBanks(terrain);
		printf("Terrain: banks smoothed in %.0f ms\n", (SDL_GetTicksNS() - banksStart) / 1e6);
		std::vector<float> heights((size_t)(terrain->width + 1) * (terrain->height + 1));
		for (int z = 0; z <= (int)terrain->height; z++)
			for (int x = 0; x <= (int)terrain->width; x++)
				heights[(size_t)z * (terrain->width + 1) + x] = terrain->getDrawnVertex(x, z);
		TextureDesc hdesc;
		hdesc.Name = "Terrain heights";
		hdesc.Type = RESOURCE_DIM_TEX_2D;
		hdesc.Width = terrain->width + 1;
		hdesc.Height = terrain->height + 1;
		hdesc.Format = TEX_FORMAT_R32_FLOAT;
		hdesc.BindFlags = BIND_SHADER_RESOURCE;
		hdesc.Usage = USAGE_DEFAULT;
		TextureSubResData hsub{ heights.data(), (Uint64)hdesc.Width * 4 };
		TextureData hdata{ &hsub, 1 };
		device->CreateTexture(hdesc, &hdata, &_impl->heightMap);
		if (!_impl->heightMap)
			ferr("Diligent: could not create the terrain height texture.");
		_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "heightTexture")->Set(_impl->heightMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		// the corner-cut weights (0 everywhere on originals: the surface as before)
		std::vector<float> cuts = CornerCutWeights(terrain, 0, 0, (int)terrain->width, (int)terrain->height);
		hdesc.Name = "Terrain corner cuts";
		TextureSubResData csub{ cuts.data(), (Uint64)hdesc.Width * 4 };
		TextureData cdata{ &csub, 1 };
		device->CreateTexture(hdesc, &cdata, &_impl->cornerCutMap);
		if (!_impl->cornerCutMap)
			ferr("Diligent: could not create the terrain corner-cut texture.");
		_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "cornerCutTexture")->Set(_impl->cornerCutMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		auto& env = dgfx->shadows; // the sky light's map (DiligentClouds) takes them too
		env.terrainHeights = _impl->heightMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE);
		env.terrainGrid[0] = (int)hdesc.Width;
		env.terrainGrid[1] = (int)hdesc.Height;
		env.terrainGrid[2] = (int)terrain->edge;
		env.rtTerrain = terrain;
		env.rtTerrainVersion++;
		env.rtTerrainAll = true;
	}
	// Extend map's colour field of the copy's vertices (PS: the near ring's pictures fade into it)
	LoadingDetail("far land pictures");
	{
		const size_t n = (size_t)(terrain->width + 1) * (terrain->height + 1);
		const bool have = far.nearColour.size() == n;
		const uint32_t white = 0xffffffffu;
		TextureDesc cdesc;
		cdesc.Name = "Extend map colour field";
		cdesc.Type = RESOURCE_DIM_TEX_2D;
		cdesc.Width = have ? terrain->width + 1 : 1;
		cdesc.Height = have ? terrain->height + 1 : 1;
		cdesc.Format = TEX_FORMAT_RGBA8_UNORM;
		cdesc.BindFlags = BIND_SHADER_RESOURCE;
		cdesc.Usage = USAGE_IMMUTABLE;
		TextureSubResData csub{ have ? (const void*)far.nearColour.data() : (const void*)&white, (Uint64)cdesc.Width * 4 };
		TextureData cdata{ &csub, 1 };
		device->CreateTexture(cdesc, &cdata, &_impl->nearColourMap);
		if (_impl->nearColourMap)
			_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "nearColourTexture")->Set(_impl->nearColourMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		far.nearColour = {};
		// the far land's ground pictures (RenderSettings::farLandTextures, switched in the shader:
		// made with the far rings, whether shown or not), their mips boxed down to 1 x 1
		{
			constexpr int SIZE = 128;
			std::vector<uint32_t> pics = !far.indices.empty() ? FarDetailPictures(*terrain, SIZE) : std::vector<uint32_t>();
			const int layers = pics.size() == (size_t)5 * SIZE * SIZE ? 5 : 1, size = layers == 5 ? SIZE : 1;
			if (layers == 1)
				pics.assign(1, 0xff808080u);
			int levels = 1;
			while ((size >> (levels - 1)) > 1)
				levels++;
			std::vector<std::vector<uint32_t>> mips((size_t)layers * levels);
			std::vector<TextureSubResData> subs;
			for (int l = 0; l < layers; l++) {
				mips[(size_t)l * levels].assign(pics.begin() + (size_t)l * size * size, pics.begin() + (size_t)(l + 1) * size * size);
				for (int m = 1; m < levels; m++) {
					const int s = size >> m, ps = s * 2;
					const std::vector<uint32_t>& up = mips[(size_t)l * levels + m - 1];
					std::vector<uint32_t>& dn = mips[(size_t)l * levels + m];
					dn.resize((size_t)s * s);
					for (int y = 0; y < s; y++)
						for (int x = 0; x < s; x++) {
							uint32_t c[4] = { 0, 0, 0, 0 };
							for (int k = 0; k < 4; k++) {
								const uint32_t p = up[(size_t)(y * 2 + k / 2) * ps + x * 2 + (k & 1)];
								for (int q = 0; q < 4; q++)
									c[q] += (p >> (8 * q)) & 255;
							}
							dn[(size_t)y * s + x] = ((c[0] + 2) / 4) | (((c[1] + 2) / 4) << 8) | (((c[2] + 2) / 4) << 16) | (((c[3] + 2) / 4) << 24);
						}
				}
				for (int m = 0; m < levels; m++)
					subs.push_back(TextureSubResData{ mips[(size_t)l * levels + m].data(), (Uint64)std::max(size >> m, 1) * 4 });
			}
			TextureDesc ddesc;
			ddesc.Name = "Extend map far land pictures";
			ddesc.Type = RESOURCE_DIM_TEX_2D_ARRAY;
			ddesc.Width = ddesc.Height = size;
			ddesc.ArraySize = layers;
			ddesc.MipLevels = levels;
			ddesc.Format = TEX_FORMAT_RGBA8_UNORM;
			ddesc.BindFlags = BIND_SHADER_RESOURCE;
			ddesc.Usage = USAGE_IMMUTABLE;
			TextureData ddata{ subs.data(), (Uint32)subs.size() };
			_impl->farDetailMap.Release();
			device->CreateTexture(ddesc, &ddata, &_impl->farDetailMap);
			if (_impl->farDetailMap)
				_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "farDetailTexture")->Set(_impl->farDetailMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		}
		// the horizons the same way (255: none)
		for (int k = 0; k < 2; k++) {
			const bool haveH = far.nearHorizon[k].size() == n;
			const uint32_t none = 0xffffffffu;
			TextureDesc hdesc = cdesc;
			hdesc.Name = k ? "Extend map horizons 4-7" : "Extend map horizons 0-3";
			hdesc.Width = haveH ? terrain->width + 1 : 1;
			hdesc.Height = haveH ? terrain->height + 1 : 1;
			TextureSubResData hsub{ haveH ? (const void*)far.nearHorizon[k].data() : (const void*)&none, (Uint64)hdesc.Width * 4 };
			TextureData hdata{ &hsub, 1 };
			// (the old texture goes: its view, which the scene renderer reads, with it)
			((DiligentGfx*)gfx)->shadows.farHorizon[k] = nullptr;
			_impl->nearHorizonMap[k].Release();
			device->CreateTexture(hdesc, &hdata, &_impl->nearHorizonMap[k]);
			_impl->nearHorizonReal = haveH;
			if (_impl->nearHorizonMap[k])
				_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, k ? "nearHorizonB" : "nearHorizonA")->Set(_impl->nearHorizonMap[k]->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
			far.nearHorizon[k] = {};
		}
	}

	// The water's flow, sea, wave region and river maps (again when the water changes)
	LoadingDetail("water maps");
	_impl->buildWaterMaps(device, dgfx->ctx, terrain);
	LoadingDetail("shadow maps");

	// Cloud shadows: sky_shadow_map.pcx in the map's sky directory; the original falls back to
	// a map of full light when it is missing.
	auto& shadows = dgfx->shadows;
	std::string skyDirectory;
	for (wchar_t c : terrain->skyTextureDirectory) {
		if (!c) break; // the .bcm's string includes its terminator
		skyDirectory += (char)c;
	}
	if (!skyDirectory.empty() && skyDirectory.back() != '\\' && skyDirectory.back() != '/')
		skyDirectory += '\\';
	const std::string cloudMapPath = skyDirectory + "sky_shadow_map.pcx";
	shadows.cloudMap = nullptr;
	if (!terrain->skyTextureDirectory.empty() && FileExists(cloudMapPath.c_str())) {
		_impl->cloudMap = gfx->CreateTexture(Bitmap::loadBitmap(cloudMapPath.c_str()), 1);
		shadows.cloudMap = dgfx->GetTextureView(_impl->cloudMap);
	}
	else
		printf("No cloud shadows: \"%s\" not found\n", cloudMapPath.c_str());
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudTexture")->Set(dgfx->GetTextureView(_impl->cloudMap));

	TextureDesc smDesc;
	smDesc.Name = "Static shadow map";
	smDesc.Type = RESOURCE_DIM_TEX_2D;
	smDesc.Width = smDesc.Height = STATIC_SHADOW_MAP_SIZE * (g_renderSettings.shadowResolution > 1 ? 2 : 1);
	smDesc.Format = TEX_FORMAT_D32_FLOAT;
	smDesc.BindFlags = BIND_DEPTH_STENCIL | BIND_SHADER_RESOURCE;
	device->CreateTexture(smDesc, nullptr, &_impl->shadowMap);
	if (!_impl->shadowMap)
		ferr("Diligent: could not create the static shadow map.");
	shadows.staticShadowDSV = _impl->shadowMap->GetDefaultView(TEXTURE_VIEW_DEPTH_STENCIL);
	shadows.staticShadowSRV = _impl->shadowMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE);
	shadows.staticShadowValid = false;
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "shadowTexture")->Set(shadows.staticShadowSRV);

	// Blob shadow texture over the whole map mesh, edges included
	TextureDesc blobDesc;
	blobDesc.Name = "Blob shadow map";
	blobDesc.Type = RESOURCE_DIM_TEX_2D;
	blobDesc.Width = (Uint32)std::clamp((int)(terrain->width * 5.0f * BLOB_TEXELS_PER_UNIT), 16, 4096);
	blobDesc.Height = (Uint32)std::clamp((int)(terrain->height * 5.0f * BLOB_TEXELS_PER_UNIT), 16, 4096);
	blobDesc.Format = TEX_FORMAT_R8_UNORM;
	blobDesc.BindFlags = BIND_RENDER_TARGET | BIND_SHADER_RESOURCE;
	blobDesc.ClearValue.Format = TEX_FORMAT_R8_UNORM;
	blobDesc.ClearValue.Color[0] = 1.0f;
	device->CreateTexture(blobDesc, nullptr, &_impl->blobMap);
	if (!_impl->blobMap)
		ferr("Diligent: could not create the blob shadow map.");
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "blobTexture")->Set(_impl->blobMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	{
		Bitmap blob = Bitmap::loadBitmap("Warrior Kings Game Set\\Textures\\shadow.pcx").convertToR8G8B8A8();
		_impl->blobSprite = gfx->CreateTexture(blob, 1);
	}
	cbDesc.Name = "Blob shadow constants";
	cbDesc.Size = 16;
	device->CreateBuffer(cbDesc, nullptr, &_impl->blobBuffer);
	const PipelineResourceDesc blobResources[] = {
		{ SHADER_TYPE_VERTEX, "BlobBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "inpTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
	};
	const ImmutableSamplerDesc blobSamplers[] = { { SHADER_TYPE_PIXEL, "inpSampler", sampler } };
	PipelineResourceSignatureDesc blobSigDesc;
	blobSigDesc.Name = "Blob shadow resources";
	blobSigDesc.Resources = blobResources;
	blobSigDesc.NumResources = (Uint32)std::size(blobResources);
	blobSigDesc.ImmutableSamplers = blobSamplers;
	blobSigDesc.NumImmutableSamplers = (Uint32)std::size(blobSamplers);
	device->CreatePipelineResourceSignature(blobSigDesc, &_impl->blobSignature);
	if (!_impl->blobSignature)
		ferr("Diligent: could not create the blob shadow resource signature.");
	_impl->blobSignature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "BlobBuffer")->Set(_impl->blobBuffer);
	_impl->blobSignature->CreateShaderResourceBinding(&_impl->blobBinding, true);
	_impl->blobBinding->GetVariableByName(SHADER_TYPE_PIXEL, "inpTexture")->Set(dgfx->GetTextureView(_impl->blobSprite));

	// (tests: WKB_WATER_TINT draws the water opaque, tinted by its Flood value: red the flood to
	// yellow at its open edge, green the rest to blue at a lake's or river's risen corner beside dry
	// land; dark where FloodShore fades it out)
	// (WKB_WATER_TINT=5: pure red the flood, blue the rings, green the rest, each at its own alpha: the
	// water as it shows, without the faded layers drawn opaque over what lies under them)
	// (WKB_WATER_TINT=2: the tile under each pixel instead, x mod 32 in red and z mod 32 in green
	// (in eighths of 256: (n + 0.5) * 8), blue the flood's quads)
	auto MarkTiles = []() -> std::string {
		int ax, az, bx, bz;
		const char* m = std::getenv("WKB_MARK_TILES");
		if (!m || sscanf(m, "%d %d %d %d", &ax, &az, &bx, &bz) != 4)
			return "";
		char b[160];
		snprintf(b, sizeof b, "#define MARK_TILE_A float2(%d, %d)%c#define MARK_TILE_B float2(%d, %d)%c", ax, az, 10, bx, bz, 10);
		return b;
	};
	const char* tintEnv = std::getenv("WKB_WATER_TINT");
	const bool tint = tintEnv != nullptr;
	const std::string source = std::string(std::getenv("WKB_LAKE_CAP") ? "#define LAKE_CAP 1\n" : "") + (std::getenv("WKB_LAKE_SWASH") ? "#define LAKE_SWASH_DEBUG 1\n" : "") + std::string(!tint ? "" : !strcmp(tintEnv, "0") ? "#define NO_FLOOD_ALPHA 1" + std::string(1, (char)10) : !strcmp(tintEnv, "7") ? "#define TINT_WATER(c, f) float4(FloodShore(input.Flood, input.Depth, input.World), saturate(abs(input.Flood) * 4), (c).a, 1)" + std::string(1, (char)10) : !strcmp(tintEnv, "8") ? "#define MOUTH_DEBUG 1" + std::string(1, (char)10) + "#define TINT_WATER(c, f) float4((f) > 4.5 ? float3(1, 1, 0) : (f) > 3.5 ? float3(0, 0, 1) : (f) > 2.5 ? float3(1, 0, 0) : float3(0, 1, 0), 1)" + std::string(1, (char)10) : !strcmp(tintEnv, "6") ? "#define PIN_DEBUG 1" + std::string(1, (char)10) + "#define TINT_WATER(c, f) float4((f) > 3.5 ? float3(0, 0, 1) : (f) > 2.5 ? float3(1, 0, 0) : (f) > 1.5 ? float3(0, 1, 0) : float3(0.3, 0.3, 0.3), 1)" + std::string(1, (char)10) : !strcmp(tintEnv, "5") ? "#define TINT_WATER(c, f) float4((f) > 0.5 ? float3(1, 0, 0) : (f) < -0.5 ? float3(0, 0, 1) : float3(0, 1, 0), (c).a)" + std::string(1, (char)10) : !strcmp(tintEnv, "4") ? "#define TINT_WATER(c, f) float4(FloodCover(input.World), (f) > 0.5 ? 1 : 0, floodCoverTexture.Load(int3(0, 0, 0)).g, 1)" + std::string(1, (char)10) : !strcmp(tintEnv, "3") ? "#define TINT_WATER(c, f) FloodFactors(input.Flood, input.Depth, input.World)" + std::string(1, (char)10) + MarkTiles() : !strcmp(tintEnv, "2")
		? "#define TINT_WATER(c, f) float4((fmod(floor(input.World.xz / 5 + TessParams.w), 32) + 0.5) * 8 / 255, (f) > 0.5 ? 1 : 0, 1)\n"
		: "float4 TintWater(float f, float a) { const float3 t = f > 0.5 ? lerp(float3(1, 0, 0), float3(1, 1, 0), saturate(f - 1)) : lerp(float3(0, 1, 0), float3(0, 0.4, 1), saturate(-f)); return float4(t * (0.1 + 0.9 * a), 1); }\n#define TINT_WATER(c, f) TintWater(f, FloodShore(input.Flood, input.Depth, input.World))\n") + g_cloudShaderCode + tshaderCode;
	auto createShader = [&](SHADER_TYPE type, const char* entryPoint) {
		ShaderCreateInfo sci;
		sci.SourceLanguage = SHADER_SOURCE_LANGUAGE_HLSL;
		sci.Source = source.c_str();
		sci.SourceLength = source.size();
		sci.EntryPoint = entryPoint;
		sci.Desc.ShaderType = type;
		sci.Desc.Name = entryPoint;
		RefCntAutoPtr<IShader> shader;
		LoadingCompilingShader(entryPoint); // (the loading screen)
		ShaderCache::CreateShader(device, sci, &shader);
		if (!shader)
			ferr("Diligent: failed to compile enhanced terrain shader %s", entryPoint);
		return shader;
	};
	RefCntAutoPtr<IShader> vs = createShader(SHADER_TYPE_VERTEX, "VS");
	RefCntAutoPtr<IShader> ps = createShader(SHADER_TYPE_PIXEL, "PS");

	// EnhancedTerrainVertex: position, normal, tangent, bitangent, UV
	static const LayoutElement layout[] = {
		LayoutElement{0, 0, 3, VT_FLOAT32, False},
		LayoutElement{1, 0, 1, VT_UINT32, False},
		LayoutElement{2, 0, 1, VT_UINT32, False},
		LayoutElement{3, 0, 1, VT_UINT32, False},
		LayoutElement{4, 0, 2, VT_FLOAT32, False},
	};
	GraphicsPipelineStateCreateInfo ci;
	ci.PSODesc.Name = "Enhanced terrain";
	ci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
	auto& gp = ci.GraphicsPipeline;
	gp.NumRenderTargets = 1;
	gp.RTVFormats[0] = dgfx->sceneFormat; // (the scene's: RGBA16F with the HDR pipeline)
	gp.DSVFormat = dgfx->swapChain->GetDesc().DepthBufferFormat;
	gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	// As on D3D11, where the terrain is drawn after the scene: depth state of mesh drawing
	// (LESS_EQUAL with writes), no blending, back faces culled.
	gp.RasterizerDesc.CullMode = CULL_MODE_BACK;
	gp.DepthStencilDesc.DepthEnable = True;
	gp.DepthStencilDesc.DepthWriteEnable = True;
	gp.DepthStencilDesc.DepthFunc = COMPARISON_FUNC_LESS_EQUAL;
	gp.BlendDesc.RenderTargets[0].BlendEnable = False;
	gp.InputLayout.LayoutElements = layout;
	gp.InputLayout.NumElements = (Uint32)std::size(layout);
	ci.pVS = vs;
	ci.pPS = ps;
	IPipelineResourceSignature* signatures[] = { _impl->signature };
	ci.ppResourceSignatures = signatures;
	ci.ResourceSignaturesCount = 1;
	ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->pipeline);
	if (!_impl->pipeline)
		ferr("Diligent: could not create the enhanced terrain pipeline.");
	// Extend map's far rings: FarVertex (position, normal, colour), the same resources
	if (!far.indices.empty()) {
		static const LayoutElement farLayout[] = {
			LayoutElement{0, 0, 3, VT_FLOAT32, False},
			LayoutElement{1, 0, 1, VT_UINT32, False},
			LayoutElement{2, 0, 1, VT_UINT32, False},
			LayoutElement{3, 0, 1, VT_UINT32, False},
			LayoutElement{4, 0, 1, VT_UINT32, False},
			LayoutElement{5, 0, 1, VT_UINT32, False},
		};
		GraphicsPipelineStateCreateInfo fci = ci;
		fci.PSODesc.Name = "Extend map far rings";
		fci.GraphicsPipeline.InputLayout.LayoutElements = farLayout;
		fci.GraphicsPipeline.InputLayout.NumElements = (Uint32)std::size(farLayout);
		RefCntAutoPtr<IShader> fvs = createShader(SHADER_TYPE_VERTEX, "VS_Far");
		RefCntAutoPtr<IShader> fps = createShader(SHADER_TYPE_PIXEL, "PS_Far");
		fci.pVS = fvs;
		fci.pPS = fps;
		ShaderCache::CreateGraphicsPipeline(device, fci, &_impl->farPipeline);
		GraphicsPipelineStateCreateInfo fsci = fci;
		fsci.PSODesc.Name = "Extend map far sea";
		RefCntAutoPtr<IShader> fsps = createShader(SHADER_TYPE_PIXEL, "PS_FarSea");
		fsci.pPS = fsps;
		ShaderCache::CreateGraphicsPipeline(device, fsci, &_impl->farSeaPipeline);
		GraphicsPipelineStateCreateInfo fdci = fci;
		fdci.PSODesc.Name = "Extend map far rings depth pre-pass";
		fdci.pPS = nullptr;
		fdci.GraphicsPipeline.NumRenderTargets = 0;
		fdci.GraphicsPipeline.RTVFormats[0] = TEX_FORMAT_UNKNOWN;
		ShaderCache::CreateGraphicsPipeline(device, fdci, &_impl->farDepthPipeline);
		BufferDesc fvb;
		fvb.Name = "Extend map far ring vertices";
		fvb.Size = far.vertices.size() * sizeof(FarVertex);
		fvb.BindFlags = BIND_VERTEX_BUFFER;
		fvb.Usage = USAGE_IMMUTABLE;
		BufferData fvd{ far.vertices.data(), fvb.Size };
		device->CreateBuffer(fvb, &fvd, &_impl->farVertexBuffer);
		BufferDesc fib;
		fib.Name = "Extend map far ring indices";
		fib.Size = far.indices.size() * sizeof(uint32_t);
		fib.BindFlags = BIND_INDEX_BUFFER;
		fib.Usage = USAGE_IMMUTABLE;
		BufferData fid{ far.indices.data(), fib.Size };
		device->CreateBuffer(fib, &fid, &_impl->farIndexBuffer);
		_impl->farBlocks = far.blocks;
		// the far land's trees (FarTrees.h): placed now, drawn once their pictures are in
		// (setFarTreePictures) and RenderSettings::farLandTrees is on
		{
			const uint32_t t0 = SDL_GetTicks();
			std::vector<FarTreeInstance> farTrees;
			const float mapW = mapTerrain ? (mapTerrain->width - mapTerrain->edge) * 5.0f : 0.0f;
			const float mapH = mapTerrain ? (mapTerrain->height - mapTerrain->edge) * 5.0f : 0.0f;
			PlaceFarTrees(far, mapW, mapH, 4000.0f, farTrees, _impl->farTreeRanges);
			_impl->farTreeTotal = farTrees.size();
			printf("Extend map: %zu far trees placed in %u ms\n", farTrees.size(), (unsigned)(SDL_GetTicks() - t0));
			if (!farTrees.empty()) {
				BufferDesc tb;
				tb.Name = "Extend map far trees";
				tb.Size = farTrees.size() * sizeof(FarTreeInstance);
				tb.BindFlags = BIND_VERTEX_BUFFER;
				tb.Usage = USAGE_IMMUTABLE;
				BufferData td{ farTrees.data(), tb.Size };
				device->CreateBuffer(tb, &td, &_impl->farTreeBuffer);
				// their own resources: the pictures (mutable, set when they come) and the sizes
				const PipelineResourceDesc treeResources[] = {
					{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "FarTreeBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
					{ SHADER_TYPE_PIXEL, "farTreeColour", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
					{ SHADER_TYPE_PIXEL, "farTreeNormal", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
				};
				SamplerDesc treeSampler; // trilinear, clamped
				treeSampler.AddressU = treeSampler.AddressV = treeSampler.AddressW = TEXTURE_ADDRESS_CLAMP;
				const ImmutableSamplerDesc treeSamplers[] = { { SHADER_TYPE_PIXEL, "farTreeSampler", treeSampler } };
				PipelineResourceSignatureDesc tsd;
				tsd.Name = "Extend map far trees resources";
				tsd.Resources = treeResources;
				tsd.NumResources = (Uint32)std::size(treeResources);
				tsd.ImmutableSamplers = treeSamplers;
				tsd.NumImmutableSamplers = (Uint32)std::size(treeSamplers);
				tsd.BindingIndex = 1;
				device->CreatePipelineResourceSignature(tsd, &_impl->farTreeSignature);
				BufferDesc cb;
				cb.Name = "Extend map far tree constants";
				cb.Size = 16 * 16 + 4 * 16 + 16;
				cb.BindFlags = BIND_UNIFORM_BUFFER;
				cb.Usage = USAGE_DEFAULT;
				device->CreateBuffer(cb, nullptr, &_impl->farTreeConstants);
				if (_impl->farTreeSignature && _impl->farTreeConstants) {
					_impl->farTreeSignature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "FarTreeBuffer")->Set(_impl->farTreeConstants);
					_impl->farTreeSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "FarTreeBuffer")->Set(_impl->farTreeConstants);
					static const LayoutElement treeLayout[] = {
						LayoutElement{ 0, 0, 3, VT_FLOAT32, False, 0, sizeof(FarTreeInstance), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
						LayoutElement{ 1, 0, 1, VT_UINT32, False, 12, sizeof(FarTreeInstance), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
						LayoutElement{ 2, 0, 1, VT_UINT32, False, 16, sizeof(FarTreeInstance), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
						LayoutElement{ 3, 0, 1, VT_UINT32, False, 20, sizeof(FarTreeInstance), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 } };
					GraphicsPipelineStateCreateInfo tci = fci;
					tci.PSODesc.Name = "Extend map far trees";
					tci.GraphicsPipeline.InputLayout.LayoutElements = treeLayout;
					tci.GraphicsPipeline.InputLayout.NumElements = (Uint32)std::size(treeLayout);
					tci.GraphicsPipeline.RasterizerDesc.CullMode = CULL_MODE_NONE;
					IPipelineResourceSignature* treeSigs[] = { _impl->signature, _impl->farTreeSignature };
					tci.ppResourceSignatures = treeSigs;
					tci.ResourceSignaturesCount = 2;
					RefCntAutoPtr<IShader> tvs = createShader(SHADER_TYPE_VERTEX, "VS_FarTree");
					RefCntAutoPtr<IShader> tps = createShader(SHADER_TYPE_PIXEL, "PS_FarTree");
					tci.pVS = tvs;
					tci.pPS = tps;
					ShaderCache::CreateGraphicsPipeline(device, tci, &_impl->farTreePipeline);
					if (!_impl->farTreePipeline)
						printf("Diligent: no far land trees (pipeline failed)\n");
					// their ground shadows: multiplied into what is drawn, no depth written
					GraphicsPipelineStateCreateInfo sci2 = tci;
					sci2.PSODesc.Name = "Extend map far tree shadows";
					sci2.GraphicsPipeline.DepthStencilDesc.DepthWriteEnable = False;
					auto& sb = sci2.GraphicsPipeline.BlendDesc.RenderTargets[0];
					sb.BlendEnable = True;
					sb.SrcBlend = BLEND_FACTOR_ZERO;
					sb.DestBlend = BLEND_FACTOR_SRC_COLOR;
					sb.BlendOp = BLEND_OPERATION_ADD;
					sb.SrcBlendAlpha = BLEND_FACTOR_ZERO;
					sb.DestBlendAlpha = BLEND_FACTOR_ONE;
					sb.BlendOpAlpha = BLEND_OPERATION_ADD;
					RefCntAutoPtr<IShader> svs = createShader(SHADER_TYPE_VERTEX, "VS_FarTreeShadow");
					RefCntAutoPtr<IShader> sps = createShader(SHADER_TYPE_PIXEL, "PS_FarTreeShadow");
					sci2.pVS = svs;
					sci2.pPS = sps;
					ShaderCache::CreateGraphicsPipeline(device, sci2, &_impl->farTreeShadowPipeline);
					if (!_impl->farTreeShadowPipeline)
						printf("Diligent: no far land tree shadows (pipeline failed)\n");
				}
			}
		}
		// the CPU copy isn't needed any more (the blocks are kept)
		far.vertices = {};
		far.indices = {};
	}
	{
		// the near trees' ground shadows (RenderSettings::treeGroundShadows): NearTreeShadow per
		// instance, multiplied into the ground drawn, no depth written
		static const LayoutElement nearLayout[] = {
			LayoutElement{ 0, 0, 3, VT_FLOAT32, False, 0, sizeof(NearTreeShadow), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
			LayoutElement{ 1, 0, 2, VT_FLOAT32, False, 12, sizeof(NearTreeShadow), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
			LayoutElement{ 2, 0, 1, VT_UINT32, False, 20, sizeof(NearTreeShadow), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 } };
		GraphicsPipelineStateCreateInfo nci = ci;
		nci.PSODesc.Name = "Near tree ground shadows";
		nci.GraphicsPipeline.InputLayout.LayoutElements = nearLayout;
		nci.GraphicsPipeline.InputLayout.NumElements = (Uint32)std::size(nearLayout);
		nci.GraphicsPipeline.RasterizerDesc.CullMode = CULL_MODE_NONE;
		nci.GraphicsPipeline.DepthStencilDesc.DepthWriteEnable = False;
		auto& nb = nci.GraphicsPipeline.BlendDesc.RenderTargets[0];
		nb.BlendEnable = True;
		nb.SrcBlend = BLEND_FACTOR_ZERO;
		nb.DestBlend = BLEND_FACTOR_SRC_COLOR;
		nb.BlendOp = BLEND_OPERATION_ADD;
		nb.SrcBlendAlpha = BLEND_FACTOR_ZERO;
		nb.DestBlendAlpha = BLEND_FACTOR_ONE;
		nb.BlendOpAlpha = BLEND_OPERATION_ADD;
		RefCntAutoPtr<IShader> nvs = createShader(SHADER_TYPE_VERTEX, "VS_NearTreeShadow");
		RefCntAutoPtr<IShader> nps = createShader(SHADER_TYPE_PIXEL, "PS_NearTreeShadow");
		nci.pVS = nvs;
		nci.pPS = nps;
		ShaderCache::CreateGraphicsPipeline(device, nci, &_impl->nearTreeShadowPipeline);
		if (!_impl->nearTreeShadowPipeline)
			printf("Diligent: no tree ground shadows (pipeline failed)\n");
	}
	{
		// the depth pre-pass's (renderDepth): the untessellated ground into the lighting depth
		GraphicsPipelineStateCreateInfo dci = ci;
		dci.PSODesc.Name = "Enhanced terrain depth pre-pass";
		dci.pPS = nullptr;
		dci.GraphicsPipeline.NumRenderTargets = 0;
		dci.GraphicsPipeline.RTVFormats[0] = TEX_FORMAT_UNKNOWN;
		ShaderCache::CreateGraphicsPipeline(device, dci, &_impl->depthPipeline);
		if (!_impl->depthPipeline)
			ferr("Diligent: could not create the enhanced terrain depth pre-pass pipeline.");
	}
	{
		// the dynamic GI's albedo bake (bakeAlbedo): from above into RGBA8, no depth, both faces
		GraphicsPipelineStateCreateInfo aci = ci;
		aci.PSODesc.Name = "Enhanced terrain albedo";
		RefCntAutoPtr<IShader> aps = createShader(SHADER_TYPE_PIXEL, "PS_Albedo");
		aci.pPS = aps;
		auto& agp = aci.GraphicsPipeline;
		agp.RTVFormats[0] = TEX_FORMAT_RGBA8_UNORM;
		agp.DSVFormat = TEX_FORMAT_UNKNOWN;
		agp.RasterizerDesc.CullMode = CULL_MODE_NONE;
		agp.DepthStencilDesc.DepthEnable = False;
		agp.DepthStencilDesc.DepthWriteEnable = False;
		ShaderCache::CreateGraphicsPipeline(device, aci, &_impl->albedoPipeline);
		if (!_impl->albedoPipeline)
			printf("Diligent: no terrain albedo for the dynamic GI (pipeline failed)\n");
	}
	if (_impl->tessellation) {
		// the same with the terrain tessellated: triangles as patches, both faces (the
		// tessellator's winding isn't the index lists')
		RefCntAutoPtr<IShader> tessVs = createShader(SHADER_TYPE_VERTEX, "VS_Tess");
		RefCntAutoPtr<IShader> hs = createShader(SHADER_TYPE_HULL, "HS");
		RefCntAutoPtr<IShader> ds = createShader(SHADER_TYPE_DOMAIN, "DS");
		gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST;
		gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
		ci.pVS = tessVs;
		ci.pHS = hs;
		ci.pDS = ds;
		ci.PSODesc.Name = "Enhanced terrain, tessellated";
		ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->tessPipeline);
		if (!_impl->tessPipeline) {
			printf("Diligent: no tessellated terrain (pipeline failed)\n");
			_impl->tessellation = false;
		}
		else {
			// the depth pre-pass's, tessellated (into the lighting depth alone)
			GraphicsPipelineStateCreateInfo dci = ci;
			dci.PSODesc.Name = "Enhanced terrain depth pre-pass, tessellated";
			dci.pPS = nullptr;
			dci.GraphicsPipeline.NumRenderTargets = 0;
			dci.GraphicsPipeline.RTVFormats[0] = TEX_FORMAT_UNKNOWN;
			ShaderCache::CreateGraphicsPipeline(device, dci, &_impl->tessDepthPipeline);
		}

		ci.pHS = nullptr;
		ci.pDS = nullptr;
		ci.pVS = vs;
		ci.pPS = ps;
		gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
		gp.RasterizerDesc.CullMode = CULL_MODE_BACK;
	}

	// Water: half transparent over the terrain, depth tested and written: what comes after it
	// (the ray-traced shadows' mask, the fog, the temporal anti-aliasing) sees the water's or the
	// ice's surface, not the bed under it
	RefCntAutoPtr<IShader> lakeVs = createShader(SHADER_TYPE_VERTEX, "VS_Lake");
	RefCntAutoPtr<IShader> lakePs = createShader(SHADER_TYPE_PIXEL, "PS_Lake");
	static const LayoutElement lakeLayout[] = { LayoutElement{0, 0, 3, VT_FLOAT32, False}, LayoutElement{1, 0, 1, VT_FLOAT32, False} };
	ci.PSODesc.Name = "Enhanced terrain water";
	gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
	gp.DepthStencilDesc.DepthWriteEnable = True;
	auto& blend = gp.BlendDesc.RenderTargets[0];
	blend.BlendEnable = True;
	blend.SrcBlend = BLEND_FACTOR_SRC_ALPHA;
	blend.DestBlend = BLEND_FACTOR_INV_SRC_ALPHA;
	blend.SrcBlendAlpha = BLEND_FACTOR_ONE;
	blend.DestBlendAlpha = BLEND_FACTOR_INV_SRC_ALPHA;
	gp.InputLayout.LayoutElements = lakeLayout;
	gp.InputLayout.NumElements = (Uint32)std::size(lakeLayout);
	ci.pVS = lakeVs;
	ci.pPS = lakePs;
	ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->lakePipeline);
	if (!_impl->lakePipeline)
		ferr("Diligent: could not create the enhanced terrain water pipeline.");
	{
		// the water's surfaces into the depth pre-pass's lighting depth (renderWaterDepth): flat,
		// depth only
		GraphicsPipelineStateCreateInfo dci = ci;
		dci.PSODesc.Name = "Enhanced terrain water depth";
		dci.pPS = nullptr;
		dci.GraphicsPipeline.NumRenderTargets = 0;
		dci.GraphicsPipeline.RTVFormats[0] = TEX_FORMAT_UNKNOWN;
		dci.GraphicsPipeline.BlendDesc.RenderTargets[0].BlendEnable = False;
		ShaderCache::CreateGraphicsPipeline(device, dci, &_impl->lakeDepthPipeline);
		if (!_impl->lakeDepthPipeline)
			ferr("Diligent: could not create the enhanced terrain water depth pipeline.");
	}
	if (_impl->tessellation) {
		RefCntAutoPtr<IShader> lakeTessVs = createShader(SHADER_TYPE_VERTEX, "VS_LakeTess");
		RefCntAutoPtr<IShader> lakeHs = createShader(SHADER_TYPE_HULL, "HS_Lake");
		RefCntAutoPtr<IShader> lakeDs = createShader(SHADER_TYPE_DOMAIN, "DS_Lake");
		RefCntAutoPtr<IShader> lakeHighPs = createShader(SHADER_TYPE_PIXEL, "PS_LakeHigh");
		ci.PSODesc.Name = "Enhanced terrain water, high";
		gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST;
		ci.pVS = lakeTessVs;
		ci.pHS = lakeHs;
		ci.pDS = lakeDs;
		ci.pPS = lakeHighPs;
		ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->highWaterPipeline);
		if (!_impl->highWaterPipeline)
			printf("Diligent: no high water (pipeline failed)\n");
		ci.pHS = nullptr;
		ci.pDS = nullptr;
		ci.pVS = lakeVs;
		ci.pPS = lakePs;
		gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	}
	{
		RefCntAutoPtr<IShader> lakeHighPs = createShader(SHADER_TYPE_PIXEL, "PS_LakeHigh");
		ci.PSODesc.Name = "Enhanced terrain water, medium";
		ci.pPS = lakeHighPs;
		ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->mediumWaterPipeline);
		if (!_impl->mediumWaterPipeline)
			printf("Diligent: no medium water (pipeline failed)\n");
		ci.pPS = lakePs;
	}

	// Grass: opaque blades, both sides, one instance per blade
	RefCntAutoPtr<IShader> grassVs = createShader(SHADER_TYPE_VERTEX, "VS_Grass");
	RefCntAutoPtr<IShader> grassPs = createShader(SHADER_TYPE_PIXEL, "PS_Grass");
	static const LayoutElement grassLayout[] = {
		LayoutElement{ 0, 0, 3, VT_FLOAT32, False, 0, sizeof(GrassBlade), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
		LayoutElement{ 1, 0, 4, VT_UINT8, True, 12, sizeof(GrassBlade), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
		LayoutElement{ 2, 0, 2, VT_FLOAT32, False, 16, sizeof(GrassBlade), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 } };
	ci.PSODesc.Name = "Enhanced terrain grass";
	gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
	gp.DepthStencilDesc.DepthWriteEnable = True;
	blend.BlendEnable = False;
	gp.InputLayout.LayoutElements = grassLayout;
	gp.InputLayout.NumElements = (Uint32)std::size(grassLayout);
	ci.pVS = grassVs;
	ci.pPS = grassPs;
	ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->grassPipeline);
	if (!_impl->grassPipeline)
		ferr("Diligent: could not create the enhanced terrain grass pipeline.");

	{
		RefCntAutoPtr<IShader> blobVs = createShader(SHADER_TYPE_VERTEX, "VS_Blob");
		RefCntAutoPtr<IShader> blobPs = createShader(SHADER_TYPE_PIXEL, "PS_Blob");
		static const LayoutElement blobLayout[] = {
			LayoutElement{ 0, 0, 2, VT_FLOAT32, False, 0, 24, INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
			LayoutElement{ 1, 0, 2, VT_FLOAT32, False, 8, 24, INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
			LayoutElement{ 2, 0, 2, VT_FLOAT32, False, 16, 24, INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 },
		};
		GraphicsPipelineStateCreateInfo bci;
		bci.PSODesc.Name = "Blob shadows";
		bci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
		auto& bgp = bci.GraphicsPipeline;
		bgp.NumRenderTargets = 1;
		bgp.RTVFormats[0] = TEX_FORMAT_R8_UNORM;
		bgp.DSVFormat = TEX_FORMAT_UNKNOWN;
		bgp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
		bgp.RasterizerDesc.CullMode = CULL_MODE_NONE;
		bgp.DepthStencilDesc.DepthEnable = False;
		bgp.DepthStencilDesc.DepthWriteEnable = False;
		auto& bb = bgp.BlendDesc.RenderTargets[0];
		bb.BlendEnable = True;
		bb.SrcBlend = BLEND_FACTOR_ZERO; // light * (1 - alpha)
		bb.DestBlend = BLEND_FACTOR_INV_SRC_ALPHA;
		bb.SrcBlendAlpha = BLEND_FACTOR_ZERO;
		bb.DestBlendAlpha = BLEND_FACTOR_ONE;
		bgp.InputLayout.LayoutElements = blobLayout;
		bgp.InputLayout.NumElements = (Uint32)std::size(blobLayout);
		bci.pVS = blobVs;
		bci.pPS = blobPs;
		IPipelineResourceSignature* blobSignatures[] = { _impl->blobSignature };
		bci.ppResourceSignatures = blobSignatures;
		bci.ResourceSignaturesCount = 1;
		ShaderCache::CreateGraphicsPipeline(device, bci, &_impl->blobPipeline);
		if (!_impl->blobPipeline)
			ferr("Diligent: could not create the blob shadow pipeline.");
	}
	_impl->signature->CreateShaderResourceBinding(&_impl->lakeBinding, true);
	const std::string waterPath = skyDirectory + "Water_Surface.tga";
	if (!skyDirectory.empty() && FileExists(waterPath.c_str())) {
		_impl->waterTexture = gfx->CreateTexture(Bitmap::loadBitmap(waterPath.c_str()), 0);
		// The Original level: the map's own 128 x 128 Water_Surface.tga, never an HD pack's
		// replacement (whose smoothed blotches read as a bump map), at the original's default
		// 16-bit texture precision (R5G6B5). The texture is faint noise around one colour; the
		// 16-bit rounding is what makes that noise show as a speckle in the original.
		// Its colour: the original's screenshots show a bright blue, light cyan in the shallows
		// and a deeper blue farther out, the colours of the sky set's Water_Surface_DiffuseMap1
		// (light) and DiffuseMap2 (dark), which the original's Dot3 stages mix (docs/re/water.md).
		// So the texture is DiffuseMap1's mean colour carrying Water_Surface's noise, and
		// DiffuseMap2's mean is the deep colour.
		Bitmap orig = Bitmap::loadBitmapExact(waterPath.c_str()).convertToR8G8B8A8();
		auto mean = [](const Bitmap& b, double* m) {
			m[0] = m[1] = m[2] = 0;
			for (int i = 0; i < b.width * b.height; i++)
				for (int c = 0; c < 3; c++)
					m[c] += b.pixels[i * 4 + c];
			for (int c = 0; c < 3; c++)
				m[c] /= std::max(b.width * b.height, 1);
		};
		double surface[3], shallow[3], deep[3];
		mean(orig, surface);
		for (int c = 0; c < 3; c++)
			shallow[c] = surface[c];
		const std::string shallowPath = skyDirectory + "Water_Surface_DiffuseMap1.tga", deepPath = skyDirectory + "Water_Surface_DiffuseMap2.tga";
		if (FileExists(shallowPath.c_str()) && FileExists(deepPath.c_str())) {
			mean(Bitmap::loadBitmapExact(shallowPath.c_str()).convertToR8G8B8A8(), shallow);
			mean(Bitmap::loadBitmapExact(deepPath.c_str()).convertToR8G8B8A8(), deep);
			for (int c = 0; c < 3; c++)
				_impl->deepColour[c] = (float)(deep[c] / 255.0);
			_impl->deepColour[3] = 1.0f;
		}
		for (int i = 0; i < orig.width * orig.height; i++) {
			unsigned char* px = &orig.pixels[i * 4];
			for (int c = 0; c < 3; c++) {
				const double v = std::clamp(shallow[c] * px[c] / std::max(surface[c], 1.0), 0.0, 255.0);
				const int levels = c == 1 ? 63 : 31;
				px[c] = (unsigned char)(((int)(v + 0.5) * levels + 127) / 255 * 255 / levels);
			}
		}
		_impl->originalWaterTexture = gfx->CreateTexture(orig, 0);
	}
	_impl->rippleTexture = CreateRippleTexture(gfx);
	_impl->boundWater = dgfx->GetTextureView(_impl->waterTexture);
	_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "inpTexture")->Set(_impl->boundWater, SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
	_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "normalTexture")->Set(dgfx->GetTextureView(_impl->rippleTexture));
	_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "sceneTexture")->Set(dgfx->GetTextureView(nullptr));
	_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "depthTexture")->Set(dgfx->GetTextureView(nullptr));
	_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "rtReflectTexture")->Set(dgfx->GetTextureView(nullptr), SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
	_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "rtWaterSunTexture")->Set(dgfx->GetTextureView(nullptr), SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
	_impl->boundWaterSun = nullptr;
	for (const char* name : Impl::SKY_NAMES)
		_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, name)->Set(dgfx->GetTextureView(nullptr), SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);

	// Chunks
	constexpr int CHUNK = 16;
	constexpr float tilesize = 5.0f;
	std::map<Impl::TexturePair, int> pairIndex;
	struct LakeVertex { Vector3 pos; float depth; };
	std::vector<LakeVertex> lakeVertices;
	WaterPins pins(terrain);
	if (std::getenv("WKB_CORNER_DUMP") && !g_cornerDbg)
		g_cornerDbg = new std::map<std::pair<int, int>, std::string>();
	const std::vector<Waterfall> fallsHere = FindWaterfalls(terrain);
	const DrawnWaterCorners ramps(terrain, fallsHere);
	pins.freeFallLips(fallsHere);
	if (!std::getenv("WKB_NO_RINGS"))
		pins.addRings(ramps);
	for (int cz = 0; cz < (int)terrain->height; cz += CHUNK) {
		for (int cx = 0; cx < (int)terrain->width; cx += CHUNK) {
			Impl::Chunk chunk;
			chunk.low = Vector3(1e9f, 1e9f, 1e9f);
			chunk.high = Vector3(-1e9f, -1e9f, -1e9f);
			std::map<int, std::vector<uint32_t>> perTexture;
			for (int z = cz; z < std::min(cz + CHUNK, (int)terrain->height); z++) {
				for (int x = cx; x < std::min(cx + CHUNK, (int)terrain->width); x++) {
					const TerrainTile* tile = terrain->getTile(x, z);
					_impl->addTileIndices(terrain, x, z, [&](TerrainTexture* tex) {
						const Impl::TexturePair pair = _impl->textures.at(tex);
						auto [it, isNew] = pairIndex.try_emplace(pair, (int)_impl->texturePairs.size());
						if (isNew)
							_impl->texturePairs.push_back(pair);
						return it->second;
					}, perTexture);
					const float lx = (x - (int)terrain->edge) * tilesize, lz = (z - (int)terrain->edge) * tilesize;
					float top = std::max({ terrain->getVertex(x, z), terrain->getVertex(x + 1, z), terrain->getVertex(x, z + 1), terrain->getVertex(x + 1, z + 1) });
					float bottom = std::min({ terrain->getVertex(x, z), terrain->getVertex(x + 1, z), terrain->getVertex(x, z + 1), terrain->getVertex(x + 1, z + 1) });
					if (tile->fullOfWater && SlopedStepTile(terrain, x, z)) {
						// over a cliff: no surface, its fall pours there (FindWaterfalls)
					}
					else if (tile->fullOfWater) {
						const uint32_t v0 = (uint32_t)lakeVertices.size();
						// the corners at the mean level of the water around them at about this level (a clean
						// step where waters at different heights meet: DiligentWaterfalls)
						const float lv = tile->waterLevel;
						// (a sloped river: its surface at the corners)
						float w00 = ramps.corner(x, z, x, z), w10 = ramps.corner(x, z, x + 1, z);
						float w11 = ramps.corner(x, z, x + 1, z + 1), w01 = ramps.corner(x, z, x, z + 1);
						(void)lv;
						LipCorners(terrain, x, z, w00, w10, w11, w01);
						PushWaterQuad(lakeVertices, pins, x, z, lx, lz, { w00, w10, w11, w01 });
						for (const int& c : { 0,3,1,1,3,2 })
							chunk.lakeIndices.push_back(v0 + c);
						top = std::max({ top, tile->waterLevel, w00, w10, w11, w01 });
					}
					else if (const std::array<float, 4>* bank = pins.bank(x, z)) {
						// a bank tile (BankTile): the water's surface on over it
						const float* sb = bank->data();
						const uint32_t v0 = (uint32_t)lakeVertices.size();
						PushWaterQuad(lakeVertices, pins, x, z, lx, lz, *bank);
						for (const int& c : { 0,3,1,1,3,2 })
							chunk.lakeIndices.push_back(v0 + c);
						top = std::max({ top, sb[0], sb[1], sb[2], sb[3] });
					}
					else if (const std::array<float, 4>* ring = pins.ring(x, z)) {
						const uint32_t v0 = (uint32_t)lakeVertices.size();
						PushRingQuad(lakeVertices, pins, x, z, lx, lz, *ring);
						for (const int& c : { 0,3,1,1,3,2 })
							chunk.lakeIndices.push_back(v0 + c);
						top = std::max({ top, (*ring)[0], (*ring)[1], (*ring)[2], (*ring)[3] });
					}
					chunk.low = Vector3(std::min(chunk.low.x, lx), std::min(chunk.low.y, bottom), std::min(chunk.low.z, lz));
					chunk.high = Vector3(std::max(chunk.high.x, lx + tilesize), std::max(chunk.high.y, top), std::max(chunk.high.z, lz + tilesize));
				}
			}
			for (auto& [index, list] : perTexture)
				chunk.indicesPerTexture.emplace_back(index, std::move(list));
			chunk.high.y += 1.0f; // the blades above the ground
			_impl->chunks.push_back(std::move(chunk));
		}
	}
	_impl->frameIndices.resize(_impl->texturePairs.size());
	_impl->indicesDirty = true;
	if (terrain->adaptiveDiagonals) {
		// the tiles' cuts as drawn (updateCornerCuts compares)
		_impl->tileCuts.assign((size_t)terrain->width * terrain->height, 0);
		for (int z = 0; z < (int)terrain->height; z++)
			for (int x = 0; x < (int)terrain->width; x++)
				_impl->tileCuts[(size_t)z * terrain->width + x] = terrain->tileCut02(x, z);
	}
	LoadingDetail("grass");
	_impl->buildGrass(device, terrain, TerrainGrassBuilder::BuildDensity(g_renderSettings.grassDensity));
	AddFloodWater(terrain, lakeVertices, _impl->chunks, CHUNK, pins);
	// (the water as one field on wkbai's own maps, those with a water design; WKB_WATER_QUADS the tile
	// quads as before, WKB_WATER_FIELD the field on any map)
	if (std::getenv("WKB_WATER_FIELD") || (terrain->waterDesign && !std::getenv("WKB_WATER_QUADS")))
		_impl->waitWaterField();
		BuildWaterField(terrain, lakeVertices, _impl->chunks, CHUNK, pins, _impl->field);
		_impl->field.farLand = extendedFar() != nullptr;
	if (!lakeVertices.empty()) {
		BufferDesc lakeDesc;
		lakeDesc.Name = "Terrain water vertices";
		lakeDesc.Size = lakeVertices.size() * sizeof(LakeVertex);
		lakeDesc.BindFlags = BIND_VERTEX_BUFFER;
		lakeDesc.Usage = USAGE_IMMUTABLE;
		BufferData lakeData{ lakeVertices.data(), lakeDesc.Size };
		device->CreateBuffer(lakeDesc, &lakeData, &_impl->lakeVertexBuffer);
	}
	_impl->waterfalls = std::make_unique<DiligentWaterfalls>(dgfx, terrain);
}

// The rivulets over a lake's bed, for a dry spell (the user's play test 17 of 17.9, 2026-12-08: the
// lake sunk as a whole left its streams ending at the old shore, "This would look perfect if you
// could have small rivulets connecting the puddles and the rest of the stream"): each designed
// river's own course where it runs over the lake's tiles. Their distance in a map of RIVULET_RES
// texels per tile (r / 4 m, 1: none within 4 m); g: 1 at the block of the texels whose corner is a
// tile corner of the lake only (no river or sea tile round it), for VS_Lake.
constexpr int RIVULET_RES = 4;
static std::vector<uint8_t> BuildRivulets(Terrain* t, const std::vector<uint8_t>& flow, const std::vector<uint8_t>& sea)
{
	const int W = (int)t->width, H = (int)t->height, RW = W * RIVULET_RES, RH = H * RIVULET_RES;
	const float edge = (float)t->edge;
	auto at = [&](int x, int z) { return (size_t)z * W + x; };
	auto inside = [&](int x, int z) { return x >= 0 && z >= 0 && x < W && z < H; };
	auto lake = [&](int x, int z) {
		if (!inside(x, z))
			return false;
		const TerrainTile* n = t->getTile(x, z);
		return n->fullOfWater && !n->slopedWater && !sea[at(x, z)] && flow[at(x, z) * 4 + 3] < 128;
	};
	std::vector<float> dist((size_t)RW * RH, 4.0f);
	std::vector<uint8_t> vertexLake((size_t)(W + 1) * (H + 1), 0);
	for (int vz = 0; vz <= H; vz++)
		for (int vx = 0; vx <= W; vx++) {
			bool anyLake = false, other = false;
			for (int dz = -1; dz <= 0; dz++)
				for (int dx = -1; dx <= 0; dx++) {
					const int x = vx + dx, z = vz + dz;
					if (!inside(x, z) || !t->getTile(x, z)->fullOfWater)
						continue;
					if (lake(x, z))
						anyLake = true;
					else
						other = true;
				}
			vertexLake[(size_t)vz * (W + 1) + vx] = anyLake && !other;
		}
	auto stamp = [&](float ax, float az, float bx, float bz) {
		const float lo_x = std::min(ax, bx) - 4, hi_x = std::max(ax, bx) + 4, lo_z = std::min(az, bz) - 4, hi_z = std::max(az, bz) + 4;
		const int tx0 = std::max(0, (int)std::floor((lo_x / 5.0f + edge) * RIVULET_RES)), tx1 = std::min(RW - 1, (int)std::ceil((hi_x / 5.0f + edge) * RIVULET_RES));
		const int tz0 = std::max(0, (int)std::floor((lo_z / 5.0f + edge) * RIVULET_RES)), tz1 = std::min(RH - 1, (int)std::ceil((hi_z / 5.0f + edge) * RIVULET_RES));
		const float ux = bx - ax, uz = bz - az, len2 = std::max(ux * ux + uz * uz, 1e-6f);
		for (int tz = tz0; tz <= tz1; tz++)
			for (int tx = tx0; tx <= tx1; tx++) {
				const float px = ((tx + 0.5f) / RIVULET_RES - edge) * 5.0f, pz = ((tz + 0.5f) / RIVULET_RES - edge) * 5.0f;
				const float f = std::clamp(((px - ax) * ux + (pz - az) * uz) / len2, 0.0f, 1.0f);
				const float d = std::hypot(px - ax - ux * f, pz - az - uz * f);
				float& o = dist[(size_t)tz * RW + tx];
				o = std::min(o, d);
			}
	};
	// the rivers' own courses over the lake's bed: the map's water design runs each stream on to
	// the lake's middle (the user, play test 17 of 17.9, 2026-12-08: "You already HAVE the flow maps
	// and path of the real river!! ... Use what you have"; a run traced down the bed had curled into
	// a loop at a mouth on the flat bed)
	// (one course from each mouth: where two streams join above the lake and run into it at one
	// place, their courses part again over the bed, and the rivulet had forked there)
	int traced = 0;
	std::vector<Vector3> entries;
	if (const WaterDesign* design = t->waterDesign.get())
		for (const auto& way : design->waterways) {
			bool any = false;
			for (const Vector3& q : way.points)
				if (lake((int)std::floor(q.x / 5.0f + edge), (int)std::floor(q.z / 5.0f + edge))) {
					for (const Vector3& e : entries)
						any = any || std::hypot(e.x - q.x, e.z - q.z) < 20.0f;
					if (!any)
						entries.push_back(q);
					break;
				}
			if (any)
				continue;
			// (down the bed only: where the course climbs more than half a metre over the lowest it has
			// run over the bed, onto an island, it stops; a course run on to the lake's middle had drawn
			// a trickle over every island it crossed, the user's play test 18 of 17.9, 2026-12-09: "WHY???
			// Why would there be a trickle of water???")
			float lowest = 1e30f;
			float lastX = 0, lastZ = 0;
			bool have = false;
			for (size_t k = 0; k + 1 < way.points.size(); k++) {
				const Vector3 &a = way.points[k], &b = way.points[k + 1];
				const int ax = (int)std::floor(a.x / 5.0f + edge), az = (int)std::floor(a.z / 5.0f + edge);
				const int bx = (int)std::floor(b.x / 5.0f + edge), bz = (int)std::floor(b.z / 5.0f + edge);
				if (lake(ax, az) || lake(bx, bz)) {
					lowest = std::min(lowest, t->getHeight(a.x, a.z));
					if (t->getHeight(b.x, b.z) > lowest + 0.5f)
						break;
					stamp(a.x, a.z, b.x, b.z);
					lastX = b.x;
					lastZ = b.z;
					have = any = true;
				}
			}
			// (and on from there down the bed, the lowest way in 5 m steps, while it falls and stays on
			// the lake's bed: the course ends near the old shore, and the trickle had stopped 50 m short
			// of the water sunk in a dry spell, the user's play test 18 of 17.9, 2026-12-09: "And why is it
			// not connecting here???"; never on over a flat, where a way down had wandered in a loop)
			for (int step = 0; have && step < 80; step++) {
				const float here = t->getHeight(lastX, lastZ);
				float bestH = here - 0.03f, bestX = 0, bestZ = 0;
				bool found = false;
				for (int d = 0; d < 16; d++) {
					const float ang = d * 0.3926991f, nx = lastX + 5.0f * std::cos(ang), nz = lastZ + 5.0f * std::sin(ang);
					if (!lake((int)std::floor(nx / 5.0f + edge), (int)std::floor(nz / 5.0f + edge)))
						continue;
					const float h = t->getHeight(nx, nz);
					if (h < bestH)
						bestH = h, bestX = nx, bestZ = nz, found = true;
				}
				if (!found)
					break;
				stamp(lastX, lastZ, bestX, bestZ);
				lastX = bestX;
				lastZ = bestZ;
			}
			traced += any;
		}
	// (b: how far outside a sloped stream's course, CourseOutside, -8 to 8 m; a: near one, over a half,
	// by its half width)
	std::vector<float> courseHalf;
	const std::vector<float> course = CourseOutside(t, RIVULET_RES, true, &courseHalf);
	std::vector<uint8_t> out((size_t)RW * RH * 4);
	for (int tz = 0; tz < RH; tz++)
		for (int tx = 0; tx < RW; tx++) {
			const size_t i = (size_t)tz * RW + tx;
			out[i * 4] = (uint8_t)std::lround(std::clamp(dist[i] / 4.0f, 0.0f, 1.0f) * 255.0f);
			out[i * 4 + 1] = vertexLake[(size_t)(tz / RIVULET_RES) * (W + 1) + tx / RIVULET_RES] ? 255 : 0;
			const bool near = course[i] < 1e29f;
			out[i * 4 + 2] = (uint8_t)std::lround(std::clamp(((near ? course[i] : COURSE_NEAR) + 8.0f) / 16.0f, 0.0f, 1.0f) * 255.0f);
			out[i * 4 + 3] = near ? (uint8_t)std::lround(std::clamp(0.5f + courseHalf[i] / 32.0f, 0.502f, 1.0f) * 255.0f) : 0;
		}
	printf("Lake bed rivulets: %d courses over a lake\n", traced);
	return out;
}

void DiligentEnhancedTerrainRenderer::Impl::buildWaterMaps(IRenderDevice* device, IDeviceContext* ctx, Terrain* terrain)
{
	const uint64_t buildStart = SDL_GetTicksNS();
	const uint32_t W = terrain->width, H = terrain->height;
	const size_t tiles = (size_t)W * H, fieldTexels = tiles * RIVER_FIELD_RES * RIVER_FIELD_RES;
	// The maps that come from the map alone: from the map data cache (MapDataCache.h) when this
	// terrain's were made before by the same code, else made and kept
	std::vector<uint8_t> sea, flow, coast, regions, rapids, floodCover, bankCut;
	std::vector<float> halfWidth, field, backwater;
	const size_t corners = (size_t)(W + 1) * (H + 1);
	MapDataCache::Key cacheKey;
	bool cached = false;
	if (MapDataCache::Enabled()) {
		MapDataCache::Hasher k;
		k.value(MapDataCache::FORMAT_VERSION);
		k.text("water maps 1");
		k.text(__DATE__ " " __TIME__);
		k.text(EnhancedTerrainDataBuildTime());
		k.text(EnvironmentBuildTime());
		k.text(WaterfallsBuildTime());
		k.text(TerrainBuildTime());
		k.value(RIVER_FIELD_RES);
		MapDataCache::HashTerrain(k, terrain);
		cacheKey = { k.a, k.b };
		MapDataCache::Entry e;
		cached = MapDataCache::Load("water maps", cacheKey, e)
			&& e.get("sea", sea) && sea.size() == tiles && e.get("flow", flow) && flow.size() == tiles * 4
			&& e.get("coast", coast) && coast.size() == tiles && e.get("regions", regions) && regions.size() == tiles * 8
			&& e.get("rapids", rapids) && rapids.size() == tiles * 4
			&& e.get("floodCover", floodCover) && floodCover.size() == corners * 4 && e.get("backwater", backwater) && backwater.size() == corners * 4
			&& e.get("bankCut", bankCut) && bankCut.size() == corners
			&& e.get("field", field) && field.size() == fieldTexels * 4 && e.get("halfWidth", halfWidth) && halfWidth.size() == fieldTexels;
	}
	// (test runs: made again all the same, and compared: MapDataCache::Verifying)
	MapDataCache::Entry checkAgainst;
	if (cached && MapDataCache::Verifying()) {
		checkAgainst.put("sea", sea);
		checkAgainst.put("flow", flow);
		checkAgainst.put("coast", coast);
		checkAgainst.put("regions", regions);
		checkAgainst.put("rapids", rapids);
		checkAgainst.put("field", field);
		checkAgainst.put("halfWidth", halfWidth);
		checkAgainst.put("floodCover", floodCover);
		checkAgainst.put("backwater", backwater);
		checkAgainst.put("bankCut", bankCut);
		cached = false;
	}
	if (cached)
		printf("Water maps from the cache (%016llx) in %.0f ms\n", (unsigned long long)cacheKey.a, (SDL_GetTicksNS() - buildStart) / 1e6);
	else {
		flow = BuildWaterFlow(terrain, &sea);
		coast = BuildCoastDistance(terrain);
		// (a sea only with open water some way from its shores: a wide river is none)
		KeepOpenSea(terrain, sea, coast);
		regions = BuildWaveRegions(terrain, sea);
		const uint64_t flowDone = SDL_GetTicksNS();
		field = BuildRiverField(terrain, flow, &halfWidth);
		printf("Water maps built in %.0f ms (flow %.0f, river coordinates %.0f)\n", (SDL_GetTicksNS() - buildStart) / 1e6,
			(flowDone - buildStart) / 1e6, (SDL_GetTicksNS() - flowDone) / 1e6);
	}
	// the wave regions' textures: their shares split in two RGBA8 images (regions 0-3, 4-7)
	std::vector<uint8_t> regionHalves[2] = { std::vector<uint8_t>(tiles * 4), std::vector<uint8_t>(tiles * 4) };
	for (size_t t = 0; t < tiles; t++)
		for (int h = 0; h < 2; h++)
			std::copy_n(&regions[t * 8 + h * 4], 4, &regionHalves[h][t * 4]);

	// one texture: made with its data the first time, else written again
	auto put = [&](RefCntAutoPtr<ITexture>& tex, const char* name, const char* variable, uint32_t width, uint32_t height, TEXTURE_FORMAT format, uint32_t texelBytes, const void* data) {
		if (tex) {
			TextureSubResData sub{ data, (Uint64)width * texelBytes };
			ctx->UpdateTexture(tex, 0, 0, Box{ 0, width, 0, height }, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			return;
		}
		TextureDesc desc;
		desc.Name = name;
		desc.Type = RESOURCE_DIM_TEX_2D;
		desc.Width = width;
		desc.Height = height;
		desc.Format = format;
		desc.BindFlags = BIND_SHADER_RESOURCE;
		desc.Usage = USAGE_DEFAULT;
		TextureSubResData sub{ data, (Uint64)width * texelBytes };
		TextureData init{ &sub, 1 };
		device->CreateTexture(desc, &init, &tex);
		if (!tex)
			ferr("Diligent: could not create the %s.", name);
		signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, variable)->Set(tex->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	};
	// The open sea's share and the rivers' (the flow map's alpha) softened over a few tiles of
	// the water: per tile they step from 0 to 1, and the bilinear filter turned a diagonal edge
	// between a river's mouth and the sea into a sawtooth, the river's ripples ending in it (the
	// user's play test of 2026-11-28). Three passes of a 3 x 3 mean over the water tiles.
	std::vector<uint8_t> flowSoft = flow, seaSoft = sea;
	// (a river's course run on out into the sea, 1.5 tiles and more from the land, at the sea's level
	// and joined to it, is the sea's in the textures: it had kept the river's look and waves out
	// there, a lighter, clearer V with straight edges 200 m out from a delta's mouth, the user's play
	// test 18 of 17.9, W13. The flow map itself, the simulation's too, as it was.)
	if (sea.size() == tiles && coast.size() == tiles) {
		std::vector<size_t> open;
		for (size_t i = 0; i < tiles; i++)
			if (sea[i])
				open.push_back(i);
		while (!open.empty()) {
			const size_t i = open.back();
			open.pop_back();
			const int x = (int)(i % W), z = (int)(i / W);
			const float lv = terrain->getTile(x, z)->waterLevel;
			const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
			for (const auto& q : nb) {
				if (q[0] < 0 || q[1] < 0 || q[0] >= (int)W || q[1] >= (int)H)
					continue;
				const size_t j = (size_t)q[1] * W + q[0];
				const auto* n = terrain->getTile(q[0], q[1]);
				if (seaSoft[j] || !n->fullOfWater || n->slopedWater || flow[j * 4 + 3] == 0 || coast[j] < 6 || std::abs(n->waterLevel - lv) > 0.3f)
					continue;
				seaSoft[j] = seaSoft[i];
				flowSoft[j * 4 + 3] = 0;
				open.push_back(j);
			}
		}
	}
	{
		auto isWater = [&](int x, int z) { return x >= 0 && z >= 0 && x < (int)W && z < (int)H && terrain->getTile(x, z)->fullOfWater; };
		auto soften = [&](std::vector<uint8_t>& v, int stride, int channel) {
			for (int pass = 0; pass < 3; pass++) {
				std::vector<uint8_t> next = v;
				for (int z = 0; z < (int)H; z++)
					for (int x = 0; x < (int)W; x++) {
						if (!isWater(x, z))
							continue;
						int sum = 0, n = 0;
						for (int dz = -1; dz <= 1; dz++)
							for (int dx = -1; dx <= 1; dx++)
								if (isWater(x + dx, z + dz)) {
									sum += v[((size_t)(z + dz) * W + x + dx) * stride + channel];
									n++;
								}
						next[((size_t)z * W + x) * stride + channel] = (uint8_t)((sum + n / 2) / n);
					}
				v.swap(next);
			}
		};
		soften(flowSoft, 4, 3);
		soften(seaSoft, 1, 0);
	}
	put(flowMap, "water flow map", "flowTexture", W, H, TEX_FORMAT_RGBA8_UNORM, 4, flowSoft.data());
	put(seaMap, "open sea map", "seaTexture", W, H, TEX_FORMAT_R8_UNORM, 1, seaSoft.data());
	if (!cached) {
		// r the sloped rivers' rapids, g the designed current (BuildDesignedCurrent)
		rapids.assign((size_t)W * H * 4, 0);
		const std::vector<uint8_t> designed = BuildDesignedCurrent(terrain);
		for (uint32_t z = 0; z < H; z++)
			for (uint32_t x = 0; x < W; x++) {
				const size_t i = (size_t)z * W + x;
				rapids[i * 4] = terrain->getTile((int)x, (int)z)->slopedWater
					? (uint8_t)std::lround((0.1f + 0.9f * SlopedRapids(terrain, (int)x, (int)z)) * 255.0f) : 0;
				rapids[i * 4 + 1] = designed[i];
			}
		// (a sloped stream quickening into rapids over its last four tiles before a fall's lip: calm
		// water up to the rim and the white falling sheet straight after it had changed at one hard
		// line, the user's play test 18 of 17.9, 2026-12-13: "make the river blend into the rapids
		// texture right before a waterfall and then into the waterfall texture")
		for (const Waterfall& w : FindWaterfalls(terrain)) {
			const int L = (int)std::lround((w.dx != 0 ? w.x0 : w.z0) / 5.0f) + (int)terrain->edge;
			const int first = (int)std::lround((w.dx != 0 ? w.z0 : w.x0) / 5.0f) + (int)terrain->edge;
			const int d = w.dx != 0 ? w.dx : w.dz;
			for (int e = 0; e < w.edges; e++)
				for (int k = 1; k <= 4; k++) {
					const int across = d > 0 ? L - k : L + k - 1; // the k-th tile upstream of the lip
					const int tx = w.dx != 0 ? across : first + e, tz = w.dx != 0 ? first + e : across;
					if (tx < 0 || tz < 0 || tx >= (int)W || tz >= (int)H)
						continue;
					const TerrainTile* t = terrain->getTile(tx, tz);
					if (!t || !t->fullOfWater || !t->slopedWater)
						continue;
					const float quicken = 0.75f * (5 - k) / 4.0f;
					uint8_t& r = rapids[((size_t)tz * W + tx) * 4];
					r = std::max(r, (uint8_t)std::lround((0.1f + 0.9f * quicken) * 255.0f));
				}
		}
		// softened as the sea mask is (two passes of a 3 x 3 box over the water): read per tile
		// and cut off sharply, a lone sloped tile in wider water had shown as a lighter, more
		// opaque octagon with a hard edge (the user's play test 5 of 17.9, 2026-11-29: "triangle
		// shapes")
		for (int pass = 0; pass < 2; pass++) {
			const std::vector<uint8_t> prev = rapids;
			for (int z = 0; z < (int)H; z++)
				for (int x = 0; x < (int)W; x++) {
					if (!terrain->getTile(x, z)->fullOfWater)
						continue;
					int sum = 0, sumG = 0, n = 0;
					for (int dz = -1; dz <= 1; dz++)
						for (int dx = -1; dx <= 1; dx++) {
							const int ax = x + dx, az = z + dz;
							if (ax < 0 || az < 0 || ax >= (int)W || az >= (int)H || !terrain->getTile(ax, az)->fullOfWater)
								continue;
							sum += prev[((size_t)az * W + ax) * 4];
							sumG += prev[((size_t)az * W + ax) * 4 + 1];
							n++;
						}
					rapids[((size_t)z * W + x) * 4] = (uint8_t)((sum + n / 2) / n);
					rapids[((size_t)z * W + x) * 4 + 1] = (uint8_t)((sumG + n / 2) / n);
				}
		}
		// (and a tile onto the land, the most of its sloped neighbours: the stream's water goes on
		// over its bank tiles there, and without the mark it had been drawn as still water, opaque
		// to its tiles' sides, a block with straight edges at a rapids' foot beside the softly
		// ending rapids, the play test 15 of 17.9, 2026-12-07: "overshoot flap")
		{
			const std::vector<uint8_t> prev = rapids;
			for (int z = 0; z < (int)H; z++)
				for (int x = 0; x < (int)W; x++) {
					if (terrain->getTile(x, z)->fullOfWater)
						continue;
					uint8_t best = 0;
					for (int dz = -1; dz <= 1; dz++)
						for (int dx = -1; dx <= 1; dx++) {
							const int ax = x + dx, az = z + dz;
							if (ax >= 0 && az >= 0 && ax < (int)W && az < (int)H && terrain->getTile(ax, az)->slopedWater)
								best = std::max(best, prev[((size_t)az * W + ax) * 4]);
						}
					rapids[((size_t)z * W + x) * 4] = best;
				}
		}
		// b: the flood's reach (all the water drawn: the rivers, their banks, the flooded land and
		// its banks), softened by four passes of a 3 x 3 mean so its edge reads as a curve, not
		// the tiles' squares (FloodShore)
		{
			const WaterPins pins(terrain);
			std::vector<uint8_t> reach((size_t)W * H);
			// (the water that rises with it only, and its banks: counted in, the open sea had kept
			// a flood beside it at full strength to its last tile, a staircase along the beach)
			for (size_t i = 0; i < reach.size(); i++) {
				const int x = (int)(i % W), z = (int)(i / W);
				// (the game's flooded land, not the rings drawn round it: over low ground beyond it
				// they had stood as sheets 3 m deep, ending in a straight line where the rings ran
				// out, the user's flood play test of 17.9, 2026-12-03; they fade out from it instead)
				bool in = terrain->getTile(x, z)->fullOfWater ? pins.rises[i] != 0 : pins.drawn[i] == 2;
				if (!terrain->getTile(x, z)->fullOfWater && pins.drawn[i] == 1)
					for (int dz = -1; dz <= 1 && !in; dz++)
						for (int dx = -1; dx <= 1 && !in; dx++) {
							const int ax = x + dx, az = z + dz;
							in = ax >= 0 && az >= 0 && ax < (int)W && az < (int)H && terrain->getTile(ax, az)->fullOfWater && pins.rises[(size_t)az * W + ax];
						}
				reach[i] = in ? 255 : 0;
			}
			// (four passes: after two, the edge of a flood ending at depth over falling ground (its
			// rings' end) still followed the tiles' outline, soft steps; the user's flood play test
			// of 17.9, 2026-12-03: "NO staircases")
			for (int pass = 0; pass < 4; pass++) {
				const std::vector<uint8_t> prev = reach;
				for (int z = 0; z < (int)H; z++)
					for (int x = 0; x < (int)W; x++) {
						int sum = 0, n = 0;
						for (int dz = -1; dz <= 1; dz++)
							for (int dx = -1; dx <= 1; dx++) {
								const int ax = x + dx, az = z + dz;
								if (ax >= 0 && az >= 0 && ax < (int)W && az < (int)H)
									sum += prev[(size_t)az * W + ax], n++;
							}
						reach[(size_t)z * W + x] = (uint8_t)((sum + n / 2) / n);
					}
			}
			for (size_t i = 0; i < reach.size(); i++)
				rapids[i * 4 + 2] = reach[i];
			// a: how high the ground stands over the flood's level (the tile's highest corner over it,
			// -0.5 to 4.5 m in 0 to 1: a bank's tiles high, so the flood fades out well before the bank
			// cuts it; water -0.5, land it never reaches FLOOD_MAX_RISE, so a narrow flood
			// between stays), softened by two passes of a 3 x 3 mean: FloodShore fades the flood out
			// where the risen water reaches this smooth field's ground. The flood had ended along the
			// ground's own contour, steps of tiles where a bank was carved so (the original maps'
			// lakes; the user's flood play test of 17.9, 2026-12-03: "NO staircases")
			std::vector<float> lvl((size_t)W * H, 1e30f), rel((size_t)W * H, FLOOD_MAX_RISE);
			for (const FloodLand& f : FindFloodLand(terrain)) {
				const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
				if (x >= 0 && z >= 0 && x < (int)W && z < (int)H && FloodableTile(terrain, x, z, f.water))
					lvl[(size_t)z * W + x] = std::min(lvl[(size_t)z * W + x], f.water);
			}
			for (const auto& [i, lv] : pins.floodBanks)
				lvl[i] = std::min(lvl[i], std::min(std::min(lv[0], lv[1]), std::min(lv[2], lv[3])));
			for (size_t i = 0; i < rel.size(); i++) {
				const int x = (int)(i % W), z = (int)(i / W);
				// (water: its highest corner over its own surface, -0.5 in open water; a river's
				// tiles against a steep bank high, so its risen edge fades there, not at the bank)
				if (terrain->getTile(x, z)->fullOfWater) {
					const float g = std::max(std::max(terrain->getVertex(x, z), terrain->getVertex(x + 1, z)), std::max(terrain->getVertex(x, z + 1), terrain->getVertex(x + 1, z + 1)));
					rel[i] = std::clamp(g - terrain->getTile(x, z)->waterLevel, -0.5f, 4.5f);
				}
				else {
					// (land beside water that rises, not flooded: over that water, so a steep bank
					// fades the risen river out before its tiles' outline, Tribes Unite's rivers)
					float near = lvl[i];
					if (near > 1e29f)
						for (int dz = -1; dz <= 1; dz++)
							for (int dx = -1; dx <= 1; dx++) {
								const int ax = x + dx, az = z + dz;
								if (ax >= 0 && az >= 0 && ax < (int)W && az < (int)H && pins.rises[(size_t)az * W + ax] && terrain->getTile(ax, az)->fullOfWater)
									near = std::min(near, terrain->getTile(ax, az)->waterLevel);
							}
					if (near < 1e29f) {
						const float g = std::max(std::max(terrain->getVertex(x, z), terrain->getVertex(x + 1, z)), std::max(terrain->getVertex(x, z + 1), terrain->getVertex(x + 1, z + 1)));
						rel[i] = std::clamp(g - near, -0.5f, 4.5f);
					}
				}
			}
			for (int pass = 0; pass < 2; pass++) {
				const std::vector<float> prev = rel;
				for (int z = 0; z < (int)H; z++)
					for (int x = 0; x < (int)W; x++) {
						float sum = 0;
						int n = 0;
						for (int dz = -1; dz <= 1; dz++)
							for (int dx = -1; dx <= 1; dx++) {
								const int ax = x + dx, az = z + dz;
								if (ax >= 0 && az >= 0 && ax < (int)W && az < (int)H)
									sum += prev[(size_t)az * W + ax], n++;
							}
						rel[(size_t)z * W + x] = sum / n;
					}
			}
			for (size_t i = 0; i < rel.size(); i++)
				rapids[i * 4 + 3] = (uint8_t)std::lround((rel[i] + 0.5f) / 5.0f * 255.0f);
			{
				// the flood's cover at each tile corner (FloodCover): 1 where all four tiles round it are drawn
				// with the flood's water (its quads, the water that rises with it and its banks; beyond the
				// map as covered), else 0
				auto covered = [&](int x, int z) {
					if (x < 0 || z < 0 || x >= (int)W || z >= (int)H)
						return true;
					const size_t i = (size_t)z * W + x;
					if (pins.drawn[i] == 2 || pins.drawn[i] == 3)
						return true;
					if (pins.drawn[i] != 1)
						return false;
					if (terrain->getTile(x, z)->fullOfWater)
						return pins.rises[i] != 0;
					for (int dz = -1; dz <= 1; dz++) // (a bank beside water that rises)
						for (int dx = -1; dx <= 1; dx++) {
							const int ax = x + dx, az = z + dz;
							if (ax >= 0 && az >= 0 && ax < (int)W && az < (int)H && terrain->getTile(ax, az)->fullOfWater && pins.rises[(size_t)az * W + ax])
								return true;
						}
					return false;
				};
				// and each tile's share of the rise (FloodRiseScale; the flooded land's by its water,
				// FindFloodLand), each corner the least of the water's round it (1 without)
				std::vector<float> scale = FloodRiseScale(terrain);
				for (const FloodLand& f : FindFloodLand(terrain)) {
					const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
					if (x >= 0 && z >= 0 && x < (int)W && z < (int)H)
						scale[(size_t)z * W + x] = f.riseScale;
				}
				// (b: the water's outline, ShoreMask: a corner of its own tiles, not over a cliff's fall, or of its banks)
				auto own = [&](int x, int z) {
					if (x < 0 || z < 0 || x >= (int)W || z >= (int)H)
						return true;
					const TerrainTile* t = terrain->getTile(x, z);
					return t->fullOfWater ? !SlopedStepTile(terrain, x, z) : pins.bank(x, z) != nullptr;
				};
				std::vector<uint8_t> cover((size_t)(W + 1) * (H + 1) * 4, 0);
				for (int z = 0; z <= (int)H; z++)
					for (int x = 0; x <= (int)W; x++) {
						cover[((size_t)z * (W + 1) + x) * 4] = covered(x - 1, z - 1) && covered(x, z - 1) && covered(x - 1, z) && covered(x, z) ? 255 : 0;
						// (b: 255 a corner of the water's own, 128 one beside the flood's land: OwnCover; 0 none)
						{
							bool anyOwn = false, besideFlood = false;
							for (int k = 0; k < 4; k++) {
								const int tx = x - 1 + (k & 1), tz = z - 1 + (k >> 1);
								anyOwn = anyOwn || own(tx, tz);
								besideFlood = besideFlood || (tx >= 0 && tz >= 0 && tx < (int)W && tz < (int)H && (pins.drawn[(size_t)tz * W + tx] == 2 || pins.drawn[(size_t)tz * W + tx] == 3));
							}
							cover[((size_t)z * (W + 1) + x) * 4 + 2] = !anyOwn ? 0 : besideFlood ? 128 : 255;
						}
						float least = 1.0f;
						for (int k = 0; k < 4; k++) {
							const int tx = x - 1 + (k & 1), tz = z - 1 + (k >> 1);
							if (tx >= 0 && tz >= 0 && tx < (int)W && tz < (int)H && pins.drawn[(size_t)tz * W + tx] != 0)
								least = std::min(least, scale[(size_t)tz * W + tx]);
						}
						cover[((size_t)z * (W + 1) + x) * 4 + 1] = (uint8_t)std::lround(least * 255.0f);
					}
				// (a: how near the water's outline each corner lies, 255 on it down to 0 eight corners
				// off (4 neighbours): the rain's puddles gather toward the water by it, RainGroundShare)
				{
					constexpr int NEAR = 8;
					const size_t CW = W + 1, CN = CW * (H + 1);
					std::vector<int> d(CN, -1);
					std::vector<size_t> front;
					for (size_t c = 0; c < CN; c++)
						if (cover[c * 4 + 2]) {
							d[c] = 0;
							front.push_back(c);
						}
					for (int step = 1; step <= NEAR && !front.empty(); step++) {
						std::vector<size_t> next;
						for (const size_t c : front) {
							const int cx = (int)(c % CW), cz = (int)(c / CW);
							const int nx[4] = { cx + 1, cx - 1, cx, cx }, nz[4] = { cz, cz, cz + 1, cz - 1 };
							for (int k = 0; k < 4; k++) {
								if (nx[k] < 0 || nz[k] < 0 || nx[k] > (int)W || nz[k] > (int)H)
									continue;
								const size_t o = (size_t)nz[k] * CW + nx[k];
								if (d[o] < 0) {
									d[o] = step;
									next.push_back(o);
								}
							}
						}
						front.swap(next);
					}
					for (size_t c = 0; c < CN; c++)
						cover[c * 4 + 3] = d[c] < 0 ? 0 : (uint8_t)std::lround(255.0f * (1.0f - (float)d[c] / (NEAR + 1)));
				}
				floodCover = std::move(cover);
				// the backwater: each sloped river's corner, the highest flood within 4 tiles lying at or
				// under its surface there (+0.5 m), the flooded land's (its lowest level at the tile) or
				// the rising level water's
				std::vector<float> floodAt((size_t)W * H, -1e30f);
				for (const FloodLand& f : FindFloodLand(terrain)) {
					const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
					if (x >= 0 && z >= 0 && x < (int)W && z < (int)H && pins.drawn[(size_t)z * W + x] == 2)
						floodAt[(size_t)z * W + x] = f.water;
				}
				for (size_t i = 0; i < floodAt.size(); i++) {
					const TerrainTile* tile = terrain->getTile((int)(i % W), (int)(i / W));
					if (tile->fullOfWater && !tile->slopedWater && pins.rises[i])
						floodAt[i] = tile->waterLevel;
				}
				// (and g: the share of the rise of a flood or rising water above it, by its distance
				// d in tiles, 1 - d / 5: below a lake's outlet the stream rose with the lake for
				// one tile and not at all the next, a step down it, the user's play test 10 of
				// 17.9, 2026-12-04: "Gap in river rapids")
				std::vector<float> back((size_t)(W + 1) * (H + 1) * 4, 0.0f);
				for (size_t i = 0; i < back.size(); i += 4) {
					back[i] = -1e6f;
					back[i + 2] = 1e6f;
				}
				for (int z = 0; z <= (int)H; z++)
					for (int x = 0; x <= (int)W; x++) {
						bool sloped = false;
						for (int k = 0; k < 4 && !sloped; k++)
							if (const TerrainTile* tile = terrain->getTile(x - 1 + (k & 1), z - 1 + (k >> 1)))
								sloped = tile->fullOfWater && tile->slopedWater;
						const float sv = sloped ? terrain->slopedSurfaceAt(x, z) : Terrain::NO_SLOPED_SURFACE;
						if (sv == Terrain::NO_SLOPED_SURFACE)
							continue;
						float best = -1e6f, above = 0.0f;
						for (int dz = -4; dz <= 3; dz++)
							for (int dx = -4; dx <= 3; dx++) {
								const int tx = x + dx, tz = z + dz;
								if (tx < 0 || tz < 0 || tx >= (int)W || tz >= (int)H)
									continue;
								const float l = floodAt[(size_t)tz * W + tx];
								if (l <= -1e29f)
									continue;
								if (l <= sv + 0.5f)
									best = std::max(best, l);
								else {
									// (the tile's distance from the corner: 0 when the corner is its own)
									const int d = std::max(dx < -1 ? -1 - dx : dx > 0 ? dx : 0, dz < -1 ? -1 - dz : dz > 0 ? dz : 0);
									above = std::max(above, 1.0f - d / 5.0f);
								}
							}
						back[((size_t)z * (W + 1) + x) * 4] = best;
						back[((size_t)z * (W + 1) + x) * 4 + 1] = above;
					}
				// (b: the most each corner's water may rise, VS_Lake: the room the ground leaves over
				// the water at the edge of the water drawn round it (a corner of its banks beside land
				// not drawn; not the flooded land's or its rings', whose own fade ends them, nor a
				// fall's), 0.3 m more for each tile away, within 4 tiles. Risen over a stream's low
				// banks with no flooded land beside them, the water had ended in the air at its quads'
				// sides, rectangles down the rapids, the user's play test 11 of 17.9, 2026-12-05)
				{
					std::map<size_t, float> floodWater; // (the flooded land's level per tile)
					for (const FloodLand& f : FindFloodLand(terrain)) {
						const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
						if (x >= 0 && z >= 0 && x < (int)W && z < (int)H) {
							const auto [it, fresh] = floodWater.emplace((size_t)z * W + x, f.water);
							if (!fresh)
								it->second = std::max(it->second, f.water);
						}
					}
					auto drawnAt = [&](int tx, int tz) {
						return tx < 0 || tz < 0 || tx >= (int)W || tz >= (int)H ? -1 : (int)pins.drawn[(size_t)tz * W + tx];
					};
					for (int z = 0; z <= (int)H; z++)
						for (int x = 0; x <= (int)W; x++) {
							bool open = false, any = false, lip = false;
							float floodBase = -1e30f;
							for (int k = 0; k < 4; k++) {
								const int tx = x - 1 + (k & 1), tz = z - 1 + (k >> 1);
								const int d = drawnAt(tx, tz);
								if (d < 0)
									continue;
								if (d == 0 && !terrain->getTile(tx, tz)->fullOfWater)
									open = true;
								else if (d == 0) // (a fall's: its lip, below)
									lip = true;
								else if (d != 0)
									any = true;
								if (d == 2 || d == 3) { // (the flood's level at this corner of its tile)
									const size_t ti = (size_t)tz * W + tx;
									if (const auto fb = pins.floodBanks.find(ti); fb != pins.floodBanks.end()) {
										const int k4 = (x == tx ? (z == tz ? 0 : 3) : (z == tz ? 1 : 2));
										floodBase = std::max(floodBase, fb->second[k4]);
									}
									else if (const auto fl = floodWater.find(ti); fl != floodWater.end())
										floodBase = std::max(floodBase, fl->second);
								}
							}
							if ((!open && !lip) || !any)
								continue;
							float room = 1e6f;
							if (floodBase > -1e29f)
								room = std::max(terrain->getDrawnVertex(x, z) - floodBase - 0.1f, -1.5f);
							float base = -1e30f;
							for (int dz = -2; dz <= 1; dz++)
								for (int dx = -2; dx <= 1; dx++) {
									const int tx = x + dx, tz = z + dz;
									if (drawnAt(tx, tz) != 1)
										continue;
									const TerrainTile* tile = terrain->getTile(tx, tz);
									if (!tile->fullOfWater)
										continue;
									float sf = tile->waterLevel;
									if (tile->slopedWater)
										if (const float v = terrain->slopedSurfaceAt(std::clamp(x, tx, tx + 1), std::clamp(z, tz, tz + 1)); v != Terrain::NO_SLOPED_SURFACE)
											sf = v;
									base = std::max(base, sf);
								}
							// (at a fall only its lip, the ground there at the water above: risen, the
							// water's corner there had been let go out over the drop, a dark plate at the
							// top of a sea fall's sheet, the user's play test 11 of 17.9, 2026-12-05; not its
							// foot, whose pool rises with the flood)
							if (base > -1e29f && (open || terrain->getDrawnVertex(x, z) > base - 1.0f))
								room = std::min(room, std::max(terrain->getDrawnVertex(x, z) - base - 0.1f, 0.0f));
							if (room > 1e5f)
								continue;
							for (int dz = -4; dz <= 4; dz++)
								for (int dx = -4; dx <= 4; dx++) {
									const int cx = x + dx, cz = z + dz;
									if (cx < 0 || cz < 0 || cx > (int)W || cz > (int)H)
										continue;
									float& c = back[((size_t)cz * (W + 1) + cx) * 4 + 2];
									c = std::min(c, room + 0.3f * std::sqrt((float)(dx * dx + dz * dz)));
								}
						}
				}
				// (w: the flood's level round each corner, the highest of the flooded land within a tile of
				// it, with its share of the rise: VS_Lake keeps every water corner there at least at the
				// risen flood. A stream running through the flooded land had kept its own rise, metres
				// under the flood beside it, the flood's quads ending over it in walls along the tiles,
				// the user's play test 15 of 17.9, 2026-12-06: "Flood produces hard edges/staircases
				// again!"; encoded as the level + 1000 x the share in twentieths)
				{
					std::vector<float> landScale((size_t)W * H, 0.0f);
					for (const FloodLand& f : FindFloodLand(terrain)) {
						const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
						if (x >= 0 && z >= 0 && x < (int)W && z < (int)H)
							landScale[(size_t)z * W + x] = std::max(landScale[(size_t)z * W + x], f.riseScale);
					}
					for (int z = 0; z <= (int)H; z++)
						for (int x = 0; x <= (int)W; x++) {
							float best = -1e30f, scale = 0.0f;
							// (only a flood from this water: no higher than its surface at the corner; a
							// steep stream's flooded land up the slope had drowned it in a flat pool)
							const float sv = terrain->slopedSurfaceAt(x, z);
							for (int dz = -1; dz <= 0; dz++)
								for (int dx = -1; dx <= 0; dx++) {
									const int tx = x + dx, tz = z + dz;
									if (tx < 0 || tz < 0 || tx >= (int)W || tz >= (int)H)
										continue;
									const size_t ti = (size_t)tz * W + tx;
									if (pins.drawn[ti] != 2 || floodAt[ti] <= -1e29f || terrain->getTile(tx, tz)->fullOfWater)
										continue;
									if (sv != Terrain::NO_SLOPED_SURFACE && floodAt[ti] > sv + 0.5f)
										continue;
									if (floodAt[ti] > best)
										best = floodAt[ti], scale = landScale[ti];
								}
							back[((size_t)z * (W + 1) + x) * 4 + 3] = best > 0.0f && best < 999.0f && scale > 0.0f ? best + 1000.0f * std::round(std::min(scale, 1.0f) * 20.0f) : 0.0f;
						}
				}
				if (const char* bd = std::getenv("WKB_BACK_DUMP")) { // (tests: world x0 z0 x1 z1: each corner's backwater and cover)
					float a0, b0, a1, b1;
					if (sscanf(bd, "%f %f %f %f", &a0, &b0, &a1, &b1) == 4)
						for (int z = 0; z <= (int)H; z++)
							for (int x = 0; x <= (int)W; x++) {
								const float wx = (x - (int)terrain->edge) * 5.0f, wz = (z - (int)terrain->edge) * 5.0f;
								if (wx < a0 || wx > a1 || wz < b0 || wz > b1)
									continue;
								const size_t c = (size_t)z * (W + 1) + x;
								std::string tiles;
								for (int k = 0; k < 4; k++) {
									const int tx = x - 1 + (k & 1), tz = z - 1 + (k >> 1);
									if (tx < 0 || tz < 0 || tx >= (int)W || tz >= (int)H)
										continue;
									const TerrainTile* tt = terrain->getTile(tx, tz);
									char b[64];
									snprintf(b, sizeof b, " %c%d/%.2f", tt->fullOfWater ? (tt->slopedWater ? 'S' : 'W') : '-', (int)pins.drawn[(size_t)tz * W + tx], floodAt[(size_t)tz * W + tx]);
									tiles += b;
								}
								printf("BACK %.0f %.0f sv %.2f g %.2f back %.2f %.2f %.2f w %.2f cover %d %d %d%s\n", wx, wz, terrain->slopedSurfaceAt(x, z), terrain->getVertex(x, z),
									back[c * 4], back[c * 4 + 1], back[c * 4 + 2], back[c * 4 + 3], cover[c * 4], cover[c * 4 + 1], cover[c * 4 + 2], tiles.c_str());
							}
				}
				backwater = std::move(back);
				// a sloped river's corners lowered to the ground beyond its reach (Terrain::slopedCut), and
				// the land's corners next to them (the rings beside it: BankCut)
				std::vector<uint8_t> cut((size_t)(W + 1) * (H + 1), 0);
				if (!terrain->slopedCut.empty()) {
					auto byLevelWater = [&](int x, int z) {
						for (int k = 0; k < 4; k++)
							if (const TerrainTile* tt = terrain->getTile(x - 1 + (k & 1), z - 1 + (k >> 1)); tt && tt->fullOfWater && !tt->slopedWater)
								return true;
						return false;
					};
					// (each corner's own: how far its surface was lowered, or stands over the ground at
					// the stream's edge)
					std::vector<float> own((size_t)(W + 1) * (H + 1), 0.0f);
					std::vector<uint8_t> wetCorner(own.size(), 0);
					for (int z = 0; z <= (int)H; z++)
						for (int x = 0; x <= (int)W; x++) {
							bool edgeCorner = false, wet = false;
							for (int k = 0; k < 4; k++)
								if (const TerrainTile* tt = terrain->getTile(x - 1 + (k & 1), z - 1 + (k >> 1))) {
									edgeCorner = edgeCorner || !tt->fullOfWater;
									wet = wet || tt->fullOfWater;
								}
							wetCorner[(size_t)z * (W + 1) + x] = wet;
							const float sv = terrain->slopedSurfaceAt(x, z);
							if (sv == Terrain::NO_SLOPED_SURFACE || byLevelWater(x, z))
								continue;
							float v = terrain->slopedCut[(size_t)z * (W + 1) + x];
							// (and its corners at its edge standing over a metre above the ground: within
							// its reach, where the hillside falls away under it, its water had stood 3-4 m
							// up in the air there, walls down the slope)
							if (edgeCorner)
								v = std::max(v, sv - terrain->getVertex(x, z) - 0.8f);
							// (and its corners at the stream's edge on a cliff's lip, standing over the ground
							// there with the ground 6 m lower a corner on: beside a sea fall's sheet the
							// stream's water had ended over the lip in the air, a pale plate, the user's
							// play test 16 of 17.9, 2026-12-07: "floating sheets at the lip")
							if (edgeCorner && sv > terrain->getVertex(x, z) + 0.2f) {
								const int nx[4] = { x + 1, x - 1, x, x }, nz[4] = { z, z, z + 1, z - 1 };
								for (int k = 0; k < 4; k++)
									if (nx[k] >= 0 && nz[k] >= 0 && nx[k] <= (int)W && nz[k] <= (int)H && terrain->getVertex(nx[k], nz[k]) < terrain->getVertex(x, z) - 6.0f)
										v = std::max(v, 1.0f);
							}
							own[(size_t)z * (W + 1) + x] = v;
						}
					// (and a dry corner beside the stream whose bank is drawn smoothed lower than the
					// ground: the bank tile's water filled that hollow, apart from the stream, a pale
					// patch on the grass, the play test 15 of 17.9, 2026-12-07: "bank patches". Faded,
					// not lowered: its plane lowered had ended along the tile in a hard notch.)
					for (int z = 0; z <= (int)H; z++)
						for (int x = 0; x <= (int)W; x++) {
							const size_t c = (size_t)z * (W + 1) + x;
							const float sag = terrain->getVertex(x, z) - terrain->getDrawnVertex(x, z) - 0.2f;
							if (wetCorner[c] || sag <= 0 || byLevelWater(x, z))
								continue;
							bool beside = false;
							for (int dz = -1; dz <= 1 && !beside; dz++)
								for (int dx = -1; dx <= 1 && !beside; dx++)
									beside = terrain->slopedSurfaceAt(x + dx, z + dz) != Terrain::NO_SLOPED_SURFACE && wetCorner[(size_t)std::clamp(z + dz, 0, (int)H) * (W + 1) + std::clamp(x + dx, 0, (int)W)];
							if (beside)
								own[c] = std::max(own[c], sag * 8.0f);
						}
					// (the land's corners beside them as well: the rings round the stream, their corners
					// continued from its own, had hung down from them as dark triangles, the user's play
					// test 15 of 17.9, 2026-12-07: "triangle artifacts")
					for (int z = 0; z <= (int)H; z++)
						for (int x = 0; x <= (int)W; x++) {
							const size_t c = (size_t)z * (W + 1) + x;
							float v = own[c];
							if (!wetCorner[c] && !byLevelWater(x, z))
								for (int dz = -1; dz <= 1; dz++)
									for (int dx = -1; dx <= 1; dx++)
										if (x + dx >= 0 && z + dz >= 0 && x + dx <= (int)W && z + dz <= (int)H)
											v = std::max(v, own[(size_t)(z + dz) * (W + 1) + x + dx]);
							cut[c] = (uint8_t)std::lround(std::clamp(v / 8.0f, 0.0f, 1.0f) * 255.0f);
						}
				}
				bankCut = std::move(cut);
			}
		}
		if (MapDataCache::Enabled()) {
			MapDataCache::Entry e;
			e.put("sea", sea);
			e.put("flow", flow);
			e.put("coast", coast);
			e.put("regions", regions);
			e.put("rapids", rapids);
			e.put("field", field);
			e.put("halfWidth", halfWidth);
			e.put("floodCover", floodCover);
			e.put("backwater", backwater);
			e.put("bankCut", bankCut);
			if (!checkAgainst.parts.empty())
				MapDataCache::Compare("water maps", checkAgainst, e);
			else
				MapDataCache::Store("water maps", cacheKey, e, (SDL_GetTicksNS() - buildStart) / 1e6);
		}
	}
	put(floodCoverMap, "flood cover map", "floodCoverTexture", W + 1, H + 1, TEX_FORMAT_RGBA8_UNORM, 4, floodCover.data());
	// (the flood reach: worked out on every load, not kept in the map data cache: FindFloodLand is
	// kept per terrain, the walk is cheap)
	{
		// How far the water must rise before the flood reaches each flooded tile from its
		// river: the least, over the ways across the flooded land, of the highest ground on
		// the way over its water's level (a minimax walk from the tiles beside the rising
		// water). FindFloodLand spreads the flood's land over ground up to FLOOD_MAX_RISE over
		// the water, ridges too, and a hollow beyond a ridge had filled with the first
		// centimetres of rise, ponds on the high grass the river could not reach, the user's
		// play test 17 of 17.9, 2026-12-08, flood 7: "Water on the far side of a mountain"
		std::vector<float> need((size_t)W * H, 1e30f), lvlAt((size_t)W * H, 1e30f), gAt((size_t)W * H, 0.0f);
		for (const FloodLand& f : FindFloodLand(terrain)) {
			const int x = f.x + (int)terrain->edge, z = f.z + (int)terrain->edge;
			if (x >= 0 && z >= 0 && x < (int)W && z < (int)H)
				lvlAt[(size_t)z * W + x] = f.water, gAt[(size_t)z * W + x] = f.ground;
		}
		using Item = std::pair<float, size_t>;
		std::priority_queue<Item, std::vector<Item>, std::greater<Item>> open;
		const int ndx[4] = { 1, -1, 0, 0 }, ndz[4] = { 0, 0, 1, -1 };
		for (size_t i = 0; i < need.size(); i++) {
			if (lvlAt[i] > 1e29f)
				continue;
			const int x = (int)(i % W), z = (int)(i / W);
			for (int k = 0; k < 4; k++) {
				const int ax = x + ndx[k], az = z + ndz[k];
				// (from any water beside it, a sloped stream's too, as FindFloodLand spreads from
				// them: from the water that rises alone, the floods beside the streams had faded out)
				if (ax >= 0 && az >= 0 && ax < (int)W && az < (int)H && terrain->getTile(ax, az)->fullOfWater) {
					need[i] = std::max(0.0f, gAt[i] - lvlAt[i]);
					open.push({ need[i], i });
					break;
				}
			}
		}
		while (!open.empty()) {
			const auto [d, i] = open.top();
			open.pop();
			if (d > need[i])
				continue;
			const int x = (int)(i % W), z = (int)(i / W);
			for (int k = 0; k < 4; k++) {
				const int ax = x + ndx[k], az = z + ndz[k];
				if (ax < 0 || az < 0 || ax >= (int)W || az >= (int)H)
					continue;
				const size_t j = (size_t)az * W + ax;
				if (lvlAt[j] > 1e29f)
					continue;
				const float nd = std::max(d, gAt[j] - lvlAt[j]);
				if (nd < need[j])
					need[j] = nd, open.push({ nd, j });
			}
		}
		// per corner: the least of the flooded tiles round it
		const bool fieldWater = std::getenv("WKB_WATER_FIELD") || (terrain->waterDesign && !std::getenv("WKB_WATER_QUADS"));
		std::vector<float> corner((size_t)(W + 1) * (H + 1), fieldWater ? 0.0f : 20.0f); // (20: none, out of any flood's reach; the field: 0, reached on the CPU)
		for (uint32_t z = 0; z < H; z++)
			for (uint32_t x = 0; x < W; x++)
				// (the water field reaches its flood on the CPU, updateWaterField: none here, else water it
				// marks the flood's beyond the flood's land had faded out, the bed showing in blotches)
				if (const float v = std::getenv("WKB_NO_FLOOD_REACH") || std::getenv("WKB_WATER_FIELD") || (terrain->waterDesign && !std::getenv("WKB_WATER_QUADS")) ? 0.0f : std::min(need[(size_t)z * W + x], 20.0f); need[(size_t)z * W + x] < 1e29f) // (tests: WKB_NO_FLOOD_REACH, every flooded corner reached)
					for (int k = 0; k < 4; k++) {
						float& c = corner[(size_t)(z + (k >> 1)) * (W + 1) + x + (k & 1)];
						c = std::min(c, v);
					}
		put(floodReachMap, "flood reach map", "floodReachTexture", W + 1, H + 1, TEX_FORMAT_R32_FLOAT, 4, corner.data());
		{
			// (the water field: filled per frame, updateWaterField)
			const std::vector<float> zero((size_t)(W + 1) * (H + 1) * 4, -1e6f);
			put(waterFieldMap, "water field", "waterFieldTexture", W + 1, H + 1, TEX_FORMAT_RGBA32_FLOAT, 16, zero.data());
			waitWaterField();
			this->field.builtRise = -1e30f;
		}
	}
	put(backwaterMap, "backwater map", "backwaterTexture", W + 1, H + 1, TEX_FORMAT_RGBA32_FLOAT, 16, backwater.data());
	put(bankCutMap, "bank cut map", "bankCutTexture", W + 1, H + 1, TEX_FORMAT_R8_UNORM, 1, bankCut.data());
	put(rapidsMap, "rapids map", "rapidsTexture", W, H, TEX_FORMAT_RGBA8_UNORM, 4, rapids.data());
	put(coastMap, "coast distance map", "coastTexture", W, H, TEX_FORMAT_R8_UNORM, 1, coast.data());
	{
		// the wind field (neutral until the client's first build, uploaded in render)
		const std::vector<uint8_t> calm((size_t)W * H, 113);
		put(windShelterMap, "wind field shelter", "windShelter", W, H, TEX_FORMAT_R8_UNORM, 1, calm.data());
		windShelterRevision = ~0u;
	}
	put(waveRegions[0], "wave regions (1-4)", "waveRegions0", W, H, TEX_FORMAT_RGBA8_UNORM, 4, regionHalves[0].data());
	put(waveRegions[1], "wave regions (5-8)", "waveRegions1", W, H, TEX_FORMAT_RGBA8_UNORM, 4, regionHalves[1].data());
	{
		// the tide's map: none until the tides are on (TideParams.x 0)
		const std::vector<float> none((size_t)W * H * 2, -1e30f);
		std::vector<float> data = none;
		for (size_t i = 0; i < (size_t)W * H; i++)
			data[i * 2] = 0.0f;
		put(tideMap, "tide map", "tideTexture", W, H, TEX_FORMAT_RG32_FLOAT, 8, data.data());
		tideBuiltFrom = nullptr;
		tideSea.clear();
	}
	// the waters the wind's waves are worked out on (WindWaves.h): each tile land, fresh water or
	// a sea region's (its largest share)
	{
		const WaterDesign* design = terrain->waterDesign.get();
		waveWaters.width = (int)W;
		waveWaters.height = (int)H;
		waveWaters.regions = design ? std::clamp((int)design->seas.size(), 1, WaterDesign::MAX_SEA_REGIONS) : 1;
		waveWaters.kind.assign((size_t)W * H, 0);
		for (uint32_t z = 0; z < H; z++)
			for (uint32_t x = 0; x < W; x++) {
				const size_t t = (size_t)z * W + x;
				if (!terrain->getTile((int)x, (int)z)->fullOfWater)
					continue;
				if (!sea[t]) {
					waveWaters.kind[t] = 1;
					continue;
				}
				int best = 0;
				for (int r = 1; r < 8; r++)
					if (regions[t * 8 + r] > regions[t * 8 + best])
						best = r;
				waveWaters.kind[t] = (uint8_t)(2 + std::min(best, waveWaters.regions - 1));
			}
		waveField = WaveField();
	}
	put(riverField, "river coordinates", "riverTexture", W * RIVER_FIELD_RES, H * RIVER_FIELD_RES, TEX_FORMAT_RGBA32_FLOAT, 16, field.data());
	put(riverWidth, "river half width", "riverWidth", W * RIVER_FIELD_RES, H * RIVER_FIELD_RES, TEX_FORMAT_R32_FLOAT, 4, halfWidth.data());
	{
		const std::vector<uint8_t> rivulets = BuildRivulets(terrain, flow, sea);
		put(rivuletMap, "lake bed rivulets", "rivuletTexture", W * RIVULET_RES, H * RIVULET_RES, TEX_FORMAT_RGBA8_UNORM, 4, rivulets.data());
		std::vector<float> lakeLevel((size_t)W * H, -1e30f);
		for (uint32_t z = 0; z < H; z++)
			for (uint32_t x = 0; x < W; x++) {
				const TerrainTile* n = terrain->getTile(x, z);
				const size_t i = (size_t)z * W + x;
				if (n->fullOfWater && !n->slopedWater && !sea[i] && flow[i * 4 + 3] < 128)
					lakeLevel[i] = n->waterLevel;
			}
		put(lakeLevelMap, "lake levels", "lakeLevelTexture", W, H, TEX_FORMAT_R32_FLOAT, 4, lakeLevel.data());
	}

	writeWaves(device, ctx, terrain);
	printf("Water maps: all in %.0f ms\n", (SDL_GetTicksNS() - buildStart) / 1e6);
}

// The drawn tide map on the CPU too, for the falls into the sea (DiligentWaterfalls: their feet go
// down with the sea where they land, RenderTideAt)
static std::vector<float> s_renderTideFactor;
static std::vector<uint8_t> s_renderTideRegion;
static int s_renderTideW = 0, s_renderTideH = 0;
float RenderTideAt(int tx, int tz)
{
	if (!g_tide.on || tx < 0 || tz < 0 || tx >= s_renderTideW || tz >= s_renderTideH)
		return 0.0f;
	const size_t i = (size_t)tz * s_renderTideW + tx;
	return s_renderTideFactor[i] * g_tide.level[s_renderTideRegion[i] % TIDE_REGIONS];
}

// A sloped stream's banks: its water's edge a smooth line along its course. A stream is two or three
// corners of the 5 m tiles wide, and its water ended where its level met the ground between each two of
// them: the ground's unevenness from one corner to the next had stepped the edge in and out by a metre
// or two at every tile down the rapids (the user, 2026-12-24: "fix the rapids' banks"). How far out from
// its course the water ends now, the mean over the corners round (the stream keeps its own width), and
// the levels of the corners near that edge set so that the depth runs out evenly to it: a depth even in
// the distance from the course gives a straight edge across the tiles, whatever way the course runs.
// Not at level water, a flood or a fall, nor within a tile of them, eased in over the three beyond.
// (the levels alone, for drawing; tests: WKB_BANK_RAW, the banks as they were)
static void SmoothStreamBanks(const WaterFieldData& f, float rise, std::vector<float>& out)
{
	static const bool raw = std::getenv("WKB_BANK_RAW") != nullptr;
	if (raw || f.bank.empty())
		return;
	const int VW = (int)f.VW, VH = (int)f.VH;
	const size_t NC = (size_t)VW * VH;
	const float deepest = rise < 0 ? std::max(0.3f, 0.6f + rise) : 0.6f; // (a dry spell's trickle stays shallow)
	constexpr int REACH = 4; // corners: the round the edge's mean is taken over; and the easing's
	auto depth = [&](size_t c) { return out[c * 4] - f.ground[c]; };
	auto near = [&](size_t c) { return f.courseOut[c] < COURSE_NEAR - 0.5f; };
	// (the corners of the stream's own water, and how near other water, or a fall, lies to them)
	auto other = [&](size_t c) { return f.mesh[c] && (f.step[c] || (depth(c) > 0 && (f.level[c] || !near(c) || out[c * 4 + 1] > 0.01f))); };
	std::vector<float> ease(f.bank.size(), 0.0f);
	std::vector<uint8_t> own(NC, 0);
	for (size_t i = 0; i < f.bank.size(); i++) {
		const size_t c = f.bank[i];
		if (!f.mesh[c])
			continue;
		const int cx = (int)(c % VW), cz = (int)(c / VW);
		int nearest = REACH;
		for (int dz = -REACH + 1; dz < REACH; dz++)
			for (int dx = -REACH + 1; dx < REACH; dx++)
				if (const int r = std::max(std::abs(dx), std::abs(dz)); r < nearest && cx + dx >= 0 && cz + dz >= 0 && cx + dx < VW && cz + dz < VH && other((size_t)(cz + dz) * VW + cx + dx))
					nearest = r;
		ease[i] = std::clamp((nearest - 1) / 3.0f, 0.0f, 1.0f);
		own[c] = nearest > 1;
	}
	// where the water meets the ground between two corners: how far out from the course, kept at both
	std::vector<float> sum(NC, 0.0f), count(NC, 0.0f);
	for (const uint32_t c : f.bank) {
		if (!own[c])
			continue;
		const int cx = (int)(c % VW), cz = (int)(c / VW);
		for (int s = 0; s < 2; s++) {
			if (s == 0 ? cx + 1 >= VW : cz + 1 >= VH)
				continue;
			const size_t n = c + (s == 0 ? 1 : VW);
			const float a = depth(c), b = depth(n);
			if (!own[n] || (a > 0) == (b > 0))
				continue;
			const float e = std::clamp(f.courseOut[c] + (f.courseOut[n] - f.courseOut[c]) * a / (a - b), -1.0f, 9.0f);
			sum[c] += e;
			sum[n] += e;
			count[c]++;
			count[n]++;
		}
	}
	std::vector<float> level(f.bank.size());
	for (size_t i = 0; i < f.bank.size(); i++) {
		const size_t c = f.bank[i];
		level[i] = out[c * 4];
		if (ease[i] <= 0)
			continue;
		const int cx = (int)(c % VW), cz = (int)(c / VW);
		float edge = 0, weight = 0, wet = 0;
		int wets = 0;
		for (int dz = -REACH; dz <= REACH; dz++)
			for (int dx = -REACH; dx <= REACH; dx++) {
				if (cx + dx < 0 || cz + dz < 0 || cx + dx >= VW || cz + dz >= VH)
					continue;
				const size_t n = (size_t)(cz + dz) * VW + cx + dx;
				const float k = std::max(0.0f, 1.0f - std::sqrt((float)(dx * dx + dz * dz)) / (REACH + 0.5f));
				edge += sum[n] * k;
				weight += count[n] * k;
				if (std::abs(dx) <= 1 && std::abs(dz) <= 1 && own[n] && depth(n) > 0) {
					wet += out[n * 4];
					wets++;
				}
			}
		if (weight <= 0 || !wets)
			continue;
		edge /= weight;
		// (the course's half width isn't known here: the depth runs out by 0.12 m a metre, 0.6 m at
		// most in the middle. A corner lowered by 0.5 m at most, raised to 1.5 m over the water beside it at most)
		float d = std::clamp((edge - f.courseOut[c]) * 0.12f, -1.5f, deepest);
		if (f.boundary[c])
			d = std::min(d, -0.3f);
		const float want = std::clamp(f.ground[c] + d, level[i] - 0.5f, std::max(level[i], wet / wets + 1.5f));
		// (the deep middle of a river keeps its level: a metre and a half over its bed it is no edge)
		const float shallow = std::clamp((1.6f - depth(c)) / 0.8f, 0.0f, 1.0f);
		level[i] += (want - level[i]) * ease[i] * shallow;
	}
	for (size_t i = 0; i < f.bank.size(); i++)
		out[(size_t)f.bank[i] * 4] = level[i];
}

// The water field's levels at the rise now (WaterFieldData), uploaded to waterFieldTexture when the
// rise has moved by a centimetre. A corner without water at this rise takes the mean of its
// neighbours' with water, held 0.3 m under the ground; the field's outer corners always lie under
// the ground, so the water never ends in the air.
static void ComputeWaterField(const WaterFieldData& f, float rise, std::vector<float>& out)
{
	const auto fieldStart = std::chrono::steady_clock::now(); // (tests: the cost, with WKB_FIELD_CHECK)
	const int VW = (int)f.VW, VH = (int)f.VH;
	const size_t NC = (size_t)VW * VH;
	std::vector<float> w(NC, -1e30f), flood(NC, 0.0f), tide(NC, 0.0f);
	std::vector<float> ownLv(NC, -1e30f); // (each corner's own water, without the flood)
	// (tests: WKB_FIELD_TRACE="x z", the corner's values after each step, to find which one sets it)
	int traceX = -1, traceZ = -1;
	if (const char* t = std::getenv("WKB_FIELD_TRACE"))
		sscanf(t, "%d %d", &traceX, &traceZ);
	static const bool stageTimes = std::getenv("WKB_FIELD_CHECK") != nullptr;
	auto stageAt = std::chrono::steady_clock::now();
	auto trace = [&](const char* stage) {
		if (stageTimes) {
			const auto now = std::chrono::steady_clock::now();
			printf("FIELD STAGE rise %.2f %s: %.1f ms\n", rise, stage, std::chrono::duration<double, std::milli>(now - stageAt).count());
			stageAt = now;
		}
		if (traceX < 1 || traceZ < 1 || traceX + 1 >= VW || traceZ + 1 >= VH)
			return;
		for (int dz = 1; dz >= -1; dz--) {
			printf("FIELD TRACE rise %.2f %-6s z %d:", rise, stage, traceZ + dz);
			for (int dx = -1; dx <= 1; dx++) {
				const size_t c = (size_t)(traceZ + dz) * VW + traceX + dx;
				printf("  [w %.2f g %.2f fl %.2f own %.2f base %.2f flv %.2f]", w[c] < -1e29f ? -99.0f : w[c], f.ground[c], flood[c], ownLv[c] < -1e29f ? -99.0f : ownLv[c], f.base[c] < -1e29f ? -99.0f : f.base[c], f.flood[c] < -1e29f ? -99.0f : f.flood[c] + rise * f.floodShare[c]);
			}
			printf("\n");
		}
	};
	for (size_t c = 0; c < NC; c++) {
		if (!f.mesh[c])
			continue;
		float own = -1e30f;
		if (f.base[c] > -1e29f) {
			own = rise >= 0 ? f.base[c] + rise * f.share[c] : std::max(f.base[c] + rise * f.dshare[c], f.dryMin[c]);
			// (a river in a dry spell keeps a trickle, 0.25 m over its bed as drawn: sunk 0.3 m it had
			// shown only in the deepest spots of its bed, a chain of beads)
			if (rise < 0 && f.dryMin[c] > -1e29f)
				own = std::max(own, std::min(f.base[c], f.ground[c] + 0.25f));
			// (risen no higher than its lowest bank round the corner: over its banks, where no flood
			// spreads, it had ended along the tiles' sides in the air, the streams' heads)
			if (rise > 0) {
				const int cx = (int)(c % VW), cz = (int)(c / VW);
				float bank = 1e30f;
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						// (only banks the flood doesn't come over: a lake's shore under the flood had held
						// its corners at the old shore, a stepped line through the flood)
						// (nor a flood's level that lies under that bank's ground: a stream's spring on a
						// mountainside beside the valley's flood level 15 m under it had risen with no bank
						// and stood 3 m over its bed, a wall where it ended)
						if ((dx || dz) && nx >= 0 && nz >= 0 && nx < VW && nz < VH) {
							const size_t n = (size_t)nz * VW + nx;
							if (f.base[n] <= -1e29f && (f.flood[n] <= -1e29f || f.flood[n] + rise * f.floodShare[n] < f.ground[n] - 0.05f))
								bank = std::min(bank, f.ground[n]);
						}
					}
				if (bank < 1e29f)
					own = std::min(own, std::max(f.base[c], bank - 0.05f));
			}
		}
		// (no flood on the field's outer corners, pulled under the ground in the end anyway: there the
		// flood's thinning found no dry corner to start from and the peeling ate on through a flat
		// flood 2 m deep for its twelve rounds, stopping in a staircase, the flood at +2.4 m on
		// 3 Player Fallen City)
		const float fl = f.flood[c] > -1e29f && rise > 0 && !f.boundary[c] ? f.flood[c] + rise * f.floodShare[c] : -1e30f;
		ownLv[c] = own;
		w[c] = std::max(own, fl);
		if (fl > own + 0.01f)
			flood[c] = 1.0f;
		// (no mark of risen water of its own: the quads' fade of a risen stream into the flood's own
		// quads, FloodShore, by the flood's cover, had faded a mountain stream far from any flood out to
		// a faint brown film at +2.4 m; the field is one surface)
		tide[c] = own > -1e29f ? 1.0f : 0.0f;
	}
	trace("first");
	// (a stream's corner on a slope: its bed falls 0.25 m or more to a stream corner beside it)
	std::vector<uint8_t> slopedOwn(NC, 0);
	for (size_t c = 0; c < NC; c++) {
		if (f.base[c] <= -1e29f)
			continue;
		const int cx = (int)(c % VW), cz = (int)(c / VW);
		for (int dz = -1; dz <= 1 && !slopedOwn[c]; dz++)
			for (int dx = -1; dx <= 1; dx++) {
				const int nx = cx + dx, nz = cz + dz;
				if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
					continue;
				const size_t n = (size_t)nz * VW + nx;
				if (f.base[n] > -1e29f && std::abs(f.base[n] - f.base[c]) >= 0.25f) {
					slopedOwn[c] = 1;
					break;
				}
			}
	}
	// (a flood can't stand at the edge of a drop: a flood corner beside one without water whose ground
	// lies 0.3 m and more under it is peeled off, again until none is left; a strip of flood along a
	// stream's head on a mountainside had hung there as a plate over the slope, its edge dropping to
	// the ground along the tiles)
	// (round by round, each one looking only round the corners peeled in the last: twelve sweeps over
	// every corner had taken 60 ms)
	if (rise > 0) {
		auto hangsAt = [&](size_t c) {
			if (flood[c] < 1.0f || w[c] <= -1e29f || (f.base[c] > -1e29f && w[c] <= ownLv[c] + 0.01f))
				return false;
			const int cx = (int)(c % VW), cz = (int)(c / VW);
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int nx = cx + dx, nz = cz + dz;
					if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
						continue;
					const size_t n = (size_t)nz * VW + nx;
					// (a corner whose own water lies under its ground counts as dry: a stream's corner
					// sunk in its bed had not, and the flood had hung over it; and only where the ground
					// falls away from it: on flat land a deep flood hung over each corner peeled before
					// it, and the peeling ran on across the plain for all its rounds, stopping in a
					// staircase, the flood at +2.4 m on 3 Player Fallen City)
					if ((w[n] <= -1e29f || w[n] < f.ground[n] - 0.05f) && f.ground[n] < w[c] - 0.3f && f.ground[n] < f.ground[c] - 0.3f)
						return true;
				}
			return false;
		};
		std::vector<size_t> look, peel;
		for (size_t c = 0; c < NC; c++)
			if (flood[c] >= 1.0f && w[c] > -1e29f)
				look.push_back(c);
		std::vector<uint8_t> seen(NC, 0);
		for (int pass = 0; pass < 12 && !look.empty(); pass++) {
			peel.clear();
			for (const size_t c : look)
				if (hangsAt(c))
					peel.push_back(c);
			if (peel.empty())
				break;
			// (a corner with water of its own keeps that, the flood's level taken off it: a stream's
			// corner under the sim's flood level had stood 3.6 m over its bed beside a dry bank, a wall)
			for (const size_t c : peel) {
				w[c] = ownLv[c];
				flood[c] = 0.0f;
				if (w[c] <= -1e29f)
					tide[c] = 0.0f;
			}
			look.clear();
			for (const size_t c : peel) {
				const int cx = (int)(c % VW), cz = (int)(c / VW);
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if (nx < 0 || nz < 0 || nx >= VW || nz >= VH)
							continue;
						const size_t n = (size_t)nz * VW + nx;
						if (seen[n] != pass + 1) {
							seen[n] = (uint8_t)(pass + 1);
							look.push_back(n);
						}
					}
			}
		}
	}
	trace("peel");
	// the flood on at its level over the field's corners without water whose ground lies under it
	// (BuildWaterField grew the field there): it ends where it meets the ground, not along a tile's
	// side (the user's play test 18 of 17.9: the flood's edge in straight lines and staircases)
	// (the flood thins out to the ground inside its own land, FindFloodLand's, as the sim's: from the
	// land round it, 0.3 m a tile up from the ground there, give or take 0.1 m by a fixed noise; where
	// that land lay lower than the flood, the flood had ended over it along the tiles' sides, a
	// straight or a diagonal cut; drawn on beyond its land it showed water where units walk dry)
	if (rise > 0) {
		std::vector<float> cap(NC, 1e30f);
		std::priority_queue<std::pair<float, size_t>, std::vector<std::pair<float, size_t>>, std::greater<>> queue;
		for (size_t c = 0; c < NC; c++)
			if (f.mesh[c] && (w[c] <= -1e29f || w[c] < f.ground[c] - 0.05f)) { // (dry, or its water, a flood's too, under its ground)
				cap[c] = f.ground[c] - 0.1f;
				queue.push({ cap[c], c });
			}
		auto noise = [](size_t c) { uint32_t h = (uint32_t)c * 2654435761u; h ^= h >> 15; h *= 2246822519u; h ^= h >> 13; return (h & 1023) / 1023.0f * 0.2f - 0.1f; };
		while (!queue.empty()) {
			const auto [cv, c] = queue.top();
			queue.pop();
			if (cv > cap[c] + 1e-4f)
				continue;
			const int cx = (int)(c % VW), cz = (int)(c / VW);
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int nx = cx + dx, nz = cz + dz;
					if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
						continue;
					const size_t n = (size_t)nz * VW + nx;
					// (also over corners with water of their own under the flood, the sea's shallow edge
					// dry until the flood came: skipped, the sea's flood had ended over a flat coastal plain
					// 2.4 m deep in a staircase along the tiles, the flood at +2.4 m on 3 Player Fallen City)
					if (flood[n] < 1.0f || (f.base[n] > -1e29f && w[n] <= ownLv[n] + 0.01f))
						continue;
					const float nv = cv + (dx && dz ? 0.42f : 0.3f) + noise(n) * 0.5f;
					if (nv < cap[n] - 1e-4f && nv < w[n]) {
						cap[n] = nv;
						queue.push({ nv, n });
					}
				}
		}
		for (size_t c = 0; c < NC; c++)
			if (flood[c] >= 1.0f && cap[c] < w[c]) {
				w[c] = f.base[c] > -1e29f ? std::max(cap[c], ownLv[c]) : cap[c];
				if (w[c] <= ownLv[c] + 0.01f)
					flood[c] = 0.0f;
			}
		// (the flood's surface smoothed over its own corners: its levels by the sim's tiles and the
		// thinning's noise had stepped 0.5 to 1 m from corner to corner, and where it lay shallow over a
		// bank the ground showed through it in blotches with stepped edges, the flood at +1.5 m in
		// 17.9's view of 3 Player Fallen City, 2026-12-11)
		for (int pass = 0; pass < 6; pass++) {
			std::vector<float> soft = w;
			for (int cz = 1; cz + 1 < VH; cz++)
				for (int cx = 1; cx + 1 < VW; cx++) {
					const size_t c = (size_t)cz * VW + cx;
					if (flood[c] < 1.0f || f.base[c] > -1e29f || w[c] <= -1e29f)
						continue;
					float sum = w[c] * 2.0f, wt = 2.0f;
					for (int dz = -1; dz <= 1; dz++)
						for (int dx = -1; dx <= 1; dx++) {
							const size_t k = (size_t)(cz + dz) * VW + cx + dx;
							if ((!dx && !dz) || flood[k] < 1.0f || f.base[k] > -1e29f || w[k] <= -1e29f)
								continue;
							const float kw = dx && dz ? 0.7f : 1.0f;
							sum += w[k] * kw;
							wt += kw;
						}
					soft[c] = sum / wt;
				}
			w.swap(soft);
		}
	}
	trace("taper");
	// (only the flood that water joins to its river, over the ground: FindFloodLand's land reaches
	// over ground up to 2 m over the river, so a hollow beside it at the risen level had stood as a
	// lone sheet with grass between, joined to the river only under the ground, the user's play test
	// 18 of 17.9, 2026-12-12: "Why is there flood water without a connection of water to the river?".
	// From the corners with water of their own over the ground, on through flood corners whose water
	// stands over their ground; a flood corner not reached keeps only its own water, as a dry one.)
	if (rise > 0) {
		auto wet = [&](size_t c) { return w[c] > -1e29f && w[c] > f.ground[c] + 0.02f; };
		std::vector<uint8_t> joined(NC, 0);
		std::vector<size_t> front;
		for (size_t c = 0; c < NC; c++)
			if (ownLv[c] > -1e29f && ownLv[c] > f.ground[c] - 0.05f) {
				joined[c] = 1;
				front.push_back(c);
			}
		while (!front.empty()) {
			const size_t c = front.back();
			front.pop_back();
			const int cx = (int)(c % VW), cz = (int)(c / VW);
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int nx = cx + dx, nz = cz + dz;
					if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
						continue;
					const size_t n = (size_t)nz * VW + nx;
					if (!joined[n] && flood[n] >= 1.0f && wet(n)) {
						joined[n] = 1;
						front.push_back(n);
					}
				}
		}
		int cut = 0;
		for (size_t c = 0; c < NC; c++)
			if (flood[c] >= 1.0f && !joined[c] && w[c] > ownLv[c] + 0.01f) {
				// (the edge of a joined flood, its corner under the ground, stays: the shore runs
				// between it and its wet neighbour)
				bool besideJoined = false;
				const int cx = (int)(c % VW), cz = (int)(c / VW);
				for (int dz = -1; dz <= 1 && !besideJoined; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if (nx < 0 || nz < 0 || nx >= VW || nz >= VH)
							continue;
						const size_t n = (size_t)nz * VW + nx;
						if (joined[n]) { // (a stream's own corner too: its edge runs down to this one)
							besideJoined = true;
							break;
						}
					}
				if (besideJoined && !wet(c))
					continue;
				w[c] = ownLv[c];
				flood[c] = 0.0f;
				if (w[c] <= -1e29f)
					tide[c] = 0.0f;
				cut++;
			}
		if (stageTimes)
			printf("FIELD LONE rise %.2f: %d flood corners not joined to their river by water, dried\n", rise, cut);
	}
	trace("joined");
	// (a stream backs up behind risen water beside it: no more than 0.75 m a tile under it, beyond the
	// fall of the ground between, and no higher than its banks the flood doesn't reach; risen by its
	// own share only, it had lain metres under the risen lake at its mouth, a step between them)
	// (one propagation from the highest water down, each corner raised at most to its cap: forty
	// sweeps over every corner had taken 200 ms at +2.4 m, a stall each centimetre the flood rose)
	if (rise > 0) {
		auto isBank = [&](size_t n) { return f.base[n] <= -1e29f && (f.flood[n] <= -1e29f || w[n] <= -1e29f || w[n] < f.ground[n] - 0.05f); };
		std::vector<float> capUp(NC, -1e30f);
		std::priority_queue<std::pair<float, size_t>> up;
		for (size_t c = 0; c < NC; c++) {
			if (w[c] <= -1e29f || f.step[c] || f.base[c] <= -1e29f)
				continue;
			const int cx = (int)(c % VW), cz = (int)(c / VW);
			float bank = 1e30f;
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int nx = cx + dx, nz = cz + dz;
					// (a bank: a corner of no water of its own that stays dry, the flood thinned or peeled
					// off it too: banks with a flood level had not counted, and a stream on a mountainside
					// had backed up 4 m over its bed between dry banks, a wall at its edges)
					if ((dx || dz) && nx >= 0 && nz >= 0 && nx < VW && nz < VH && isBank((size_t)nz * VW + nx))
						bank = std::min(bank, f.ground[(size_t)nz * VW + nx]);
				}
			capUp[c] = bank < 1e29f ? std::max(w[c], bank - 0.05f) : 1e30f;
		}
		// (the sources: only water that can raise a stream's corner beside it)
		for (size_t c = 0; c < NC; c++) {
			if (w[c] <= -1e29f || f.step[c])
				continue;
			const int cx = (int)(c % VW), cz = (int)(c / VW);
			bool lifts = false;
			for (int dz = -1; dz <= 1 && !lifts; dz++)
				for (int dx = -1; dx <= 1 && !lifts; dx++) {
					const int nx = cx + dx, nz = cz + dz;
					if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
						continue;
					const size_t n = (size_t)nz * VW + nx;
					lifts = f.base[n] > -1e29f && w[n] > -1e29f && !f.step[n] && f.share[n] > 0.0f && capUp[n] > w[n] + 0.005f && w[c] - 1.06f - std::max(0.0f, f.ground[c] - f.ground[n]) > w[n] + 0.005f;
				}
			if (lifts)
				up.push({ w[c], c });
		}
		while (!up.empty()) {
			const auto [lv, c] = up.top();
			up.pop();
			if (lv < w[c] - 1e-4f)
				continue;
			const int cx = (int)(c % VW), cz = (int)(c / VW);
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					const int nx = cx + dx, nz = cz + dz;
					if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
						continue;
					const size_t n = (size_t)nz * VW + nx;
					// (nor water that takes no rise, the sea's: its corners on a cliff's wall beside a sea
					// fall had been raised toward the flooded river on its top, 4 to 13 m over the sea, and
					// the slopes down from them cut out of the wall as teal fins, the user's play test 18
					// of 17.9, 2026-12-13)
					if (f.base[n] <= -1e29f || w[n] <= -1e29f || f.step[n] || f.share[n] <= 0.0f)
						continue;
					const float cand = std::min(capUp[n], lv - (dx && dz ? 1.06f : 0.75f) - std::max(0.0f, f.ground[c] - f.ground[n]));
					if (cand > w[n] + 0.005f) {
						w[n] = cand;
						up.push({ cand, n });
					}
				}
		}
	}
	trace("backup");
	// (the flood's surface falls at most 0.75 m a tile to the water beside it, beyond the rise of the
	// ground between: where the flood stood metres over a stream beside it, its flood levels from the
	// level water above, it had ended over the stream in a wall; eased down to it, under the ground
	// where it must)
	if (rise > 0)
		for (int pass = 0; pass < 40; pass++) {
			bool changed = false;
			for (size_t c = 0; c < NC; c++) {
				// (and a stream's or lake's own rise, down to its level as drawn at most, not at a fall's
				// step: a stream risen 2.4 m by its share had stood 2 m over the lower flood beside it, a
				// wall along its side, the flood at +2.4 m on 3 Player Fallen City)
				const bool own = f.base[c] > -1e29f;
				if (w[c] <= -1e29f || (own ? f.step[c] || w[c] <= f.base[c] + 0.01f : flood[c] < 1.0f))
					continue;
				const int cx = (int)(c % VW), cz = (int)(c / VW);
				float lv = w[c];
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
							continue;
						const size_t n = (size_t)nz * VW + nx;
						// (for a stream's or lake's own rise, a stream's corner beside it counts at its ground
						// where its water lies under it: a spring's pool risen 1.2 m had stood 1.75 m over the
						// trickle leaving it, its face dropping along the tile's side)
						const bool sunkOwn = own && f.base[n] > -1e29f && w[n] > -1e29f && w[n] < f.ground[n] + 0.05f;
						if (w[n] <= -1e29f || (w[n] < f.ground[n] + 0.05f && !sunkOwn) || (own && f.step[n]))
							continue;
						lv = std::min(lv, std::max(w[n], sunkOwn ? f.ground[n] : w[n]) + (dx && dz ? 1.06f : 0.75f) + std::max(0.0f, f.ground[c] - f.ground[n]));
					}
				if (own)
					lv = std::max(lv, f.base[c]);
				if (lv < w[c] - 0.005f) {
					w[c] = lv;
					changed = true;
				}
			}
			if (!changed)
				break;
		}
	trace("ease");
	// (water standing level with the flood beside it is the flood's sheet, its look too; and the
	// flood's share blurred over the corners round it: by its own water's look inside the flood, a
	// stream's corridor and a lake's old edge had shown as tile-stepped strips and an L of sand, the
	// play test 18 of 17.9, 2026-12-11)
	if (rise > 0) {
		{
			const std::vector<float> was = flood; // (one corner on from the flood's own: in place it had run across a whole lake)
			for (size_t c = 0; c < NC; c++) {
				if (was[c] >= 1.0f || w[c] <= -1e29f)
					continue;
				const int cx = (int)(c % VW), cz = (int)(c / VW);
				for (int dz = -1; dz <= 1 && flood[c] < 1.0f; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
							continue;
						const size_t n = (size_t)nz * VW + nx;
						if (was[n] >= 1.0f && w[n] > -1e29f && std::abs(w[n] - w[c]) < 0.3f) {
							flood[c] = 1.0f;
							break;
						}
					}
			}
		}
		for (int pass = 0; pass < 2; pass++) {
			std::vector<float> soft = flood;
			for (int cz = 1; cz + 1 < VH; cz++)
				for (int cx = 1; cx + 1 < VW; cx++) {
					const size_t c = (size_t)cz * VW + cx;
					if (!f.mesh[c] || w[c] <= -1e29f)
						continue;
					float sum = 0;
					int n = 0;
					for (int dz = -1; dz <= 1; dz++)
						for (int dx = -1; dx <= 1; dx++) {
							const size_t k = (size_t)(cz + dz) * VW + cx + dx;
							if (w[k] > -1e29f) {
								sum += flood[k];
								n++;
							}
						}
					soft[c] = sum / n;
				}
			flood.swap(soft);
		}
	}
	trace("merge");
	out.assign(NC * 4, 0.0f);
	for (int cz = 0; cz < VH; cz++)
		for (int cx = 0; cx < VW; cx++) {
			const size_t c = (size_t)cz * VW + cx;
			float lv = w[c];
			if (f.mesh[c] && lv <= -1e29f) {
				float sum = 0;
				int n = 0;
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if ((dx || dz) && nx >= 0 && nz >= 0 && nx < VW && nz < VH && w[(size_t)nz * VW + nx] > -1e29f) {
							sum += w[(size_t)nz * VW + nx];
							n++;
						}
					}
				lv = n ? std::min(sum / n, f.ground[c] - 0.3f) : f.ground[c] - 1.0f;
			}
			// (a corner whose water lies deep under its ground, beside water that shows: up to just under
			// its ground, so the water meets the ground across the tile; a flood's level 20 m down beside a
			// stream's spring had pulled its surface into the ground within the tile, the spring ending in
			// a square box along the tiles' sides, the flood at +2.4 m on 3 Player Fallen City)
			else if (f.mesh[c] && lv < f.ground[c] - 0.3f) {
				float sum = 0;
				int n = 0;
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
							continue;
						const size_t k = (size_t)nz * VW + nx;
						if (w[k] > f.ground[k] + 0.02f && !f.step[k]) {
							sum += w[k];
							n++;
						}
					}
				if (n && !f.step[c])
					lv = std::max(lv, std::min(sum / n, f.ground[c] - 0.3f));
			}
			// (the field's outer corners under the ground, so no water ends in the air at the map's edge;
			// not the sea's own water 3 m and more deep, which runs on past the edge, the tide with it:
			// pulled 12 m down to the sea bed, the last tile's surface had stood steep and faded out, the
			// sand showing through in a dotted line along the edge, the user's play test 18 of 17.9,
			// 2026-12-12: "During very low tide there is still this rather ugly land border in oceans")
			// (a corner part way down a fall's face, its water a metre and more under one neighbour's and
			// over another's, under the ground: the fall's sheet is its water there. The stream's surface
			// carried down the face between the lip's level and the foot's had stood out of it where the
			// rock bulged, a dark spike through the sheet and a slope beside its foot, the user's play
			// test 18 of 17.9, 2026-12-13: "still holes in the waterfall")
			if (f.step[c] && lv > -1e29f) {
				bool above = false, below = false;
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
							continue;
						const float wn = w[(size_t)nz * VW + nx];
						if (wn <= -1e29f)
							continue;
						above = above || wn > lv + 1.0f;
						below = below || wn < lv - 1.0f;
					}
				if (above && below)
					lv = std::min(lv, f.ground[c] - 0.3f);
			}
			// (nor water standing over a cliff's edge: a corner with 2 m and more of water over its ground,
			// beside water 3 m and more lower over ground 3 m and more lower, the cliff falling away there.
			// A sea fall's river corner beside its sheet, its ground part way down the face, had stood
			// 3.4 m over it, a flat plate jutting out over the cliff, the user's play test 18 of 17.9,
			// 2026-12-13, H5; the sheet pours the water down)
			if (lv > -1e29f && lv - f.ground[c] > 2.0f) {
				bool cliff = false;
				for (int dz = -1; dz <= 1 && !cliff; dz++)
					for (int dx = -1; dx <= 1; dx++) {
						const int nx = cx + dx, nz = cz + dz;
						if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
							continue;
						const size_t k = (size_t)nz * VW + nx;
						if (w[k] > -1e29f && w[k] < lv - 3.0f && f.ground[k] < f.ground[c] - 3.0f) {
							cliff = true;
							break;
						}
					}
				if (cliff)
					lv = std::min(lv, f.ground[c] - 0.3f);
			}
			const bool seaEdge = f.boundary[c] && f.base[c] > -1e29f && tide[c] > 0 && flood[c] < 0.5f && lv - f.ground[c] >= 3.0f;
			// (nor any water at the terrain's own edge with far land beyond it: the first ring's water goes
			// on there at the same level, over the same bed. Pulled under the bed, a channel 3 m deep had
			// its last tile's water missing, a straight strip of sand across it, the user's play test of
			// 2026-12-21)
			const bool runsOn = f.farLand && f.boundary[c] && f.base[c] > -1e29f && flood[c] < 0.5f
				&& (cx == 0 || cz == 0 || cx == VW - 1 || cz == VH - 1);
			if (f.boundary[c] && !seaEdge && !runsOn)
				lv = std::min(lv, f.ground[c] - 0.3f);
			if (!f.mesh[c])
				lv = f.ground[c] - 1.0f;
			out[c * 4] = lv;
			out[c * 4 + 1] = flood[c];
			out[c * 4 + 2] = f.ground[c];
			out[c * 4 + 3] = f.boundary[c] && !seaEdge && !runsOn ? 0.0f : tide[c];
		}
	SmoothStreamBanks(f, rise, out);
	// (tests: WKB_FIELD_WET="x0 z0 x1 z1", corners: those whose water shows over the ground there)
	if (const char* fw = std::getenv("WKB_FIELD_WET")) {
		int b[4];
		if (sscanf(fw, "%d %d %d %d", &b[0], &b[1], &b[2], &b[3]) == 4)
			for (int cz = std::max(b[1], 0); cz <= std::min(b[3], VH - 1); cz++)
				for (int cx = std::max(b[0], 0); cx <= std::min(b[2], VW - 1); cx++) {
					const size_t c = (size_t)cz * VW + cx;
					if (f.mesh[c] && out[c * 4] > f.ground[c] + 0.02f)
						printf("FIELD WET rise %.2f at %d %d (world %.0f %.0f): water %.2f ground %.2f own %.2f base %.2f flood %.2f share %.2f step %d\n", rise, cx, cz,
							(cx - f.edge) * 5.0f, (cz - f.edge) * 5.0f, out[c * 4], f.ground[c], ownLv[c] < -1e29f ? -99.0f : ownLv[c],
							f.base[c] < -1e29f ? -99.0f : f.base[c], f.flood[c] < -1e29f ? -99.0f : f.flood[c], f.floodShare[c], (int)f.step[c]);
				}
	}
	if (std::getenv("WKB_FIELD_CHECK"))
		printf("FIELD TIME rise %.2f: %.2f ms for %d x %d corners\n", rise, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - fieldStart).count(), VW, VH);
	// (tests: WKB_FIELD_CHECK: the field's faults at this rise. "BOUNDARY" an outer corner over the
	// ground (the water would end in the air), "WALL" a side of a tile whose two corners both show
	// over the ground with a step of 1.5 m or more between them, not beside a fall's sheet)
	if (std::getenv("WKB_FIELD_CHECK")) {
		int boundary = 0, walls = 0, skirts = 0, plates = 0;
		for (int cz = 0; cz < VH; cz++)
			for (int cx = 0; cx < VW; cx++) {
				const size_t c = (size_t)cz * VW + cx;
				if (!f.mesh[c])
					continue;
				const float d = out[c * 4] - f.ground[c];
				// ("PLATE": water standing 0.5 m and more, beyond the fall of the ground, over a sloped
				// stream's corner beside it, both over their ground: a flood's flat plate across a stream's
				// slope)
				// (the flood's corners only: a stream's own cascade is its own)
				if (d > 0.05f && !f.step[c] && out[c * 4 + 1] >= 0.5f && (f.base[c] <= -1e29f || out[c * 4] > ownLv[c] + 0.3f))
					for (int dz = -1; dz <= 1; dz++)
						for (int dx = -1; dx <= 1; dx++) {
							const int nx = cx + dx, nz = cz + dz;
							if ((!dx && !dz) || nx < 0 || nz < 0 || nx >= VW || nz >= VH)
								continue;
							const size_t n = (size_t)nz * VW + nx;
							if (slopedOwn[n] && !f.step[n] && out[n * 4] > f.ground[n] + 0.05f && out[c * 4] - out[n * 4] >= 0.5f + std::max(0.0f, f.ground[c] - f.ground[n]) && plates++ < 400)
								printf("FIELD PLATE rise %.2f at %d %d - %d %d (world %.0f %.0f): %.2f m\n", rise, cx, cz, nx, nz, (cx - f.edge) * 5.0f, (cz - f.edge) * 5.0f, out[c * 4] - out[n * 4]);
						}
				if (f.boundary[c] && !(f.farLand && (cx == 0 || cz == 0 || cx == VW - 1 || cz == VH - 1)) && d > -0.05f && d < 3.0f && boundary++ < 400)
					printf("FIELD BOUNDARY rise %.2f at %d %d (world %.0f %.0f): %.2f over the ground\n", rise, cx, cz, (cx - f.edge) * 5.0f, (cz - f.edge) * 5.0f, d);
				for (int s = 0; s < 2; s++) {
					const int nx = cx + (s == 0), nz = cz + (s == 1);
					if (nx >= VW || nz >= VH)
						continue;
					const size_t n = (size_t)nz * VW + nx;
					if (!f.mesh[n] || f.step[c] || f.step[n])
						continue;
					const float dn = out[n * 4] - f.ground[n];
					// (the water itself stepping, more than the ground under it: a stream down a slope
					// follows its ground, a lake over a steep bed is level)
					const float dw = out[c * 4] - out[n * 4];
					const float stepH = std::abs(dw) >= 1.5f ? std::abs(dw - (f.ground[c] - f.ground[n])) + 0.5f : 0.0f;
					// (a skirt: water over the ground at one corner, pulled under it at the next, the
					// water's edge along the tile's side)
					// (counted only where the water's face tilts by 0.3 m or more before it meets the ground
					// along the side: a water falling a little to a bank rising steeply is a shore)
					const float wetDrop = d * dn < 0.0f ? std::abs(dw) * std::max(d, dn) / (std::abs(d) + std::abs(dn)) : 0.0f;
					// (any side, whatever the corner under the ground holds: a flood's level deep under it
					// had not been counted, and a spring had ended in a square box)
					// (and falling steeper than its ground: a stream running down its slope is no skirt)
					const bool steeper = std::abs(dw) - std::abs(f.ground[c] - f.ground[n]) >= 1.0f;
					if (wetDrop >= 0.3f && steeper && !f.boundary[c] && !f.boundary[n] && ((d > 0.3f && dn < -0.25f) || (dn > 0.3f && d < -0.25f)) && skirts++ < 400)
						printf("FIELD SKIRT rise %.2f at %d %d - %d %d (world %.0f %.0f)\n", rise, cx, cz, nx, nz, (cx - f.edge) * 5.0f, (cz - f.edge) * 5.0f);
					if (d > 0.05f && dn > 0.05f && stepH >= 1.5f && walls++ < 400)
						printf("FIELD WALL rise %.2f at %d %d - %d %d (world %.0f %.0f): %.2f m\n", rise, cx, cz, nx, nz, (cx - f.edge) * 5.0f, (cz - f.edge) * 5.0f, stepH);
				}
			}
		printf("FIELD CHECK rise %.2f: %d boundary corners over the ground, %d walls, %d skirts, %d plates\n", rise, boundary, walls, skirts, plates);
	}
	if (const char* dump = std::getenv("WKB_FIELD_DUMP")) {
		char path[512];
		snprintf(path, sizeof path, "%s.bin", dump);
		if (FILE* fp = fopen(path, "wb")) {
			const uint32_t hdr[2] = { f.VW, f.VH };
			fwrite(hdr, 4, 2, fp);
			fwrite(out.data(), 4, out.size(), fp);
			fwrite(f.mesh.data(), 1, f.mesh.size(), fp);
			fclose(fp);
			printf("Water field dumped: %s\n", path);
		}
	}
}

void DiligentEnhancedTerrainRenderer::Impl::updateWaterField(IDeviceContext* ctx, float rise)
{
	WaterFieldData& f = field;
	if (!f.on || !waterFieldMap)
		return;
	auto upload = [&]() {
		TextureSubResData sub{ f.out.data(), (Uint64)f.VW * 16 };
		ctx->UpdateTexture(waterFieldMap, 0, 0, Box{ 0, f.VW, 0, f.VH }, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	};
	if (fieldJob.valid() && fieldJob.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
		fieldJob.get();
		f.out.swap(fieldJobOut);
		upload();
	}
	if (fieldJob.valid() || std::abs(rise - f.builtRise) < 0.01f)
		return;
	f.builtRise = rise;
	// (at once: the first field, and in tests, whose shots and checks want the field at its level)
	static const bool atOnce = std::getenv("WKB_FIELD_CHECK") || std::getenv("WKB_LEVEL_NOW") || std::getenv("WKB_FIELD_SYNC");
	if (atOnce || f.out.empty()) {
		ComputeWaterField(f, rise, f.out);
		upload();
		return;
	}
	fieldJob = std::async(std::launch::async, [this, rise]() { ComputeWaterField(field, rise, fieldJobOut); });
}

void DiligentEnhancedTerrainRenderer::Impl::buildTideMap(IDeviceContext* ctx, Terrain* terrain)
{
	// the renderer's terrain's own tiles (Extend map's copy is larger), the client's ranges and lags
	tideBuiltFrom = g_tide.map.get();
	TideMap m = BuildTideMap(terrain, EnvironmentSettings(), g_tide.map.get(), &tideSea);
	const uint32_t W = terrain->width, H = terrain->height;
	// (a river's course run on out into the sea, 1.5 tiles and more from the land, at the sea's level
	// and joined to it, takes the sea's whole tide, drawn only: up the estuary's four tiles of fading
	// tide, the course's water 200 m out from a delta's mouth had stood over the fallen sea in a V with
	// straight edges, lighter and clearer, the user's play test 18 of 17.9, W13)
	if (m.width == (int)W && m.height == (int)H && m.region.size() == (size_t)W * H) {
		const std::vector<uint8_t> coast = BuildCoastDistance(terrain);
		std::vector<int> open;
		for (uint32_t i = 0; i < W * H; i++)
			if (m.factor[i] > 0.0f && terrain->getTile((int)(i % W), (int)(i / W))->fullOfWater)
				open.push_back((int)i);
		while (!open.empty()) {
			const int i = open.back();
			open.pop_back();
			const int x = i % (int)W, z = i / (int)W;
			const float lv = terrain->getTile(x, z)->waterLevel;
			const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
			for (const auto& q : nb) {
				if (q[0] < 0 || q[1] < 0 || q[0] >= (int)W || q[1] >= (int)H)
					continue;
				const int j = q[1] * (int)W + q[0];
				const TerrainTile* n = terrain->getTile(q[0], q[1]);
				if (m.factor[j] >= m.factor[i] || !n->fullOfWater || n->slopedWater || coast[j] < 6 || std::fabs(n->waterLevel - lv) > 0.3f)
					continue;
				m.factor[j] = m.factor[i];
				m.high[j] = m.high[i];
				m.region[j] = m.region[i];
				open.push_back(j);
			}
		}
	}
	if (m.width == (int)W && m.height == (int)H) {
		s_renderTideFactor = m.factor;
		s_renderTideRegion.assign(m.region.begin(), m.region.end());
		s_renderTideW = (int)W, s_renderTideH = (int)H;
	}
	else
		s_renderTideW = s_renderTideH = 0;
	std::vector<float> data((size_t)W * H * 2);
	tideMostRange = 0.0f;
	for (uint32_t z = 0; z < H; z++)
		for (uint32_t x = 0; x < W; x++) {
			const size_t i = (size_t)z * W + x;
			const bool ok = m.width == (int)W && m.height == (int)H;
			data[i * 2] = ok ? m.factor[i] : 0.0f;
			data[i * 2 + 1] = ok ? m.high[i] : -1e30f;
			if (ok)
				tideMostRange = std::max(tideMostRange, m.springRange((int)x, (int)z));
		}
	// The tide up the rivers' mouths: the fresh water joined to the sea falls with it, fading out
	// further upstream (through the water). The river's tiles had kept their level at low
	// water, and the water's surface ran down from them to the sea in a slope (the user's play
	// test 7 of 17.9, 2026-11-29: "the blending part of where the river goes into the ocean MUST
	// ALSO fall in low tide"). Drawn only: the tide's own map (the game's) is the sea's.
	if (m.width == (int)W && m.height == (int)H) {
		// (4 tiles past the game's own tide, which runs up an estuary itself (BuildTideMap), each
		// river tile no lower than TIDE_ESTUARY_KEEP over its bed: over 16 tiles of all the water
		// within 2 m of the sea's level, a pool and its channels far up a valley on Tribes Unite had
		// fallen dry with the tide, the user's play test 14 of 17.9, 2026-12-06: "When I lowered the
		// tide it went with it!")
		constexpr int REACH = 4;
		// (across a dry gap of up to 3 tiles too: where the river's water ended on the beach short
		// of the sea, it had stood at its full level over the fallen sea, a wall of water at low
		// tide, the user's play test 8 of 17.9, 2026-11-30: "Ocean/Rivermouth 'hole' still there
		// in low tide")
		constexpr int GAP = 3;
		std::vector<int> dist((size_t)W * H, -1), dry((size_t)W * H, 0);
		std::vector<float> from((size_t)W * H, 0.0f), fromLevel((size_t)W * H, 0.0f), fromRange((size_t)W * H, 0.0f);
		std::deque<int> queue;
		for (uint32_t i = 0; i < W * H; i++)
			if (data[i * 2] > 0.0f && terrain->getTile((int)(i % W), (int)(i / W))->fullOfWater) {
				dist[i] = 0;
				from[i] = data[i * 2];
				fromLevel[i] = terrain->getTile((int)(i % W), (int)(i / W))->waterLevel;
				fromRange[i] = m.region[i] < TIDE_REGIONS ? m.range[m.region[i]] : 0.0f;
				queue.push_back((int)i);
			}
		while (!queue.empty()) {
			const int i = queue.front();
			queue.pop_front();
			if (dist[i] >= REACH)
				continue;
			const int x = i % (int)W, z = i / (int)W;
			const int nb[4][2] = { { x + 1, z }, { x - 1, z }, { x, z + 1 }, { x, z - 1 } };
			for (const auto& q : nb) {
				if (q[0] < 0 || q[1] < 0 || q[0] >= (int)W || q[1] >= (int)H)
					continue;
				const int j = q[1] * (int)W + q[0];
				if (dist[j] >= 0)
					continue;
				const bool wet = terrain->getTile(q[0], q[1])->fullOfWater;
				if (!wet && dry[i] >= GAP)
					continue;
				// (only water about at the sea's level, never up a fall: the river 50 m over a sea
				// fall's foot had fallen with the tide, its last stretch short of the lip a dry bed,
				// the user's play test 12 of 17.9, 2026-12-05: "Gap in river")
				if (wet ? std::fabs(terrain->getTile(q[0], q[1])->waterLevel - fromLevel[i]) > 2.0f
						: terrain->getVertex(q[0], q[1]) > fromLevel[i] + 3.0f)
					continue;
				fromLevel[j] = fromLevel[i];
				fromRange[j] = fromRange[i];
				dry[j] = wet ? 0 : dry[i] + 1;
				dist[j] = dist[i] + 1;
				from[j] = from[i];
				queue.push_back(j);
				const float f = 1.0f - (float)dist[j] / REACH;
				float fall = from[j] * f * f * (3 - 2 * f);
				if (wet) {
					const float bed = std::min({ terrain->getVertex(q[0], q[1]), terrain->getVertex(q[0] + 1, q[1]), terrain->getVertex(q[0], q[1] + 1), terrain->getVertex(q[0] + 1, q[1] + 1) });
					const float room = std::max(terrain->getTile(q[0], q[1])->waterLevel - bed - TIDE_ESTUARY_KEEP, 0.0f);
					fall = std::min(fall, fromRange[j] > 0.0f ? room / fromRange[j] : 0.0f);
				}
				data[(size_t)j * 2] = std::max(data[(size_t)j * 2], fall);
			}
		}
	}
	if (const char* at = std::getenv("WKB_TIDE_AT")) { // (debug: the tide's factors round a world point)
		float px = 0, pz = 0, r = 30;
		sscanf(at, "%f %f %f", &px, &pz, &r);
		for (uint32_t z = 0; z < H; z++)
			for (uint32_t x = 0; x < W; x++) {
				const float wx = ((int)x - (int)terrain->edge + 0.5f) * 5.0f, wz = ((int)z - (int)terrain->edge + 0.5f) * 5.0f;
				const size_t i = (size_t)z * W + x;
				if (std::fabs(wx - px) <= r && std::fabs(wz - pz) <= r && terrain->getTile(x, z)->fullOfWater)
					printf("TIDEAT %.0f %.0f level %.2f drawn %.3f game %.3f\n", wx, wz, terrain->getTile(x, z)->waterLevel, data[i * 2],
						m.width == (int)W ? m.factor[i] : -1.0f);
			}
		// (a map of the water round it, 2 tiles a character: S sea, r river share >= 0.5, w other water, . land)
		std::vector<uint8_t> sea;
		const std::vector<uint8_t> flow = BuildWaterFlow(terrain, &sea);
		const int cx = (int)(px / 5.0f) + (int)terrain->edge, cz = (int)(pz / 5.0f) + (int)terrain->edge;
		for (int z = cz - 80; z <= cz + 80; z += 2) {
			std::string row = "TIDEMAP ";
			for (int x = cx - 120; x <= cx + 120; x += 2) {
				if (x < 0 || z < 0 || x >= (int)W || z >= (int)H) { row += ' '; continue; }
				const size_t i = (size_t)z * W + x;
				row += !terrain->getTile(x, z)->fullOfWater ? '.' : (char)('0' + std::min(9, flow[i * 4 + 3] * 10 / 256));
				if (terrain->getTile(x, z)->fullOfWater && sea[i] && row.back() == '0') row.back() = 'S';
				if (std::abs(x - cx) <= 1 && std::abs(z - cz) <= 1) row.back() = '#';
			}
			printf("%s\n", row.c_str());
		}
	}
	TextureSubResData sub{ data.data(), (Uint64)W * 8 };
	ctx->UpdateTexture(tideMap, 0, 0, Box{ 0, W, 0, H }, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
}

void DiligentEnhancedTerrainRenderer::Impl::writeWaves(IRenderDevice* device, IDeviceContext* ctx, const Terrain* terrain)
{
	// (layout: cbuffer WaveBuffer)
	constexpr int REGIONS = 0, REGIONS_B = 8 * 4, GAIN = 16 * 4, LAKE = 24 * 4, LEVEL = 25 * 4, RATE = 27 * 4, PARAMS = 29 * 4;
	float waves[30 * 4] = {};
	const WaterDesign* design = terrain->waterDesign.get();
	const std::vector<WaterDesign::SeaRegion> seas = design ? design->seas : std::vector<WaterDesign::SeaRegion>{ WaterDesign::SeaRegion() };
	// the sea state a step on (the real time: the sea builds and calms over seconds)
	const uint64_t now = SDL_GetTicksNS();
	const float dt = wavesTicks ? std::clamp((float)((now - wavesTicks) / 1e9), 0.0f, 0.25f) : 0.0f;
	wavesTicks = now;
	if (g_wind.on && !waveWaters.kind.empty())
		waveField.update(waveWaters, true, g_wind.dir.x, g_wind.dir.z, g_wind.speed, dt);
	// the original's waves: per region its way (x, z) and height; with the lobby's wind each of
	// the two wind seas' way (the wind's: the design's own way mixed in, 40% as before the wind
	// simulation, had turned them well off the wind where the two differ, and a new way set in
	// the F9 panel hardly showed, the user's play test of 2026-11-28), and its height and length
	// (WindWaves.h); without it the original's as they were
	const int lastRegion = std::max(waveWaters.regions - 1, 0);
	for (int r = 0; r < WaterDesign::MAX_SEA_REGIONS; r++) {
		const WaterDesign::SeaRegion& s = r < (int)seas.size() ? seas[r] : seas[0];
		const float a = s.windDegrees * 3.14159265f / 180.0f;
		for (int slot = 0; slot < 2; slot++) {
			float x = std::cos(a), z = std::sin(a);
			float gain = slot ? 0.0f : 1.0f, len = 1.0f;
			if (g_wind.on) {
				x = waveField.sea[slot].dirX;
				z = waveField.sea[slot].dirZ;
				waveField.look(slot, std::min(r, lastRegion), gain, len);
			}
			float* d = waves + (slot ? REGIONS_B : REGIONS) + r * 4;
			d[0] = x;
			d[1] = z;
			d[2] = s.waves;
			d[3] = g_wind.on ? 1.0f : 0.0f; // (the shore's surf by the waves' way and height: ShoreSurf)
			waves[GAIN + r * 4 + slot * 2] = gain;
			waves[GAIN + r * 4 + slot * 2 + 1] = len;
		}
	}
	for (int slot = 0; slot < 2; slot++) {
		float gain = slot ? 0.0f : 1.0f, len = 1.0f;
		if (g_wind.on)
			waveField.look(slot, 8, gain, len);
		waves[LAKE + slot * 2] = gain;
		waves[LAKE + slot * 2 + 1] = len;
	}
	// the tide
	const bool tide = g_tide.on && tideBuiltFrom && tideBuiltFrom == g_tide.map.get();
	for (int r = 0; r < TIDE_REGIONS; r++) {
		waves[LEVEL + r] = tide ? g_tide.level[r] : 0.0f;
		waves[RATE + r] = tide ? g_tide.rate[r] : 0.0f;
	}
	waves[PARAMS] = tide ? 1.0f : 0.0f;
	// (the wet sand the falling water leaves: about a minute and a half's fall, at most 0.4 m)
	waves[PARAMS + 1] = tide ? std::min(std::max(-g_tide.rate[0], 0.0f) * 90.0f, 0.4f) : 0.0f;
	waves[PARAMS + 2] = tideMostRange;
	if (!waveBuffer) {
		if (!device)
			return;
		BufferDesc desc;
		desc.Name = "Wave regions";
		desc.Size = sizeof(waves);
		desc.BindFlags = BIND_UNIFORM_BUFFER;
		desc.Usage = USAGE_DEFAULT;
		BufferData init{ waves, sizeof(waves) };
		device->CreateBuffer(desc, &init, &waveBuffer);
		signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "WaveBuffer")->Set(waveBuffer);
	}
	else
		ctx->UpdateBuffer(waveBuffer, 0, sizeof(waves), waves, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
}

// Extend map: the grass on over the near ring's first tiles beyond the map's own mesh, out to
// about 24 tiles (a wandering line): past the grass's distance seen from the playable map, so its
// end falls in the blades' own fade. (It had stopped at the map's mesh, a straight line between
// the grassy map and the bare ground beyond, the play test of 2026-11-28; on all of the ring its
// time and memory grow with the tiles.)
static bool GrassOnExtension(const Terrain* terrain, int x, int z)
{
	const int n = terrain->extendedTiles;
	if (n <= 0)
		return true;
	const int out = std::max({ n - x, n - z, x - ((int)terrain->width - 1 - n), z - ((int)terrain->height - 1 - n), 0 });
	if (out == 0)
		return true;
	const float band = 22.0f + 2.5f * (std::sin(x * 0.11f + z * 0.07f) + std::sin(z * 0.13f - x * 0.05f) + 0.6f * std::sin(x * 0.31f + z * 0.27f));
	return (float)out <= band;
}

void DiligentEnhancedTerrainRenderer::Impl::streamGrass(IDeviceContext* ctx, std::vector<const Chunk*>& wanted, const Vector3& cam)
{
	constexpr int CHUNK = 16;
	grassFrame++;
	// the nearest first (the camera's chunk before the far ones)
	auto dist = [&](const Chunk* c) {
		const float dx = (c->low.x + c->high.x) * 0.5f - cam.x, dz = (c->low.z + c->high.z) * 0.5f - cam.z;
		return dx * dx + dz * dz;
	};
	std::sort(wanted.begin(), wanted.end(), [&](const Chunk* a, const Chunk* b) { return dist(a) < dist(b); });
	if (wanted.size() > (size_t)GRASS_SLOTS)
		wanted.resize(GRASS_SLOTS);
	for (const Chunk* c : wanted)
		if (c->grassSlot >= 0)
			grassSlotUsed[c->grassSlot] = grassFrame;
	int built = 0;
	std::vector<GrassBlade> blades;
	for (const Chunk* cc : wanted) {
		if (cc->grassSlot >= 0)
			continue;
		if (built >= 3)
			break; // the rest in the next frames (no stall when the camera jumps)
		Chunk* c = const_cast<Chunk*>(cc);
		// the slot drawn longest ago (never one this frame's chunks hold)
		int slot = -1;
		for (int s = 0; s < GRASS_SLOTS; s++)
			if (grassSlotUsed[s] != grassFrame && (slot < 0 || grassSlotUsed[s] < grassSlotUsed[slot]))
				slot = s;
		if (slot < 0)
			break;
		if (grassSlotChunk[slot] >= 0) {
			Chunk& old = chunks[grassSlotChunk[slot]];
			old.grassSlot = -1;
			old.grassCount = 0;
		}
		const int ci = (int)(c - chunks.data());
		const int cw = ((int)grassTerrain->width + CHUNK - 1) / CHUNK;
		const int cx = (ci % cw) * CHUNK, cz = (ci / cw) * CHUNK;
		blades.clear();
		for (int z = cz; z < std::min(cz + CHUNK, (int)grassTerrain->height); z++)
			for (int x = cx; x < std::min(cx + CHUNK, (int)grassTerrain->width); x++) {
				if (!GrassOnExtension(grassTerrain, x, z))
					continue;
				grassStream.addTile(grassTerrain, x, z, grassBuiltDensity, blades);
			}
		if (blades.size() > grassSlotCapacity)
			blades.resize(grassSlotCapacity);
		if (!blades.empty())
			ctx->UpdateBuffer(grassBuffer, (Uint64)slot * grassSlotCapacity * sizeof(GrassBlade), (Uint64)(blades.size() * sizeof(GrassBlade)), blades.data(),
				RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		c->grassSlot = slot;
		c->grassFirst = (uint32_t)slot * grassSlotCapacity;
		c->grassCount = (uint32_t)blades.size();
		grassSlotChunk[slot] = ci;
		grassSlotUsed[slot] = grassFrame;
		built++;
	}
}

// The near trees' ground shadows from the forest's slots (free ones and gone trees: size 0)
void DiligentEnhancedTerrainRenderer::Impl::buildNearTreeShadows(IRenderDevice* device, IDeviceContext* ctx, const Forest& forest, const Terrain* terrain)
{
	nearTrees.resize(forest.trees.size());
	for (size_t i = 0; i < forest.trees.size(); i++) {
		const ForestTree& t = forest.trees[i];
		NearTreeShadow& s = nearTrees[i];
		s = {};
		if ((t.hidden && !t.lifted) || !t.model || t.radius <= 0.0f)
			continue;
		s.x = t.transform._41;
		s.y = t.transform._42;
		s.z = t.transform._43;
		// (the bounding sphere's top as the height; the crown a third of its radius wide, so that
		// thin trees don't cast round blobs)
		s.height = std::max(t.centre.y + t.radius - s.y, 0.5f);
		s.radius = std::max(0.35f * t.radius, 0.3f);
		float gx = 0.0f, gz = 0.0f;
		if (terrain) {
			gx = (terrain->getHeight(s.x + 2.0f, s.z) - terrain->getHeight(s.x - 2.0f, s.z)) / 4.0f;
			gz = (terrain->getHeight(s.x, s.z + 2.0f) - terrain->getHeight(s.x, s.z - 2.0f)) / 4.0f;
		}
		auto q = [](float g) { return (uint32_t)std::clamp((int)std::lround(g * 4096.0f) + 32768, 0, 65535); };
		s.slope = q(gx) | (q(gz) << 16);
	}
	nearTreeCount = nearTrees.size();
	if (nearTreeCount > nearTreeCapacity || !nearTreeBuffer) {
		nearTreeBuffer.Release();
		nearTreeCapacity = std::max<size_t>(nearTreeCount + nearTreeCount / 4, 1024);
		BufferDesc bd;
		bd.Name = "Near tree ground shadows";
		bd.Size = nearTreeCapacity * sizeof(NearTreeShadow);
		bd.BindFlags = BIND_VERTEX_BUFFER;
		bd.Usage = USAGE_DEFAULT;
		device->CreateBuffer(bd, nullptr, &nearTreeBuffer);
	}
	if (nearTreeBuffer && nearTreeCount)
		ctx->UpdateBuffer(nearTreeBuffer, 0, (Uint64)(nearTreeCount * sizeof(NearTreeShadow)), nearTrees.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
}

void DiligentEnhancedTerrainRenderer::Impl::buildGrass(IRenderDevice* device, Terrain* terrain, float density)
{
	constexpr int CHUNK = 16; // as the chunks were made
	// the blades the map would need: its grass share sampled on every 7th tile of every 7th row
	{
		TerrainGrassBuilder probe;
		double share = 0;
		int n = 0;
		for (int z = 0; z < (int)terrain->height; z += 7)
			for (int x = 0; x < (int)terrain->width; x += 7) {
				share += probe.tileShare(terrain, x, z).share;
				n++;
			}
		const double blades = n ? share / n * (double)terrain->width * terrain->height * 25.0 * density : 0;
		grassStreaming = blades > (double)GRASS_BUDGET;
		if (grassStreaming) {
			grassTerrain = terrain;
			grassStream = TerrainGrassBuilder();
			grassSlotCapacity = (uint32_t)std::ceil(CHUNK * CHUNK * 25.0f * density);
			grassSlotChunk.assign(GRASS_SLOTS, -1);
			grassSlotUsed.assign(GRASS_SLOTS, 0);
			for (Chunk& chunk : chunks) { chunk.grassSlot = -1; chunk.grassFirst = 0; chunk.grassCount = 0; }
			grassBuffer.Release();
			grassBuiltDensity = density;
			BufferDesc grassDesc;
			grassDesc.Name = "Terrain grass blades (streamed)";
			grassDesc.Usage = USAGE_DEFAULT;
			grassDesc.BindFlags = BIND_VERTEX_BUFFER;
			grassDesc.Size = (Uint64)GRASS_SLOTS * grassSlotCapacity * sizeof(GrassBlade);
			device->CreateBuffer(grassDesc, nullptr, &grassBuffer);
			printf("Grass: streamed, about %.0f million blades on the map (%.0f per square unit), %d chunks of up to %u blades near the camera (%.0f MB)\n",
				blades / 1e6, density, GRASS_SLOTS, grassSlotCapacity, grassDesc.Size / 1048576.0);
			return;
		}
	}
	TerrainGrassBuilder grassBuilder;
	std::vector<GrassBlade> grass;
	size_t c = 0;
	for (int cz = 0; cz < (int)terrain->height; cz += CHUNK) {
		for (int cx = 0; cx < (int)terrain->width; cx += CHUNK) {
			Chunk& chunk = chunks.at(c++);
			chunk.grassFirst = (uint32_t)grass.size();
			for (int z = cz; z < std::min(cz + CHUNK, (int)terrain->height); z++)
				for (int x = cx; x < std::min(cx + CHUNK, (int)terrain->width); x++) {
					if (!GrassOnExtension(terrain, x, z))
						continue;
					grassBuilder.addTile(terrain, x, z, density, grass);
				}
			chunk.grassCount = (uint32_t)grass.size() - chunk.grassFirst;
		}
	}
	grassBuffer.Release();
	grassBuiltDensity = density;
	if (!grass.empty()) {
		BufferDesc grassDesc;
		grassDesc.Name = "Terrain grass blades";
		grassDesc.Usage = USAGE_IMMUTABLE;
		grassDesc.BindFlags = BIND_VERTEX_BUFFER;
		grassDesc.Size = grass.size() * sizeof(GrassBlade);
		BufferData grassData{ grass.data(), grassDesc.Size };
		device->CreateBuffer(grassDesc, &grassData, &grassBuffer);
		printf("Grass: %zu blades (%.0f per square unit)\n", grass.size(), density);
	}
}

DiligentEnhancedTerrainRenderer::~DiligentEnhancedTerrainRenderer()
{
	if (_impl) {
		auto& shadows = ((DiligentGfx*)gfx)->shadows;
		shadows.cloudMap = nullptr;
		shadows.terrainHeights = nullptr;
		shadows.rtTerrain = nullptr;
		shadows.rtTerrainVersion++;
		shadows.staticShadowDSV = shadows.staticShadowSRV = nullptr;
		shadows.staticShadowValid = false;
		// the Extend map's horizons (views of this renderer's textures, read by the scene
		// renderer's depth pre-pass before a new terrain renderer has drawn: a map editor's new
		// terrain renderer crashed on the freed view)
		shadows.farHorizon[0] = shadows.farHorizon[1] = nullptr;
		if (_impl->cloudMap)
			gfx->FreeTexture(_impl->cloudMap);
		if (_impl->waterTexture)
			gfx->FreeTexture(_impl->waterTexture);
		if (_impl->originalWaterTexture)
			gfx->FreeTexture(_impl->originalWaterTexture);
		_impl->originalWaterTexture = nullptr;
		_impl->boundWater = nullptr;
		if (_impl->rippleTexture)
			gfx->FreeTexture(_impl->rippleTexture);
		if (_impl->blobSprite)
			gfx->FreeTexture(_impl->blobSprite);
		shadows.blobs.clear();
	}
	// (kept for the next renderer of the map)
	if (texcache)
		KeepTileTextures(gfx, _impl ? _impl->tileTexturesMap : std::string(), texcache);
	delete _impl;
}

void DiligentEnhancedTerrainRenderer::Impl::updateCornerCuts(DiligentGfx* dgfx, Terrain* terrain, int x0, int z0, int x1, int z1)
{
	if (!terrain->adaptiveDiagonals || !cornerCutMap)
		return;
	// a vertex's weight takes the tiles around it: one vertex more on each side
	x0 = std::max(x0 - 1, 0); z0 = std::max(z0 - 1, 0);
	x1 = std::min(x1 + 1, (int)terrain->width); z1 = std::min(z1 + 1, (int)terrain->height);
	std::vector<float> cuts = CornerCutWeights(terrain, x0, z0, x1, z1);
	Box box{ (Uint32)x0, (Uint32)(x1 + 1), (Uint32)z0, (Uint32)(z1 + 1) };
	TextureSubResData sub{ cuts.data(), (Uint64)(x1 - x0 + 1) * 4 };
	dgfx->ctx->UpdateTexture(cornerCutMap, 0, 0, box, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	// the tiles' cuts follow the heights: the index lists again (as updateTiles makes them)
	for (int z = std::max(z0 - 1, 0); z < std::min(z1 + 1, (int)terrain->height) && !cutsDirty; z++)
		for (int x = std::max(x0 - 1, 0); x < std::min(x1 + 1, (int)terrain->width); x++)
			if (terrain->tileCut02(x, z) != (tileCuts.size() == (size_t)terrain->width * terrain->height && tileCuts[(size_t)z * terrain->width + x])) {
				cutsDirty = true;
				break;
			}
}

bool DiligentEnhancedTerrainRenderer::updateHeights()
{
	DiligentGfx* dgfx = (DiligentGfx*)gfx;
	if (extended)
		SyncExtendedHeights(*mapTerrain, *extended);
	// (wkbai's own maps: the flat halves' pictures follow the heights and the pictures)
	std::vector<TileDonor> donors = FindTileDonors(terrain);
	const bool donorsChanged = donors != _impl->donors;
	if (donorsChanged)
		_impl->setDonors(terrain, std::move(donors));
	const std::vector<EnhancedTerrainVertex> trnVertices = BuildEnhancedTerrainVertices(terrain, &_impl->donors);
	const uint64_t size = trnVertices.size() * sizeof(EnhancedTerrainVertex);
	const uint64_t tilesSize = (uint64_t)terrain->width * terrain->height * 4 * sizeof(EnhancedTerrainVertex);
	if (size != _impl->trnVertexBuffer->GetDesc().Size) {
		// (only the donors' part may change in size: the map's own tiles never do)
		if (_impl->trnVertexBuffer->GetDesc().Size < tilesSize || size < tilesSize)
			return false;
		BufferDesc vbDesc = _impl->trnVertexBuffer->GetDesc();
		vbDesc.Size = size;
		BufferData vbData{ trnVertices.data(), size };
		RefCntAutoPtr<IBuffer> vb;
		dgfx->device->CreateBuffer(vbDesc, &vbData, &vb);
		if (!vb)
			return false;
		_impl->trnVertexBuffer = vb;
	}
	else
		dgfx->ctx->UpdateBuffer(_impl->trnVertexBuffer, 0, size, trnVertices.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	if (_impl->heightMap) {
		SmoothDrawnBanks(terrain);
		std::vector<float> heights((size_t)(terrain->width + 1) * (terrain->height + 1));
		for (int z = 0; z <= (int)terrain->height; z++)
			for (int x = 0; x <= (int)terrain->width; x++)
				heights[(size_t)z * (terrain->width + 1) + x] = terrain->getDrawnVertex(x, z);
		Box box{ 0, (Uint32)(terrain->width + 1), 0, (Uint32)(terrain->height + 1) };
		TextureSubResData sub{ heights.data(), (Uint64)(terrain->width + 1) * 4 };
		dgfx->ctx->UpdateTexture(_impl->heightMap, 0, 0, box, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	}
	_impl->updateCornerCuts(dgfx, terrain, 0, 0, (int)terrain->width, (int)terrain->height);
	if (_impl->cutsDirty || donorsChanged)
		_impl->rebuildIndices(terrain);
	// the chunks' boxes: every height the map can have (the edited ones aren't measured again)
	for (Impl::Chunk& chunk : _impl->chunks) {
		chunk.low.y = std::min(chunk.low.y, 0.0f);
		chunk.high.y = std::max(chunk.high.y, 255.0f * terrain->scale);
	}
	if (_impl->waterfalls)
		_impl->waterfalls->rebuild();
	dgfx->shadows.rtTerrainVersion++; // the ray-traced shadows' terrain
	dgfx->shadows.rtTerrainAll = true;
	return true;
}

bool DiligentEnhancedTerrainRenderer::updateHeightsIn(int x0, int z0, int x1, int z1)
{
	DiligentGfx* dgfx = (DiligentGfx*)gfx;
	const int n = extended ? terrain->extendedTiles : 0;
	if (x1 < x0 || z1 < z0 || x0 < 0 || z0 < 0 || x1 > (int)mapTerrain->width || z1 > (int)mapTerrain->height)
		return updateHeights();
	const uint64_t size = ((uint64_t)terrain->width * terrain->height + _impl->donors.size()) * 4 * sizeof(EnhancedTerrainVertex);
	if (size != _impl->trnVertexBuffer->GetDesc().Size)
		return false;
	if (extended) {
		// the drawn copy's middle: these vertices as the map's
		const int W = terrain->width;
		for (int z = z0; z <= z1; z++)
			for (int x = x0; x <= x1; x++) {
				const size_t sI = (size_t)z * (mapTerrain->width + 1) + x, d = (size_t)(z + n) * (W + 1) + (x + n);
				SyncExtendedVertex(*mapTerrain, *terrain, sI, d);
			}
	}
	// in the drawn terrain's grid: the vertices; their normals take the next ones, so the tiles
	// two out on each side
	const int vx0 = x0 + n, vz0 = z0 + n, vx1 = x1 + n, vz1 = z1 + n;
	const int tx0 = std::max(vx0 - 2, 0), tz0 = std::max(vz0 - 2, 0);
	const int tx1 = std::min(vx1 + 1, (int)terrain->width - 1), tz1 = std::min(vz1 + 1, (int)terrain->height - 1);
	if (tx1 >= tx0 && tz1 >= tz0) {
		std::vector<EnhancedTerrainVertex> verts;
		BuildEnhancedTerrainTiles(terrain, tx0, tz0, tx1, tz1, verts);
		const size_t row = (size_t)(tx1 - tx0 + 1) * 4;
		for (int z = tz0; z <= tz1; z++)
			dgfx->ctx->UpdateBuffer(_impl->trnVertexBuffer, ((uint64_t)z * terrain->width + tx0) * 4 * sizeof(EnhancedTerrainVertex),
				row * sizeof(EnhancedTerrainVertex), &verts[(size_t)(z - tz0) * row], RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	}
	if (_impl->heightMap) {
		std::vector<float> heights((size_t)(vx1 - vx0 + 1) * (vz1 - vz0 + 1));
		size_t i = 0;
		for (int z = vz0; z <= vz1; z++)
			for (int x = vx0; x <= vx1; x++)
				heights[i++] = terrain->getVertex(x, z);
		// (an edit: its vertices drawn as they are, until the whole map's heights are written again)
		if (terrain->drawnVertices.size() == (size_t)(terrain->width + 1) * (terrain->height + 1))
			for (int z = vz0; z <= vz1; z++)
				for (int x = vx0; x <= vx1; x++)
					terrain->drawnVertices[(size_t)z * (terrain->width + 1) + x] = terrain->getVertex(x, z);
		Box box{ (Uint32)vx0, (Uint32)(vx1 + 1), (Uint32)vz0, (Uint32)(vz1 + 1) };
		TextureSubResData sub{ heights.data(), (Uint64)(vx1 - vx0 + 1) * 4 };
		dgfx->ctx->UpdateTexture(_impl->heightMap, 0, 0, box, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	}
	_impl->updateCornerCuts(dgfx, terrain, vx0, vz0, vx1, vz1);
	if (terrain->adaptiveDiagonals) {
		// the flat halves' pictures: other tiles now, everything again (updateHeights); else the
		// donors' vertices again (a few: their heights moved with the tiles')
		std::vector<TileDonor> donors = FindTileDonors(terrain);
		if (donors != _impl->donors)
			return updateHeights();
		if (!donors.empty()) {
			std::vector<EnhancedTerrainVertex> verts;
			BuildEnhancedDonorVertices(terrain, donors, verts);
			dgfx->ctx->UpdateBuffer(_impl->trnVertexBuffer, (uint64_t)terrain->width * terrain->height * 4 * sizeof(EnhancedTerrainVertex),
				verts.size() * sizeof(EnhancedTerrainVertex), verts.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		}
	}
	if (_impl->cutsDirty)
		_impl->rebuildIndices(terrain);
	// the chunks' boxes: every height the map can have, as updateHeights (made so once)
	if (!_impl->chunksFullHeight) {
		for (Impl::Chunk& chunk : _impl->chunks) {
			chunk.low.y = std::min(chunk.low.y, 0.0f);
			chunk.high.y = std::max(chunk.high.y, 255.0f * terrain->scale);
		}
		_impl->chunksFullHeight = true;
	}
	// the waterfalls only when water is near (a fall's foot and top are measured on the ground)
	if (_impl->waterfalls) {
		bool water = false;
		for (int z = std::max(vz0 - 2, 0); z <= std::min(vz1 + 1, (int)terrain->height - 1) && !water; z++)
			for (int x = std::max(vx0 - 2, 0); x <= std::min(vx1 + 1, (int)terrain->width - 1) && !water; x++) {
				const Terrain::Tile* t = terrain->getTile(x, z);
				water = t && (t->fullOfWater || t->slopedWater || t->waterLevel > 0.0f);
			}
		if (water)
			_impl->waterfalls->rebuild();
	}
	// the ray-traced shadows' terrain: these vertices
	auto& env = dgfx->shadows;
	env.rtTerrainVersion++;
	if (env.rtTerrainRects.size() < 4096)
		env.rtTerrainRects.push_back({ vx0, vz0, vx1, vz1 });
	else
		env.rtTerrainAll = true;
	return true;
}

bool DiligentEnhancedTerrainRenderer::Impl::rebuildIndices(Terrain* terrain)
{
	// each chunk's index lists per texture pair again, as init made them (16 × 16 tiles, in rows)
	constexpr int CHUNK = 16;
	std::map<Impl::TexturePair, int> pairIndex;
	for (size_t i = 0; i < texturePairs.size(); i++)
		pairIndex.emplace(texturePairs[i], (int)i);
	size_t c = 0;
	for (int cz = 0; cz < (int)terrain->height; cz += CHUNK)
		for (int cx = 0; cx < (int)terrain->width; cx += CHUNK, c++) {
			if (c >= chunks.size())
				return false;
			std::map<int, std::vector<uint32_t>> perTexture;
			bool known = true;
			for (int z = cz; z < std::min(cz + CHUNK, (int)terrain->height); z++)
				for (int x = cx; x < std::min(cx + CHUNK, (int)terrain->width); x++)
					addTileIndices(terrain, x, z, [&](TerrainTexture* t) {
						auto tex = textures.find(t);
						if (tex == textures.end()) {
							known = false;
							return 0;
						}
						auto [it, isNew] = pairIndex.try_emplace(tex->second, (int)texturePairs.size());
						if (isNew)
							texturePairs.push_back(tex->second);
						return it->second;
					}, perTexture);
			if (!known)
				return false;
			auto& chunk = chunks[c];
			chunk.indicesPerTexture.clear();
			for (auto& [index, list] : perTexture)
				chunk.indicesPerTexture.emplace_back(index, std::move(list));
		}
	// the tiles' cuts as drawn now (updateCornerCuts compares)
	tileCuts.assign((size_t)terrain->width * terrain->height, 0);
	for (int z = 0; z < (int)terrain->height; z++)
		for (int x = 0; x < (int)terrain->width; x++)
			tileCuts[(size_t)z * terrain->width + x] = terrain->tileCut02(x, z);
	cutsDirty = false;
	frameIndices.resize(texturePairs.size());
	indicesDirty = true;
	albedoDirty = true;
	return true;
}

bool DiligentEnhancedTerrainRenderer::updateTiles()
{
	// the texture coordinates (turns, flips, the texture's part of its page) are in the vertices
	if (extended)
		SyncExtendedTiles(*mapTerrain, *extended);
	if (!updateHeights())
		return false;
	return _impl->rebuildIndices(terrain);
}

bool DiligentEnhancedTerrainRenderer::updateWater()
{
	if (extended)
		SyncExtendedWater(*mapTerrain, *extended);
	// the water quads of the flooded tiles and each chunk's list of them, as init made them
	constexpr int CHUNK = 16;
	constexpr float tilesize = 5.0f;
	struct LakeVertex { Vector3 pos; float depth; };
	std::vector<LakeVertex> lakeVertices;
	WaterPins pins(terrain);
	if (std::getenv("WKB_CORNER_DUMP") && !g_cornerDbg)
		g_cornerDbg = new std::map<std::pair<int, int>, std::string>();
	const std::vector<Waterfall> fallsHere = FindWaterfalls(terrain);
	const DrawnWaterCorners ramps(terrain, fallsHere);
	pins.freeFallLips(fallsHere);
	if (!std::getenv("WKB_NO_RINGS"))
		pins.addRings(ramps);
	size_t c = 0;
	for (int cz = 0; cz < (int)terrain->height; cz += CHUNK)
		for (int cx = 0; cx < (int)terrain->width; cx += CHUNK, c++) {
			if (c >= _impl->chunks.size())
				return false;
			auto& chunk = _impl->chunks[c];
			chunk.lakeIndices.clear();
			for (int z = cz; z < std::min(cz + CHUNK, (int)terrain->height); z++)
				for (int x = cx; x < std::min(cx + CHUNK, (int)terrain->width); x++) {
					const TerrainTile* tile = terrain->getTile(x, z);
					if (!tile->fullOfWater) {
						// a bank tile (BankTile): the water's surface on over it
						const std::array<float, 4>* bank = pins.bank(x, z);
						if (!bank) {
							if (const std::array<float, 4>* ring = pins.ring(x, z)) {
								const float rx = (x - (int)terrain->edge) * tilesize, rz = (z - (int)terrain->edge) * tilesize;
								const uint32_t r0 = (uint32_t)lakeVertices.size();
								PushRingQuad(lakeVertices, pins, x, z, rx, rz, *ring);
								for (const int& k : { 0,3,1,1,3,2 })
									chunk.lakeIndices.push_back(r0 + k);
								chunk.high.y = std::max({ chunk.high.y, (*ring)[0], (*ring)[1], (*ring)[2], (*ring)[3] });
							}
							continue;
						}
						const float* s = bank->data();
						const float bx = (x - (int)terrain->edge) * tilesize, bz = (z - (int)terrain->edge) * tilesize;
						const uint32_t b0 = (uint32_t)lakeVertices.size();
						PushWaterQuad(lakeVertices, pins, x, z, bx, bz, *bank);
						for (const int& k : { 0,3,1,1,3,2 })
							chunk.lakeIndices.push_back(b0 + k);
						chunk.high.y = std::max({ chunk.high.y, s[0], s[1], s[2], s[3] });
						continue;
					}
					const float lx = (x - (int)terrain->edge) * tilesize, lz = (z - (int)terrain->edge) * tilesize;
					if (SlopedStepTile(terrain, x, z))
						continue; // (over a cliff: its fall, no surface)
					const uint32_t v0 = (uint32_t)lakeVertices.size();
					const float wl = tile->waterLevel;
					// the corners at the mean level of the water around them at about this level (a clean
					// step where waters at different heights meet: DiligentWaterfalls)
					const float lv = tile->waterLevel;
					float w00 = ramps.corner(x, z, x, z), w10 = ramps.corner(x, z, x + 1, z);
					float w11 = ramps.corner(x, z, x + 1, z + 1), w01 = ramps.corner(x, z, x, z + 1);
					(void)lv;
					LipCorners(terrain, x, z, w00, w10, w11, w01);
					PushWaterQuad(lakeVertices, pins, x, z, lx, lz, { w00, w10, w11, w01 });
					for (const int& k : { 0,3,1,1,3,2 })
						chunk.lakeIndices.push_back(v0 + k);
					chunk.high.y = std::max({ chunk.high.y, wl, w00, w10, w11, w01 });
				}
		}
	AddFloodWater(terrain, lakeVertices, _impl->chunks, CHUNK, pins);
	// (the water as one field on wkbai's own maps, those with a water design; WKB_WATER_QUADS the tile
	// quads as before, WKB_WATER_FIELD the field on any map)
	if (std::getenv("WKB_WATER_FIELD") || (terrain->waterDesign && !std::getenv("WKB_WATER_QUADS")))
		_impl->waitWaterField();
		BuildWaterField(terrain, lakeVertices, _impl->chunks, CHUNK, pins, _impl->field);
		_impl->field.farLand = extendedFar() != nullptr;
	_impl->indicesDirty = true;
	_impl->lakeVertexBuffer.Release();
	if (!lakeVertices.empty()) {
		BufferDesc lakeDesc;
		lakeDesc.Name = "Terrain water vertices";
		lakeDesc.Size = lakeVertices.size() * sizeof(LakeVertex);
		lakeDesc.BindFlags = BIND_VERTEX_BUFFER;
		lakeDesc.Usage = USAGE_IMMUTABLE;
		BufferData lakeData{ lakeVertices.data(), lakeDesc.Size };
		((DiligentGfx*)gfx)->device->CreateBuffer(lakeDesc, &lakeData, &_impl->lakeVertexBuffer);
	}
	// the water's maps from the new water (and the water design)
	_impl->buildWaterMaps(((DiligentGfx*)gfx)->device, ((DiligentGfx*)gfx)->ctx, terrain);
	if (_impl->waterfalls)
		_impl->waterfalls->rebuild();
	return true;
}

void DiligentEnhancedTerrainRenderer::renderDepth(ITextureView* dsv)
{
	_impl->depthTarget = dsv;
	_impl->depthOnly = true;
	render();
	_impl->depthOnly = false;
}

void DiligentEnhancedTerrainRenderer::renderWaterDepth()
{
	if (!_impl->lakeVertexBuffer || _impl->frameLakeIndices.empty() || !_impl->lakeIndices)
		return;
	DiligentGfx* dgfx = (DiligentGfx*)gfx;
	IDeviceContext* ctx = dgfx->ctx;
	PROFILE_SCOPE("Water depth");
	ctx->SetPipelineState(_impl->lakeDepthPipeline);
	IBuffer* lvb = _impl->lakeVertexBuffer;
	const Uint64 vbOffset = 0;
	ctx->SetVertexBuffers(0, 1, &lvb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
	ctx->CommitShaderResources(_impl->lakeBinding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->SetIndexBuffer(_impl->lakeIndices, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	MultiDrawIndexedAttribs md;
	md.DrawCount = (Uint32)_impl->frameLakeIndices.size();
	md.pDrawItems = _impl->frameLakeIndices.data();
	md.IndexType = VT_UINT32;
	md.Flags = DRAW_FLAG_VERIFY_ALL;
	ctx->MultiDrawIndexed(md);
}

// the chunks' lists into the two index buffers, and their places
void DiligentEnhancedTerrainRenderer::Impl::uploadIndices(IRenderDevice* device)
{
	indicesDirty = false;
	std::vector<uint32_t> land, lake;
	std::vector<std::vector<std::pair<size_t, size_t>>> perPair(texturePairs.size()); // (chunk, entry)
	for (size_t c = 0; c < chunks.size(); c++) {
		Chunk& chunk = chunks[c];
		chunk.landRanges.clear();
		for (size_t e = 0; e < chunk.indicesPerTexture.size(); e++) {
			const int t = chunk.indicesPerTexture[e].first;
			if (t >= 0 && (size_t)t < perPair.size())
				perPair[t].emplace_back(c, e);
		}
		chunk.lakeRange = { (uint32_t)lake.size(), (uint32_t)chunk.lakeIndices.size() };
		lake.insert(lake.end(), chunk.lakeIndices.begin(), chunk.lakeIndices.end());
		chunk.floodRange = { (uint32_t)lake.size(), (uint32_t)chunk.floodIndices.size() };
		lake.insert(lake.end(), chunk.floodIndices.begin(), chunk.floodIndices.end());
	}
	for (size_t t = 0; t < perPair.size(); t++)
		for (const auto& [c, e] : perPair[t]) {
			const auto& list = chunks[c].indicesPerTexture[e].second;
			chunks[c].landRanges.emplace_back((int)t, IndexRange{ (uint32_t)land.size(), (uint32_t)list.size() });
			land.insert(land.end(), list.begin(), list.end());
		}
	auto make = [&](RefCntAutoPtr<IBuffer>& buffer, const char* name, const std::vector<uint32_t>& data) {
		buffer.Release();
		if (data.empty())
			return;
		BufferDesc d;
		d.Name = name;
		d.Size = data.size() * sizeof(uint32_t);
		d.BindFlags = BIND_INDEX_BUFFER;
		d.Usage = USAGE_IMMUTABLE;
		BufferData init{ data.data(), d.Size };
		device->CreateBuffer(d, &init, &buffer);
	};
	make(landIndices, "Terrain indices", land);
	make(lakeIndices, "Terrain water indices", lake);
}

void DiligentEnhancedTerrainRenderer::render()
{
	DiligentGfx* dgfx = (DiligentGfx*)gfx;
	IDeviceContext* ctx = dgfx->ctx;
	// after the depth pre-pass (renderDepth): the frame prepared, the ground only shaded
	const bool depthOnly = _impl->depthOnly, prepared = _impl->prepared && !depthOnly;
	_impl->prepared = false;
	// Extend map: the copy drawn follows the map's sun and fog by the clock, and its ice (copied
	// once when it was built, the sun's glints on the water and snow had come from where the sun
	// stood then, the play test of 2026-11-13)
	// (and its terrain shadows for the objects: DiligentEnhancedSceneRenderer)
	for (int k = 0; k < 2; k++)
		dgfx->shadows.farHorizon[k] = extended && _impl->nearHorizonReal && _impl->nearHorizonMap[k]
			? _impl->nearHorizonMap[k]->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE) : nullptr;
	if (extended && mapTerrain && terrain != mapTerrain) {
		terrain->sunVector = mapTerrain->sunVector;
		terrain->sunColor = mapTerrain->sunColor;
		terrain->fogColor = mapTerrain->fogColor;
		terrain->waterFrozen = mapTerrain->waterFrozen;
	}

	gfx->BeginMapDrawing();

	// the dynamic GI's terrain albedo, when it is wanted and the tiles changed (DiligentGI)
	// (and for the clouds' view of the ground: Cloud detail Very high and Ultra)
	if (_impl->albedoDirty && ((g_renderSettings.dynamicGI > 0 && g_renderSettings.skyGI)
		|| (g_renderSettings.cloudDetail >= 3 && g_renderSettings.dynamicClouds >= 3)))
		_impl->bakeAlbedo(dgfx, terrain, camera);

	constexpr float tilesize = 5.0f;
	Vector3 sunNormal = terrain->sunVector.normal();

	gfx->BeginBatchDrawing();

	void* mapped = nullptr;
	ctx->MapBuffer(_impl->sunBuffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
	char* sbdata = (char*)mapped;
	*(Vector3*)(sbdata + 0) = sunNormal;
	*(int*)(sbdata + 12) = (m_bumpOn ? 1 : 0) | (g_renderSettings.terrainOriginalLight ? 2 : 0);
	auto& shadows = dgfx->shadows;
	*(Matrix*)(sbdata + 16) = shadows.staticShadowMatrix.getTranspose();
	float* cloudParams = (float*)(sbdata + 80);
	cloudParams[0] = std::fmod(shadows.time * CLOUD_SCROLL_U, 1.0f);
	cloudParams[1] = std::fmod(shadows.time * CLOUD_SCROLL_V, 1.0f);
	cloudParams[2] = CLOUD_UV_PER_UNIT;
	cloudParams[3] = (shadows.cloudShadows && _impl->cloudMap) ? 1.0f : 0.0f;
	float* shadowParams = (float*)(sbdata + 96);
	shadowParams[0] = shadows.staticShadowValid ? 1.0f : 0.0f;
	shadowParams[1] = g_renderSettings.staticShadowLight;
	shadowParams[2] = 4.0f * g_renderSettings.shadowResolution; // sample points per tile side
	// the direct light's strength (SunState::directLight: none on a moonless night)
	shadowParams[3] = g_environment.active ? std::clamp(g_environment.sun.directLight, 0.0f, 1.0f) : 1.0f;
	float* lakeColour = (float*)(sbdata + 112);
	lakeColour[0] = ((terrain->fogColor >> 16) & 255) / 255.0f;
	lakeColour[1] = ((terrain->fogColor >> 8) & 255) / 255.0f;
	lakeColour[2] = (terrain->fogColor & 255) / 255.0f;
	lakeColour[3] = 0x80 / 255.0f;
	if (g_renderSettings.waterQuality == RenderSettings::WATER_ORIGINAL && _impl->deepColour[3] != 0)
		for (int c = 0; c < 3; c++)
			lakeColour[c] = _impl->deepColour[c];
	// The texture scroll: the offset moves along the wind vector at the original's speed
	// (0x5F3830: (ms >> 4) / 128 per millisecond). The original adds a 4.1 s surge,
	// w * ((sin(2 pi ((ms >> 2) & 1023) / 1024) + 0.8) * 0.3)^2, which makes the water speed
	// up, slow down and swing back; the Original level has it, the others scroll steadily. The
	// original wraps the offset at 0.5: seamless, as every Water_Surface.tga repeats exactly
	// after half its width and height (its tiles each show half the texture, u to u + 0.5).
	// a steady clock: the game time is nudged by the server's time sync, which made the water
	// jump; the water flows on regardless of the game's speed
	const int wq = g_renderSettings.waterQuality;
	const bool originalWater = wq == RenderSettings::WATER_ORIGINAL;
	const double seconds = SDL_GetTicks() / 1000.0;
	const double surge = (std::sin(6.283185307179586 * std::fmod(seconds / 4.096, 1.0)) + 0.8) * 0.3;
	auto scroll = [&](float wx, float wy, float* out, bool withSurge) {
		const double k = seconds * (1000.0 / 16.0 / 128.0) + (withSurge ? surge * surge : 0.0);
		// (the other levels wrap at 1: a replaced texture need not repeat after half)
		const double wrap = withSurge ? 0.5 : 1.0;
		out[0] = (float)std::fmod(wx * k, wrap);
		out[1] = (float)std::fmod(wy * k, wrap);
	};
	float* water = (float*)(sbdata + 128);
	// (0x5F42E4: the first layer on the wind at 0x901730, the second on 0x901728)
	scroll(0.088f, -0.052f, water + 0, originalWater);
	scroll(0.1f, 0.3f, water + 2, originalWater);
	scroll(0.9f * 0.25f, 0.34f * 0.25f, water + 4, false); // the original's normal field wind, slowed for the finer ripples
	scroll(-0.34f * 0.2f, 0.9f * 0.2f, water + 6, false);
	// the lobby's wind (Wind.h): the HD levels' ripples run along it (the second layer across),
	// faster in a strong wind (its mean and half its gusts: cat's paws), integrated
	if (g_wind.on && !originalWater) {
		static uint64_t last = 0;
		const uint64_t nowNs = SDL_GetTicksNS();
		const double dt = last != 0 ? std::min((nowNs - last) / 1e9, 0.25) : 0.0;
		last = nowNs;
		const double k = (1000.0 / 16.0 / 128.0) * std::clamp(g_wind.speed * (0.5f + 0.5f * g_wind.gust) / WIND_REFERENCE_SPEED, 0.3f, 2.5f) * dt;
		const double dx = g_wind.dir.x, dz = g_wind.dir.z;
		const double v[4] = { dx * 0.2425, dz * 0.2425, -dz * 0.2071, dx * 0.2071 }; // (the fixed layers' speeds)
		for (int i = 0; i < 4; i++) {
			_impl->ripple[i] = std::fmod(_impl->ripple[i] + v[i] * k, 1.0);
			water[4 + i] = (float)_impl->ripple[i];
		}
	}
	// the waves' way, turned once the wind is known (and back without it)
	if (_impl->tideMap && g_tide.on && g_tide.map && _impl->tideBuiltFrom != g_tide.map.get())
		_impl->buildTideMap(ctx, terrain);
	if (_impl->waveBuffer)
		_impl->writeWaves(nullptr, ctx, terrain);
	// 0 the plain colour (Off, or no texture), 1 the textured water, 2 the Original level
	water[8] = !_impl->waterTexture || wq == RenderSettings::WATER_OFF ? 0.0f : originalWater ? 2.0f : 1.0f;
	// the Original level samples the original file, the others the (HD) texture; rebound only
	// when the level changes
	if (_impl->lakeBinding) {
		ITextureView* wv = dgfx->GetTextureView(originalWater && _impl->originalWaterTexture ? _impl->originalWaterTexture : _impl->waterTexture);
		if (wv != _impl->boundWater) {
			_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "inpTexture")->Set(wv, SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
			_impl->boundWater = wv;
		}
	}
	water[9] = 0.1f;  // one texture repeat per two tiles, as the original's
	water[10] = 0.04f;
	// refraction from Low up: the scene target copied before the water (not with multisampling)
	_impl->refraction = false;
	if (wq >= RenderSettings::WATER_LOW && !_impl->frameLakeIndices.empty()) {
		ITexture* target = dgfx->CurrentColorTarget()->GetTexture();
		const TextureDesc& td = target->GetDesc();
		if (td.SampleCount == 1) {
			if (!_impl->sceneCopy || _impl->sceneCopy->GetDesc().Width != td.Width || _impl->sceneCopy->GetDesc().Height != td.Height
				|| _impl->sceneCopy->GetDesc().Format != td.Format) {
				TextureDesc cd;
				cd.Name = "Scene behind the water";
				cd.Type = RESOURCE_DIM_TEX_2D;
				cd.Width = td.Width;
				cd.Height = td.Height;
				cd.Format = td.Format;
				cd.BindFlags = BIND_SHADER_RESOURCE;
				cd.Usage = USAGE_DEFAULT;
				_impl->sceneCopy.Release();
				dgfx->device->CreateTexture(cd, nullptr, &_impl->sceneCopy);
				if (_impl->sceneCopy)
					_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "sceneTexture")->Set(_impl->sceneCopy->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE),
						SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
				// the depth: a depth texture that can also be read
				ITexture* depth = dgfx->CurrentDepthTarget() ? dgfx->CurrentDepthTarget()->GetTexture() : nullptr;
				_impl->depthCopy.Release();
				if (depth && depth->GetDesc().SampleCount == 1) {
					TextureDesc dd = cd;
					dd.Name = "Depth behind the water";
					dd.Format = depth->GetDesc().Format;
					dd.BindFlags = BIND_DEPTH_STENCIL | BIND_SHADER_RESOURCE;
					dgfx->device->CreateTexture(dd, nullptr, &_impl->depthCopy);
				}
				if (_impl->depthCopy)
					_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "depthTexture")->Set(_impl->depthCopy->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE),
						SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
			}
			_impl->refraction = _impl->sceneCopy != nullptr;
		}
	}
	water[11] = _impl->refraction ? 1.0f : 0.0f;
	// (after the depth pre-pass the blobs are in their map already)
	const bool blobsOn = prepared ? _impl->blobsOn : !shadows.blobs.empty();
	_impl->blobsOn = blobsOn;
	float* blobParams = (float*)(sbdata + 176);
	blobParams[0] = blobsOn ? 1.0f : 0.0f;
	blobParams[1] = 1.0f / (terrain->width * tilesize);
	blobParams[2] = 1.0f / (terrain->height * tilesize);
	blobParams[3] = terrain->edge * tilesize;
	float* waterSky = (float*)(sbdata + 192);
	if (wq >= RenderSettings::WATER_LOW) {
		const bool skyOn = shadows.skyLightValid && g_renderSettings.sky;
		for (int c = 0; c < 3; c++) {
			const float fog = ((terrain->fogColor >> (16 - 8 * c)) & 255) / 255.0f;
			// (the sky light as dark as the night's ambient with wkbai's day and night; the fog
			// colour is already, EnvironmentView)
			const float night = g_environment.active ? g_environment.sun.ambient[c] : 1.0f;
			waterSky[c] = skyOn ? shadows.skyLight[0][c] * night : fog;
			waterSky[4 + c] = skyOn ? shadows.skyLight[1][c] * night : fog;
		}
		waterSky[3] = 1.0f;
	}
	else
		std::fill(waterSky, waterSky + 8, 0.0f);
	float* grassParams = (float*)(sbdata + 752);
	grassParams[0] = g_renderSettings.grass ? 1.0f : 0.0f;
	grassParams[1] = std::max(1.0f, g_renderSettings.grassDistance);
	// the waves, the flow and the grass's sway run on the water's steady clock (the game time is
	// nudged by the server's time sync and stops while paused, which made the waves jump or stand)
	grassParams[2] = (float)std::fmod(SDL_GetTicks() / 1000.0, 3600.0);
	// (tests: WKB_CLOCK_FPS=n, the clock a fixed 1/n s a frame, so a run's frames show the water
	// at known times, tools/water/foamseq.py)
	static const float clockFps = [] { const char* e = getenv("WKB_CLOCK_FPS"); return e ? (float)atof(e) : 0.0f; }();
	static uint32_t clockFrames = 0;
	if (clockFps > 0)
		grassParams[2] = (float)(clockFrames++ / (double)clockFps);
	// the waves' height by the lobby's wind (Wind.h; its mean, eased): 1 at the reference speed and
	// without it, 0.35 in a calm, up to 2.2 in a gale
	grassParams[3] = g_wind.on ? std::clamp(0.3f + 0.14f * g_wind.speed, 0.35f, 2.2f) : 1.0f;
	const bool tessOn = _impl->tessellation && g_renderSettings.terrainTessellation > 0;
	g_terrainTessellationActive = tessOn;
	float* tessParams = (float*)(sbdata + 800);
	tessParams[0] = tessOn ? 1.0f : 0.0f;
	tessParams[1] = (float)(2 << g_renderSettings.terrainTessellation); // 4, 8, 16
	// the depth pre-pass's: coarser (its masks need less; "prepassTessDivide" in the settings
	// file for comparisons)
	static const float prepassDivide = std::max(1.0f, g_settings.value<float>("prepassTessDivide", 4.0f));
	if (depthOnly)
		tessParams[1] = std::max(2.0f, tessParams[1] / prepassDivide);
	// the distance of full detail (to a quarter of it; none from 1.25 times it): longer with the level
	static const float tessReach[4] = { 160.0f, 160.0f, 360.0f, 640.0f };
	tessParams[2] = tessReach[std::clamp(g_renderSettings.terrainTessellation, 0, 3)];
	tessParams[3] = (float)terrain->edge;
	{
		// the ground's parallax occlusion mapping (RenderSettings::pomTerrain): the view ray's
		// most and fewest steps, the sun ray's, the relief's depth (TERRAIN_POM_RANGE times
		// RenderSettings::pomTerrainDepth; 0: off)
		static constexpr float POM_LEVELS[4][3] = { { 0, 0, 0 }, { 12, 6, 4 }, { 20, 8, 6 }, { 32, 12, 10 } };
		const float depth = std::clamp(g_renderSettings.pomTerrainDepth, 0.0f, 4.0f);
		const int level = depth > 0.0f ? std::clamp(g_renderSettings.pomTerrain, 0, 3) : 0;
		float* white = (float*)(sbdata + 1504);
		WhiteWaterLight(white);
		white[3] = 1.0f;
		float* pom = (float*)(sbdata + 1488); // (after the ice holes)
		pom[0] = POM_LEVELS[level][0];
		pom[1] = POM_LEVELS[level][1];
		pom[2] = POM_LEVELS[level][2];
		pom[3] = TERRAIN_POM_RANGE * depth;
	}
	float* tessGrid = (float*)(sbdata + 816);
	tessGrid[0] = (float)terrain->width;
	tessGrid[1] = (float)terrain->height;
	tessGrid[2] = tessGrid[3] = 0.0f;
	float* grassLook = (float*)(sbdata + 784);
	// more blades than were built: build them (a moment's pause, once per step of 6)
	if (g_renderSettings.grass && g_renderSettings.grassDensity > _impl->grassBuiltDensity + 1e-3f)
		_impl->buildGrass(dgfx->device, terrain, TerrainGrassBuilder::BuildDensity(g_renderSettings.grassDensity));
	grassLook[0] = std::clamp(g_renderSettings.grassDensity / std::max(_impl->grassBuiltDensity, 1.0f), 0.0f, 1.0f);
	grassLook[1] = std::max(0.0f, g_renderSettings.grassHeight);
	// High water's tessellation by the screen (HS_LakeConst): pieces of 10 pixels, Very high's 8,
	// Ultra's 7 (the waves' surface is then within half a pixel of the true one, and its normals are
	// worked out per pixel: at 7, 5 and 4 pixels the same picture had cost a third more, each small
	// triangle's edge pixels shaded several times over)
	grassLook[2] = 0.5f * (float)dgfx->CurrentColorTarget()->GetTexture()->GetDesc().Height;
	grassLook[3] = wq >= RenderSettings::WATER_ULTRA ? 7.0f : wq == RenderSettings::WATER_VERYHIGH ? 8.0f : 10.0f;
	float* flowParams = (float*)(sbdata + 768);
	flowParams[0] = g_renderSettings.waterFlow ? 1.0f : 0.0f;
	flowParams[1] = 0.7f; // the ripples move at most 0.7 units a second (1.3 stretched them)
	// High water: most pieces per tile edge near the camera and the fade (full detail to a
	// quarter of it, none from 1.25 times it). Ultra: pieces of 20 cm, the shortest wave being over
	// 2 m long, to 250 and 1250 units; Very high between them
	flowParams[2] = wq >= RenderSettings::WATER_ULTRA ? 24.0f : wq == RenderSettings::WATER_VERYHIGH ? 20.0f : 16.0f;
	flowParams[3] = wq >= RenderSettings::WATER_ULTRA ? 1000.0f : wq == RenderSettings::WATER_VERYHIGH ? 800.0f : 600.0f;
	// the reflections: Low a short, coarse ray; Medium and High longer, refined; Very high
	// longer still; Ultra the finest
	float* reflect = (float*)(sbdata + 832);
	// (the frame's copy is there: both kinds of reflection need it; the screen-space ones by
	// their own switch: it had switched the ray-traced ones off too, the play test of 2026-11-12)
	const bool reflections = wq >= RenderSettings::WATER_LOW && _impl->refraction && _impl->depthCopy && !camera->orthoMode;
	reflect[0] = !reflections || !g_renderSettings.ssReflections ? 0.0f : wq == RenderSettings::WATER_LOW ? 12.0f : wq <= RenderSettings::WATER_HIGH ? 24.0f
		: wq == RenderSettings::WATER_VERYHIGH ? 32.0f : 40.0f;
	reflect[1] = camera->projMatrix.m[2][2];
	reflect[2] = camera->projMatrix.m[3][2];
	reflect[3] = wq == RenderSettings::WATER_LOW ? 45.0f : wq <= RenderSettings::WATER_HIGH ? 90.0f
		: wq == RenderSettings::WATER_VERYHIGH ? 115.0f : 140.0f;
	// wkbai's weather (Environment.h): 0 without
	float* weather = (float*)(sbdata + 864);
	weather[0] = g_environment.active ? g_environment.snowCover : 0.0f;
	// (the wet look's own wetness with it on: Environment.h wetLook)
	weather[1] = !g_environment.active ? 0.0f : g_renderSettings.wetSurfaces > 0 ? g_environment.wetLook : g_environment.wetness;
	weather[2] = g_environment.active ? g_environment.waterRise : 0.0f;
	_impl->updateWaterField(ctx, weather[2]);
	weather[3] = g_environment.active ? g_environment.ice : 0.0f;
	float* weather3 = (float*)(sbdata + 896);
	weather3[0] = g_environment.active ? SeaIceReach(g_environment.severity, g_environment.ice) : 0.0f;
	weather3[1] = (float)std::clamp(g_renderSettings.snowQuality, 0, 2);
	weather3[2] = (float)std::clamp(g_renderSettings.iceQuality, 0, 2);
	// the holes artillery broke in the ice (IceHoles; the map's terrain has them, the client's from
	// NETCLIMSG_ICE_HOLES): the 32 nearest the camera
	{
		float* info = (float*)(sbdata + 960);
		float* holes = (float*)(sbdata + 976);
		std::fill(info, info + 4, 0.0f);
		const Terrain* src = mapTerrain ? mapTerrain : terrain;		if (g_environment.active && src && src->waterFrozen && !src->iceHoles.empty()) {
			std::vector<std::pair<float, const Terrain::IceHole*>> near;
			near.reserve(src->iceHoles.size());
			const Vector3& cam = camera->position;
			for (const Terrain::IceHole& h : src->iceHoles)
				near.push_back({ (h.x - cam.x) * (h.x - cam.x) + (h.z - cam.z) * (h.z - cam.z), &h });
			const size_t n = std::min<size_t>(near.size(), 32);
			std::partial_sort(near.begin(), near.begin() + n, near.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
			for (size_t i = 0; i < n; i++) {
				holes[4 * i + 0] = near[i].second->x;
				holes[4 * i + 1] = near[i].second->z;
				holes[4 * i + 2] = near[i].second->radius;
				holes[4 * i + 3] = near[i].second->widest;
			}
			info[0] = (float)n;
		}
	}
	// the lobby's wind for the grass (WindParams)
	float* wind2 = (float*)(sbdata + 944);
	wind2[0] = g_wind.on && g_renderSettings.grass ? (float)std::clamp(g_renderSettings.grassWind, 0, 2) : 0.0f;
	wind2[1] = (float)std::fmod(SDL_GetTicks() / 1000.0, 3600.0);
	// the wet look (RenderSettings::wetSurfaces): the ground's wetness; High's puddles, with the
	// rain now for their rings
	const bool wetLook = g_environment.active && g_renderSettings.wetSurfaces > 0;
	wind2[2] = wetLook ? g_environment.wetLook : 0.0f;
	wind2[3] = wetLook && g_renderSettings.wetSurfaces >= 2 ? 1.0f + std::clamp(g_environment.rain, 0.0f, 1.0f) : 0.0f;
	// the wind field's shelter, uploaded when the client has built it again
	if (_impl->windShelterMap && g_wind.on && g_renderSettings.grassWind >= 2) {
		const uint32_t W = terrain->width, H = terrain->height;
		const size_t n = (size_t)W * H;
		const TextureDesc& d = _impl->windShelterMap->GetDesc();
		const uint64_t nowNs = SDL_GetTicksNS();
		if (d.Width == W && d.Height == H && g_windShelter.revision != _impl->windShelterRevision) {
			// a new map: from what is shown now (the first one at once) to it
			const bool first = _impl->shelterShown.size() != n;
			_impl->windShelterRevision = g_windShelter.revision;
			_impl->shelterTo.resize(n);
			for (uint32_t z = 0; z < H; z++)
				for (uint32_t x = 0; x < W; x++)
					_impl->shelterTo[(size_t)z * W + x] = g_windShelter.at(((int)x - terrain->edge) * 5.0f + 2.5f, ((int)z - terrain->edge) * 5.0f + 2.5f);
			_impl->shelterFrom = first ? _impl->shelterTo : _impl->shelterShown;
			_impl->shelterShown.resize(n);
			_impl->shelterBlendStart = first ? nowNs - 3000000000ull : nowNs;
			_impl->shelterLastUpload = 0;
		}
		const double since = (nowNs - _impl->shelterBlendStart) / 1e9;
		const bool blending = _impl->shelterShown.size() == n && _impl->shelterTo.size() == n && _impl->shelterLastUpload <= _impl->shelterBlendStart + 2000000000ull;
		if (blending && nowNs - _impl->shelterLastUpload >= 120000000ull) {
			_impl->shelterLastUpload = nowNs;
			const float k = (float)std::clamp(since / 2.0, 0.0, 1.0), e = k * k * (3.0f - 2.0f * k);
			std::vector<uint8_t> data(n);
			for (size_t i = 0; i < n; i++) {
				const float v = _impl->shelterFrom[i] + (_impl->shelterTo[i] - _impl->shelterFrom[i]) * e;
				_impl->shelterShown[i] = v;
				data[i] = (uint8_t)std::clamp((int)std::lround(v / 1.5f * 255.0f), 0, 255);
			}
			TextureSubResData sub{ data.data(), (Uint64)W };
			ctx->UpdateTexture(_impl->windShelterMap, 0, 0, Box{ 0, W, 0, H }, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		}
	}
	float* wind = (float*)(sbdata + 928);
	wind[0] = g_wind.dir.x;
	wind[1] = g_wind.dir.z;
	wind[2] = g_wind.on ? g_wind.strength() : 0.0f;
	wind[3] = (float)g_wind.along;
	{
		// The glints' light: the sun's from the moment it rises (a few degrees up: all of it), in its
		// colour (warm low down); else the moon's, by its lit part and height, cool. (By the
		// daylight, which reaches 1 only at about 14 degrees, they had come two hours after a
		// summer sunrise, the play test of 2026-11-13.)
		float* weather4 = (float*)(sbdata + 912);
		float tint[3] = { 1, 1, 1 }, strength = 1.0f;
		if (g_environment.active) {
			const SunState& sun = g_environment.sun;
			const float t = std::clamp((sun.elevation + 0.01f) / 0.06f, 0.0f, 1.0f);
			const float sunGlint = t * t * (3 - 2 * t);
			// (the moon's only once the light comes from it: for an hour after sunset it is still
			// the sun's, a few degrees up, and the moon's glint along it had left a bright column
			// on the sea after the sun had gone, the user's play test 8 of 17.9, 2026-11-30)
			const Vector3 st = sun.sunTrue.normal();
			const bool fromMoon = sun.direction.x * st.x + sun.direction.y * st.y + sun.direction.z * st.z < 0.95f;
			const float moonGlint = fromMoon ? std::clamp(sun.moonLight, 0.0f, 1.0f) * (1.0f - sunGlint) : 0.0f;
			strength = std::max(sunGlint, moonGlint);
			// (under a sky grown over, no disc to mirror: from half cover the glitter fades, gone under
			// full cloud and in rain; under heavy rain's overcast the sun's glitter had lain on the flood
			// as a patch of white flecks, 17.9's view of 3 Player Fallen City, 2026-12-11)
			const float cover = std::clamp((g_environment.cloudCover - 0.5f) / 0.45f, 0.0f, 1.0f);
			strength *= (1.0f - cover * cover * (3 - 2 * cover)) * (1.0f - 0.8f * std::clamp(g_environment.rain * 2.0f, 0.0f, 1.0f));
			const float m = std::max({ sun.colour[0], sun.colour[1], sun.colour[2], 1e-3f });
			const float moon[3] = { 0.78f, 0.86f, 1.0f };
			for (int i = 0; i < 3; i++)
				tint[i] = moon[i] + (sun.colour[i] / m - moon[i]) * sunGlint;
		}
		weather4[0] = tint[0];
		weather4[1] = tint[1];
		weather4[2] = tint[2];
		weather4[3] = 1.0f;
		weather3[3] = strength;
		_impl->glintLight = strength; // (the falls' shadows by it, as the water's)
	}
	float* weather2 = (float*)(sbdata + 880);
	weather2[0] = g_environment.active ? g_environment.dryness : 0.0f;
	weather2[1] = g_environment.active ? g_environment.mud : 0.0f;
	weather2[2] = g_environment.active ? g_environment.riverClock : 0.0f;
	weather2[3] = g_environment.active ? g_environment.flow : 0.0f;
	float* waterMode = (float*)(sbdata + 848);
	waterMode[0] = wq <= RenderSettings::WATER_LOW ? 0.0f : wq <= RenderSettings::WATER_HIGH ? 4.0f : wq == RenderSettings::WATER_VERYHIGH ? 5.0f : 6.0f;
	const bool highOk = _impl->highWaterPipeline && _impl->waterTexture;
	waterMode[1] = (wq == RenderSettings::WATER_MEDIUM || (wq >= RenderSettings::WATER_HIGH && !highOk)) && _impl->mediumWaterPipeline && _impl->waterTexture ? 1.0f : 0.0f;
	// the sky box for the reflections, bound again when it changed
	bool skyBox = g_renderSettings.sky && wq >= RenderSettings::WATER_LOW && !shadows.physicalSky;
	for (int i = 0; i < 5; i++) {
		skyBox = skyBox && shadows.skyFaces[i];
		if (_impl->boundSky[i] != shadows.skyFaces[i]) {
			_impl->boundSky[i] = shadows.skyFaces[i];
			_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, Impl::SKY_NAMES[i])->Set(dgfx->GetTextureView(shadows.skyFaces[i]),
				SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
		}
	}
	// (+2: the water drawn as one field, WaterFieldData: the quads' fades left out, FloodShoreOf)
	waterMode[2] = (skyBox ? 1.0f : 0.0f) + (_impl->field.on ? 2.0f : 0.0f);
	// the ray-traced reflections: over the frame copied before the water, with the frame's
	// ray-tracing scene (built by the scene renderer, drawn before the terrain)
	_impl->rtReflections = reflections && shadows.rayReflectionsOn && shadows.rayShadows && shadows.rayShadows->reflectionsReady()
		&& shadows.rayShadows->reflectionsUsable() && dgfx->CurrentDepthTarget();
	// (2: with the water surface's own sun, made in the same pass: rtWaterSunTexture)
	waterMode[3] = _impl->rtReflections ? (shadows.rayShadows->waterSunReady() ? 2.0f : 1.0f) : 0.0f;
	float* fire = (float*)(sbdata + 224);
	const std::vector<float>& fireLights = shadows.fireLights;
	const int numFires = (int)std::min(fireLights.size() / 7, (size_t)DiligentGfx::ShadowEnvironment::MAX_FIRE_LIGHTS);
	std::fill(fire, fire + 4 + 8 * DiligentGfx::ShadowEnvironment::MAX_FIRE_LIGHTS, 0.0f);
	fire[0] = (float)numFires;
	for (int i = 0; i < numFires; i++) {
		std::copy_n(&fireLights[i * 7], 4, fire + 4 + i * 8);
		std::copy_n(&fireLights[i * 7 + 4], 3, fire + 8 + i * 8);
	}
	ctx->UnmapBuffer(_impl->sunBuffer, MAP_WRITE);

	// Blob shadows into the blob shadow map, one instanced quad each
	if (blobsOn && !prepared) {
		ctx->MapBuffer(_impl->blobBuffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
		float* scale = (float*)mapped;
		scale[0] = blobParams[1];
		scale[1] = blobParams[2];
		scale[2] = scale[3] = 0.0f;
		ctx->UnmapBuffer(_impl->blobBuffer, MAP_WRITE);
		ITextureView* rtv = _impl->blobMap->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		const float white[4] = { 1, 1, 1, 1 };
		ctx->ClearRenderTarget(rtv, white, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetPipelineState(_impl->blobPipeline);
		ctx->CommitShaderResources(_impl->blobBinding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		constexpr size_t maxBlobsPerDraw = 16384; // 384 KiB of the stream buffer
		const size_t numBlobs = shadows.blobs.size() / 6;
		for (size_t first = 0; first < numBlobs; first += maxBlobsPerDraw) {
			const size_t count = std::min(numBlobs - first, maxBlobsPerDraw);
			uint64_t offset = 0;
			IBuffer* ib = dgfx->StreamVertexData(shadows.blobs.data() + first * 6, count * 24, offset);
			ctx->SetVertexBuffers(0, 1, &ib, &offset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
			ctx->Draw(DrawAttribs{ 4, DRAW_FLAG_VERIFY_ALL, (Uint32)count });
		}
		dgfx->RestoreRenderTargets();
		// the terrain samples the map
		StateTransitionDesc barrier{ _impl->blobMap, RESOURCE_STATE_UNKNOWN, RESOURCE_STATE_SHADER_RESOURCE, STATE_TRANSITION_FLAG_UPDATE_STATE };
		ctx->TransitionResourceStates(1, &barrier);
	}
	shadows.blobs.clear();

	// Visible chunks: a chunk is culled when all corners of its bounding box lie outside the same
	// clip plane (row vectors: clip = (x, y, z, 1) * sceneMatrix; depth 0..w).
	const Matrix& m = camera->sceneMatrix;
	auto visible = [&](const Vector3& lo, const Vector3& hi) {
		int outside[6] = {};
		for (int i = 0; i < 8; i++) {
			const float x = (i & 1) ? hi.x : lo.x, y = (i & 2) ? hi.y : lo.y, z = (i & 4) ? hi.z : lo.z;
			const float cx = x * m._11 + y * m._21 + z * m._31 + m._41;
			const float cy = x * m._12 + y * m._22 + z * m._32 + m._42;
			const float cz = x * m._13 + y * m._23 + z * m._33 + m._43;
			const float cw = x * m._14 + y * m._24 + z * m._34 + m._44;
			outside[0] += cx < -cw; outside[1] += cx > cw;
			outside[2] += cy < -cw; outside[3] += cy > cw;
			outside[4] += cz < 0; outside[5] += cz > cw;
		}
		for (int n : outside)
			if (n == 8)
				return false;
		return true;
	};
	if (_impl->indicesDirty)
		_impl->uploadIndices(dgfx->device);
	for (auto& list : _impl->frameIndices)
		list.clear();
	_impl->frameLakeIndices.clear();
	// a range drawn: joined to the one before when it follows on
	auto addRange = [](std::vector<MultiDrawIndexedItem>& items, const Impl::IndexRange& r) {
		if (r.count == 0)
			return;
		if (!items.empty() && items.back().FirstIndexLocation + items.back().NumIndices == r.first)
			items.back().NumIndices += r.count;
		else {
			MultiDrawIndexedItem it;
			it.NumIndices = r.count;
			it.FirstIndexLocation = r.first;
			items.push_back(it);
		}
	};
	// wkbai's floods: the flooded land's water (AddFloodWater) instead of EnvironmentView's sheet
	const bool flooding = g_environment.active && g_environment.waterRise > 0.05f;
	g_terrainDrawsFlood = true;
	std::vector<const Impl::Chunk*> grassChunks;
	for (const Impl::Chunk& chunk : _impl->chunks) {
		if (!visible(chunk.low, chunk.high))
			continue;
		if (chunk.grassCount > 0 || _impl->grassStreaming) {
			// within the grass distance of the camera, by the box's nearest point
			const Vector3& cam = camera->position;
			const float dx = std::max({ chunk.low.x - cam.x, 0.0f, cam.x - chunk.high.x });
			const float dz = std::max({ chunk.low.z - cam.z, 0.0f, cam.z - chunk.high.z });
			const float dy = std::max({ chunk.low.y - cam.y, 0.0f, cam.y - chunk.high.y });
			if (dx * dx + dy * dy + dz * dz < g_renderSettings.grassDistance * g_renderSettings.grassDistance)
				grassChunks.push_back(&chunk);
		}
		for (const auto& [index, range] : chunk.landRanges)
			addRange(_impl->frameIndices[index], range);
		addRange(_impl->frameLakeIndices, chunk.lakeRange);
		if (flooding)
			addRange(_impl->frameLakeIndices, chunk.floodRange);
	}

	// the visible ranges of an index buffer (landIndices, lakeIndices) in one multi-draw
	auto drawIndices = [&](const std::vector<MultiDrawIndexedItem>& items, bool water = false) {
		IBuffer* ib = water ? _impl->lakeIndices.RawPtr() : _impl->landIndices.RawPtr();
		if (items.empty() || !ib)
			return;
		ctx->SetIndexBuffer(ib, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		MultiDrawIndexedAttribs md;
		md.DrawCount = (Uint32)items.size();
		md.pDrawItems = items.data();
		md.IndexType = VT_UINT32;
		md.Flags = DRAW_FLAG_VERIFY_ALL;
		ctx->MultiDrawIndexed(md);
	};

	// the depth pre-pass's masks of this frame, or white (unread: FogBuffer.LightMasks is 0)
	auto withMasks = [&](IShaderResourceBinding* srb) {
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "lightRtMask")->Set(shadows.lightRtMask ? shadows.lightRtMask : dgfx->GetTextureView(nullptr));
		srb->GetVariableByName(SHADER_TYPE_PIXEL, "lightAoMask")->Set(shadows.lightAo ? shadows.lightAo : dgfx->GetTextureView(nullptr));
		return srb;
	};
	IBuffer* vb = _impl->trnVertexBuffer;
	const Uint64 vbOffset = 0;
	// Extend map's far rings: their visible blocks, into the depth pre-pass or shaded
	// (sea: the far sea with the water's binding, after the land)
	auto drawFar = [&](bool depth, bool sea = false) {
		IPipelineState* pso = depth ? _impl->farDepthPipeline.RawPtr() : sea ? _impl->farSeaPipeline.RawPtr() : _impl->farPipeline.RawPtr();
		if (!pso || !_impl->farVertexBuffer || !_impl->farIndexBuffer || _impl->farBlocks.empty() || _impl->texturePairs.empty())
			return;
		if (sea && !_impl->lakeBinding)
			return;
		IBuffer* fvb = _impl->farVertexBuffer;
		ctx->SetVertexBuffers(0, 1, &fvb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
		ctx->SetIndexBuffer(_impl->farIndexBuffer, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetPipelineState(pso);
		ctx->CommitShaderResources(sea ? withMasks(_impl->lakeBinding) : withMasks(_impl->binding(dgfx, 0)), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		for (const FarBlock& b : _impl->farBlocks) {
			if (!visible(Vector3(b.lo[0], b.lo[1], b.lo[2]), Vector3(b.hi[0], b.hi[1], b.hi[2])))
				continue;
			DrawIndexedAttribs da{ b.count, VT_UINT32, DRAW_FLAG_VERIFY_ALL };
			da.FirstIndexLocation = b.first;
			ctx->DrawIndexed(da);
		}
	};
	if (depthOnly) {
		// the depth pre-pass: the ground's depth alone, into the lighting depth (which stays
		// bound for renderWaterDepth)
		PROFILE_SCOPE("Ground depth");
		ctx->SetRenderTargets(0, nullptr, _impl->depthTarget, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		ctx->SetVertexBuffers(0, 1, &vb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
		ctx->SetPipelineState(g_terrainTessellationActive && _impl->tessDepthPipeline ? _impl->tessDepthPipeline : _impl->depthPipeline);
		for (size_t t = 0; t < _impl->texturePairs.size(); t++) {
			if (_impl->frameIndices[t].empty())
				continue;
			ctx->CommitShaderResources(withMasks(_impl->binding(dgfx, t)), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			drawIndices(_impl->frameIndices[t]);
		}
		drawFar(true);
		_impl->prepared = true;
		return;
	}
	{
		PROFILE_SCOPE("Ground");
		ctx->SetVertexBuffers(0, 1, &vb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
		ctx->SetPipelineState(g_terrainTessellationActive ? _impl->tessPipeline : _impl->pipeline);
		for (size_t t = 0; t < _impl->texturePairs.size(); t++) {
			if (_impl->frameIndices[t].empty())
				continue;
			ctx->CommitShaderResources(withMasks(_impl->binding(dgfx, t)), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			drawIndices(_impl->frameIndices[t]);
		}
	}
	{
		PROFILE_SCOPE("Far rings");
		drawFar(false);
	}
	// the far land's trees (RenderSettings::farLandTrees): the visible blocks' trees, a quad each
	if (g_renderSettings.farLandTrees && _impl->farTreesReady && _impl->farTreePipeline && _impl->farTreeBinding
		&& _impl->farTreeBuffer && !_impl->texturePairs.empty()) {
		PROFILE_SCOPE("Far trees");
		IBuffer* tvb = _impl->farTreeBuffer;
		ctx->SetVertexBuffers(0, 1, &tvb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
		// (the visible blocks' trees: their ranges, gathered once for both passes)
		std::vector<const FarTreeRange*> shown;
		const size_t nb = std::min(_impl->farBlocks.size(), _impl->farTreeRanges.size());
		for (size_t b = 0; b < nb; b++) {
			const FarTreeRange& r = _impl->farTreeRanges[b];
			if (!r.count)
				continue;
			const FarBlock& fb = _impl->farBlocks[b];
			// (the trees stand up to 40 units above the ground, their shadows up to 100 units off)
			if (!visible(Vector3(fb.lo[0] - 100.0f, fb.lo[1], fb.lo[2] - 100.0f), Vector3(fb.hi[0] + 100.0f, fb.hi[1] + 40.0f, fb.hi[2] + 100.0f)))
				continue;
			shown.push_back(&r);
		}
		auto drawTrees = [&](IPipelineState* pso) {
			ctx->SetPipelineState(pso);
			ctx->CommitShaderResources(withMasks(_impl->binding(dgfx, 0)), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			ctx->CommitShaderResources(_impl->farTreeBinding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			for (const FarTreeRange* r : shown) {
				DrawAttribs da;
				da.NumVertices = 6;
				da.NumInstances = r->count;
				da.FirstInstanceLocation = r->first;
				da.Flags = DRAW_FLAG_VERIFY_ALL;
				ctx->Draw(da);
			}
		};
		// their ground shadows first (on the ground alone), then the trees over them
		if (g_renderSettings.farLandTreeShadows && _impl->farTreeShadowPipeline)
			drawTrees(_impl->farTreeShadowPipeline);
		drawTrees(_impl->farTreePipeline);
	}
	// the near trees' ground shadows (RenderSettings::treeGroundShadows): where the sun's shadow
	// map doesn't reach, without ray-traced shadows (theirs reach every tree)
	const bool rtShadowsNow = shadows.rayShadowsOn && shadows.rayShadows && shadows.rayShadows->valid();
	if (g_renderSettings.treeGroundShadows && !rtShadowsNow && shadows.forest && _impl->nearTreeShadowPipeline
		&& !_impl->texturePairs.empty()) {
		PROFILE_SCOPE("Tree ground shadows");
		const Forest& forest = *shadows.forest;
		const uint32_t now = SDL_GetTicks();
		if (_impl->nearTreeForest != &forest || (_impl->nearTreeVersion != forest.version && now - _impl->nearTreeBuiltAt >= 500)) {
			_impl->buildNearTreeShadows(dgfx->device, ctx, forest, terrain);
			_impl->nearTreeForest = &forest;
			_impl->nearTreeVersion = forest.version;
			_impl->nearTreeBuiltAt = now;
		}
		if (_impl->nearTreeBuffer && _impl->nearTreeCount) {
			IBuffer* nvb = _impl->nearTreeBuffer;
			ctx->SetVertexBuffers(0, 1, &nvb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
			ctx->SetPipelineState(_impl->nearTreeShadowPipeline);
			ctx->CommitShaderResources(withMasks(_impl->binding(dgfx, 0)), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			DrawAttribs da;
			da.NumVertices = 6;
			da.NumInstances = (Uint32)_impl->nearTreeCount;
			da.Flags = DRAW_FLAG_VERIFY_ALL;
			ctx->Draw(da);
		}
	}
	withMasks(_impl->lakeBinding);

	// ----- Grass -----
	if (g_renderSettings.grass && _impl->grassStreaming && _impl->grassBuffer && !grassChunks.empty())
		_impl->streamGrass(ctx, grassChunks, camera->position);
	if (g_renderSettings.grass && _impl->grassBuffer && !grassChunks.empty()) {
		PROFILE_SCOPE("Grass");
		ctx->SetPipelineState(_impl->grassPipeline);
		IBuffer* gvb = _impl->grassBuffer;
		ctx->SetVertexBuffers(0, 1, &gvb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
		ctx->CommitShaderResources(_impl->lakeBinding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		for (const Impl::Chunk* chunk : grassChunks) {
			if (!chunk->grassCount)
				continue;
			DrawAttribs draw;
			draw.NumVertices = 9;
			draw.NumInstances = chunk->grassCount;
			draw.FirstInstanceLocation = chunk->grassFirst;
			draw.Flags = DRAW_FLAG_VERIFY_ALL;
			ctx->Draw(draw);
		}
	}

	// ----- Water -----
	// (the opaque scene is done: FSR 3.1's reactive mask compares the rest against it)
	dgfx->MarkOpaqueSceneDone();
	// (the far sea after the frame's copy: it mirrors the far land in it)
	const bool nearWater = _impl->lakeVertexBuffer && !_impl->frameLakeIndices.empty();
	const bool farSea = _impl->farSeaPipeline && _impl->lakeBinding && !_impl->farBlocks.empty();
	if (nearWater || farSea) {
		PROFILE_SCOPE("Water");
		if (_impl->refraction) {
			ctx->SetRenderTargets(0, nullptr, nullptr, RESOURCE_STATE_TRANSITION_MODE_NONE);
			CopyTextureAttribs copy(dgfx->CurrentColorTarget()->GetTexture(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION,
				_impl->sceneCopy, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			ctx->CopyTexture(copy);
			if (_impl->depthCopy && dgfx->CurrentDepthTarget()) {
				CopyTextureAttribs dcopy(dgfx->CurrentDepthTarget()->GetTexture(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION,
					_impl->depthCopy, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->CopyTexture(dcopy);
			}
			dgfx->RestoreRenderTargets();
		}
		if (farSea)
			drawFar(false, true);
	}
	if (nearWater) {
		// the ray-traced reflections of the flat water, into the texture the water's pixels read
		if (_impl->rtReflections) {
			PROFILE_SCOPE("Water reflections");
			const float fallback[3] = { shadows.skyLight[1][0] * 0.4f, shadows.skyLight[1][1] * 0.4f, shadows.skyLight[1][2] * 0.4f };
			ITextureView* refl = shadows.rayShadows->beginWaterReflections(ctx, dgfx->transformBuffer, _impl->sceneCopy, _impl->depthCopy,
				dgfx->CurrentDepthTarget(), camera->position, camera->projMatrix.m[2][2], camera->projMatrix.m[3][2], fallback);
			if (refl) {
				IBuffer* rvb = _impl->lakeVertexBuffer;
				ctx->SetVertexBuffers(0, 1, &rvb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
				drawIndices(_impl->frameLakeIndices, true);
				dgfx->RestoreRenderTargets();
				if (_impl->boundReflections != refl) {
					_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "rtReflectTexture")->Set(refl, SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
					_impl->boundReflections = refl;
				}
				ITextureView* sunView = shadows.rayShadows->waterSunView();
				if (sunView && _impl->boundWaterSun != sunView) {
					_impl->lakeBinding->GetVariableByName(SHADER_TYPE_PIXEL, "rtWaterSunTexture")->Set(sunView, SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
					_impl->boundWaterSun = sunView;
				}
			}
		}
		// High and Ultra tessellated, Medium (or High without tessellation) flat with High's pixels
		PROFILE_SCOPE("Near water");
		const int wq = g_renderSettings.waterQuality;
		const bool high = wq >= RenderSettings::WATER_HIGH && _impl->highWaterPipeline && _impl->waterTexture;
		const bool medium = !high && wq >= RenderSettings::WATER_MEDIUM && _impl->mediumWaterPipeline && _impl->waterTexture;
		ctx->SetPipelineState(high ? _impl->highWaterPipeline : medium ? _impl->mediumWaterPipeline : _impl->lakePipeline);
		IBuffer* lvb = _impl->lakeVertexBuffer;
		ctx->SetVertexBuffers(0, 1, &lvb, &vbOffset, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
		ctx->CommitShaderResources(_impl->lakeBinding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		drawIndices(_impl->frameLakeIndices, true);
	}
	// ----- Waterfalls, over the water -----
	// (with the frame behind the water when it was copied in this frame; FSR 3.1's reactive
	// mask takes them as moving transparency, like the particles)
	dgfx->MarkWaterDone();
	if (_impl->waterfalls) {
		PROFILE_SCOPE("Waterfalls");
		const bool copied = _impl->refraction && _impl->lakeVertexBuffer && !_impl->frameLakeIndices.empty();
		_impl->waterfalls->render(camera, copied ? _impl->sceneCopy->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE) : nullptr,
			copied && _impl->depthCopy ? _impl->depthCopy->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE) : nullptr, _impl->glintLight);
	}

	shadows.staticShadowValid = false;
}

