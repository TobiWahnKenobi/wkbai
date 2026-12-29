// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

// Port of the former D3D11EnhancedSceneRenderer to Diligent. The shader and the batching (instances of
// one model and material, up to 16 per draw, split on animation frame, colour and flags) are
// the same. Normals are still packed as 10:10:10:2, but unpacked in the vertex shader because
// Diligent has no such vertex format.

#include "AirFog.h"
#include "DiligentEnhancedSceneRenderer.h"
#include "ShaderCache.h"
#include "../util/LoadingProgress.h"
#include "../util/FrameStats.h"
#include <thread>
#include <array>
#include <mutex>
#include <atomic>
#include "renderer_diligent.h"
#include "DiligentClouds.h"
#include "DiligentGI.h"
#include "DiligentRayShadows.h"
#include "Forest.h"
#include "TreeWind.h"
#include "GpuProfiler.h"
#include <unordered_set>
#include "../Model.h"
#include "../scene.h"
#include "../file.h"
#include "bitmap.h"
#include "TextureCache.h"
#include "../Camera.h"
#include "../util/util.h"
#include "../settings.h"
#include "RenderSettings.h"
#include "TeamEmblems.h"
#include "../Environment.h"
#include "../Wind.h"
#include <nlohmann/json.hpp>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <chrono>
#include <iterator>
#include <map>
#include <set>
#include <tuple>
#include <vector>

using namespace Diligent;

static constexpr uint32_t Vec3ToR10G10B10A2(const Vector3& vec) {
	uint32_t res = (uint32_t)(vec.x * 1023.0f);
	res |= (uint32_t)(vec.y * 1023.0f) << 10;
	res |= (uint32_t)(vec.z * 1023.0f) << 20;
	return res;
}
static constexpr uint32_t NormalToR10G10B10A2(const Vector3& vec) {
	return Vec3ToR10G10B10A2((vec + Vector3(1, 1, 1)) * 0.5f);
}

static const char esShaderCode[] = R"---(
Texture2D inpTexture;
Texture2D normalMap; // override packs: <texture>_normal (tangent space, +z out), else flat with alpha 0 (derive)
Texture2D ormMap;    // override packs: <texture>_orm (occlusion, roughness, metalness), else 1, 0.65, 0
// override packs: <texture>_emissive, the light the surface gives off (any model: buildings,
// units, trees, props): rgb its colour and strength, alpha when: 0 always (embers, runes),
// 1 only at night (windows, lanterns), between them both; else black
Texture2D emissiveMap;
// override packs: <texture>_height, the relief for parallax occlusion mapping: 1 is the surface,
// 0 lies POM_RANGE (metres) below it; else a 1x1 default, which turns it off
Texture2D heightMap;
// the light through the surface (LeafThrough): glTF's diffuseTransmissionTexture (the share in
// its alpha) or the override packs' <texture>_transmission (in its red: white lets the light
// through, black none); else a 1x1 white (TeamMaterial.w says which)
Texture2D transmissionMap;
// override packs: <texture>_subsurface, skin (SkinShare): red where it is skin, green its thin
// parts the light comes through (ears, nostrils, fingers); else a 1x1 default (unread)
Texture2D subsurfaceMap;
SamplerState inpSampler;
Texture2D cloudTexture;
SamplerState cloudSampler;

cbuffer TransformBuffer
{
	matrix Transform;
};

cbuffer FogBuffer
{
	float4 FogColor;
	float FogStartDist;
	float FogEndDist;
	float HdrLook;    // 2 the scene (the light before the curve, into the float target), 1 the back buffer
	float HdrContrast; // the HDR look's filmic contrast (LookCurve): 0 none (night) to 1 (day)
	float4 FogCamera; // camera position: the fog grows with the distance to it, as in the original
	float4 Grade; // exposure, brightness, contrast, saturation
	float4 EdgeFog; // playable area width and depth, edge fog start and opaque distance outside it
	float4 LightMasks; // the depth pre-pass's: ray-traced shadows on, ambient occlusion strength, a pixel's size
	float4 FogSun;        // the haze's tint (DiligentSkyRenderer): towards the true sun (unit), its weight (0 off)
	float4 FogSunColour;  // the sun's disc through the air (rgb, the sky's tone), its glow's strength
	float4 FogHorizon[32]; // the sky's colour 2 degrees up, by the bearing (atan2(z, x), 32 steps from 0)
	float4 FogSky[50];     // the live sky for reflections (SkyReflect): 16 bearings at 4, 22, 50 degrees up, the zenith (w: 1 on), the ground below
	float4 FarGround; // Extend map's ground beyond its last ring (w: on)
	float4 FarLand;
	float4 FarArea;   // the playable area's width and depth, how far outside it the near ring ends, the far clip
	float4 FarSun;    // the sun's direction (unit)
)---" WKB_AIR_FOG_FIELDS R"---(
};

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
float3 LocalFogTint(float3 haze, float3 v); // (AirFog.h)
float3 FogTint(float3 worldPos)
{
	const float3 v = worldPos - FogCamera.xyz;
	return LocalFogTint(FogTintDir(v), v);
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
	// (straight up or down the bearing is undefined: atan2(0, 0) is NaN on the GPU)
	float b = abs(d.x) + abs(d.z) > 1e-6 ? frac(atan2(d.z, d.x) / 6.2831853 + 1) * 16 : 0;
	float3 low = SkyRing(0, b);
	if (d.y <= 0.0698) // (4 degrees)
		return lerp(low, FogSky[49].rgb, saturate(-d.y * 3));
	float e = asin(min(d.y, 1)) * 57.29578;   // (a normalized straight up may come out a hair over 1: NaN)
	if (e < 22)
		return lerp(low, SkyRing(1, b), (e - 4) / 18);
	if (e < 50)
		return lerp(SkyRing(1, b), SkyRing(2, b), (e - 22) / 28);
	return lerp(SkyRing(2, b), FogSky[48].rgb, (e - 50) / 40);
}


// The depth pre-pass's masks at a pixel (DiligentGfx::FinishLightingPrepass): the ray-traced
// shadows' (on the sun's light; 1 sunlit) and the ambient occlusion (on the ambient light; half
// size, four bilinear taps as the composite took them; 1 open)
Texture2D<float> lightRtMask;
// Extend map's terrain shadows (the terrain renderer's horizons over the copy's vertices; white:
// none): the objects stand in the far land's shadows as the ground does (a tree had stayed in
// the low sun while the ground round it lay in a hill's shadow, the play test of 2026-11-13)
Texture2D farHorizonA;
Texture2D farHorizonB;
float TerrainHorizonShadow(float3 world)
{
	if (FarGround.w == 0 || FarArea.z <= 0)
		return 1;
	float e = FarArea.z / 5;
	float2 g = world.xz / 5 + e;
	float2 uv = (g + 0.5) / (FarArea.xy / 5 + 2 * e + 1);
	float4 a = farHorizonA.SampleLevel(inpSampler, uv, 0) * 255, b = farHorizonB.SampleLevel(inpSampler, uv, 0) * 255;
	if (a.x > 254.5)
		return 1;
	float az = atan2(FarSun.z, FarSun.x) / 0.78539816;
	az = az < 0 ? az + 8 : az;
	uint i0 = (uint)floor(az) & 7, i1 = (i0 + 1) & 7;
	float t = frac(az);
	float h[8] = { a.x, a.y, a.z, a.w, b.x, b.y, b.z, b.w };
	float horizon = lerp(h[i0], h[i1], t) / 254.0 * 1.5707963;
	float sun = asin(clamp(FarSun.y, -1, 1));
	return smoothstep(horizon - 0.035, horizon + 0.035, sun);
}
Texture2D<float> lightAoMask;
SamplerState lightMaskSampler;
float RtSunMask(float4 pos)
{
	return LightMasks.x != 0 ? lightRtMask.Load(int3(pos.xy, 0)) : 1;
}
float AoMask(float4 pos)
{
	if (LightMasks.y <= 0)
		return 1;
	float2 uv = pos.xy * LightMasks.zw, h = LightMasks.zw * 2;
	float ao = (lightAoMask.SampleLevel(lightMaskSampler, uv + float2(-h.x, -h.y), 0) + lightAoMask.SampleLevel(lightMaskSampler, uv + float2(h.x, -h.y), 0)
		+ lightAoMask.SampleLevel(lightMaskSampler, uv + float2(-h.x, h.y), 0) + lightAoMask.SampleLevel(lightMaskSampler, uv + float2(h.x, h.y), 0)) * 0.25;
	return lerp(1, ao, LightMasks.y);
}

// Fog of a world position: the distance fog, or the map-edge fog where that is stronger. The edge
// fog follows the signed distance to the playable area's border (negative inside; the larger of x
// and z, so that it follows the square band of the map's edge): it may start inside the playable
// area and is opaque before the map mesh ends.
)---" WKB_FOG_AMOUNT_HLSL WKB_LOCAL_FOG_TINT_HLSL R"---(

// Colour grading of the 3D scene (the settings window's exposure/brightness/contrast/saturation)
// The picture's curve: a filmic curve on the graded colour instead of clipping
// each channel at 1 (a channel over 1 cut off alone lost the colour's hue and saturation). The
// curve runs on the brightest channel and the others are scaled with it (the hue kept), in the
// display's own values (the scene is shaded and authored in them): a power toe under 0.2, a
// straight middle through mid-grey (0.46) with the contrast HdrContrast gives (slope 1.4 in
// bright daylight at the default; 1 at night and under heavy cloud, where the grade stays as it
// was), and from 0.75 an exponential shoulder that reaches white smoothly (1.0 -> 0.96 in full sun).
// (Slope 1.12 was hardly different from the composite's old S-curve, 1.5 began to clip the sand.) Near white the colour
// goes on towards white (the highlights' desaturation, as on film and in the eye).
// The HDR look off (RenderSettings::hdrLook, Original): no contrast (HdrContrast 0). (wkbai's own curve, no outside code.)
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
	c = max(c, 0);
	// (the scene, HdrLook 2: into the float target as it is, the curve in the composite; 1: what is
	// drawn into the back buffer after it, the panel's unit portrait)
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

// Linear lighting: the light summed in linear light.
// Lin: a display value (a texture's colour, a light's colour as tuned) to linear light, gamma 2.2;
// Unlin: back, at the shader's end (the scene target keeps display values). Both nothing for
// the panel's unit portrait (HdrLook 1), whose light is the plain sum of display values. (The sign kept: the grade's
// pushes may go below 0 in a channel, CastLightOn.)
bool LinearLight()
{
	return HdrLook > 1.5;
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
// shade keeps the sky's light as it is. For the portrait s itself.
float3 LinearSun(float3 s, float3 sky, float at, float top)
{
	return LinearLight() ? max(Lin(min(s * at + Unlin(sky), top)) - sky, 0) / at : s;
}

cbuffer SunBuffer
{
	float3 SunDirection;
	int BumpOn;
	float4 SunColour;
	float4 CloudParams; // UV offset, UV per world unit, on
	float4 MeshLighting; // ambient, diffuse factor, per-pixel lighting on, specular strength
	// the sky light (ShadowEnvironment::skyLight): above (w: on), at the horizon (w: the mean
	// brightness, which the ambient is divided by, so it keeps its strength), below
	float4 SkyUp;
	float4 SkyHorizon;
	float4 SkyDown; // (w: the snow on the models by their relief, Snow quality Ultra)
	// x: the strength of the normals derived from the albedo's brightness, for materials
	// without a <texture>_normal map (RenderSettings::modelDetailNormals; 0 = flat);
	// y: the snow lying on roofs and models, z: how wet they are, w: how dark the night is
	// (wkbai's weather and day and night, 0 when off: the emissive maps' night lights)
	float4 Material;
	float4 FireLightCount; // x: how many of FireLights are in use, y: the night's share of the windows' cast light,
	                       // z: the models' relief depth, times POM_RANGE (RenderSettings::pomModelsDepth),
	                       // w: the wet look's wetness (RenderSettings::wetSurfaces; 0 off)
	float4 FireLights[32]; // per light: position and radius, colour
	float4 Season; // wkbai's seasons: x autumn (the broadleaf trees' colours), y dryness (heat); 0 without;
	               // z the PBR debug view; w the parallax occlusion mapping (RenderSettings::pomModels: 0 off, 1 Low, 2 High)
	// the reflections on buildings and units (RenderSettings::modelReflections): this frame's
	// view-projection (the screen-space march), the frame before's (its colour); x: 0 off,
	// 1 screen-space, 2 and the ray-traced; y, z: the projection's P33, P43 (view z from the
	// depth); w: the frame (the march's noise)
	float4x4 ReflViewProj;
	float4x4 ReflPrevViewProj;
	float4 Reflect;
	// the trees in the wind (Wind.h, RenderSettings::windTrees; the entities with SEFLAG_WIND): xy
	// the lean (the way it blows times how far a crown 10 m up moves, m), z the sway clock (s), w 0
	// off, 1 sway, 2 sway and the leaves; WindPrev the same in the frame before (motion vectors)
	float4 WindBend;
	float4 WindPrev;
	// the trees (SEFLAG_WIND, VS_OUTPUT.Leaves.z): x the sun's light through the leaves
	// (RenderSettings::leafScattering: 0 off, 1 on)
	float4 Foliage;
};

// (the trees in the wind: WindDeform, TreeWind.h, put in front of this source)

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


cbuffer SceneBuffer
{
	uint VertexBase; // animated meshes: the material group's first vertex in a frame
};

// Animated meshes (DilAnim): the animation's packed key frames, the mesh's binding of its draw
// vertices to the animation's vertices, and the original's table of 256 normals
StructuredBuffer<uint> AnimKeys;
StructuredBuffer<uint> AnimBind;
StructuredBuffer<float> NormalTable;

// one axis of an animated vertex at a key
float AnimAxis(uint c, uint key, uint v)
{
	uint base = AnimKeys[1 + c] + key * AnimKeys[0];
	uint w = AnimKeys[base + 2 + v / 3];
	return asfloat(AnimKeys[base]) + asfloat(AnimKeys[base + 1]) * (((w >> (11 * (v % 3))) & 1023) / 1023.0);
}

// the instance's keys and blends (DilAnim::instanceWords)
struct AnimState
{
	uint3 key;
	float3 blend;
	uint normalKey;
	float normalBlend;
};

AnimState DecodeAnimState(uint4 anim)
{
	AnimState s;
	s.key = anim.xyz & 1023;
	s.blend = float3((anim.xyz >> 10) & 65535) / 65535.0;
	s.normalKey = (anim.x >> 26) | (((anim.y >> 26) & 15) << 6);
	s.normalBlend = (anim.z >> 26) / 63.0;
	return s;
}

// an animated vertex of the file at the instance's time
float3 AnimVertex(uint v, AnimState s)
{
	float3 p;
	[unroll] for (uint c = 0; c < 3; c++) {
		uint k2 = min(s.key[c] + 1, max(AnimKeys[4 + c], 1) - 1);
		p[c] = lerp(AnimAxis(c, s.key[c], v), AnimAxis(c, k2, v), s.blend[c]);
	}
	return p;
}

float3 TableNormal(uint key, uint n)
{
	uint w = AnimKeys[AnimKeys[7] + key * AnimKeys[8] + n / 4];
	uint i = (w >> (8 * (n % 4))) & 255;
	return float3(NormalTable[3 * i], NormalTable[3 * i + 1], NormalTable[3 * i + 2]);
}

// a bound position or normal (AnimBind's three words from b): directly the animation's, or a
// place in the frame of its triangle; rest when it has none (and when the model stands still)
float3 BoundAnim(uint b, AnimState s, bool normal, float3 rest)
{
	uint w0 = AnimBind[b], w1 = AnimBind[b + 1], w2 = AnimBind[b + 2];
	uint v0 = w0 & 0xFFFF, v1 = w0 >> 16, v2 = w1 & 0xFFFF;
	if ((AnimKeys[10] & 1) != 0 || v0 == 0xFFFF)
		return rest;
	if (v1 == 0xFFFF) {
		if (!normal)
			return v0 < AnimKeys[11] ? AnimVertex(v0, s) : rest;
		if (v0 >= AnimKeys[12] || AnimKeys[9] < 2)
			return rest;
		uint k2 = min(s.normalKey + 1, AnimKeys[9] - 1);
		return normalize(lerp(TableNormal(s.normalKey, v0), TableNormal(k2, v0), s.normalBlend));
	}
	if (max(v0, max(v1, v2)) >= AnimKeys[11])
		return rest;
	float3 p0 = AnimVertex(v0, s), e1 = AnimVertex(v1, s) - p0, e2 = AnimVertex(v2, s) - p0;
	float3 n = cross(e1, e2);
	n = dot(n, n) > 1e-20 ? normalize(n) : float3(0, 1, 0);
	float a = f16tof32(w1 >> 16), bb = f16tof32(w2 & 0xFFFF), c = f16tof32(w2 >> 16);
	float3 r = e1 * a + e2 * bb + n * c;
	return normal ? normalize(r) : p0 + r;
}

struct VS_OUTPUT
{
	float4 Pos : SV_POSITION;
	float3 Norm: NORMAL;
	float4 Color : COLOR0;
	float2 Texcoord : TEXCOORD0;
	float Fog : FOG;
	float3 WorldPos : TEXCOORD1;
	float4 Tint : TEXCOORD2; // rgb: the blocked/placeable tint, a: the cloud shadow
	// x 1: a field in winter (SEFLAG_FALLOW), drawn as bare soil; y 1: charred (SEFLAG_CHARRED);
	// z: how much the surface faces up (the world normal's y, for the snow: also on an unlit,
	// highlighted model, whose Norm is 0)
	float3 Fallow : TEXCOORD3;
	float4 Leaves : TEXCOORD4; // x 1: broadleaf (SEFLAG_LEAVES); y: the tree's own seed (from where it stands); z 1: a tree or bush (SEFLAG_WIND); w 1: dark (SEFLAG_DARK, a ruin: no emission)
	// the owner's team colour (TeamColours: the instance flags' bits 24-26) and the emblem's UVs
	// (Mesh::emblemUvs; outside 0..1 none), for the HD models' team materials (MaterialBuffer)
	nointerpolation uint Team : TEXCOORD5;
	float2 EmblemUV : TEXCOORD6;
};

// R10G10B10A2_UNORM
float3 UnpackNormal(uint p)
{
	return float3(p & 1023, (p >> 10) & 1023, (p >> 20) & 1023) / 1023.0;
}

// The instance transform comes in as its four columns (the D3D11 input layout had a
// float4x4 TRANSFORM input, which column-major packing fills by columns). Anim: the instance's
// first vertex in its key frame and in the next one, the blend between them, and its flags.
VS_OUTPUT Shade(float3 Pos, float3 Normal, float2 Texcoord, float2 EmblemUV, float4 T0, float4 T1, float4 T2, float4 T3, uint EntityFlags)
{
	float4x4 EntityTransform = transpose(float4x4(T0, T1, T2, T3));
	VS_OUTPUT output = (VS_OUTPUT)0;
	float4x4 trans = mul(EntityTransform, Transform);
	// (a tree in the wind: bent in its model space by its wind group, as its shadow, WindDeform)
	if ((EntityFlags & 1024) && WindBend.w > 0)
		Pos = WindDeform(Pos, (EntityFlags >> 11) & 31, WindBend);
	float3 bentWorld = mul(float4(Pos, 1), EntityTransform).xyz;
	output.Pos = mul(float4(Pos, 1), trans);
	if(EntityFlags & 1) {
		output.Norm = float3(0,0,0);
		output.Color = float4(1,1,1,1);
	}
	else {
		// The original's mesh lighting (docs/re/lighting.md): per vertex,
		// ambient + diffuse * max(N.L, 0), clamped, times the cloud shadow at the object's
		// position (which scales both terms), then multiplied with the texture.
		output.Norm = normalize(mul(float4(Normal * 2 - float3(1,1,1), 0), EntityTransform).xyz);
		float lambert = max(dot(output.Norm, normalize(SunDirection)), 0);
		float cloud = 1;
		if (CloudSun.w > 0) // the dynamic clouds' (RenderSettings::dynamicClouds)
			cloud = CloudShadow(EntityTransform[3].xyz);
		else if (CloudParams.w != 0)
			cloud = cloudTexture.SampleLevel(cloudSampler, EntityTransform[3].xz * CloudParams.z + CloudParams.xy, 0).r;
		if (SkyOccRegion.w != 0) {
			// the sky light (RenderSettings::skyGI): the ambient from the sky as much as the vertex
			// sees of it, the clouds only on the sun's light
			float3 wp = mul(float4(Pos, 1), EntityTransform).xyz;
			float vis = SkyVisibility(wp, true);
			// (and the light bounced off the ground and the roofs around, with the dynamic GI)
			output.Color = float4(min(MeshLighting.x * 1.15 * vis * SkyAmbient(output.Norm) + cloud * MeshLighting.y * SunColour.rgb * lambert
				+ BounceLight(wp, output.Norm, vis) + CastLight(DirectWindowLight(wp, output.Norm)), 1), 1);
		}
		else
			output.Color = float4(cloud * min(MeshLighting.x + MeshLighting.y * SunColour.rgb * lambert, 1), 1);
		output.Tint.a = cloud;
	}
	output.Tint.rgb = float3(1, 1, 1);
	// (y: charred 1; a tree still burning, the way there, bits 16-19 / 15)
	output.Fallow = float3((EntityFlags & 64) ? 1 : 0, (EntityFlags & 256) ? 1 : ((EntityFlags >> 16) & 15) / 15.0,
		normalize(mul(float4(Normal * 2 - float3(1,1,1), 0), EntityTransform).xyz).y);
	output.Leaves = float4((EntityFlags & 128) ? 1 : 0, frac(sin(dot(EntityTransform[3].xz, float2(12.9898, 78.233))) * 43758.5453), (EntityFlags & 1024) ? 1 : 0,
		(EntityFlags & (1u << 20)) ? 1 : 0);
	if (EntityFlags & 8) // SEFLAG_BLOCKED
		output.Tint.rgb *= float3(1.0, 0.25, 0.25);
	if (EntityFlags & 16) // SEFLAG_PLACEABLE
		output.Tint.rgb *= float3(0.35, 1.0, 0.35);
	output.Color.rgb *= output.Tint.rgb;
	output.Texcoord = Texcoord;
	output.Team = (EntityFlags >> 24) & 7;
	output.EmblemUV = EmblemUV;
	float3 worldPos = bentWorld;
	output.WorldPos = worldPos;
	output.Fog = FogAmount(worldPos, distance(worldPos, FogCamera.xyz));
	return output;
}

VS_OUTPUT VS(float3 Pos : ATTRIB0, uint Normal : ATTRIB1, float2 Texcoord : ATTRIB2,
	float4 T0 : ATTRIB3, float4 T1 : ATTRIB4, float4 T2 : ATTRIB5, float4 T3 : ATTRIB6, uint4 Anim : ATTRIB7, float2 EmblemUV : ATTRIB8)
{
	return Shade(Pos, UnpackNormal(Normal), Texcoord, EmblemUV, T0, T1, T2, T3, Anim.w);
}

// Every instance at its own key frame: drawn with base vertex 0, the vertex id counts within the
// material group (VertexBase is where the group starts in a frame)
// (the same inputs as a static mesh's: the rest pose's position and normal for the vertices the
// animation doesn't move)
VS_OUTPUT VS_Anim(float3 Pos : ATTRIB0, uint Normal : ATTRIB1, float2 Texcoord : ATTRIB2,
	float4 T0 : ATTRIB3, float4 T1 : ATTRIB4, float4 T2 : ATTRIB5, float4 T3 : ATTRIB6, uint4 Anim : ATTRIB7, float2 EmblemUV : ATTRIB8, uint VertexId : SV_VertexID)
{
	AnimState s = DecodeAnimState(Anim);
	uint b = (VertexBase + VertexId) * 6;
	float3 pos = BoundAnim(b, s, false, Pos);
	float3 nrm = BoundAnim(b + 3, s, true, UnpackNormal(Normal) * 2 - 1);
	return Shade(pos, nrm * 0.5 + 0.5, Texcoord, EmblemUV, T0, T1, T2, T3, Anim.w);
}

// The light on a model: the original's per vertex (Color), or with per-pixel lighting on
// (RenderSettings::modelLighting, the legacy adapter of PLAN.md's PBR step) the same ambient and
// sun term per pixel plus the sun's highlight of a dielectric surface (GGX, Schlick's Fresnel
// with F0 0.04, Smith's visibility). The original's textures have no roughness: a rough 0.65.
// The sky's colour towards a direction: between the horizon's and the zenith's (or the ground's)
float3 SkyColour(float3 d)
{
	return d.y >= 0 ? lerp(SkyHorizon.rgb, SkyUp.rgb, saturate(d.y)) : lerp(SkyHorizon.rgb, SkyDown.rgb, saturate(-d.y));
}

// The reflections on buildings and units, High and Ultra (RenderSettings::modelReflections,
// SunBuffer.Reflect): the depth pre-pass's depth of this frame, the frame before's colour (as
// drawn: graded), Ultra's ray-traced reflections (DiligentRayShadows::renderModelReflections,
// half size: rgb the frame before's colour where its ray hit a model, a 0 no hit, else 1 + how
// much of that colour is known)
Texture2D<float> reflDepth;
Texture2D reflPrevScene;
Texture2D reflRt;

// GradeColour undone (without its clipping): the frame before's colour as the light it was
float3 UngradeColour(float3 c)
{
	// (the HDR look's curve undone: LookCurve's inverse on the brightest channel; in the
	// scene, HdrLook 2, the frame before holds the light before the curve already)
	if (HdrLook < 1.5) {
		const float y = min(max(c.r, max(c.g, c.b)), 0.995);
		if (y > 1e-5) {
			const float s = 1 + 0.4 * HdrContrast, P = 0.46, X0 = 0.2, X1 = 0.75;
			const float y0 = P + s * (X0 - P), y1 = P + s * (X1 - P);
			const float m = y < y0 ? X0 * pow(y / y0, y0 / (s * X0)) : y < y1 ? P + (y - P) / s
				: X1 - (1 - y1) / s * log((1 - y) / (1 - y1));
			c *= m / y;
		}
	}
	c = (c - 0.5 - Grade.y) / max(Grade.z, 0.05) + 0.5;
	float lum = dot(c, float3(0.299, 0.587, 0.114));
	c = lum + (c - lum) / max(Grade.w, 0.05);
	return max(c / max(Grade.x, 0.05), 0);
}

float ReflViewZ(float d)
{
	return Reflect.z / (d - Reflect.y);
}

// where a world point is on this frame's screen (uv) and its view depth (z); w <= 0: behind
float3 ReflProject(float3 q, float4x4 viewProj)
{
	float4 c = mul(float4(q, 1), viewProj);
	if (c.w <= 0.05)
		return float3(-1, -1, 0);
	return float3(c.xy / c.w * float2(0.5, -0.5) + 0.5, c.w);
}

// The screen-space reflection from p along r: a march over this frame's depth (20 steps, each
// longer than the last, from a jittered start: the temporal anti-aliasing smooths the bands),
// the crossing refined by halving; the colour where that point was in the frame before. rgb its
// light, a how far it can be trusted (the screen's and the reach's edges fade it); a -1: none,
// rgb why (WKBAI_MODEL_DEBUG 12): red the ray left the screen, green it went behind a surface
// the depth can't see past, blue no place in the frame before, yellow nothing within its reach
float4 ScreenReflection(float3 p, float3 r, float2 pixel)
{
	float2 dsize;
	reflDepth.GetDimensions(dsize.x, dsize.y);
	const float noise = frac(52.9829189 * frac(dot(pixel + 5.588238 * fmod(Reflect.w, 64), float2(0.06711056, 0.00583715))));
	const float dist = distance(p, FogCamera.xyz);
	const float reach = 30 + dist * 0.5;
	const int STEPS = 20;
	float t = (0.12 + 0.002 * dist) * (0.6 + 0.8 * noise);
	const float growth = pow(reach / t, 1.0 / STEPS);
	float prevT = 0;
	[loop] for (int i = 0; i < STEPS; i++) {
		float3 s = ReflProject(p + r * t, ReflViewProj);
		if (s.z <= 0 || any(s.xy < 0) || any(s.xy > 1))
			return float4(1, 0, 0, -1); // (debug: why none, in rgb)
		float diff = s.z - ReflViewZ(reflDepth.Load(int3(s.xy * dsize, 0)));
		if (diff > 0) {
			// a crossing: in front of the surface there, or behind it (a thick object: no hit)
			if (diff > 0.6 + s.z * 0.02 + (t - prevT) * 1.5)
				return float4(0, 1, 0, -1);
			float a0 = prevT, a1 = t;
			[unroll] for (int j = 0; j < 5; j++) {
				float m = (a0 + a1) * 0.5;
				float3 sm = ReflProject(p + r * m, ReflViewProj);
				if (sm.z - ReflViewZ(reflDepth.Load(int3(saturate(sm.xy) * (dsize - 1), 0))) > 0)
					a1 = m;
				else
					a0 = m;
			}
			float3 hit = p + r * a1;
			float3 h = ReflProject(hit, ReflViewProj);
			float3 ph = ReflProject(hit, ReflPrevViewProj);
			if (ph.z <= 0 || any(ph.xy < 0) || any(ph.xy > 1))
				return float4(0, 0, 1, -1);
			float2 e = min(min(h.xy, 1 - h.xy), min(ph.xy, 1 - ph.xy));
			float trust = saturate(min(e.x, e.y) * 14) * saturate((reach - a1) / (reach * 0.3));
			return float4(UngradeColour(reflPrevScene.SampleLevel(lightMaskSampler, ph.xy, 0).rgb), trust);
		}
		prevT = t;
		t *= growth;
	}
	return float4(1, 1, 0, -1);
}

// What a reflection sees towards a direction: the live sky (by the clock and the weather) and
// the ground below it, else the sky box's colours, else the map's fog colour
float3 EnvColour(float3 d)
{
	if (FogSky[48].w != 0)
		return SkyReflect(d);
	if (SkyUp.w != 0)
		return SkyColour(d);
	return FogColor.rgb;
}

// The surface a pixel shows: its UV (moved by the parallax), the UV derivatives of the triangle
// itself (for mip selection and the tangent frame, so the relief's steps make no seams), and
// the relief's own shadow on the sun's light
static bool SurfReady = false;
static float2 SurfUV;
static float2 SurfDx;
static float2 SurfDy;
static float PomShadow;
// the relief's physical depth (metres of a height map's 0), and this frame's, scaled by the
// setting (PrepareSurface)
static const float POM_RANGE = 0.06;
static float PomRange;

// The HD models' atlases leave the gaps between their UV islands black, with a height of 0 (the
// deepest): a ray that left its island fell into the gap and drew a black groove along the
// island's edge (the edges of walls, worse the deeper the relief). A height under POM_GUTTER
// counts as the surface for the view ray (it stops at the island's edge) and as no relief for
// the sun ray (PomShadowDepth: the gap casts no shadow).
static const float POM_GUTTER = 0.05;

float PomDepth(float2 uv)
{
	const float h = heightMap.SampleGrad(inpSampler, uv, SurfDx, SurfDy).r;
	return h < POM_GUTTER ? 0 : (1 - h) * PomRange;
}

float PomShadowDepth(float2 uv)
{
	const float h = heightMap.SampleGrad(inpSampler, uv, SurfDx, SurfDy).r;
	return h < POM_GUTTER ? PomRange : (1 - h) * PomRange;
}

// Parallax occlusion mapping with self-shadowing (with per-pixel lighting, for materials with a
// height map). The relief is metric: the UV's world gradients come from the screen-space
// derivatives, so a ray through the relief moves the UV by the material's own scale. The view
// ray steps down until it meets the relief (8-24 steps, more at grazing angles), refined between
// the last two; from there a ray towards the sun finds whether relief above it shades the point.
// Skipped where the relief is under a third of a pixel deep, where the mips average it out.
void PrepareSurface(VS_OUTPUT input)
{
	SurfUV = input.Texcoord;
	SurfDx = ddx(input.Texcoord);
	SurfDy = ddy(input.Texcoord);
	PomShadow = 1;
	SurfReady = true;
	PomRange = POM_RANGE * FireLightCount.z;
	if (MeshLighting.z == 0 || Season.w == 0 || PomRange <= 0 || dot(input.Norm, input.Norm) == 0)
		return;
	float2 hsize;
	heightMap.GetDimensions(hsize.x, hsize.y);
	if (hsize.x < 2)
		return;
	float3 n = normalize(input.Norm);
	float3 dp1 = ddx(input.WorldPos), dp2 = ddy(input.WorldPos);
	float footprint = max(length(dp1), length(dp2));
	if (PomRange < footprint * 0.33)
		return;
	float3 dp2perp = cross(dp2, n), dp1perp = cross(n, dp1);
	float det = dot(dp1, dp2perp);
	if (abs(det) < 1e-14)
		return;
	float3 gu = (dp2perp * SurfDx.x + dp1perp * SurfDy.x) / det;   // du per metre, in world space
	float3 gv = (dp2perp * SurfDx.y + dp1perp * SurfDy.y) / det;
	float3 e = normalize(input.WorldPos - FogCamera.xyz);          // from the eye
	// Faces seen edge-on: the relief fades out (gone below 0.15, whole from 0.5), and the slide
	// sideways is capped at 2.7 times the depth (en at least 0.35). The ray had slid up to 6.6
	// times the depth (1.6 m at depth 4x) off its UV island into the atlas' black gap: dark
	// outlines along the walls' edges.
	PomRange *= smoothstep(0.15, 0.5, -dot(e, n));
	if (PomRange < footprint * 0.33)
		return;
	float en = max(-dot(e, n), 0.35);
	float3 lat = (e + n * en) / en;                                // sideways per metre of depth
	float2 uvPerDepth = float2(dot(gu, lat), dot(gv, lat));
	// (Low: half the steps of High, and half the sun ray's)
	const bool pomHigh = Season.w > 1.5;
	int steps = (int)lerp(pomHigh ? 24.0 : 12.0, pomHigh ? 8.0 : 4.0, en);
	float stepDepth = PomRange / steps;
	float2 uv = SurfUV;
	float d = 0;
	float gap = PomDepth(uv);                                      // > 0: the ray is above the relief
	[loop] for (int i = 1; i <= steps && gap > 0; i++) {
		float nd = stepDepth * i;
		float2 nuv = SurfUV + uvPerDepth * nd;
		float ngap = PomDepth(nuv) - nd;
		if (ngap <= 0) {
			float t = gap / (gap - ngap);
			uv = lerp(uv, nuv, t);
			d = lerp(d, nd, t);
			gap = 0;
			break;
		}
		uv = nuv; d = nd; gap = ngap;
	}
	SurfUV = uv;
	float3 l = normalize(SunDirection);
	float ln = dot(l, n);
	if (ln > 0.02 && d > 1e-4) {
		float3 latl = (l - n * ln) / ln;                           // sideways per metre of rise
		float2 uvPerRise = float2(dot(gu, latl), dot(gv, latl));
		const int sh = pomHigh ? 10 : 5;
		float occl = 0;
		[loop] for (int j = 1; j <= sh; j++) {
			float rise = d * j / sh;
			float above = (d - rise) - PomShadowDepth(uv + uvPerRise * rise);  // > 0: relief above the ray
			occl = max(occl, saturate(above / PomRange * 6 * (1 - (float)j / (sh + 1))));
		}
		PomShadow = 1 - occl;
	}
}

// the material's colour (Material::colour: glTF's baseColorFactor, a texture name's tint)
// TeamMaterial (the HD models' team colour, docs/engine/gltf.md): x 1: the albedo times the owner's
// colour (wkTeam), y 1: the owner's emblem over it (wkEmblem); the light through it (LeafThrough):
// z the factor (Material::transmission; -1 none), w its map: 0 none, 1 <texture>_transmission
// (red), 2 glTF's diffuseTransmissionTexture (alpha)
// SkinMaterial: x 0 not skin, 1 all of it skin (glTF's wkSkin), 2 by its _subsurface map
cbuffer MaterialBuffer
{
	float4 BaseColour;
	float4 TeamMaterial;
	float4 SkinMaterial;
};

// Skin (cheap subsurface light, RenderSettings::leafScattering, Foliage.x): how much of the
// surface is skin and how thin (x, y); 0 without
float2 SkinShare()
{
	if (SkinMaterial.x < 0.5 || Foliage.x == 0)
		return float2(0, 0);
	if (SkinMaterial.x < 1.5)
		return float2(1, 0);
	return subsurfaceMap.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy).rg;
}
// The sun's diffuse light on skin: wrapped round the form, further in red than in green and
// blue, so the edge of the light falls off soft and warm instead of hard and grey (the light
// scattered under the skin coming out beyond where it went in). nlRaw: n.l, unclamped.
float3 SkinWrap(float nlRaw, float skin)
{
	const float3 w = float3(0.5, 0.2, 0.1) * skin;
	return saturate((nlRaw + w) / (1 + w));
}
// A skin's thin parts against the light (ears, nostrils, fingers): the sun's light through them,
// blood red; n faces the eye
float3 SkinThrough(float3 n, float3 v, float3 albedo, float sunShade, float thin)
{
	if (thin <= 0)
		return float3(0, 0, 0);
	const float3 l = normalize(SunDirection);
	const float through = saturate(-dot(n, l)) * 0.5 + pow(saturate(dot(-v, l)), 4) * 1.2;
	const float lum = dot(albedo, float3(0.299, 0.587, 0.114));
	const float3 hue = saturate(albedo * (0.45 / max(lum, 0.03)) * float3(1.3, 0.5, 0.35));
	return hue * SunColour.rgb * (MeshLighting.y * sunShade * through * 0.6 * thin);
}

// 1: the surface is a leaf (an alpha-tested material, PS_Alpha), for a tree's light through it
static float FoliageLeaf = 0;

// How much light passes through the surface (LeafThrough): the material's own (glTF's diffuse
// transmission, an override pack's _transmission map), on any model; else by default a tree's
// leaves (its alpha-tested materials), less deep in the crown (the ORM map's occlusion)
float TransmissionShare(VS_OUTPUT input)
{
	if (TeamMaterial.w > 0.5 || TeamMaterial.z >= 0) {
		const float4 t = transmissionMap.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy);
		return (TeamMaterial.z >= 0 ? TeamMaterial.z : 1) * (TeamMaterial.w > 1.5 ? t.a : TeamMaterial.w > 0.5 ? t.r : 1);
	}
	if (input.Leaves.z < 0.5 || FoliageLeaf == 0)
		return 0;
	return ormMap.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy).r;
}

// A tree's leaf lit from behind (Foliage.x, RenderSettings::leafScattering; performance over
// faithfulness: a few instructions, no thickness map): the sun's light through it, yellow-green,
// on the side turned from the sun and brightest looking towards the sun through the crown; in
// the sun's shadow (sunShade: the leaves above it, the clouds) none. n faces the eye.
float3 LeafThrough(VS_OUTPUT input, float3 n, float3 v, float3 albedo, float sunShade)
{
	if (Foliage.x == 0)
		return float3(0, 0, 0);
	const float share = TransmissionShare(input);
	if (share <= 0)
		return float3(0, 0, 0);
	// (from about 50 m out the crown's own shadow, the ray-traced mask's inside it, no longer
	// resolves: every leaf of a far tree counted as in the sun, and the light through them lit
	// whole crowns a neon lime and orange from some 60-100 m on, the near trees dark (the user's
	// play test 18 of 17.9, 2026-12-11: "Overly bright near/far trees"). There a crown's mean:
	// about a third of its leaves in the sun)
	sunShade = lerp(sunShade, min(sunShade, 0.35), saturate((distance(input.WorldPos, FogCamera.xyz) - 50) / 60));
	const float3 l = normalize(SunDirection);
	// (looking towards the sun through the crown the most, but each leaf card by its own angle
	// to the sun: with the view's term alone the whole crown had glowed alike)
	const float back = saturate(-dot(n, l));
	const float through = back * 0.6 + pow(saturate(dot(-v, l)), 4) * (0.35 + 0.85 * back);
	// the light through the leaf in the texture's own colour and brightness, a little greener and
	// brighter than lit from the front (the leaf textures are dark): its thin, bright parts glow,
	// its veins and dark parts stay dark. (It had been every texel brought to one brightness,
	// albedo / its luminance, which flattened a crown into one dark green or red mass, the
	// user's play test 16 of 17.9, 2026-12-07: "Subsurface/transmissive takes away all contrast.
	// Why is it so uniform and not dependent on the texture?")
	const float3 hue = saturate(albedo * 2.6 * float3(1.0, 1.12, 0.7));
	return hue * SunColour.rgb * (MeshLighting.y * sunShade * through * 1.8 * share);
}

float3 ModelLight(VS_OUTPUT input, float3 albedo)
{
	// the depth pre-pass's masks: the ray-traced shadow on the sun's light, the occlusion on the
	// ambient (the vertex-lit paths, sun and ambient in one colour: the shadow keeps 55%)
	const float rtSun = RtSunMask(input.Pos) * TerrainHorizonShadow(input.WorldPos), occ = AoMask(input.Pos);
	if (dot(input.Norm, input.Norm) == 0)
		return input.Color.rgb * albedo * (lerp(0.55, 1, rtSun) * occ);
	if (MeshLighting.z == 0) {
		// (linear lighting: the vertex light, with the shadow's 55 % and the occlusion as tuned, and
		// the albedo to linear light, Lin, back at the end; the fires' light added as a display
		// value, extra: summed in linear light a faint glow all but vanished)
		// (the wet sheen and the light through leaves and skin as tuned, added as display values
		// after the sum, extra: on the original's dark leaves a sheen summed in linear light
		// outweighed their colour, the crowns grey)
		const float3 albedoV = albedo;
		albedo = Lin(albedo);
		float3 lit = Lin(input.Color.rgb * (lerp(0.55, 1, rtSun) * occ)) * albedo;
		float3 extra = FireLight(input.WorldPos, normalize(input.Norm)) * input.Tint.rgb * albedoV;
		// the wet look on the vertex-lit models (Model highlights off): the film of water's sky
		// sheen, by the Fresnel with a floor, less on faces turned down out of the rain (without
		// it a house stayed matte in heavy rain, the user's play test 13 of 17.9, 2026-12-05:
		// "Buildings seem to have no sheen as well")
		if (FireLightCount.w > 0) {
			const float3 wn = normalize(input.Norm), wv = normalize(FogCamera.xyz - input.WorldPos);
			const float wnv = saturate(dot(wn, wv));
			// (the reflection lifted towards the sky as the per-pixel path's: seen from above most
			// of it points down into the ground's dark colour)
			const float3 wr = reflect(-wv, wn);
			const float3 wrd = normalize(float3(wr.x, abs(wr.y) * 0.6 + 0.05, wr.z));
			// (a tree's leaves half as much as before: "Leaves are a bit too shiny in the rain", the
			// user's play test 17 of 17.9, 2026-12-08; a leaf's film is broken by its veins and hairs)
			extra += EnvColour(wrd) * ((0.05 + 0.95 * pow(1 - wnv, 5)) * (input.Leaves.z > 0.5 ? 0.3 : 0.5) * FireLightCount.w * saturate(0.8 + 0.7 * wn.y) * occ) * input.Tint.rgb;
		}
		// (a tree's leaves lit from behind: as on the per-pixel path)
		if (Foliage.x > 0) {
			float3 ln = normalize(input.Norm);
			const float3 lv = normalize(FogCamera.xyz - input.WorldPos);
			if (dot(ln, lv) < 0)
				ln = -ln;
			// (the sun's shadow a quarter left: a crown seen against the light lies in its own
			// shadow, the very leaves the light comes through; less deep in the crown, occ)
			extra += LeafThrough(input, ln, lv, albedoV, lerp(0.25, 1, rtSun) * occ * input.Tint.a) * input.Tint.rgb;
			// skin: the sun's light wrapped round it (the vertex light's n.l replaced by the
			// wrapped one's), its thin parts glowing against the light
			const float2 skin = SkinShare();
			if (skin.x > 0) {
				const float3 sn = normalize(input.Norm);
				const float nlRaw = dot(sn, normalize(SunDirection));
				extra += albedoV * SunColour.rgb * input.Tint.rgb * (MeshLighting.y * rtSun * input.Tint.a) * (SkinWrap(nlRaw, skin.x) - saturate(nlRaw));
				extra += SkinThrough(ln, lv, albedoV, lerp(0.5, 1, rtSun) * input.Tint.a, skin.y) * input.Tint.rgb;
			}
		}
		return Unlin(lit) + extra;
	}
	float3 n = normalize(input.Norm);
	// a face seen from its back (the HD models' double-sided materials, a face turned the wrong
	// way): lit as its side towards the eye. Its reflection had pointed into the surface (black,
	// the Blacksmith's hearth tops) and its light came from behind it.
	if (dot(n, FogCamera.xyz - input.WorldPos) < 0)
		n = -n;
	// (the face's own normal, for the light through a leaf: a thin card lets it through as a
	// whole, as on the vertex-lit path; the relief of the albedo's brightness, the legacy
	// adapter's, had scattered it to two thirds, the user's play test 16 of 17.9, 2026-12-07:
	// "Model highlight removes transmissive effect")
	const float3 nFace = n;
	// the normal map in a tangent frame from the screen-space derivatives (the meshes have
	// no tangents)
	float4 ns = normalMap.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy);
	float3 tn = ns.xyz * 2 - 1;
	// z from x and y (a BC5 normal map has only those; the same for a full one)
	tn.z = sqrt(saturate(1 - dot(tn.xy, tn.xy)));
	// the legacy adapter's normals: without a normal map, the albedo's brightness as a height
	// (bright = raised), its slope over one texel of the current mip level
	if (ns.a < 0.5 && Material.x > 0) {
		float2 size;
		inpTexture.GetDimensions(size.x, size.y);
		float2 duv = max(fwidth(input.Texcoord), 1 / size);
		const float3 lw = float3(0.299, 0.587, 0.114);
		float hx = dot(inpTexture.Sample(inpSampler, input.Texcoord + float2(duv.x, 0)).rgb, lw)
			- dot(inpTexture.Sample(inpSampler, input.Texcoord - float2(duv.x, 0)).rgb, lw);
		float hy = dot(inpTexture.Sample(inpSampler, input.Texcoord + float2(0, duv.y)).rgb, lw)
			- dot(inpTexture.Sample(inpSampler, input.Texcoord - float2(0, duv.y)).rgb, lw);
		tn = normalize(float3(-hx * Material.x, -hy * Material.x, 1));
	}
	if (abs(tn.z - 1) > 1e-3) {
		float3 dp1 = ddx(input.WorldPos), dp2 = ddy(input.WorldPos);
		float2 duv1 = SurfDx, duv2 = SurfDy;
		float3 dp2perp = cross(dp2, n), dp1perp = cross(n, dp1);
		float3 t = dp2perp * duv1.x + dp1perp * duv2.x;
		float3 b = dp2perp * duv1.y + dp1perp * duv2.y;
		float invmax = rsqrt(max(max(dot(t, t), dot(b, b)), 1e-12));
		n = normalize(t * invmax * tn.x + b * invmax * tn.y + n * tn.z);
	}
	float3 orm = ormMap.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy).rgb;
	// the wet look (FireLightCount.w, RenderSettings::wetSurfaces): rain's film of water makes a
	// surface smooth (roughness at most 0.25 soaked), less where it faces down, out of the rain
	if (FireLightCount.w > 0)
		orm.g = lerp(orm.g, min(orm.g, 0.25), FireLightCount.w * saturate(0.8 + 0.7 * n.y));
	float3 l = normalize(SunDirection);
	float3 v = normalize(FogCamera.xyz - input.WorldPos);
	float3 h = normalize(l + v);
	float nl = saturate(dot(n, l)), nv = max(dot(n, v), 1e-3), nh = saturate(dot(n, h)), vh = saturate(dot(v, h));
	// image-based light from the sky box (a stand-in for a filtered cube map): the ambient takes
	// the sky's colour where the surface faces, at the same mean strength, and reflections the
	// sky's colour along the reflected view. Without a sky, the map's fog colour.
	float3 ambientTint = float3(1, 1, 1);
	if (SkyUp.w != 0)
		ambientTint = SkyColour(n) / SkyHorizon.w;
	// the reflection by the roughness (a stand-in for a prefiltered cube map): a smooth surface
	// mirrors the sky and the ground along the reflected view; the rougher, the more the lobe
	// leans towards the normal (the dominant direction of GGX) and the more it blurs into the
	// light the surface's whole hemisphere sees (its irradiance). Before, the roughness only
	// dimmed one sky colour, so a rough and a polished surface looked the same.
	const float roughness = clamp(orm.g, 0.05, 1), metal = orm.b;
	const float a = roughness * roughness, a2 = a * a;
	const float3 r = reflect(-v, n);
	// smooth surfaces seen from the RTS camera mostly reflect downwards, into the ground's one
	// flat colour (no buildings or trees around in this stand-in): their reflection lifted
	// towards the horizon and the sky above it, so a window or a polished iron reads as glossy
	// (performance over faithfulness: no screen-space or probe reflections)
	float3 rd = normalize(lerp(r, n, a) + n * 1e-3);
	const float lift = saturate(1 - roughness * 2) * 0.75;
	if (rd.y < 0)
		rd = normalize(float3(rd.x, lerp(rd.y, -0.6 * rd.y, lift), rd.z));
	const float3 sharp = Lin(EnvColour(rd));
	const float3 hemi = 0.5 * EnvColour(n) + 0.25 * EnvColour(normalize(n + float3(0, 1, 0))) + 0.25 * EnvColour(normalize(float3(n.x, 0.05, n.z) + 1e-4));
	float3 sharpFound = sharp;
	// the sky light (RenderSettings::skyGI): the ambient and the sky's reflection as much as the
	// point sees of the sky, the sun's light bounced off the ground onto faces turned down, the
	// clouds' shadow on the sun's light only
	// (display values, with the visibility, the occlusion and the shadow as tuned; to linear light
	// below)
	ambientTint *= MeshLighting.x;
	const bool gi = SkyOccRegion.w != 0;
	float vis = 1, sunShade = 1, allShade = input.Tint.a;
	float3 bounce = float3(0, 0, 0);
	if (gi) {
		vis = SkyVisibility(input.WorldPos, true);
		sunShade = input.Tint.a;
		allShade = 1;
		// the dynamic GI's (RenderSettings::dynamicGI): the light of the ground and roofs around,
		// in their colours, instead of a warm guess
		if (GIRegion.w != 0)
			bounce = BounceLight(input.WorldPos, n, vis);
		else
			bounce = SunColour.rgb * (saturate(l.y) * SkyOccLight.y * 0.35 * saturate(0.5 - 0.5 * n.y)) * float3(0.9, 0.85, 0.7);
		ambientTint *= 1.15 * vis;
	}
	sunShade *= PomShadow * rtSun;
	// (in the sun's shadow the ambient too down to 55 %, as the vertex-lit path's shadow keeps 55 %
	// of all its light: the part casting it hides some of the sky as well. With the sun's term
	// alone the shadows of a building's own parts had all but vanished under the ambient with
	// Model highlights on, and showed only with them off or the building hovered, the user's play
	// test 13 of 17.9, 2026-12-05: "Self shadowing on buildings is only visible on mouse over?")
	// (skin: the sun's light wrapped round it, SkinWrap)
	const float2 skin = SkinShare();
	const float3 nlDiffuse = skin.x > 0 ? SkinWrap(dot(n, l), skin.x) : nl.xxx;
	// (linear lighting: the sum not clamped at 1, the light over white kept for the composite's curve; the
	// sun as strong as a sunlit roof (n.l 0.7) in the same shade needs to be as bright as with the
	// display values added up and clamped, LinearSun; the bounce, the windows' pools in it, added to
	// the sum as a display value, as on the ground)
	const float shadeLeft = lerp(0.55, 1, rtSun);
	const float3 skyL = Lin(ambientTint * (orm.r * occ * shadeLeft));
	const float3 sunSky = skyL + LinearSun(MeshLighting.y * SunColour.rgb * sunShade, skyL, 0.7, 1) * nlDiffuse;
	float3 diffuse = min(Lin(Unlin(sunSky) + bounce * (orm.r * occ * shadeLeft)), LinearLight() ? 1e4 : 1);
	const float3 albedoD = albedo;
	albedo = Lin(albedo);
	float d = a2 / (3.14159265 * pow(nh * nh * (a2 - 1) + 1, 2));
	float k = a / 2;
	float gvis = 1 / ((nl * (1 - k) + k) * (nv * (1 - k) + k));
	// a metal's reflectance: its albedo's hue, at least METAL_F0 bright. The HD packs' baked
	// albedo of a metal is its tile's diffuse photo, darkened by the bake (the Castle's iron
	// 0.11, the Blacksmith's 0.3), while real metals reflect 50-95%: taken as it was, f0 0.11
	// made every metal a black mirror of the sky.
	const float METAL_F0 = 0.62;
	const float lum = dot(albedoD, float3(0.299, 0.587, 0.114));
	const float3 metalF0 = saturate(albedoD * clamp(METAL_F0 / max(lum, 1e-3), 1, 6));
	// glossy non-metals (glass, polish, glaze: roughness under 0.35) a clear-coat's reflectance,
	// up to 0.14 (glass's 0.04 left a pane over its baked albedo with no visible reflection)
	const float gloss = saturate((0.35 - roughness) / 0.25);
	float3 f0 = lerp((0.04 + 0.10 * gloss).xxx, metalF0, metal);
	float3 f = f0 + (1 - f0) * pow(1 - vh, 5);
	float3 specular = SunColour.rgb * (d * gvis * f * nl / 4) * MeshLighting.w * sunShade;
	// the sky's and the ground's light reflected, by the Fresnel of the view (smooth surfaces
	// more at grazing angles) and the surface's occlusion (the bake's, the screen's, the sky's)
	float3 fv = f0 + (max(1 - roughness, f0) - f0) * pow(1 - nv, 5);
	// High and Ultra: what the screen (and Ultra's rays) see along the reflection, in place of
	// the sharp part of the sky and ground (the rough part keeps the hemisphere's light).
	// Skipped where the reflection hardly shows (rough, or a dull non-metal).
	const float blur = saturate(a * 1.6);
	float3 dbgRefl = float3(0, 0, Reflect.x / 2), dbgFound = float3(0, 0, 0);
	if (Reflect.x > 0 && blur < 0.85 && max(fv.r, max(fv.g, fv.b)) * (1 - blur) > 0.02) {
		const float2 pixel = input.Pos.xy;
		// the lobe: the dominant direction, jittered within the roughness every frame
		const float3 jit = frac(sin(float3(dot(pixel, float2(12.9898, 78.233)), dot(pixel, float2(39.346, 11.135)),
			dot(pixel, float2(73.156, 52.235)))) * 43758.5453 + Reflect.w * 0.618034) - 0.5;
		float3 rr = normalize(lerp(r, n, a) + jit * a * 0.8);
		rr = normalize(rr + n * max(0.02 - dot(rr, n), 0));
		const float4 ssr = ScreenReflection(input.WorldPos + n * (0.02 + 0.0005 * distance(input.WorldPos, FogCamera.xyz)), rr, pixel);
		float3 found = ssr.a < 0 ? float3(0, 0, 0) : Lin(ssr.rgb);
		float trust = max(ssr.a, 0);
		dbgFound = ssr.a < 0 ? ssr.rgb : float3(1, 1, 1);
		if (Reflect.x > 1.5 && trust < 0.99) {
			const float4 rt = reflRt.SampleLevel(lightMaskSampler, pixel * LightMasks.zw, 0);
			if (rt.a > 0.5) {
				// a model in the way: its colour as the frame before showed it, else a shaded wall
				const float3 wall = lerp(diffuse * 0.5, Lin(UngradeColour(rt.rgb)), saturate(rt.a - 1));
				found = lerp(wall, found, trust);
				trust = 1;
			}
		}
		sharpFound = lerp(sharp, found, trust);
		dbgRefl.xy = float2(ssr.a, trust);
	}
	// the rough part of the reflection: the light the surface's whole hemisphere gets, its
	// irradiance, which the diffuse term has already summed (the ambient, the sun on it, the
	// bounce, the occlusion and the shadows). Before, the sky box's colours (no sun, the ground
	// one flat colour) stood in for it, so a rough metal, which has no diffuse light, was dark
	// whatever its albedo; now a rough metal is lit like a diffuse surface of its F0's colour,
	// and only the smooth part mirrors the sky, the ground and the screen.
	const float3 skyReflected = lerp(sharpFound * Lin(orm.r * vis * occ), diffuse, blur);
	// (linear lighting: the reflection worked out in linear light, its share fv on its display
	// value, as tuned; added after the diffuse sum, below)
	float3 sky = Unlin(skyReflected) * fv;
	float3 fire = FireLight(input.WorldPos, n) * orm.r;
	// Ultra's lamps and windows: direct light, without the occlusion (DirectWindowLight)
	float3 cast = float3(0, 0, 0);
	if (gi && GIRegion.w != 0)
		cast = CastLightOn(albedoD * (1 - metal), DirectWindowLight(input.WorldPos, n));
	// WKBAI_MODEL_DEBUG (Season.z): 1 the ORM map, 2 metalness, 3 the sky's reflection x4,
	// 4 the reflected sky's colour, 5 the sun's highlight, 6 the albedo, 7 f0, 8 NaN finder (sharp,
	// hemi, specular), 9 sky visibility / occlusion / sun shadow, 10 roughness, metal, NaN,
	// 11 the screen-space reflection's trust, with Ultra's rays, on; 12 why it found none
	// (ScreenReflection; white: found, black: not tried)
	if (Season.z > 0.5) {
		const int m = (int)(Season.z + 0.5);
		if (m == 1) return orm;
		if (m == 2) return metal.xxx;
		if (m == 3) return sky * 4;
		if (m == 4) return skyReflected;
		if (m == 5) return specular;
		if (m == 6) return albedoD;
		if (m == 7) return f0;
		if (m == 8) return float3(any(isnan(sharp)) ? 1 : 0, any(isnan(hemi)) ? 1 : 0, any(isnan(specular)) ? 1 : 0);
		if (m == 9) return float3(vis, occ, PomShadow * rtSun);
		if (m == 11) return dbgRefl;
		if (m == 12) return dbgFound;
		if (m == 10) return float3(roughness, metal, any(isnan(diffuse + sky + fire + cast)) ? 1 : 0);
	}
	// A tree or bush: wet (FireLightCount.w), a film of water on its bark and leaves mirrors the
	// sky, by the Fresnel with a floor, as the wet grass blades do; each leaf card its own angle,
	// so the crown glistens leaf by leaf (its rough texture alone, at roughness 0.25, stayed dark
	// and matte under the rain's grey sky, the user's play test 13 of 17.9, 2026-12-05: "Trees
	// have no wetness"); its leaves lit from behind (LeafThrough)
	float3 tree = float3(0, 0, 0);
	if (input.Leaves.z > 0.5 && FireLightCount.w > 0)
		tree += sharp * (0.05 + 0.95 * pow(1 - nv, 5)) * 0.18 * FireLightCount.w * vis * occ; // (half: play test 17)
	// (the sun's shadow a quarter left: a crown seen against the light lies in its own shadow, the
	// very leaves the light comes through; less deep in the crown, occ)
	tree += LeafThrough(input, nFace, v, albedoD, lerp(0.25, 1, rtSun) * occ * PomShadow * (gi ? input.Tint.a : 1));
	tree += SkinThrough(n, v, albedoD, lerp(0.5, 1, rtSun) * PomShadow * (gi ? input.Tint.a : 1), skin.y);
	// (the light a surface reflects it does not also scatter: the diffuse less the Fresnel)
	// (linear lighting: the diffuse sum in linear light, back to display values; the fires' and the
	// lamps' light, the sun's highlight, the reflection and the light through leaves and skin added
	// to that as tuned: summed in linear light, a 4 % sheen outweighed the original's dark leaves,
	// the crowns went grey, and a window's glow all but vanished)
	return Unlin(diffuse * albedo) * (1 - metal) * (1 - fv) * allShade * input.Tint.rgb
		+ (fire * albedoD * (1 - metal) + cast + (specular + sky + tree) * allShade) * input.Tint.rgb;
}

// wkbai's weather on a model: snow lying where the surface faces up (roofs, ledges, the tops of
// trees and rocks), in patches; wet surfaces darker
// the 8 emblem slots (TeamEmblems), a slice each; TeamColours[8] comes before this source
Texture2DArray teamEmblems;
SamplerState emblemSampler;

float3 TeamAlbedo(VS_OUTPUT input, float3 albedo)
{
	if (TeamMaterial.x > 0)
		albedo *= TeamColours[input.Team];
	if (TeamMaterial.y > 0) {
		float4 e = teamEmblems.Sample(emblemSampler, float3(input.EmblemUV, input.Team));
		bool inside = all(input.EmblemUV >= 0) && all(input.EmblemUV <= 1);
		albedo = lerp(albedo, e.rgb, inside ? e.a : 0);
	}
	return albedo;
}

// Where the snow lies on a model, by its surface's own detail: the normal map's relief (or,
// without one, the albedo's brightness as a height, bright raised), in a tangent frame from
// the screen's derivatives, so it settles on whatever faces up in it (the tops of the bricks
// and the stones, the bark's ridges, the leaves turned up) and, the deeper it lies, fills the
// low parts of a surface facing up (the height map's, else the albedo's dark): a layer over the
// relief, not a flat white by the mesh's normal alone. A tree's crown by its leaf cards' own
// faces (its meshes carry no usable normals: the leafy crowns had stayed fully coloured in a
// harsh winter's snow while the bare trees and firs went white, the user's play test 18 of
// 17.9, 2026-12-15: "Why do the orange leave trees never get white from snow?"; and the user:
// "derive a virtual geometry that accumulates snow from normal maps or height maps"). Works on
// the vertex-lit path too (Model highlights off): its own normal, not ModelLight's.
// (below Ultra: by the mesh's normal alone, a tree's leaves also by their cards' faces, which
// costs nothing: the leafy crowns get their snow at every quality)
// (a crown: a tree in the wind or a broadleaf one; the bushes and city trees have no wind flag)
float SnowCheap(VS_OUTPUT input)
{
	float up = input.Fallow.z;
	if ((input.Leaves.z > 0.5 || input.Leaves.x > 0.5)) {
		float3 fn = cross(ddx(input.WorldPos), ddy(input.WorldPos));
		up = max(isnan(up) ? 0 : up, dot(fn, fn) > 1e-14 ? abs(normalize(fn).y) * 0.9 : 0);
	}
	return saturate((up - 0.14) / 0.3); // (steep thatch holds some too)
}
float SnowOn(VS_OUTPUT input, float3 albedo)
{
	const float2 uv = SurfReady ? SurfUV : input.Texcoord;
	const float2 dx = SurfReady ? SurfDx : ddx(input.Texcoord), dy = SurfReady ? SurfDy : ddy(input.Texcoord);
	const float3 dp1 = ddx(input.WorldPos), dp2 = ddy(input.WorldPos);
	float3 face = cross(dp1, dp2);
	face = dot(face, face) > 1e-14 ? normalize(face) : float3(0, 1, 0);
	if (dot(face, FogCamera.xyz - input.WorldPos) < 0)
		face = -face;
	// the base normal: the mesh's, or the face's (a crown, an unlit model's 0)
	float3 n0 = (input.Leaves.z > 0.5 || input.Leaves.x > 0.5) || dot(input.Norm, input.Norm) == 0 ? face : normalize(input.Norm);
	if (dot(n0, FogCamera.xyz - input.WorldPos) < 0 && (input.Leaves.z > 0.5 || input.Leaves.x > 0.5))
		n0 = -n0;
	// the relief: the normal map's, else the albedo's slope over a texel
	float4 ns = normalMap.SampleGrad(inpSampler, uv, dx, dy);
	float3 tn = ns.xyz * 2 - 1;
	tn.z = sqrt(saturate(1 - dot(tn.xy, tn.xy)));
	const float3 lw = float3(0.299, 0.587, 0.114);
	float2 size;
	inpTexture.GetDimensions(size.x, size.y);
	const float2 duv = max(max(abs(dx), abs(dy)), 1 / size);
	if (ns.a < 0.5) {
		float hx = dot(inpTexture.SampleGrad(inpSampler, uv + float2(duv.x, 0), dx, dy).rgb, lw)
			- dot(inpTexture.SampleGrad(inpSampler, uv - float2(duv.x, 0), dx, dy).rgb, lw);
		float hy = dot(inpTexture.SampleGrad(inpSampler, uv + float2(0, duv.y), dx, dy).rgb, lw)
			- dot(inpTexture.SampleGrad(inpSampler, uv - float2(0, duv.y), dx, dy).rgb, lw);
		tn = normalize(float3(-hx * 3, -hy * 3, 1));
	}
	float3 nd = n0;
	{
		float3 dp2perp = cross(dp2, n0), dp1perp = cross(n0, dp1);
		float3 t = dp2perp * dx.x + dp1perp * dy.x;
		float3 b = dp2perp * dx.y + dp1perp * dy.y;
		float invmax = rsqrt(max(max(dot(t, t), dot(b, b)), 1e-12));
		float3 p = t * invmax * tn.x + b * invmax * tn.y + n0 * tn.z;
		if (all(isfinite(p)) && dot(p, p) > 1e-8)
			nd = normalize(p);
	}
	// the height: the height map's (the HD models'), else the albedo's brightness
	float2 hsize;
	heightMap.GetDimensions(hsize.x, hsize.y);
	const float h = hsize.x >= 2 ? heightMap.SampleGrad(inpSampler, uv, dx, dy).r
		: saturate(dot(inpTexture.SampleGrad(inpSampler, uv, dx, dy).rgb, lw) * 1.6);
	const float cover = saturate(Material.y);
	// on what faces up in the relief (the deeper, the steeper it holds; steep thatch some too)
	const float thr = lerp(0.62, 0.12, cover);
	float s = saturate((nd.y - thr) / 0.28);
	// and filling the hollows of a surface that faces up as it deepens
	s = max(s, saturate((cover * 1.25 - h) * 3) * saturate((n0.y - 0.35) / 0.35));
	return s;
}

float3 WeatherAlbedo(VS_OUTPUT input, float3 albedo)
{
	albedo = TeamAlbedo(input, min(albedo * BaseColour.rgb, 1));
	// a field in winter: the crops gone, furrowed soil (the texture's pattern kept as its light
	// and dark)
	if (input.Fallow.x > 0.5)
		albedo = float3(0.34, 0.27, 0.2) * (0.5 + 0.9 * dot(albedo, float3(0.299, 0.587, 0.114)));
	// burnt by a wildfire: charcoal, the bark's grain kept, ash-grey where it was light
	// (a tree still burning: its own colour going that way, Fallow.y of the way)
	if (input.Fallow.y > 0.01) {
		float lum = dot(albedo, float3(0.299, 0.587, 0.114));
		albedo = lerp(albedo, lerp(float3(0.035, 0.03, 0.028), float3(0.3, 0.29, 0.27), saturate(lum * lum * 2.5)), saturate(input.Fallow.y));
	}
	// a broadleaf tree's green leaves: in autumn yellow, orange, red and brown, each tree its own
	// mix (and patches of it), the trunk and branches as they are; in heat a little dried
	if (input.Leaves.x > 0.5 && Season.x + Season.y > 0) {
		float green = saturate((albedo.g - max(albedo.r, albedo.b)) * 14 + 0.2) * saturate(albedo.g * 6);
		float lum = dot(albedo, float3(0.299, 0.587, 0.114));
		float pick = frac(input.Leaves.y + (frac(sin(dot(floor(input.Texcoord * 6), float2(39.3, 11.7))) * 917.31) - 0.5) * 0.35);
		// vibrant: saturated hues, brightened (the leaves' texture is dark), the texture's light and
		// dark kept; brown only for a few
		float3 gold = float3(1.0, 0.78, 0.06), orange = float3(1.0, 0.45, 0.02), red = float3(0.9, 0.1, 0.03), brown = float3(0.6, 0.3, 0.08);
		float3 hue = pick < 0.4 ? lerp(gold, orange, pick / 0.4) : pick < 0.85 ? lerp(orange, red, (pick - 0.4) / 0.45) : lerp(red, brown, (pick - 0.85) / 0.15);
		albedo = lerp(albedo, hue * clamp(lum * 3.4, 0.45, 1.15), Season.x * green);
		albedo = lerp(albedo, float3(1.25, 1.05, 0.5) * lum, Season.y * 0.45 * green);
	}
	if (Material.y + Material.z <= 0)
		return albedo;
	float2 cell = floor(input.WorldPos.xz * 1.7);
	float patch = frac(sin(dot(cell, float2(12.9898, 78.233))) * 43758.5453);
	float snow = (SkyDown.w > 0.5 ? SnowOn(input, albedo) : SnowCheap(input)) * saturate(Material.y * 1.8 - patch * 0.45);
	// a crown: in clumps on its leaves, the brighter (upper, outer) ones first, a card standing on
	// edge some too (a crown's flat cards had gone white whole, like the snow on the ground under
	// them, and the upright ones none: the user's play test 18, "Why do the orange leave trees never
	// get white from snow?")
	if (input.Leaves.z > 0.5 || input.Leaves.x > 0.5) {
		// (smooth value noise: a hash per texel cell showed as squares)
		const float2 q = input.Texcoord * 22 + input.Leaves.y * 7, qi = floor(q), qf = smoothstep(0, 1, frac(q));
		const float4 h4 = frac(sin(float4(dot(qi, float2(27.13, 61.71)), dot(qi + float2(1, 0), float2(27.13, 61.71)),
			dot(qi + float2(0, 1), float2(27.13, 61.71)), dot(qi + 1, float2(27.13, 61.71)))) * 5413.7);
		const float n = lerp(lerp(h4.x, h4.y, qf.x), lerp(h4.z, h4.w, qf.x), qf.y);
		const float lum = dot(albedo, float3(0.299, 0.587, 0.114));
		// (an upright card at least half: the pines' dark needle cards stayed green beside white
		// spruces, the user's play test 18, L8: "they need to be snowed on much more")
		const float base = max(snow * 0.95, 0.5) * saturate(Material.y * 1.8);
		// (none without the snow cover: the bright leaves alone had gone white in a summer storm's
		// wet, the user's play test 18, L7)
		snow = 0.8 * saturate((base - 0.22 - n * 0.45 + (lum - 0.12) * 1.4) * 3) * saturate(Material.y * 4);
	}
	albedo *= 1 - 0.3 * Material.z * (1 - snow);
	return lerp(albedo, float3(0.9, 0.92, 0.97), snow);
}

// the emissive map's light: the always-on part, the night part by the night's darkness; kept as
// bright under the night's darker grade (divided by its exposure), so it blooms, and as
// coloured under its paler one (its colour pushed out by as much as the grade takes away:
// candle light stays orange)
float3 Emission(VS_OUTPUT input)
{
	// (a ruin's windows and hearths are dark: SEFLAG_DARK)
	if (input.Leaves.w > 0.5)
		return float3(0, 0, 0);
	float4 e = emissiveMap.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy);
	float3 c = e.rgb * lerp(1, Material.w, e.a) / max(Grade.x, 0.35);
	float lum = dot(c, float3(0.299, 0.587, 0.114));
	// (below 0 in a channel allowed: the grade takes it back; clamped, a flame went pale at night)
	return lum + (c - lum) / max(Grade.w, 0.4);
}

float4 PS(VS_OUTPUT input) : SV_Target
{
	PrepareSurface(input);
	float4 tex = inpTexture.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy);
	tex.rgb = WeatherAlbedo(input, tex.rgb);
	float4 c = lerp(float4(ModelLight(input, tex.rgb) + Emission(input), input.Color.a * tex.a), float4(FogTint(input.WorldPos), FogColor.a), input.Fog);
	return float4(GradeColour(c.rgb), c.a);
}

static const float ALPHA_REF = 0.94;
float4 PS_Alpha(VS_OUTPUT input) : SV_Target
{
	PrepareSurface(input);
	float4 tex = inpTexture.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy);
	if(tex.a < ALPHA_REF) discard;
	tex.rgb = WeatherAlbedo(input, tex.rgb);
	FoliageLeaf = 1;
	float4 c = lerp(float4(ModelLight(input, tex.rgb) + Emission(input), input.Color.a * tex.a), float4(FogTint(input.WorldPos), FogColor.a), input.Fog);
	return float4(GradeColour(c.rgb), c.a);
}

// The depth pre-pass's alpha-tested materials: the same test on the same surface as PS_Alpha's
// (its relief's UV), so that the shading covers exactly the depth
void PS_DepthAlpha(VS_OUTPUT input)
{
	PrepareSurface(input);
	if (inpTexture.SampleGrad(inpSampler, SurfUV, SurfDx, SurfDy).a < ALPHA_REF) discard;
}

// Static shadow casters with alpha-tested materials
void PS_ShadowAlpha(VS_OUTPUT input)
{
	if(inpTexture.Sample(inpSampler, input.Texcoord).a < ALPHA_REF) discard;
}

// The dynamic GI's models from above (DiligentGI): their albedo as drawn (the weather's, the
// seasons'), and the sun's n.l, for the bounce map's light
float4 GICapture(VS_OUTPUT input, float3 albedo)
{
	float3 n = dot(input.Norm, input.Norm) > 0 ? normalize(input.Norm) : float3(0, 1, 0);
	return float4(albedo, saturate(dot(n, normalize(SunDirection))));
}

float4 PS_GI(VS_OUTPUT input) : SV_Target
{
	float4 tex = inpTexture.Sample(inpSampler, input.Texcoord);
	return GICapture(input, WeatherAlbedo(input, tex.rgb));
}

float4 PS_GIAlpha(VS_OUTPUT input) : SV_Target
{
	float4 tex = inpTexture.Sample(inpSampler, input.Texcoord);
	if (tex.a < ALPHA_REF) discard;
	return GICapture(input, WeatherAlbedo(input, tex.rgb));
}

// And the light they give off (their emissive maps', now), for the light out of the windows
// onto the ground, the walls and the units about them: drawn from above too, added up without
// the depth test (the walls under their roofs, which are often another material), each face
// as the material's mean over its whole map (8 x 8 bilinear taps of its last mip: each 2 x 2
// texels of a 16 x 16 one) times how much more of it there is than shows from above (1 / |n.y|,
// up to 10: a wall stands for its height), at the windows' strength all round (GI_EMISSION)
static const float GI_EMISSION = 150;
float3 MeanEmission()
{
	uint w, h, levels;
	emissiveMap.GetDimensions(0, w, h, levels);
	float lod = levels - 1;
	float4 sum = float4(0, 0, 0, 0);
	[unroll] for (int y = 0; y < 8; y++)
		[unroll] for (int x = 0; x < 8; x++)
			sum += emissiveMap.SampleLevel(inpSampler, (float2(x, y) + 0.5) / 8, lod);
	sum /= 64;
	// as Emission: the always-on part and the night part (the mean alpha, of the lit texels, a
	// mix of them; the unlit texels' alpha does not matter)
	float lit = max(sum.r, max(sum.g, sum.b));
	float a = lit > 0 ? saturate(sum.a) : 0;
	// (the night part at FireLightCount.y, NightCastShare: as at midnight through the dawn)
	return sum.rgb * lerp(1, FireLightCount.y, a) * GI_EMISSION;
}

float4 GIEmission(VS_OUTPUT input)
{
	float ny = dot(input.Norm, input.Norm) > 0 ? abs(normalize(input.Norm).y) : 1;
	return float4(MeanEmission() * min(1 / max(ny, 0.1), 10), 0);
}

float4 PS_GIEmit(VS_OUTPUT input) : SV_Target
{
	return GIEmission(input);
}

float4 PS_GIEmitAlpha(VS_OUTPUT input) : SV_Target
{
	if (inpTexture.Sample(inpSampler, input.Texcoord).a < ALPHA_REF) discard;
	return GIEmission(input);
}

// FSR 3.1's motion vectors of what moved since the last frame: drawn over the scene's depth at the
// same (jittered) position, each vertex also where the unjittered camera sees it now and saw it in
// the last frame, with the instance's transform and key frames then (the P and PrevAnim inputs)
cbuffer MotionBuffer
{
	matrix MotionViewProj;     // this frame's view-projection, unjittered
	matrix MotionPrevViewProj; // the last frame's
};

struct MOTION_OUTPUT
{
	float4 Pos : SV_POSITION;
	float2 Texcoord : TEXCOORD0;
	float4 Cur : TEXCOORD1;
	float4 Prev : TEXCOORD2;
};

MOTION_OUTPUT Motion(float3 pos, float3 prevPos, float2 texcoord, float4 T0, float4 T1, float4 T2, float4 T3, float4 P0, float4 P1, float4 P2, float4 P3, uint flags)
{
	float4x4 cur = transpose(float4x4(T0, T1, T2, T3)), prev = transpose(float4x4(P0, P1, P2, P3));
	MOTION_OUTPUT o;
	if ((flags & 1024) && WindBend.w > 0) { // (a tree in the wind: bent now and as it was)
		pos = WindDeform(pos, (flags >> 11) & 31, WindBend);
		prevPos = WindDeform(prevPos, (flags >> 11) & 31, WindPrev);
	}
	float3 wc = mul(float4(pos, 1), cur).xyz, wp = mul(float4(prevPos, 1), prev).xyz;
	o.Pos = mul(float4(wc, 1), Transform);
	o.Cur = mul(float4(wc, 1), MotionViewProj);
	o.Prev = mul(float4(wp, 1), MotionPrevViewProj);
	o.Texcoord = texcoord;
	return o;
}

MOTION_OUTPUT VS_Motion(float3 Pos : ATTRIB0, float2 Texcoord : ATTRIB2,
	float4 T0 : ATTRIB3, float4 T1 : ATTRIB4, float4 T2 : ATTRIB5, float4 T3 : ATTRIB6, uint4 Anim : ATTRIB7,
	float4 P0 : ATTRIB8, float4 P1 : ATTRIB9, float4 P2 : ATTRIB10, float4 P3 : ATTRIB11, uint4 PrevAnim : ATTRIB12)
{
	return Motion(Pos, Pos, Texcoord, T0, T1, T2, T3, P0, P1, P2, P3, Anim.w);
}

float3 AnimPosition(uint4 anim, uint vertexId, float3 rest)
{
	return BoundAnim((VertexBase + vertexId) * 6, DecodeAnimState(anim), false, rest);
}

MOTION_OUTPUT VS_AnimMotion(float3 Pos : ATTRIB0, float2 Texcoord : ATTRIB2,
	float4 T0 : ATTRIB3, float4 T1 : ATTRIB4, float4 T2 : ATTRIB5, float4 T3 : ATTRIB6, uint4 Anim : ATTRIB7,
	float4 P0 : ATTRIB8, float4 P1 : ATTRIB9, float4 P2 : ATTRIB10, float4 P3 : ATTRIB11, uint4 PrevAnim : ATTRIB12,
	uint VertexId : SV_VertexID)
{
	return Motion(AnimPosition(Anim, VertexId, Pos), AnimPosition(PrevAnim, VertexId, Pos), Texcoord, T0, T1, T2, T3, P0, P1, P2, P3, Anim.w);
}

// the last frame's position minus the current, in UV
float2 MotionVector(MOTION_OUTPUT input)
{
	return (input.Prev.xy / input.Prev.w - input.Cur.xy / input.Cur.w) * float2(0.5, -0.5);
}

float2 PS_Motion(MOTION_OUTPUT input) : SV_Target
{
	return MotionVector(input);
}

float2 PS_MotionAlpha(MOTION_OUTPUT input) : SV_Target
{
	if(inpTexture.Sample(inpSampler, input.Texcoord).a < ALPHA_REF) discard;
	return MotionVector(input);
}
)---";

// While prewarming (DiligentEnhancedSceneRenderer::prewarm of many models), the buffers are made
// on several threads without their data, which goes up afterwards on this thread (UpdateBuffer):
// on Direct3D 12 each buffer made with its data took about 2 ms, the game set's buildings 10 s.
struct PendingUpload {
	RefCntAutoPtr<IBuffer> buffer;
	std::vector<uint8_t> data;
};
static std::atomic<bool> g_deferUploads = false;
static std::mutex g_pendingMutex;
static std::vector<PendingUpload> g_pendingUploads;

static RefCntAutoPtr<IBuffer> CreateBufferWithData(IRenderDevice* device, BufferDesc desc, const void* data, uint64_t size)
{
	RefCntAutoPtr<IBuffer> buf;
	if (g_deferUploads && size) {
		desc.Usage = USAGE_DEFAULT;
		device->CreateBuffer(desc, nullptr, &buf);
		if (buf) {
			PendingUpload up{ buf, std::vector<uint8_t>((const uint8_t*)data, (const uint8_t*)data + size) };
			std::lock_guard<std::mutex> lock(g_pendingMutex);
			g_pendingUploads.push_back(std::move(up));
		}
	}
	else {
		BufferData init{ data, size };
		device->CreateBuffer(desc, size ? &init : nullptr, &buf);
	}
	if (!buf)
		ferr("Diligent: could not create buffer \"%s\"", desc.Name);
	return buf;
}

static RefCntAutoPtr<IBuffer> CreateImmutableBuffer(IRenderDevice* device, const char* name, BIND_FLAGS bind, const void* data, uint64_t size)
{
	BufferDesc desc;
	desc.Name = name;
	desc.Size = std::max<uint64_t>(size, 4);
	desc.BindFlags = bind;
	desc.Usage = USAGE_IMMUTABLE;
	return CreateBufferWithData(device, desc, data, size);
}

// A buffer the vertex shader reads as a StructuredBuffer of 4-byte elements
static RefCntAutoPtr<IBuffer> CreateStructuredBuffer(IRenderDevice* device, const char* name, const void* data, uint64_t size)
{
	BufferDesc desc;
	desc.Name = name;
	desc.Size = std::max<uint64_t>(size, 4);
	desc.BindFlags = BIND_SHADER_RESOURCE | (g_rayTracingBuffers ? BIND_RAY_TRACING : BIND_NONE);
	desc.Usage = USAGE_IMMUTABLE;
	desc.Mode = BUFFER_MODE_STRUCTURED;
	desc.ElementByteStride = 4;
	return CreateBufferWithData(device, desc, data, size);
}

struct DilMesh
{
	RefCntAutoPtr<IBuffer> vertices;
	RefCntAutoPtr<IBuffer> normals;
	std::vector<RefCntAutoPtr<IBuffer>> texcoords;
	// the emblem UVs (Mesh::emblemUvs), slot 4; without them the first UV list stands in
	RefCntAutoPtr<IBuffer> emblemUvs;
	IBuffer* emblemSlot() const { return emblemUvs ? emblemUvs.RawPtr() : texcoords[0].RawPtr(); }
	RefCntAutoPtr<IBuffer> indices;
	uint32_t totVertices = 0, totIndices = 0;
	std::vector<DiligentRayShadows::Group> rtGroups;
	bool rtAlphaResolved = false; // rtGroups' alpha-tested textures and UVs
	static DilMesh create(StaticModel* model, IRenderDevice* device) {
		DilMesh enh;
		model->prepare();
		const Mesh& mesh = model->mesh;
		for (auto& mat : mesh.groupIndices)
			enh.totVertices += mat.size();

		std::vector<Vector3> pVertices;
		pVertices.reserve(enh.totVertices);
		for (auto& mat : mesh.groupIndices)
			for (auto& grp : mat)
				pVertices.push_back(*(const Vector3*)(mesh.vertices.data() + 3 * grp.vertex));
		const BIND_FLAGS rt = g_rayTracingBuffers ? BIND_RAY_TRACING : BIND_NONE;
		enh.vertices = CreateImmutableBuffer(device, "Mesh positions", BIND_VERTEX_BUFFER | rt, pVertices.data(), pVertices.size() * 12);

		std::vector<uint32_t> pNormals;
		pNormals.reserve(enh.totVertices);
		for (auto& mat : mesh.groupIndices)
			for (auto& grp : mat)
				pNormals.push_back(NormalToR10G10B10A2((grp.normal < mesh.exactNormals.size() ? mesh.exactNormals[grp.normal] : Mesh::s_normalTable[mesh.normals[grp.normal]]).normal()));
		enh.normals = CreateImmutableBuffer(device, "Mesh normals", BIND_VERTEX_BUFFER, pNormals.data(), pNormals.size() * 4);

		enh.texcoords.resize(mesh.uvLists.size());
		std::vector<float> pUvs;
		for (size_t i = 0; i < mesh.uvLists.size(); i++) {
			auto& uvlist = mesh.uvLists[i];
			pUvs.clear();
			pUvs.reserve(enh.totVertices * 2);
			for (auto& mat : mesh.groupIndices)
				for (auto& grp : mat)
					pUvs.insert(pUvs.end(), { uvlist[2 * grp.uv], uvlist[2 * grp.uv + 1] });
			enh.texcoords[i] = CreateImmutableBuffer(device, "Mesh UVs", BIND_VERTEX_BUFFER, pUvs.data(), pUvs.size() * 4);
		}
		if (!mesh.emblemUvs.empty()) {
			pUvs.clear();
			for (auto& mat : mesh.groupIndices)
				for (auto& grp : mat)
					pUvs.insert(pUvs.end(), { mesh.emblemUvs[2 * grp.uv], mesh.emblemUvs[2 * grp.uv + 1] });
			enh.emblemUvs = CreateImmutableBuffer(device, "Mesh emblem UVs", BIND_VERTEX_BUFFER, pUvs.data(), pUvs.size() * 4);
		}

		std::vector<uint16_t> pIndices;
		for (auto& mat : mesh.polyLists[0].groups) {
			for (auto& tri : mat.tupleIndex)
				pIndices.insert(pIndices.end(), tri.begin(), tri.end());
			enh.totIndices += 3 * mat.tupleIndex.size();
		}
		enh.indices = CreateImmutableBuffer(device, "Mesh indices", BIND_INDEX_BUFFER | rt, pIndices.data(), pIndices.size() * 2);
		// the groups as the draws take them, for the ray-traced shadows' structures
		uint32_t startIndex = 0, startVertex = 0;
		const PolygonList& polylist = mesh.polyLists[0];
		for (size_t g = 0; g < polylist.groups.size(); g++) {
			const uint32_t numIndices = 3 * (uint32_t)polylist.groups[g].tupleIndex.size();
			const uint32_t numVertices = (uint32_t)mesh.groupIndices[g].size();
			enh.rtGroups.push_back({ startIndex, numIndices, startVertex, numVertices });
			startIndex += numIndices;
			startVertex += numVertices;
		}
		return enh;
	}
};

// A float as a 16-bit half (round to nearest; the binding's frame coordinates)
static uint16_t FloatToHalf(float f)
{
	uint32_t x;
	memcpy(&x, &f, 4);
	const uint32_t sign = (x >> 16) & 0x8000;
	int32_t exp = (int32_t)((x >> 23) & 255) - 127 + 15;
	uint32_t mant = x & 0x7FFFFF;
	if (exp <= 0) {
		if (exp < -10)
			return (uint16_t)sign;
		mant |= 0x800000;
		const uint32_t shift = (uint32_t)(14 - exp);
		uint32_t h = mant >> shift;
		if ((mant >> (shift - 1)) & 1)
			h++;
		return (uint16_t)(sign | h);
	}
	if (exp >= 31)
		return (uint16_t)(sign | 0x7C00);
	uint32_t h = sign | ((uint32_t)exp << 10) | (mant >> 13);
	if (mant & 0x1000)
		h++;
	return (uint16_t)h;
}

// GPU vertex animation (docs/formats/anim3.md "For the renderer"): an animation's key frames stay
// packed as the file has them (per axis its own key frames, 10 bits per vertex and axis, three
// vertices to a word) in one buffer, AnimKeys; the vertex shader decodes the two keys around each
// instance's time on each axis and interpolates (instead of every key frame baked unpacked, 16
// bytes per vertex, ~4 GB with the HD models). Header (words): 0 the words per axis key (2 +
// ceil(vertices / 3)), 1-3 each axis' first key, 4-6 each axis' key count, 7 the normals' first
// key, 8 the words per normal key (ceil(normals / 4), a byte each: an index into the normal
// table), 9 the normal key count, 10 flags (1: the model stands still: an HD model whose
// original doesn't fit the animation), 11 the animation's vertex count, 12 its normal count.
// A key: the axis' add and mul (floats), then the packed words.
//
// Each draw vertex of the mesh has a binding (AnimBind, per mesh, DilAnimBind): its position and
// its normal, each either an animated vertex (normal) of the file directly, or (HD models,
// ReplacementBinding) a place in the frame of a triangle of three animated vertices; with
// neither (a vertex no key frame moves) its rest position and normal from the mesh's own vertex
// buffers. So every animated model, original or HD, takes the one path.
static constexpr uint32_t ANIM_HEADER_WORDS = 13;
static constexpr uint32_t ANIM_MAX_KEYS = 1023; // 10 bits in the instance

struct DilAnim
{
	std::vector<uint32_t> animTimes; // every axis' key frame times together (the RT poses)
	std::array<std::vector<uint32_t>, 3> axisTimes;
	std::vector<uint32_t> normalTimes;
	uint32_t duration = 1;
	RefCntAutoPtr<IBuffer> keys;
	IBuffer* bind = nullptr; // the mesh's (Impl::animBinds)
	RefCntAutoPtr<IShaderResourceBinding> binding; // the keys and the binding, made at the first draw
	// the key frames packed (CPU only; thread-safe for different models, once prepared)
	struct Baked {
		std::vector<uint32_t> animTimes, normalTimes, words;
		std::array<std::vector<uint32_t>, 3> axisTimes;
		uint32_t duration = 1;
	};
	static DilAnim create(AnimatedModel* model, IRenderDevice* device) {
		return upload(bake(model), device);
	}
	static DilAnim upload(Baked&& b, IRenderDevice* device) {
		DilAnim enh;
		enh.animTimes = std::move(b.animTimes);
		enh.axisTimes = std::move(b.axisTimes);
		enh.normalTimes = std::move(b.normalTimes);
		enh.duration = b.duration;
		enh.keys = CreateStructuredBuffer(device, "Anim keys", b.words.data(), b.words.size() * 4);
		return enh;
	}
	static Baked bake(AnimatedModel* model) {
		Baked enh;
		model->prepare();
		const Anim& anim = model->anim;
		StaticModel* staticModel = model->getStaticModel();
		staticModel->prepare();
		enh.duration = std::max(anim.duration, 1u);
		std::set<uint32_t> animTimesSet;
		for (int c = 0; c < 3; ++c) {
			animTimesSet.insert(anim.coords[c].frameTimes.begin(), anim.coords[c].frameTimes.end());
			enh.axisTimes[c].assign(anim.coords[c].frameTimes.begin(), anim.coords[c].frameTimes.end());
		}
		enh.animTimes.assign(animTimesSet.begin(), animTimesSet.end());
		if (!enh.animTimes.empty())
			enh.animTimes.back() -= 1; // prevents last frame from becoming first frame
		const auto& nf = anim.normalFrames;
		enh.normalTimes.assign(nf.frameTimes.begin(), nf.frameTimes.end());
		const uint32_t nv = anim.numVertices, perKey = 2 + (nv + 2) / 3;
		const uint32_t nn = nf.numFrames >= 2 ? nf.numNormals : 0, perNormalKey = (nn + 3) / 4;
		std::vector<uint32_t>& w = enh.words;
		w.assign(ANIM_HEADER_WORDS, 0);
		w[0] = perKey;
		for (int c = 0; c < 3; c++) {
			const auto& ac = anim.coords[c];
			w[1 + c] = (uint32_t)w.size();
			w[4 + c] = std::min<uint32_t>(ac.numFrames, ANIM_MAX_KEYS);
			for (uint32_t k = 0; k < w[4 + c]; k++) {
				uint32_t add, mul;
				memcpy(&add, &ac.vertadd[k], 4);
				memcpy(&mul, &ac.vertmul[k], 4);
				w.push_back(add);
				w.push_back(mul);
				const auto& packed = ac.verts[k];
				for (uint32_t i = 0; i < perKey - 2; i++)
					w.push_back(i < packed.size() ? packed[i] : 0);
			}
		}
		w[7] = (uint32_t)w.size();
		w[8] = perNormalKey;
		w[9] = nn ? std::min<uint32_t>(nf.numFrames, ANIM_MAX_KEYS) : 0;
		for (uint32_t k = 0; k < w[9]; k++)
			for (uint32_t i = 0; i < perNormalKey; i++) {
				uint32_t word = 0;
				for (uint32_t j = 0; j < 4 && 4 * i + j < nn; j++)
					word |= (uint32_t)nf.norms[k][4 * i + j] << (8 * j);
				w.push_back(word);
			}
		// an HD model whose original Mesh3 doesn't fit the animation stands still (as before)
		if (const ReplacementBinding* rb = staticModel->getReplacementBinding())
			if (!rb->usable || rb->original.numVertices != anim.numVertices)
				w[10] |= 1;
		w[11] = nv;
		w[12] = nn;
		return enh;
	}
	// the packed key and blend of an instance at an animation time, as Anim::interpolate picks them
	static uint32_t keyAt(const std::vector<uint32_t>& times, uint32_t animtime, float& blend) {
		const size_t n = std::min<size_t>(times.size(), ANIM_MAX_KEYS);
		blend = 0.0f;
		if (n < 2)
			return 0;
		size_t frame = 0;
		for (; frame < n - 1; frame++)
			if (times[frame + 1] >= animtime)
				break;
		frame = std::min(frame, n - 2);
		blend = std::clamp((float)((int64_t)animtime - times[frame]) / (float)std::max<int64_t>((int64_t)times[frame + 1] - times[frame], 1), 0.0f, 1.0f);
		return (uint32_t)frame;
	}
	// the instance's three words: per axis its key (10 bits) and blend (16 bits); in their top 6
	// bits the normals' key (6 + 4 bits) and blend (6 bits)
	void instanceWords(uint32_t time, uint32_t out[3]) const {
		const uint32_t animtime = ((int32_t)time < 0 ? 0u : time) % duration;
		for (int c = 0; c < 3; c++) {
			float t;
			const uint32_t k = keyAt(axisTimes[c], animtime, t);
			out[c] = k | (uint32_t)std::lround(t * 65535.0f) << 10;
		}
		float nt;
		const uint32_t nk = keyAt(normalTimes, animtime, nt);
		out[0] |= (nk & 63) << 26;
		out[1] |= ((nk >> 6) & 15) << 26;
		out[2] |= (uint32_t)std::lround(nt * 63.0f) << 26;
	}
};

// A mesh's AnimBind (see DilAnim): per draw vertex 6 words, its position and its normal, each
// [v0 | v1 << 16, v2 | half(a) << 16, half(b) | half(c) << 16]: v1 0xFFFF the animated vertex
// (normal) v0 itself (v0 0xFFFF: none, the rest pose), else the triangle v0 v1 v2 and the place
// a, b, c in its frame (the two edges from v0 and the normal). Indices into the animation's
// vertices (normals), the files' order (the inverse of the mesh's remappers).
static std::vector<uint32_t> BakeAnimBind(StaticModel* staticModel)
{
	staticModel->prepare();
	const Mesh& mesh = staticModel->mesh;
	const ReplacementBinding* rb = staticModel->getReplacementBinding();
	auto inverse = [](const DynArray<uint16_t>& remap, size_t count) {
		std::vector<uint32_t> inv(count, 0xFFFF);
		for (size_t i = 0; i < remap.size(); i++)
			if (remap[i] < count && i < 0xFFFF)
				inv[remap[i]] = (uint32_t)i;
		return inv;
	};
	std::vector<uint32_t> words;
	auto direct = [&](uint32_t index) {
		words.push_back((index & 0xFFFF) | 0xFFFF0000u);
		words.push_back(0);
		words.push_back(0);
	};
	auto triangle = [&](const ReplacementBinding::Bind& b, const std::vector<uint32_t>& inv) {
		uint32_t v[3];
		for (int j = 0; j < 3; j++) {
			v[j] = b.v[j] < inv.size() ? inv[b.v[j]] : 0xFFFF;
			if (v[j] == 0xFFFF) { direct(0xFFFF); return; }
		}
		words.push_back(v[0] | v[1] << 16);
		words.push_back(v[2] | (uint32_t)FloatToHalf(b.a) << 16);
		words.push_back(FloatToHalf(b.b) | (uint32_t)FloatToHalf(b.c) << 16);
	};
	if (rb && rb->usable) {
		const Mesh& om = rb->original;
		const std::vector<uint32_t> invV = inverse(om.vertexRemapper, om.vertices.size() / 3);
		for (auto& grp : mesh.groupIndices)
			for (auto& t : grp) {
				if (t.vertex < rb->vertices.size()) triangle(rb->vertices[t.vertex], invV); else direct(0xFFFF);
				if (t.normal < rb->normals.size()) triangle(rb->normals[t.normal], invV); else direct(0xFFFF);
			}
	}
	else if (rb) { // an HD model that can't follow: the rest pose
		for (auto& grp : mesh.groupIndices)
			for (size_t i = 0; i < grp.size(); i++) { direct(0xFFFF); direct(0xFFFF); }
	}
	else {
		const std::vector<uint32_t> invV = inverse(mesh.vertexRemapper, mesh.vertices.size() / 3);
		const std::vector<uint32_t> invN = inverse(mesh.normalRemapper, mesh.normals.size());
		for (auto& grp : mesh.groupIndices)
			for (auto& t : grp) {
				direct(t.vertex < invV.size() ? invV[t.vertex] : 0xFFFF);
				direct(t.normal < invN.size() ? invN[t.normal] : 0xFFFF);
			}
	}
	return words;
}


// One instance of a draw (the instance vertex buffer)
struct Instance {
	Matrix transform; // transposed: its columns
	uint32_t anim[3] = {}; // animated: its keys and blends (DilAnim::instanceWords)
	uint32_t flags = 0;
};
static_assert(sizeof(Instance) == 80);

// An instance of the motion vectors' draw: now and in the last frame
struct MotionInstance {
	Instance current, previous;
};
static_assert(sizeof(MotionInstance) == 160);

// The forest's GPU copy (Forest.h): every slot's instance (as the vertex shader reads it) and its
// bounding sphere, group (model and UV set) and state, kept between frames and updated per slot
// changed. Per pass a compute shader culls them against the pass's view (and the casters' flags
// of a shadow pass) into a compact region per group, and writes the indirect draws' instance
// counts; the draws then read the compact regions as their instance buffer (StartInstance: the
// region's start). Two regions per group: every instance (drawn with the bark materials), and
// those whose leaves are drawn (not bare: SEFLAG_BARE with bark, or charred).
static const char forestCullCode[] = R"---(
cbuffer CullBuffer
{
	float4 Planes[6];
	uint4 Info; // the slots, the casters' flags (0: all), the groups, the draws
};
ByteAddressBuffer Instances; // 80 bytes a slot
ByteAddressBuffer Cull;      // 32: centre, radius; group, flags, state (1 hidden, 2 leaves not drawn)
ByteAddressBuffer Groups;    // 16: region all, region leaves
ByteAddressBuffer Draws;     // 32: index count, first index, base vertex, group; region kind (0 all, 1 leaves)
RWByteAddressBuffer Counters; // 2 per group
RWByteAddressBuffer Compact;  // 80 bytes an instance
RWByteAddressBuffer Args;     // 20 bytes a draw

[numthreads(64, 1, 1)]
void CSClear(uint3 id : SV_DispatchThreadID)
{
	if (id.x < Info.z * 2)
		Counters.Store(id.x * 4, 0);
}

void CopyInstance(uint from, uint to)
{
	for (uint k = 0; k < 5; k++)
		Compact.Store4(to * 80 + k * 16, Instances.Load4(from * 80 + k * 16));
}

[numthreads(64, 1, 1)]
void CSCull(uint3 id : SV_DispatchThreadID)
{
	uint i = id.x;
	if (i >= Info.x)
		return;
	float4 s = asfloat(Cull.Load4(i * 32));
	uint4 c = Cull.Load4(i * 32 + 16);
	if ((c.z & 1) != 0 || (Info.y != 0 && (c.y & Info.y) == 0))
		return;
	[unroll] for (uint p = 0; p < 6; p++)
		if (dot(Planes[p].xyz, s.xyz) + Planes[p].w < -s.w)
			return;
	uint2 g = Groups.Load2(c.x * 16);
	uint n;
	Counters.InterlockedAdd(c.x * 8, 1, n);
	CopyInstance(i, g.x + n);
	if ((c.z & 2) == 0) {
		Counters.InterlockedAdd(c.x * 8 + 4, 1, n);
		CopyInstance(i, g.y + n);
	}
}

[numthreads(64, 1, 1)]
void CSArgs(uint3 id : SV_DispatchThreadID)
{
	if (id.x >= Info.w)
		return;
	uint4 d = Draws.Load4(id.x * 32);
	uint kind = Draws.Load(id.x * 32 + 16);
	uint n = Counters.Load(d.w * 8 + kind * 4);
	Args.Store4(id.x * 20, uint4(d.x, n, d.y, d.z));
	Args.Store(id.x * 20 + 16, 0); // (the region: the instance buffer's offset; Vulkan's indirect first instance is optional)
}
)---";

// a tree's material without its leaves: its bark (SEFLAG_BARE draws only that)
static bool IsBarkTexture(const std::string& f)
{
	std::string l = f;
	for (char& c : l) c = (char)tolower((unsigned char)c);
	return l.find("bark") != std::string::npos;
}

struct ForestGpu {
	struct Material { uint32_t matId; texture tex; bool alpha, bark; uint32_t firstDraw, drawCount; };
	struct Group {
		StaticModel* model;
		int uvSet;
		uint32_t members = 0, capacity = 0, regionA = 0, regionB = 0;
		std::vector<Material> materials;
	};
	struct Draw { uint32_t indexCount, firstIndex, baseVertex, group, kind, pad[3]; };
	struct CullEntry { float centre[3], radius; uint32_t group, flags, state, pad; };
	std::vector<Group> groups;
	std::map<std::pair<StaticModel*, int>, uint32_t> groupOf;
	std::vector<int32_t> slotGroup;
	std::vector<Draw> draws;
	uint32_t slots = 0, slotCapacity = 0, compactSize = 0;
	RefCntAutoPtr<IBuffer> instances, cull, groupBuf, drawBuf, counters, compact, args, constants;
	RefCntAutoPtr<IPipelineState> psos[3]; // clear, cull, arguments
	RefCntAutoPtr<IShaderResourceBinding> srbs[3];
	bool buffersBound = false;
	uint64_t syncedFrame = ~0ull;
	// slots changed this frame for the ray-traced structures (all: rebuilt)
	std::vector<uint32_t> changedForRt;
	bool rebuiltForRt = true;

	static RefCntAutoPtr<IBuffer> rawBuffer(IRenderDevice* device, const char* name, uint64_t size, BIND_FLAGS bind)
	{
		BufferDesc d;
		d.Name = name;
		d.Size = std::max<uint64_t>((size + 15) & ~15ull, 16);
		d.BindFlags = bind;
		d.Usage = USAGE_DEFAULT;
		d.Mode = BUFFER_MODE_RAW;
		RefCntAutoPtr<IBuffer> b;
		device->CreateBuffer(d, nullptr, &b);
		if (!b)
			ferr("Diligent: could not create the forest's buffer \"%s\"", name);
		return b;
	}

	void makePipelines(IRenderDevice* device)
	{
		if (psos[1])
			return;
		const char* entries[3] = { "CSClear", "CSCull", "CSArgs" };
		for (int k = 0; k < 3; k++) {
			ShaderCreateInfo sci;
			sci.SourceLanguage = SHADER_SOURCE_LANGUAGE_HLSL;
			sci.Source = forestCullCode;
			sci.SourceLength = sizeof(forestCullCode) - 1;
			sci.EntryPoint = entries[k];
			sci.Desc.ShaderType = SHADER_TYPE_COMPUTE;
			sci.Desc.Name = entries[k];
			RefCntAutoPtr<IShader> shader;
			ShaderCache::CreateShader(device, sci, &shader);
			if (!shader)
				ferr("Diligent: failed to compile the forest's shader %s", entries[k]);
			ComputePipelineStateCreateInfo ci;
			ci.PSODesc.Name = entries[k];
			ci.PSODesc.PipelineType = PIPELINE_TYPE_COMPUTE;
			ci.PSODesc.ResourceLayout.DefaultVariableType = SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE;
			ci.pCS = shader;
			ShaderCache::CreateComputePipeline(device, ci, &psos[k]);
			if (!psos[k])
				ferr("Diligent: could not create the forest's pipeline %s", entries[k]);
			psos[k]->CreateShaderResourceBinding(&srbs[k], true);
		}
		BufferDesc cb;
		cb.Name = "Forest cull constants";
		cb.Size = 112;
		cb.BindFlags = BIND_UNIFORM_BUFFER;
		cb.Usage = USAGE_DYNAMIC;
		cb.CPUAccessFlags = CPU_ACCESS_WRITE;
		device->CreateBuffer(cb, nullptr, &constants);
	}

	void bind()
	{
		// (new bindings each time: a mutable variable is set once, a second Set is ignored, and
		// the passes kept writing the buffers replaced by a rebuild)
		for (int k = 0; k < 3; k++) {
			srbs[k].Release();
			psos[k]->CreateShaderResourceBinding(&srbs[k], true);
		}
		for (auto& srb : srbs) {
			auto set = [&](const char* name, IDeviceObject* view) {
				if (IShaderResourceVariable* v = srb->GetVariableByName(SHADER_TYPE_COMPUTE, name))
					v->Set(view);
			};
			set("CullBuffer", constants);
			set("Instances", instances->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
			set("Cull", cull->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
			set("Groups", groupBuf->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
			set("Draws", drawBuf->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
			set("Counters", counters->GetDefaultView(BUFFER_VIEW_UNORDERED_ACCESS));
			set("Compact", compact->GetDefaultView(BUFFER_VIEW_UNORDERED_ACCESS));
			set("Args", args->GetDefaultView(BUFFER_VIEW_UNORDERED_ACCESS));
		}
		buffersBound = true;
	}
};

// Half the side of the square around the camera's view centre covered by the static shadow map
static constexpr float STATIC_SHADOW_RADIUS = 200.0f;
static constexpr float STATIC_SHADOW_DEPTH = 1000.0f;

// The trees in the wind (Wind.h, WindBend, TreeWind.h): the lean by the wind now (with its gust),
// a crown 10 m up moving 4 cm in still air, 13 cm in a gentle breeze, 30 in a fresh one, 84 in a
// gale; once a frame, the frame before's kept (prev) for the motion vectors. The scene's shaders
// and the shadow structures' bend read the same
static const float* TreeWindNow(uint64_t frameIndex, bool prev)
{
	static float cur[4] = {}, prv[4] = {};
	static uint64_t frame = ~0ull;
	if (frameIndex != frame) {
		const bool first = frame == ~0ull;
		frame = frameIndex;
		const float a = 0.04f + 0.8f * std::pow(g_wind.strength(), 1.6f);
		const float next[4] = { g_wind.dir.x * a, g_wind.dir.z * a, (float)g_wind.swayClock, (float)std::clamp(g_renderSettings.windTrees, 0, 2) };
		std::copy_n(first ? next : cur, 4, prv);
		std::copy_n(next, 4, cur);
	}
	return prev ? prv : cur;
}

// The night's share of the windows' cast light: 1 - daylight, and no brighter than at midnight
// through the dawn and the dusk. With the Physical sky the grade lifts to the day's from 8 degrees
// under the horizon, while the night's lights only fade once the sun is 11 degrees up. So at
// sunrise they shone at nearly full strength under a nearly full grade: twice as bright and more
// saturated than at midnight (the user's Manor, 2026-11-12). Taken down by how much more the grade
// lets through now than at night (the clouds' and the flash's part out of both): ungraded (Ultra's
// emitter lights, CastLightOn makes up half the grade's darkening) by the square root of the
// night's grade over the grade now, graded (High's emission map in BounceLight) by the ratio itself
static float NightCastShare(bool ungraded)
{
	if (!g_environment.active)
		return 0.0f;
	const float night = 1.0f - g_environment.sun.daylight;
	const float base = g_environment.exposure / ((1.0f - 0.18f * g_environment.cloudCover) * (1.0f + g_environment.flashLight));
	const float r = 0.42f / std::max(base, 0.42f);
	return night * (ungraded ? std::sqrt(r) : r);
}

struct DiligentEnhancedSceneRenderer::Impl {
	std::map<StaticModel*, DilMesh> meshMap;
	std::map<StaticModel*, bool> hasBark; // a tree's model with bark (SEFLAG_BARE draws only that)
	ForestGpu forest; // the forest's GPU copy (Forest.h)
	std::map<AnimatedModel*, DilAnim> animMap;
	std::map<StaticModel*, RefCntAutoPtr<IBuffer>> animBinds; // per animated mesh (BakeAnimBind)
	RefCntAutoPtr<IBuffer> normalTable;
	// the ray-traced shadows' animated poses built this frame (a few a frame, the rest later)
	uint64_t poseFrame = ~0ull;
	int posesBuilt = 0;
	double poseMs = 0.0;
	std::vector<Vector3> poseScratch; // (the pose's positions, reused)
	IBuffer* animBind(StaticModel* staticModel, IRenderDevice* device) {
		auto& b = animBinds[staticModel];
		if (!b) {
			const std::vector<uint32_t> words = BakeAnimBind(staticModel);
			b = CreateStructuredBuffer(device, "Anim binding", words.data(), words.size() * 4);
		}
		return b;
	}
	// Textures (one binding per texture), and the frame's environment (the cloud map)
	RefCntAutoPtr<IPipelineResourceSignature> signature, envSignature, animSignature;
	// [animated][alpha test]
	RefCntAutoPtr<IPipelineState> pipelines[2][2], shadowPipelines[2][2], motionPipelines[2][2];
	// the scene's (DiligentGfx::sceneFormat, RGBA16F): the world's models into the float
	// scene target; pipelines then for the back buffer (a unit's portrait over the HUD)
	RefCntAutoPtr<IPipelineState> floatPipelines[2][2];
	using PsoTable = RefCntAutoPtr<IPipelineState>[2][2];
	PsoTable& colourPipelines(DiligentGfx* g)
	{
		return floatPipelines[0][0] && g->CurrentColorFormat() == g->sceneFormat ? floatPipelines : pipelines;
	}
	// the depth pre-pass's (renderDepth): depthOnly while it draws; prepared after it, until the
	// shading's render()
	RefCntAutoPtr<IPipelineState> depthPipelines[2][2];
	bool depthOnly = false, prepared = false;
	ITextureView* depthTarget = nullptr; // renderDepth's
	// the dynamic GI's models from above (DiligentGI): into ShadowEnvironment::giCapture
	RefCntAutoPtr<IPipelineState> giPipelines[2][2];
	// and the light they give off (added up, no depth), drawn only once a material has an
	// emissive map (anyEmissive)
	RefCntAutoPtr<IPipelineState> giEmitPipelines[2][2];
	bool anyEmissive = false;
	// per texture and material colour (Material::colour, its MaterialBuffer in the binding): the
	// binding, its textures (albedo, normal, ORM, emissive, height; null: the default) and their
	// generations when it was made (TouchTexture), the frame they were last checked
	struct TextureBinding {
		RefCntAutoPtr<IShaderResourceBinding> srb;
		RefCntAutoPtr<IBuffer> colour;
		texture maps[7] = {};
		uint32_t gens[7] = {};
		bool mapsKnown = false;
		uint64_t checked = ~0ull;
	};
	// (key: the texture, the colour, the team flags: Material::team, Material::emblem)
	std::map<std::pair<texture, std::array<float, 7>>, TextureBinding> textureBindings;
	static std::pair<texture, std::array<float, 7>> bindingKey(texture tex, const Material& mat) {
		return { tex, { mat.colour[0], mat.colour[1], mat.colour[2], mat.team ? 1.0f : 0.0f, mat.emblem ? 1.0f : 0.0f, mat.transmission, mat.skin ? 1.0f : 0.0f } };
	}
	// the emblem slots' texture array (TeamEmblems), a slice per slot with its mips, and each
	// slot's generation on the GPU (uploadEmblems)
	RefCntAutoPtr<ITexture> emblems;
	std::array<uint32_t, TeamEmblems::SLOTS> emblemGens = {};
	void uploadEmblems(IDeviceContext* ctx);
	// a material binding's maps (the override pack's beside its texture: <texture>_albedo,
	// _normal, _orm, _emissive, _height; .png, .tga, .dds or .ktx2) and its colour buffer; the
	// maps' files are loaded here (the preload does it for every material: at the first draw a
	// HD model's four 4096 x 4096 maps were read and decoded then, a stall of up to 1.4 s)
	void resolveMaps(TextureBinding& e, texture tex, const Material& mat, IRenderDevice* device, Scene* scene) {
		e.mapsKnown = true;
		const std::string& filename = mat.textureFilename;
		auto overrideMap = [&](const char* suffix) -> texture {
			const std::string base = filename.substr(0, filename.find_last_of('.'));
			for (const char* ext : { ".png", ".tga", ".dds", ".ktx2" }) {
				const std::string name = base + suffix + ext;
				if (FileExists((scene->texCache.directory + name).c_str()))
					return scene->texCache.getTexture(name.c_str());
			}
			return nullptr;
		};
		texture albedo = overrideMap("_albedo");
		e.maps[0] = albedo ? albedo : tex;
		e.maps[1] = overrideMap("_normal");
		e.maps[2] = overrideMap("_orm");
		e.maps[3] = overrideMap("_emissive");
		e.maps[4] = overrideMap("_height");
		// the light through it (LeafThrough): glTF's texture, else the override pack's map
		if (!mat.transmissionTexture.empty() && FileExists((scene->texCache.directory + mat.transmissionTexture).c_str()))
			e.maps[5] = scene->texCache.getTexture(mat.transmissionTexture.c_str());
		const float transmissionMode = e.maps[5] ? 2.0f : (e.maps[5] = overrideMap("_transmission")) ? 1.0f : 0.0f;
		// skin (SkinShare): the override pack's map, else all of it with glTF's wkSkin
		e.maps[6] = overrideMap("_subsurface");
		const float skinMode = e.maps[6] ? 2.0f : mat.skin ? 1.0f : 0.0f;
		anyEmissive |= e.maps[3] != nullptr;
		const float colour[12] = { mat.colour[0], mat.colour[1], mat.colour[2], 1.0f, mat.team ? 1.0f : 0.0f, mat.emblem ? 1.0f : 0.0f, mat.transmission, transmissionMode,
			skinMode, 0, 0, 0 };
		BufferDesc bd;
		bd.Name = "Material colour";
		bd.Size = sizeof(colour);
		bd.BindFlags = BIND_UNIFORM_BUFFER;
		bd.Usage = USAGE_IMMUTABLE;
		BufferData init{ colour, sizeof(colour) };
		device->CreateBuffer(bd, &init, &e.colour);
		if (getenv("WKBAI_MODEL_DEBUG") && filename.find("_hd") != std::string::npos)
			printf("MODELDBG maps of '%s' (dir '%s'): albedo %d normal %d orm %d emissive %d height %d\n", filename.c_str(), scene->texCache.directory.c_str(),
				albedo != nullptr, e.maps[1] != nullptr, e.maps[2] != nullptr, e.maps[3] != nullptr, e.maps[4] != nullptr);
	}
	texture deriveNormal = nullptr, defaultOrm = nullptr, noEmission = nullptr, noHeight = nullptr, noTransmission = nullptr; // the override maps' defaults

	// Ultra GI (RenderSettings::dynamicGI 3): the light of the emissive maps from where their
	// glowing texels sit on the mesh, instead of the round pool per building. Per model and
	// material, worked out once (emittersOf): the glowing texels sampled over the triangles
	// (about one sample per 2 x 2 texels), gathered into lights by place and the way they face
	// (cells of 1.5 units, wider until at most MAX_EMITTERS remain): a lit window becomes one
	// light just in front of it, facing out, a fire one all round. Their light: the always-on
	// part and the night part (the texels' alpha). How bright a light is follows the emissive
	// texture's brightness there (the mean of its glowing texels, times EMITTER_STRENGTH, at the
	// source), how far it reaches the size of the glowing area (EMITTER_REACH x the square root
	// of its area, 3-24 units): a small dim window lights the ground below it, a big bright
	// forge a wide patch, both as bright near the source as their texels are.
	struct Emitter {
		Vector3 pos, facing; // the model's space
		float directional = 0; // 1: all of it faces one way (a window), 0: all round
		float always[3] = {}, night[3] = {}; // at the source
		float radius = 3; // its reach (from its area)
		float size2 = 1; // its core (softening): a third of the reach, squared
	};
	static constexpr size_t MAX_EMITTERS = 24;
	static constexpr float EMITTER_DAY_SHARE = 0.3f;
	static constexpr float EMITTER_STRENGTH = 6.0f, EMITTER_REACH = 12.0f; // the user's pick at night (4 Peaks town)
	// the emissive maps' texels (0-1 as the shaders take them, at most 256 x 256), by file
	struct EmissiveTexels { int w = 0, h = 0; std::vector<float> rgba; };
	std::map<std::string, EmissiveTexels> emissiveTexels;
	std::map<std::pair<StaticModel*, uint32_t>, std::vector<Emitter>> emitters;
	// the emissive map's file beside the material's texture (as resolveMaps finds it), or ""
	static std::string emissivePath(const Material& mat, Scene* scene) {
		const std::string& filename = mat.textureFilename;
		const std::string base = filename.substr(0, filename.find_last_of('.'));
		for (const char* ext : { ".png", ".tga", ".dds", ".ktx2" }) {
			const std::string path = scene->texCache.directory + base + "_emissive" + ext;
			if (FileExists(path.c_str()))
				return path;
		}
		return {};
	}
	const EmissiveTexels& texelsOf(const std::string& path) {
		auto it = emissiveTexels.find(path);
		if (it != emissiveTexels.end())
			return it->second;
		EmissiveTexels& t = emissiveTexels[path];
		Bitmap bm = Bitmap::loadBitmap(path.c_str());
		if (bm.format != BMFORMAT_R8G8B8A8)
			bm = bm.convertToR8G8B8A8();
		if (bm.width <= 0 || bm.height <= 0 || bm.format != BMFORMAT_R8G8B8A8)
			return t;
		// boxed down to at most 256 on a side
		int step = 1;
		while (bm.width / step > 256 || bm.height / step > 256)
			step *= 2;
		t.w = std::max(1, bm.width / step);
		t.h = std::max(1, bm.height / step);
		t.rgba.assign((size_t)t.w * t.h * 4, 0.0f);
		const float norm = 1.0f / (255.0f * step * step);
		for (int y = 0; y < t.h * step && y < bm.height; y++)
			for (int x = 0; x < t.w * step && x < bm.width; x++) {
				const uint8_t* px = bm.pixels.data() + ((size_t)y * bm.width + x) * 4;
				float* out = &t.rgba[((size_t)(y / step) * t.w + x / step) * 4];
				for (int c = 0; c < 4; c++)
					out[c] += px[c] * norm;
			}
		return t;
	}
	const std::vector<Emitter>& emittersOf(StaticModel* model, uint32_t matId, const Material& mat, Scene* scene) {
		const auto key = std::make_pair(model, matId);
		auto found = emitters.find(key);
		if (found != emitters.end())
			return found->second;
		std::vector<Emitter>& out = emitters[key];
		const std::string path = emissivePath(mat, scene);
		if (path.empty())
			return out;
		const EmissiveTexels& tx = texelsOf(path);
		model->prepare();
		const Mesh& mesh = model->mesh;
		if (tx.w == 0 || mesh.uvLists.size() == 0 || mesh.polyLists.size() == 0)
			return out;
		struct Sample { Vector3 p, n; float always[3], night[3]; float area, lum; };
		std::vector<Sample> samples;
		const auto& uvs = mesh.uvLists[0];
		const PolygonList& polylist = mesh.polyLists[0];
		auto normalOf = [&](const IndexTuple& t) {
			return t.normal < mesh.exactNormals.size() ? mesh.exactNormals[t.normal] : Mesh::s_normalTable[mesh.normals[t.normal]];
		};
		for (size_t g = 0; g < polylist.groups.size() && g < mesh.groupIndices.size(); g++) {
			if (model->matIds[g] != matId)
				continue;
			const auto& tuples = mesh.groupIndices[g];
			for (const auto& tri : polylist.groups[g].tupleIndex) {
				Vector3 v[3], n(0, 0, 0);
				float u[3], w[3];
				for (int k = 0; k < 3; k++) {
					const IndexTuple& t = tuples[tri[k]];
					v[k] = *(const Vector3*)(mesh.vertices.data() + 3 * t.vertex);
					n += normalOf(t);
					u[k] = uvs[2 * t.uv];
					w[k] = uvs[2 * t.uv + 1];
				}
				const float area = 0.5f * (v[1] - v[0]).cross(v[2] - v[0]).len3();
				if (!(area > 1e-6f))
					continue;
				n = n.normal();
				const float uvArea = 0.5f * std::abs((u[1] - u[0]) * (w[2] - w[0]) - (u[2] - u[0]) * (w[1] - w[0])) * tx.w * tx.h;
				// a lattice inside the triangle: n (n + 1) / 2 points, about one per 2 x 2 texels
				const int steps = std::clamp((int)std::ceil(std::sqrt(uvArea * 0.5f)), 1, 64);
				const float each = area / (steps * (steps + 1) * 0.5f);
				for (int i = 0; i < steps; i++)
					for (int j = 0; j < steps - i; j++) {
						const float b1 = (i + 1.0f / 3) / steps, b2 = (j + 1.0f / 3) / steps, b0 = 1 - b1 - b2;
						const float su = b0 * u[0] + b1 * u[1] + b2 * u[2], sv = b0 * w[0] + b1 * w[1] + b2 * w[2];
						int x = (int)std::floor((su - std::floor(su)) * tx.w), y = (int)std::floor((sv - std::floor(sv)) * tx.h);
						x = std::clamp(x, 0, tx.w - 1);
						y = std::clamp(y, 0, tx.h - 1);
						const float* e = &tx.rgba[((size_t)y * tx.w + x) * 4];
						const float lum = 0.299f * e[0] + 0.587f * e[1] + 0.114f * e[2];
						if (lum < 0.03f)
							continue;
						Sample s;
						s.p = v[0] * b0 + v[1] * b1 + v[2] * b2;
						s.n = n;
						for (int c = 0; c < 3; c++) {
							s.always[c] = e[c] * (1 - e[3]) * each;
							s.night[c] = e[c] * e[3] * each;
						}
						s.area = each;
						s.lum = lum * each;
						samples.push_back(s);
					}
			}
		}
		if (samples.empty())
			return out;
		// gathered into cells by place and by the axis they face most along
		struct Acc { Vector3 p, n; float always[3] = {}, night[3] = {}; float area = 0, lum = 0; };
		std::map<std::tuple<int, int, int, int>, Acc> cells;
		for (float cell = 1.5f;; cell *= 1.6f) {
			cells.clear();
			for (const Sample& s : samples) {
				const float ax = std::abs(s.n.x), ay = std::abs(s.n.y), az = std::abs(s.n.z);
				const int facing = ax >= ay && ax >= az ? (s.n.x > 0 ? 0 : 1) : ay >= az ? (s.n.y > 0 ? 2 : 3) : (s.n.z > 0 ? 4 : 5);
				Acc& a = cells[{ (int)std::floor(s.p.x / cell), (int)std::floor(s.p.y / cell), (int)std::floor(s.p.z / cell), facing }];
				a.p += s.p * s.lum;
				a.n += s.n * s.lum;
				for (int c = 0; c < 3; c++) {
					a.always[c] += s.always[c];
					a.night[c] += s.night[c];
				}
				a.area += s.area;
				a.lum += s.lum;
			}
			if (cells.size() <= MAX_EMITTERS || cell > 64)
				break;
		}
		for (const auto& [k, a] : cells) {
			Emitter e;
			const Vector3 n = a.n * (1.0f / a.lum);
			e.directional = std::min(n.len3(), 1.0f);
			e.facing = n.normal();
			e.pos = a.p * (1.0f / a.lum) + e.facing * 0.3f; // just in front of the glowing surface
			// the texels' mean brightness (the sums are over the area), at the source
			e.radius = std::clamp(EMITTER_REACH * std::sqrt(a.area), 3.0f, 24.0f);
			e.size2 = (e.radius / 3) * (e.radius / 3);
			for (int c = 0; c < 3; c++) {
				e.always[c] = a.always[c] / a.area * EMITTER_STRENGTH;
				e.night[c] = a.night[c] / a.area * EMITTER_STRENGTH;
			}
			out.push_back(e);
		}
		return out;
	}
	// This frame's lights of the emissive maps around (ShadowEnvironment::giLights): every
	// drawn entity's emitters over the lights' own square (lightOrigin, lightExtent), the
	// brightest first, binned into giLightGrid by the square their radius covers. Unfaded: the
	// shaders fade them by their distance from the point the camera looks at (NightLightFade),
	// so a moving camera changes nothing here; all of it is worked out again only when the
	// signature changes (the square, the entities with emitters there and where they stand, the
	// light's strengths), else the frame keeps the last (a still town: a walk over its entities)
	std::vector<float> uploadedLights;
	std::vector<uint32_t> uploadedGrid;
	IBuffer* uploadedTo = nullptr;
	uint64_t placedSignature = 0;
	void placeEmitterLights(Scene* scene, DiligentGfx::ShadowEnvironment& shadows, IDeviceContext* ctx) {
		using Env = DiligentGfx::ShadowEnvironment;
		const float night = g_environment.active ? 1.0f - g_environment.sun.daylight : 0.0f;
		const float nightShare = NightCastShare(true);
		const float strength = std::clamp(g_renderSettings.emissiveLightStrength, 0.0f, 3.0f); // the window light setting
		// the always-on lights (fires, forges, lamps) cast EMITTER_DAY_SHARE of their light in a
		// clear day's full sun, more as the day darkens, all of it at night: a fire hardly shows
		// against the sun (the HD session's furnace: clipped yellow pools on the sunlit grass by day,
		// pale ones at night). How bright the day is: the daylight, dimmed by the weather as drawn
		// (the clouds overhead, rain or snow falling, fog: an overcast or stormy day about a third
		// less bright, so its fires show more; the user's point)
		float overcast = 0.0f;
		if (g_environment.active) {
			overcast = std::max({ g_environment.cloudCover, g_environment.rainShown, g_environment.snowShown, g_environment.fog });
			if (g_environment.skyWeather >= 0)
				overcast = std::max(overcast, g_environment.skyCover);
		}
		const float dayBright = (1.0f - night) * (1.0f - 0.65f * std::clamp(overcast, 0.0f, 1.0f));
		const float alwaysShare = EMITTER_DAY_SHARE + (1.0f - EMITTER_DAY_SHARE) * (1.0f - dayBright);
		const float ox = shadows.lightOrigin[0], oz = shadows.lightOrigin[1], ext = shadows.lightExtent;
		// the signature (FNV-1a over the inputs below)
		{
			uint64_t h = 1469598103934665603ull;
			auto mix = [&h](const void* p, size_t n) {
				for (size_t i = 0; i < n; i++) {
					h ^= ((const uint8_t*)p)[i];
					h *= 1099511628211ull;
				}
			};
			const float head[6] = { ox, oz, ext, alwaysShare, nightShare, strength };
			mix(head, sizeof(head));
			const bool refreshNeeded = uploadedTo != shadows.giLights.RawPtr();
			mix(&refreshNeeded, sizeof(refreshNeeded));
			for (const auto& it : scene->matInsts) {
				if (it.second.list.empty())
					continue;
				StaticModel* model = it.first.second->getStaticModel();
				if (emittersOf(model, it.first.first, scene->modelCache->getMaterial(it.first.first), scene).empty())
					continue;
				mix(&model, sizeof(model));
				for (SceneEntity* ent : it.second.list) {
					const Matrix& m = ent->transform;
					if (m._41 < ox - 32 || m._41 > ox + ext + 32 || m._43 < oz - 32 || m._43 > oz + ext + 32)
						continue;
					if (ent->flags & SceneEntity::SEFLAG_DARK)
						continue;
					const float at[6] = { m._41, m._42, m._43, m._11, m._13, m._22 };
					mix(at, sizeof(at));
				}
			}
			if (h == placedSignature)
				return;
			placedSignature = h;
		}
		struct Light { float v[12]; float lum; };
		std::vector<Light> lights;
		for (const auto& it : scene->matInsts) {
			if (it.second.list.empty())
				continue;
			StaticModel* model = it.first.second->getStaticModel();
			const std::vector<Emitter>& list = emittersOf(model, it.first.first, scene->modelCache->getMaterial(it.first.first), scene);
			if (list.empty())
				continue;
			for (SceneEntity* ent : it.second.list) {
				const Matrix& m = ent->transform;
				if (m._41 < ox - 32 || m._41 > ox + ext + 32 || m._43 < oz - 32 || m._43 > oz + ext + 32)
					continue;
				if (ent->flags & SceneEntity::SEFLAG_DARK) // (a ruin: no light)
					continue;
				for (const Emitter& e : list) {
					Light l;
					float lum = 0;
					for (int c = 0; c < 3; c++) {
						// (times its core: the shaders divide by distance squared plus it)
						l.v[4 + c] = (e.always[c] * alwaysShare + e.night[c] * nightShare) * e.size2 * strength;
						lum += l.v[4 + c] * (c == 0 ? 0.299f : c == 1 ? 0.587f : 0.114f);
					}
					if (lum < 1e-3f)
						continue;
					const Vector3 p = e.pos.transform(m), f = e.facing.transformNormal(m).normal();
					l.v[0] = p.x; l.v[1] = p.y; l.v[2] = p.z;
					l.v[3] = e.radius;
					l.v[7] = e.size2;
					l.v[8] = f.x; l.v[9] = f.y; l.v[10] = f.z; l.v[11] = e.directional;
					l.lum = lum;
					lights.push_back(l);
				}
			}
		}
		std::sort(lights.begin(), lights.end(), [](const Light& a, const Light& b) { return a.lum > b.lum; });
		if (lights.size() > (size_t)Env::MAX_GI_LIGHTS)
			lights.resize(Env::MAX_GI_LIGHTS);
		std::vector<float> data(lights.size() * 12);
		std::vector<uint32_t> grid((size_t)Env::GI_LIGHT_CELLS * Env::GI_LIGHT_CELLS * Env::GI_CELL_SLOTS, 0);
		const float cellSize = ext / Env::GI_LIGHT_CELLS;
		for (size_t i = 0; i < lights.size(); i++) {
			const Light& l = lights[i];
			std::copy_n(l.v, 12, &data[i * 12]);
			const int x0 = std::max(0, (int)std::floor((l.v[0] - l.v[3] - ox) / cellSize)), x1 = std::min(Env::GI_LIGHT_CELLS - 1, (int)std::floor((l.v[0] + l.v[3] - ox) / cellSize));
			const int z0 = std::max(0, (int)std::floor((l.v[2] - l.v[3] - oz) / cellSize)), z1 = std::min(Env::GI_LIGHT_CELLS - 1, (int)std::floor((l.v[2] + l.v[3] - oz) / cellSize));
			for (int z = z0; z <= z1; z++)
				for (int x = x0; x <= x1; x++) {
					uint32_t* cell = &grid[((size_t)z * Env::GI_LIGHT_CELLS + x) * Env::GI_CELL_SLOTS];
					if (cell[0] < (uint32_t)Env::GI_CELL_SLOTS - 1)
						cell[1 + cell[0]++] = (uint32_t)i;
				}
		}
		// uploaded when they changed (the buildings' lights stay put: most frames not) or the
		// buffers are new
		const bool refresh = uploadedTo != shadows.giLights.RawPtr();
		uploadedTo = shadows.giLights.RawPtr();
		if (refresh || data != uploadedLights) {
			if (!data.empty())
				ctx->UpdateBuffer(shadows.giLights, 0, data.size() * 4, data.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			uploadedLights = data;
		}
		if (refresh || grid != uploadedGrid) {
			ctx->UpdateBuffer(shadows.giLightGrid, 0, grid.size() * 4, grid.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			uploadedGrid = std::move(grid);
		}
		shadows.giLightCount = (int)lights.size();
		g_giEmitterLights = shadows.giLightCount;
	}
	texture standIn = nullptr, standInClear = nullptr;
	RefCntAutoPtr<IShaderResourceBinding> envBinding;
	ITextureView* envCloudMap = nullptr;
	ITextureView* occHeights = nullptr; // the terrain heights bound to the sky light's pass
	RefCntAutoPtr<IBuffer> sceneConstBuffer, sunConstBuffer, motionConstBuffer;
	// the motion vectors' camera (unjittered view-projection) and the frame it was drawn in
	Matrix motionViewProj;
	uint64_t motionFrame = ~0ull;
	// instances per draw: every instance has its own key frame, so a draw takes all the instances
	// of a model, material and team colour (80 bytes each, streamed)
	static constexpr size_t MAX_INSTANCES = 1024;
};

// The emblem slots that changed since they went up (TeamEmblems' generations: the defaults at
// the first frame, a player's own emblem whenever it is set), each slice with its mips (a box
// filter, the colours weighted by their alpha so that the transparent texels don't darken the edge)
void DiligentEnhancedSceneRenderer::Impl::uploadEmblems(IDeviceContext* ctx)
{
	TeamEmblems& te = TeamEmblems::get();
	te.loadDefaults();
	const int levels = (int)emblems->GetDesc().MipLevels;
	for (int slot = 0; slot < TeamEmblems::SLOTS; slot++) {
		if (emblemGens[slot] == te.generation(slot))
			continue;
		emblemGens[slot] = te.generation(slot);
		int size = TeamEmblems::SIZE;
		std::vector<uint8_t> level(te.pixels(slot), te.pixels(slot) + (size_t)size * size * 4), next;
		for (int mip = 0; mip < levels && size >= 1; mip++) {
			TextureSubResData sub;
			sub.pData = level.data();
			sub.Stride = (Uint64)size * 4;
			ctx->UpdateTexture(emblems, mip, slot, Box(0, size, 0, size), sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			if (size == 1)
				break;
			const int half = size / 2;
			next.assign((size_t)half * half * 4, 0);
			for (int y = 0; y < half; y++)
				for (int x = 0; x < half; x++) {
					float acc[4] = {};
					for (int dy = 0; dy < 2; dy++)
						for (int dx = 0; dx < 2; dx++) {
							const uint8_t* q = &level[((size_t)(y * 2 + dy) * size + x * 2 + dx) * 4];
							for (int c = 0; c < 3; c++)
								acc[c] += q[c] * (float)q[3];
							acc[3] += q[3];
						}
					uint8_t* o = &next[((size_t)y * half + x) * 4];
					for (int c = 0; c < 3; c++)
						o[c] = (uint8_t)(acc[3] > 0 ? std::min(255.0f, acc[c] / acc[3] + 0.5f) : 0);
					o[3] = (uint8_t)(acc[3] / 4 + 0.5f);
				}
			level.swap(next);
			size = half;
		}
	}
}

DiligentEnhancedSceneRenderer::~DiligentEnhancedSceneRenderer()
{
	delete _impl;
}

void DiligentEnhancedSceneRenderer::init()
{
	_impl = new Impl;
	DiligentGfx* dgfx = (DiligentGfx*)gfx;
	IRenderDevice* device = dgfx->device;

	BufferDesc cbDesc;
	cbDesc.Size = 32;
	cbDesc.BindFlags = BIND_UNIFORM_BUFFER;
	cbDesc.Usage = USAGE_DYNAMIC;
	cbDesc.CPUAccessFlags = CPU_ACCESS_WRITE;
	cbDesc.Name = "Scene constants";
	device->CreateBuffer(cbDesc, nullptr, &_impl->sceneConstBuffer);
	cbDesc.Name = "Scene sun";
	cbDesc.Size = 864;
	device->CreateBuffer(cbDesc, nullptr, &_impl->sunConstBuffer);
	cbDesc.Name = "Scene motion";
	cbDesc.Size = 128;
	device->CreateBuffer(cbDesc, nullptr, &_impl->motionConstBuffer);


	const PipelineResourceDesc resources[] = {
		{ SHADER_TYPE_VERTEX, "TransformBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "FogBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "SunBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX, "SceneBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_VERTEX, "MotionBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "inpTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "normalMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "ormMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "emissiveMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "heightMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "transmissionMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "subsurfaceMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "MaterialBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_PIXEL, "teamEmblems", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
	};
	SamplerDesc sampler; // D3D11's default sampler: trilinear, clamped
	sampler.AddressU = sampler.AddressV = sampler.AddressW = TEXTURE_ADDRESS_CLAMP;
	if (g_renderSettings.anisotropy > 1) { // RenderSettings::anisotropy
		sampler.MinFilter = sampler.MagFilter = sampler.MipFilter = FILTER_TYPE_ANISOTROPIC;
		sampler.MaxAnisotropy = std::clamp(g_renderSettings.anisotropy, 1, 16);
	}
	SamplerDesc emblemSampler; // trilinear, clamped (outside 0..1 the shader shows none)
	emblemSampler.AddressU = emblemSampler.AddressV = emblemSampler.AddressW = TEXTURE_ADDRESS_CLAMP;
	const ImmutableSamplerDesc samplers[] = { { SHADER_TYPE_PIXEL, "inpSampler", sampler }, { SHADER_TYPE_PIXEL, "emblemSampler", emblemSampler } };
	PipelineResourceSignatureDesc sigDesc;
	sigDesc.Name = "Enhanced scene resources";
	sigDesc.Resources = resources;
	sigDesc.NumResources = (Uint32)std::size(resources);
	sigDesc.ImmutableSamplers = samplers;
	sigDesc.NumImmutableSamplers = (Uint32)std::size(samplers);
	device->CreatePipelineResourceSignature(sigDesc, &_impl->signature);
	if (!_impl->signature)
		ferr("Diligent: could not create the enhanced scene resource signature.");
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "TransformBuffer")->Set(dgfx->transformBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "FogBuffer")->Set(dgfx->fogBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "FogBuffer")->Set(dgfx->fogBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "SunBuffer")->Set(_impl->sunConstBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "SunBuffer")->Set(_impl->sunConstBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "SceneBuffer")->Set(_impl->sceneConstBuffer);
	_impl->signature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "MotionBuffer")->Set(_impl->motionConstBuffer);
	{
		// the emblem slots, filled at the first frame (uploadEmblems)
		TextureDesc td;
		td.Name = "Team emblems";
		td.Type = RESOURCE_DIM_TEX_2D_ARRAY;
		td.Width = td.Height = TeamEmblems::SIZE;
		td.ArraySize = TeamEmblems::SLOTS;
		td.MipLevels = 0; // the whole chain
		td.Format = TEX_FORMAT_RGBA8_UNORM;
		td.BindFlags = BIND_SHADER_RESOURCE;
		td.Usage = USAGE_DEFAULT;
		device->CreateTexture(td, nullptr, &_impl->emblems);
		if (!_impl->emblems)
			ferr("Diligent: could not create the team emblem texture.");
		_impl->signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "teamEmblems")->Set(_impl->emblems->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	}

	const PipelineResourceDesc envResources[] = {
		{ SHADER_TYPE_VERTEX, "cloudTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		// the dynamic clouds and the sky light (DiligentClouds)
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "CloudBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "cloudNoise", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "cloudCoverMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "cloudShadowMap", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "skyOccTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "giTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "giEmitTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "giLights", 1, SHADER_RESOURCE_TYPE_BUFFER_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "giLightGrid", 1, SHADER_RESOURCE_TYPE_BUFFER_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		// the depth pre-pass's masks (DiligentGfx::FinishLightingPrepass), the frame's
		{ SHADER_TYPE_PIXEL, "lightRtMask", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
		{ SHADER_TYPE_PIXEL, "farHorizonA", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
		{ SHADER_TYPE_PIXEL, "farHorizonB", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
		{ SHADER_TYPE_PIXEL, "lightAoMask", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
		// the reflections on buildings and units (High, Ultra): the pre-pass's depth, the frame before, Ultra's rays
		{ SHADER_TYPE_PIXEL, "reflDepth", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
		{ SHADER_TYPE_PIXEL, "reflPrevScene", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
		{ SHADER_TYPE_PIXEL, "reflRt", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_DYNAMIC },
	};
	SamplerDesc cloudSampler; // the cloud map tiles the map
	cloudSampler.AddressU = cloudSampler.AddressV = cloudSampler.AddressW = TEXTURE_ADDRESS_WRAP;
	SamplerDesc occSampler;
	occSampler.AddressU = occSampler.AddressV = occSampler.AddressW = TEXTURE_ADDRESS_CLAMP;
	const ImmutableSamplerDesc envSamplers[] = { { SHADER_TYPE_VERTEX, "cloudSampler", cloudSampler },
		{ SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "cloudNoiseSampler", cloudSampler }, { SHADER_TYPE_VERTEX | SHADER_TYPE_PIXEL, "skyOccSampler", occSampler },
		{ SHADER_TYPE_PIXEL, "lightMaskSampler", occSampler } };
	PipelineResourceSignatureDesc envSigDesc;
	envSigDesc.Name = "Enhanced scene environment";
	envSigDesc.Resources = envResources;
	envSigDesc.NumResources = (Uint32)std::size(envResources);
	envSigDesc.ImmutableSamplers = envSamplers;
	envSigDesc.NumImmutableSamplers = (Uint32)std::size(envSamplers);
	envSigDesc.BindingIndex = 1;
	device->CreatePipelineResourceSignature(envSigDesc, &_impl->envSignature);
	if (!_impl->envSignature)
		ferr("Diligent: could not create the enhanced scene environment signature.");

	const PipelineResourceDesc animResources[] = {
		{ SHADER_TYPE_VERTEX, "AnimKeys", 1, SHADER_RESOURCE_TYPE_BUFFER_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX, "AnimBind", 1, SHADER_RESOURCE_TYPE_BUFFER_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
		{ SHADER_TYPE_VERTEX, "NormalTable", 1, SHADER_RESOURCE_TYPE_BUFFER_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
	};
	PipelineResourceSignatureDesc animSigDesc;
	animSigDesc.Name = "Enhanced scene animation";
	animSigDesc.Resources = animResources;
	animSigDesc.NumResources = (Uint32)std::size(animResources);
	animSigDesc.BindingIndex = 2;
	device->CreatePipelineResourceSignature(animSigDesc, &_impl->animSignature);
	if (!_impl->animSignature)
		ferr("Diligent: could not create the enhanced scene animation signature.");
	{
		// the original's 256 normals, for the animations' normal key frames
		std::vector<float> table;
		for (const Vector3& n : Mesh::s_normalTable)
			table.insert(table.end(), { n.x, n.y, n.z });
		_impl->normalTable = CreateStructuredBuffer(device, "Normal table", table.data(), table.size() * 4);
		_impl->animSignature->GetStaticVariableByName(SHADER_TYPE_VERTEX, "NormalTable")->Set(_impl->normalTable->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
	}

	// the team colours (TeamColours::table) as the shader's TeamColours[8]
	std::string teamColours = "static const float3 TeamColours[8] = {";
	for (int k = 0; k < TeamColours::COUNT; k++) {
		char c[96];
		snprintf(c, sizeof(c), "%s float3(%.6f, %.6f, %.6f)", k ? "," : "", TeamColours::table[k][0] / 255.0, TeamColours::table[k][1] / 255.0, TeamColours::table[k][2] / 255.0);
		teamColours += c;
	}
	teamColours += " };\n";
	const std::string source = std::string(g_cloudShaderCode) + teamColours + g_treeWindHlsl + esShaderCode;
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
			ferr("Diligent: failed to compile enhanced scene shader %s", entryPoint);
		return shader;
	};
	RefCntAutoPtr<IShader> vertexShaders[2] = { createShader(SHADER_TYPE_VERTEX, "VS"), createShader(SHADER_TYPE_VERTEX, "VS_Anim") };
	RefCntAutoPtr<IShader> pixelShaders[2] = { createShader(SHADER_TYPE_PIXEL, "PS"), createShader(SHADER_TYPE_PIXEL, "PS_Alpha") };
	RefCntAutoPtr<IShader> shadowAlphaShader = createShader(SHADER_TYPE_PIXEL, "PS_ShadowAlpha");
	RefCntAutoPtr<IShader> depthAlphaShader = createShader(SHADER_TYPE_PIXEL, "PS_DepthAlpha");

	// Buffer slots: static mesh = positions, normals, UVs, instances; animated mesh = UVs,
	// instances (its positions and normals come from the animation buffers). An instance is its
	// transform (four columns) and four uints: key frame start, next key frame start, blend, flags.
	auto instanceElements = [](std::vector<LayoutElement>& layout, Uint32 firstInput, Uint32 slot) {
		for (Uint32 i = 0; i < 4; i++)
			layout.push_back(LayoutElement{ firstInput + i, slot, 4, VT_FLOAT32, False, i * 16, sizeof(Instance), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 });
		layout.push_back(LayoutElement{ firstInput + 4, slot, 4, VT_UINT32, False, 64, sizeof(Instance), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 });
	};
	std::vector<LayoutElement> layouts[2];
	layouts[0] = { LayoutElement{0, 0, 3, VT_FLOAT32, False}, LayoutElement{1, 1, 1, VT_UINT32, False}, LayoutElement{2, 2, 2, VT_FLOAT32, False} };
	instanceElements(layouts[0], 3, 3);
	layouts[0].push_back(LayoutElement{ 8, 4, 2, VT_FLOAT32, False }); // the emblem UVs (DilMesh::emblemSlot)
	layouts[1] = layouts[0]; // animated: the same, the rest pose for what the animation doesn't move

	for (int shadow = 0; shadow < 2; shadow++) {
		for (int anim = 0; anim < 2; anim++) {
			for (int alpha = 0; alpha < 2; alpha++) {
				GraphicsPipelineStateCreateInfo ci;
				ci.PSODesc.Name = shadow ? "Enhanced scene static shadow" : "Enhanced scene";
				ci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
				auto& gp = ci.GraphicsPipeline;
				if (shadow) {
					// Depth only, into the static shadow map; both faces, as the meshes
					// aren't all closed.
					gp.NumRenderTargets = 0;
					gp.DSVFormat = TEX_FORMAT_D32_FLOAT;
					gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
				}
				else {
					gp.NumRenderTargets = 1;
					gp.RTVFormats[0] = dgfx->backFormat; // (the swap chain's, or the HDR10 output's frame)
					gp.DSVFormat = dgfx->swapChain->GetDesc().DepthBufferFormat;
					// As after IRenderer::BeginMeshDrawing() on D3D11: no blending, depth test
					// LESS_EQUAL with writes, default rasterizer (back faces culled).
					gp.RasterizerDesc.CullMode = CULL_MODE_BACK;
				}
				gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
				gp.DepthStencilDesc.DepthEnable = True;
				gp.DepthStencilDesc.DepthWriteEnable = True;
				gp.DepthStencilDesc.DepthFunc = COMPARISON_FUNC_LESS_EQUAL;
				gp.BlendDesc.RenderTargets[0].BlendEnable = False;
				gp.InputLayout.LayoutElements = layouts[anim].data();
				gp.InputLayout.NumElements = (Uint32)layouts[anim].size();
				ci.pVS = vertexShaders[anim];
				ci.pPS = shadow ? (alpha ? shadowAlphaShader.RawPtr() : nullptr) : pixelShaders[alpha].RawPtr();
				IPipelineResourceSignature* signatures[] = { _impl->signature, _impl->envSignature, _impl->animSignature };
				ci.ppResourceSignatures = signatures;
				ci.ResourceSignaturesCount = anim ? 3 : 2;
				auto& pso = shadow ? _impl->shadowPipelines[anim][alpha] : _impl->pipelines[anim][alpha];
				ShaderCache::CreateGraphicsPipeline(device, ci, &pso);
				if (!pso)
					ferr("Diligent: could not create the enhanced scene pipeline.");
				if (!shadow && dgfx->sceneFormat != gp.RTVFormats[0]) {
					ci.PSODesc.Name = "Enhanced scene (float target)";
					gp.RTVFormats[0] = dgfx->sceneFormat;
					ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->floatPipelines[anim][alpha]);
					if (!_impl->floatPipelines[anim][alpha])
						ferr("Diligent: could not create the enhanced scene pipeline for the float target.");
				}
				if (!shadow) {
					// the depth pre-pass's: into the lighting depth alone, the same vertex shader and
					// alpha test (the same depth as the shading's)
					ci.PSODesc.Name = "Enhanced scene depth pre-pass";
					gp.NumRenderTargets = 0;
					gp.RTVFormats[0] = TEX_FORMAT_UNKNOWN;
					ci.pPS = alpha ? depthAlphaShader.RawPtr() : nullptr;
					ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->depthPipelines[anim][alpha]);
					if (!_impl->depthPipelines[anim][alpha])
						ferr("Diligent: could not create the enhanced scene depth pre-pass pipeline.");
				}
			}
		}
	}

	// The dynamic GI's capture (DiligentGI): the models from straight above into an RGBA16F
	// target (albedo, n.l) over its depth; both faces (roofs, open meshes). And the light they
	// give off: added up into another (no depth)
	{
		RefCntAutoPtr<IShader> giShaders[2][2] = {
			{ createShader(SHADER_TYPE_PIXEL, "PS_GI"), createShader(SHADER_TYPE_PIXEL, "PS_GIAlpha") },
			{ createShader(SHADER_TYPE_PIXEL, "PS_GIEmit"), createShader(SHADER_TYPE_PIXEL, "PS_GIEmitAlpha") } };
		for (int emit = 0; emit < 2; emit++)
			for (int anim = 0; anim < 2; anim++)
				for (int alpha = 0; alpha < 2; alpha++) {
					GraphicsPipelineStateCreateInfo ci;
					ci.PSODesc.Name = emit ? "Enhanced scene GI emission" : "Enhanced scene GI capture";
					ci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
					auto& gp = ci.GraphicsPipeline;
					gp.NumRenderTargets = 1;
					gp.RTVFormats[0] = TEX_FORMAT_RGBA16_FLOAT;
					gp.DSVFormat = emit ? TEX_FORMAT_UNKNOWN : TEX_FORMAT_D32_FLOAT;
					gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
					gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
					gp.DepthStencilDesc.DepthEnable = emit ? False : True;
					gp.DepthStencilDesc.DepthWriteEnable = emit ? False : True;
					gp.DepthStencilDesc.DepthFunc = COMPARISON_FUNC_LESS_EQUAL;
					auto& blend = gp.BlendDesc.RenderTargets[0];
					blend.BlendEnable = emit ? True : False;
					blend.SrcBlend = blend.DestBlend = BLEND_FACTOR_ONE;
					blend.SrcBlendAlpha = blend.DestBlendAlpha = BLEND_FACTOR_ONE;
					blend.BlendOp = blend.BlendOpAlpha = BLEND_OPERATION_ADD;
					gp.InputLayout.LayoutElements = layouts[anim].data();
					gp.InputLayout.NumElements = (Uint32)layouts[anim].size();
					ci.pVS = vertexShaders[anim];
					ci.pPS = giShaders[emit][alpha];
					IPipelineResourceSignature* signatures[] = { _impl->signature, _impl->envSignature, _impl->animSignature };
					ci.ppResourceSignatures = signatures;
					ci.ResourceSignaturesCount = anim ? 3 : 2;
					auto& out = emit ? _impl->giEmitPipelines[anim][alpha] : _impl->giPipelines[anim][alpha];
					ShaderCache::CreateGraphicsPipeline(device, ci, &out);
					if (!out)
						ferr("Diligent: could not create the enhanced scene GI capture pipeline.");
				}
	}

	// FSR 3.1's motion vectors (MotionInstance: an instance now, then in the last frame), into
	// an RG16F target over the scene's depth: tested, not written, pulled a little towards the
	// camera so that the same surface passes
	RefCntAutoPtr<IShader> motionVertexShaders[2] = { createShader(SHADER_TYPE_VERTEX, "VS_Motion"), createShader(SHADER_TYPE_VERTEX, "VS_AnimMotion") };
	RefCntAutoPtr<IShader> motionPixelShaders[2] = { createShader(SHADER_TYPE_PIXEL, "PS_Motion"), createShader(SHADER_TYPE_PIXEL, "PS_MotionAlpha") };
	auto motionElements = [](std::vector<LayoutElement>& layout, Uint32 firstInput, Uint32 slot) {
		for (Uint32 then = 0; then < 2; then++) {
			const Uint32 base = then * (Uint32)sizeof(Instance);
			for (Uint32 i = 0; i < 4; i++)
				layout.push_back(LayoutElement{ firstInput + then * 5 + i, slot, 4, VT_FLOAT32, False, base + i * 16, sizeof(MotionInstance), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 });
			layout.push_back(LayoutElement{ firstInput + then * 5 + 4, slot, 4, VT_UINT32, False, base + 64, sizeof(MotionInstance), INPUT_ELEMENT_FREQUENCY_PER_INSTANCE, 1 });
		}
	};
	std::vector<LayoutElement> motionLayouts[2];
	motionLayouts[0] = { LayoutElement{0, 0, 3, VT_FLOAT32, False}, LayoutElement{1, 1, 1, VT_UINT32, False}, LayoutElement{2, 2, 2, VT_FLOAT32, False} };
	motionElements(motionLayouts[0], 3, 3);
	motionLayouts[1] = motionLayouts[0];
	for (int anim = 0; anim < 2; anim++) {
		for (int alpha = 0; alpha < 2; alpha++) {
			GraphicsPipelineStateCreateInfo ci;
			ci.PSODesc.Name = "Enhanced scene motion vectors";
			ci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
			auto& gp = ci.GraphicsPipeline;
			gp.NumRenderTargets = 1;
			gp.RTVFormats[0] = TEX_FORMAT_RG16_FLOAT;
			gp.DSVFormat = dgfx->swapChain->GetDesc().DepthBufferFormat;
			gp.RasterizerDesc.CullMode = CULL_MODE_BACK;
			gp.RasterizerDesc.DepthBias = -4;
			gp.RasterizerDesc.SlopeScaledDepthBias = -1.0f;
			gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
			gp.DepthStencilDesc.DepthEnable = True;
			gp.DepthStencilDesc.DepthWriteEnable = False;
			gp.DepthStencilDesc.DepthFunc = COMPARISON_FUNC_LESS_EQUAL;
			gp.BlendDesc.RenderTargets[0].BlendEnable = False;
			gp.InputLayout.LayoutElements = motionLayouts[anim].data();
			gp.InputLayout.NumElements = (Uint32)motionLayouts[anim].size();
			ci.pVS = motionVertexShaders[anim];
			ci.pPS = motionPixelShaders[alpha];
			IPipelineResourceSignature* signatures[] = { _impl->signature, _impl->envSignature, _impl->animSignature };
			ci.ppResourceSignatures = signatures;
			ci.ResourceSignaturesCount = anim ? 3 : 2;
			ShaderCache::CreateGraphicsPipeline(device, ci, &_impl->motionPipelines[anim][alpha]);
			if (!_impl->motionPipelines[anim][alpha])
				ferr("Diligent: could not create the enhanced scene motion vector pipeline.");
		}
	}
}

void DiligentEnhancedSceneRenderer::prewarm(Model* model)
{
	IRenderDevice* device = ((DiligentGfx*)gfx)->device;
	StaticModel* staticModel = model->getStaticModel();
	if (_impl->meshMap.find(staticModel) == _impl->meshMap.end())
		_impl->meshMap.emplace(staticModel, DilMesh::create(staticModel, device));
	if (model != staticModel) {
		auto* animModel = (AnimatedModel*)model;
		if (_impl->animMap.find(animModel) == _impl->animMap.end())
			_impl->animMap.emplace(animModel, DilAnim::create(animModel, device));
	}
}

void DiligentEnhancedSceneRenderer::prewarm(const std::vector<Model*>& models)
{
	// the meshes and the animations' key frames (their buffers) made on all cores, the buffers'
	// data put in here afterwards (CreateBufferWithData)
	DiligentGfx* dgfx = (DiligentGfx*)gfx;
	IRenderDevice* device = dgfx->device;
	const auto c0 = std::chrono::steady_clock::now();
	std::vector<StaticModel*> meshes;
	std::vector<AnimatedModel*> anims;
	std::set<Model*> seen;
	for (Model* model : models) {
		// the materials' override maps loaded now (into RAM, to the GPU when drawn), not at the
		// first draw
		{
			const uint32_t* matIds = model->getMaterialIds();
			for (size_t i = 0; i < model->getNumMaterials(); i++) {
				const Material& mat = scene->modelCache->getMaterial(matIds[i]);
				const texture tex = scene->texCache.getTexture(mat.textureFilename.c_str());
				auto& e = _impl->textureBindings[Impl::bindingKey(tex, mat)];
				if (!e.mapsKnown)
					_impl->resolveMaps(e, tex, mat, device, scene);
			}
		}
		StaticModel* staticModel = model->getStaticModel();
		if (_impl->meshMap.find(staticModel) == _impl->meshMap.end() && seen.insert(staticModel).second)
			meshes.push_back(staticModel);
		if (model != staticModel) {
			auto* animModel = (AnimatedModel*)model;
			if (_impl->animMap.find(animModel) == _impl->animMap.end() && seen.insert(animModel).second)
				anims.push_back(animModel);
		}
	}
	std::vector<DilMesh> madeMeshes(meshes.size());
	std::vector<DilAnim> madeAnims(anims.size());
	std::atomic<size_t> next = 0, finished = 0;
	const size_t total = meshes.size() + anims.size();
	auto work = [&]() {
		for (size_t i; (i = next++) < total; ) {
			if (i < meshes.size())
				madeMeshes[i] = DilMesh::create(meshes[i], device);
			else
				madeAnims[i - meshes.size()] = DilAnim::create(anims[i - meshes.size()], device);
			finished++;
		}
	};
	g_deferUploads = true;
	const unsigned threads = std::clamp(std::thread::hardware_concurrency(), 1u, 16u);
	// while the game loads, the main thread draws the loading screen (its count) instead of
	// working: the cores all work
	const bool loading = LoadingActive();
	std::vector<std::thread> pool;
	for (unsigned t = loading ? 0 : 1; t < threads && t < total; t++)
		pool.emplace_back(work);
	if (loading)
		while (finished < total) {
			LoadingCount(finished, total);
			std::this_thread::sleep_for(std::chrono::milliseconds(4));
		}
	else
		work();
	for (auto& t : pool)
		t.join();
	// the animated meshes' bindings (their HD models' bindings made on the cores above)
	for (AnimatedModel* animModel : anims)
		_impl->animBind(animModel->getStaticModel(), device);
	g_deferUploads = false;
	const auto c1 = std::chrono::steady_clock::now();
	for (size_t i = 0; i < meshes.size(); i++)
		_impl->meshMap.emplace(meshes[i], std::move(madeMeshes[i]));
	for (size_t i = 0; i < anims.size(); i++)
		_impl->animMap.emplace(anims[i], std::move(madeAnims[i]));
	size_t bytes = 0;
	{
		std::lock_guard<std::mutex> lock(g_pendingMutex);
		for (PendingUpload& up : g_pendingUploads) {
			dgfx->ctx->UpdateBuffer(up.buffer, 0, up.data.size(), up.data.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			bytes += up.data.size();
		}
		g_pendingUploads.clear();
		g_pendingUploads.shrink_to_fit();
	}
	const auto c2 = std::chrono::steady_clock::now();
	auto ms = [](auto a, auto b) { return (long long)std::chrono::duration_cast<std::chrono::milliseconds>(b - a).count(); };
	if (total)
		printf("Prewarm: %zu meshes and %zu animations made in %lld ms on %u threads, %zu MB put in in %lld ms\n",
			meshes.size(), anims.size(), ms(c0, c1), threads, bytes >> 20, ms(c1, c2));
}

void DiligentEnhancedSceneRenderer::renderDepth(ITextureView* dsv)
{
	_impl->depthTarget = dsv;
	_impl->depthOnly = true;
	render();
	_impl->depthOnly = false;
}

void DiligentEnhancedSceneRenderer::render()
{
	DiligentGfx* dgfx = (DiligentGfx*)gfx;
	IRenderDevice* device = dgfx->device;
	IDeviceContext* ctx = dgfx->ctx;
	// after the depth pre-pass (renderDepth): the frame prepared, the models only shaded
	const bool depthOnly = _impl->depthOnly, prepared = _impl->prepared;
	_impl->uploadEmblems(ctx);

	// Keeps the IRenderer's state the same as after the D3D11 renderer (lakes and particles
	// are drawn through IRenderer afterwards).
	gfx->BeginMeshDrawing();
	gfx->BeginBatchDrawing();

	auto& shadows = dgfx->shadows;
	// wkbai's seasons and weather, when on, drive the clouds: their preset (EnvWeather in the
	// presets' order) and the flashes, at the strikes
	if (g_environment.active && g_environment.weather >= 0) {
		shadows.cloudWeatherKind = CloudOld(15) ? WeatherLookAlike(g_environment.weather) : g_environment.weather; // (a preset each)
		// (a glow round the bolt, stronger at night: at full strength the clouds went white and hid
		// it; a flash without a bolt as strong as it is)
		const bool inside = g_environment.cloudGlow > g_environment.lightningFlash;
		const Vector3& flashAt = inside ? g_environment.cloudGlowPos : g_environment.lightningPos;
		shadows.cloudFlashOverride = (inside ? 1.6f * g_environment.cloudGlow : g_environment.lightningFlash) * (0.8f - 0.6f * g_environment.sun.daylight);
		shadows.cloudFlash[0] = flashAt.x;
		// (a strike's light low in the cloud, where its bolt comes out (EnvironmentView.cpp's bolt:
		// from 25 above the base): the base lit round it from inside, brightest there)
		shadows.cloudFlash[1] = g_cloudBaseDrawn + 30.0f;
		shadows.cloudFlash[2] = flashAt.z;
	}
	else {
		shadows.cloudWeatherKind = -1;
		shadows.cloudFlashOverride = -1;
	}
	// without the seasons, in a game: its sky (the game settings' cloud weather and cover)
	shadows.cloudGameWeather = g_environment.weather < 0 ? g_environment.skyWeather : -1;
	shadows.cloudGameCover = g_environment.skyCover;
	if (!shadows.portraitPass && !prepared)
		UpdateCloudBuffer(dgfx, *camera, scene->sunDirection, scene->sunColor);
	void* mapped = nullptr;
	ctx->MapBuffer(_impl->sunConstBuffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
	memset(mapped, 0, 864);
	*(Vector3*)mapped = scene->sunDirection.normal();
	float* sunColour = (float*)mapped + 4;
	sunColour[0] = ((scene->sunColor >> 16) & 255) / 255.0f;
	sunColour[1] = ((scene->sunColor >> 8) & 255) / 255.0f;
	sunColour[2] = (scene->sunColor & 255) / 255.0f;
	sunColour[3] = 1.0f;
	float* cloudParams = (float*)mapped + 8;
	cloudParams[0] = std::fmod(shadows.time * CLOUD_SCROLL_U, 1.0f);
	cloudParams[1] = std::fmod(shadows.time * CLOUD_SCROLL_V, 1.0f);
	cloudParams[2] = CLOUD_UV_PER_UNIT;
	cloudParams[3] = (shadows.cloudShadows && shadows.cloudMap) ? 1.0f : 0.0f;
	float* meshLighting = (float*)mapped + 12;
	meshLighting[0] = g_renderSettings.meshAmbient;
	meshLighting[1] = g_renderSettings.meshDiffuse;
	meshLighting[2] = g_renderSettings.modelLighting ? 1.0f : 0.0f;
	meshLighting[3] = g_renderSettings.modelSpecular;
	float* sky = (float*)mapped + 16;
	if (shadows.skyLightValid && g_renderSettings.skyLight) {
		for (int k = 0; k < 3; k++)
			for (int c = 0; c < 3; c++)
				sky[k * 4 + c] = shadows.skyLight[k][c];
		sky[3] = 1.0f;
		sky[7] = shadows.skyLightLuminance;
	}
	// (SkyDown.w: the snow on the models by their relief, Snow quality Ultra, SnowOn)
	sky[11] = g_renderSettings.snowQuality >= 3 ? 1.0f : 0.0f;
	float* material = (float*)mapped + 28;
	material[0] = g_renderSettings.modelDetailNormals;
	if (g_environment.active && g_renderSettings.weatherEffects >= 1) {
		material[1] = g_environment.snowCover;
		material[2] = g_renderSettings.wetSurfaces > 0 ? g_environment.wetLook : g_environment.wetness;
	}
	if (g_environment.active)
		material[3] = 1.0f - g_environment.sun.daylight;
	float* season = (float*)mapped + 164;
	if (g_environment.active) {
		season[0] = g_environment.autumn;
		season[1] = g_environment.dryness;
	}
	// a debug view of the models' PBR terms (ModelLight): WKBAI_MODEL_DEBUG=1..12
	static const float modelDebug = [] { const char* e = getenv("WKBAI_MODEL_DEBUG"); return e ? (float)atoi(e) : 0.0f; }();
	season[2] = modelDebug;
	// the models' parallax occlusion mapping (RenderSettings::pomModels): 0 off, 1 Low, 2 High
	season[3] = (float)std::clamp(g_renderSettings.pomModels, 0, 2);
	// the reflections on buildings and units (DiligentGfx::shadows.modelReflections): on with the
	// pre-pass's depth and the frame before (the same test as their textures' binding below)
	{
		const bool on = !depthOnly && shadows.modelReflections >= 1 && shadows.lightingDepth && shadows.prevScene && !shadows.portraitPass;
		float* refl = (float*)mapped + 168;
		memcpy(refl, &shadows.viewProj, sizeof(Matrix));
		memcpy(refl + 16, &shadows.prevViewProj, sizeof(Matrix));
		refl[32] = !on ? 0.0f : shadows.modelReflections >= 2 && shadows.modelRtReflections ? 2.0f : 1.0f;
		refl[33] = camera->projMatrix._33;
		refl[34] = camera->projMatrix._43;
		refl[35] = (float)(dgfx->FrameIndex() % 1024);
	}
	{
		// the trees in the wind (Wind.h, WindBend): the lean by the wind now (with its gust), a
		// crown 10 m up moving 4 cm in still air, 13 cm in a gentle breeze, 30 in a fresh one,
		// 84 in a gale; once a frame, the frame before's kept for the motion vectors
		const float* cur = TreeWindNow(dgfx->FrameIndex(), false);
		std::copy_n(cur, 4, (float*)mapped + 204);
		std::copy_n(TreeWindNow(dgfx->FrameIndex(), true), 4, (float*)mapped + 208);
	}
	float* fire = (float*)mapped + 32;
	const std::vector<float>& fireLights = shadows.fireLights;
	const int numFires = (int)std::min(fireLights.size() / 7, (size_t)DiligentGfx::ShadowEnvironment::MAX_FIRE_LIGHTS);
	fire[0] = (float)numFires;
	fire[1] = NightCastShare(false);   // the windows' cast light at night (MeanEmission)
	fire[2] = std::clamp(g_renderSettings.pomModelsDepth, 0.0f, 4.0f);  // the models' relief depth
	// the wet look (RenderSettings::wetSurfaces): the models' wetness for their gloss
	fire[3] = g_environment.active && g_renderSettings.wetSurfaces > 0 ? g_environment.wetLook : 0.0f;
	// the trees (SunBuffer.Foliage): the light through the leaves
	((float*)mapped)[212] = g_renderSettings.leafScattering ? 1.0f : 0.0f;
	for (int i = 0; i < numFires; i++) {
		std::copy_n(&fireLights[i * 7], 4, fire + 4 + i * 8);
		std::copy_n(&fireLights[i * 7 + 4], 3, fire + 8 + i * 8);
	}
	ctx->UnmapBuffer(_impl->sunConstBuffer, MAP_WRITE);

	if (!_impl->envBinding || _impl->envCloudMap != shadows.cloudMap.RawPtr()) {
		_impl->envBinding.Release();
		_impl->envSignature->CreateShaderResourceBinding(&_impl->envBinding, true);
		_impl->envCloudMap = shadows.cloudMap.RawPtr();
		_impl->envBinding->GetVariableByName(SHADER_TYPE_VERTEX, "cloudTexture")->Set(shadows.cloudMap ? shadows.cloudMap.RawPtr() : dgfx->GetTextureView(nullptr));
		for (SHADER_TYPE stage : { SHADER_TYPE_VERTEX, SHADER_TYPE_PIXEL }) {
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "CloudBuffer")) v->Set(shadows.cloudBuffer);
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "cloudNoise")) v->Set(shadows.cloudNoise->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "cloudCoverMap")) v->Set(shadows.cloudCoverMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "cloudShadowMap")) v->Set(shadows.cloudShadowMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "skyOccTexture")) v->Set(shadows.skyOcc->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "giTexture")) v->Set(shadows.giRadiance->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "giEmitTexture")) v->Set(shadows.giEmission->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "giLights")) v->Set(shadows.giLights->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
			if (auto* v = _impl->envBinding->GetVariableByName(stage, "giLightGrid")) v->Set(shadows.giLightGrid->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
		}
	}
	// the depth pre-pass's masks of this frame, or white (unread: FogBuffer.LightMasks is 0)
	if (auto* v = _impl->envBinding->GetVariableByName(SHADER_TYPE_PIXEL, "lightRtMask"))
		v->Set(shadows.lightRtMask ? shadows.lightRtMask : dgfx->GetTextureView(nullptr));
	for (int k = 0; k < 2; k++)
		if (auto* v = _impl->envBinding->GetVariableByName(SHADER_TYPE_PIXEL, k ? "farHorizonB" : "farHorizonA"))
			v->Set(shadows.farHorizon[k] ? shadows.farHorizon[k] : dgfx->GetTextureView(nullptr));
	if (auto* v = _impl->envBinding->GetVariableByName(SHADER_TYPE_PIXEL, "lightAoMask"))
		v->Set(shadows.lightAo ? shadows.lightAo : dgfx->GetTextureView(nullptr));
	// the reflections on buildings and units (SunBuffer.Reflect: off without them)
	const bool reflOn = !_impl->depthOnly && shadows.modelReflections >= 1 && shadows.lightingDepth && shadows.prevScene && !shadows.portraitPass;
	if (auto* v = _impl->envBinding->GetVariableByName(SHADER_TYPE_PIXEL, "reflDepth"))
		v->Set(reflOn ? shadows.lightingDepth : dgfx->GetTextureView(nullptr));
	if (auto* v = _impl->envBinding->GetVariableByName(SHADER_TYPE_PIXEL, "reflPrevScene"))
		v->Set(reflOn ? shadows.prevScene : dgfx->GetTextureView(nullptr));
	if (auto* v = _impl->envBinding->GetVariableByName(SHADER_TYPE_PIXEL, "reflRt"))
		v->Set(reflOn && shadows.modelRtReflections ? shadows.modelRtReflections : dgfx->GetTextureView(nullptr));

	// a material's binding: its texture, and the override pack's albedo, normal and ORM maps
	// beside it (<texture>_albedo, _normal, _orm, _emissive, .png, .tga, .dds or .ktx2) or
	// defaults: the original texture, a flat normal marked (alpha 0) for deriving one from it,
	// 1 / 0.65 / 0, no light
	auto pixel = [&](uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
		Bitmap bmp;
		bmp.width = bmp.height = 1;
		bmp.format = BMFORMAT_R8G8B8A8;
		bmp.pixels.resize(4);
		bmp.pixels[0] = r; bmp.pixels[1] = g; bmp.pixels[2] = b; bmp.pixels[3] = a;
		return gfx->CreateTexture(bmp, 1);
	};
	if (!_impl->deriveNormal) {
		_impl->deriveNormal = pixel(128, 128, 255, 0);
		_impl->defaultOrm = pixel(255, 166, 0);
		_impl->noEmission = pixel(0, 0, 0, 0);
		_impl->noHeight = pixel(255, 255, 255);   // 1x1: no relief, the shader skips the parallax
		_impl->noTransmission = pixel(255, 255, 255, 255);
		// the stand-ins for an albedo not on the GPU yet: grey, or invisible (alpha-tested)
		_impl->standIn = pixel(128, 128, 128, 255);
		_impl->standInClear = pixel(128, 128, 128, 0);
	}
	// a material's binding: its textures (the albedo, or its _albedo override, and the override
	// maps) and its colour. Model textures are lazy (the GPU memory budget): each frame a binding
	// is used its textures are marked as drawn (and uploaded if they had been evicted); one that
	// was made again since has a new view, and the binding is made again with it.
	auto getBinding = [&](texture tex, const Material& mat) -> IShaderResourceBinding* {
		const std::string& filename = mat.textureFilename;
		auto& e = _impl->textureBindings[Impl::bindingKey(tex, mat)];
		const uint64_t now = dgfx->FrameIndex();
		if (e.srb && e.checked != now) {
			e.checked = now;
			for (int i = 0; i < 7; i++)
				if (e.maps[i] && dgfx->TouchTexture(e.maps[i]) != e.gens[i]) {
					e.srb.Release();
					break;
				}
		}
		if (!e.srb) {
			if (!e.mapsKnown)
				_impl->resolveMaps(e, tex, mat, device, scene);
			// (a texture not on the GPU yet, TouchTexture ~0: a stand-in until it is, then the binding
			// is made again; the draw never waits for an upload)
			for (int i = 0; i < 7; i++)
				e.gens[i] = e.maps[i] ? dgfx->TouchTexture(e.maps[i]) : 0;
			auto mapOr = [&](int i, texture standIn) { return e.maps[i] && e.gens[i] != ~0u ? e.maps[i] : standIn; };
			_impl->signature->CreateShaderResourceBinding(&e.srb, true);
			e.srb->GetVariableByName(SHADER_TYPE_PIXEL, "MaterialBuffer")->Set(e.colour);
			e.srb->GetVariableByName(SHADER_TYPE_PIXEL, "inpTexture")->Set(dgfx->GetTextureView(mapOr(0, mat.alphaTest ? _impl->standInClear : _impl->standIn)));
			e.srb->GetVariableByName(SHADER_TYPE_PIXEL, "normalMap")->Set(dgfx->GetTextureView(mapOr(1, _impl->deriveNormal)));
			e.srb->GetVariableByName(SHADER_TYPE_PIXEL, "ormMap")->Set(dgfx->GetTextureView(mapOr(2, _impl->defaultOrm)));
			e.srb->GetVariableByName(SHADER_TYPE_PIXEL, "emissiveMap")->Set(dgfx->GetTextureView(mapOr(3, _impl->noEmission)));
			e.srb->GetVariableByName(SHADER_TYPE_PIXEL, "heightMap")->Set(dgfx->GetTextureView(mapOr(4, _impl->noHeight)));
			if (auto* t = e.srb->GetVariableByName(SHADER_TYPE_PIXEL, "transmissionMap"))
				t->Set(dgfx->GetTextureView(mapOr(5, _impl->noTransmission)));
			if (auto* t = e.srb->GetVariableByName(SHADER_TYPE_PIXEL, "subsurfaceMap"))
				t->Set(dgfx->GetTextureView(mapOr(6, _impl->noTransmission)));
			e.checked = now;
		}
		return e.srb;
	};

	std::vector<Instance> instances;
	std::vector<MotionInstance> motionInstances;
	// an instance's key frames and the blend between them at an animation time
	auto keyFrames = [](Instance& inst, const DilAnim* enhAnim, AnimatedModel* animModel, uint32_t time) {
		enhAnim->instanceWords(time, inst.anim);
	};
	// Draws the scene's meshes, only the static shadow casters into the bound shadow map, or the
	// motion vectors of the meshes that moved or animated since the last frame (FSR 3.1, into the
	// bound motion vector target; the entities remember how they were drawn). Returns whether
	// anything was drawn.
	// DRAW_SKY: the static shadow casters only (not the units), for the sky light's map;
	// DRAW_GI: the dynamic GI's models from above (the static casters, with High the units too);
	// DRAW_GI_EMIT: the same, the light they give off
	// DRAW_DEPTH: the depth pre-pass's, the same meshes as DRAW_SCENE
	enum DrawMode { DRAW_SCENE, DRAW_SHADOWS, DRAW_MOTION, DRAW_SKY, DRAW_GI, DRAW_GI_EMIT, DRAW_DEPTH };
	const uint64_t frameIndex = dgfx->FrameIndex();
	// The forest (Forest.h): its GPU copy brought up to date once a frame (the slots changed, or
	// all of them), then culled and drawn in every pass of drawMeshes but the motion vectors'
	// (still trees: the camera's motion covers them, as for any entity that didn't move)
	Forest* forestData = shadows.portraitPass ? nullptr : shadows.forest;
	ForestGpu& fg = _impl->forest;
	auto meshOf = [&](StaticModel* sm) -> DilMesh& {
		auto mt = _impl->meshMap.find(sm);
		if (mt == _impl->meshMap.end())
			mt = _impl->meshMap.emplace(sm, DilMesh::create(sm, device)).first;
		return mt->second;
	};
	auto modelHasBark = [&](StaticModel* sm) {
		auto bt = _impl->hasBark.find(sm);
		if (bt == _impl->hasBark.end()) {
			bool any = false;
			for (uint32_t id : sm->matIds)
				any |= IsBarkTexture(scene->modelCache->getMaterial(id).textureFilename);
			bt = _impl->hasBark.emplace(sm, any).first;
		}
		return bt->second;
	};
	if (forestData && fg.syncedFrame != dgfx->FrameIndex()) {
		fg.syncedFrame = dgfx->FrameIndex();
		fg.makePipelines(device);
		const std::vector<ForestTree>& trees = forestData->trees;
		const uint32_t n = (uint32_t)trees.size();
		auto keyOf = [&](const ForestTree& t) {
			StaticModel* sm = t.model->getStaticModel();
			const int uvSets = std::max(1, (int)meshOf(sm).texcoords.size());
			return std::make_pair(sm, ((t.color % uvSets) + uvSets) % uvSets);
		};
		auto entryOf = [&](uint32_t slot, Instance& inst, ForestGpu::CullEntry& ce) {
			const ForestTree& t = trees[slot];
			inst = Instance{};
			ce = ForestGpu::CullEntry{};
			const int32_t g = fg.slotGroup[slot];
			if (t.model && g >= 0) {
				inst.transform = t.transform.getTranspose();
				inst.flags = (t.flags & 0xFFFFFF) | (uint32_t)TeamColours::index(t.color) << 24;
				if (t.flags & SceneEntity::SEFLAG_WIND)
					inst.flags |= WindGroupOf(t.transform) << WIND_GROUP_SHIFT;
				ce.centre[0] = t.centre.x;
				ce.centre[1] = t.centre.y;
				ce.centre[2] = t.centre.z;
				ce.radius = t.radius + 2.0f; // (the ground's lift, the wind's bend)
				ce.flags = t.flags;
				const bool bare = (t.flags & SceneEntity::SEFLAG_BARE) && (modelHasBark(fg.groups[g].model) || (t.flags & SceneEntity::SEFLAG_CHARRED));
				ce.state = (t.hidden ? 1u : 0u) | (bare ? 2u : 0u);
			}
			else
				ce.state = 1;
			ce.group = (uint32_t)std::max(g, 0);
		};
		// (no groups is no reason: a forest without trees stays so, with "Real character shadows"
		// off, as in Low and Original, and had all its buffers made anew every frame. The first tree
		// comes with a slot or a group of its own, both seen here)
		bool full = forestData->rebuilt || n != fg.slots || !fg.buffersBound;
		if (!full) {
			// a slot that moved to another group: kept in place while that group has room
			for (uint32_t slot : forestData->changed) {
				const ForestTree& t = trees[slot];
				if (!t.model)
					continue;
				auto g = fg.groupOf.find(keyOf(t));
				if (g == fg.groupOf.end()) {
					full = true;
					break;
				}
				const int32_t old = fg.slotGroup[slot];
				if ((int32_t)g->second != old) {
					ForestGpu::Group& ng = fg.groups[g->second];
					if (ng.members >= ng.capacity) {
						full = true;
						break;
					}
					ng.members++;
					if (old >= 0)
						fg.groups[old].members--;
					fg.slotGroup[slot] = (int32_t)g->second;
				}
			}
		}
		if (full) {
			fg.groups.clear();
			fg.groupOf.clear();
			fg.slotGroup.assign(n, -1);
			for (uint32_t slot = 0; slot < n; slot++) {
				const ForestTree& t = trees[slot];
				if (!t.model)
					continue;
				const auto key = keyOf(t);
				auto [it, isNew] = fg.groupOf.try_emplace(key, (uint32_t)fg.groups.size());
				if (isNew) {
					fg.groups.emplace_back();
					fg.groups.back().model = key.first;
					fg.groups.back().uvSet = key.second;
				}
				fg.groups[it->second].members++;
				fg.slotGroup[slot] = (int32_t)it->second;
			}
			// the compact regions (a quarter more than the members: trees moving between groups
			// as the seasons turn them bare) and the draws, grouped by material
			uint32_t offset = 0;
			fg.draws.clear();
			std::vector<uint32_t> groupWords;
			for (uint32_t g = 0; g < (uint32_t)fg.groups.size(); g++) {
				ForestGpu::Group& gr = fg.groups[g];
				gr.capacity = gr.members + gr.members / 4 + 16;
				gr.regionA = offset;
				offset += gr.capacity;
				gr.regionB = offset;
				offset += gr.capacity;
				groupWords.insert(groupWords.end(), { gr.regionA, gr.regionB, 0u, 0u });
				meshOf(gr.model);
				const PolygonList& pl = gr.model->mesh.polyLists[0];
				std::vector<uint32_t> mats;
				for (size_t k = 0; k < pl.groups.size(); k++)
					if (std::find(mats.begin(), mats.end(), gr.model->matIds[k]) == mats.end())
						mats.push_back(gr.model->matIds[k]);
				gr.materials.clear();
				for (uint32_t matId : mats) {
					const Material& mat = scene->modelCache->getMaterial(matId);
					ForestGpu::Material fm;
					fm.matId = matId;
					fm.tex = scene->texCache.getTexture(mat.textureFilename.c_str());
					fm.alpha = mat.alphaTest;
					fm.bark = IsBarkTexture(mat.textureFilename);
					fm.firstDraw = (uint32_t)fg.draws.size();
					uint32_t startIndex = 0, startVertex = 0;
					for (size_t k = 0; k < pl.groups.size(); k++) {
						const uint32_t numIndices = 3 * (uint32_t)pl.groups[k].tupleIndex.size();
						const uint32_t numVertices = (uint32_t)gr.model->mesh.groupIndices[k].size();
						if (gr.model->matIds[k] == matId && numIndices > 0)
							fg.draws.push_back({ numIndices, startIndex, startVertex, g, fm.bark ? 0u : 1u, { 0, 0, 0 } });
						startIndex += numIndices;
						startVertex += numVertices;
					}
					fm.drawCount = (uint32_t)fg.draws.size() - fm.firstDraw;
					gr.materials.push_back(fm);
				}
			}
			// the buffers (grown with room to spare)
			if (n > fg.slotCapacity || !fg.instances) {
				fg.slotCapacity = n + n / 4 + 256;
				fg.instances = ForestGpu::rawBuffer(device, "Forest instances", (uint64_t)fg.slotCapacity * sizeof(Instance), BIND_SHADER_RESOURCE);
				fg.cull = ForestGpu::rawBuffer(device, "Forest culling", (uint64_t)fg.slotCapacity * sizeof(ForestGpu::CullEntry), BIND_SHADER_RESOURCE);
			}
			if (offset > fg.compactSize || !fg.compact) {
				fg.compactSize = offset + offset / 4 + 256;
				fg.compact = ForestGpu::rawBuffer(device, "Forest visible instances", (uint64_t)fg.compactSize * sizeof(Instance), BIND_UNORDERED_ACCESS | BIND_VERTEX_BUFFER);
			}
			fg.groupBuf = ForestGpu::rawBuffer(device, "Forest groups", groupWords.size() * 4, BIND_SHADER_RESOURCE);
			fg.drawBuf = ForestGpu::rawBuffer(device, "Forest draws", fg.draws.size() * sizeof(ForestGpu::Draw), BIND_SHADER_RESOURCE);
			fg.counters = ForestGpu::rawBuffer(device, "Forest counters", fg.groups.size() * 8, BIND_UNORDERED_ACCESS);
			fg.args = ForestGpu::rawBuffer(device, "Forest draw arguments", fg.draws.size() * 20, BIND_UNORDERED_ACCESS | BIND_INDIRECT_DRAW_ARGS);
			if (!groupWords.empty())
				ctx->UpdateBuffer(fg.groupBuf, 0, groupWords.size() * 4, groupWords.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			if (!fg.draws.empty())
				ctx->UpdateBuffer(fg.drawBuf, 0, fg.draws.size() * sizeof(ForestGpu::Draw), fg.draws.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			std::vector<Instance> inst(n);
			std::vector<ForestGpu::CullEntry> cullData(n);
			for (uint32_t slot = 0; slot < n; slot++)
				entryOf(slot, inst[slot], cullData[slot]);
			if (n) {
				ctx->UpdateBuffer(fg.instances, 0, (uint64_t)n * sizeof(Instance), inst.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->UpdateBuffer(fg.cull, 0, (uint64_t)n * sizeof(ForestGpu::CullEntry), cullData.data(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			}
			fg.slots = n;
			fg.bind();
			fg.rebuiltForRt = true;
			fg.changedForRt.clear();
		}
		else {
			std::sort(forestData->changed.begin(), forestData->changed.end());
			forestData->changed.erase(std::unique(forestData->changed.begin(), forestData->changed.end()), forestData->changed.end());
			for (uint32_t slot : forestData->changed) {
				Instance inst;
				ForestGpu::CullEntry ce;
				entryOf(slot, inst, ce);
				ctx->UpdateBuffer(fg.instances, (uint64_t)slot * sizeof(Instance), sizeof(Instance), &inst, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->UpdateBuffer(fg.cull, (uint64_t)slot * sizeof(ForestGpu::CullEntry), sizeof(ce), &ce, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			}
			fg.changedForRt.insert(fg.changedForRt.end(), forestData->changed.begin(), forestData->changed.end());
		}
		forestData->changed.clear();
		forestData->rebuilt = false;
	}
	const bool forestOn = forestData && fg.slots > 0 && !fg.draws.empty() && fg.buffersBound;
	// culls the forest against the current transform (and, with casterFlags, to the casters) and
	// draws it with the pass's pipelines (pipelineKind: a DrawMode); whether anything could be drawn
	auto drawForest = [&](int pipelineKind, uint32_t casterFlags) -> bool {
		if (!forestOn)
			return false;
		PROFILE_SCOPE("Forest");
		const Matrix& m = dgfx->CurrentTransform();
		float planes[6][4];
		float c[4][4];
		for (int j = 0; j < 4; j++)
			for (int i = 0; i < 4; i++)
				c[j][i] = m.m[i][j];
		for (int i = 0; i < 4; i++) {
			planes[0][i] = c[3][i] + c[0][i];
			planes[1][i] = c[3][i] - c[0][i];
			planes[2][i] = c[3][i] + c[1][i];
			planes[3][i] = c[3][i] - c[1][i];
			planes[4][i] = c[3][i] + c[2][i]; // (z >= -w: loose for a 0..1 depth)
			planes[5][i] = c[3][i] - c[2][i];
		}
		for (auto& p : planes) {
			const float len = std::sqrt(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]);
			if (len > 1e-12f)
				for (float& v : p) v /= len;
		}
		void* mapped = nullptr;
		ctx->MapBuffer(fg.constants, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
		memcpy(mapped, planes, sizeof(planes));
		const uint32_t info[4] = { fg.slots, casterFlags, (uint32_t)fg.groups.size(), (uint32_t)fg.draws.size() };
		memcpy((uint8_t*)mapped + 96, info, 16);
		ctx->UnmapBuffer(fg.constants, MAP_WRITE);
		auto uavBarrier = [&](IBuffer* b) {
			StateTransitionDesc t(b, RESOURCE_STATE_UNORDERED_ACCESS, RESOURCE_STATE_UNORDERED_ACCESS, STATE_TRANSITION_FLAG_UPDATE_STATE);
			ctx->TransitionResourceStates(1, &t);
		};
		auto dispatch = [&](int k, uint32_t threads) {
			ctx->SetPipelineState(fg.psos[k]);
			ctx->CommitShaderResources(fg.srbs[k], RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			ctx->DispatchCompute(DispatchComputeAttribs{ std::max(1u, (threads + 63) / 64), 1, 1 });
		};
		dispatch(0, (uint32_t)fg.groups.size() * 2);
		uavBarrier(fg.counters);
		dispatch(1, fg.slots);
		uavBarrier(fg.counters);
		uavBarrier(fg.compact);
		dispatch(2, (uint32_t)fg.draws.size());
		uavBarrier(fg.args);
		const auto& table = pipelineKind == DRAW_GI_EMIT ? _impl->giEmitPipelines : pipelineKind == DRAW_GI ? _impl->giPipelines
			: pipelineKind == DRAW_SHADOWS ? _impl->shadowPipelines : pipelineKind == DRAW_DEPTH ? _impl->depthPipelines : _impl->colourPipelines(dgfx);
		for (ForestGpu::Group& gr : fg.groups) {
			if (gr.members == 0)
				continue;
			DilMesh& mesh = meshOf(gr.model);
			for (const ForestGpu::Material& fm : gr.materials) {
				if (fm.drawCount == 0)
					continue;
				const Material& mat = scene->modelCache->getMaterial(fm.matId);
				IShaderResourceBinding* srb = getBinding(fm.tex, mat);
				ctx->SetPipelineState(table[0][fm.alpha ? 1 : 0]);
				ctx->CommitShaderResources(srb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				ctx->CommitShaderResources(_impl->envBinding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				IBuffer* buffers[5] = { mesh.vertices, mesh.normals, mesh.texcoords[gr.uvSet], fg.compact, mesh.emblemSlot() };
				const Uint64 offsets[5] = { 0, 0, 0, (Uint64)(fm.bark ? gr.regionA : gr.regionB) * sizeof(Instance), 0 };
				ctx->SetVertexBuffers(0, 5, buffers, offsets, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
				ctx->SetIndexBuffer(mesh.indices, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				for (uint32_t d = fm.firstDraw; d < fm.firstDraw + fm.drawCount; d++) {
					DrawIndexedIndirectAttribs a;
					a.IndexType = VT_UINT16;
					a.pAttribsBuffer = fg.args;
					a.DrawArgsOffset = (Uint64)d * 20;
					a.Flags = DRAW_FLAG_VERIFY_ALL;
					a.AttribsBufferStateTransitionMode = RESOURCE_STATE_TRANSITION_MODE_TRANSITION;
					ctx->DrawIndexedIndirect(a);
				}
			}
		}
		return true;
	};
	auto drawMeshes = [&](DrawMode mode) {
		const bool giPass = mode == DRAW_GI || mode == DRAW_GI_EMIT;
		const bool shadowPass = mode == DRAW_SHADOWS || mode == DRAW_SKY || giPass, motionPass = mode == DRAW_MOTION;
		const uint32_t casterFlags = (mode == DRAW_SKY || (giPass && shadows.giMode < 2)) ? SceneEntity::SEFLAG_STATIC_SHADOW
			: (SceneEntity::SEFLAG_STATIC_SHADOW | SceneEntity::SEFLAG_DYNAMIC_SHADOW);
		bool drawn = false;
		// the environment's binding committed once per call (it stays bound across the pipelines,
		// which share its signature): each commit takes fresh shader-visible descriptors for its
		// DYNAMIC variables, and one per batch ran the frame's share out late in a long game
		bool envCommitted = false;
		for (const auto& it : scene->matInsts) {
			const Material& mat = scene->modelCache->getMaterial(it.first.first);
			const int alpha = mat.alphaTest ? 1 : 0;
			IShaderResourceBinding* srb = getBinding(it.second.tex, mat);

			auto* model = it.first.second;
			auto* staticModel = model->getStaticModel();

			auto mt = _impl->meshMap.find(staticModel);
			if (mt == _impl->meshMap.end())
				mt = _impl->meshMap.emplace(staticModel, DilMesh::create(staticModel, device)).first;
			const DilMesh* enhMesh = &mt->second;

			const DilAnim* enhAnim = nullptr;
			if (model != staticModel) {
				auto* animModel = (AnimatedModel*)model;
				auto at = _impl->animMap.find(animModel);
				if (at == _impl->animMap.end())
					at = _impl->animMap.emplace(animModel, DilAnim::create(animModel, device)).first;
				enhAnim = &at->second;
			}

			if (enhAnim && !enhAnim->binding) {
				DilAnim* a = const_cast<DilAnim*>(enhAnim);
				_impl->animSignature->CreateShaderResourceBinding(&a->binding, true);
				a->bind = _impl->animBind(staticModel, device);
				a->binding->GetVariableByName(SHADER_TYPE_VERTEX, "AnimKeys")->Set(a->keys->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
				a->binding->GetVariableByName(SHADER_TYPE_VERTEX, "AnimBind")->Set(a->bind->GetDefaultView(BUFFER_VIEW_SHADER_RESOURCE));
			}

			// one draw per team colour (the UV set): the instances keep their own key frame and flags
			int prevColor = -1;
			instances.clear();
			motionInstances.clear();

			auto flush = [&]() {
				const size_t count = motionPass ? motionInstances.size() : instances.size();
				if (count == 0) return;
				uint64_t instanceOffset = 0;
				IBuffer* instanceBuffer = motionPass
					? dgfx->StreamVertexData(motionInstances.data(), count * sizeof(MotionInstance), instanceOffset)
					: dgfx->StreamVertexData(instances.data(), count * sizeof(Instance), instanceOffset);

				ctx->SetPipelineState((mode == DRAW_GI_EMIT ? _impl->giEmitPipelines : giPass ? _impl->giPipelines : shadowPass ? _impl->shadowPipelines
					: motionPass ? _impl->motionPipelines : mode == DRAW_DEPTH ? _impl->depthPipelines : _impl->colourPipelines(dgfx))[enhAnim ? 1 : 0][alpha]);
				drawn = true;
				ctx->CommitShaderResources(srb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				if (!envCommitted) {
					ctx->CommitShaderResources(_impl->envBinding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
					envCommitted = true;
				}
				if (enhAnim)
					ctx->CommitShaderResources(enhAnim->binding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
				else {
					IBuffer* buffers[5] = { enhMesh->vertices, enhMesh->normals, enhMesh->texcoords[prevColor], instanceBuffer, enhMesh->emblemSlot() };
					const Uint64 offsets[5] = { 0, 0, 0, instanceOffset, 0 };
					ctx->SetVertexBuffers(0, motionPass ? 4 : 5, buffers, offsets, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
				}
				ctx->SetIndexBuffer(enhMesh->indices, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

				PolygonList& polylist = staticModel->mesh.polyLists[0];
				uint32_t startIndex = 0, startVertex = 0;
				for (size_t g = 0; g < polylist.groups.size(); g++) {
					uint32_t numIndices = 3 * polylist.groups[g].tupleIndex.size();
					uint32_t numVertices = staticModel->mesh.groupIndices[g].size();
					if (staticModel->matIds[g] == it.first.first && numIndices > 0) {
						if (enhAnim) {
							// base vertex 0 (whether SV_VertexID includes it differs between APIs): the
							// group's start goes in VertexBase, and its UVs from their offset
							void* mapped = nullptr;
							ctx->MapBuffer(_impl->sceneConstBuffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
							memset(mapped, 0, 16);
							*(uint32_t*)mapped = startVertex;
							ctx->UnmapBuffer(_impl->sceneConstBuffer, MAP_WRITE);
							IBuffer* buffers[5] = { enhMesh->vertices, enhMesh->normals, enhMesh->texcoords[prevColor], instanceBuffer, enhMesh->emblemSlot() };
							const Uint64 offsets[5] = { (Uint64)startVertex * 12, (Uint64)startVertex * 4, (Uint64)startVertex * 8, instanceOffset, (Uint64)startVertex * 8 };
							ctx->SetVertexBuffers(0, motionPass ? 4 : 5, buffers, offsets, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, SET_VERTEX_BUFFERS_FLAG_RESET);
							ctx->DrawIndexed(DrawIndexedAttribs{ numIndices, VT_UINT16, DRAW_FLAG_VERIFY_ALL, (Uint32)count, startIndex, 0 });
						}
						else
							ctx->DrawIndexed(DrawIndexedAttribs{ numIndices, VT_UINT16, DRAW_FLAG_VERIFY_ALL, (Uint32)count, startIndex, startVertex });
					}
					startIndex += numIndices;
					startVertex += numVertices;
				}

				instances.clear();
				motionInstances.clear();
			};

			const bool animated = enhAnim && enhAnim->animTimes.size() >= 2;
			// a tree bare of leaves (winter, burnt; wkbai's seasons): only its bark drawn; a model
			// without bark (a bush) not at all once burnt, as it is in winter
			auto isBark = [](const std::string& f) {
				std::string l = f;
				for (char& c : l) c = (char)tolower((unsigned char)c);
				return l.find("bark") != std::string::npos;
			};
			const bool barkMaterial = isBark(mat.textureFilename);
			bool modelHasBark = false;
			if (!barkMaterial) {
				auto bt = _impl->hasBark.find(staticModel);
				if (bt == _impl->hasBark.end()) {
					bool any = false;
					for (uint32_t id : staticModel->matIds)
						any |= isBark(scene->modelCache->getMaterial(id).textureFilename);
					bt = _impl->hasBark.emplace(staticModel, any).first;
				}
				modelHasBark = bt->second;
			}
			for (SceneEntity* ent : it.second.list) {
				if (shadowPass && !(ent->flags & casterFlags))
					continue;
				// (a ruin gives off no light: SEFLAG_DARK)
				if (mode == DRAW_GI_EMIT && (ent->flags & SceneEntity::SEFLAG_DARK))
					continue;
				if ((ent->flags & SceneEntity::SEFLAG_BARE) && !barkMaterial && (modelHasBark || (ent->flags & SceneEntity::SEFLAG_CHARRED)))
					continue;
				if (motionPass) {
					// the first of the entity's materials in this frame: what was drawn becomes the
					// last frame's
					if (ent->drawnFrame != frameIndex) {
						ent->previousValid = ent->drawnFrame + 1 == frameIndex;
						ent->previousTransform = ent->drawnTransform;
						ent->previousAnimTime = ent->drawnAnimTime;
						ent->drawnTransform = ent->transform;
						ent->drawnAnimTime = ent->animTime;
						ent->drawnFrame = frameIndex;
					}
					// still: the camera's motion covers it
					const bool moved = memcmp(&ent->transform, &ent->previousTransform, sizeof(Matrix)) != 0
						|| (animated && ent->animTime != ent->previousAnimTime);
					if (!ent->previousValid || !moved)
						continue;
				}
				Instance inst;
				inst.transform = ent->transform.getTranspose();
				// (bits 24-26: the owner's team colour, TeamColours, for the HD models' team materials)
				inst.flags = (ent->flags & 0xFFFFFF) | (uint32_t)TeamColours::index(ent->color) << 24;
				if (ent->flags & SceneEntity::SEFLAG_WIND)
					inst.flags |= WindGroupOf(ent->transform) << WIND_GROUP_SHIFT;
				if (animated)
					keyFrames(inst, enhAnim, (AnimatedModel*)model, ent->animTime);
				const int actualColor = ent->color % enhMesh->texcoords.size();
				if ((motionPass ? motionInstances.size() : instances.size()) >= _impl->MAX_INSTANCES || actualColor != prevColor)
					flush();
				prevColor = actualColor;
				if (motionPass) {
					MotionInstance mi;
					mi.current = inst;
					mi.previous = inst;
					mi.previous.transform = ent->previousTransform.getTranspose();
					if (animated)
						keyFrames(mi.previous, enhAnim, (AnimatedModel*)model, ent->previousAnimTime);
					motionInstances.push_back(mi);
				}
				else
					instances.push_back(inst);
			}
			flush();
		}
		if (mode != DRAW_MOTION && drawForest(mode == DRAW_SKY ? DRAW_SHADOWS : mode, shadowPass ? casterFlags : 0))
			drawn = true;
		return drawn;
	};

	// Static shadows: the casters seen from the sun, orthographic over a square around the
	// point the camera looks at, snapped to whole texels so that the edges don't shimmer.
	if (!prepared)
		shadows.staticShadowValid = false;
	if (!prepared && shadows.staticShadows && shadows.staticShadowDSV) {
		const Vector3 sun = scene->sunDirection.normal();
		const Vector3 target = camera->position + camera->direction.normal() * STATIC_SHADOW_RADIUS * 0.75f;
		const Vector3 up = std::abs(sun.y) > 0.99f ? Vector3(0, 0, 1) : Vector3(0, 1, 0);
		Matrix view = Matrix::getLHLookAtViewMatrix(target + sun * (STATIC_SHADOW_DEPTH * 0.5f), target, up);
		const float texel = 2.0f * STATIC_SHADOW_RADIUS / shadows.staticShadowDSV->GetTexture()->GetDesc().Width;
		view._41 = std::round(view._41 / texel) * texel;
		view._42 = std::round(view._42 / texel) * texel;
		Matrix ortho = Matrix::getZeroMatrix();
		ortho._11 = ortho._22 = 1.0f / STATIC_SHADOW_RADIUS;
		ortho._33 = 1.0f / STATIC_SHADOW_DEPTH;
		ortho._44 = 1.0f;
		const Matrix lightMatrix = view * ortho;

		ITextureView* dsv = shadows.staticShadowDSV;
		ctx->SetRenderTargets(0, nullptr, dsv, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		ctx->ClearDepthStencil(dsv, CLEAR_DEPTH_FLAG, 1.0f, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		gfx->SetTransformMatrix(&lightMatrix);
		PROFILE_SCOPE("Shadow map");
		const DiligentGfx::LocalFogPause noFog((DiligentGfx*)gfx);
		shadows.staticShadowValid = drawMeshes(DRAW_SHADOWS);
		shadows.staticShadowMatrix = lightMatrix;
		gfx->SetTransformMatrix(&camera->sceneMatrix);
		dgfx->RestoreRenderTargets();
	}

	// The sky light's map (RenderSettings::skyGI): the static casters from straight above over its
	// square, then per texel the horizon over them and the terrain (DiligentClouds)
	if (!prepared && shadows.skyOccOn) {
		PROFILE_SCOPE("Sky light map");
		using Env = DiligentGfx::ShadowEnvironment;
		const float half = Env::SKY_OCC_RADIUS;
		const Vector3 centre(shadows.skyOccOrigin[0] + half, 0, shadows.skyOccOrigin[1] + half);
		Matrix view = Matrix::getLHLookAtViewMatrix(Vector3(centre.x, Env::SKY_OCC_TOP, centre.z), centre, Vector3(0, 0, 1));
		Matrix ortho = Matrix::getZeroMatrix();
		ortho._11 = ortho._22 = 1.0f / half;
		ortho._33 = 1.0f / Env::SKY_OCC_RANGE;
		ortho._44 = 1.0f;
		const Matrix topDown = view * ortho;
		ITextureView* dsv = shadows.skyDepth->GetDefaultView(TEXTURE_VIEW_DEPTH_STENCIL);
		ctx->SetRenderTargets(0, nullptr, dsv, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		ctx->ClearDepthStencil(dsv, CLEAR_DEPTH_FLAG, 1.0f, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		gfx->SetTransformMatrix(&topDown);
		drawMeshes(DRAW_SKY);
		gfx->SetTransformMatrix(&camera->sceneMatrix);
		if (!shadows.skyOccBinding || _impl->occHeights != shadows.terrainHeights) {
			shadows.skyOccBinding.Release();
			shadows.skyOccSignature->CreateShaderResourceBinding(&shadows.skyOccBinding, true);
			shadows.skyOccBinding->GetVariableByName(SHADER_TYPE_PIXEL, "heightTexture")->Set(shadows.terrainHeights);
			_impl->occHeights = shadows.terrainHeights;
		}
		ITextureView* rtv = shadows.skyOcc->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		ctx->SetPipelineState(shadows.skyOccPipeline);
		ctx->CommitShaderResources(shadows.skyOccBinding, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
		dgfx->RestoreRenderTargets();
		// its means (SkyVisibility's fade towards the edge)
		ctx->GenerateMips(shadows.skyOcc->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	}

	// The dynamic GI (RenderSettings::dynamicGI, DiligentGI): the models from straight above over
	// the bounce map's square (as the sky light's casters: the same height and depth range), then
	// the bounce map's light from them, the terrain and the sky light's map
	if (!prepared && shadows.skyOccOn && shadows.giMode > 0 && shadows.giRefresh && !shadows.portraitPass) {
		PROFILE_SCOPE("Dynamic GI");
		using Env = DiligentGfx::ShadowEnvironment;
		const float half = Env::GI_EXTENT * 0.5f;
		const Vector3 centre(shadows.giOrigin[0] + half, 0, shadows.giOrigin[1] + half);
		Matrix view = Matrix::getLHLookAtViewMatrix(Vector3(centre.x, Env::SKY_OCC_TOP, centre.z), centre, Vector3(0, 0, 1));
		Matrix ortho = Matrix::getZeroMatrix();
		ortho._11 = ortho._22 = 1.0f / half;
		ortho._33 = 1.0f / Env::SKY_OCC_RANGE;
		ortho._44 = 1.0f;
		const Matrix topDown = view * ortho;
		ITextureView* rtv = shadows.giCapture->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		ITextureView* emitRtv = shadows.giCaptureEmission->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		ITextureView* dsv = shadows.giCaptureDepth->GetDefaultView(TEXTURE_VIEW_DEPTH_STENCIL);
		const float none[4] = { 0, 0, 0, -1 }, dark[4] = { 0, 0, 0, 0 };
		GITimerBegin(dgfx);
		ctx->SetRenderTargets(1, &rtv, dsv, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		ctx->ClearRenderTarget(rtv, none, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->ClearDepthStencil(dsv, CLEAR_DEPTH_FLAG, 1.0f, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		gfx->SetTransformMatrix(&topDown);
		drawMeshes(DRAW_GI);
		// the light they give off (none without emissive maps: only cleared)
		ctx->SetRenderTargets(1, &emitRtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		ctx->ClearRenderTarget(emitRtv, dark, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		if (_impl->anyEmissive)
			drawMeshes(DRAW_GI_EMIT);
		gfx->SetTransformMatrix(&camera->sceneMatrix);
		dgfx->RestoreRenderTargets();
		RenderGIRadiance(dgfx);
		GITimerEnd(dgfx);
	}
	else if (!prepared && shadows.giMode > 0)
		GITimerSkip();
	// Ultra: the emissive maps' lights where their glowing texels are (every frame: units move)
	if (!prepared && shadows.giMode >= 3 && !shadows.portraitPass && shadows.giLights) {
		PROFILE_SCOPE("Emissive lights");
		_impl->placeEmitterLights(scene, shadows, ctx);
	}

	// The ray-traced shadows' casters (and what the ray-traced reflections see): every entity
	// casting a shadow, with its mesh's structure
	// (an animated one's at its current key frame), then the frame's top-level structure
	// (the world's only: never from the panel's portrait)
	if (!prepared && !shadows.portraitPass && (shadows.rayShadowsOn || shadows.rayReflectionsOn || shadows.modelRtReflectionsOn)) {
		PROFILE_SCOPE("RT structures");
		if (!shadows.rayShadows)
			shadows.rayShadows = new DiligentRayShadows(device);
		if (!shadows.rayShadows->usable())
			shadows.rayShadowsSupported = false;
		else {
			DiligentRayShadows* rts = shadows.rayShadows;
			const auto rtStart = std::chrono::steady_clock::now();
			rts->beginFrame();
			const uint64_t rtFrame = rts->frame();
			{
				PROFILE_SCOPE("Wind");
				rts->windBegin(ctx, TreeWindNow(dgfx->FrameIndex(), false));
			}
			// a tree's structure bent in the wind by its group (TreeWind.h), null with the wind off
			auto windBlasOf = [&](StaticModel* sm, DilMesh& mesh, const Matrix& transform) -> IBottomLevelAS* {
				return rts->windBlas(ctx, &mesh, [&]() {
					std::vector<Vector3> rest;
					rest.reserve(mesh.totVertices);
					for (auto& grp : sm->mesh.groupIndices)
						for (auto& tup : grp)
							rest.push_back(*(const Vector3*)(sm->mesh.vertices.data() + 3 * tup.vertex));
					return rest;
				}, mesh.indices, mesh.rtGroups, WindGroupOf(transform));
			};
			// a mesh's alpha-tested groups (leaves) for the structures: their texture as drawn and per
			// triangle its UVs; false until they are known
			auto resolveRtAlpha = [&](StaticModel* staticModel, DilMesh& mesh) -> bool {
				if (!mesh.rtAlphaResolved) {
					// (only once their textures are on the GPU: the binding's stand-in would stay in
					// the structures for good; asked for meanwhile, the mesh casts no shadow until then)
					bool ready = true;
					const Mesh& m0 = staticModel->mesh;
					for (size_t g = 0; g < mesh.rtGroups.size() && g < m0.polyLists[0].groups.size(); g++) {
						const Material& gm = scene->modelCache->getMaterial(staticModel->matIds[g]);
						if (gm.alphaTest && dgfx->TouchTexture(scene->texCache.getTexture(gm.textureFilename.c_str())) == ~0u)
							ready = false;
					}
					if (!ready)
						return false;
					mesh.rtAlphaResolved = true;
					const Mesh& m = staticModel->mesh;
					const PolygonList& pl = m.polyLists[0];
					for (size_t g = 0; g < mesh.rtGroups.size() && g < pl.groups.size() && m.uvLists.size() > 0; g++) {
						const Material& gm = scene->modelCache->getMaterial(staticModel->matIds[g]);
						if (!gm.alphaTest)
							continue;
						texture tex = scene->texCache.getTexture(gm.textureFilename.c_str());
						IShaderResourceBinding* tsrb = getBinding(tex, gm);
						auto& grp = mesh.rtGroups[g];
						grp.alphaTexture = (ITextureView*)tsrb->GetVariableByName(SHADER_TYPE_PIXEL, "inpTexture")->Get();
						const auto& uvl = m.uvLists[0];
						const auto& gi = m.groupIndices[g];
						for (const auto& tri : pl.groups[g].tupleIndex)
							for (int k = 0; k < 3; k++) {
								const IndexTuple& v = gi[tri[k]];
								grp.alphaUVs.push_back(uvl[2 * v.uv]);
								grp.alphaUVs.push_back(uvl[2 * v.uv + 1]);
							}
					}
				}
				return true;
			};
			for (const auto& it : scene->matInsts) {
				auto* model = it.first.second;
				auto* staticModel = model->getStaticModel();
				auto mt = _impl->meshMap.find(staticModel);
				if (mt == _impl->meshMap.end())
					continue;
				DilMesh& mesh = mt->second;
				if (!resolveRtAlpha(staticModel, mesh))
					continue;
				const DilAnim* anim = nullptr;
				if (model != staticModel) {
					auto at = _impl->animMap.find((AnimatedModel*)model);
					if (at != _impl->animMap.end() && at->second.animTimes.size() >= 2 && at->second.duration > 0)
						anim = &at->second;
				}
				// a still mesh's structure, looked up once for the list (not per tree)
				IBottomLevelAS* stillBlas = nullptr;
				bool stillLooked = false;
				for (SceneEntity* ent : it.second.list) {
					if (!(ent->flags & (SceneEntity::SEFLAG_STATIC_SHADOW | SceneEntity::SEFLAG_DYNAMIC_SHADOW)) || ent->rtFrame == rtFrame)
						continue;
					ent->rtFrame = rtFrame;
					IBottomLevelAS* blas = nullptr;
					if (anim) {
						// the pose's structure, cached (DiligentRayShadows drops the ones unused for a
						// while); a new one's pose worked out here, at most a few a frame. The poses
						// at eighths of the way between key frames, the nearest one: the key frame's
						// alone, while the drawn mesh blends towards the next, made a moving part's
						// shadow copy a plane at another angle, which shadowed the drawn surface in
						// a straight line where it lay above it (the HD Blacksmith's bellows board,
						// reported by the HD-models session, 2026-11-09)
						constexpr uint32_t SUBSTEPS = 8;
						const uint32_t animtime = ((int32_t)ent->animTime < 0 ? 0u : ent->animTime) % anim->duration;
						float t;
						uint32_t frame = DilAnim::keyAt(anim->animTimes, animtime, t);
						uint32_t step = (uint32_t)std::lround(t * SUBSTEPS);
						if (step >= SUBSTEPS) {
							frame++; // (the next key frame itself: its own pose)
							step = 0;
						}
						const uint32_t poseId = frame * SUBSTEPS + step;
						const uint32_t t0 = anim->animTimes[frame];
						const uint32_t poseTime = step == 0 ? t0 : t0 + (uint32_t)((uint64_t)(anim->animTimes[frame + 1] - t0) * step / SUBSTEPS);
						blas = rts->cached(anim, poseId);
						if (_impl->poseFrame != frameIndex) {
							_impl->poseFrame = frameIndex;
							_impl->posesBuilt = 0;
							_impl->poseMs = 0.0;
						}
						// (new poses within the frame's allowance, up to 24 and 1.5 ms, and while
						// the animation's pool has a structure free: the positions into
						// DiligentRayShadows's shared buffer, built into it; no GPU allocation
						// here, those are made on a worker thread: the play test of 2026-11-16's
						// hitches of up to 2.8 s were a buffer and a structure made per pose)
						if (!blas && _impl->posesBuilt < 24 && _impl->poseMs < 1.5 && rts->poseSlot(anim, mesh.rtGroups)) {
							const auto p0 = std::chrono::steady_clock::now();
							_impl->posesBuilt++;
							auto* animModel = (AnimatedModel*)model;
							const Vector3* v = (const Vector3*)animModel->interpolate(poseTime);
							std::vector<Vector3>& pose = _impl->poseScratch;
							pose.clear();
							pose.reserve(mesh.totVertices);
							for (auto& grp : staticModel->mesh.groupIndices)
								for (auto& tup : grp)
									pose.push_back(v[tup.vertex]);
							blas = rts->pose(ctx, anim, poseId, (const float*)pose.data(), mesh.totVertices, mesh.indices, mesh.rtGroups);
							_impl->poseMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - p0).count();
						}
						// meanwhile the nearest pose made already (within two key frames) stands
						// in, rather than no shadow at all
						if (!blas)
							blas = rts->cachedNear(anim, poseId, 2 * SUBSTEPS);
						if (!blas)
							continue;
					}
					else {
						if ((ent->flags & SceneEntity::SEFLAG_WIND) && rts->windOn())
							blas = windBlasOf(staticModel, mesh, ent->transform);
						if (!blas) {
							if (!stillLooked) {
								stillBlas = rts->blas(ctx, &mesh, 0, mesh.vertices, 0, mesh.totVertices, mesh.indices, mesh.rtGroups);
								stillLooked = true;
							}
							blas = stillBlas;
						}
					}
					rts->add(blas, ent->transform);
				}
			}
			// (only the part a building levelled since the last frame, when that is all that changed)
			rts->setTerrain(ctx, shadows.rayShadowsOn ? shadows.rtTerrain : nullptr, shadows.rtTerrainVersion,
				shadows.rtTerrainAll ? nullptr : &shadows.rtTerrainRects);
			shadows.rtTerrainAll = false;
			shadows.rtTerrainRects.clear();
			// the forest's trees: the still structure (built again or updated as the forest changes)
			{
				PROFILE_SCOPE("Forest");
				// (per model and wind group: a tree in the wind its group's bent structure)
				std::map<std::pair<Model*, uint32_t>, IBottomLevelAS*> known;
				const bool wind = rts->windOn();
				rts->setForest(ctx, forestOn ? forestData : nullptr, fg.rebuiltForRt, fg.changedForRt, [&](const ForestTree& t) -> IBottomLevelAS* {
					const bool bends = wind && (t.flags & SceneEntity::SEFLAG_WIND);
					const uint32_t group = bends ? WindGroupOf(t.transform) : ~0u;
					auto k = known.find({ t.model, group });
					if (k != known.end())
						return k->second;
					StaticModel* sm = t.model->getStaticModel();
					DilMesh& mesh = meshOf(sm);
					IBottomLevelAS* b = nullptr;
					if (resolveRtAlpha(sm, mesh)) {
						if (bends)
							b = windBlasOf(sm, mesh, t.transform);
						if (!b)
							b = rts->blas(ctx, &mesh, 0, mesh.vertices, 0, mesh.totVertices, mesh.indices, mesh.rtGroups);
					}
					known[{ t.model, group }] = b;
					return b;
				});
				fg.rebuiltForRt = false;
				fg.changedForRt.clear();
			}
			PROFILE_SCOPE("Top level");
			rts->build(ctx);
			const double rtMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - rtStart).count();
			if (rtMs > 30.0) {
				const auto& st = rts->stats;
				printf("RT structures: %.1f ms (frame %llu): %d new structures %.1f ms, %d dropped %.1f ms, terrain %d %.1f ms, top level %.1f ms%s; %zu structures, %zu instances\n",
					rtMs, (unsigned long long)frameIndex, st.created, st.createMs, st.evicted, st.evictMs, st.terrain, st.terrainMs, st.tlasMs,
					st.tlasGrown ? " (grown)" : "", rts->blasCount(), rts->instanceCount());
			}
		}
	}

	// the depth pre-pass: the models' depth alone, into the lighting depth; the shading comes in
	// the next render()
	if (depthOnly) {
		if (_impl->depthTarget) {
			PROFILE_SCOPE("Models' depth");
			const DiligentGfx::LocalFogPause noFog((DiligentGfx*)gfx);
			ctx->SetRenderTargets(0, nullptr, _impl->depthTarget, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			ctx->SetViewports(1, nullptr, 0, 0);
			drawMeshes(DRAW_DEPTH);
		}
		_impl->prepared = true;
		return;
	}
	_impl->prepared = false;
	{
		PROFILE_SCOPE("Models");
		drawMeshes(DRAW_SCENE);
	}

	// FSR 3.1: the motion vectors of what moved, seen by the camera without its jitter now and
	// in the last frame (none after a frame without them: no last camera)
	if (ITextureView* motion = dgfx->MotionVectorTarget()) {
		Matrix projection = camera->projMatrix;
		if (!camera->orthoMode) {
			projection._31 -= g_projectionJitter[0];
			projection._32 -= g_projectionJitter[1];
		}
		const Matrix viewProj = camera->viewMatrix * projection;
		const bool cameraValid = _impl->motionFrame + 1 == frameIndex;
		const Matrix matrices[2] = { viewProj.getTranspose(), _impl->motionViewProj.getTranspose() };
		_impl->motionViewProj = viewProj;
		_impl->motionFrame = frameIndex;
		ctx->MapBuffer(_impl->motionConstBuffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
		memcpy(mapped, matrices, sizeof(matrices));
		ctx->UnmapBuffer(_impl->motionConstBuffer, MAP_WRITE);
		if (cameraValid) {
			PROFILE_SCOPE("Motion vectors");
			ctx->SetRenderTargets(1, &motion, dgfx->CurrentDepthTarget(), RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			drawMeshes(DRAW_MOTION);
			dgfx->RestoreRenderTargets();
		}
	}
}

