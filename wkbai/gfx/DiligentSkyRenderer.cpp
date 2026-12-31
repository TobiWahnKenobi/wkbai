// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

// The original's sky (traced, see docs/re/sky-and-fog.md): each side of the cube is drawn as a
// grid whose rows lie at constant elevation, tan(elevation) = (k/9)^2 for k = 0..8, plus a row
// at the bottom edge, with UVs that are the plain cube projection of those directions. Each row
// gets a fog factor, so the sky fades into the fog colour over the lowest ~11 degrees, and below
// the horizon it is all fog. Here the cube is looked up per pixel with the same projection, and
// the fog follows the rows' values, interpolated in between as the original's vertex fog is.

#include "AirFog.h"
#include "DiligentSkyRenderer.h"
#include "ShaderCache.h"
#include <chrono>
#include "../util/LoadingProgress.h"
#include "renderer_diligent.h"
#include "DiligentClouds.h"
#include "GpuProfiler.h"
#include "bitmap.h"
#include "RenderSettings.h"
#include "../terrain.h"
#include "../Camera.h"
#include "../file.h"
#include "../util/util.h"
#include "../Environment.h"
#include "../settings.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <vector>
#include <future>

using namespace Diligent;

static const char skyShaderCode[] = R"---(
Texture2D skyFront;
Texture2D skyRight;
Texture2D skyBack;
Texture2D skyLeft;
Texture2D skyTop;
Texture2D skyBottom; // only in a full six-face sky (no shipped sky has one)
Texture2D<float> tBefore; // the depth pre-pass's depth, for PS_Clouds (1 everywhere: none)
Texture2D tClouds;   // the dynamic clouds (PS_Clouds): their light, the sky's transmittance
SamplerState skySampler;

cbuffer FogBuffer
{
	float4 FogColor;
	float FogStartDist;
	float FogEndDist;
	float HdrLook;    // 2 the scene (the light before the curve, into the float target), 1 the back buffer
	float HdrContrast; // the HDR look's filmic contrast (LookCurve): 0 none (night) to 1 (day)
	float4 FogCamera;
	float4 Grade; // exposure, brightness, contrast, saturation
	float4 EdgeFog;
	float4 LightMasks;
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
)---" WKB_FOG_AMOUNT_HLSL WKB_LOCAL_FOG_TINT_HLSL R"---(

// The haze's colour along a direction (the distance and edge fog's, the sky's horizon band): at
// dawn and dusk the physical sky's own horizon there, warm and bright towards the low sun,
// dimmer away from it, instead of the haze's one grey all round, dimmed with the night's ambient
// (the sun set in smog, the play test of 2026-11-09); FogColor by day
// No sky, haze or cloud colour greener than it is red or blue: the dawn's orange band mixed
// with its blue above went olive-green, the clouds and the horizon green at sunrise (the user's
// play test 18, L6: "Sunrise clouds look green in the distance", "Horizon also has a greenish
// tint now"); teal and yellow pass as they are
// (its brightness kept: the green taken off given back to all three alike, so a yellow-to-blue
// blend passes through a pale near-white as a real sky's; cut alone, the blend went red and
// violet, a dark band between the yellow and the blue, the user's play test 18: "Why is there a
// red band in the sky? Separating yellow from blue?")
float3 NoGreen(float3 c)
{
	const float excess = max(c.g - max(c.r, c.b), 0);
	return c + float3(0.59, -0.41, 0.59) * excess;
}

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
float3 LocalFogTint(float3 haze, float3 v); // (AirFog.h)
float3 FogTint(float3 worldPos)
{
	const float3 v = worldPos - FogCamera.xyz;
	return LocalFogTint(FogTintDir(v), v);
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
	// with the air's fog (AirFog.h) at least its haze over that length: a humid or rainy day's far
	// land gone in it, a clear day's horizon line as it was
	if (AirInfo.x != 0)
		air = 1 - (1 - air) * exp(-AirDepth(FogCamera.xyz, FogCamera.xyz + rd * min(t, 1e7), min(t, 1e7)));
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


// (the scene's float target holds the light before the picture's curve, which the composite applies:
// PS_Composite, LookRedo)
float3 GradeColour(float3 c)
{
	c *= Grade.x;
	c = lerp(dot(c, float3(0.299, 0.587, 0.114)).xxx, c, Grade.w);
	return max((c - 0.5) * Grade.z + 0.5 + Grade.y, 0);
}

// Linear lighting, as the models' and the water's: the
// clouds' light summed and the clouds laid over the sky in linear light (gamma 2.2), the sky's own
// colours, the haze and the fog as they were (display values).
float3 Lin(float3 c)
{
	return sign(c) * pow(abs(c), 2.2);
}
float3 Unlin(float3 c)
{
	return sign(c) * pow(abs(c), 1 / 2.2);
}
// premultiplied clouds (rgb: their light, a: the sky's transmittance) to and from linear light:
// the colour under the cover converted, the cover kept
float4 LinPremul(float4 v)
{
	const float cov = 1 - v.a;
	return float4(cov > 1e-4 ? Lin(max(v.rgb, 0) / cov) * cov : 0, v.a);
}
float4 UnlinPremul(float4 v)
{
	const float cov = 1 - v.a;
	return float4(cov > 1e-4 ? Unlin(max(v.rgb, 0) / cov) * cov : 0, v.a);
}

cbuffer SkyBuffer
{
	float4 CamForward; // w: tan(fov y / 2) * aspect
	float4 CamRight;   // w: tan(fov y / 2)
	float4 CamUp;
	float4 SkyFront;   // world direction of sky_front.tga
	float4 SkyRight;   // world direction of sky_right.tga; w: the physical sky model (RenderSettings::skyModel 1)
	float4 SkyFlags;   // x: the sky has all six faces, y: the dynamic clouds' layer (tClouds), z: the frame (its jitter),
	                   // w: the clouds' quality (RenderSettings::cloudQuality, 0-3)
	// wkbai's day and night (g_environment; NightSky): the sun's own direction (below the horizon
	// at night), w: how much night (0 by day or without the clock); the moon's direction, w: how
	// much of it shows (its height, the night)
	float4 SkySun;
	float4 SkyMoon;
	// the stars' turn: the world's direction to a star's place on the sky (rows of a rotation);
	// SkyStarX.w: the moon's lit part (0 new .. 1 full: its glow, its light on the air)
	float4 SkyStarX;
	float4 SkyStarY;   // w: the clouds' detail (RenderSettings::cloudDetail, 0-4)
	float4 SkyStarZ;
	// the sky box under the weather's clouds (dynamicClouds below 3: no volumetric clouds over
	// it): the overcast's colour, w how much (0: the box as it is)
	float4 SkyOvercast;
	// the clouds' view of the ground (Cloud detail Very high and Ultra): the terrain's albedo map
	// and the water per tile over the map (ShadowEnvironment::giAlbedo, cloudWater): their corner
	// x, z, 1 / width, 1 / depth in world units
	float4 SkyGround;
	// the air's aerosol (EnvironmentView::Air, AtmAir): x its Mie against the model's own, y 1 /
	// its scale height (km); SkyAirExt: its extinction per channel against its scattering
	float4 SkyAir;
	float4 SkyAirExt;
	// the clouds' reuse between frames (RenderSettings::cloudReuse, PS_CloudsJoin): the last frame's
	// camera as CamForward, CamRight, CamUp (CloudWasUp.w: 1 there is a last frame's picture to take
	// from, 2 one and a lightning flash now), its place moved on with the clouds' drift since (w: 1 the
	// reuse is on); the scene's size and which pixel of each 2 x 2 is marched this frame
	float4 CloudWasForward;
	float4 CloudWasRight;
	float4 CloudWasUp;
	float4 CloudWasAt;
	float4 CloudReuse;
};
Texture2D tQuarter;             // this frame's marched pixels (PS_CloudsQuarter), a quarter of them
Texture2D<float> tQuarterDist;  // how far off their cloud is; -1 what stands before the sky
Texture2D tWas;                 // the last frame's clouds, all pixels (PS_CloudsJoin)
Texture2D<float> tWasDist;
Texture2D cloudGround;        // the terrain's colour from above, mips (the GI's albedo map)
Texture2D<float> cloudWaterTex; // how much of a tile is under water, mips

// a hash of a 3D cell (0-1, three values): David Hoskins' "Hash without Sine" (hash33), under
// its MIT licence, not the GPL:
//   Copyright (c) 2014 David Hoskins.
//   Permission is hereby granted, free of charge, to any person obtaining a copy of this software
//   and associated documentation files (the "Software"), to deal in the Software without
//   restriction, including without limitation the rights to use, copy, modify, merge, publish,
//   distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the
//   Software is furnished to do so, subject to the following conditions: The above copyright
//   notice and this permission notice shall be included in all copies or substantial portions of
//   the Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
//   PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
//   LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
//   OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
//   DEALINGS IN THE SOFTWARE.
float3 Hash33(float3 p)
{
	p = frac(p * float3(0.1031, 0.1030, 0.0973));
	p += dot(p, p.yxz + 33.33);
	return frac((p.xxy + p.yxx) * p.zyx);
}

// a dither of the 8-bit output (triangular, +-1 level): no bands in the sky's smooth gradients
float3 Dither(float2 pos)
{
	float3 a = Hash33(float3(pos, SkyFlags.z));
	float3 b = Hash33(float3(pos + 37.7, SkyFlags.z + 11));
	return (a + b - 1) / 255;
}

struct VS_OUTPUT
{
	float4 Pos : SV_POSITION;
	float2 Ndc : TEXCOORD0;
};

VS_OUTPUT VS(uint id : SV_VertexID)
{
	VS_OUTPUT output;
	float2 p = float2((id << 1) & 2, id & 2) * 2 - 1; // full-screen triangle
	output.Pos = float4(p, 1, 1);
	output.Ndc = p;
	return output;
}

// The original's fog per grid row: rows at tan(elevation) = 0, 1/81, 4/81, 9/81, 16/81 have
// fog alpha 0, 0, 40, 180, 255 (255 = no fog).
float SkyFog(float t)
{
	if (t <= 1.0 / 81) return 1;
	// (eased in: the haze's flat band under it and this ramp met in a kink, a faint line just over
	// the horizon, the play test of 2026-11-09; at 4/81 the slopes now nearly meet the next ramp's)
	if (t <= 4.0 / 81) { float x = (t - 1.0 / 81) / (3.0 / 81); return lerp(1, 1 - 40.0 / 255, x * x); }
	if (t <= 9.0 / 81) return lerp(1 - 40.0 / 255, 1 - 180.0 / 255, (t - 4.0 / 81) / (5.0 / 81));
	if (t <= 16.0 / 81) return lerp(1 - 180.0 / 255, 0, (t - 9.0 / 81) / (7.0 / 81));
	return 0;
}

Texture3D cloudShape;  // r: Perlin-Worley, g/b/a: Worley at 4, 8, 16 cells (tiling, 64^3)
Texture3D cloudDetail; // r/g/b: Worley at 4, 8, 16 cells (tiling, 32^3)
SamplerState cloud3DSampler;
SamplerState highNoiseSampler; // (as cloudNoiseSampler, anisotropic 16x: the cirrus' smear, HighNoiseLine)

static const float SHAPE_PERIOD = 480, DETAIL_PERIOD = 120; // world units per tile

float Remap(float x, float a, float b, float c, float d)
{
	return c + (x - a) / max(b - a, 1e-4) * (d - c);
}

// Cloud detail High (SkyStarY.w 2): the cumulonimbus as real ones are (the play test of
// 2026-11-09: cones going up into the sky): straight towers on the deck's flat base, their sides
// billowing out in lumps (a 3D noise of a few hundred units, changing up the tower), to an anvil
// that spreads out from about three quarters of the layer, downwind and wider the higher (several
// times the tower across), flat under the layer's top. x: the towers, y: the anvils.
float2 StormCellsHigh(float3 p, float h, float lod, float widen)
{
	// (2026-12-22: seen whole from outside they were boxes, one straight wall up to a flat top. Now each
	// place in a cell has its own height: the cell's middle the tallest, falling to low shoulders at
	// its rim (the flanking towers), and on that domes some hundred units across, the turrets; the
	// surface pushed in and out by two octaves of 3D billows, sideways as well as up)
	float4 s = cloudShape.SampleLevel(cloud3DSampler, p / 1900 + float3(0.31, 0.17, 0.67), max(lod - 1, 0));
	float4 s2 = cloudShape.SampleLevel(cloud3DSampler, p / 700 + float3(0.13, 0.71, 0.37), max(lod, 0));
	const float billow = s.g * 0.55 + s.b * 0.3 + s.a * 0.15 - 0.5, turret = s2.g * 0.6 + s2.b * 0.4 - 0.5;
	// (the cell and its domes looked up aside by the billows, 300 units and more: bulges and overhangs up
	// the sides, where a height for each place alone left smooth cliffs)
	const float2 aside = (float2(s.g - s.b, s.b - s.a) * 620 + float2(s2.g - s2.b, s2.b - s2.a) * 270) * smoothstep(0.08, 0.5, h); // (little at the foot: there it tore the tower into loose scraps, which a lightning flash lit up like broken glass)
	const float2 dp = p.xz + aside - CloudDrift();
	const float n = StormCell(p.xz + aside, lod);
	const float domes = cloudNoise.SampleLevel(cloudNoiseSampler, dp / 5200 + float2(0.27, 0.61), max(lod - 1, 0)).b;
	const float core = saturate((n - 0.625 + widen - billow * 0.05) / 0.075);
	float high = lerp(0.12, 0.86, sqrt(core)) + (domes - 0.45) * 0.55 * smoothstep(0, 0.3, core) + billow * 0.22 + turret * 0.12;
	// (a little of the cell narrower than its shoulders at the very base; the strongest domes through the anvil)
	high = min(high, 1.02);
	float tower = saturate((high - h) / 0.14) * smoothstep(0, 0.3, core + turret * 0.15);
	float spread = smoothstep(0.72, 0.97, h);
	float a = StormCell(p.xz - CloudFront.xy * (spread * 3200), lod);
	// the anvil: ice, a smooth sheet combed into fibres along the wind, thinning towards its rim; its
	// underside in pouches (the mammatus)
	const float2 w = CloudFront.xy;
	const float2 f = float2(dot(dp, w) * 0.14, dot(dp, float2(-w.y, w.x)));
	const float fibre = cloudNoise.SampleLevel(cloudNoiseSampler, f / 1700 + float2(0.21, 0.67), max(lod - 1, 0)).a - 0.5;
	float anvil = saturate((a - lerp(0.645, 0.555, spread) - billow * 0.03 - fibre * 0.035 * spread) / 0.075)
		* smoothstep(0.71, 0.80, h + turret * 0.08) * lerp(1, 0.8 + fibre * 0.5, spread);
	return float2(tower, anvil);
}

// Cloud detail Medium and High (SkyStarY.w 1 and 2): how dense the layer is by region (the play
// test of 2026-11-09: one uniform deck): two octaves of the smooth noise (about 2.6 km and 900
// units across), drifting with the wind; 0.35 to 1.5 times.
float DensityRegions(float2 xz, float footprint)
{
	float2 dp = xz - CloudDrift();
	float r = cloudNoise.SampleLevel(cloudNoiseSampler, dp / 2600 + float2(0.43, 0.17), max(log2(footprint * 256 / 2600), 0)).a * 0.65
		+ cloudNoise.SampleLevel(cloudNoiseSampler, dp / 900 + float2(0.29, 0.61), max(log2(footprint * 256 / 900), 0)).a * 0.35;
	return lerp(0.35, 1.5, smoothstep(0.3, 0.72, r));
}

// The cloud layer's density at a point (Schneider, "The Real-time Volumetric Cloudscapes of
// Horizon Zero Dawn"): the 3D Perlin-Worley shape within a rounded height profile, cut by the
// cover over the map (the same as the ground shadows'), its edges eroded by 3D Worley detail,
// wispy towards the base and billowy towards the top. The cloud tops vary by region through
// their own noise (not the cover: tops following the cover made a cone of every peak of it), and
// the shape is 3D (a 2D shape stretched up the layer gave vertical streaks). footprint: the
// pixel's size there in world units, for the noise's mip levels; detail: with the erosion (the
// light's steps go without).
// the density's regions at the view's step (DensityRegions, Medium and High; 1 on Low): the
// march sets it once per step, the light's steps reuse it (sampling it again in each of them
// cost half a millisecond at Ultra)
static float cRegion = 1;
// and the 2D fields' offset there (CloudWarp; its light steps reuse it, the noise is broad)
static float2 cWarp = 0;
// and how far off the view's step is (0 within 600 units, 1 from 2500): the cumulus' edges by
// distance. Near, soft (modernization's erosion, no firm edge: close up the firm one cut hard white
// outlines and flecks); far, firm (8187cc4's deeper erosion and its sharp outline: a soft edge
// kilometres off blurred the clouds into grey blobs). The user, 2026-12-20: "the more outlinish
// structured look was better at far distances but the more soft look was better when near"
static float cFar = 0;
// whether the density is asked by the coarse march through empty sky (MarchClouds): then the most
// cloud the billows below could leave there, so no cloud is stepped over
static bool cCoarse = false;
// and how far out on a billow the view's step is (0 in a crease between them, 1 on a crest; 0.5
// without them): the creases shaded a little
static float cBulge = 0.5;

// High: the offset's direction at a point (-0.5 to 0.5; changing with the height h)
float2 CloudWarp(float2 xz, float h, float lod)
{
	return cloudNoise.SampleLevel(cloudNoiseSampler, xz / 1100 + float2(h * 0.43, h * 0.29) + float2(0.07, 0.53), max(lod - 1, 0)).rg - 0.5;
}

static float cCoverAt = 0; // the cover at the view's step (MarchClouds)
static float cLift = 0; // and how far the cloud there is lifted off the layer's base (a share of the layer; CloudDensity)
static bool cLight = false; // (a light's step asks)
// (CloudAt first, once at the view's step: its light's and flash's samples take the same weather. The
// front is 700 units wide and the light reaches a few hundred; two samples for each of them while one passed)
float CloudDensity(float3 p, float lod, float footprint, bool detail)
{
	const int detailLevel = (int)SkyStarY.w; // (the cloudDetail texture is the erosion's)
	float h = saturate((p.y - cShape.z) / cShape.w);
	// leaning with the wind, further the higher: looked up as if it stood upright
	p.xz -= CloudAloft.zw * max(p.y - cShape.z, 0);
	// the coverage (CloudCover, as the ground shadows')
	const float stratus = cWeather.x, storm = cWeather.y;
	// fair-weather cumulus denser than a sheet or a storm's deck: a crisp edge (clear to opaque
	// within a few units) and bright tops over shaded bases; at the old density a cumulus a few
	// kilometres off was a soft grey blob (the user's play test 18 of 17.9, 2026-12-15: "clouds
	// are too uniformly grey ... so little structure", beside a photo of crisp cumulus)
	const float puff = lerp(1, 2.2, (1 - stratus) * (1 - saturate(storm * 2)));
	// (and their thin fringe cut away: denser alone, the fringe went opaque too and a third of the
	// sky's cumulus grew to an overcast)
	const float edgeCut = 0.07 * (puff - 1);
	// High: the map's 2D fields (the cover, the storm cells, the tops) looked up a
	// little aside, by an offset that changes with the height, more higher up: the 2D cover alone,
	// the same all up the layer, made the clouds' sides straight walls, seen from below as
	// streaks and spikes rising to the sky (the play test of 2026-11-09, most while they formed);
	// now they bulge and lean (the base keeps its place, over the ground's shadows)
	float2 xz = p.xz;
	if (detailLevel >= 2)
		xz += cWarp * (lerp(110, 260, storm) * smoothstep(0.05, 0.9, h));
	float cover = CloudCover(xz, lod + 1);
	const float top0 = cTop;
	// Two levels of cloud in the layer (the user, 2026-12-26: every cloud at one height): the kinds with
	// low tops, the flocks of small puffs (a quarter to half the layer), stand lifted off the common base
	// by CloudLayers.x of the layer, over the cumulus' flat bases and under the heaps' tops; h from here on
	// is the height over the cloud's own base. Not in a sheet or a storm, which are one deck. The layer is
	// no taller for it: no more sky to march through.
	const float lift = CloudLayers.x * smoothstep(0.52, 0.34, top0) * (1 - saturate(stratus * 3)) * (1 - saturate(storm * 2));
	h -= lift;
	if (!cLight) {
		cCoverAt = cover;
		cLift = lift;
	}
	// a sheet closes up: a stratus deck is one layer of varying thickness, not broken cloud
	cover = lerp(cover, saturate(cover * 1.3 + 0.12), stratus * smoothstep(0.5, 0.8, cShape.x));
	float stormCore = 0, deck = 0, towers = 0, towerBase = 0, dissolve = 0;
	// a storm's weather: a dark low deck of the ordinary cover (the lowest sixth of the layer: a
	// few hundred units, as a rain's)
	if (storm > 0)
		cover = lerp(cover, cover * (1 - smoothstep(0.1, 0.17, h)), storm);
	if (CloudStorm.x > 0) {
		// cumulonimbus: towers on the storm cells' cores, their anvils spreading out wide under
		// the layer's top, as they stand now (StormStage: rising and swelling, or sinking and
		// spreading flat); in the storm layer's own heights (CloudStorm.zw: they keep them while
		// they sink back into a cumulus layer), hn the height in the tower as it stands
		float4 st = StormStage();
		float stand = st.y * StormRegion(storm);
		float hs = (p.y - CloudStorm.z) / max(CloudStorm.w, 1);
		float hn = hs / st.x;
		if (stand > 0 && hs > -0.02 && hn < 1.05) {
			// the swelling head while it rises: wider around its top, until the anvil takes over;
			// the spread while it decays: wider and flatter
			float head = CloudStorm.y > 0.5 ? exp(-pow((hn - 0.86) / 0.1, 2)) * (1 - st.z) : 0;
			float widen = head * 0.05 + st.w * 0.05;
			float hc = saturate(hn);
			float2 cb = detailLevel >= 2 ? StormCellsHigh(float3(xz.x, p.y, xz.y), hc, lod, widen) : StormCells(xz, hc, lod, widen);
			float anvil = (detailLevel >= 2 ? cb.y : cb.y * smoothstep(0.8, 0.9, hc)) * st.z;
			// a rounded top (the cores highest), not the layer's flat cut
			float domeTop = lerp(0.8, 1.0, cb.x);
			float tower = detailLevel >= 2 ? cb.x : cb.x * smoothstep(domeTop, domeTop - 0.1, hn);
			anvil *= smoothstep(1.03, 0.97, hn);
			towers = max(tower, anvil) * stand;
			cover = max(cover, towers);
			stormCore = max(tower, anvil * 0.65) * stand; // (the anvil a sheet too, few holes)
			// their own flat base (the storm layer's, a 30 unit ramp)
			towerBase = saturate(hs * CloudStorm.w / 30);
			// melting: the towers dissolve as they sink (below: holes, wisps), more the further gone
			if (CloudStorm.y < 0.5)
				dissolve = st.w * saturate(towers * 3);
		}
		deck = storm * (1 - stormCore) * (1 - smoothstep(0.1, 0.2, h));
	}
	else if (storm > 0)
		deck = storm * (1 - smoothstep(0.1, 0.2, h));
	if (cover <= 0.002)
		return 0;
	// the tops: by region; a stratus sheet's level; a storm's flat, at the layer's top (the anvils)
	// (by the kind of cloud too: the cover map's, with CloudCover's look: flocks low, huge heaps high)
	const float topVar = top0 - 0.25;
	float top = top0;
	top = lerp(top, 0.85, stratus); // (a storm's towers: their own top, below)
	// the base: a 10-40 unit ramp (not a share of the layer: a tall storm layer's base went soft),
	// raised and lowered a little by region (a ragged base)
	float baseH = (topVar - 0.5) * 30 / cShape.w;
	const float topStart = top * lerp(0.45, 0.7, stratus);
	float profile = saturate(Remap(h, baseH, baseH + lerp(10, 40, stratus) / cShape.w, 0, 1)) *saturate(Remap(h, topStart, top, 1, 0));
	const float towerProfile = towerBase * saturate(towers * 4); // (the towers' own: their base, their top in the cover)
	profile = max(profile, towerProfile);
	if (profile <= 0)
		return 0;
	// (where even the fullest shape would be cut away by the cover: nothing there, the shape's and the
	// detail's samples saved. most: the density at most, the rounded top below at its highest)
	const float regionMost = detailLevel >= 1 ? max(lerp(cRegion, 1, stormCore), 0) : 1;
	{
		float most = profile;
		if (detailLevel >= 1) {
			const float x0 = saturate(Remap(h, topStart, top, 0, 1));
			most = max(saturate(Remap(h, baseH, baseH + lerp(10, 40, stratus) / cShape.w, 0, 1)) * sqrt(saturate(1 - x0 * x0)), towerProfile);
		}
		if ((most - (1 - cover)) * regionMost <= edgeCut)
			return 0;
	}
	float3 drift = float3(CloudDrift().x, 0, CloudDrift().y); // as the cover's base layer (CloudDrift)
	float3 q = p - drift - float3(0, cShape.z, 0);
	float4 s = cloudShape.SampleLevel(cloud3DSampler, q / SHAPE_PERIOD, max(log2(footprint * 64 / SHAPE_PERIOD), 0));
	if (detailLevel >= 1) {
		// Medium and High: the tops rounded, a dome over the height profile's ramp instead of its
		// straight line, and lowered a little by the 3D noise (the play test of 2026-11-09: with the
		// cover low, as while clouds form, the profile before the coverage's cut narrowed every
		// bump of the 2D cover to a point at the top: spikes going up into the sky)
		float x = saturate(Remap(h, topStart, top - 0.08 * (top - topStart) * s.a, 0, 1));
		profile = max(saturate(Remap(h, baseH, baseH + lerp(10, 40, stratus) / cShape.w, 0, 1)) * sqrt(saturate(1 - x * x)), towerProfile);
		if (profile <= 0)
			return 0;
	}
	float fbm = s.g * 0.625 + s.b * 0.25 + s.a * 0.125;
	float shape = saturate(Remap(s.r, fbm - 1, 1, 0, 1));
	shape = lerp(shape, 0.45 + 0.55 * shape, max(stratus, deck * 0.35)); // sheets (and a storm's deck): the billows flattened
	if (detail && !cLight && stratus > 0.05 && SkyFlags.w >= 1) { // (not on Low)
		// a sheet's underside mottled at three scales (about 180, 65 and 25 units: the lumps
		// and rolls of a real stratus deck; the billows' shape alone left it a smooth blur);
		// the view's steps only (the light's would cost three samples more each)
		float2 sp = p.xz - CloudDrift();
		float m = cloudNoise.SampleLevel(cloudNoiseSampler, sp / 1400 + float2(0.21, 0.47), max(log2(footprint * 256 / 1400), 0)).g * 0.5
			+ cloudNoise.SampleLevel(cloudNoiseSampler, sp / 520 + float2(0.63, 0.12), max(log2(footprint * 256 / 520), 0)).g * 0.3
			+ cloudNoise.SampleLevel(cloudNoiseSampler, sp / 200 + float2(0.11, 0.83), max(log2(footprint * 256 / 200), 0)).b * 0.2;
		shape *= lerp(1, 0.45 + 1.1 * m, stratus); // (thinner and thicker, few holes)
	}
	shape = lerp(shape, 0.12 + 0.88 * shape, stormCore * stormCore); // the towers' middles solid
	// High and up: the billows (below) push the cloud's surface itself in and out, by the detail
	// noise in the shape before the cover cuts it. The erosion alone could not: its noise, octaves
	// of octaves averaged, keeps within 0.08 of its mean (measured), so it took an even layer off
	// and left smooth blobs without relief inside; and behind the dense puff the cut at the edge
	// moved the surface hardly at all (2026-12-22). Less at the base (flat, no teeth hanging from
	// it), in a sheet and where the cover is thin (there they tore loose flecks off); none at the light's steps, whose mean it is
	// (0.65 and the crease's contrast 3.5 below, from 0.5 and 2.5: the user's choice 2 of the billow
	// rework, 2026-12-28, deeper lumps for the low sun to catch; the shapes get more ragged by day too)
	const float billow = 0.65 * (1 - 0.85 * stratus) * lerp(0.35, 1, saturate(h / max(top, 0.2) * 4)) * smoothstep(0.05, 0.36, cover)
		* lerp(1, smoothstep(0.1, 0.35, h), saturate(storm * 2) * 0.8); // (by its own height: a low flock's puffs too)
	const float still = shape;
	shape = saturate(shape + (detail || cCoarse ? billow * 0.46 : 0)) * profile;
	float c = saturate(Remap(shape, 1 - cover, 1, 0, 1)) * cover;
	// a melting cumulonimbus dissolving (the play test's next round: it only sank and spread):
	// holes opening in its thin parts first, by the shape's own cells, wider as it goes
	if (dissolve > 0)
		c = saturate(Remap(c, dissolve * (0.15 + 0.55 * (1 - s.b)), 1, 0, 1));
	// (Medium and High: thick and thin clouds by region; a storm's towers keep theirs)
	if (detailLevel >= 1 && c > 0)
		c *= lerp(cRegion, 1, stormCore);
	if (!detail || c <= edgeCut) // (the erosion only takes away)
		return max(c - edgeCut, 0) * 1.6 * cWeather.z * puff;
	float detailLod = log2(footprint * 32 / DETAIL_PERIOD);
	if (detailLevel >= 4 && detailLod < 4.5) {
		// Ultra: the erosion's lookup swirled (after Schneider 2015's curl-noise distortion; here
		// the shape noise's octave differences at about 900 units, not a divergence-free field:
		// one sample instead of a curl texture), most at the base: the bases and the edges torn
		// and curled by the wind instead of the Worley cells' round pits
		float4 w = cloudShape.SampleLevel(cloud3DSampler, q / 900 + float3(0.53, 0.29, 0.71), max(log2(footprint * 64 / 900), 0) + 1);
		float3 swirl = float3(w.g - w.b, w.b - w.a, w.a - w.g);
		q += swirl * (lerp(140, 50, saturate(h * 1.5)) * saturate(4.5 - detailLod));
	}
	float3 d = cloudDetail.SampleLevel(cloud3DSampler, (q - drift * 0.3) / DETAIL_PERIOD, max(detailLod, 0)).rgb;
	float hf = d.r * 0.625 + d.g * 0.25 + d.b * 0.125;
	// (the deeper cut of 2026-12-17 only far off (cFar): near, with the puff and the edge cut above,
	// it cut the edges hard and broke thin cloud into white flecks)
	float erosion = lerp(0.4 * saturate(2 - detailLod * 0.5), 0.5 * saturate(2.4 - detailLod * 0.45), cFar)
		* (1 - 0.6 * stratus) * (1 + 1.5 * dissolve); // (a melting tower's edges frayed into wisps)
	if (detailLevel >= 2 && detailLod < 3.5) {
		// High: a finer octave of billows (about 40 units) on the cumulus' tops and a storm tower's
		// sides, and the tops' cauliflower relief cut a little deeper
		float3 d2 = cloudDetail.SampleLevel(cloud3DSampler, (q + drift * 0.2) / (DETAIL_PERIOD / 3), max(detailLod + 1.6, 0)).rgb;
		float fine = d2.r * 0.5 + d2.g * 0.3 + d2.b * 0.2;
		hf = lerp(hf, fine, 0.4 * saturate(h * 2 + stormCore));
		erosion *= lerp(1, 1.3, saturate(h * 1.5) * (1 - stratus));
		if (detailLevel >= 3 && detailLod < 2.5) {
			// Very high and Ultra: a third octave (about 15 units), the small curls on the billows' edges near by
			float3 d3 = cloudDetail.SampleLevel(cloud3DSampler, (q - drift * 0.1) / (DETAIL_PERIOD / 8), max(detailLod + 3, 0)).rgb;
			hf = lerp(hf, d3.r * 0.5 + d3.g * 0.3 + d3.b * 0.2, 0.25 * saturate(2.5 - detailLod) * saturate(h * 2 + stormCore));
		}
	}
	if (billow > 0) {
		// (its contrast stretched to about 0 to 1; gone where the pixels are too coarse for it)
		const float crease = saturate(0.5 + (hf - 0.48) * 3.5), seen = saturate(2.4 - detailLod * 0.45);
		cBulge = lerp(0.5, 1 - crease, seen);
		hf = lerp(hf, crease, seen * (1 - stratus));
		shape = saturate(still + (0.46 - crease) * billow * seen) * profile;
		c = saturate(Remap(shape, 1 - cover, 1, 0, 1)) * cover;
		if (dissolve > 0)
			c = saturate(Remap(c, dissolve * (0.15 + 0.55 * (1 - s.b)), 1, 0, 1));
		c *= lerp(cRegion, 1, stormCore);
		if (c <= 0)
			return 0;
	}
	hf = lerp(1 - hf, hf, saturate(h * 3));
	float e = saturate(Remap(c, hf * erosion, 1, 0, 1));
	// far off, a cumulus' edge firm: its thin fringe thinner, the body denser just inside it (a
	// sharp outline instead of a wide soft ramp); sheets and near clouds as they were
	e = lerp(e, smoothstep(0, 0.6, e), 0.5 * (1 - stratus) * cFar);
	return max(e - edgeCut, 0) * 1.6 * cWeather.z * puff;
}

float HenyeyGreenstein(float mu, float g)
{
	float g2 = g * g;
	return (1 - g2) / (12.566371 * pow(1 + g2 - 2 * g * mu, 1.5));
}

// The view ray through the cloud layer, 48 to 128 steps by the quality, 160 at Very high and Ultra detail (jittered per pixel; at most
// 1800 units of it), each lit by the sun through 2 to 4 steps of cloud towards it over 108 units (more
// the cloudier), from Very high detail on one more far beyond them
// (Beer's law with the powder term away from the sun) and
// a strong forward scattering lobe (the silver linings), plus the sky's light from above.
// Returns the light scattered towards the camera and the sky's transmittance.
// Dawn and dusk: the colour the sunlight has on the clouds after its long way through the air
// at the sun's height (its air mass, Rayleigh and Mie as PhysicalSky's), 1 by day: golden, then
// orange and red; against the sky's blue light in the shade, pink and violet. lift: how far
// below the horizon the sun still lights them (the higher clouds longer).
float3 DuskTint(float3 sun, float lift)
{
	float air = min(1 / max(sun.y + lift, 0.025), 40);
	float3 tr = exp(-(float3(5.8e-3, 13.5e-3, 33.1e-3) * 8 + 21e-3 * 1.2 * 1.1) * air);
	float3 tint = tr / max(max(tr.r, tr.g), max(tr.b, 1e-4));
	float dusk = smoothstep(0.55, 0.05, sun.y);
	// the Physical sky model (SkyRight.w): orange, gold and pink rather than a deep red (the
	// clouds' many scatterings and the sky's light soften it; under the day's grade at sunset the
	// pure air-mass colour read as red paint, the play test of 2026-11-09)
	if (SkyRight.w != 0)
		// (0.45 at first: a pale beige-brown, the clouds at dawn dull grey-brown against the real
		// skies' vivid orange and pink, the user's shots and photos of 2026-12-18; now 0.7)
		return lerp(float3(1, 1, 1), pow(tint, 0.7) * 1.2, dusk);
	return lerp(float3(1, 1, 1), tint * 1.5, dusk);
}

// The afterglow (the Physical sky): with the sun within some 5 degrees over the horizon until it is
// 4 under it (then the clouds' light is the moon's) it shines on the clouds from the side and from
// below, through so much air that only orange and red are left: the ridges of their undersides burn
// gold, orange and red against a violet shade (the user's photograph of 2026-12-22: "when the sun
// is under the horizon or very near it such cloud colors are beautiful!"). How much of it there
// is by the sun's height, and its colour (of brightness about 1 in red): gold-orange, redder as
// the sun sinks; pink opposite the sun (away)
float AfterglowAt(float sunY)
{
	return SkyRight.w != 0 ? smoothstep(0.09, 0.015, sunY) * smoothstep(-0.075, -0.045, sunY) : 0;
}
float3 AfterglowColour(float sunY, float away)
{
	const float3 c = lerp(float3(1.15, 0.47, 0.05), float3(1.1, 0.23, 0.04), smoothstep(0.03, -0.045, sunY));
	return lerp(c, float3(0.95, 0.46, 0.46), away);
}

// the light's cone samples' offsets (MarchClouds, Ultra): six directions spread around the
// sphere, about unit length (flipped per pixel: the cone's turn)
static const float3 CONE[7] = {
	float3(0.62, -0.31, 0.72), float3(-0.55, 0.68, 0.48), float3(0.08, 0.83, -0.55),
	float3(-0.71, -0.45, -0.54), float3(0.84, 0.36, -0.40), float3(-0.22, -0.77, 0.60), float3(0, 0, 0)
};

// The clouds beyond the march (past its 9000 units: the lowest few degrees of the sky) and the
// far ones it fades out: the cover map where the view meets the layer's middle, one sample of
// it at the pixel's footprint there, the clouds' sunlit flanks and greyer bases over the haze,
// their contrast and the gaps of sky between them lost in the air with the distance. Returns the
// colour over the sky (premultiplied) and how much of the sky it leaves, at a haze's share
// (hazeCover). It had been the haze alone, one colour all along the horizon under any sky: a
// flat grey strip below the clouds (the user's play test 18 of 17.9, 2026-12-14: "Why is it
// still so completely uniformly grey?"). CloudAt first.
float4 FarClouds(float3 ro, float3 rd, float3 haze, float hazeCover)
{
	float y = max(rd.y, 0.0015);
	float t = max(cShape.z + cShape.w * 0.5 - ro.y, 50) / y;
	float2 xz = ro.xz + rd.xz * t;
	// (a quarter-size pixel's footprint across the view: along it, stretched by the grazing
	// view, the mip went to the whole map's mean, one value all along the horizon; the temporal
	// anti-aliasing smooths the rest)
	float lod = log2(max(t * 0.004 * CloudScale.x * 256, 1));
	float cc = CloudCover(xz, lod);
	float3 sun = normalize(CloudLightDir.xyz);
	float2 h = rd.xz, sh = sun.xz;
	float toward = dot(h, h) > 1e-8 && dot(sh, sh) > 1e-8 ? saturate(dot(normalize(h), normalize(sh)) * 0.5 + 0.5) : 0.5;
	float3 sunLight = CloudLightColour.rgb * DuskTint(sun, 0.012) * saturate(sun.y * 6 + 0.3) * (1 - 0.5 * CloudLayers.z); // (under the altostratus ahead of rain: a watery sun)
	const float glow = AfterglowAt(sun.y);
	if (glow > 0)
		sunLight = lerp(sunLight, max(CloudLightColour.r, max(CloudLightColour.g, CloudLightColour.b)) * 0.6 * AfterglowColour(sun.y, 1 - toward), glow * (1 - cWeather.y));
	// seen from far off, more of a cloud's lit side than of its base: brighter than the haze, more
	// so towards the sun; the thick parts' bases a little greyer
	// (a shaded side and a lit side, each its own colour: the sun's orange added onto the dawn
	// haze's blue had mixed to olive, the far clouds and the horizon green at sunrise, the user's
	// play test 18, L6: "Horizon also has a greenish tint"; the shade the haze's grey-blue, the lit
	// side the sun's own hue, by its share towards the sun)
	const float3 lw = float3(0.3, 0.59, 0.11);
	const float hazeL = dot(haze, lw), sunL = dot(sunLight, lw);
	const float3 shadeC = lerp(hazeL.xxx, haze, 0.5);
	const float3 sunHue = sunLight / max(sunL, 1e-4);
	const float litL = hazeL * 1.1 + sunL * (0.1 + 0.15 * toward);
	const float sunShare = saturate(sunL * (0.1 + 0.15 * toward) / max(litL, 1e-4) * 2.5);
	float3 lit = lerp(shadeC / max(hazeL, 1e-4), sunHue, sunShare) * litL;
	float3 cloud = lerp(shadeC * 0.72, lit, 0.6 - 0.25 * cc * cWeather.y);
	// the air over them: the clouds' relief and the sky's gaps fade with the distance
	float contrast = exp(-t / 60000);
	// and with the air's fog (AirFog.h) its depth to them as well: in rain or a humid haze the far
	// clouds go into the same haze as the far land under them (the far mountains had stood out
	// paler than the dark deck behind them in rain, the weather matrix of 2026-12-15)
	const float airT = AirInfo.x != 0 ? exp(-AirDepth(ro, ro + rd * min(t, 1e6), min(t, 1e6))) : 1;
	contrast *= airT;
	float3 c = lerp(haze, cloud, saturate(cc * 1.3) * contrast);
	float a = hazeCover * lerp(1, saturate(cc * 1.5), contrast);
	// (and the sky's gaps behind them veiled by the same air: the clear blue had shown through
	// a snowfall's veiled clouds, the weather matrix of 2026-12-15)
	// (by the weather's share of the air alone, AirInfo.z: the clear sky's own haze is in the
	// physical sky already)
	const float veil = (1 - airT) * AirInfo.z;
	c = (c * a + haze * (1 - a) * veil) / max(a + (1 - a) * veil, 1e-4);
	a = a + (1 - a) * veil;
	return float4(c * a, 1 - a);
}

// skyThere: the physical sky's colour along the view (PS_Clouds; 0 without it)
// (linear lighting: the dawn and dusk rims' light, kept apart from the clouds' own (PS_Clouds adds it
// in linear light): added to it, the rims' light over a cover of a few percent became a bright
// colour under that cover, which the conversion to linear light raised to the power 2.2, a wide peach
// halo with a hard edge round every gap in a cloudy dusk sky)
static float3 cRim = 0;
// Clouds from above (CloudLayers.w, RenderSettings::cloudsFromAbove; the user, 2026-12-26: "Mostly during
// play you do not want to see them but for screenshots or cinematics it could be important"): with it
// the clouds at the camera's height and below it are kept, and a second pass after the scene
// (PS_CloudsOver, cOver) marches the layer below the horizon, over the land, as far as the land is
// off (cMaxT). Off, or with the camera under the clouds' base: nothing of this runs.
static bool cOver = false;
static float cMaxT = 1e9;
static float cAway = 9000; // how far off the cloud along the view is, by what is seen of it (PS_CloudsQuarter)
float4 MarchClouds(float3 ro, float3 rd, float2 pixel, float3 skyThere)
{
	cRim = 0;
	cAway = 9000;
	// (during a front the layer between both weathers' lowest base and highest top)
	float base = CloudShape.z, top = CloudShape.z + CloudShape.w;
	if (CloudFront.w > 0) {
		base = min(base, CloudFromShape.y);
		top = max(top, CloudFromShape.y + CloudFromShape.z);
	}
	// (and the cumulonimbus as they stand, also over a cumulus layer while they sink back)
	if (CloudStorm.x > 0) {
		base = min(base, CloudStorm.z);
		top = max(top, CloudStorm.z + CloudStorm.w * StormStage().x);
	}
	CloudAt(ro.xz);
	// The camera in the layer (zoomed out): the clouds above it still drawn, those at its height
	// and below it left out (faded out over the 40 units over it: inside), the haze at the horizon
	// by the share of the layer still above it (above), so the sky clears smoothly as the camera
	// rises through the layer, clear over its top. It had been all of the layer gone at once as
	// the camera passed the base (the user's play test 18 of 17.9, 2026-12-09: "When I scroll up
	// at one point the clouds suddenly vanish completely"), the sky clear and the sun blazing
	// over the falling rain (at 09:22 in heavy rain, its base 195 units up: "Extremely bright
	// sun here"). The clouds are drawn into the sky's pixels alone (tClouds): never over the map
	const bool fromAbove = CloudLayers.w > 0;
	const bool inside = ro.y > base && !fromAbove;
	// (from above: the horizon's haze of far cloud while the camera is in the layer, none over its top,
	// where the clouds lie below the horizon)
	const float above = ro.y > base ? (fromAbove ? saturate((top - ro.y) / 40) : saturate((top - ro.y) / max(top - base, 1))) : 1;
	// beyond the march (at the horizon): the haze the far clouds fade into, as much as the sky is
	// cloudy (a storm as an overcast), so the clouds blend into the horizon without a line
	const float hazeCover = saturate(max(cShape.x, cWeather.y * 0.85) * 1.15) * above;
	// (well under the horizon the sky takes nothing from here, PS: no work for the ground's pixels)
	if (cOver) {
		if (ro.y <= base || rd.y >= 0.002)
			return float4(0, 0, 0, 1);
	}
	else {
		if (rd.y < -0.03)
			return float4(0, 0, 0, 1);
		if (rd.y <= 0.002 || above <= 0)
			return FarClouds(ro, rd, LocalFogTint(FogTintDir(rd), rd * 1e5), hazeCover);
	}
	// at most 1800 units of the ray in the layer; a storm's 6000, so that the cumulonimbus'
	// towers show to their anvils towards the horizon
	const float reach = lerp(1800, 6000, max(cWeather.y, CloudStorm.x * StormRegion(0)));
	float t0, t1;
	if (cOver) {
		// (downwards: in at the top, or from the camera in the layer, out at the base or at the land)
		const float down = min(rd.y, -1e-4);
		t0 = max((top - ro.y) / down, 0);
		t1 = min(min((base - ro.y) / down, t0 + reach), cMaxT);
		if (t1 <= t0 || t0 > 9000)
			return float4(0, 0, 0, 1);
	}
	else {
		t0 = max((base - ro.y) / rd.y, 0);
		t1 = min((top - ro.y) / rd.y, t0 + reach);
		if (t1 <= t0 || t0 > 9000)
			return FarClouds(ro, rd, LocalFogTint(FogTintDir(rd), rd * 1e5), hazeCover);
	}
	// Low: a quarter of the size, Medium: half, High and Ultra: the full size
	const int q = (int)SkyFlags.w;
	// the detail (Low 0 to Ultra 4): Very High and Ultra light their steps through the eroded shape
	// (the billows shade each other: relief within a cloud, not only between clouds), with a far
	// step for the shadows of the clouds around, a quarter more view steps and a third octave; Ultra also the multiple
	// scattering by the density (below; the play test of 2026-11-17: Very high is the former Ultra)
	// (all six light steps eroded and half again as many view steps cost twice High's pass for little more)
	const int dl = (int)SkyStarY.w;
	const int STEPS = ((q <= 0 ? 48 : q == 1 ? 64 : q == 2 ? 96 : 128) * (dl >= 3 ? 5 : 4)) >> 2; // (a shift: no signed divide, X3556)
	// (Ultra detail: 4 steps, each longer than the one before, instead of 6 even ones: the first
	// two within 7 and 27 units, the billows' own shadows, over the same way; the same picture)
	const int LIGHT_STEPS = dl >= 4 ? min(q + 3, 4) : min(q + 2, 3);
	// towards the sun over 108 units, further the cloudier (an overcast deck's light shows its
	// thickness: thin parts brighter, its relief)
	const float lightStep = 108.0 * (1 + 2.5 * cShape.x * cShape.x) / LIGHT_STEPS;
	const float pixelScale = q <= 0 ? 1 : q == 1 ? 0.5 : 0.25; // of a quarter-size pixel
	float dt = (t1 - t0) / STEPS;
	// a sheet's steps at least 5 units apart (the fog's deck is 70 thick: its 160 steps came under
	// a unit apart looking up, 50 and more steps with the full detail before the sheet was opaque,
	// the fog weather's march over 4 times a clear sky's, the play test of 2026-11-29). Its finest
	// relief is the underside's 25 unit mottling: 5 units, jittered and averaged by the TAA, draw
	// the same deck; the cumulus (stratus up to 0.3) keep their steps
	int steps = STEPS;
	// (far clouds in longer steps, down to three fifths of them from 6 km: a pixel there covers more
	// than the steps were apart, 2026-12-22)
	steps = (int)(steps * lerp(1, 0.5, smoothstep(600, 4000, t0)));
	dt = (t1 - t0) / steps;
	// (and any cloud's at least 3 units, further off two of the pixel's footprints: looking up
	// through a cumulus layer the steps came under a unit apart, its finest billows are about 15
	// across, 2026-12-25)
	const float minDt = max(max(3, 2 * t0 * 0.0035 * pixelScale), 5 * saturate((cWeather.x - 0.3) / 0.5));
	// (the light is still worked out anew where the shorter steps before had it worked out: with the
	// longer step in that rule (below) it was so in thinner cloud, and the fine contours inside the
	// lit clouds blurred, a dawn looking up, 2026-12-26)
	const float litDt = max(dt, 5 * saturate((cWeather.x - 0.3) / 0.5)) * (dl < 4 ? 1.3 : 1);
	if (dt < minDt) {
		steps = max((int)ceil((t1 - t0) / minDt), 8);
		dt = (t1 - t0) / steps;
	}
	// interleaved gradient noise, moved every frame: the temporal anti-aliasing (TAA, FSR 3.1)
	// averages the steps' banding away
	pixel += 5.588238 * fmod(SkyFlags.z, 64);
	float jitter = frac(52.9829189 * frac(dot(pixel, float2(0.06711056, 0.00583715))));
	float3 sun = normalize(CloudLightDir.xyz); // (the clouds' own light: the sun lights them past the ground's dusk)
	float mu = dot(rd, sun);
	// (g 0.8 at a 0.55 share peaked at 25 times the side's light towards the sun: the clouds near
	// it blew out to flat white, the play test of 2026-11-07; now about 5 times, and the light
	// rolled off below white at the end)
	// (and again too bright beside a clear sun under a high cover, the play test of 2026-11-08:
	// now a quarter's share at g 0.6, about 3 times)
	float phase = lerp(HenyeyGreenstein(mu, -0.2), HenyeyGreenstein(mu, 0.6), 0.25) * 12.566371;
	// a sheet scatters the light many times over: the sun shows as a diffuse bright patch, not
	// a cumulus' silver lining (a hot white blot overhead)
	const float sheetiness = cWeather.x;
	phase = lerp(phase, 1, 0.75 * sheetiness);
	// Ultra: two more scattering octaves (Wrenninge, "Oz: The Great and Volumetric", 2013, as in
	// Hillaire 2016 sec. 5.6): each sees half the extinction, half the energy and half the phase's
	// anisotropy: the sides brighter and softer, the dense cores less grey
	float phase2 = 1, phase3 = 1;
	{
		phase2 = lerp(lerp(HenyeyGreenstein(mu, -0.1), HenyeyGreenstein(mu, 0.3), 0.25) * 12.566371, 1, 0.75 * sheetiness);
		phase3 = lerp(lerp(HenyeyGreenstein(mu, -0.05), HenyeyGreenstein(mu, 0.15), 0.25) * 12.566371, 1, 0.75 * sheetiness);
	}
	float towardSun = saturate(mu * 0.5 + 0.5);
	// (under the altostratus ahead of rain the low clouds get half the sun: sunlit white heaps with pale
	// outlines stood under a grey sheet, round B-2's first pictures)
	const float3 sunTint = CloudLightColour.rgb * DuskTint(sun, 0.012) * (1 - 0.5 * CloudLayers.z); // (at dawn and dusk)
	// at dawn and dusk the sky's light is weak beside the sun's on the clouds: their lit sides glow,
	// their shaded ones are blue-grey
	const float duskK = smoothstep(0.55, 0.05, sun.y) * smoothstep(-0.08, -0.01, sun.y);
	// at dawn and dusk a narrow forward lobe besides: the thin edges of a cloud before the low sun
	// light up gold (its silver lining) against its dark body, the strongest contrast of the day
	// (the user's shots of 2026-12-18: towards the sun a flat low-contrast grey-beige)
	phase += duskK * (1 - 0.6 * sheetiness) * HenyeyGreenstein(mu, 0.85) * 12.566371 * 0.15;
	float duskSun = lerp(1, SkyRight.w != 0 ? 1.25 : 1.7, duskK), duskSky = lerp(1, SkyRight.w != 0 ? 0.7 : 0.55, duskK);
	// (at dusk the sunlight is the same on both halves of the sky: away from the sun we see the
	// clouds' sunlit faces, warm gold and pink; towards it their shaded sides, dark with golden rims.
	// It was 0.45 away and 1.15 towards it: grey clouds on the lit side, red ones towards the sun,
	// the user's shots of 2026-12-17 against references of GPU cloud renderers)
	// Away from the sun at dawn and dusk the clouds take the sky's colour there (the play test of
	// 2026-11-09: mostly a structureless grey): the sky's own colour along the view (skyThere) as
	// their sky light's tint, of mean brightness 1, a little more saturated; the sunlight on them
	// pinker (its red against the sky's blue), less of it scattered many times; the haze the far
	// ones go into tinted the same (below)
	// (not under a storm, a full overcast, rain or snow: the clear sky's colour there is not the
	// light on them; a thunderstorm's cumulonimbus at dawn had gone a saturated blue overhead and
	// green towards the twilight's cyan, the user's play test 18 of 17.9, 2026-12-15: "Why are
	// the cumulonimbus green?", "Or extremely blue?")
	const float clearSky = 1 - saturate(max(max(cWeather.y * 1.5, (cShape.x - 0.6) / 0.3), AirInfo.x != 0 ? AirInfo.z * 2 : 0));
	// (the pink and violet only while the sun is low, within about 6 degrees: duskK, for the gold of
	// the golden hour, is still half at 17 degrees, and at 07:36 in spring, the sun 10-15 degrees up,
	// the clouds opposite it had gone pink-lilac, which real ones are only around sunrise and
	// sunset: by then they are warm white; the user, 2026-12-20)
	const float pinkK = duskK * smoothstep(0.12, 0.03, sun.y);
	const float away = SkyRight.w != 0 && FogSun.w > 0 ? pinkK * smoothstep(0.62, 0.25, towardSun) * clearSky : 0; // (the half of the sky away from it)
	float3 awaySky = 1;
	float3 sunTintAway = sunTint;
	if (away > 0) {
		// (the physical sky along the view: the belt's pink and the earth's shadow low, the
		// twilight blue higher up; else the haze's horizon there towards the sky's colour above)
		awaySky = dot(skyThere, 1) > 1e-5 ? skyThere : lerp(FogTintDir(float3(rd.x, 0, rd.z)), CloudSkyUp.rgb, saturate(rd.y * 2.5));
		awaySky = clamp(awaySky / max(dot(awaySky, float3(0.3, 0.59, 0.11)), 1e-3), 0, 2.2);
		// (less saturated, not more: the dawn sky's teal there had turned the clouds opposite the sun
		// green and pink, the user's play test 18, L6: "Sunrise clouds look green in the distance")
		awaySky = lerp(dot(awaySky, float3(0.3, 0.59, 0.11)).xxx, awaySky, 0.6);
		sunTintAway = lerp(sunTint, dot(sunTint, float3(0.3, 0.59, 0.11)) * float3(1.2, 0.66, 0.9), away * 0.85);
		// (and never green: green at most the mean of red and blue)
		awaySky.g = min(awaySky.g, 0.5 * (awaySky.r + awaySky.b));
	}
	// the afterglow (AfterglowAt): not under a storm, rain or snow, little of it under a closed
	// overcast (no way for the light in under it)
	const float glow = AfterglowAt(sun.y) * (1 - saturate(max(cWeather.y * 1.5, AirInfo.x != 0 ? AirInfo.z * 2 : 0)))
		* lerp(1, 0.3, smoothstep(0.75, 0.97, cShape.x));
	const float3 glowColour = AfterglowColour(sun.y, saturate(away)) * max(CloudLightColour.r, max(CloudLightColour.g, CloudLightColour.b));
	// (from the sun itself, in the afterglow too: till 2026-12-28 the light came from up to 15
	// degrees below it then, "the clouds stand high over the horizon the sun is at". That lit
	// every underside directly and evenly, so the orange parts had no relief, the user: "the
	// orange parts look like they have no structural detail ... lit by an low angle sun and
	// should exhibit more detail". From the sun the bodies are in their own shade and the edges
	// towards it lit: the user's choice A of four)
	const float3 lightFrom = sun;
	// (even over the sky, the forward lobe's glare held back: colour, not white)
	phase = lerp(phase, clamp(phase, 1, 1.7), glow);
	float3 light = float3(0, 0, 0);
	float T = 1;
	const float SIGMA = 0.045;
	float thickAt = 0.75, coverAt = 0.5;
	float prevOd = -1, prevOcc = 1; // (the last lit step's light, below)
	float rimThrough = 0; // (the dawn and dusk rims, after the march)
	float awaySum = 0;
	float flashLit = 0; // (how much of the light a lightning flash's is)
	// Ultra: a coarse march through the empty sky (Schneider 2015): twice the step, without the
	// erosion (which only takes density away: it finds every cloud the full step would), until it
	// finds cloud, then a step back and the full steps from there; six empty full steps in a row
	// and it goes coarse again
	// (the cone's turn: a sign per axis by the pixel's jitter, eight orientations)
	const float3 coneFlip = float3(jitter < 0.5 ? 1 : -1, frac(jitter * 2) < 0.5 ? 1 : -1, frac(jitter * 4) < 0.5 ? 1 : -1);
	// (below Ultra detail the empty sky is searched for the clouds at the level's own step without their
	// detail, and the clouds themselves are marched at a longer one with growing light steps: what that
	// saves pays for the billows, which only the high levels had, 2026-12-22)
	const float skip = dl >= 4 ? 2 * dt : dt;
	if (dl < 4)
		dt *= 1.3;
	bool coarse = true;
	int empty = 0;
	float tNext = t0 + jitter * dt;
	const int MAX_ITER = steps + (steps >> (dl >= 4 ? 2 : 1)) + 8; // (each step back costs one)
	[loop] for (int i = 0; i < MAX_ITER && tNext < t1 && T > 0.02; i++) {
		float t = tNext;
		float3 p = ro + rd * t;
		// the noise's mip level by the pixel's footprint there (the detail layer's texels per
		// unit), so the distant clouds don't alias
		float lod = log2(1 + t * 0.0035 * pixelScale * 256 * CloudScale.y);
		float footprint = t * 0.0035 * pixelScale;
		cRegion = 1;
		cWarp = 0;
		cFar = smoothstep(600, 2500, t);
		CloudAt(p.xz);
		if (SkyStarY.w >= 1) {
			// (in the coarse march its highest: two samples fewer at every empty step)
			cRegion = coarse ? 1.5 : DensityRegions(p.xz, footprint);
			if (SkyStarY.w >= 2)
				cWarp = CloudWarp(p.xz, saturate((p.y - cShape.z) / cShape.w), lod);
		}
		cCoarse = coarse;
		cBulge = 0.5;
		float dens = CloudDensity(p, lod, footprint, !coarse); // (coarse: the most there could be)
		cCoarse = false;
		if (coarse) {
			if (dens <= 0.002) {
				tNext = t + skip;
				continue;
			}
			coarse = false;
			empty = 0;
			tNext = max(t - skip + dt, t0 + jitter * dt); // (the full step after the last empty coarse one)
			continue;
		}
		tNext = t + dt;
		const float bulge = cBulge; // (the light's steps move it)
		if (inside)
			dens *= saturate((p.y - ro.y) / 40); // (none at the camera's height, all from 40 units over it)
		if (dens <= 0.002) {
			if (++empty >= (dl >= 4 ? 6 : 3))
				coarse = true;
			continue;
		}
		empty = 0;
		// (the light's samples only within the layer: above its highest top or below its lowest base
		// (the ragged base reaches 15 units under it) there is no cloud. A fog's sheet is 70 units
		// thick and the light steps over 50 units each: all but the first left it at once, each still
		// paying for the cover and the tops' noise to find nothing (about a tenth of the fog's march,
		// the play test of 2026-11-29). The same picture, the samples skipped)
		// (a storm's anvils reach 3% over its towers' top: hn to 1.03)
		const float lowest = base - 16, highest = top + (CloudStorm.x > 0 ? 0.05 * CloudStorm.w : 0);
		// (deep in the cloud, with under 5% of the view's light left to come (T), the light towards
		// the sun and the sky's from above of the step before: the rest of the ray adds too little
		// for its own light to show. A rain's march spent about a tenth of its time there, its light's
		// samples over half of it, the play test of 2026-11-30: the same picture (screenshots of the
		// same still scene, rain, heavy rain, storm, fog and snow, differ no more than two of the
		// shader as it was), about 0.6 of 6.3 ms of a rain's low view at Ultra)
		float od = prevOd, skyOcc = prevOcc;
		// (and the same where the step itself holds too little cloud to show: the fringes, 2026-12-22)
		if ((T >= 0.05 && T * (1 - exp(-SIGMA * dens * litDt)) > 0.035) || prevOd < 0) {
		od = 0;
		skyOcc = 1;
		cLight = true;
		thickAt = cTop * lerp(1, 0.85 / max(cTop, 0.1), cWeather.x);
		coverAt = cCoverAt;
		[loop] for (int j = 0; j < LIGHT_STEPS + (dl >= 3 ? 1 : 0); j++) {
			const bool farStep = j == LIGHT_STEPS; // (about three times the light's reach, standing for the way beyond it)
			const float from = lightStep * j * j / LIGHT_STEPS;
			const float to = lightStep * (j + 1) * (j + 1) / LIGHT_STEPS;
			const float mid = farStep ? lightStep * LIGHT_STEPS * 2.5 : 0.5 * (from + to);
			float3 lp = p + lightFrom * mid;
			// Ultra: the samples spread in a cone around the sun's direction (Schneider 2015),
			// turned per pixel and frame: the light through the billows averaged over a little of
			// the sun's way rather than along one line (softer shading inside them, no steps)
			if (!farStep)
				lp += (CONE[min(j, 6)] * coneFlip) * (mid * 0.35);
			if (lp.y > highest || lp.y < lowest)
				break; // (the steps go one way: the rest are outside too)
			od += CloudDensity(lp, lod + (farStep ? 1.5 : 0.5), footprint + (farStep ? lightStep * LIGHT_STEPS * 0.4 : to * 0.15), dl >= 3 && j < 2)
				* (farStep ? lightStep * LIGHT_STEPS * 0.75 : to - from);
		}
		cLight = false;
		prevOd = od;
		prevOcc = skyOcc;
		}
		// (the light's way through a fair-weather cumulus at most of its old density: its denser
		// puff, for the crisp edge, had greyed its inside; the user: "the parts that are more dense
		// are dominating the entire picture"; half of it only: more and the light inside them
		// went flat, at dawn one salmon colour without a shaded side, the user's play test 18, L6:
		// "Cumulonimbus clouds render much better regarding lighting")
		const float odL = od / lerp(1, lerp(1, 2.2, (1 - cWeather.x) * (1 - saturate(cWeather.y * 2))), 0.5);
		float toSun = exp(-SIGMA * odL);
		float powder = 1 - exp(-2 * SIGMA * odL - 0.15);
		// (a sheet's direct light dimmed by the deck around it: the light steps leave a thin sheet
		// within a few units, which lit an overcast as bright as a fair-weather cloud)
		// (the powder term darkens the faces lit from behind the eye; at dawn and dusk the low sun's lit
		// faces away from it are the brightest of the sky: mostly kept there)
		const float powderK = lerp(powder * 1.6, 1, max(towardSun, 0.7 * duskK));
		float energy = toSun * powderK * lerp(1, 0.5, sheetiness);
		// (Ultra: the octaves, energy 1, 0.5, 0.25 for the extinction 1, 0.5, 0.25, normalised to
		// the first's at the edge (od 0: their sum is the single scattering's there), each with its
		// own phase: below the phase is applied as phase * energy, so they come in as their ratio)
			energy = powderK * lerp(1, 0.5, sheetiness)
				* (toSun + 0.5 * exp(-SIGMA * 0.5 * odL) * phase2 / phase + 0.25 * exp(-SIGMA * 0.25 * odL) * phase3 / phase) / 1.75;
		// (at dawn and dusk the light scattered many times inside dies faster towards the sun: a
		// backlit cloud's core dark, only its thin edges glowing; by day as it was)
		// (0.45 at first: towards the low sun the light inside still lit a whole cumulus one salmon
		// colour, the user's L6 of play test 18 again on 2026-12-20, "All clouds are salmon patches
		// again"; with the light scattered many times off, the bodies were grey-blue and the rims
		// orange, as the photos: now it dies twice as fast there)
		const float towardK = duskK * smoothstep(0.35, 0.9, towardSun);
		const float msFade = lerp(lerp(0.2, 0.45, duskK * towardSun), 0.9, towardK);
		float h = saturate((p.y - cShape.z) / cShape.w - cLift); // (over the cloud's own base: a lifted flock's)
		float3 ambient = CloudSkyUp.rgb * (0.45 + 0.55 * h) + CloudSkyHorizon.rgb * 0.15;
		// light scattered many times inside the cloud (the light that a single scattering misses
		// in thick clouds: an overcast sheet is grey, not black), less absorbed and isotropic
		// (away from the sun at dawn and dusk less of it: its orange against the sky's blue made grey)
		float msLight = exp(-SIGMA * msFade * odL);
		{
			// The light scattered many times by the cloud's density at the
			// point, not one flat share (Hillaire 2020, sec. 5.5's local geometric series, with
			// Jiaye's reduced-extinction envelope, "An Energy Budget for Local Multiple Scattering
			// in Volumetric Clouds", 2026; written here from the formulas): the local gain
			// G(q) = w (1 - e^-q) / (1 - w + w e^-q) of the local optical thickness q = c rho,
			// about rho squared at the thin edges (they stay light and translucent instead of
			// a grey haze) and saturating in the cores (their inner glow); attenuated towards the
			// sun by exp(-(1 - w g) tau), the diffusion's reduced extinction (g 0.88 of the
			// cloud droplets: 0.12). w and c fitted to this renderer's units rather than
			// calibrated by the two-flux slab: w 0.75, c 3, the gain 1 at two thirds density
			// (the flat share's brightness kept there)
			float rho = saturate(dens / (1.6 * max(cWeather.z, 0.1)));
			float e = exp(-3 * rho);
			float gain = 0.75 * (1 - e) / (0.25 + 0.75 * e);
			msLight = gain / 1.85 * exp(-SIGMA * msFade * 0.6 * odL);
		}
		// (the afterglow grazes the clouds: only the billows' crests and the sunward flanks take it, the
		// creases and all behind them stay in the violet shade; evenly lit they were coral patches)
		if (glow > 0)
			energy *= lerp(1, lerp(0.06, 1.5, saturate(smoothstep(0.35, 0.85, bulge) + 0.5 * pow(towardSun, 6) * smoothstep(0.35, 0.05, dens / (1.6 * max(cWeather.z, 0.1))))) * exp(-SIGMA * 0.8 * od), glow);
		energy *= lerp(1, saturate(energy * 1.3 + 0.1), glow); // (more contrast: the half-lit parts to the shade)
		const float msShare = lerp(0.35, 0.18, away) * msLight * lerp(1, 0.55, towardK) * lerp(1, 0.2, glow); // (its colour below)
		// (nearly even in all directions at dawn and dusk, not through the forward lobe: the lobe
		// times it made a backlit cloud's whole body glow; by day as it was)
		const float msPhase = lerp(phase, lerp(1, phase, 0.3), duskK);
		ambient = lerp(ambient, dot(ambient, float3(0.3, 0.59, 0.11)).xxx, 0.4 * (1 - away)) * 1.3;
		// (away from the sun at dawn and dusk: the sky's own colour there, its pink and violet
		// belt low and its blue higher up, at the ambient's brightness; their bases darker, their
		// tops lit: relief instead of one grey)
		ambient = lerp(ambient, awaySky * dot(ambient, float3(0.3, 0.59, 0.11)) * lerp(0.6, 1.25, h), away);
		ambient *= skyOcc;
		// (towards the low sun the clouds' shaded sides face the darker sky away from it: a deep
		// blue-grey, so their lit rims and undersides stand out against them; by day as it was)
		const float toward = duskK * smoothstep(0.55, 0.95, towardSun);
		ambient = lerp(ambient, dot(ambient, float3(0.3, 0.59, 0.11)) * float3(0.45, 0.5, 0.72), toward);
		// (in the afterglow the shade violet, from the blue sky over it and the red light around it)
		ambient = lerp(ambient, dot(ambient, float3(0.3, 0.59, 0.11)) * float3(0.88, 0.77, 1.2) * 0.58, glow);
		ambient *= lerp(1, float3(0.3, 0.16, 0.06), glow * saturate(energy * 1.6)); // (no blue over the lit ridges: it made them pink)
		// Very high and Ultra: the light coming up from below onto the bases. The ground's: its
		// colour (a wide patch of it, a coarse mip) in the sun's and the sky's light, dark over
		// open water (about 6% of it comes back: the bases over the sea darker and bluer than
		// over the land); and the sea's mirror of a low sun (Fresnel: 2% with the sun high, a
		// third or more near the horizon, waves softening it), from the water towards the sun
		// that the mirrored ray left (the play test of 2026-11-11)
		float3 fromBelow = 0;
		if (dl >= 3 && h < 0.6 && SkyGround.z > 0) {
			float baseW = 1 - h / 0.6;
			baseW *= baseW;
			float2 guv = (p.xz - SkyGround.xy) * SkyGround.zw;
			float3 alb = cloudGround.SampleLevel(skyOccSampler, guv, 5).rgb;
			float wet = cloudWaterTex.SampleLevel(skyOccSampler, guv, 4);
			float3 refl = lerp(alb * 0.45, float3(0.04, 0.06, 0.08), wet);
			// (only a faint tint of the ground's colour: the light from below is scattered many
			// times in the base and mixed with the sky's; the meadows' full green had turned a
			// whole overcast's underside olive, the user's play test 18 of 17.9, 2026-12-14: "Why
			// are those clouds green? do they reflect the ground?". A quarter of its saturation,
			// and never more than the sky's own light on the base)
			refl = lerp(dot(refl, float3(0.3, 0.59, 0.11)).xxx, refl, 0.25);
			float sunUp = smoothstep(-0.01, 0.04, sun.y);
			float3 onGround = sunTint * (saturate(sun.y) * (1 - 0.6 * cShape.x)) + CloudSkyUp.rgb * 0.9;
			fromBelow = refl * onGround * baseW;
			fromBelow = min(fromBelow, max(ambient * 0.85, 0.02));
			float lowSun = max(sun.y, 0.03);
			float2 quv = (p.xz + sun.xz / lowSun * max(p.y, 0) - SkyGround.xy) * SkyGround.zw;
			float sea = cloudWaterTex.SampleLevel(skyOccSampler, quv, 4);
			float fres = 0.02 + 0.98 * pow(1 - saturate(sun.y), 5);
			fromBelow += sunTint * (fres * 0.55 * sea * sunUp * baseW * (1 - 0.7 * cShape.x));
		}
		// the weather's light (storm and rain clouds darker, their bases most), and lightning
		// lighting the cloud from inside
		// (and the denser parts of a cloud darker than its thin ones: an overcast sheet's relief)
		float shade = cWeather.w * lerp(1, 0.6 + 0.4 * h, cWeather.y)
			* lerp(1.12, lerp(1.1, 0.72, saturate(cWeather.x + cWeather.y * 2)), saturate(dens / (1.6 * max(cWeather.z, 0.1)))); // (a cumulus' by its thickness instead, below)
		// (the billows: the creases between them darker, their crests lighter; and a cumulus' dense
		// inside greyed less, which had made each one a grey middle in a white outline)
		{
			const float puffy = 1 - cWeather.x;
			shade *= lerp(1, lerp(0.74, 1.2, smoothstep(0.1, 0.9, bulge)), puffy)
				* lerp(1, lerp(0.95, 1.14, saturate(dens / (1.6 * max(cWeather.z, 0.1)))), puffy * (1 - saturate(cWeather.y * 2)));
		}
		// (a flash's light: from the lightning's channel, which rises from where the bolt comes out
		// through half of the tower as it stands, weaker higher up. It comes to a point through the
		// cloud between: two samples towards the channel, their absorption a tenth of the sunlight's
		// (most of it is scattered on, not lost), so the billows before it stand out dark against
		// the glow behind them. The creases, the thinnest cloud over the light, let more of it out
		// than the billows' crests. Only while a flash is lit: no cost in any other sky)
		float3 flash = 0;
		[branch] if (CloudFlash.w > 0) {
			const float rise = CloudStorm.x > 0 ? 0.5 * CloudStorm.w * StormStage().x : 0;
			const float up = clamp(p.y - CloudFlash.y, 0, rise);
			const float3 way = CloudFlash.xyz + float3(0, up, 0) - p;
			const float far = length(way);
			const float reach = min(far, 160);
			const float3 along = way / max(far, 1);
			cLight = true; // (without the sheets' mottling)
			const float between = 0.35 * CloudDensity(p + along * (0.15 * reach), lod + 1, footprint + 10, false)
				+ 0.65 * CloudDensity(p + along * (0.6 * reach), lod + 1.5, footprint + 20, false);
			cLight = false;
			flash = float3(0.75, 0.8, 1.0) * (CloudFlash.w * (7 * exp(-far / 260) + 26 * exp(-far / 80)) * lerp(1, 0.45, up / max(rise, 1))
				* (0.12 + 0.88 * exp(-SIGMA * 0.17 * between * reach)) * lerp(1.35, 0.7, smoothstep(0.15, 0.85, bulge)));
		}
		// the light scattered many times inside: at dawn and dusk mostly the sky's grey-blue, not the
		// sun's orange (it had carried the sun's tint into the shaded side and the inside: a whole
		// cumulus one salmon colour, the lit rim and the shade alike, the user's play test 18, L6:
		// "The clouds would be greyish blue on their shadow side and yellow to red on the sun side")
		const float sunLum = dot(sunTintAway, float3(0.3, 0.59, 0.11));
		const float3 skyHue = lerp(dot(ambient, float3(0.3, 0.59, 0.11)).xxx, ambient, 0.7) / max(dot(ambient, float3(0.3, 0.59, 0.11)), 1e-3);
		// (and towards the low sun all the sky's grey-blue: a fifth of the sun's orange left in it made
		// the shaded bodies salmon)
		float3 msTint = lerp(sunTintAway, skyHue * sunLum, duskK * lerp(0.8, 1, towardK));
		// (the low sun's light on the clouds' lit sides gold-orange, by its brightest channel, outside the
		// pink half of the sky away from it: its own air-mass tint, a coral red, with the blue sky light
		// over it made the lit undersides towards the sun salmon, the user's L6 again on 2026-12-20)
		const float sunMax = max(sunTintAway.r, max(sunTintAway.g, sunTintAway.b));
		float3 sunLit = lerp(sunTintAway, sunMax * float3(1, 0.62, 0.3), (1 - away) * duskK * 0.8);
		// (the afterglow's, redder the deeper into the cloud it has come: gold ridges, orange and red
		// flanks, the violet shade behind them)
		if (glow > 0)
			sunLit = lerp(sunLit, lerp(glowColour, dot(glowColour, float3(0.3, 0.59, 0.11)) * float3(2.0, 0.95, 0.12), 0.7 * pow(towardSun, 8)) * exp(-float3(0.1, 0.55, 1.2) * min(SIGMA * odL, 3)) * 1.0, glow * (1 - 0.45 * away));
		// (grey is thickness: the droplets scatter all colours alike, but the more cloud there is between a
		// point and the light the less gets there. From the sky the light comes from above: a flat puff or
		// a thin sheet stays white to its base, a tall heap's goes grey, a deep rain cloud's dark; the
		// user, 2026-12-22: "So that clouds not always look gray?" The sun's own light has its way through
		// the cloud already (od); what it scatters many times inside dims with the height as well while it
		// stands high, not from the side: a low sun lights a tall cloud's base. The height is known
		// from the cover map: no samples. A thunderstorm's deck is dark by its weather already: less of it there)
		const float above_ = max(thickAt - h, 0) * cShape.w * saturate(coverAt * 1.6) * cWeather.z;
		const float deep = lerp(lerp(0.32, 0.75, saturate(cWeather.y * 2)), 1.5, exp(-above_ / (70 * 1.2)));
		ambient *= deep;
		fromBelow *= deep;
		msTint *= lerp(1, deep, smoothstep(0.1, 0.6, sun.y));
		float3 s = ((sunLit * (energy * phase) + msTint * (msShare * msPhase)) * (1.3 * duskSun) + ambient * (0.85 * duskSky) + fromBelow) * shade + flash;
		// (at dawn and dusk no green: green at most the mean of red and blue. It was 0.56, a little
		// over: with the pink gone after sunrise the warm sun and the blue sky light summed to a
		// faint mint on the clouds opposite the sun, 2026-12-20)
		s.g = min(s.g, lerp(s.g, 0.5 * (s.r + s.b), duskK));
		// (linear lighting: the lights summed in linear light, the phase, the light's way through the
		// cloud and the share scattered many times as the physical weights they are, for the
		// brightness; the colour the display-value sum's above. The colours summed in linear light
		// themselves let the low sun's orange, saturated by the 2.2 power and the brightest term,
		// outweigh the blue sky light: salmon bodies towards the sun, a salmon wash under cover and
		// peach clouds away from it at 07:00, the L6 look back, 2026-12-21)
		// (under rain, snow or a closed deck no low sun reaches the clouds: a slate blue-grey dusk, not the
		// brown its orange made of the grey)
		const float gloom = duskK * (1 - clearSky) * smoothstep(0.25, 0.05, sun.y);
		s = lerp(s, dot(s, float3(0.3, 0.59, 0.11)) * float3(0.93, 0.97, 1.2), 0.75 * gloom);
		const float3 sLin = Lin(sunLit * (1.3 * duskSun * shade)) * (energy * phase) + Lin(msTint * (1.3 * duskSun * shade)) * (msShare * msPhase)
			+ Lin(ambient * (0.85 * duskSky * shade)) + Lin(fromBelow * shade) + Lin(flash);
		const float3 hue = Lin(max(s, 0));
		const float3 lumW = float3(0.2126, 0.7152, 0.0722);
		s = hue * (dot(sLin, lumW) / max(dot(hue, lumW), 1e-6));
		float dT = exp(-SIGMA * dens * dt);
		light += T * (1 - dT) * s;
		awaySum += T * (1 - dT) * t;
		flashLit += T * (1 - dT) * flash.b;
		// (the rims below: how much of the low sun's light gets through the cloud where the view
		// ray meets it; forward-scattered light gets further in than the single scattering's: a
		// quarter of the absorption)
		rimThrough += T * (1 - dT) * exp(-SIGMA * 0.25 * odL);
		T *= dT;
	}
	// At dawn and dusk the edges of the clouds towards the low sun, lit through, glow a saturated
	// gold-orange against their dark blue-grey bodies, the strongest contrast of the day (the user,
	// 2026-12-19: "NO orange/yellow edge lighting anywhere ... Where the clouds are thin there should
	// be more noticeable high contrast bright orange/yellow edge light"). The edge where the view ray
	// is only partly covered (a cloud's silhouette, its ragged base, a thin cloud), as much as the
	// sunlight gets through there; through a broad forward lobe (g 0.5: 6 times the side's light at
	// the sun, 3 at 30 degrees, 1 at 60), so a whole sky of clouds towards the sun has its rims, not
	// just the ones beside the disc. (Within the march a thin edge holds too little cloud for any
	// glow of its own to show: tried, barely a difference)
	// (linear lighting: the light under the cover back to display values: the rims, the shoulder,
	// the haze and the far clouds as they were; the whole to linear light again for the sky,
	// PS_Clouds)
	light = UnlinPremul(float4(light, T)).rgb;
	cAway = T < 0.99 ? awaySum / (1 - T) : 0.5 * (t0 + t1); // (no cloud: the layer's middle)
	// (the afterglow: thin clouds let the sky's blue through, which made their orange salmon: they
	// close sooner, and shine further through the haze, below)
	if (glow > 0) {
		const float closed = T * lerp(1, T * T, glow * (1 - away));
		light *= (1 - closed) / max(1 - T, 1e-3);
		T = closed;
	}
	if (duskK > 0 && T < 0.98) {
		const float alpha = 1 - T;
		const float edge = sqrt(saturate(4 * alpha * (1 - alpha))); // (a wider band than the partial cover alone)
		const float thr = sqrt(saturate(rimThrough / max(alpha, 1e-3)));
		const float rimLobe = HenyeyGreenstein(mu, 0.5) * 12.566371;
		// (its colour: the low sun's brightness, gold-yellow near the disc, orange further out; the
		// sun's own tint at the horizon is a deep red that drew the rims pink, not the photos' gold; yellower since the HDR look, whose highlights go towards white: the orange had gone peach-pink there)
		float3 gold = dot(sunTint, float3(0.3, 0.59, 0.11))
			* lerp(float3(1.2, 0.74, 0.26), float3(1.15, 0.95, 0.5), smoothstep(0.85, 0.99, towardSun));
		gold = lerp(gold, dot(sunTint, float3(0.3, 0.59, 0.11)) * lerp(float3(1.25, 0.5, 0.12), float3(1.2, 0.8, 0.32), smoothstep(0.9, 0.995, towardSun)), glow);
		// (rolled off softly towards the gold's own brightness: near the sun the lobe drove small
		// thin clouds and sharp edges to white outlines and flecks)
		float rim = duskK * (1 - 0.7 * sheetiness) * smoothstep(0.3, 0.85, towardSun) * rimLobe * edge * thr * 1.2;
		rim = rim / (1 + rim);
		// (and a thin bright one close to the sun: a cloud in front of the low sun is a dark body with a
		// gold edge, where the light gets through its thin fringe forwards, strong only within some
		// degrees of the disc; the user, 2026-12-27, on a horizon cloud before the sun without any.
		// The thin fringe alone (the edge's band squared), bounded like the wide one: no white outlines)
		// (falling off steadily from the disc to nothing at 40 degrees: a window of 6 to 22 degrees
		// ended on a visible border, the user, 2026-12-27; the bound before the fall-off, or it
		// held the rim at full strength until the window had all but closed)
		float nearK = saturate((mu - 0.766) / 0.23);
		float rimNear = duskK * (1 - 0.7 * sheetiness) * edge * edge * thr * 4.0;
		// (three times the wide rim's bound: at its own the edge did not show; six times went white)
		// (right beside the sun the rim is half as bright again: the last term only counts within some ten
		// degrees; twice as bright there went to a white glare. Costs nothing: measured 2026-12-27)
		cRim = gold * ((rim + rimNear / (1 + rimNear) * (nearK * nearK * nearK * (3.0 + 1.5 * pow(nearK, 9)))) * duskSun * cWeather.w);
	}
	// far clouds fade into the horizon's haze (FogColor, the weather's with the physical sky): as
	// much of it as the sky is cloudy, so an overcast horizon is grey, not the clear sky behind
	// (in clear air the far clouds stay longer, a fade length of 12000 against the 5000 of rain, snow
	// and fog (AirInfo, the weather's air): on a clear day the deck was gone into the haze well before
	// the horizon. The old formula with another length costs nothing; a smoothstep over the distance
	// and a veil over the far clouds each cost 0.3-0.6 ms, measured 2026-12-27)
	const float wetAir = AirInfo.x != 0 ? saturate(AirInfo.z * 3) : 0;
	float fade = exp(-t0 / lerp(12000, 5000, wetAir));
	// (reaching beyond's at the march's end, 9000 units: fade over the last stretch to 0)
	fade *= saturate((9000 - t0) / 2500);
	// and by the elevation too, over the lowest 9 degrees: by the distance alone the change from
	// the clouds to the haze took a fraction of a degree, a line along the horizon
	// (over the lowest 6 degrees now that the far clouds go on beyond, FarClouds; 9 into the flat haze)
	// (in clear air over the lowest 2 degrees only: the clouds reach nearer to the horizon)
	// (from above with the camera in the layer: the clouds at its own height reach to the horizon from
	// both sides of it, this pass above and PS_CloudsOver below; over the land no horizon to fade at)
	if (!cOver)
		fade = min(fade, lerp(smoothstep(0.004, lerp(0.04, 0.1, wetAir), rd.y), 1, fromAbove ? saturate((ro.y - base) / 40) : 0));
	fade = lerp(fade, sqrt(fade), glow * (1 - away));
	// a soft shoulder: the light above 0.5 rolled off towards 0.82 (the brightest parts keep
	// their relief instead of clipping to one white after the grade and the bloom)
	float lum = max(light.r, max(light.g, light.b));
	// (where a flash lights the cloud from inside it may go well over that: held at 0.82, and dimmed
	// by the rain's air, the brightest cloud of a night's strike was a middle grey)
	const float over = 0.32 + 2.2 * CloudFlash.w * saturate(flashLit);
	if (lum > 0.5)
		light *= (0.5 + (lum - 0.5) / (1 + (lum - 0.5) / over)) / lum;
	// (away from the sun at dawn and dusk the haze the far clouds go into takes the colour of the
	// sky behind them, at its own brightness, higher up: the horizon's dim violet all the way up
	// veiled their pink and blue in grey; not under falling rain or snow, AirInfo.z: a winter's
	// noon sun is as low, and the clear sky's blue had veiled a snowfall's deck, the weather
	// matrix of 2026-12-15)
	float3 haze = FogTintDir(rd);
	if (away > 0 && dot(skyThere, 1) > 1e-5) {
		const float3 L = float3(0.3, 0.59, 0.11);
		float3 skyTint = clamp(skyThere / max(dot(skyThere, L), 1e-4), 0, 2.5);
		const float veiled = AirInfo.x != 0 ? AirInfo.z : 0; // (none of it from a third of the full fall: a light snow had still been blue)
		haze = lerp(haze, dot(haze, L) * lerp(dot(skyTint, L).xxx, skyTint, 1.5), away * 0.85 * smoothstep(0.02, 0.2, rd.y) * (1 - saturate(veiled * 3)));
	}
	haze = LocalFogTint(haze, rd * 1e5); // (behind a fog bank: its colour)
	// (into the far clouds, FarClouds, as the clouds beyond the march are drawn)
	float4 farC = cOver ? float4(0, 0, 0, 1) : FarClouds(ro, rd, haze, hazeCover); // (over the land: no far clouds behind)
	float far = (1 - fade) * (1 - farC.a);
	float3 farRgb = farC.rgb / max(1 - farC.a, 1e-4);
	float3 rgb = light * fade + farRgb * far;
	cRim *= fade; // (a fade of its own by the sun's nearness cost 0.5 ms in every view, also by day: measured 2026-12-27)
	float trans = lerp(1, T, fade) * (1 - far);
	// with the air's fog (AirFog.h) the clouds behind the air's depth to the layer's base: into
	// the haze (as the far land goes), the sky's gaps between them by the weather's share of it
	// (AirInfo.z: rain, snow, fog; the clear sky's own haze is in the physical sky). Fading the
	// near clouds out instead had left the clear blue in a snowfall, and the far mountains paler
	// than the dark deck behind them in rain (the weather matrix of 2026-12-15)
	if (AirInfo.x != 0) {
		// (a quarter of the deck's relief kept through a downpour: all of it gone, the sky was one
		// flat grey; the gaps veiled at least 85% by falling rain or snow overhead too: at half the
		// clear blue had still shown through a harsh winter's thin snow cloud)
		const float airT = max(exp(-AirDepth(ro, ro + rd * t0, t0)), 0.25);
		const float gap = cOver ? 0 : max(1 - airT, 0.85) * AirInfo.z; // (the land's own air is in its picture)
		const float cov = 1 - trans;
		rgb = rgb * airT + haze * ((1 - airT) * cov + gap * (1 - cov));
		cRim *= airT;
		trans *= 1 - gap;
	}
	return float4(rgb, trans);
}

// The high clouds above the cumulus layer, as thin textured layers (cheap: a few dozen samples
// a pixel at most, in the sky's own pass at the full size). Both lie in wide organic regions (the
// smooth noise in cloudNoise.a, domain-warped, at tens of kilometres), so they cover large parts
// of the sky with ragged, thinning edges instead of patches.
// - Cirrus at 1600 units, of four kinds mixed by region (HighTypes; the sky's style, CloudHigh.w,
//   shifts which are where, so each sky differs):
//   streaks (fibratus): fine fibres combed along the wind over a milky veil, bent by a two-scale
//   warp, in bundles that fray along their length;
//   mares' tails (uncinus): separate tufts with a hooked head and a long thinning tail, in lanes
//   along the wind;
//   bands (spissatus): broad, denser bands along the wind with feathered edges;
//   ripples (cirrocumulus, undulatus, billows): waves across the wind broken into small cells
//   along their crests.
// - Altocumulus at 800 (CloudLayers.y; lower as it closes ahead of rain): rounded cells (the shape noise's Worley) with soft edges, smaller and
//   thinner towards the region's edge, shaded by their own thickness; the sheet (stratiformis)
//   closes them into rows across the wind, the patches (floccus) leave them apart. Lenticular
//   clouds now and then: smooth stacked lenses lying across the wind, standing still (they stand
//   over the hills in the wind, the others drift).
// - At dawn and dusk the sunlight on them is reddened by its long way through the air
//   (Rayleigh and Mie, as PhysicalSky's): golden, then orange, red and, against the blue sky's
//   light, pink.
// colour: the sky behind; ro, rd: the camera and the view (up).
float HighNoise(float2 p, float period, float fp)
{
	return cloudNoise.SampleLevel(cloudNoiseSampler, p / period, log2(max(fp * 256 / period, 1))).a;
}

// the same where p is warped by other noise: the warp can make p change several times faster
// over the screen than the pixel's footprint fp says (and in other directions, a bilinear texel
// of the warp at a time). dpx, dpy: p's change to the next pixel (ddx/ddy, taken outside any
// branch); the coarser of the two picks the level, so the warped noise never aliases (the
// cirrus' moire: zebra stripes in rectangular patches)
float HighNoiseD(float2 p, float period, float fp, float2 dpx, float2 dpy)
{
	float g = sqrt(max(dot(dpx, dpx), dot(dpy, dpy)));
	return cloudNoise.SampleLevel(cloudNoiseSampler, p / period, log2(max(max(fp, g) * 256 / period, 1))).a;
}

// the same averaged along a line: the noise over a segment `len` long along `axis` (unit), as
// across it the pixel's footprint (anisotropic filtering does the averaging, up to 16 to 1). The
// cirrus' smear sums the noise at a few taps up to 190 units apart along the wind: sampled at a
// point, detail finer than the taps' spacing interfered between them into fine stripes, bent
// with the streaks in patches (the moire seen at every distance); each tap now covers its
// stretch, so together they are one continuous blur along the streak, sharp across it
float HighNoiseLine(float2 p, float period, float fp, float2 dpx, float2 dpy, float2 axis, float len)
{
	// (across, one level blurrier than the pixel: the tufts' smoothstep sharpens the noise about
	// three times, which put their edges past the pixels' own frequency, fine stepped lines)
	float g = max(max(fp, sqrt(max(dot(dpx, dpx), dot(dpy, dpy)))) * 2, period / 256);
	float2 across = float2(-axis.y, axis.x);
	return cloudNoise.SampleGrad(highNoiseSampler, p / period, axis * (max(len, g) / period), across * (g / period)).a;
}

// the same, smooth: bilinear between the texels has a kink at every texel's edge, and a warp read
// that way bends what it warps at sharp corners (the cirrus' ripples ran in zigzags, closed into
// rings of zigzag contour lines, the user's play test 17 of 17.9, 2026-12-08, in a heatwave's
// sky); with the texel weights eased (smoothstep), its slope runs on across the edges
float HighNoiseSmooth(float2 p, float period, float fp)
{
	const int level = (int)ceil(log2(max(fp * 256 / period, 1)));
	const float n = max(256 >> min(level, 8), 1);
	const float2 q = p / period * n - 0.5;
	const float2 i = floor(q), f = q - i;
	return cloudNoise.SampleLevel(cloudNoiseSampler, (i + f * f * (3 - 2 * f) + 0.5) / n, level).a;
}

// a wave of `cycles` cycles (its change to the next pixel cx, cy in cycles): 0-1, faded to its
// mean 0.5 as it nears the pixels' own frequency (full up to 1/14 of a cycle a pixel, gone at 1/7)
float2 HighWave(float cycles, float cx, float cy)
{
	float r = saturate(2 - max(abs(cx), abs(cy)) / 0.07);
	return float2(0.5 + 0.5 * r * sin(cycles * 6.2831853), r);
}

// a high layer's regions: 0-1, how much of the layer is there (cover 0-1 widens them)
float HighRegions(float2 p, float fp, float cover, float scale, float2 seed, float edge = 0.22)
{
	float2 w = float2(HighNoise(p + seed * 9000, 30000 * scale, fp), HighNoise(p.yx + seed * 7000, 30000 * scale, fp)) - 0.5;
	p += w * 9000 * scale;
	float n = HighNoise(p + seed * 5000, 21000 * scale, fp) * 0.6 + HighNoise(p + seed * 3000, 8000 * scale, fp) * 0.3
		+ HighNoise(p + seed * 1000, 2600 * scale, fp) * 0.1;
	// (a wider edge centred where the narrow one was: as much of the sky covered)
	float th = lerp(0.78, 0.3, cover) - (edge - 0.22) * 0.5;
	return smoothstep(th, th + edge, n) * saturate(cover * 20); // (none at 0)
}

// an altocumulus cell's density at q (the shape noise's Worley, about 80 units across)
float HighCell(float2 q, float evolve, float fp)
{
	float4 s = cloudShape.SampleLevel(cloud3DSampler, float3(q / 640, evolve), max(log2(fp * 64 / 640), 0));
	return s.b * 0.62 + s.a * 0.26 + s.g * 0.12;
}

float HighHash(float2 c)
{
	return frac(sin(dot(c, float2(127.1, 311.7))) * 43758.5453);
}

// the cirrus kinds' weights at p: x mares' tails, y bands, z ripples (the rest streaks); style
// 0-1 moves their regions
float3 HighTypes(float2 p, float fp, float style)
{
	float a = HighNoise(p + float2(17000, 3000) + style * 41000, 46000, fp);
	float b = HighNoise(p.yx + float2(9000, 21000) + style * 23000, 33000, fp);
	float s1 = sin(style * 6.2831853), s2 = cos(style * 6.2831853);
	float tails = smoothstep(0.56, 0.68, a + 0.12 * s1);
	float ripples = smoothstep(0.44, 0.32, a - 0.12 * s2);
	float bands = smoothstep(0.58, 0.7, b + 0.1 * s2) * (1 - ripples);
	return float3(tails, bands, ripples);
}

float3 HighClouds(float3 ro, float3 rd, float3 colour)
{
	if (rd.y <= 0.01 || max(CloudHigh.x, CloudFromHigh.x * step(0.001, CloudFront.w)) + max(CloudHigh.y, CloudFromHigh.y * step(0.001, CloudFront.w)) <= 0.001)
		return colour;
	float3 sun = normalize(CloudLightDir.xyz);
	float forward = HenyeyGreenstein(dot(rd, sun), 0.6) * 12.566371; // 1: as much as to the side
	float3 ambient = lerp(CloudSkyUp.rgb, CloudSkyHorizon.rgb, 0.3);
	CloudAt(ro.xz);
	float3 sunLight = CloudLightColour.rgb * cWeather.w * DuskTint(sun, 0.035);
	{
		float duskK = smoothstep(0.55, 0.05, sun.y) * smoothstep(-0.1, -0.02, sun.y);
		sunLight *= lerp(1, 1.6, duskK);
		// (the afterglow: the cirrus last of all)
		const float glow = AfterglowAt(sun.y - 0.02) * (1 - cWeather.y);
		sunLight = lerp(sunLight, max(CloudLightColour.r, max(CloudLightColour.g, CloudLightColour.b)) * cWeather.w * 1.3
			* lerp(AfterglowColour(sun.y, saturate(0.3 - dot(rd, sun))), float3(1.25, 0.62, 0.12), 0.8 * pow(saturate(dot(rd, sun)), 6)), glow);
		// (towards the sun its forward light had washed them out to a pale pink: held back, and the
		// blue sky's light on them as well, so they burn gold and red)
		forward = lerp(forward, min(forward, 1.1), glow);
		sunLight *= lerp(1, 0.72, glow);
		ambient *= lerp(1, 0.45, glow);
		ambient *= lerp(1, 0.6, duskK);
	}
	// the wind up there: 25 degrees to the right of the one the low clouds came with (CloudAloft, their drift)
#ifdef OLD_ALOFT // (tests: WKBAI_CLOUD_OLD=17)
	const float2 wind = CloudFront.xy, aloft16 = CloudDrift() * 1.423, aloft8 = CloudDrift() * 1.107;
#else
	const float2 wind = CloudFront.xy * 0.9063 + float2(CloudFront.y, -CloudFront.x) * 0.4226;
	const float2 aloft16 = CloudAloft.xy * 2.2, aloft8 = CloudAloft.xy * 1.5;
#endif
	const float2 across = float2(-wind.y, wind.x);
	float grazing = 1 / max(rd.y, 0.08); // the pixel's footprint stretched towards the horizon
	// (linear lighting: the layers laid over the sky in linear light, their sun and sky light
	// summed in it; Unlin at the end)
	colour = Lin(colour);
	// towards the horizon the layers are seen edge on: denser, then lost in the haze
	float edgeOn = lerp(1.5, 1, saturate(rd.y * 3)) * saturate(rd.y * 8);
	{
		float t = (1600 - ro.y) / rd.y;
		CloudAt(ro.xz + rd.xz * t);
		float2 p = ro.xz + rd.xz * t - aloft16;
		float fp = t * 0.0012 * grazing; // the pixel's size there
		float2 styleShift = cHigh.w * float2(61000, 37000); // each sky its own regions
		// the warps (the streaks' bend, the fibres' sway, the ripples' bend) and their change over
		// the screen, taken here, before any branch (ddx/ddy are undefined in divergent code).
		// The bend from its broad octaves only (at least 1000 units a texel), the ripples' bend
		// too (188, and 2 cycles instead of 6: its octaves as fine as the waves curled them into
		// contour lines), the sway from two levels coarser: a smear's taps lie up to 1500 units along the
		// bent wind, so the bend's fine octaves swung them through the noise several times faster
		// than the sky moved, a texel of the bend at a time: fingerprint stripes in rectangular
		// patches (the moire), at every distance
		float2 dpx = ddx(p), dpy = ddy(p);
		float wAng = HighNoiseSmooth(p + styleShift, 16000, max(fp, 1000));
		// the bend's slope over the sky (radians a unit, as ang below): a smear's taps lie up to
		// 3 km along the bent wind, and where the bend turns faster than 1 / that the taps far
		// along swing through the noise faster than the sky moves and the streaks fold into thin
		// contour lines (the user's play test 18 of 17.9, 2026-12-11, in the drought's sky: "there is
		// still moire in the cirrus clouds"); there the bend takes less of it (angK, by the smear's
		// length below). (Smooth texel weights, as the ripples' bend: bilinear's kinks folded too)
		float gAngLen;
		{
			const float e = max(fp, 1000) * 0.5;
			const float2 g = float2(HighNoiseSmooth(p + styleShift + float2(e, 0), 16000, max(fp, 1000)) - HighNoiseSmooth(p + styleShift - float2(e, 0), 16000, max(fp, 1000)),
				HighNoiseSmooth(p + styleShift + float2(0, e), 16000, max(fp, 1000)) - HighNoiseSmooth(p + styleShift - float2(0, e), 16000, max(fp, 1000))) * (1.8 / (2 * e));
			gAngLen = length(g) + 1e-9;
		}
		float wFib = HighNoiseSmooth(p, 14000, max(fp * 4, 440));
		// the sway's slope (units of sway a unit): the fibres run along f.y (across the wind plus
		// the sway, 1000 units of it), and where the sway's slope passed 1 / 1000 their lines closed
		// into loops, contour rings in the thin cirrus (the user's play test 18 of 17.9, 2026-12-11,
		// the drought's sky: "there is still moire in the cirrus clouds"); there less sway (fibK)
		float fibK;
		{
			const float e = max(fp * 4, 440) * 0.5;
			const float2 g = float2(HighNoiseSmooth(p + float2(e, 0), 14000, max(fp * 4, 440)) - HighNoiseSmooth(p - float2(e, 0), 14000, max(fp * 4, 440)),
				HighNoiseSmooth(p + float2(0, e), 14000, max(fp * 4, 440)) - HighNoiseSmooth(p - float2(0, e), 14000, max(fp * 4, 440))) * (1000 / (2 * e));
			fibK = min(1, 0.45 / (length(g) + 1e-6));
		}
		float wRip = HighNoiseSmooth(p + 500, 3000, max(fp * 4, 188));
		// the ripples' bend's slope over the sky (cycles a unit, as the bend below: 2 cycles), from
		// a texel's distance either side: where it comes near the waves' own (1 / wavelength) the
		// bend folds the waves round into closed rings, so each wave takes less of it there (rippleK)
		float2 gRip;
		{
			const float e = max(fp * 4, 188) * 0.5;
			gRip = float2(HighNoiseSmooth(p + 500 + float2(e, 0), 3000, max(fp * 4, 188)) - HighNoiseSmooth(p + 500 - float2(e, 0), 3000, max(fp * 4, 188)),
				HighNoiseSmooth(p + 500 + float2(0, e), 3000, max(fp * 4, 188)) - HighNoiseSmooth(p + 500 - float2(0, e), 3000, max(fp * 4, 188))) * (2 / (2 * e));
		}
		const float gRipLen = length(gRip) + 1e-7;
		const float3 rippleK = min(1, 0.5 / (float3(140, 230, 320) * gRipLen));
		float lamN = HighNoise(p + 8100, 20000, fp);
		float2 dAng = float2(ddx(wAng), ddy(wAng)) * 1.8;
		float2 dFib = float2(ddx(wFib), ddy(wFib)) * (1000 * fibK);
		float2 dRip = float2(ddx(wRip), ddy(wRip)) * 2;
		// (the cirrus' fields twice as large, their edges fading out over three times as far: the
		// fields had been small patches ending abruptly, the user, 2026-12-08: "cirrus cloud
		// layers should fade out much more slowly at the edges and be larger generally"; the
		// threshold lowered by half the wider edge, HighRegions, so as much of the sky is covered)
		float regions = HighRegions(p + styleShift, fp, cHigh.x, 2.2, float2(0.31, 0.77), 0.66);
		regions *= regions * (3 - 2 * regions); // (eased: the fade's start and end soft as well)
		if (regions > 0.001) {
			const int q = (int)SkyFlags.w; // the clouds' quality: Low 0 to Ultra 3
			float3 types = HighTypes(p, fp, cHigh.w);
			if (q <= 0)
				types.x = 0; // Low: no mares' tails; the ripples as their cells only (below)
			// the wind's direction turning slowly over the sky (the streaks' bend)
			float ang = (wAng - 0.5) * 1.8;
			float2 dir = float2(wind.x * cos(ang) - wind.y * sin(ang), wind.x * sin(ang) + wind.y * cos(ang));
			float2 perp = float2(-dir.y, dir.x);
			// the smear's form by the kinds there: its length, how one-sided (a mares' tail: the
			// head downwind, the tail trailing upwind), its hook, the tufts' size
			float streakW = saturate(1 - types.x - types.y);
			// (twice as long and as large as at first: the user's reference skies of 2026-12-08 show
			// long bands right across the sky, not tufts; the anisotropic taps keep them smooth)
			float L = lerp(lerp(1600, 2200, types.x), 3000, types.y); // (a tuft 1-2 km at 8 km up: here 1600)
			// (the bend where it would fold the smear: at most a third of a radian over its length)
			const float angK = min(1, 0.35 / (L * gAngLen));
			dir = float2(wind.x * cos(ang * angK) - wind.y * sin(ang * angK), wind.x * sin(ang * angK) + wind.y * cos(ang * angK));
			perp = float2(-dir.y, dir.x);
			dAng *= angK;
			float asym = types.x;
			float hookSide = HighHash(floor((p + styleShift) / 9000)) > 0.5 ? 1 : -1;
			float hook = types.x * 0.3 * hookSide;
			float tuftScale = lerp(1.8, 3.2, types.y);
			const int N = q <= 0 ? 3 : q == 1 ? 5 : 8;
			// the tufts' edge softer with the distance: past a few units a pixel the noise comes
			// from mips whose texels are a few pixels wide, each a straight ramp, and the edge's
			// steepening made every ramp a thin band: stepped zigzag lines in the far cirrus
			float soft = 0.16 * saturate(log2(max(fp, 1) / 6) / 3);
			float sum = 0, wsum = 0;
			[loop] for (int i = 0; i < N; i++) {
				float s = (i + 0.5) / N;
				float along = lerp(s - 0.5, -s, asym) * L;
				float w = lerp(1, pow(1 - s, 1.5) * 2, asym);
				float hookT = hook * s * s * L * 0.3;
				float2 o = p + dir * along + perp * hookT;
				// (o turns with the bend: far along the smear a small turn moves it a lot)
				float2 turn = perp * along - dir * hookT;
				float2 ox = dpx + turn * dAng.x, oy = dpy + turn * dAng.y;
				// (the noise at the two tuft sizes, blended by the bands' share: one period varying
				// over the sky, o / (560 x tuftScale), had the noise's frequency grow with the distance
				// from the world's origin times the period's slope, tens of thousands of units out:
				// the tufts folded into thin contour rings wherever the cloud's kind changed, the
				// user's play test 18 of 17.9, 2026-12-11, in the drought's sky: "there is still moire
				// in the cirrus clouds"; as the ripples' three fixed wavelengths)
				float n = 0;
				if (types.y < 0.999)
					n += (1 - types.y) * (HighNoiseLine(o + 1300, 560 * 1.8, fp, ox, oy, dir, L / N) * 0.65 + HighNoiseLine(o + 700, 200 * 1.8, fp, ox, oy, dir, L / N) * 0.35);
				if (types.y > 0.001)
					n += types.y * (HighNoiseLine(o + 1300, 560 * 3.2, fp, ox, oy, dir, L / N) * 0.65 + HighNoiseLine(o + 700, 200 * 3.2, fp, ox, oy, dir, L / N) * 0.35);
				// (the tufts' ends soft: a streak thins out along and across instead of stopping)
				// (lower: the bands cover most of a field, as in the reference skies)
				sum += w * smoothstep(0.3 - soft, 0.8 + soft, n);
				wsum += w;
			}
			float smear = sum / wsum;
			// (the smear's thick parts reach full density sooner: firmer cores in the wide, soft
			// fields, the user's reference skies of 2026-12-08)
			float d = smoothstep(0.03, lerp(0.55, 0.42, types.y), smear);
			// the fine fibres in it, along the wind
			// (swayed by up to 500 units, from the sway's broad octaves: by 1300 from its fine ones
			// the sway's slope passed the fibres' own and folded them into fingerprint loops, and in
			// a warp texel they ran several times as dense as the footprint says)
			float2 f = float2(dot(p, wind), dot(p, across) + (wFib - 0.5) * 1000 * fibK);
			float2 fx = float2(dot(dpx, wind), dot(dpx, across) + dFib.x);
			float2 fy = float2(dot(dpy, wind), dot(dpy, across) + dFib.y);
			const float2 s1 = float2(1.0 / 3000, 1.0 / 60), s2 = float2(1.0 / 9000, 1.0 / 190);
			// (one level blurrier than the pixel: hairlines at two pixels stepped along their length)
			float fine = HighNoiseD(f * s1 + 0.53, 1, fp / 30, fx * s1 * 2, fy * s1 * 2) * 0.6
				+ HighNoiseD(f * s2 + 0.21, 1, fp / 95, fx * s2 * 2, fy * s2 * 2) * 0.4;
			// The dense parts cloudier, the thin ones streaky (the user's reference skies,
			// 2026-12-08: "the more firm ones are more cloudy in appearance"): where the smear
			// is thick the fibres give way to soft billows (the altocumulus' cells, larger), a
			// little shaded in their middles; the thin veil keeps its fibres
			const float firm = smoothstep(0.35, 0.8, d) * (q <= 0 ? 0.6 : 1);
			float billow = 0.5;
			if (firm > 0.01)
				billow = HighCell(p * 0.55 + 4100, 0.47 + CloudScale.w * 0.0005, fp * 0.55);
			// (the fibres combed through the thin parts and the edges, the cores smooth and bright,
			// as in the reference photos: cirrus' cores are near opaque white, 0.9)
			d *= lerp(lerp(0.4, 1.2, fine), lerp(0.75, 1.1, smoothstep(0.25, 0.75, billow)), firm);
			float opacity = lerp(lerp(0.72, 0.8, types.x), 0.9, types.y) + 0.08 * firm;
			// ripples (cirrocumulus, undulatus, billows): waves across the wind (140-320 units
			// apart, bent), broken along their crests into small cells.
			// The spacing goes from one of three fixed wavelengths to the next over the sky: a
			// varying lambda in f.x / lambda made the waves' frequency grow with the distance
			// from the world's origin (f.x times lambda's slope), into the tens of cycles a pixel
			// in each of lambda's texels, the moire. Each wave fades to a soft sheet by its true
			// frequency on the screen (with the bend's).
			if (types.z > 0.01) {
				float3 lw = saturate(1 - abs(lamN * 2 - float3(0, 1, 2)));
				float bend = (wRip - 0.5) * 2;
				float2 w0 = HighWave(f.x / 140 + bend * rippleK.x, fx.x / 140 + dRip.x * rippleK.x, fy.x / 140 + dRip.y * rippleK.x);
				float2 w1 = HighWave(f.x / 230 + bend * rippleK.y, fx.x / 230 + dRip.x * rippleK.y, fy.x / 230 + dRip.y * rippleK.y);
				float2 w2 = HighWave(f.x / 320 + bend * rippleK.z, fx.x / 320 + dRip.x * rippleK.z, fy.x / 320 + dRip.y * rippleK.z);
				float wave = (w0.x * lw.x + w1.x * lw.y + w2.x * lw.z) / max(dot(lw, 1), 1e-4);
				float resolved = (w0.y * lw.x + w1.y * lw.y + w2.y * lw.z) / max(dot(lw, 1), 1e-4);
				float cell = HighCell(p * 1.3, 0.61 + CloudScale.w * 0.0006, fp * 1.3);
				float rip;
				if (q <= 0) {
					// Low: a field of cloudlets (cirrocumulus) from the cells alone, larger (before
					// the moire fix this region fell back to the streaks, whose three point-sampled
					// taps broke into such a field, with the moire inside)
					float big = HighCell(p * 0.45 + 2900, 0.23 + CloudScale.w * 0.0006, fp * 0.45);
					rip = smoothstep(0.38, 0.6, big * 0.7 + cell * 0.3) * lerp(0.7, 1, fine);
				}
				else {
					rip = smoothstep(0.35, 0.95, wave * 0.5 + cell * 0.6) * lerp(0.7, 1, fine);
					// (where the waves are only a few pixels apart, a soft sheet instead)
					rip = lerp(0.3, rip, resolved);
					// (and softer near the sun: its glow through them made white zebra stripes of the waves,
					// the user's play test 18, L6)
					rip = lerp(rip, lerp(0.3, rip, 0.35), saturate((forward - 1.5) / 3));
				}
				d = lerp(d, rip * smoothstep(0.02, 0.3, smear + 0.15), types.z);
				opacity = lerp(opacity, 0.7, types.z);
			}
			d = saturate(d + 0.12) * regions; // (with the veil)
			float a = saturate(d * opacity * edgeOn) * exp(-t / 16000);
			// thin ice: white, lit through towards the sun (a halo's glow), little shade
			float3 c = Unlin(Lin(sunLight * (0.84 + 0.4 * min(forward, 3)) * lerp(1, 0.92, d)) + Lin(ambient * 0.6)); // (the glow capped: stripes, above)
			c *= lerp(1, 0.86 + 0.2 * billow, firm); // (the billows' relief)
			colour = lerp(colour, Lin(c), a);
		}
	}
	{
		float t = (CloudLayers.y - ro.y) / rd.y;
		CloudAt(ro.xz + rd.xz * t);
		float2 still = ro.xz + rd.xz * t; // (where the lenticulars stand)
		float2 p = still - aloft8;
		float fp = t * 0.0012 * grazing;
		float sheet = cHigh.z;
		// the rows' bent waves and their change over the screen (before the branch, as the
		// cirrus' ripples): faded by their true frequency, no moire
		float2 rowP = p + across * (HighNoise(p, 5000, fp) - 0.5) * 900 + wind * (HighNoise(p + 1700, 1800, fp) - 0.5) * 160;
		float rowC = dot(rowP, wind) / 150;
		float rows = HighWave(rowC, ddx(rowC), ddy(rowC)).x;
		float regions = HighRegions(p + cHigh.w * float2(43000, 71000), fp, cHigh.y, lerp(0.55, 0.8, sheet), float2(0.13, 0.42));
		if (regions > 0.001) {
			// the cells (about 80 units across, slowly changing), ragged by smaller ones; in a
			// sheet set in rows across the wind
			float evolve = 0.37 + CloudScale.w * 0.0008;
			float rowsHere = smoothstep(0.35, 0.7, HighNoise(p + 4100, 3200, fp)); // rows in places, not everywhere
			float cell = HighCell(p, evolve, fp) + (rows - 0.5) * 0.2 * sheet * rowsHere;
			// ragged, cauliflower edges: eaten by the 3D detail noise (about 20 units)
			if (SkyFlags.w >= 2) { // (High and Ultra)
				float3 dn = cloudDetail.SampleLevel(cloud3DSampler, float3(p / 160, evolve * 3), max(log2(fp * 32 / 160), 0)).rgb;
				cell -= (1 - (dn.r * 0.6 + dn.g * 0.4)) * 0.14;
			}
			else
				cell -= 0.06;
			// smaller and thinner towards the region's edge; a sheet's cells join
			float th = lerp(0.6, 0.44, regions) - 0.08 * sheet;
			float d = smoothstep(th, th + 0.3, cell) * regions;
			// the cell's own shadow: as thick as it is towards the sun (its middle grey from below,
			// its thin rims lit through)
			float dSun = SkyFlags.w >= 1 ? smoothstep(th, th + 0.3, HighCell(p + sun.xz / max(sun.y, 0.25) * 18, evolve, fp)) * regions : d; // (Low: its own thickness)
			float lit = 1 - saturate(smoothstep(0.3, 1, d) * 0.6 + dSun * 0.35);
			float a = saturate(d * lerp(0.8, 1.15, sheet) * edgeOn) * 0.88 * exp(-t / 9000);
			// the shaded parts are lit by the sky (blue-grey), the sunlit ones by the sun
			float3 shadowed = lerp(ambient, dot(ambient, float3(0.3, 0.59, 0.11)).xxx, 0.5) * 1.05;
			float3 sunlit = Unlin(Lin(sunLight * (0.62 + 0.4 * (1 - d) * forward)) + Lin(ambient * 0.45));
			float3 c = lerp(Lin(shadowed), Lin(sunlit), lit);
			colour = lerp(colour, c, a);
		}
		// Altostratus ahead of rain (CloudLayers.z, the weather's course: UpdateCloudBuffer): a grey sheet
		// without cells over the middle layer, in broad streaks along the wind, thicker upwind first (it
		// comes from there); thin, the sun is a pale disc through it, then it closes. Two samples.
		if (CloudLayers.z > 0.001) {
			float coming = saturate(CloudLayers.z * 1.8 - 0.4 - dot(rd.xz * t, wind) / 14000) * saturate(CloudLayers.z * 4);
			float n = HighNoise(float2(dot(p, wind) * 0.35, dot(p, across)), 7000, fp) * 0.6 + HighNoise(p + 3100, 2100, fp) * 0.4;
			float a = saturate(coming * (0.5 + 0.9 * n) * edgeOn) * 0.9 * exp(-t / 14000);
			float3 c = Lin(sunLight * (0.46 + 0.22 * min(forward, 3) * (1 - a))) + Lin(ambient * 0.8); // (lighter than the heaps' bases under it)
			colour = lerp(colour, c, a);
		}
	}
	// lenticular: in some places of some skies, while there is high cloud at all; smooth lenses
	// 1-2 km long lying across the wind, two or three stacked a little apart along it, their
	// edges finely streaked
	{
		float amount = step(1, SkyFlags.w) * saturate(max(cHigh.x, cHigh.y) * 3) * smoothstep(0.62, 0.72, HighNoise(float2(cHigh.w * 37000, 5300), 52000, 0));
		float t = (900 - ro.y) / rd.y;
		float2 q = ro.xz + rd.xz * t;
		float fp = t * 0.0012 * grazing;
		float place = smoothstep(0.6, 0.75, HighNoise(q + 13000 + cHigh.w * 29000, 24000, fp)) * amount;
		if (place > 0.001) {
			float2 g = float2(dot(q, wind) / 1500, dot(q, across) / 2800);
			float2 gi = floor(g), gf = frac(g) - 0.5;
			float2 jit = float2(HighHash(gi), HighHash(gi + 9.7)) - 0.5;
			float present = step(0.55, HighHash(gi + 4.3));
			float stacks = 1 + floor(HighHash(gi + 2.1) * 3); // 1-3
			float len = lerp(0.22, 0.34, HighHash(gi + 5.5)); // half its length, in cells across
			float lens = 0;
			[unroll] for (int k = 0; k < 3; k++) {
				if (k >= stacks)
					break;
				float2 o = gf - jit * float2(0.2, 0.2) - float2((k - (stacks - 1) * 0.5) * 0.17, k * 0.025);
				float2 e = o / float2(0.06 * (1 - 0.18 * k), len * (1 - 0.15 * k));
				float r = dot(e, e);
				lens = max(lens, smoothstep(1, 0.25, r) * lerp(0.55, 1, HighNoise(float2(dot(q, across), dot(q, wind) * 8) / 3000 + k * 0.3, 1, fp / 375)));
			}
			float d = lens * present * place;
			float a = saturate(d * 0.85 * edgeOn) * exp(-t / 12000);
			float3 c = Lin(sunLight * (0.7 + 0.45 * forward) * lerp(1.05, 0.85, d)) + Lin(ambient * 0.55);
			colour = lerp(colour, c, a);
		}
	}
	return Unlin(colour);
}

// A physical sky (with the volumetric clouds, instead of the sky box, whose painted clouds
// would show through and disagree with the real ones): single scattering in a planet's
// atmosphere, Rayleigh and Mie with exponential densities (8 and 1.2 km scale heights), 8 steps
// along the view and 4 towards the sun, tone-mapped to 0-1; the sun's disc through the air.
// The Physical model adds the light scattered more than once (atmMultiScatter) and the eye's
// adaptation (AtmExposure). The haze's horizon, the reflections and the sky light take this same
// sky through the sample pass (PS_SkySamples), read back on the CPU.
static const float ATM_EARTH = 6360, ATM_TOP = 6420;
static const float3 ATM_RAYLEIGH = float3(5.8e-3, 13.5e-3, 33.1e-3);
static const float ATM_MIE = 21e-3;
// the air's aerosol (SkyAir: its Mie against the model's own, 1 / its scale height in km;
// SkyAirExt: its extinction per channel against its scattering, 1.1 as before; AtmAir on the CPU)
float3 MieExt() { return ATM_MIE * SkyAir.x * SkyAirExt.rgb; }
// ozone's absorption (its Chappuis band: orange and red), in a layer round 25 km: the deep blue
// overhead at sunset and in the twilight (Hulburt 1953: ozone, not Rayleigh, makes most of the
// twilight's blue). Red at the screen's red, about 610 nm, near the band's peak at 603 nm, half
// as much again as at 550 nm (green): at 680 nm, a fifth of that, the twilight sky stood lilac
// and grey, the play test of 2026-12-08; the Physical model only, as AtmMultiScatterLut's.
// (3.0e-3 at the red: more than the green, the low sky's warm light turned yellow-green, its
// horizon 0.86 1.00 0.38 away from a sun 5 degrees up and olive clouds against it, the user's shots
// of 2026-12-18; as much as the green now: yellow there, the twilight's zenith still deep blue)
static const float3 ATM_OZONE = float3(1.9e-3, 1.881e-3, 0.085e-3);
float OzoneDensity(float h)
{
	return max(0, 1 - abs(h - 25) / 15);
}

// The light scattered twice and more (the Physical model), per unit of scattering, for a
// sun of 1 (AtmMultiScatterLut on the CPU): u the height (0-60 km), v the sun's cosine to the
// zenith there (-1..1). Paler and bluer than the single scattering; it lights the sky in the
// earth's shadow after sunset, which single scattering leaves black.
Texture2D atmMultiScatter;

// The eye's adaptation to the physical sky's brightness by the sun's height (sy, its sine):
// ln of the sky's mean brightness away from the sun at 60 degrees over that at sy (single and
// multiple scattering, worked out once offline from this model), 0 at and above 60. Dawn and
// dusk are 10 to 100 times dimmer than noon and look lit, not dark (the play test of
// 2026-12-08: a navy sky at sunset); taken in full (ATM_ADAPT) up to 80 times, about 3
// degrees under the horizon, after which the sky darkens into the night. ATM_DAY: the day's
// exposure, the multiple scattering's added light taken back (the noon sky as before).
static const float ATM_DAY = 0.6, ATM_ADAPT = 1.0, ATM_MAX_GAIN = 80;
static const float ATM_EXP_Y[13] = { -0.0872, -0.0698, -0.0523, -0.0349, -0.0175, 0, 0.0175, 0.0349, 0.0872, 0.1736, 0.342, 0.5, 0.866 };
// (by day held at the 5 degrees' exposure, 1.6 instead of falling to 0.6 at noon: the day's
// sky had stood a deep navy overhead, "compared to a real sky too dark", the user's play test 18
// of 17.9, 2026-12-11; dawn and dusk, approved, as they were)
static const float ATM_EXP_L[13] = { 6.31, 4.98, 4.07, 3.36, 2.67, 2.157, 1.768, 1.488, 0.993, 1.0, 1.0, 1.0, 1.0 };
float AtmExposure(float sy)
{
	// (over the table's top, 60 degrees: its last value; it had been 0 there, the summer noon's
	// sky at the old dim exposure whatever the table said)
	float l = sy <= ATM_EXP_Y[0] ? ATM_EXP_L[0] : ATM_EXP_L[12];
	[unroll] for (int i = 0; i < 12; i++)
		if (sy > ATM_EXP_Y[i] && sy <= ATM_EXP_Y[i + 1])
			l = lerp(ATM_EXP_L[i], ATM_EXP_L[i + 1], (sy - ATM_EXP_Y[i]) / (ATM_EXP_Y[i + 1] - ATM_EXP_Y[i]));
	return ATM_DAY * exp(min(l * ATM_ADAPT, log(ATM_MAX_GAIN)));
}

float AtmTop(float3 o, float3 d)
{
	float b = dot(o, d), c = dot(o, o) - ATM_TOP * ATM_TOP;
	return -b + sqrt(max(b * b - c, 0));
}

// The physical sky's tone curve: 1 - exp(-c) for each channel, which bleaches a bright blue
// towards cyan-grey (the red and green catch up with it). With look
// (the scene's sky) the curve runs on the brightest channel and the others are scaled
// with it, so the noon sky stays a deep blue; the glow round the sun and its disc (far over 1)
// go back to the old curve, towards white; and the low sun's sky has the old curve all through
// (sunY: the sun's height, the sine; under 10 degrees none of the hue kept, over 20 all of it,
// as the eye's adaptation): kept at dawn and dusk the blue and the orange met in a yellow-green
// band along the horizon, and the sunrise and the sunset keep their approved look.
// (wkbai's own, no outside code.)
float3 SkyToneLook(float3 c, float sunY, bool look)
{
	const float3 pc = 1 - exp(-c);
	const float m = max(c.r, max(c.g, c.b));
	const float3 hp = c * ((1 - exp(-m)) / max(m, 1e-5));
	// (with the sun low half of it hue-kept: by each channel alone the sunrise's orange band went
	// yellow, and where it met the blue above green, the clouds in it green too, the user's play
	// test 18, L6: "Horizon also has a greenish tint now")
	const float low = (1 - smoothstep(0.17, 0.34, sunY)) * (1 - smoothstep(1.5, 4.0, m));
	if (!look)
		return lerp(pc, hp, 0.5 * low);
	return lerp(hp, pc, max(smoothstep(1.5, 4.0, m), 0.5 * (1 - smoothstep(0.17, 0.34, sunY))));
}
float3 SkyTone(float3 c, float sunY)
{
	return SkyToneLook(c, sunY, true);
}

// The air the physical sky is worked out for: the model (RenderSettings::skyModel 1: Physical),
// the aerosol's Mie against the model's own, 1 / its scale height (km), its extinction (MieExt).
// The sky pass takes the sky's own (SkyAtm: SkyBuffer); the sample pass its buffer's
// (SkySampleBuffer), so the CPU's sky light, haze and reflections come from this one sky.
// msRows: the multiple scattering's table read as it is stored (AtmMultiScatterLut: a row per
// height, a column per the sun's cosine), as the CPU's copy of the sky read it; the drawn sky reads
// it the same way since the user chose it (2026-12-17: a light blue noon, bluer twilight); before,
// it read it the other way round (height across, the sun down), found when the sample pass took
// over from the CPU's copy. SkyAir.z carries it; wkconfig.json "skyMultiScatterFix": false brings
// the old read back for comparisons.
struct AtmParams
{
	bool physical, msRows;
	float mie, invH;
	float3 mieExt;
};
AtmParams SkyAtm()
{
	AtmParams a;
	a.physical = SkyRight.w != 0;
	a.msRows = SkyAir.z != 0;
	a.mie = SkyAir.x;
	a.invH = SkyAir.y;
	a.mieExt = MieExt();
	return a;
}

// (disc: the sun's disc and the day's glow round it, the drawn sky's; none for the samples: the
// haze and the reflections took the sky without them; look: the HDR look's SkyTone; hazeGlow:
// the haze's own glow round the sun for the samples, wider than the drawn sky's and at the
// eye's full twilight adaptation: one Mie lobe, g 0.83, a third of the weight. The haze along
// the horizon, the reflected sky and the sky light had it from the CPU's copy of this sky, and
// the approved dawn and dusk are built on it: a white-gold glow on the horizon and the sea
// towards the sun, the land's light at dawn. With the drawn sky's own lobe the haze took the
// low sky's olive band instead and the land went 7% darker, the GPU sky samples' first shots,
// 2026-12-17.)
float3 PhysicalSkyAt(float3 rd, float3 sun, AtmParams air, bool disc, bool look, bool hazeGlow)
{
	rd = normalize(float3(rd.x, max(rd.y, 0.0), rd.z));
	float3 o = float3(0, ATM_EARTH + 0.3, 0);
	float len = AtmTop(o, rd);
	float odR = 0, odM = 0, odO = 0;
	float3 sumR = 0, sumM = 0, sumMs = 0;
	// RenderSettings::skyModel 1 (Physical): ozone, the earth's shadow, the samples denser near
	// the eye, the multiple scattering and the exposure; 0 (Normal) as before: evenly spaced, none
	const bool physical = air.physical;
	[loop] for (int i = 0; i < 8; i++) {
		// the samples denser near the eye (squared spacing): the low, dense air along the
		// horizon's long path, where the sunset's colours come from
		float u0 = i / 8.0, u1 = (i + 1) / 8.0;
		if (!physical) {
			u0 = sqrt(u0);
			u1 = sqrt(u1);
		}
		float ds = len * (u1 * u1 - u0 * u0);
		float3 p = o + rd * (len * (u0 * u0 + u1 * u1) * 0.5);
		float h = length(p) - ATM_EARTH;
		float dR = exp(-h / 8) * ds, dM = exp(-h * air.invH) * ds, dO = physical ? OzoneDensity(h) * ds : 0;
		odR += dR;
		odM += dM;
		odO += dO;
		// the light scattered more than once, here (also in the earth's shadow): by the height and
		// the sun's height over the horizon here, through the air back to the eye
		if (physical) {
			float2 uv = float2(h / (ATM_TOP - ATM_EARTH), dot(p, sun) / (h + ATM_EARTH) * 0.5 + 0.5);
			if (air.msRows)
				uv = uv.yx; // (the table's own layout: the sun across, the height down)
			float3 psi = atmMultiScatter.SampleLevel(skySampler, uv, 0).rgb;
			sumMs += psi * (ATM_RAYLEIGH * dR + ATM_MIE * air.mie * dM) * exp(-(ATM_RAYLEIGH * odR + air.mieExt * odM + ATM_OZONE * odO));
		}
		// the earth's shadow: no sunlight where the ground stands between the air and the sun
		// (after sunset the shadow rises opposite it, the pink band of the lit air above)
		float b = dot(p, sun), cc = dot(p, p) - ATM_EARTH * ATM_EARTH;
		if (physical && b < 0 && b * b > cc)
			continue;
		float dl = AtmTop(p, sun) / 4, lR = 0, lM = 0, lO = 0;
		[unroll] for (int j = 0; j < 4; j++) {
			float hl = length(p + sun * ((j + 0.5) * dl)) - ATM_EARTH;
			lR += exp(-hl / 8) * dl;
			lM += exp(-hl * air.invH) * dl;
			lO += physical ? OzoneDensity(hl) * dl : 0;
		}
		float3 att = exp(-(ATM_RAYLEIGH * (odR + lR) + air.mieExt * (odM + lM) + ATM_OZONE * (odO + lO)));
		sumR += dR * att;
		sumM += dM * att;
	}
	// (Mie at g 0.76 and its full weight lit a white aureole some 30 degrees across, which the
	// grade and the bloom blew out over a quarter of the sky, the play test of 2026-11-08: now a
	// narrower lobe at a third of the weight, the glow close round the sun)
	// (and that lobe at a third still lit the sky white for 10 degrees round a low sun, the
	// eye's adaptation raising it 4 to 5 times at sunrise: a white ball as bright as the disc,
	// which vanished in it, the user's play test 18 of 17.9, 2026-12-09/10, "the glow around the
	// sun is much too strong", "Should this bright spot above the sun be there?". Now a weak wide
	// lobe and a narrow one (g 0.97), the glow within a few degrees of the disc, and the
	// adaptation not raising it more than 1.2 times: the disc the brightest, the low sky's
	// orange kept)
	float mu = dot(rd, sun);
	float pR = 0.0596831 * (1 + mu * mu);
	float pM = hazeGlow ? 0.35 * 0.1193662 * ((1 - 0.83 * 0.83) * (1 + mu * mu)) / ((2 + 0.83 * 0.83) * pow(1 + 0.83 * 0.83 - 2 * 0.83 * mu, 1.5))
		: 0.1193662 * (1 + mu * mu) * (0.045 * (1 - 0.83 * 0.83) / ((2 + 0.83 * 0.83) * pow(1 + 0.83 * 0.83 - 2 * 0.83 * mu, 1.5))
		+ 0.011 * (1 - 0.97 * 0.97) / ((2 + 0.97 * 0.97) * pow(1 + 0.97 * 0.97 - 2 * 0.97 * mu, 1.5)));
	float3 cR = 20 * sumR * ATM_RAYLEIGH * pR, cM = 20 * sumM * ATM_MIE * air.mie * pM;
	float3 c = cR + cM;
	// (the Physical model: the light scattered more than once, isotropic, and the eye's
	// adaptation; they replace the hand-tuned twilight blue and dawn glow of 2026-11-09, which
	// stood dark navy at sunset)
	if (physical) {
		const float exposure = AtmExposure(sun.y);
		c = (cR + 20 * sumMs) * exposure + cM * (hazeGlow ? exposure : min(exposure, 1.2));
	}
	float3 trans = exp(-(ATM_RAYLEIGH * odR + air.mieExt * odM + ATM_OZONE * odO));
	// (the moon illusion: the disc up to half as wide again near the horizon, as the eye sees it)
	const float ill = lerp(2.25, 1, smoothstep(0, 0.3, sun.y));
	if (disc)
		c += trans * 45 * smoothstep(1 - 1.5e-4 * ill, 1 - 4e-5 * ill, mu); // (the disc half again as bright: play test 18)
	// by day a blinding core round the disc and a strong glow a few degrees out (the bloom spreads
	// it): the sun had been a plain white disc no brighter than the lit cloud tops at noon, "midday
	// the sun is the brightest thing there is" (the user's play test 18 of 17.9, 2026-12-11); none
	// with the sun low (dawn and dusk as approved)
	const float day = disc ? smoothstep(0.17, 0.45, sun.y) : 0;
	if (day > 0)
		c += trans * day * (pow(saturate(mu), 6000) * 6 + pow(saturate(mu), 600) * 0.9 + pow(saturate(mu), 80) * 0.12);
	c = SkyToneLook(c * 1.2, sun.y, look);
	// (the sun on the horizon and just under it: the low sky orange, not the olive-yellow the few
	// wavelengths and samples here make of it, gold only close round the sun; the haze, the far
	// clouds and the water take it from here too. The user's sunset of 2026-12-22)
	const float dusk = physical ? smoothstep(0.13, 0.03, sun.y) * smoothstep(-0.13, -0.06, sun.y) : 0;
	if (dusk > 0) {
		const float yellow = saturate((min(c.r, c.g) - c.b) / max(max(c.r, c.g), 1e-4) * 1.7);
		c.g *= lerp(1, (hazeGlow ? 0.72 : lerp(0.68, 0.88, smoothstep(0.97, 0.998, mu))), yellow * dusk);
		c.r *= lerp(1, 1.1, yellow * dusk);
		c.g = lerp(c.g, min(c.g, 0.52 * (c.r + c.b)), 0.5 * dusk * (1 - yellow)); // (and the green band over it fainter)
	}
	return c;
}
float3 PhysicalSky(float3 rd, float3 sun)
{
	return PhysicalSkyAt(rd, sun, SkyAtm(), true, true, false);
}

// The sample pass (DiligentSkyRenderer: SkySamples): the physical sky in the directions the CPU
// needs for the sky light, the haze's tint along the horizon, the reflected sky and the sun's light
// through the air, one pixel each, read back a few frames later. They had been worked out by a copy
// of PhysicalSky in C++ (PhysicalSkyCpu), which had drifted apart from this one (its glow round
// the sun a wider, older lobe; the sunrise's half hue-kept curve of play test 18, L6, in one copy
// only): one sky now. SampleDir.w: 0 the sky lit by SampleSunA (the ground's sun) as without the
// HDR look (the sky light), 1 by SampleSunB (the true sun) with the HDR look as the drawn sky has
// it (SampleSunB.w), 2 the light through the air towards SampleDir (SunTransmittanceAt).
cbuffer SkySampleBuffer
{
	float4 SampleDir[128];
	float4 SampleSunA; // w: the physical model (1)
	float4 SampleSunB; // w: the HDR look (1)
	float4 SampleAir;  // the aerosol's Mie against the model's, 1 / its scale height (km)
	float4 SampleAirExt;
};

// the sun's light through the air from the eye towards d, per unit (16 steps, the samples denser
// near the eye; ozone by the model: the Physical model's or the Normal's weaker red band)
float3 SunTransmittanceAt(float3 d, AtmParams air)
{
	d = normalize(float3(d.x, max(d.y, 0.0), d.z));
	const float3 o = float3(0, ATM_EARTH + 0.3, 0);
	const float len = AtmTop(o, d);
	float odR = 0, odM = 0, odO = 0;
	[loop] for (int i = 0; i < 16; i++) {
		const float u0 = i / 16.0, u1 = (i + 1) / 16.0;
		const float ds = len * (u1 * u1 - u0 * u0);
		const float h = length(o + d * (len * (u0 * u0 + u1 * u1) * 0.5)) - ATM_EARTH;
		odR += exp(-h / 8) * ds;
		odM += exp(-h * air.invH) * ds;
		odO += OzoneDensity(h) * ds;
	}
	const float3 ozone = air.physical ? ATM_OZONE : float3(0.65e-3, 1.881e-3, 0.085e-3);
	return exp(-(ATM_RAYLEIGH * odR + air.mieExt * odM + ozone * odO));
}

float4 VS_SkySamples(uint id : SV_VertexID) : SV_Position
{
	const float2 p = float2((id << 1) & 2, id & 2) * 2 - 1;
	return float4(p, 0, 1);
}

float4 PS_SkySamples(float4 pos : SV_Position) : SV_Target
{
	const float4 s = SampleDir[min((int)pos.x, 127)];
	AtmParams air;
	air.physical = SampleSunA.w != 0;
	air.msRows = true; // (as the CPU's copy read it: the approved haze and sky light)
	air.mie = SampleAir.x;
	air.invH = SampleAir.y;
	air.mieExt = ATM_MIE * SampleAir.x * SampleAirExt.rgb;
	if (s.w > 1.5)
		return float4(SunTransmittanceAt(s.xyz, air), 1);
	if (s.w > 0.5)
		return float4(PhysicalSkyAt(s.xyz, SampleSunB.xyz, air, false, SampleSunB.w != 0, true), 1);
	return float4(PhysicalSkyAt(s.xyz, SampleSunA.xyz, air, false, false, true), 1);
}

// The sun the physical sky is lit by: the true sun (SkySun, with the clock). The ground's
// light (CloudSun) is held at least 3 degrees up (SunState::direction, for the terrain's
// shading), and the sky lit by it had its glow 3 degrees over the sun's disc (drawn at the true
// sun) at sunrise, the low air under it in the earth's shadow: a bright patch above the sun
// (the user's play test 18 of 17.9, 2026-12-09, 07:29 in spring: "Should this bright spot
// above the sun be there?")
float3 SkyLitBy()
{
	if (dot(SkySun.xyz, SkySun.xyz) > 0.5)
		return normalize(SkySun.xyz);
	return dot(CloudSun.xyz, CloudSun.xyz) > 0.01 ? normalize(CloudSun.xyz) : float3(0.5, 0.8, 0.3);
}

// The night sky, added over the graded sky as much as the clouds let it through: the
// moon's disc (its seas from the cloud noise, its limb darker) and the glow around it, and the
// stars, a few thousand over the sky, turning about the pole with the clock, the faint ones
// most numerous. Brightness on the screen (after the grade); px: a pixel's angle (radians).
float3 NightSky(float3 rd, float px)
{
	float3 c = 0;
	// the moon: 1.5 degrees across (three times the real one's, as games draw it)
	float mu = dot(rd, SkyMoon.xyz);
	float ang = acos(clamp(mu, -1, 1));
	// (the moon illusion: up to half as wide again near the horizon)
	float radius = max(0.0130 * lerp(1.5, 1, smoothstep(0, 0.3, SkyMoon.y)), px * 2.5);
	float disc = 0; // how much the disc covers (the stars behind it hidden)
	if (SkyMoon.w > 0) {
		const float3 moonCol = float3(0.93, 0.95, 1.0);
		const float lit = SkyStarX.w;
		// the glow: a bright aureole close by, a broad faint halo, as bright as its lit part
		c = moonCol * (0.22 * exp(-max(ang - radius, 0) / 0.02) + 0.05 * exp(-ang / 0.25)) * lit;
		if (ang < radius * 1.5) {
			// the disc's own frame: its seas, a fixed pattern of the noise
			float3 mx = normalize(cross(SkyMoon.xyz, float3(0.001, 1, 0)));
			float3 my = cross(mx, SkyMoon.xyz);
			float2 q = float2(dot(rd, mx), dot(rd, my)) / radius; // -1..1 over the disc
			float r = length(q);
			float seas = cloudNoise.SampleLevel(cloudNoiseSampler, q * 0.2 + float2(0.37, 0.61), 0).r;
			float albedo = lerp(1.0, 0.72, smoothstep(0.45, 0.65, seas));
			float limb = sqrt(saturate(1 - r * r)) * 0.3 + 0.7;
			float edge = saturate((1 - r) * radius / max(px, 1e-5) + 0.5); // antialiased
			// the phase: the ball's side towards the sun lit (the sun's direction from the moon as
			// from here), a soft terminator; the dark side faintly in the earth's light, most
			// in a thin crescent (the earth near full as seen from it)
			float3 n = mx * q.x + my * q.y - SkyMoon.xyz * sqrt(saturate(1 - r * r));
			float sunSide = smoothstep(-0.04, 0.10, dot(n, SkySun.xyz));
			float earthshine = 0.035 * (1 - lit) * (1 - lit);
			// The dark side as the sky around it: the moonlit air in front of the disc (its glow,
			// c) stays over it, the sky behind (outc) shows through, the earthshine a touch over
			// that; the lit side as before (the play test of 2026-11-10: the dark side stood black
			// against the glow around it)
			const float3 litSide = moonCol * (albedo * limb * 1.02) * sunSide;
			c = lerp(c, max(c + moonCol * earthshine * albedo, litSide), edge);
			disc = edge;
		}
		c *= SkyMoon.w;
	}
	// the stars: a point in some cells of a 3D grid through the sphere, a pixel or two across,
	// fainter towards the horizon (the air) and in the moon's glow
	float3 sd = float3(dot(rd, SkyStarX.xyz), dot(rd, SkyStarY.xyz), dot(rd, SkyStarZ.xyz));
	const float GRID = 110;
	float3 g = sd * GRID;
	float3 cell = floor(g);
	float3 f = frac(g) - 0.5;
	float3 side = abs(f.x) > abs(f.y) ? (abs(f.x) > abs(f.z) ? float3(sign(f.x), 0, 0) : float3(0, 0, sign(f.z)))
		: (abs(f.y) > abs(f.z) ? float3(0, sign(f.y), 0) : float3(0, 0, sign(f.z)));
	float stars = 0;
	[unroll] for (int k = 0; k < 2; k++) { // the cell and its neighbour across its nearest face
		float3 cc = cell + side * k;
		float3 h = Hash33(cc);
		float3 h2 = Hash33(cc + 17.3);
		if (h2.x < 0.085) {
			float3 sp = normalize((cc + 0.2 + 0.6 * h) / GRID);
			float3 dv = sd - sp;
			float d2 = dot(dv, dv);
			float mag = pow(h2.y, 5); // most faint, a few bright
			float size = px * (0.75 + 0.6 * mag);
			float tw = 0.75 + 0.25 * sin(CloudScale.w * 3 + h2.z * 60); // a little twinkle
			stars += exp(-d2 / (size * size)) * (0.16 + 1.25 * mag) * tw;
		}
	}
	c += float3(0.86, 0.9, 1.0) * stars * saturate(rd.y * 5) * saturate(1 - SkyMoon.w * SkyStarX.w * 0.7 * exp(-ang / 0.3)) * (1 - disc * SkyMoon.w);
	return c * SkySun.w;
}

// The air's own colour at night, before the grade (dark blue, lighter towards the horizon and
// around the moon: its light scattered)
float3 NightAir(float3 rd)
{
	float mu = dot(rd, SkyMoon.xyz);
	float h = saturate(rd.y);
	float3 c = lerp(float3(0.070, 0.095, 0.17), float3(0.028, 0.045, 0.105), sqrt(h));
	c += float3(0.06, 0.08, 0.12) * SkyMoon.w * SkyStarX.w * (0.35 + 0.65 * saturate(mu) * saturate(mu)) * (0.6 + 0.4 * (1 - h));
	return c;
}

// The scene's fog on the ground beyond at t along rd (as the terrain's FogAmount)
float GroundFog(float3 rd, float t)
{
	return FogAmount(FogCamera.xyz + rd * min(t, 1e7), min(t, 1e7)); // (AirFog.h: the scene's own)
}

float4 PS(VS_OUTPUT input) : SV_Target
{
	float3 d = CamForward.xyz + input.Ndc.x * CamForward.w * CamRight.xyz + input.Ndc.y * CamRight.w * CamUp.xyz;
	float a = dot(d, SkyFront.xyz), b = dot(d, SkyRight.xyz), c = d.y;
	float horizontal = sqrt(a * a + b * b);
	float3 rd = normalize(d);
	// The original's five-face sky always fades into the fog colour at the horizon and below,
	// where it has no texture. Only a full six-face sky may drop the fade, when the fog is off
	// (fog start beyond any distance).
	bool sixFaces = SkyFlags.x != 0;
	float fog = (sixFaces && FogStartDist > 1e8) ? 0 : (c < 0 ? 1 : SkyFog(c / max(horizontal, 1e-6)));
	float3 tint = LocalFogTint(FogTintDir(rd), rd * 1e5);
	float3 colour = tint;
	// Extend map's ground beyond its last ring, under the horizon (only where nothing else is
	// drawn): to the true horizon at eye level, under the scene's fog there
	const bool ground = c < 0 && FarGround.w != 0;
	if (ground) {
		float t = FogCamera.y > FarGround.x ? (FogCamera.y - FarGround.x) / max(-rd.y, 1e-6) : 1e9;
		float gf = GroundFog(rd, t);
		tint = LocalFogTint(FogTintDir(rd), rd * min(t, 1e5));
		colour = lerp(FarGroundColour(rd, t), tint, gf) + sFarGroundGlint * gf * 0.75;
	}
	float night = SkySun.w;
	float overcast = 0; // how much the weather's clouds over the sky box hide (the stars, the moon)
	float3 highAdded = 0; // what the high clouds changed of the sky (hidden behind the cumulus below)
	if (fog < 1) {
		float3 tex;
		if (SkyFlags.y != 0) { // the volumetric clouds: the physical sky
			// lit by the sun itself (with the clock: below the horizon at night, the twilight
			// after it; not by the moon, the night's light), the night's air under it
			float3 sun = SkyLitBy();
			tex = sun.y > -0.25 ? PhysicalSky(rd, sun) : 0;

			tex = max(tex, NightAir(rd) * night);
			float3 bare = tex;
			tex = HighClouds(FogCamera.xyz, rd, tex);
			highAdded = (tex - bare) * (1 - fog);
		}
		else {
			if (c >= max(abs(a), abs(b)))
				tex = skyTop.SampleLevel(skySampler, float2(0.5 + 0.5 * b / c, 0.5 + 0.5 * a / c), 0).rgb;
			else if (-c >= max(abs(a), abs(b)))
				tex = skyBottom.SampleLevel(skySampler, float2(0.5 - 0.5 * b / c, 0.5 + 0.5 * a / c), 0).rgb;
			else if (abs(a) >= abs(b)) {
				if (a > 0) tex = skyFront.SampleLevel(skySampler, float2(0.5 + 0.5 * b / a, 0.5 - 0.5 * c / a), 0).rgb;
				else       tex = skyBack.SampleLevel(skySampler, float2(0.5 + 0.5 * b / a, 0.5 + 0.5 * c / a), 0).rgb;
			}
			else {
				if (b > 0) tex = skyRight.SampleLevel(skySampler, float2(0.5 - 0.5 * a / b, 0.5 - 0.5 * c / b), 0).rgb;
				else       tex = skyLeft.SampleLevel(skySampler, float2(0.5 - 0.5 * a / b, 0.5 + 0.5 * c / b), 0).rgb;
			}
			// the painted day sky gives way to the night's air
			tex = lerp(tex, NightAir(rd), night * 0.9);
			// the weather's clouds over the sky box (no volumetric ones): a grey deck with the
			// ground shadows' cover (CloudCover at the layer's middle), its thicker parts darker,
			// even towards the horizon
			if (SkyOvercast.w > 0 && c > 0) {
				float t = (CloudShape.z + CloudShape.w * 0.5 - FogCamera.y) / max(rd.y, 0.02);
				float2 xz = FogCamera.xz + rd.xz * t;
				CloudAt(xz);
				float lod = log2(max(t * 0.0012 / max(rd.y, 0.05) * 256 * CloudScale.x, 1));
				float cc = lerp(0.65, CloudCover(xz, lod), exp(-t / 7000));
				// how much: by the weather's cover there (a storm's as an overcast); broken
				// clouds in patches, an overcast all over with its relief
				float amount = saturate((max(cShape.x, cWeather.y * 0.85) - 0.3) / 0.45) * 0.96;
				float k = SkyOvercast.w * amount * lerp(smoothstep(0.25, 0.75, cc), lerp(0.75, 1.0, cc), amount);
				float3 deck = SkyOvercast.rgb * lerp(1.12, 0.78, cc) * lerp(1.0, 1.15, saturate(1 - rd.y * 3));
				deck = lerp(deck, FogTintDir(rd), saturate(1 - rd.y * 5) * 0.7); // into the haze at the horizon
				tex = Unlin(lerp(Lin(tex), Lin(deck), k)); // (linear lighting: laid over in linear light)
				overcast = k;
			}
		}
		colour = lerp(tex, tint, fog);
	}
	// the dynamic clouds' layer (RenderSettings::dynamicClouds 3) in front of the sky box,
	// marched at a quarter, half or the full size (PS_Clouds)
	float visible = 1 - overcast; // of the stars and the moon
	if (SkyFlags.y != 0 && c > 0) {
		float2 uv = float2(input.Ndc.x * 0.5 + 0.5, 0.5 - input.Ndc.y * 0.5);
		float cw, ch;
		tClouds.GetDimensions(cw, ch);
		float2 at0, at1, w1;
		if (SkyFlags.w >= 2) { // a small blur over the march's jitter
			// (none with the reuse between frames: PS_CloudsJoin has averaged it)
			const float2 o = CloudWasAt.w != 0 ? 0 : 0.5 / float2(cw, ch);
			at0 = uv - o; at1 = uv + o; w1 = 0.5;
		}
		else {
			// the quarter and half sizes drawn large through a cubic B-spline, by four bilinear samples
			// (GPU Gems 2, chapter 20): the plain blur of as many samples showed the small picture's
			// pixels as a grid in the small far clouds
			const float2 st = uv * float2(cw, ch) - 0.5;
			const float2 f = frac(st), f2 = f * f, f3 = f2 * f;
			const float2 b1 = (4 - 6 * f2 + 3 * f3) / 6, b3 = f3 / 6;
			const float2 g0 = (1 - f) * (1 - f) * (1 - f) / 6 + b1;
			w1 = 1 - g0;
			at0 = (st - f - 0.5 + b1 / g0) / float2(cw, ch);
			at1 = (st - f + 1.5 + b3 / w1) / float2(cw, ch);
		}
		float4 cl = lerp(lerp(tClouds.SampleLevel(skySampler, at0, 0), tClouds.SampleLevel(skySampler, float2(at1.x, at0.y), 0), w1.x),
			lerp(tClouds.SampleLevel(skySampler, float2(at0.x, at1.y), 0), tClouds.SampleLevel(skySampler, at1, 0), w1.x), w1.y);
		// the high clouds far behind a cumulus: hidden wherever it has some substance (its
		// transmittance alone let them show through its thin parts, the play test of 2026-11-07)
		colour -= highAdded * (1 - cl.a * cl.a * cl.a);
		// (the clouds never green; the clear sky's own yellow-to-blue blend left as it is: kept off
		// it, the guard painted a violet band between the yellow and the blue, the user's play test 18)
		// (linear lighting: tClouds in linear light, laid over the sky's in linear light)
		colour = Unlin(Lin(colour) * cl.a + NoGreen(cl.rgb));
		visible = cl.a;
	}
	// a lightning flash in the rain and the haze under its cloud: a wide soft light around where it
	// is, less far off (the air below the lit cloud had stayed black at night)
	if (CloudFlash.w > 0 && c > 0) {
		const float3 there = CloudFlash.xyz - float3(0, 70, 0) - FogCamera.xyz;
		const float away = length(there);
		const float aside = 1 - dot(rd, there / max(away, 1));
		colour += float3(0.50, 0.62, 1.0) * (CloudFlash.w * exp(-away / 2200) * (0.22 * exp(-aside * 9) + 0.10 * exp(-aside * 1.5)) * smoothstep(0, 0.10, rd.y)); // (none on the horizon: the sea and the land there are without it)
	}
	// at night the low sky goes into the fog's colour over its lowest 17 degrees or so, the stars
	// with it (the haze near the horizon): the map edge's fog is that colour, and the mountains
	// past it stood dark against the stars (the play test of 2026-11-07)
	// (the Physical sky model: only once the sun is 2 degrees under the horizon, all of it from
	// 8, in the haze's colours along the horizon: with the night's darkness from the clock, 0.6
	// with the sun on the horizon, the sunset stood behind a dark wall, the play test of 2026-11-09)
	const float lowNight = SkyRight.w != 0 ? night * saturate((-SkySun.y - 0.035) / 0.1) : night;
	float lowHaze = ground ? 0 : lowNight * (1 - smoothstep(0.0, 0.3, rd.y));
	colour = lerp(colour, SkyRight.w != 0 ? tint : FogColor.rgb, lowHaze);
	float3 outc = GradeColour(colour);
	// the moon and the stars over the graded sky (the night's grade would dim them to grey)
	if (night > 0 && c > 0 && fog < 1)
	{
		// (the Physical model: in the twilight the stars come out away from the sun first)
		float starSide = 1;
		if (SkyRight.w != 0 && dot(rd.xz, rd.xz) > 1e-8 && dot(SkySun.xz, SkySun.xz) > 1e-8)
			starSide = lerp(saturate(0.5 - 0.5 * dot(normalize(rd.xz), normalize(SkySun.xz))), 1, night * night);
		outc += NightSky(rd, CamRight.w * 2 / max(CamUp.w, 1)) * visible * (1 - fog) * (1 - lowHaze) * starSide;
	}
	return float4(outc + Dither(input.Pos.xy), 1);
}

// The sunlight under the clouds (cloudShadowMap, read by CloudShadow; DiligentClouds.cpp). From Cloud
// quality High the sun's ray goes through the same clouds as the sky draws (CloudDensity without the
// finest detail), so a cloud's shadow has its shape and a storm tower its own; before, and on Low and
// Medium, by the 2D cover alone. An overcast shades evenly, by its cover, as ever.
float2 CloudShadowTexel(float2 pos, float size, float2 centre)
{
	const float2 uv = pos / 1024; // (CLOUD_MAP_SIZE)
	// (the place nearest the centre among those that share this texel)
	const float2 xz = centre + (frac(uv - centre / size + 0.5) - 0.5) * size + CloudDrift();
	float light = CloudCoverLight(xz);
	const float broken = CloudsBroken();
	const float even = saturate((cShape.x - 0.55) / 0.25);
	const bool towers = CloudStorm.x > 0;
	[branch] if (CloudMap.w > 0 && cShape.x > 0.002 && (even < 1 || towers)) {
		const float middle = CloudShape.z + CloudShape.w * 0.35;
		// (the storm's own layer over the weather's: its towers stand in it)
		const float base = towers ? min(cShape.z, CloudStorm.z) : cShape.z;
		const float top = towers ? max(cShape.z + cShape.w, CloudStorm.z + CloudStorm.w * StormStage().x) : cShape.z + cShape.w;
		const int steps = towers ? 14 : 6;
		const float dy = (top - base) / steps;
		const float2 slope = CloudSun.xz / max(CloudSun.y, 0.2);
		const float ds = dy * sqrt(1 + dot(slope, slope));
		const float footprint = max(size / 1024, 8), lod = log2(1 + footprint * 256 * CloudScale.y);
		const float share = cShadow, storm = cWeather.y;
		if (SkyStarY.w >= 1)
			cRegion = DensityRegions(xz, footprint);
		cLight = true;
		float od = 0;
		[loop] for (int i = 0; i < steps && od < 120; i++) {
			const float y = base + (i + 0.5) * dy;
			const float3 p = float3(xz.x + slope.x * (y - middle), y, xz.y + slope.y * (y - middle));
			CloudAt(p.xz);
			if (SkyStarY.w >= 2)
				cWarp = CloudWarp(p.xz, saturate((p.y - cShape.z) / cShape.w), lod);
			od += CloudDensity(p, lod, footprint, false) * ds;
		}
		cLight = false;
		// (a third of the clouds' own extinction: their light is scattered forward many times, a thin
		// cloud's shade is soft)
		const float through = 1 - share * (1 - exp(-0.015 * od));
		light = lerp(lerp(through, light, even), min(light, through), saturate(storm * 2));
	}
	return float2(light, broken);
}

struct CloudShadowOut
{
	float2 Near : SV_Target0;
	float2 Far : SV_Target1;
};
CloudShadowOut PS_CloudShadowMap(VS_OUTPUT input)
{
	CloudShadowOut o;
	o.Near = CloudShadowTexel(input.Pos.xy, CLOUD_MAP_NEAR, CloudMap.xy);
	o.Far = CloudShadowTexel(input.Pos.xy, CLOUD_MAP_FAR, CloudMap.xy);
	return o;
}

// (at: the pixel's middle in the clouds' picture, ndc: the view there)
float4 CloudsAlong(float2 at_, float2 ndc)
{
	cAway = -1;
	// what the scene will cover needs no clouds: a hill, a wood, a building before this pixel and
	// its neighbours (the composite blurs over them). Without a depth a small white texture stands
	// in for it (a Load beyond it gives 0: covered)
	uint beforeW, beforeH;
	tBefore.GetDimensions(beforeW, beforeH);
	if (beforeW > 16) {
		const uint per = SkyFlags.w >= 2 ? 1 : SkyFlags.w >= 1 ? 2 : 4; // the scene's pixels to one here, each way
		float before = 0;
		if (per == 1) {
			[unroll] for (int y = -1; y <= 1; y++)
				[unroll] for (int x = -1; x <= 1; x++)
					before = max(before, tBefore.Load(int3(at_ + float2(x, y), 0)));
		}
		else {
			// (Low and Medium: drawn large through a cubic B-spline, PS: this pixel shows up to two of
			// its own size away. All the scene's pixels there, four at a time, its own first: the open
			// sky is found at once, and only what is covered looks at them all)
			const float2 size = float2(beforeW, beforeH);
			const float2 scale = size / float2((beforeW + per - 1) / per, (beforeH + per - 1) / per);
			const float2 at = floor(at_);
			const float4 own = tBefore.Gather(skySampler, (floor((at + 0.5) * scale) + 1) / size);
			before = max(max(own.x, own.y), max(own.z, own.w));
			const int2 from = (int2)floor((at - 2) * scale), to = (int2)ceil((at + 3) * scale);
			[loop] for (int v = from.y; v < to.y && before < 1; v += 2)
				[loop] for (int u = from.x; u < to.x && before < 1; u += 2) {
					const float4 g = tBefore.Gather(skySampler, (float2(u, v) + 1) / size);
					before = max(before, max(max(g.x, g.y), max(g.z, g.w)));
				}
		}
		if (before < 1)
			return float4(0, 0, 0, 1);
	}
	float3 d = CamForward.xyz + ndc.x * CamForward.w * CamRight.xyz + ndc.y * CamRight.w * CamUp.xyz;
	float3 rd = normalize(d);
	// the sky behind the clouds (their colour away from the sun at dawn and dusk; the Physical
	// model only, the sun near the horizon: 8 x 4 steps of air once per pixel)
	float3 skyThere = 0;
	float3 sun = SkyLitBy();
	if (SkyRight.w != 0 && sun.y < 0.55 && sun.y > -0.1 && rd.y > 0.002 && dot(rd, sun) < 0.3) // (where MarchClouds' away is)
		skyThere = PhysicalSky(rd, sun);
	// (linear lighting: into tClouds in linear light, laid over the sky there, PS)
	// (the jitter by the marched pixels' own numbers: by every second of the screen's, its noise turned
	// into stripes in the dark clouds while the camera turned)
	float4 c = LinPremul(MarchClouds(FogCamera.xyz, rd, CloudWasAt.w != 0 ? floor(at_ / 2) + 0.5 : at_, skyThere));
	// (the rims added as in the display values over a sky and cloud of about 0.3 there: what they add
	// there in linear light, bounded and none without them)
	c.rgb += Lin(cRim + 0.3) - Lin(0.3.xxx);
	return c;
}

// Clouds from above: the clouds below the horizon, laid over the finished land (DiligentSkyRenderer::
// drawOver, after the terrain and before the particles; the blend keeps the land by the clouds'
// transmittance). Only run while the camera is above the clouds' base with the setting on. At the
// scene's own size: a shot's or a cinematic's cost, not the game's.
float4 PS_CloudsOver(VS_OUTPUT input) : SV_Target
{
	float3 d = CamForward.xyz + input.Ndc.x * CamForward.w * CamRight.xyz + input.Ndc.y * CamRight.w * CamUp.xyz;
	float3 rd = normalize(d);
	// as far as the land is off (the depth pre-pass's, where there is one of the scene's size: a
	// hill reaching into the clouds stands before them); else to the layer's base
	cMaxT = 1e9;
	uint beforeW, beforeH;
	tBefore.GetDimensions(beforeW, beforeH);
	if (beforeW > 16) {
		const float depth = tBefore.Load(int3(input.Pos.xy, 0));
		if (depth < 1)
			cMaxT = CloudView.y / (depth - CloudView.x) * length(d); // (d: 1 along the view)
	}
	cOver = true;
	float4 c = MarchClouds(FogCamera.xyz, rd, input.Pos.xy, 0);
	cOver = false;
	const float cover = 1 - c.a;
	if (cover <= 1e-4)
		discard;
	// (the land's picture holds graded display values: the clouds' colour graded as the sky's, laid
	// over by their cover)
	return float4(GradeColour(NoGreen(c.rgb + cRim) / cover) * cover, c.a);
}

float4 PS_Clouds(VS_OUTPUT input) : SV_Target
{
	return CloudsAlong(input.Pos.xy, input.Ndc);
}

// Reuse between frames (RenderSettings::cloudReuse, High and Ultra): one pixel of each 2 x 2 marched
// a frame, another one each time (CloudReuse.zw), in full; PS_CloudsJoin has the others from the
// frames before
struct CloudsOut
{
	float4 Colour : SV_Target0;
	float Away : SV_Target1;
};
CloudsOut PS_CloudsQuarter(VS_OUTPUT input)
{
	const float2 at = min(floor(input.Pos.xy) * 2 + CloudReuse.zw, CloudReuse.xy - 1) + 0.5;
	const float2 uv = at / CloudReuse.xy;
	CloudsOut o;
	o.Colour = CloudsAlong(at, float2(uv.x * 2 - 1, 1 - uv.y * 2));
	o.Away = cAway;
	return o;
}

// The whole picture: the last one looked up where each pixel's cloud was then (the camera's move and
// turn by the cloud's distance, the clouds' drift), held within the colours marched around it now
// (what changed since, a flash, a cloud's new edge, doesn't trail), and this frame's quarter over it.
// Where there is nothing to look up (from beyond the last picture's border, or from behind a hill) the
// marched pixels around. There always is one: a pixel counts as covered only with all its neighbours
// (CloudsAlong), and every 3 x 3 pixels hold one of each kind
CloudsOut PS_CloudsJoin(VS_OUTPUT input)
{
	const int2 at = int2(input.Pos.xy), size = int2(CloudReuse.xy);
	CloudsOut o;
	o.Colour = float4(0, 0, 0, 1);
	o.Away = -1;
	uint beforeW, beforeH;
	tBefore.GetDimensions(beforeW, beforeH);
	if (beforeW > 16) {
		float before = 0;
		[unroll] for (int y = -1; y <= 1; y++)
			[unroll] for (int x = -1; x <= 1; x++)
				before = max(before, tBefore.Load(int3(at + int2(x, y), 0)));
		if (before < 1)
			return o;
	}
	const int2 q = at / 2, last = (size + 1) / 2 - 1, turn = int2(CloudReuse.zw);
	float4 low = 1e6, high = -1e6, sum = 0;
	float weight = 0, away = 1e6, count = 0;
	float4 near = 0;
	{
		[unroll] for (int y = -1; y <= 1; y++)
			[unroll] for (int x = -1; x <= 1; x++) {
				const int2 k = clamp(q + int2(x, y), 0, last);
				const float far = tQuarterDist.Load(int3(k, 0));
				if (far >= 0) {
					const float4 v = tQuarter.Load(int3(k, 0));
					const float2 off = float2(min(k * 2 + turn, size - 1) - at);
					const float w = exp(-0.6 * dot(off, off)) + 1e-5;
					const float2 tent = 3.05 - abs(off); // (none at the 3 x 3's border: no steps of two pixels)
					sum += v * (tent.x * tent.y);
					count += tent.x * tent.y;
					weight += w;
					near += v * w;
					low = min(low, v);
					high = max(high, v);
					away = min(away, far);
				}
			}
	}
	if (weight <= 0)
		return o;
	// (new in the picture, from beyond its border or from behind a hill: the mean of the marched pixels
	// around, over which their jitter evens out; the nearest alone brought stripes in, which lasted)
	const float4 wide = sum / count;
	float4 colour = lerp(near / weight, wide, CloudWasUp.w != 0 ? 1 : 0.5);
	float moving = 1;
	o.Away = away;
	const float ownAway = tQuarterDist.Load(int3(q, 0));
	const bool fresh = all(min(q * 2 + turn, size - 1) == at) && ownAway >= 0;
	const float4 own = tQuarter.Load(int3(q, 0));
	if (fresh)
		o.Away = ownAway;
	bool had = false;
	if (CloudWasUp.w != 0) {
		const float2 uv = input.Pos.xy / CloudReuse.xy;
		const float2 ndc = float2(uv.x * 2 - 1, 1 - uv.y * 2);
		const float3 rd = normalize(CamForward.xyz + ndc.x * CamForward.w * CamRight.xyz + ndc.y * CamRight.w * CamUp.xyz);
		// (the camera within a cloud: at no distance there was no direction left to look it up in)
		const float3 from = FogCamera.xyz + rd * max(o.Away, 5) - CloudWasAt.xyz;
		const float ahead = dot(from, CloudWasForward.xyz);
		const float2 was = float2(dot(from, CloudWasRight.xyz) / CloudWasForward.w, dot(from, CloudWasUp.xyz) / CloudWasRight.w) / max(ahead, 1e-3);
		const float2 st = float2(was.x * 0.5 + 0.5, 0.5 - was.y * 0.5) * CloudReuse.xy; // (in pixels)
		if (ahead > 0 && all(st >= 0) && all(st <= CloudReuse.xy)) {
			const float2 base = floor(st - 0.5), f = st - 0.5 - base;
			float4 before = 0;
			float seen = 0, all4 = 1;
			[unroll] for (int y = 0; y <= 1; y++)
				[unroll] for (int x = 0; x <= 1; x++) {
					const int3 k = int3(clamp(int2(base) + int2(x, y), 0, size - 1), 0);
					const float there = tWasDist.Load(k) >= 0 ? 1 : 0;
					const float w = (x ? f.x : 1 - f.x) * (y ? f.y : 1 - f.y) * there;
					before += tWas.Load(k) * w;
					seen += w;
					all4 *= there;
				}
			if (seen > 0.1) {
				had = true;
				before /= seen;
				// (in the open sky through a Catmull-Rom filter, by five bilinear samples: the plain
				// ones blurred the clouds a little more with every frame they were looked up in)
				if (all4 > 0) {
					const float2 w0 = f * (-0.5 + f * (1 - 0.5 * f)), w1 = 1 + f * f * (-2.5 + 1.5 * f);
					const float2 w2 = f * (0.5 + f * (2 - 1.5 * f)), w3 = f * f * (-0.5 + 0.5 * f), w12 = w1 + w2;
					const float2 a = (base - 0.5) / CloudReuse.xy, b = (base + 0.5 + w2 / w12) / CloudReuse.xy, c = (base + 2.5) / CloudReuse.xy;
					const float4 five = tWas.SampleLevel(skySampler, float2(b.x, a.y), 0) * (w12.x * w0.y) + tWas.SampleLevel(skySampler, float2(a.x, b.y), 0) * (w0.x * w12.y)
						+ tWas.SampleLevel(skySampler, b, 0) * (w12.x * w12.y) + tWas.SampleLevel(skySampler, float2(c.x, b.y), 0) * (w3.x * w12.y)
						+ tWas.SampleLevel(skySampler, float2(b.x, c.y), 0) * (w12.x * w3.y);
					before = five / (w12.x * w0.y + w0.x * w12.y + w12.x * w12.y + w3.x * w12.y + w12.x * w3.y);
				}
				const float4 room = (high - low) * 0.1;
				// (hardly moved, what was there is right: not held then, or a wisp two pixels wide between
				// this frame's marched pixels was cut away. A flash changes the light: held)
				// (1: the picture stands still here, 0: moved 8 pixels and more since the last frame)
				const float steady = CloudWasUp.w > 1 ? 0 : saturate(1 - length(st - input.Pos.xy) / 8);
				// (in a flash mostly what is marched around now: it lights and goes dark within a frame or
				// two, and dark patches of the picture before it stood in the lit cloud)
				colour = lerp(clamp(before, low - room, high + room), CloudWasUp.w > 1 ? near / weight : before, CloudWasUp.w > 1 ? 0.7 : steady);
				moving = 1 - steady;
			}
		}
	}
	// (the marched pixel mixed with what was there: each march has another jitter, their mean is smooth.
	// While the picture moves, half of it the mean around: fewer frames find the same place then)
	if (fresh && had)
		colour = lerp(colour, lerp(own, wide, 0.5 * moving), CloudWasUp.w > 1 ? 0.7 : 0.3);
	o.Colour = float4(max(colour.rgb, 0), saturate(colour.a));
	return o;
}
)---";

// The physical sky's air (the sky shader's ATM_*): the ozone's red at the screen's red with the
// Physical model, at 680 nm (as before 2026-12-08) with the Normal one
static const float ATM_EARTH_KM = 6360, ATM_TOP_KM = 6420, ATM_RAY[3] = { 5.8e-3f, 13.5e-3f, 33.1e-3f }, ATM_MIE_S = 21e-3f;
static const float ATM_OZONE_PHYSICAL[3] = { 1.9e-3f, 1.881e-3f, 0.085e-3f }, ATM_OZONE_NORMAL[3] = { 0.65e-3f, 1.881e-3f, 0.085e-3f };
static float AtmOzone(float h) { return std::max(0.0f, 1 - std::abs(h - 25) / 15); }
// the distance from o (km from the planet's centre) along unit v to the atmosphere's top
static float AtmTopCpu(const Vector3& o, const Vector3& v)
{
	const float b = o.dot(v), c = o.dot(o) - ATM_TOP_KM * ATM_TOP_KM;
	return -b + std::sqrt(std::max(b * b - c, 0.0f));
}

// The Physical sky model's light scattered twice and more (the shader's atmMultiScatter): the
// 32 x 32 table of Hillaire's "A Scalable and Production Ready Sky and Atmosphere Rendering
// Technique" (EGSR 2020, section 5.5), written here from the paper, by the height (0-60 km, at
// the texels' middles) and the sun's cosine to the zenith (-1..1). At each point: the second
// order light from 64 directions over the sphere (the sun's single scattering towards it along
// each, isotropic, and the ground's light, albedo 0.3, where the direction meets it), times
// 1 / (1 - f), f the share of light scattered again (the higher orders as a geometric series).
// The air doesn't change, so once for the run (about 0.1 s, at the first level); rgba, a 0.
static const int ATM_MS_N = 32;
// The air's aerosol for the sky model (EnvironmentView::Air: the haze by the weather, the
// humidity, the season): its Mie scattering against the model's own, 1 / its scale height (km),
// its extinction per channel against its scattering (1.1: as the model had it; dust and smoke
// more, the blue most). The table, the CPU sky and the shader (SkyAir) all take it; s_atmAirGen
// counts its changes (the CPU caches work out again).
static float smoothBand(float a, float b, float x) { const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f); return t * t * (3 - 2 * t); }
struct AtmAir { float mie = 1.0f, invH = 1.0f / 1.2f, ext[3] = { 1.1f, 1.1f, 1.1f }; };
static AtmAir s_atmAir;
static int s_atmAirGen = 0;
static std::vector<float> BuildAtmMultiScatterLut(AtmAir a)
{
	{
		const auto t0 = std::chrono::steady_clock::now();
		const float* OZONE = ATM_OZONE_PHYSICAL;
		// (r, m: the Rayleigh and Mie densities there, for the scattering)
		auto extinction = [&](float h, float e[3], float* r = nullptr, float* m = nullptr) {
			h = std::max(h, 0.0f);
			const float dr = std::exp(-h / 8), dm = std::exp(-h * a.invH), o = AtmOzone(h);
			for (int c = 0; c < 3; c++)
				e[c] = ATM_RAY[c] * dr + ATM_MIE_S * a.mie * a.ext[c] * dm + OZONE[c] * o;
			if (r) *r = dr;
			if (m) *m = dm;
		};
		// the sun's light to the top from a height (rows) at a cosine to the zenith (columns,
		// -1..1), 0 behind the ground
		const int TN = 64;
		std::vector<float> trans(TN * TN * 3);
		for (int i = 0; i < TN; i++)
			for (int j = 0; j < TN; j++) {
				const float h = (ATM_TOP_KM - ATM_EARTH_KM) * i / (TN - 1), mu = -1 + 2.0f * j / (TN - 1);
				const Vector3 p(0, ATM_EARTH_KM + h, 0), s(std::sqrt(std::max(0.0f, 1 - mu * mu)), mu, 0);
				const float b = p.dot(s), cg = p.dot(p) - ATM_EARTH_KM * ATM_EARTH_KM;
				float* t = &trans[(i * TN + j) * 3];
				if (b < 0 && b * b > cg) {
					t[0] = t[1] = t[2] = 0;
					continue;
				}
				const float len = AtmTopCpu(p, s), dl = len / 40;
				float od[3] = {}, e[3];
				for (int k = 0; k < 40; k++) {
					extinction((p + s * ((k + 0.5f) * dl)).len3() - ATM_EARTH_KM, e);
					for (int c = 0; c < 3; c++)
						od[c] += e[c] * dl;
				}
				for (int c = 0; c < 3; c++)
					t[c] = std::exp(-od[c]);
			}
		auto sunAt = [&](float h, float mu, float out[3]) {
			const float x = std::clamp(h / (ATM_TOP_KM - ATM_EARTH_KM), 0.0f, 1.0f) * (TN - 1), y = std::clamp(mu * 0.5f + 0.5f, 0.0f, 1.0f) * (TN - 1);
			const int x0 = std::min((int)x, TN - 2), y0 = std::min((int)y, TN - 2);
			const float fx = x - x0, fy = y - y0;
			for (int c = 0; c < 3; c++) {
				auto at = [&](int i, int j) { return trans[(i * TN + j) * 3 + c]; };
				out[c] = (at(x0, y0) * (1 - fx) + at(x0 + 1, y0) * fx) * (1 - fy) + (at(x0, y0 + 1) * (1 - fx) + at(x0 + 1, y0 + 1) * fx) * fy;
			}
		};
		const int DIRS = 8, STEPS = 20;
		const float ALBEDO = 0.3f, PI_F = 3.14159265f;
		std::vector<float> out(ATM_MS_N * ATM_MS_N * 4, 0.0f);
		for (int i = 0; i < ATM_MS_N; i++) // the height
			for (int j = 0; j < ATM_MS_N; j++) { // the sun
				const float h = (i + 0.5f) / ATM_MS_N * (ATM_TOP_KM - ATM_EARTH_KM), mu = (j + 0.5f) / ATM_MS_N * 2 - 1;
				const Vector3 p(0, ATM_EARTH_KM + h, 0), s(std::sqrt(std::max(0.0f, 1 - mu * mu)), mu, 0);
				float second[3] = {}, again[3] = {};
				// (stratified, uniform over the sphere; the sun in the plane z = 0, so the directions
				// at -ph give the same as at ph: half of them, counted twice)
				for (int d = 0; d < DIRS * DIRS / 2; d++) {
					const float cz = 1 - 2 * ((d / (DIRS / 2)) + 0.5f) / DIRS, ph = 2 * PI_F * ((d % (DIRS / 2)) + 0.5f) / DIRS, sz = std::sqrt(1 - cz * cz);
					const Vector3 w(sz * std::cos(ph), cz, sz * std::sin(ph));
					const float b = p.dot(w), cg = p.dot(p) - ATM_EARTH_KM * ATM_EARTH_KM, disc = b * b - cg;
					const float tg = disc > 0 ? -b - std::sqrt(disc) : -1.0f;
					const bool ground = tg > 0;
					const float len = ground ? tg : AtmTopCpu(p, w), dt = len / STEPS;
					float T[3] = { 1, 1, 1 };
					for (int k = 0; k < STEPS; k++) {
						const Vector3 q = p + w * ((k + 0.5f) * dt);
						const float r = q.len3(), hq = r - ATM_EARTH_KM;
						float e[3], ts[3], sr, sm;
						extinction(hq, e, &sr, &sm);
						sunAt(hq, q.dot(s) / r, ts);
						for (int c = 0; c < 3; c++) {
							const float sc = ATM_RAY[c] * sr + ATM_MIE_S * a.mie * sm;
							const float step = std::exp(-e[c] * dt);
							const float integ = sc * (1 - step) / std::max(e[c], 1e-9f); // (over the step, exactly)
							second[c] += T[c] * integ * ts[c] / (4 * PI_F);
							again[c] += T[c] * integ;
							T[c] *= step;
						}
					}
					if (ground) {
						const Vector3 g = p + w * tg, n = g.normal();
						const float ndl = std::max(n.dot(s), 0.0f);
						float ts[3];
						sunAt(0, n.dot(s), ts);
						for (int c = 0; c < 3; c++)
							second[c] += T[c] * ts[c] * ndl * ALBEDO / PI_F;
					}
				}
				float* o = &out[(i * ATM_MS_N + j) * 4];
				for (int c = 0; c < 3; c++) {
					const float n = (float)(DIRS * DIRS / 2);
					o[c] = (second[c] / n) / (1 - std::min(again[c] / n, 0.99f));
				}
			}
		const float* g = &out[(ATM_MS_N - 1) * 4]; // (the ground, the sun overhead)
		static int told = 0;
		if (told++ < 3)
			printf("Sky: the multiple scattering's table in %.1f ms (Mie x%.2f, its height %.2f km; at the ground, the sun overhead: %.4f %.4f %.4f)\n",
				std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t0).count(), a.mie, 1.0f / a.invH, g[0], g[1], g[2]);
		return out;
	}
}
// the table in use (the shader's atmMultiScatter; built for the air at first use, then again in
// the background as the air changes, DiligentSkyRenderer::update)
static std::vector<float> s_msLut;
static const float* AtmMultiScatterLut()
{
	if (s_msLut.empty())
		s_msLut = BuildAtmMultiScatterLut(s_atmAir);
	return s_msLut.data();
}

struct DiligentSkyRenderer::Impl {
	DiligentGfx* dgfx;
	// the sky box's own light (ShadowEnvironment::skyLight), for when the physical sky is off
	float boxLight[3][3] = {};
	float boxLuminance = 1;
	bool boxLightValid = false;
	Vector3 physicalSun = Vector3(0, -2, 0); // the sun the physical sky light was worked out for
	float physicalCover = -1; // and the cloud cover
	// the air's generation each CPU cache was worked out for (s_atmAirGen), and the multiple
	// scattering's table being built in the background for the air (its generation; the uploaded's)
	int physicalAirGen = -1, tintAirGen = -1, reflAirGen = -1;
	std::future<std::vector<float>> msJob;
	int msJobGen = 0, msBuiltGen = 0;
	int physicalModel = -1; // and RenderSettings::skyModel
	// the haze's tint (ShadowEnvironment::fogTint) as worked out for this true sun and cover
	Vector3 tintSun = Vector3(0, -2, 0);
	float tintCover = -1, horizon[32][4] = {}, sunColour[3] = {};
	Vector3 reflSun = Vector3(0, -2, 0), reflMoon = Vector3(0, -2, 0);
	float reflCover = -1, reflNight = -1, reflMoonShows = -1, reflSky[50][4] = {};
	float reflClouds[8] = {}; // (g_cloudReflect, as worked out with reflSky)
	int reflModel = -1;
	// The sky samples (the shader's PS_SkySamples): the physical sky in the directions the sky light,
	// the haze's tint and the reflected sky need, and the sun's light through the air, one pixel each
	// of a 128 x 1 target, copied into one of three staging textures and read once the fence says the
	// copy is done. Each of those three works itself out again when a request made after its inputs
	// changed has come back (lightNeed, tintNeed, reflNeed: that request's number), a few frames
	// later; the very first request waits for the GPU (no frame without them). Layout (SkySamples):
	// 0-23 the sky light above (8 bearings x 30, 60, 90 degrees), 24-31 at 4 degrees, by the
	// ground's sun, without the HDR look; 32-63 the haze 2 degrees up by bearing; 64 the light
	// through the air towards the true sun, 65 towards it 0.015 higher (the clouds'); 66-113 the
	// reflected sky (16 bearings x 4, 22, 50 degrees), 114 the zenith; by the true sun.
	RefCntAutoPtr<IPipelineResourceSignature> sampleSignature;
	RefCntAutoPtr<IPipelineState> samplePipeline;
	RefCntAutoPtr<IShaderResourceBinding> sampleSrb;
	RefCntAutoPtr<IBuffer> sampleBuffer;
	RefCntAutoPtr<ITexture> sampleTarget, sampleStaging[3];
	RefCntAutoPtr<IFence> sampleFence;
	Uint64 sampleSignalled = 0, sampleAt[3] = {};
	int sampleReq[3] = {};
	int nextReq = 1, resultReq = 0, issuedThisFrame = 0;
	bool needIssue = false;
	float samples[128][4] = {};
	int lightNeed = 0, tintNeed = 0, reflNeed = 0;
	bool lightPending = false, tintPending = false, reflPending = false, tintHave = false, reflHave = false;
	// the request that will bring a block's samples (the one made this frame, else the next)
	int need()
	{
		if (issuedThisFrame)
			return issuedThisFrame;
		needIssue = true;
		return nextReq;
	}
	bool ready(int n) const { return n > 0 && resultReq >= n; }
	void sample(int i, float* out) const
	{
		for (int c = 0; c < 3; c++)
			out[c] = samples[i][c];
	}
	// the finished copies read (the newest request's kept)
	void pollSamples(IDeviceContext* ctx)
	{
		if (!sampleFence)
			return;
		const Uint64 done = sampleFence->GetCompletedValue();
		for (int s = 0; s < 3; s++) {
			if (sampleAt[s] == 0 || sampleAt[s] > done)
				continue;
			MappedTextureSubresource m;
			ctx->MapTextureSubresource(sampleStaging[s], 0, 0, MAP_READ, MAP_FLAG_DO_NOT_WAIT, nullptr, m);
			if (m.pData) {
				if (sampleReq[s] > resultReq) {
					memcpy(samples, m.pData, sizeof(samples));
					resultReq = sampleReq[s];
				}
				ctx->UnmapTextureSubresource(sampleStaging[s], 0, 0);
			}
			sampleAt[s] = 0;
		}
	}
	// a request: the directions, the suns (a: the ground's, b: the true one), the air; false while
	// all three copies are still on their way
	bool issueSamples(IDeviceContext* ctx, bool wait, const Vector3& sunA, const Vector3& sunB)
	{
		int slot = -1;
		for (int s = 0; s < 3 && slot < 0; s++)
			if (sampleAt[s] == 0)
				slot = s;
		if (slot < 0 || !samplePipeline)
			return false;
		float d[132][4] = {};
		for (int i = 0; i < 128; i++)
			d[i][1] = 1.0f;
		for (int k = 0; k < 8; k++) {
			const float a = k * 0.785398f, e[3] = { 0.5236f, 1.0472f, 1.5708f };
			for (int j = 0; j < 3; j++) {
				float* v = d[k * 3 + j];
				v[0] = std::cos(a) * std::cos(e[j]); v[1] = std::sin(e[j]); v[2] = std::sin(a) * std::cos(e[j]); v[3] = 0.0f;
			}
			float* h = d[24 + k];
			h[0] = std::cos(a) * 0.9976f; h[1] = 0.0698f; h[2] = std::sin(a) * 0.9976f; h[3] = 0.0f;
		}
		for (int k = 0; k < 32; k++) {
			const float a = k * 6.2831853f / 32;
			float* v = d[32 + k];
			v[0] = std::cos(a) * 0.99939f; v[1] = 0.0349f; v[2] = std::sin(a) * 0.99939f; v[3] = 1.0f;
		}
		Vector3 up = sunB;
		up.y += 0.015f;
		up = up.normal();
		const float trans[2][4] = { { sunB.x, sunB.y, sunB.z, 2.0f }, { up.x, up.y, up.z, 2.0f } };
		memcpy(d[64], trans, sizeof(trans));
		const float ce[3] = { 0.99756f, 0.92718f, 0.64279f }, se[3] = { 0.06976f, 0.37461f, 0.76604f };
		for (int r = 0; r < 3; r++)
			for (int b = 0; b < 16; b++) {
				const float a = b * 6.2831853f / 16;
				float* v = d[66 + r * 16 + b];
				v[0] = std::cos(a) * ce[r]; v[1] = se[r]; v[2] = std::sin(a) * ce[r]; v[3] = 1.0f;
			}
		d[114][0] = 0.0f; d[114][1] = 1.0f; d[114][2] = 0.0f; d[114][3] = 1.0f;
		const float tail[4][4] = {
			{ sunA.x, sunA.y, sunA.z, g_renderSettings.skyModel >= 1 ? 1.0f : 0.0f },
			{ sunB.x, sunB.y, sunB.z, 1.0f },
			{ s_atmAir.mie, s_atmAir.invH, 0.0f, 0.0f },
			{ s_atmAir.ext[0], s_atmAir.ext[1], s_atmAir.ext[2], 0.0f } };
		memcpy(d[128], tail, sizeof(tail));
		void* mapped = nullptr;
		ctx->MapBuffer(sampleBuffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
		memcpy(mapped, d, sizeof(d));
		ctx->UnmapBuffer(sampleBuffer, MAP_WRITE);
		ITextureView* rtv = sampleTarget->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		ctx->SetPipelineState(samplePipeline);
		ctx->CommitShaderResources(sampleSrb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
		// (unbound before the copy: else Diligent unbinds it itself and says so in the log each time)
		ctx->SetRenderTargets(0, nullptr, nullptr, RESOURCE_STATE_TRANSITION_MODE_NONE);
		CopyTextureAttribs copy{ sampleTarget, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, sampleStaging[slot], RESOURCE_STATE_TRANSITION_MODE_TRANSITION };
		ctx->CopyTexture(copy);
		ctx->EnqueueSignal(sampleFence, ++sampleSignalled);
		sampleAt[slot] = sampleSignalled;
		sampleReq[slot] = nextReq;
		issuedThisFrame = nextReq++;
		needIssue = false;
		dgfx->RestoreRenderTargets();
		if (wait) {
			ctx->WaitForIdle();
			pollSamples(ctx);
		}
		return true;
	}
	// The sunlight under the clouds (cloudShadowMap): a strip of both squares a frame, two while the
	// camera goes fast (a pass of its own even where no ground is in sight: kept small), all of it when
	// there was none the frame before, or the camera, the sun or the quality jumped. The strips
	// reach the camera's whole move within a round: what isn't redrawn yet lies in the outer part,
	// which CloudShadow doesn't read.
	void drawCloudShadows(IDeviceContext* ctx)
	{
		auto& env = dgfx->shadows;
		using Env = DiligentGfx::ShadowEnvironment;
		if (env.cloudsNone || env.cloudKindNow == -2 || CloudOld(7)) // (-2: no weather yet, the cloud buffer still empty)
			return;
		PROFILE_SCOPE("Cloud shadows");
		const uint64_t frame = dgfx->FrameIndex();
		const int mode = std::clamp(g_renderSettings.cloudQuality, 0, 3) * 8 + std::clamp(g_renderSettings.cloudDetail, 0, 4);
		const float move = std::max(std::abs(env.cloudMapCentre[0] - env.cloudMapDrawnCentre[0]), std::abs(env.cloudMapCentre[1] - env.cloudMapDrawnCentre[1]));
		const bool whole = !env.cloudMapWhole || frame > env.cloudMapFrame + 1 || mode != env.cloudMapMode
			|| move > 55.0f || env.sunDirection.dot(env.cloudMapSun) < 0.99995f;
		const int size = Env::CLOUD_MAP_SIZE, strip = size / Env::CLOUD_MAP_STRIPS;
		// (the near square's outer part is 490 units wide: 16 strips at up to 27 units each, or 8 pairs at 55)
		const int strips = std::min(move > 27.0f ? 2 : 1, Env::CLOUD_MAP_STRIPS - env.cloudMapStrip);
		Viewport vp(0.0f, whole ? 0.0f : (float)(env.cloudMapStrip * strip), (float)size, (float)(whole ? size : strips * strip));
		ITextureView* rtvs[2] = { env.cloudShadowRtv[0], env.cloudShadowRtv[1] };
		ctx->SetRenderTargets(2, rtvs, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, &vp, size, size);
		ctx->SetPipelineState(cloudShadowPipeline);
		ctx->CommitShaderResources(cloudSrb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
		dgfx->RestoreRenderTargets();
		env.cloudMapStrip = whole ? 0 : (env.cloudMapStrip + strips) % Env::CLOUD_MAP_STRIPS;
		env.cloudMapWhole = true;
		env.cloudMapFrame = frame;
		env.cloudMapMode = mode;
		env.cloudMapDrawnCentre[0] = env.cloudMapCentre[0];
		env.cloudMapDrawnCentre[1] = env.cloudMapCentre[1];
		env.cloudMapSun = env.sunDirection;
	}
	const Camera* camera;
	texture faces[6] = {};
	bool sixFaces = false;
	RefCntAutoPtr<IPipelineResourceSignature> signature;
	RefCntAutoPtr<IPipelineState> pipeline;
	RefCntAutoPtr<IShaderResourceBinding> srb;
	RefCntAutoPtr<IBuffer> skyBuffer;
	// the dynamic clouds at a quarter of the scene's size (RenderSettings::dynamicClouds 3)
	RefCntAutoPtr<IPipelineResourceSignature> cloudSignature;
	RefCntAutoPtr<IPipelineState> cloudPipeline, cloudShadowPipeline, cloudOverPipeline;
	bool cloudsDrawn = false; // (draw marched the clouds this frame: drawOver may)
	ITexture* boundGround = nullptr; // (ShadowEnvironment::giAlbedo and cloudWater, as bound)
	ITexture* boundWater = nullptr;
	RefCntAutoPtr<IShaderResourceBinding> cloudSrb;
	RefCntAutoPtr<ITexture> cloudTarget;
	bool cloudTargetClear = false; // (it holds no cloud: cleared, not marched, draw)
	// the reuse between frames (RenderSettings::cloudReuse): this frame's marched quarter, the whole
	// picture of this frame and of the last one in turn (wasNow: the last drawn), each with the clouds'
	// distance; the camera and the drift that one was drawn with, and its frame (0: none)
	RefCntAutoPtr<IPipelineResourceSignature> joinSignature;
	RefCntAutoPtr<IPipelineState> quarterPipeline, joinPipeline;
	RefCntAutoPtr<IShaderResourceBinding> joinSrb;
	RefCntAutoPtr<ITexture> quarter, quarterDist, whole[2], wholeDist[2];
	int wasNow = 0;
	uint64_t wasFrame = 0;
	bool reuse = false;
	Vector3 wasForward, wasRight, wasUp, wasAt;
	float wasTanX = 1.0f, wasTanY = 1.0f;
	double wasDrift[2] = {};
	void makeReuseTargets(Uint32 w, Uint32 h)
	{
		if (whole[0] && whole[0]->GetDesc().Width == w && whole[0]->GetDesc().Height == h)
			return;
		auto make = [&](const char* name, Uint32 tw, Uint32 th, TEXTURE_FORMAT format, RefCntAutoPtr<ITexture>& t) {
			TextureDesc td;
			td.Name = name;
			td.Type = RESOURCE_DIM_TEX_2D;
			td.Width = tw;
			td.Height = th;
			td.Format = format;
			td.BindFlags = BIND_RENDER_TARGET | BIND_SHADER_RESOURCE;
			t.Release();
			dgfx->device->CreateTexture(td, nullptr, &t);
			if (!t)
				ferr("Diligent: could not create the clouds' texture %s.", name);
		};
		make("Clouds, a quarter marched", (w + 1) / 2, (h + 1) / 2, TEX_FORMAT_RGBA16_FLOAT, quarter);
		make("Clouds, the quarter's distance", (w + 1) / 2, (h + 1) / 2, TEX_FORMAT_R16_FLOAT, quarterDist);
		for (int i = 0; i < 2; i++) {
			make("Clouds, whole", w, h, TEX_FORMAT_RGBA16_FLOAT, whole[i]);
			make("Clouds, the whole's distance", w, h, TEX_FORMAT_R16_FLOAT, wholeDist[i]);
		}
		cloudTargetClear = false;
	}
	RefCntAutoPtr<ITexture> multiScatter; // the Physical model's (AtmMultiScatterLut)
	// render's, for draw
	bool cloudsOn = false, drawReady = false;
	Uint32 cloudDivisor = 1;
	bool loaded = false;
};

DiligentSkyRenderer::DiligentSkyRenderer(IRenderer* gfx, const Terrain* terrain, const Camera* camera)
{
	_impl = new Impl;
	_impl->dgfx = (DiligentGfx*)gfx;
	_impl->camera = camera;
	IRenderDevice* device = _impl->dgfx->device;

	std::string dir;
	for (wchar_t c : terrain->skyTextureDirectory) {
		if (!c) break; // the .bcm's string includes its terminator
		dir += (char)c;
	}
	if (!dir.empty() && dir.back() != '\\' && dir.back() != '/')
		dir += '\\';
	static const char* faceNames[6] = { "sky_front.tga", "sky_right.tga", "sky_back.tga", "sky_left.tga", "sky_top.tga", "sky_bottom.tga" };
	_impl->loaded = !terrain->skyTextureDirectory.empty();
	// the sky light (ShadowEnvironment::skyLight): the top face's mean colour above, the side
	// faces' lowest quarter (image rows at the bottom are the horizon) at the horizon, the
	// bottom face's below (or the horizon's, darker, as ground)
	double sums[3][3] = {};
	auto meanColour = [](const Bitmap& bmp, int fromRow, double out[3]) {
		Bitmap rgba = bmp.format == BMFORMAT_R8G8B8A8 ? bmp : bmp.convertToR8G8B8A8();
		double s[3] = {};
		size_t n = 0;
		for (int y = fromRow; y < rgba.height; y++)
			for (int x = 0; x < rgba.width; x++, n++)
				for (int c = 0; c < 3; c++)
					s[c] += rgba.pixels[((size_t)y * rgba.width + x) * 4 + c];
		for (int c = 0; c < 3; c++)
			out[c] += n ? s[c] / n / 255.0 : 0.0;
	};
	for (int i = 0; i < 5 && _impl->loaded; i++) {
		const std::string path = dir + faceNames[i];
		if (!FileExists(path.c_str())) {
			printf("No sky: \"%s\" not found\n", path.c_str());
			_impl->loaded = false;
			break;
		}
		const Bitmap bmp = Bitmap::loadBitmap(path.c_str());
		if (!bmp.compressed())
			meanColour(bmp, i == 4 ? 0 : bmp.height * 3 / 4, sums[i == 4 ? 0 : 1]);
		_impl->faces[i] = gfx->CreateTexture(bmp, 1);
	}
	if (!_impl->loaded)
		return;
	const std::string bottomPath = dir + faceNames[5];
	bool hasBottom = false;
	if (FileExists(bottomPath.c_str())) {
		const Bitmap bmp = Bitmap::loadBitmap(bottomPath.c_str());
		if (!bmp.compressed()) {
			meanColour(bmp, 0, sums[2]);
			hasBottom = true;
		}
		_impl->faces[5] = gfx->CreateTexture(bmp, 1);
		_impl->sixFaces = true;
	}
	auto& light = _impl->dgfx->shadows;
	for (int c = 0; c < 3; c++) {
		light.skyLight[0][c] = (float)sums[0][c];
		light.skyLight[1][c] = (float)(sums[1][c] / 4);
		light.skyLight[2][c] = hasBottom ? (float)sums[2][c] : light.skyLight[1][c] * 0.5f;
	}
	auto lum = [](const float* c) { return 0.299f * c[0] + 0.587f * c[1] + 0.114f * c[2]; };
	light.skyLightLuminance = std::max(0.05f, (lum(light.skyLight[0]) + 2 * lum(light.skyLight[1]) + lum(light.skyLight[2])) / 4);
	light.skyLightValid = true;
	memcpy(_impl->boxLight, light.skyLight, sizeof(_impl->boxLight));
	_impl->boxLuminance = light.skyLightLuminance;
	_impl->boxLightValid = true;
	printf("Sky light: above %.2f %.2f %.2f, horizon %.2f %.2f %.2f, below %.2f %.2f %.2f\n", light.skyLight[0][0], light.skyLight[0][1], light.skyLight[0][2],
		light.skyLight[1][0], light.skyLight[1][1], light.skyLight[1][2], light.skyLight[2][0], light.skyLight[2][1], light.skyLight[2][2]);

	BufferDesc cbDesc;
	cbDesc.Name = "Sky camera";
	cbDesc.Size = 320;
	cbDesc.BindFlags = BIND_UNIFORM_BUFFER;
	cbDesc.Usage = USAGE_DYNAMIC;
	cbDesc.CPUAccessFlags = CPU_ACCESS_WRITE;
	device->CreateBuffer(cbDesc, nullptr, &_impl->skyBuffer);

	static const char* texNames[6] = { "skyFront", "skyRight", "skyBack", "skyLeft", "skyTop", "skyBottom" };
	std::vector<PipelineResourceDesc> resources = {
		{ SHADER_TYPE_PIXEL, "FogBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "SkyBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "CloudBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "cloudNoise", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "cloudCoverMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "cloudShape", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "cloudDetail", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
	};
	for (const char* name : texNames)
		resources.push_back({ SHADER_TYPE_PIXEL, name, 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC });
	resources.push_back({ SHADER_TYPE_PIXEL, "tClouds", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC });
	resources.push_back({ SHADER_TYPE_PIXEL, "atmMultiScatter", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC });
	{
		// the Physical sky model's multiple scattering (both pipelines: PS_Clouds' sky behind the clouds too)
		TextureDesc td;
		td.Name = "Sky multiple scattering";
		td.Type = RESOURCE_DIM_TEX_2D;
		td.Width = td.Height = ATM_MS_N;
		td.Format = TEX_FORMAT_RGBA32_FLOAT;
		td.BindFlags = BIND_SHADER_RESOURCE;
		td.Usage = USAGE_DEFAULT; // (built again as the air changes)
		TextureSubResData sub(AtmMultiScatterLut(), ATM_MS_N * 4 * sizeof(float));
		TextureData data(&sub, 1);
		device->CreateTexture(td, &data, &_impl->multiScatter);
		if (!_impl->multiScatter)
			ferr("Diligent: could not create the sky's multiple scattering table.");
	}
	SamplerDesc sampler;
	sampler.AddressU = sampler.AddressV = sampler.AddressW = TEXTURE_ADDRESS_CLAMP;
	SamplerDesc noiseSampler;
	noiseSampler.AddressU = noiseSampler.AddressV = noiseSampler.AddressW = TEXTURE_ADDRESS_WRAP;
	SamplerDesc anisoSampler = noiseSampler; // (the cirrus' smear: HighNoiseLine)
	anisoSampler.MinFilter = anisoSampler.MagFilter = anisoSampler.MipFilter = FILTER_TYPE_ANISOTROPIC;
	anisoSampler.MaxAnisotropy = 16;
	const ImmutableSamplerDesc samplers[] = { { SHADER_TYPE_PIXEL, "skySampler", sampler }, { SHADER_TYPE_PIXEL, "cloudNoiseSampler", noiseSampler },
		{ SHADER_TYPE_PIXEL, "skyOccSampler", sampler }, { SHADER_TYPE_PIXEL, "cloud3DSampler", noiseSampler }, { SHADER_TYPE_PIXEL, "highNoiseSampler", anisoSampler } };
	PipelineResourceSignatureDesc sigDesc;
	sigDesc.Name = "Sky resources";
	sigDesc.Resources = resources.data();
	sigDesc.NumResources = (Uint32)resources.size();
	sigDesc.ImmutableSamplers = samplers;
	sigDesc.NumImmutableSamplers = (Uint32)std::size(samplers);
	device->CreatePipelineResourceSignature(sigDesc, &_impl->signature);
	if (!_impl->signature)
		ferr("Diligent: could not create the sky resource signature.");
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "FogBuffer")->Set(_impl->dgfx->fogBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "SkyBuffer")->Set(_impl->skyBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "CloudBuffer")->Set(_impl->dgfx->shadows.cloudBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudNoise")->Set(_impl->dgfx->shadows.cloudNoise->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudCoverMap")->Set(_impl->dgfx->shadows.cloudCoverMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudShape")->Set(_impl->dgfx->shadows.cloudShape->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudDetail")->Set(_impl->dgfx->shadows.cloudDetail->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	for (int i = 0; i < 6; i++)
		_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, texNames[i])->Set(_impl->dgfx->GetTextureView(_impl->faces[i]));
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "atmMultiScatter")->Set(_impl->multiScatter->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));

	const std::string source = std::string(CloudOld(17) ? "#define OLD_ALOFT 1\n" : "") + g_cloudShaderCode + skyShaderCode;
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
			ferr("Diligent: failed to compile sky shader %s", entryPoint);
		return shader;
	};
	RefCntAutoPtr<IShader> vs = createShader(SHADER_TYPE_VERTEX, "VS");
	RefCntAutoPtr<IShader> ps = createShader(SHADER_TYPE_PIXEL, "PS");

	{
		const PipelineResourceDesc cloudResources[] = {
			{ SHADER_TYPE_PIXEL, "FogBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "SkyBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "CloudBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "cloudNoise", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "cloudCoverMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "cloudShape", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "cloudDetail", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "tBefore", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
			{ SHADER_TYPE_PIXEL, "cloudGround", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
			{ SHADER_TYPE_PIXEL, "cloudWaterTex", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
			{ SHADER_TYPE_PIXEL, "atmMultiScatter", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		};
		PipelineResourceSignatureDesc cs;
		cs.Name = "Sky clouds";
		cs.Resources = cloudResources;
		cs.NumResources = (Uint32)std::size(cloudResources);
		cs.ImmutableSamplers = samplers;
		cs.NumImmutableSamplers = (Uint32)std::size(samplers);
		device->CreatePipelineResourceSignature(cs, &_impl->cloudSignature);
		if (!_impl->cloudSignature)
			ferr("Diligent: could not create the sky clouds signature.");
		_impl->cloudSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "FogBuffer")->Set(_impl->dgfx->fogBuffer);
		_impl->cloudSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "SkyBuffer")->Set(_impl->skyBuffer);
		_impl->cloudSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "CloudBuffer")->Set(_impl->dgfx->shadows.cloudBuffer);
		_impl->cloudSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudNoise")->Set(_impl->dgfx->shadows.cloudNoise->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		_impl->cloudSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudCoverMap")->Set(_impl->dgfx->shadows.cloudCoverMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		_impl->cloudSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudShape")->Set(_impl->dgfx->shadows.cloudShape->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		_impl->cloudSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "cloudDetail")->Set(_impl->dgfx->shadows.cloudDetail->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		_impl->cloudSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "atmMultiScatter")->Set(_impl->multiScatter->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		RefCntAutoPtr<IShader> cps = createShader(SHADER_TYPE_PIXEL, "PS_Clouds");
		GraphicsPipelineStateCreateInfo cci;
		cci.PSODesc.Name = "Sky clouds";
		cci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
		auto& cgp = cci.GraphicsPipeline;
		cgp.NumRenderTargets = 1;
		cgp.RTVFormats[0] = TEX_FORMAT_RGBA16_FLOAT;
		cgp.DSVFormat = TEX_FORMAT_UNKNOWN;
		cgp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
		cgp.RasterizerDesc.CullMode = CULL_MODE_NONE;
		cgp.DepthStencilDesc.DepthEnable = False;
		cgp.DepthStencilDesc.DepthWriteEnable = False;
		cci.pVS = vs;
		cci.pPS = cps;
		IPipelineResourceSignature* csigs[] = { _impl->cloudSignature };
		cci.ppResourceSignatures = csigs;
		cci.ResourceSignaturesCount = 1;
		ShaderCache::CreateGraphicsPipeline(device, cci, &_impl->cloudPipeline);
		if (!_impl->cloudPipeline)
			ferr("Diligent: could not create the sky clouds pipeline.");
		// the reuse between frames: the quarter marched, then the whole from it and the last frame's
		RefCntAutoPtr<IShader> qps = createShader(SHADER_TYPE_PIXEL, "PS_CloudsQuarter");
		cci.PSODesc.Name = "Sky clouds, a quarter";
		cgp.NumRenderTargets = 2;
		cgp.RTVFormats[1] = TEX_FORMAT_R16_FLOAT;
		cci.pPS = qps;
		ShaderCache::CreateGraphicsPipeline(device, cci, &_impl->quarterPipeline);
		const PipelineResourceDesc joinResources[] = {
			{ SHADER_TYPE_PIXEL, "FogBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "SkyBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "tBefore", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
			{ SHADER_TYPE_PIXEL, "tQuarter", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
			{ SHADER_TYPE_PIXEL, "tQuarterDist", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
			{ SHADER_TYPE_PIXEL, "tWas", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
			{ SHADER_TYPE_PIXEL, "tWasDist", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
		};
		const ImmutableSamplerDesc joinSamplers[] = { { SHADER_TYPE_PIXEL, "skySampler", sampler } };
		PipelineResourceSignatureDesc js;
		js.Name = "Sky clouds, joined";
		js.Resources = joinResources;
		js.NumResources = (Uint32)std::size(joinResources);
		js.ImmutableSamplers = joinSamplers;
		js.NumImmutableSamplers = (Uint32)std::size(joinSamplers);
		device->CreatePipelineResourceSignature(js, &_impl->joinSignature);
		if (!_impl->joinSignature)
			ferr("Diligent: could not create the joined clouds' signature.");
		_impl->joinSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "FogBuffer")->Set(_impl->dgfx->fogBuffer);
		_impl->joinSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "SkyBuffer")->Set(_impl->skyBuffer);
		RefCntAutoPtr<IShader> jps = createShader(SHADER_TYPE_PIXEL, "PS_CloudsJoin");
		IPipelineResourceSignature* jsigs[] = { _impl->joinSignature };
		cci.PSODesc.Name = "Sky clouds, joined";
		cci.pPS = jps;
		cci.ppResourceSignatures = jsigs;
		ShaderCache::CreateGraphicsPipeline(device, cci, &_impl->joinPipeline);
		cci.ppResourceSignatures = csigs;
		if (!_impl->quarterPipeline || !_impl->joinPipeline)
			ferr("Diligent: could not create the pipelines of the clouds' reuse between frames.");
		_impl->joinSignature->CreateShaderResourceBinding(&_impl->joinSrb, true);
		// the sunlight under the clouds (cloudShadowMap): both squares at once
		RefCntAutoPtr<IShader> sps = createShader(SHADER_TYPE_PIXEL, "PS_CloudShadowMap");
		cci.PSODesc.Name = "Cloud shadows";
		cgp.NumRenderTargets = 2;
		cgp.RTVFormats[0] = cgp.RTVFormats[1] = TEX_FORMAT_RG16_UNORM;
		cci.pPS = sps;
		ShaderCache::CreateGraphicsPipeline(device, cci, &_impl->cloudShadowPipeline);
		if (!_impl->cloudShadowPipeline)
			ferr("Diligent: could not create the cloud shadows' pipeline.");
		// the clouds over the land (PS_CloudsOver): into the scene's picture, the land kept by their transmittance
		RefCntAutoPtr<IShader> ops = createShader(SHADER_TYPE_PIXEL, "PS_CloudsOver");
		cci.PSODesc.Name = "Clouds over the land";
		cgp.NumRenderTargets = 1;
		cgp.RTVFormats[0] = _impl->dgfx->sceneFormat;
		cgp.RTVFormats[1] = TEX_FORMAT_UNKNOWN;
		cgp.DSVFormat = _impl->dgfx->swapChain->GetDesc().DepthBufferFormat;
		auto& ob = cgp.BlendDesc.RenderTargets[0];
		ob.BlendEnable = True;
		ob.SrcBlend = BLEND_FACTOR_ONE;
		ob.DestBlend = BLEND_FACTOR_SRC_ALPHA;
		ob.SrcBlendAlpha = BLEND_FACTOR_ZERO;
		ob.DestBlendAlpha = BLEND_FACTOR_ONE;
		cci.pPS = ops;
		ShaderCache::CreateGraphicsPipeline(device, cci, &_impl->cloudOverPipeline);
		if (!_impl->cloudOverPipeline)
			ferr("Diligent: could not create the pipeline of the clouds over the land.");
		_impl->cloudSignature->CreateShaderResourceBinding(&_impl->cloudSrb, true);
	}

	GraphicsPipelineStateCreateInfo ci;
	ci.PSODesc.Name = "Sky";
	ci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
	auto& gp = ci.GraphicsPipeline;
	gp.NumRenderTargets = 1;
	gp.RTVFormats[0] = _impl->dgfx->sceneFormat; // (the scene's: RGBA16F)
	gp.DSVFormat = _impl->dgfx->swapChain->GetDesc().DepthBufferFormat;
	gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	// Like the original: behind everything, no depth test or write, no blending
	gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
	gp.DepthStencilDesc.DepthEnable = False;
	gp.DepthStencilDesc.DepthWriteEnable = False;
	gp.BlendDesc.RenderTargets[0].BlendEnable = False;
	ci.pVS = vs;
	ci.pPS = ps;
	IPipelineResourceSignature* signatures[] = { _impl->signature };
	ci.ppResourceSignatures = signatures;
	ci.ResourceSignaturesCount = 1;
	ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->pipeline);
	if (!_impl->pipeline)
		ferr("Diligent: could not create the sky pipeline.");
	_impl->signature->CreateShaderResourceBinding(&_impl->srb, true);
	// the sky samples (Impl::issueSamples): their own buffer and the multiple scattering's table
	{
		BufferDesc bd;
		bd.Name = "Sky samples";
		bd.Size = 132 * 16;
		bd.BindFlags = BIND_UNIFORM_BUFFER;
		bd.Usage = USAGE_DYNAMIC;
		bd.CPUAccessFlags = CPU_ACCESS_WRITE;
		device->CreateBuffer(bd, nullptr, &_impl->sampleBuffer);
		const PipelineResourceDesc sres[] = {
			{ SHADER_TYPE_PIXEL, "SkySampleBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
			{ SHADER_TYPE_PIXEL, "atmMultiScatter", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC } };
		const ImmutableSamplerDesc ssam[] = { { SHADER_TYPE_PIXEL, "skySampler", sampler } };
		PipelineResourceSignatureDesc sd;
		sd.Name = "Sky samples";
		sd.Resources = sres;
		sd.NumResources = (Uint32)std::size(sres);
		sd.ImmutableSamplers = ssam;
		sd.NumImmutableSamplers = (Uint32)std::size(ssam);
		device->CreatePipelineResourceSignature(sd, &_impl->sampleSignature);
		if (!_impl->sampleSignature || !_impl->sampleBuffer)
			ferr("Diligent: could not create the sky samples' signature.");
		_impl->sampleSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "SkySampleBuffer")->Set(_impl->sampleBuffer);
		_impl->sampleSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "atmMultiScatter")->Set(_impl->multiScatter->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		GraphicsPipelineStateCreateInfo si;
		si.PSODesc.Name = "Sky samples";
		si.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
		auto& sg = si.GraphicsPipeline;
		sg.NumRenderTargets = 1;
		sg.RTVFormats[0] = TEX_FORMAT_RGBA32_FLOAT;
		sg.DSVFormat = TEX_FORMAT_UNKNOWN;
		sg.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
		sg.RasterizerDesc.CullMode = CULL_MODE_NONE;
		sg.DepthStencilDesc.DepthEnable = False;
		sg.DepthStencilDesc.DepthWriteEnable = False;
		RefCntAutoPtr<IShader> svs = createShader(SHADER_TYPE_VERTEX, "VS_SkySamples");
		RefCntAutoPtr<IShader> sps = createShader(SHADER_TYPE_PIXEL, "PS_SkySamples");
		si.pVS = svs;
		si.pPS = sps;
		IPipelineResourceSignature* ssigs[] = { _impl->sampleSignature };
		si.ppResourceSignatures = ssigs;
		si.ResourceSignaturesCount = 1;
		ShaderCache::CreateGraphicsPipeline(device, si, &_impl->samplePipeline);
		if (!_impl->samplePipeline)
			ferr("Diligent: could not create the sky samples' pipeline.");
		_impl->sampleSignature->CreateShaderResourceBinding(&_impl->sampleSrb, true);
		TextureDesc td;
		td.Name = "Sky samples";
		td.Type = RESOURCE_DIM_TEX_2D;
		td.Width = 128;
		td.Height = 1;
		td.Format = TEX_FORMAT_RGBA32_FLOAT;
		td.BindFlags = BIND_RENDER_TARGET;
		device->CreateTexture(td, nullptr, &_impl->sampleTarget);
		td.Name = "Sky samples readback";
		td.BindFlags = BIND_NONE;
		td.Usage = USAGE_STAGING;
		td.CPUAccessFlags = CPU_ACCESS_READ;
		for (auto& s : _impl->sampleStaging)
			device->CreateTexture(td, nullptr, &s);
		FenceDesc fd;
		fd.Name = "Sky samples fence";
		device->CreateFence(fd, &_impl->sampleFence);
		if (!_impl->sampleTarget || !_impl->sampleStaging[2] || !_impl->sampleFence)
			ferr("Diligent: could not create the sky samples' targets.");
	}
	for (int i = 0; i < 5; i++) // the water reflects them
		_impl->dgfx->shadows.skyFaces[i] = _impl->loaded ? _impl->faces[i] : nullptr;
}

DiligentSkyRenderer::~DiligentSkyRenderer()
{
	std::fill(std::begin(_impl->dgfx->shadows.skyFaces), std::end(_impl->dgfx->shadows.skyFaces), nullptr);
	for (texture t : _impl->faces)
		if (t)
			_impl->dgfx->FreeTexture(t);
	delete _impl;
}

void DiligentSkyRenderer::render()
{
	if (!_impl->loaded || !g_renderSettings.sky)
		return;
	IDeviceContext* ctx = _impl->dgfx->ctx;
	const Camera& cam = *_impl->camera;

	// The camera's basis as in Camera::updateMatrix (left-handed look-at with +y up, 0.9 rad fov y)
	const Vector3 forward = cam.direction.normal();
	const Vector3 right = Vector3(0, 1, 0).cross(forward).normal();
	const Vector3 up = forward.cross(right);
	const float tanY = std::tan(cam.fovY * 0.5f);
	// the clouds' layer, a quarter, half or the full scene's size (RenderSettings::cloudQuality)
	const int cloudQuality = std::clamp(g_renderSettings.cloudQuality, 0, 3);
	const Uint32 cloudDivisor = cloudQuality == 0 ? 4 : cloudQuality == 1 ? 2 : 1;
	const bool clouds = _impl->dgfx->shadows.cloudShadows && g_renderSettings.cloudShadows && g_renderSettings.dynamicClouds >= 3;
	// with the volumetric clouds the physical sky, and the sky light from it (above: the mean of
	// 30, 60 and 90 degrees up; the horizon: 4 degrees up; below: the horizon's, darker, as ground),
	// worked out again when the sun moves; else the sky box's
	auto& env = _impl->dgfx->shadows;
	env.physicalSky = clouds;
	// The air's aerosol for the sky (AtmAir) from the weather's (EnvironmentView::Air, with the
	// air's fog on): the sky as hazy as the fog, milky in humid air, warm in dust; the CPU's
	// caches work out again when it changes by a few percent, the multiple scattering's table is
	// built anew in the background (about 0.1 s) and uploaded when ready
	{
		AtmAir want;
		const auto& a = g_environment.air;
		if (a.on && g_renderSettings.airFog) {
			want.mie = std::clamp(a.mieScale, 0.5f, 3.5f); // (5: the whole sky a dull grey-teal in a drought's dust)
			want.invH = 1000.0f / std::max(a.hazeHeight, 300.0f);
			for (int c = 0; c < 3; c++)
				want.ext[c] = 1.0f + std::clamp(a.mieAbsorb[c], 0.0f, 1.5f);
		}
		bool differs = std::abs(want.mie / s_atmAir.mie - 1.0f) > 0.03f || std::abs(want.invH / s_atmAir.invH - 1.0f) > 0.03f;
		for (int c = 0; c < 3; c++)
			differs |= std::abs(want.ext[c] - s_atmAir.ext[c]) > 0.02f;
		if (differs) {
			s_atmAir = want;
			s_atmAirGen++;
		}
		if (_impl->msJob.valid() && _impl->msJob.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
			s_msLut = _impl->msJob.get();
			_impl->msBuiltGen = _impl->msJobGen;
			TextureSubResData sub(s_msLut.data(), ATM_MS_N * 4 * sizeof(float));
			ctx->UpdateTexture(_impl->multiScatter, 0, 0, Box{ 0, (Uint32)ATM_MS_N, 0, (Uint32)ATM_MS_N }, sub,
				RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			// (the CPU's sky with the new table too; built for an air since changed: again)
			if (_impl->msJobGen == s_atmAirGen) {
				s_atmAirGen++;
				_impl->msBuiltGen = s_atmAirGen;
			}
		}
		if (!_impl->msJob.valid() && _impl->msBuiltGen != s_atmAirGen) {
			_impl->msJobGen = s_atmAirGen;
			_impl->msJob = std::async(std::launch::async, BuildAtmMultiScatterLut, s_atmAir);
		}
	}
	// the sky samples (Impl::issueSamples): the copies the GPU has finished read; the first time at
	// once, so no frame goes without the sky light, the haze's tint and the reflected sky
	_impl->pollSamples(ctx);
	_impl->issuedThisFrame = 0;
	const Vector3 sampleSunA = env.sunDirection.sqlen3() > 0.01f ? env.sunDirection.normal() : Vector3(0.5f, 0.8f, 0.3f).normal();
	Vector3 sampleSunB = g_environment.active ? g_environment.sunWorld : env.sunDirection;
	sampleSunB = sampleSunB.sqlen3() > 0.01f ? sampleSunB.normal() : Vector3(0.5f, 0.8f, 0.3f).normal();
	if (clouds && _impl->resultReq == 0)
		_impl->issueSamples(ctx, true, sampleSunA, sampleSunB);
	if (clouds) {
		Vector3 sun = env.sunDirection;
		sun = sun.sqlen3() > 0.01f ? sun.normal() : Vector3(0.5f, 0.8f, 0.3f).normal();
		const float cover = std::clamp(std::max(env.cloudPreset.cover, env.cloudPreset.storm * 0.85f), 0.0f, 1.0f); // a storm: as dark as an overcast
		if ((sun - _impl->physicalSun).sqlen3() > 1e-6f || std::abs(cover - _impl->physicalCover) > 0.01f || _impl->physicalModel != g_renderSettings.skyModel
			|| _impl->physicalAirGen != s_atmAirGen) {
			_impl->physicalModel = g_renderSettings.skyModel;
			_impl->physicalAirGen = s_atmAirGen;
			_impl->physicalSun = sun;
			_impl->physicalCover = cover;
			// (the physical sky's from the sky samples: once a request made since has come back)
			_impl->lightPending = true;
			_impl->lightNeed = _impl->boxLightValid ? 0 : _impl->need();
		}
		if (_impl->lightPending && (_impl->boxLightValid || _impl->ready(_impl->lightNeed))) {
			_impl->lightPending = false;
			float up[3] = {}, horizon[3] = {}, below[3] = {}, c[3];
			// The light: the sky box's own (from its painted faces, as the original's lighting: a
			// clear day's ground as in the original), only greyed by the clouds below; the physical
			// sky's from the sky samples only without a sky box.
			const bool box = _impl->boxLightValid;
			if (box) {
				memcpy(up, _impl->boxLight[0], sizeof(up));
				memcpy(horizon, _impl->boxLight[1], sizeof(horizon));
				memcpy(below, _impl->boxLight[2], sizeof(below));
			}
			else for (int k = 0; k < 8; k++) {
				for (int e = 0; e < 3; e++) {
					_impl->sample(k * 3 + e, c); // (30, 60 and 90 degrees up)
					for (int i = 0; i < 3; i++)
						up[i] += c[i] / 24;
				}
				_impl->sample(24 + k, c); // (4 degrees up)
				for (int i = 0; i < 3; i++)
					horizon[i] += c[i] / 8;
			}
			// under the clouds the sky's light turns grey, the more the more cloud
			auto toGrey = [&](float* v) {
				const float l = 0.3f * v[0] + 0.59f * v[1] + 0.11f * v[2];
				for (int i = 0; i < 3; i++)
					v[i] += (l * 1.1f - v[i]) * 0.8f * cover * cover;
			};
			toGrey(up);
			toGrey(horizon);
			toGrey(below);
			// (the physical sky's: half as saturated in any weather: its full blue as the ground's
			// fill light made sunlit ground look cold and sunless next to the sky box's warm light)
			if (!box) for (float* v : { up, horizon }) {
				const float l = 0.3f * v[0] + 0.59f * v[1] + 0.11f * v[2];
				for (int i = 0; i < 3; i++)
					v[i] += (l - v[i]) * 0.5f;
			}
			// and above as bright as at the horizon (their colours kept): SkyAmbient divides by
			// their mean, and the physical sky's dark zenith under its bright horizon gave level
			// ground ~0.6 of the sky box's fill light (the box is about as bright above as around)
			if (!box) {
				const float lu = std::max(0.3f * up[0] + 0.59f * up[1] + 0.11f * up[2], 1e-3f);
				const float lh = std::max(0.3f * horizon[0] + 0.59f * horizon[1] + 0.11f * horizon[2], 1e-3f);
				const float mean = (lu + lh) * 0.5f;
				for (int i = 0; i < 3; i++) {
					up[i] *= mean / lu;
					horizon[i] *= mean / lh;
				}
			}
			for (int i = 0; i < 3; i++) {
				env.skyLight[0][i] = up[i];
				env.skyLight[1][i] = horizon[i];
				env.skyLight[2][i] = box ? below[i] : horizon[i] * 0.5f;
			}
			auto lum = [](const float* v) { return 0.299f * v[0] + 0.587f * v[1] + 0.114f * v[2]; };
			env.skyLightLuminance = std::max(0.05f, (lum(env.skyLight[0]) + 2 * lum(env.skyLight[1]) + lum(env.skyLight[2])) / 4);
			env.skyLightValid = true;
		}
	}
	// The haze's tint along the horizon (FogBuffer.FogSun, FogToward, FogAway): the physical sky
	// 3 degrees up towards the true sun's bearing and away from it, over its mean all round; the
	// clouds' cover greys it, the night (the sun far under) ends it
	if (clouds && g_renderSettings.skyModel >= 1) {
		const Vector3 sunTrue = g_environment.active ? g_environment.sunWorld : env.sunDirection.normal();
		const float cover = std::clamp(std::max(env.cloudPreset.cover, env.cloudPreset.storm * 0.85f), 0.0f, 1.0f);
		const float h = std::sqrt(sunTrue.x * sunTrue.x + sunTrue.z * sunTrue.z);
		const float live = std::clamp((sunTrue.y + 0.2f) / 0.1f, 0.0f, 1.0f) * (1.0f - 0.2f * cover * cover);
		if (h > 1e-3f && live > 0.0f && sunTrue.y < 0.21f) {
			if ((sunTrue - _impl->tintSun).sqlen3() > 1e-7f || std::abs(cover - _impl->tintCover) > 0.01f
				|| _impl->tintAirGen != s_atmAirGen) {
				_impl->tintAirGen = s_atmAirGen;
				_impl->tintSun = sunTrue;
				_impl->tintCover = cover;
				_impl->tintPending = true;
				_impl->tintNeed = _impl->need();
			}
			if (_impl->tintPending && _impl->ready(_impl->tintNeed)) {
				_impl->tintPending = false;
				_impl->tintHave = true;
				// the sky 2 degrees up by bearing (the sky's own, the sky samples), the clouds' grey
				// over it as the sky light's
				for (int k = 0; k < 32; k++) {
					float* v = _impl->horizon[k];
					_impl->sample(32 + k, v);
					// (greyed less than the sky light: the low sun lights the haze under the cloud
					// deck, the horizon glows; at 0.8 of the cover's square it read as a grey band)
					const float l = 0.3f * v[0] + 0.59f * v[1] + 0.11f * v[2];
					for (int i = 0; i < 3; i++) {
						v[i] += (l * 1.1f - v[i]) * 0.35f * cover * cover;
						// a soft knee over 0.6 (at most about 0.85): the glow round the sun not white
						if (v[i] > 0.6f)
							v[i] = 0.6f + (v[i] - 0.6f) / (1.0f + (v[i] - 0.6f) / 0.25f);
					}
					// (never green: no more green than the larger of red and blue, as the sky's NoGreen)
					{
						const float excess = std::max(v[1] - std::max(v[0], v[2]), 0.0f);
						v[0] += 0.59f * excess;
						v[1] -= 0.41f * excess;
						v[2] += 0.59f * excess;
					}
					v[3] = 0.0f;
				}
				// the sun's disc through the air towards it, in the sky's tone (its 30 times the
				// transmittance, mapped as PhysicalSky maps it)
				float trans[3];
				_impl->sample(64, trans);
				for (int i = 0; i < 3; i++)
					_impl->sunColour[i] = 1.0f - std::exp(-30.0f * trans[i] * 1.2f);
			}
			// at dawn and dusk (the sun under 12 degrees, all of it under 6): by day the haze's own
			env.fogTint[0] = sunTrue.x;
			env.fogTint[1] = sunTrue.y;
			env.fogTint[2] = sunTrue.z;
			// (all of it with the sun within 2 degrees of the horizon, none from 7 up: higher, the
			// sky's bright glow round the sun spread over the whole fogged land and sea, a white
			// sheet, the play test of 2026-11-09)
			const float low = 1.0f - std::clamp((sunTrue.y - 0.03f) / 0.1f, 0.0f, 1.0f);
			env.fogTint[3] = live * low;
			// (the disc as bright as the clouds let it: an overcast hides it)
			const float clear = 1.0f - 0.9f * cover * cover;
			for (int i = 0; i < 3; i++)
				env.fogSunColour[i] = _impl->sunColour[i] * clear;
			env.fogSunColour[3] = 1.0f;
			memcpy(env.fogHorizon, _impl->horizon, sizeof(env.fogHorizon));
			if (!_impl->tintHave)
				env.fogTint[3] = 0.0f; // (none until its sky samples have come)
		}
		else
			env.fogTint[3] = 0.0f;
	}
	else
		env.fogTint[3] = 0.0f;
	// the haze (the distance fog's colour, the horizon's, the far clouds'): the physical sky's
	// horizon, greyer and darker the more cloud (a storm's dark, a fog's pale: the clouds' light)
	// The user's own fog colour (RenderSettings::fogColourOverride) is the clear day's haze then,
	// turned grey and darker by the clouds the same way.
	env.hazeOn = clouds && env.skyLightValid;
	env.localFogColour[3] = 0.0f;
	if (env.hazeOn) {
		const float cover = std::clamp(std::max(env.cloudPreset.cover, env.cloudPreset.storm * 0.85f), 0.0f, 1.0f); // a storm: as dark as an overcast
		const float k = (1.0f - 0.5f * cover * cover) * (1.0f + (std::min(env.cloudPreset.light, 1.2f) - 1.0f) * cover);
		float base[3];
		if (g_renderSettings.fogColourOverride) {
			memcpy(base, g_renderSettings.fogColour, sizeof(base));
			const float l = 0.3f * base[0] + 0.59f * base[1] + 0.11f * base[2];
			for (int i = 0; i < 3; i++)
				base[i] += (l - base[i]) * 0.8f * cover * cover;
		}
		else
			memcpy(base, env.skyLight[1], sizeof(base)); // already grey by the cover
		// wkbai's day and night: as dark as the night's ambient (the map's fog is dimmed the same
		// way, EnvironmentView); the sky box's light, the haze's base, doesn't change with the clock
		const float* night = g_environment.active ? g_environment.sun.ambient : nullptr;
		for (int i = 0; i < 3; i++)
			env.hazeColour[i] = std::clamp(base[i] * k * (night ? night[i] : 1.0f), 0.0f, 1.0f);
	}
	if (!clouds && _impl->boxLightValid && _impl->physicalSun.y > -1.5f) {
		memcpy(env.skyLight, _impl->boxLight, sizeof(_impl->boxLight));
		env.skyLightLuminance = _impl->boxLuminance;
		_impl->physicalSun = Vector3(0, -2, 0);
	}
	// wkbai's night (the moon, the stars) and the weather's overcast over the sky box
	const EnvironmentView& ev = g_environment;
	auto smooth = [](float a, float b, float x) { const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f); return t * t * (3 - 2 * t); };
	// the night's sky (its air, the stars, the moon): with the Physical sky model by the true sun, 2
	// to 9 degrees under the horizon (by the clock's daylight, 0.8 with the sun 1 degree under,
	// the stars were out at sunset); else by the daylight
	const bool physicalNight = clouds && g_renderSettings.skyModel >= 1;
	const float night = !ev.active ? 0.0f : physicalNight ? smooth(-0.035f, -0.155f, ev.sunWorld.y)
		: std::clamp(1.0f - ev.sun.daylight, 0.0f, 1.0f);
	const float moonShows = night * smooth(-0.03f, 0.06f, ev.moonWorld.y);
	{
		static bool told = false;
		if (!told && moonShows > 0.5f) {
			told = true;
			printf("Night sky: the moon towards %.3f %.3f %.3f\n", ev.moonWorld.x, ev.moonWorld.y, ev.moonWorld.z);
		}
	}
	// The live sky for reflections (ShadowEnvironment::fogSky, FogBuffer.FogSky; the shaders'
	// SkyReflect): the physical sky as drawn, in 16 bearings at 4, 22 and 50 degrees up and at
	// the zenith, greyed and darkened by the clouds as the haze is, with the night's air (and the
	// moon's light in it). The Fresnel reflections of models, water and the ground had taken the
	// sky box's painted faces (a fixed blue, also at dusk and at night). 49 directions of the CPU
	// model, only when the sun, the moon, the clouds or the night changed (sky-fresnel,
	// 2026-11-10): no cube map, no ray tracing.
	env.fogSky[48][3] = 0.0f;
	g_cloudReflectOn = false;
	if (clouds) {
		Vector3 sunTrue = ev.active ? ev.sunWorld : env.sunDirection;
		sunTrue = sunTrue.sqlen3() > 0.01f ? sunTrue.normal() : Vector3(0.5f, 0.8f, 0.3f).normal();
		const auto& p = env.cloudPreset;
		const float cover = std::clamp(std::max(p.cover, p.storm * 0.85f), 0.0f, 1.0f);
		const float moonLight = moonShows * (ev.active ? ev.sun.moonLit : 1.0f);
		Impl& m = *_impl;
		if ((sunTrue - m.reflSun).sqlen3() > 1e-6f || std::abs(cover - m.reflCover) > 0.01f || std::abs(night - m.reflNight) > 0.01f
			|| std::abs(moonLight - m.reflMoonShows) > 0.02f || (moonLight > 0 && (ev.moonWorld - m.reflMoon).sqlen3() > 1e-4f)
			|| m.reflModel != g_renderSettings.skyModel || _impl->reflAirGen != s_atmAirGen) {
			_impl->reflAirGen = s_atmAirGen;
			m.reflSun = sunTrue;
			m.reflCover = cover;
			m.reflNight = night;
			m.reflMoonShows = moonLight;
			m.reflMoon = ev.moonWorld;
			m.reflModel = g_renderSettings.skyModel;
			m.reflPending = true;
			m.reflNeed = m.need();
		}
		if (m.reflPending && m.ready(m.reflNeed)) {
			m.reflPending = false;
			m.reflHave = true;
			const auto t0 = std::chrono::steady_clock::now();
			const float k = (1.0f - 0.5f * cover * cover) * (1.0f + (std::min(p.light, 1.2f) - 1.0f) * cover);
			// the clouds' own light: the sun's through the air (reddened at dawn and dusk; the
			// clouds high up see it a little longer than the ground), brightest towards the sun,
			// over a grey of the sky's light inside them. A deck lit orange from below at sunset
			// is what the water mirrors then, not a grey.
			float cloudSun[3];
			{
				float trans[3];
				m.sample(65, trans); // (towards the sun 0.015 higher)
				const float lit = std::clamp((sunTrue.y + 0.09f) / 0.08f, 0.0f, 1.0f);
				for (int i = 0; i < 3; i++)
					// (mapped softer than the sun's disc: the deck salmon and red at sunset, not yellow)
					cloudSun[i] = (1.0f - std::exp(-8.0f * trans[i])) * lit * (1.0f - 0.45f * cover * cover);
			}
			// (the same cloud colour per pixel of the water, with the cover where its mirror
			// ray meets the clouds: WaterCloudsAlong, RenderSettings::cloudReflections)
			for (int i = 0; i < 3; i++)
				m.reflClouds[i] = cloudSun[i] * 0.8f * (0.5f + 0.5f * k);
			m.reflClouds[3] = cover;
			m.reflClouds[4] = sunTrue.x;
			m.reflClouds[5] = sunTrue.y;
			m.reflClouds[6] = sunTrue.z;
			m.reflClouds[7] = 0.45f * (0.5f + 0.5f * k);
			auto one = [&](const Vector3& d, int index, float grey, float* v) {
				m.sample(index, v); // (the sky towards d: the sky samples)
				// (the sky's glow round the sun with the same soft knee as the haze's horizon)
				for (int i = 0; i < 3; i++)
					if (v[i] > 0.6f)
						v[i] = 0.6f + (v[i] - 0.6f) / (1.0f + (v[i] - 0.6f) / 0.25f);
				// the night's air (the sky shader's NightAir): blue, darker up, the moon's light
				const float h = std::max(d.y, 0.0f), sh = std::sqrt(h), mu = std::max(d.dot(ev.moonWorld), 0.0f);
				const float lo[3] = { 0.070f, 0.095f, 0.17f }, hi[3] = { 0.028f, 0.045f, 0.105f }, moon[3] = { 0.06f, 0.08f, 0.12f };
				for (int i = 0; i < 3; i++) {
					const float air = lo[i] + (hi[i] - lo[i]) * sh + moon[i] * moonLight * (0.35f + 0.65f * mu * mu) * (0.6f + 0.4f * (1 - h));
					v[i] = std::max(v[i], air * night);
				}
				// the clouds over it (more of them seen higher up): their sunlit colour (forward
				// scattering towards the sun) over the sky's grey inside them, darker the thicker
				const float l = 0.3f * v[0] + 0.59f * v[1] + 0.11f * v[2];
				// (the haze's darkening only half: the cloud shader's deck stays lit, a red and pink
				// one away from the low sun too, multiply scattered)
				const float sd = std::max(d.dot(sunTrue), 0.0f), fwd = 0.6f + 0.4f * sd * sd + 0.3f * std::pow(sd, 8.0f);
				// under a closed deck the low sky darker than overhead (the CIE standard overcast
				// sky: (1 + 2 sin(elevation)) / 3 of the zenith's; here toward 0.62 at the horizon,
				// the haze under the deck lit by it too), brighter again over snow; broken cloud as
				// it was (with the air's fog on: the haze-fog-weather concept, 2026-12-14). Towards a
				// low sun a thinner deck stays bright (the watery patch round it, the bright edge of
				// the deck: the CIE law is a thick deck's, the sun's place unknown); a storm's or a
				// heavy deck dark all round (the user's point, 2026-12-14)
				const float thin = 1.0f - std::clamp(std::max(p.storm, p.density - 0.6f), 0.0f, 1.0f);
				const float towardSun = std::pow(sd, 4.0f) * thin;
				const float overcastLow = (g_renderSettings.airFog && ev.air.on) ? (1.0f - 0.38f * smoothBand(0.6f, 1.0f, cover) * (1.0f - std::clamp(d.y * 4.0f, 0.0f, 1.0f)) * (1.0f - towardSun))
					* (1.0f + 0.35f * std::clamp(ev.snowCover, 0.0f, 1.0f) * (1.0f - std::clamp(d.y * 4.0f, 0.0f, 1.0f))) : 1.0f;
				for (int i = 0; i < 3; i++) {
					const float cloud = ((l + v[i]) * 0.45f + cloudSun[i] * fwd * 0.8f) * (0.5f + 0.5f * k) * overcastLow;
					v[i] = std::clamp(v[i] + (cloud - v[i]) * grey * cover, 0.0f, 1.0f);
				}
				v[3] = 0.0f;
			};
			const float ce[3] = { 0.99756f, 0.92718f, 0.64279f }, se[3] = { 0.06976f, 0.37461f, 0.76604f }, grey[3] = { 0.5f, 0.7f, 0.85f };
			for (int r = 0; r < 3; r++)
				for (int b = 0; b < 16; b++) {
					const float a = b * 6.2831853f / 16;
					one(Vector3(std::cos(a) * ce[r], se[r], std::sin(a) * ce[r]), 66 + r * 16 + b, grey[r], m.reflSky[r * 16 + b]);
				}
			one(Vector3(0, 1, 0), 114, 0.8f, m.reflSky[48]);
			static int told = 0;
			if (told < 3) {
				told++;
				const float us = std::chrono::duration<float, std::micro>(std::chrono::steady_clock::now() - t0).count();
				printf("Sky reflections: 49 directions (sky samples) in %.0f us; zenith %.2f %.2f %.2f, horizon %.2f %.2f %.2f (sun %.3f up, cover %.2f, night %.2f)\n",
					us, m.reflSky[48][0], m.reflSky[48][1], m.reflSky[48][2], m.reflSky[0][0], m.reflSky[0][1], m.reflSky[0][2], sunTrue.y, cover, night);
			}
		}
		memcpy(env.fogSky, m.reflSky, sizeof(m.reflSky));
		memcpy(g_cloudReflect, m.reflClouds, sizeof(m.reflClouds));
		g_cloudReflectOn = m.reflHave;
		// The haze (the sky's band over the horizon, the far clouds', the distance fog's): the sky
		// as drawn 4 degrees up, the mean all round (the reflections' lowest row: the physical sky
		// with the clouds' light over it, the more cloud the more of it; at night the night's air
		// with the moon's glow by its phase and height), so the low sky is as bright as the sky
		// above it and the sea's waterline under it: pale blue-white under fair clouds, a light
		// grey under an overcast, dark only in a storm and at night. It had been the sky box's
		// painted horizon light, greyed by the cover and dimmed by the ground's ambient, a darker
		// grey than the sky around it: the far clouds went into a flat grey band like a coming
		// storm, and under a clear sky the lowest band stayed grey (the user's play test 18 of
		// 17.9, 2026-12-13: "Why is every cloud in the distance SOOOO grey? and why is the haze
		// so grey?"). The user's own fog colour (fogColourOverride) stays as above.
		if (env.hazeOn && !g_renderSettings.fogColourOverride && m.reflHave) {
			float sky[3] = {};
			for (int b = 0; b < 16; b++)
				for (int i = 0; i < 3; i++)
					sky[i] += m.reflSky[b][i] / 16;
			// (by day its hue a pale blue-white at the same brightness: the model's sky 4 degrees
			// up is cyan, green as bright as blue, and the grade turned the band teal; the
			// haze's dust scatters every colour alike. At night the night air's blue as it is)
			const float l = 0.3f * sky[0] + 0.59f * sky[1] + 0.11f * sky[2];
			const float pale[3] = { 0.9f, 0.97f, 1.08f }, w = 0.6f * (1.0f - night);
			for (int i = 0; i < 3; i++)
				env.hazeColour[i] = std::clamp(sky[i] + (l * pale[i] - sky[i]) * w, 0.0f, 1.0f);
			// With the air's fog, in rain the haze is the rain's grey under the deck: no blue in it
			// and darker the heavier the rain (a snowfall's stays light). The low sky's light-blue
			// grey had turned a downpour into a bright mist, the deck washed out with it (the
			// weather matrix of 2026-12-15; the user: heavy rain and a storm dark grey)
			const bool airHaze = g_renderSettings.airFog && g_environment.air.on;
			// (by how thick the air is: a downpour's full, a moderate rain's about half)
			const float rainGrey = airHaze ? std::clamp(g_environment.rainShown, 0.0f, 1.0f) * std::clamp(g_environment.air.hazeBeta * 1000.0f / 2.5f, 0.0f, 1.0f) : 0.0f;
			// (a snowfall's as grey, not darker: the clear sky's blue had shown in it, the low sky's
			// colour the haze takes, and the falling snow veiled the deck in sky blue)
			// (the grey by how much rain or snow is falling alone, not by the air's thickness as well:
			// a light snowfall's thin air had left the haze half sky blue)
			float grey = 0.0f;
			if (airHaze) {
				const float sn = g_environment.snowShown > g_environment.rainShown ? g_environment.snowShown : g_environment.rainShown;
				grey = sn < 0.0f ? 0.0f : sn > 1.0f ? 1.0f : sn; // (std::max/clamp here: the compiler's C1001)
			}
			const float nightNow = night;
			auto rainy = [grey, rainGrey, nightNow](float* c) {
				if (grey <= 0.0f)
					return;
				const float y = 0.3f * c[0] + 0.59f * c[1] + 0.11f * c[2];
				const float dim = 1.0f - 0.38f * rainGrey * (1.0f - nightNow);
				for (int i = 0; i < 3; i++)
					c[i] = (c[i] + (y - c[i]) * 0.9f * grey) * dim;
			};
			rainy(env.hazeColour);
			// With the air's fog (AirFog.h) the haze's colour by the bearing all day (FogTintDir):
			// the same sky 4 degrees up, by the bearing (brighter towards the sun, the clouds' light
			// where they are), into the dawn's and dusk's own table (the physical sky 2 degrees up,
			// the sunrise's orange) as the sun goes low. The haze had been one colour all round by
			// day (the user's play test 18 of 17.9, 2026-12-14). The sun's disc in it only at dawn
			// and dusk, as before.
			if (airHaze) {
				const float dusk = env.fogTint[3];
				for (int k = 0; k < 32; k++) {
					// (the reflections' 16 bearings at 4 degrees, the same angle convention)
					const int b0 = (k >> 1) & 15, b1 = (b0 + 1) & 15;
					const float f = (k & 1) ? 0.5f : 0.0f;
					float* h = env.fogHorizon[k];
					for (int i = 0; i < 3; i++) {
						const float v = m.reflSky[b0][i] + (m.reflSky[b1][i] - m.reflSky[b0][i]) * f;
						const float lv = 0.3f * m.reflSky[b0][0] + 0.59f * m.reflSky[b0][1] + 0.11f * m.reflSky[b0][2];
						const float day = std::clamp(v + (lv * pale[i] - v) * w, 0.0f, 1.0f);
						h[i] = day + ((dusk > 0.0f ? _impl->horizon[k][i] : day) - day) * dusk;
					}
					rainy(h);
					h[3] = 0.0f;
				}
				// the local fog's own colour at dawn and dusk (AirFog.h, LocalFogTint): the light of
				// the whole sky on level ground (the rows at 4, 22 and 50 degrees and the zenith by
				// their share of it), most of the way to a grey-blue: the droplets scatter every
				// colour alike, and the sky's light mixes in the fog. As bright as the haze away from the sun
				float body[3] = {};
				for (int i = 0; i < 3; i++) {
					static const float SHARE[3] = { 0.05f, 0.295f, 0.538f };
					for (int r = 0; r < 3; r++)
						for (int b = 0; b < 16; b++)
							body[i] += m.reflSky[r * 16 + b][i] * SHARE[r] / 16;
					body[i] += m.reflSky[48][i] * 0.117f;
				}
				const float bodyL = 0.3f * body[0] + 0.59f * body[1] + 0.11f * body[2];
				static const float COOL[3] = { 0.86f, 0.97f, 1.16f };
				for (int i = 0; i < 3; i++)
					env.localFogColour[i] = std::clamp(1.12f * (body[i] + (bodyL * COOL[i] - body[i]) * 0.6f), 0.0f, 1.0f);
				rainy(env.localFogColour);
				env.localFogColour[3] = dusk;
				for (int i = 0; i < 3; i++)
					env.fogSunColour[i] *= dusk;
				const Vector3 st = ev.active ? ev.sunWorld : env.sunDirection.normal();
				env.fogTint[0] = st.x;
				env.fogTint[1] = st.y;
				env.fogTint[2] = st.z;
				env.fogTint[3] = 1.0f;
			}
			// a lightning flash in the haze and the rain: blue-white, most towards where it is, less
			// far off; at night far more than by day (the air under a storm's lit cloud stayed black)
			const bool inside = ev.cloudGlow > ev.lightningFlash;
			const float lit = inside ? 0.6f * ev.cloudGlow : ev.lightningFlash;
			if (ev.active && lit > 0.0f) {
				const Vector3& at = inside ? ev.cloudGlowPos : ev.lightningPos;
				const float dx = at.x - _impl->camera->position.x, dz = at.z - _impl->camera->position.z;
				const float away = std::max(std::sqrt(dx * dx + dz * dz), 1.0f);
				const float s = lit * (0.2f + 0.8f * night) * std::exp(-away / 2500.0f);
				const float blue[3] = { 0.50f, 0.62f, 1.0f };
				auto add = [&](float* c, float towards) { // (towards: the cosine to the strike's bearing)
					const float a = s * (0.09f + 0.24f * std::exp((towards - 1.0f) * 4.0f));
					for (int i = 0; i < 3; i++)
						c[i] = std::min(c[i] + blue[i] * a, 1.0f);
				};
				add(env.hazeColour, 0.3f); // (one colour all round: a middling share)
				add(env.localFogColour, 0.3f);
				if (airHaze)
					for (int k = 0; k < 32; k++) {
						const float a = k * 6.2831853f / 32;
						add(env.fogHorizon[k], (std::cos(a) * dx + std::sin(a) * dz) / away);
					}
				for (int r = 0; r < 3; r++) // (the sky the water mirrors)
					for (int b = 0; b < 16; b++) {
						const float a = b * 6.2831853f / 16;
						add(env.fogSky[r * 16 + b], (std::cos(a) * dx + std::sin(a) * dz) / away);
					}
			}
		}
		// the ground below the horizon: the sky light's (the box's below or the horizon's half),
		// as dark as the night's ambient
		for (int i = 0; i < 3; i++)
			env.fogSky[49][i] = env.skyLightValid ? env.skyLight[2][i] * (ev.active ? ev.sun.ambient[i] : 1.0f) : m.reflSky[0][i] * 0.5f;
		env.fogSky[48][3] = m.reflHave ? 1.0f : 0.0f; // (none until its sky samples have come)
	}
	// the overcast: with the weather's clouds (the seasons' or the cloudWeather setting's), when
	// there are no volumetric ones in the sky (dynamicClouds below 3; the shader takes how much
	// from the cover over each point, so a front shows): a grey of the sky box's own light, darker
	// the heavier the cloud (as the haze: the clouds' light), and at night
	float overcast[4] = {};
	if (!clouds && _impl->boxLightValid && (env.cloudWeatherKind >= 0 || (env.cloudGameWeather >= 0 ? env.cloudGameWeather : g_renderSettings.cloudWeather) > 0)) {
		const auto& p = env.cloudPreset;
		const float cover = std::clamp(std::max(p.cover, p.storm * 0.85f), 0.0f, 1.0f);
		const float k = (1.0f - 0.45f * cover * cover) * (1.0f + (std::min(p.light, 1.2f) - 1.0f) * cover);
		const float* bl = _impl->boxLight[0];
		const float lum = 0.299f * bl[0] + 0.587f * bl[1] + 0.114f * bl[2];
		const float tint[3] = { 0.97f, 1.0f, 1.04f };
		for (int i = 0; i < 3; i++)
			overcast[i] = std::clamp(lum * 1.05f * k * tint[i] * (ev.active ? ev.sun.ambient[i] : 1.0f), 0.0f, 1.0f);
		overcast[3] = 1.0f;
	}
	const float screenHeight = (float)_impl->dgfx->CurrentColorTarget()->GetTexture()->GetDesc().Height;
	const bool physicalModel = clouds && g_renderSettings.skyModel >= 1;
	// (the drawn sky's multiple scattering read as stored: AtmParams.msRows; on by default,
	// false only to compare with the old swapped read)
	static const bool skyMultiScatterFix = g_settings.value<bool>("skyMultiScatterFix", true);
	// the clouds' reuse between frames: from the last frame's picture, if there is one of this size and
	// the camera didn't jump (another place shown: nothing there to look up, all from this frame)
	const TextureDesc sceneDesc = _impl->dgfx->CurrentColorTarget()->GetTexture()->GetDesc();
	const uint64_t frameNow = _impl->dgfx->FrameIndex();
	_impl->reuse = clouds && g_renderSettings.cloudReuse && cloudQuality >= 2;
	double drift[2];
	CloudDriftNow(drift);
	const Vector3 moved((float)(drift[0] - _impl->wasDrift[0]), 0.0f, (float)(drift[1] - _impl->wasDrift[1]));
	const bool haveWas = _impl->reuse && _impl->wasFrame != 0 && frameNow == _impl->wasFrame + 1 && !_impl->cloudTargetClear
		&& _impl->whole[0] && _impl->whole[0]->GetDesc().Width == sceneDesc.Width && _impl->whole[0]->GetDesc().Height == sceneDesc.Height
		&& (cam.position - _impl->wasAt).len3() < 300.0f && forward.dot(_impl->wasForward) > 0.7f && moved.len3() < 100.0f;
	const Vector3 wasAt = _impl->wasAt + moved;
	static const float TURN[4][2] = { { 0, 0 }, { 1, 1 }, { 1, 0 }, { 0, 1 } };
	const float* turn = TURN[frameNow % 4];
	const float data[80] = {
		forward.x, forward.y, forward.z, tanY * cam.aspect,
		right.x, right.y, right.z, tanY,
		up.x, up.y, up.z, screenHeight,
		// sky_front.tga faces +z (north) and sky_right.tga +x, as seen in the original
		0, 0, 1, 0,
		1, 0, 0, physicalModel ? 1.0f : 0.0f,
		_impl->sixFaces ? 1.0f : 0.0f, clouds ? 1.0f : 0.0f, (float)(_impl->dgfx->FrameIndex() % 64), (float)cloudQuality,
		// (the true sun: 0 without the clock, the sky then lit by the ground's sun, CloudSun)
		ev.active ? ev.sunWorld.x : 0.0f, ev.active ? ev.sunWorld.y : 0.0f, ev.active ? ev.sunWorld.z : 0.0f, night,
		ev.moonWorld.x, ev.moonWorld.y, ev.moonWorld.z, moonShows,
		ev.starX.x, ev.starX.y, ev.starX.z, ev.active ? ev.sun.moonLit : 1.0f,
		ev.starY.x, ev.starY.y, ev.starY.z, (float)std::clamp(g_renderSettings.cloudDetail, 0, 4),
		ev.starZ.x, ev.starZ.y, ev.starZ.z, 0,
		overcast[0], overcast[1], overcast[2], overcast[3],
		env.giAlbedoRegion[0], env.giAlbedoRegion[1], env.giAlbedoRegion[2], env.giAlbedoRegion[3],
		s_atmAir.mie, s_atmAir.invH, skyMultiScatterFix ? 1.0f : 0.0f, 0,
		s_atmAir.ext[0], s_atmAir.ext[1], s_atmAir.ext[2], 0,
		_impl->wasForward.x, _impl->wasForward.y, _impl->wasForward.z, _impl->wasTanX,
		_impl->wasRight.x, _impl->wasRight.y, _impl->wasRight.z, _impl->wasTanY,
		_impl->wasUp.x, _impl->wasUp.y, _impl->wasUp.z, haveWas ? (ev.active && std::max(ev.cloudGlow, ev.lightningFlash) > 0.0f ? 2.0f : 1.0f) : 0.0f,
		wasAt.x, wasAt.y, wasAt.z, _impl->reuse ? 1.0f : 0.0f,
		(float)sceneDesc.Width, (float)sceneDesc.Height, turn[0], turn[1],
	};
	static_assert(sizeof(data) == 320, "the sky buffer's size");
	_impl->wasForward = forward;
	_impl->wasRight = right;
	_impl->wasUp = up;
	_impl->wasAt = cam.position;
	_impl->wasTanX = tanY * cam.aspect;
	_impl->wasTanY = tanY;
	_impl->wasDrift[0] = drift[0];
	_impl->wasDrift[1] = drift[1];
	// (mapped only now: the sky samples' pass may run above, at the first request)
	void* mapped = nullptr;
	ctx->MapBuffer(_impl->skyBuffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
	memcpy(mapped, data, sizeof(data));
	ctx->UnmapBuffer(_impl->skyBuffer, MAP_WRITE);
	// a request for the sky samples a block is waiting for (Impl::issueSamples)
	if (_impl->needIssue && !_impl->issuedThisFrame)
		_impl->issueSamples(ctx, false, sampleSunA, sampleSunB);

	_impl->cloudsOn = clouds;
	_impl->cloudDivisor = cloudDivisor;
	_impl->drawReady = true;
}

void DiligentSkyRenderer::draw()
{
	if (!_impl->drawReady)
		return;
	_impl->drawReady = false;
	IDeviceContext* ctx = _impl->dgfx->ctx;
	auto& env = _impl->dgfx->shadows;
	const bool clouds = _impl->cloudsOn;
	const Uint32 cloudDivisor = _impl->cloudDivisor;
	_impl->cloudsDrawn = false;
	if (clouds) {
		const TextureDesc scene = _impl->dgfx->CurrentColorTarget()->GetTexture()->GetDesc();
		{
			// the ground's maps (baked again when the tiles change: bound again when they are new)
			if (env.giAlbedo && env.cloudWater && (_impl->boundGround != env.giAlbedo.RawPtr() || _impl->boundWater != env.cloudWater.RawPtr())) {
				_impl->cloudSrb->GetVariableByName(SHADER_TYPE_PIXEL, "cloudGround")->Set(env.giAlbedo->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE), SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
				_impl->cloudSrb->GetVariableByName(SHADER_TYPE_PIXEL, "cloudWaterTex")->Set(env.cloudWater->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE), SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
				_impl->boundGround = env.giAlbedo.RawPtr();
				_impl->boundWater = env.cloudWater.RawPtr();
			}
			// (what stands before the sky, from the depth pre-pass, where it has the scene's size)
			ITextureView* depth = env.lightingDepth;
			if (depth && (depth->GetTexture()->GetDesc().Width != scene.Width || depth->GetTexture()->GetDesc().Height != scene.Height))
				depth = nullptr;
			_impl->cloudSrb->GetVariableByName(SHADER_TYPE_PIXEL, "tBefore")->Set(depth ? depth : _impl->dgfx->GetTextureView(nullptr), SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
			_impl->joinSrb->GetVariableByName(SHADER_TYPE_PIXEL, "tBefore")->Set(depth ? depth : _impl->dgfx->GetTextureView(nullptr), SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
		}
		_impl->drawCloudShadows(ctx);
		PROFILE_SCOPE("Clouds");
		const Uint32 w = std::max(1u, (scene.Width + cloudDivisor - 1) / cloudDivisor), h = std::max(1u, (scene.Height + cloudDivisor - 1) / cloudDivisor);
		if (_impl->reuse) {
			_impl->makeReuseTargets(w, h);
			_impl->cloudTarget.Release();
		}
		else if (_impl->whole[0]) {
			_impl->quarter.Release();
			_impl->quarterDist.Release();
			for (int i = 0; i < 2; i++) {
				_impl->whole[i].Release();
				_impl->wholeDist[i].Release();
			}
			_impl->wasFrame = 0;
		}
		if (!_impl->reuse && (!_impl->cloudTarget || _impl->cloudTarget->GetDesc().Width != w || _impl->cloudTarget->GetDesc().Height != h)) {
			TextureDesc td;
			td.Name = "Sky clouds";
			td.Type = RESOURCE_DIM_TEX_2D;
			td.Width = w;
			td.Height = h;
			td.Format = TEX_FORMAT_RGBA16_FLOAT;
			td.BindFlags = BIND_RENDER_TARGET | BIND_SHADER_RESOURCE;
			td.ClearValue.Format = td.Format;
			td.ClearValue.Color[3] = 1.0f; // (no cloud, below)
			_impl->cloudTarget.Release();
			_impl->dgfx->device->CreateTexture(td, nullptr, &_impl->cloudTarget);
			_impl->cloudTargetClear = false;
		}
		// No cloud anywhere: no cover (CloudDensity finds none below 0.002, the cover ramps by 12
		// times its amount), nor ahead of a front on its way (the old weather, cloudFrom: stale
		// without one, the shaders don't read it then), no storm left; and no rain, snow
		// or fog in the air, whose veil over the sky's gaps the march draws too. The march through
		// the empty sky left out, the target cleared once to what it would have given (a clear sky
		// had paid for the whole search). As the cloud buffer has it: UpdateCloudBuffer set both
		const auto noCover = [](const auto& w) { return w.cover < 1.5e-4f && w.storm < 1e-3f; };
		const float veil = std::max({ g_environment.rainShown, g_environment.snowShown, g_environment.fog });
		const bool noClouds = noCover(env.cloudTo) && (!env.frontActive || noCover(env.cloudFrom)) && env.stormLife <= 0.0f && veil < 1e-3f;
		const auto target = [](ITexture* t) { return t->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET); };
		if (_impl->reuse && (!noClouds || !_impl->cloudTargetClear)) {
			const int was = _impl->wasNow, now = 1 - was;
			ITextureView* whole[2] = { target(_impl->whole[now]), target(_impl->wholeDist[now]) };
			if (noClouds) {
				const float none[4] = { 0, 0, 0, 1 }, far[4] = { 9000, 0, 0, 0 };
				ctx->SetRenderTargets(2, whole, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->ClearRenderTarget(whole[0], none, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->ClearRenderTarget(whole[1], far, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			}
			else {
				// (the last frame's targets off first: what they were bound to is read now)
				ITextureView* part[2] = { target(_impl->quarter), target(_impl->quarterDist) };
				ctx->SetRenderTargets(2, part, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->SetViewports(1, nullptr, 0, 0);
				ctx->SetPipelineState(_impl->quarterPipeline);
				ctx->CommitShaderResources(_impl->cloudSrb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
				ctx->SetRenderTargets(2, whole, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->SetViewports(1, nullptr, 0, 0);
				const std::pair<const char*, ITexture*> reads[] = { { "tQuarter", _impl->quarter }, { "tQuarterDist", _impl->quarterDist },
					{ "tWas", _impl->whole[was] }, { "tWasDist", _impl->wholeDist[was] } };
				for (const auto& r : reads)
					_impl->joinSrb->GetVariableByName(SHADER_TYPE_PIXEL, r.first)->Set(r.second->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE), SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
				ctx->SetPipelineState(_impl->joinPipeline);
				ctx->CommitShaderResources(_impl->joinSrb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
			}
			_impl->wasNow = now;
			_impl->wasFrame = _impl->dgfx->FrameIndex();
			_impl->cloudTargetClear = noClouds;
			_impl->dgfx->RestoreRenderTargets();
		}
		else if (!_impl->reuse && (!noClouds || !_impl->cloudTargetClear)) {
			ITextureView* rtv = _impl->cloudTarget->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
			ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			ctx->SetViewports(1, nullptr, 0, 0);
			if (noClouds) {
				const float none[4] = { 0, 0, 0, 1 };
				ctx->ClearRenderTarget(rtv, none, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			}
			else {
				ctx->SetPipelineState(_impl->cloudPipeline);
				ctx->CommitShaderResources(_impl->cloudSrb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
			}
			_impl->cloudTargetClear = noClouds;
			_impl->dgfx->RestoreRenderTargets();
		}
		_impl->cloudsDrawn = !noClouds;
	}
	else if (!_impl->cloudTarget && !_impl->whole[0]) {
		// a 1 x 1 target bound while the clouds are off
		TextureDesc td;
		td.Name = "Sky clouds";
		td.Type = RESOURCE_DIM_TEX_2D;
		td.Width = td.Height = 1;
		td.Format = TEX_FORMAT_RGBA16_FLOAT;
		td.BindFlags = BIND_RENDER_TARGET | BIND_SHADER_RESOURCE;
		_impl->dgfx->device->CreateTexture(td, nullptr, &_impl->cloudTarget);
	}
	// (ALLOW_OVERWRITE: a variable that already holds a texture ignores a new one without it (Diligent),
	// and the sky kept compositing the old target, frozen on its last frame: the clouds stuck to the
	// camera after the scene's size changed (the upscaling, the cloud quality, the window) until the
	// level was loaded again. Each frame: with the reuse the two whole pictures take turns)
	_impl->srb->GetVariableByName(SHADER_TYPE_PIXEL, "tClouds")->Set((_impl->whole[0] ? _impl->whole[_impl->wasNow] : _impl->cloudTarget)->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE),
		SET_SHADER_RESOURCE_FLAG_ALLOW_OVERWRITE);
	PROFILE_SCOPE("Sky");
	ctx->SetPipelineState(_impl->pipeline);
	ctx->CommitShaderResources(_impl->srb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
}

// Clouds from above (RenderSettings::cloudsFromAbove, or a script's hold): the clouds below the
// horizon over the finished land, while the camera is above the lowest cloud base. After draw(), into
// the scene's picture as it is bound.
void DiligentSkyRenderer::drawOver()
{
	if (!_impl->cloudsDrawn || !_impl->cloudOverPipeline || !g_renderSettings.cloudsAbove())
		return;
	const auto& env = _impl->dgfx->shadows;
	float base = env.cloudTo.base;
	if (env.frontActive)
		base = std::min(base, env.cloudFrom.base);
	if (env.stormLife > 0.0f)
		base = std::min(base, env.stormBase);
	// (the bases as the weather's presets have them; the air moves them by up to 150 units, UpdateCloudBuffer:
	// the shader finds none where the camera is under the true base)
	if (_impl->camera->position.y < base - 160.0f)
		return;
	PROFILE_SCOPE("Clouds over the land");
	IDeviceContext* ctx = _impl->dgfx->ctx;
	ctx->SetPipelineState(_impl->cloudOverPipeline);
	ctx->CommitShaderResources(_impl->cloudSrb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
}
