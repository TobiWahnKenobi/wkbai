// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

// Post-processing of the 3D scene: ambient occlusion and bloom (see DiligentPostProcess.h).
// Passes, each a full-screen triangle:
//  1. AO, half size: the view-space position from the depth, its normal from the neighbouring
//     positions, 12 samples on a spiral within the radius, rotated per pixel; fades out with the
//     distance (the far view is fogged anyway) and is 1 on the sky.
//  2. Bright pass, half size: what is brighter than the threshold.
//  3. and 4. A 9-tap Gaussian blur of it, across and down.
//  5. Composite into the back buffer: the scene times the AO (blurred by four bilinear taps), plus
//     the bloom.
//  6. With FXAA, the composite goes into a target first, and FXAA (after Lottes' FXAA 3.11
//     quality: the edge's direction from the luma around, a search along it for its ends,
//     the pixel blended across it by its place on the edge, plus a subpixel blend) writes it
//     into the back buffer.
//  7. With TAA (the camera jittered by a sub-pixel Halton (2, 3) offset every frame, 8 steps),
//     the composite is blended into the previous frames' history, found by reprojecting the
//     pixel through its depth (the nearest depth around it, so edges move with the nearer
//     object); the history is clipped to the 3 x 3 neighbourhood's colour spread in YCoCg
//     (mean +- 1.25 sigma), which keeps moving units and particles from leaving trails.
//  8. With FSR (AMD FidelityFX Super Resolution 1, after ffx_fsr1.h, MIT licence), the scene is
//     drawn smaller and EASU scales the anti-aliased result up to the back buffer's size: a
//     12-tap filter around the pixel, a Lanczos-like kernel stretched along the local edge's
//     direction, clamped to the 4 nearest texels. RCAS then sharpens it (also after TAA without
//     FSR): the most sharpening that doesn't clip the 4 neighbours, less where it looks like noise.
//  9. With FSR 3.1 (instead of 6. to 8.), the motion vectors: the moving objects' as the scene
//     renderer drew them, elsewhere the camera's motion through the depth (where the point was
//     in the last frame). The reactive mask, where FSR trusts the current frame over its
//     history: 0.6 where the water changed the scene (since copyOpaque: it animates, but less
//     makes its surface shimmer with the jitter), 0.9 where the waterfalls and particles did
//     (since copyAfterWater; faint sparks would leave trails). Then DiligentFsr3 anti-aliases
//     and upscales the composite, and a copy puts its result into the back buffer.

#include "DiligentPostProcess.h"
#include "AirFog.h"
#include "ShaderCache.h"
#include "../settings.h"
#include "../util/LoadingProgress.h"
#include "DiligentFsr3.h"
#include "UpscalerPlugin.h"
#include "GpuProfiler.h"
#include "DiligentClouds.h"
#include <nlohmann/json.hpp>
#include <memory>
#include <cstring>
#include <chrono>
#include <future>
#include "../util/util.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>
#include <string>
#include <vector>

using namespace Diligent;

static const char postShaderCode[] = R"---(
cbuffer PostBuffer
{
	float4 Proj;  // P11, P22, P33, P43
	float4 Texel; // 1 / full width, 1 / full height, 1 / half width, 1 / half height
	float4 Ao;    // radius, strength (0: none, or already in the scene's shading)
	float4 Bloom; // threshold, intensity, blur direction (texels)
	float4 FogX;  // fog of war: world x of a view-space point (the inverse view's first column)
	float4 FogZ;  // and its world z
	float4 Fog;   // 1 / (5 m x tiles across), 1 / (5 m x tiles down), brightness where unseen, on
	float4 Easu;  // FSR: input size / output size, 0.5 x that - 0.5
	float4 Sizes; // the scene's width and height, the output's
	float4 Rcas;  // sharpening (FSR's exp2(-stops)), the sharpened image's width and height
	float4 Taa;   // history valid, the current frame's weight; the map-edge fog's start and
	              // opaque distance outside the playable area (the scene's FogBuffer.EdgeFog.zw)
	matrix TaaInverseView;  // view space -> world (row vectors)
	matrix TaaPrevViewProj; // world -> the previous frame's clip space, unjittered
	float4 Motion; // FSR 3: the jitter in UV, the object motion's "none" (NO_OBJECT_MOTION)
	float4 Blur;   // camera motion blur: the shutter (0 off), the longest smear and a cut (pixels); tilt-shift radius
	float4 Heat;   // a heatwave's shimmer: strength (0 off), a clock in seconds; a lightning flash (0 none, 1 full)
	float4 Rainbow; // the point opposite the sun (a world direction), the bow's strength (0 none)
	float4 Look;    // the HDR look (RenderSettings::hdrLook): on (2: the HDR pipeline, the scene's
	                // light before the curve in tColor), vibrance, the output's top (the HDR10
	                // output: the peak over the paper white in display values; 0: 1), the filmic curve's
	                // contrast (the scene's FogBuffer HdrContrast: LookCurve's slope 1 + 0.4 w)
	float4 Tune;    // the picture's tuning (RenderSettings::lookTemperature ...): the white
	                // balance's gains (rgb), the shadows' lift (w)
	float4 Tune2;   // the midtones' gamma, the highlights' gain, the vignette, the film grain
	float4 Tune3;   // 1: the vignette and the grain in the last pass (after TAA or FSR 3, which
	                // would smear the grain: RCAS, the copy), 0: in the composite
	// the scene's fog for the fog of war's darkening (FogAmount, AirFog.h; the same values as the
	// scene's FogBuffer)
	float4 FogCamera; // xyz: the camera; w: how much of the fog is the weather's (0 none, clear weather)
	float4 EdgeFog;
	float4 AirHaze;
	float4 AirInfo;
	float FogStartDist;
	float FogEndDist;
	float2 FogFree;
};
Texture2D tColor;
Texture2D tDepth;
Texture2D tAo;
Texture2D tBloom;
Texture2D tResolved; // the composite, for FXAA
Texture2D tFog;      // fog of war: per 5 m tile, 1 where the player's units see
Texture2D tHistory;  // TAA: the previous frames
Texture2D tEasu;     // FSR: the image to scale up
Texture2D tSharpen;  // RCAS: the image to sharpen
Texture2D tObjectMotion; // FSR 3: the moving objects' motion vectors
Texture2D tCopy;     // FSR 3's result, for the back buffer
Texture2D tOpaque;   // FSR 3: the scene before its water
Texture2D tWater;    // and before its other transparent parts
Texture2D tShafts;   // the light shafts (half size)
Texture2D tRtShadow; // the ray-traced shadows' mask (1 sunlit; the contact shadows')
SamplerState sLinear;
SamplerState sPoint;

struct VS_OUTPUT
{
	float4 Pos : SV_POSITION;
	float2 Uv : TEXCOORD0;
};

VS_OUTPUT VS(uint id : SV_VertexID)
{
	VS_OUTPUT o;
	float2 p = float2((id << 1) & 2, id & 2) * 2 - 1;
	o.Pos = float4(p, 0, 1);
	o.Uv = float2(p.x * 0.5 + 0.5, 0.5 - p.y * 0.5);
	return o;
}

float3 ViewPosAt(float2 uv, float d)
{
	float z = Proj.w / (d - Proj.z);
	float2 ndc = float2(uv.x * 2 - 1, 1 - uv.y * 2);
	return float3(ndc.x * z / Proj.x, ndc.y * z / Proj.y, z);
}

float3 ViewPos(float2 uv)
{
	float d = tDepth.SampleLevel(sPoint, uv, 0).r;
	float z = Proj.w / (d - Proj.z);
	float2 ndc = float2(uv.x * 2 - 1, 1 - uv.y * 2);
	return float3(ndc.x * z / Proj.x, ndc.y * z / Proj.y, z);
}

float4 PS_Ao(VS_OUTPUT input) : SV_Target
{
	float d = tDepth.SampleLevel(sPoint, input.Uv, 0).r;
	if (d >= 0.99999)
		return float4(1, 1, 1, 1);
	float3 p = ViewPos(input.Uv);
	float3 px = ViewPos(input.Uv + float2(Texel.z, 0)) - p;
	float3 py = ViewPos(input.Uv + float2(0, Texel.w)) - p;
	float3 n = normalize(cross(py, px));
	if (dot(n, p) > 0)
		n = -n;
	float radius = Ao.x;
	// the radius on the screen, as a part of the screen's height (uv)
	float screenRadius = radius * Proj.y / p.z * 0.5;
	float noise = frac(52.9829189 * frac(dot(input.Pos.xy, float2(0.06711056, 0.00583715))));
	float occlusion = 0;
	const int SAMPLES = 12;
	[unroll] for (int i = 0; i < SAMPLES; i++) {
		float t = (i + 0.5) / SAMPLES;
		float angle = (i * 2.39996 + noise * 6.28318);
		float2 offset = float2(cos(angle), sin(angle)) * t * screenRadius;
		offset.x *= Proj.x / Proj.y;
		float3 s = ViewPos(input.Uv + offset);
		float3 v = s - p;
		float dist = length(v);
		float range = saturate(1 - (dist - radius) / radius);
		occlusion += max(0, dot(v, n) / max(dist, 1e-4) - 0.22) * range;
	}
	float ao = saturate(1 - occlusion / SAMPLES * 1.6);
	ao = lerp(ao, 1, saturate((p.z - 120) / 180));
	return float4(ao, ao, ao, 1);
}

// The contact shadows (RenderSettings::contactShadows): from the lighting depth's point a short
// march towards the sun (Ao.xyz in view space, Ao.w long); occluded where a sample lies behind
// the depth there, but not by more than Bloom.y (a thin object in front, not the far side of
// one); faded out by Bloom.z. Times the ray-traced shadows' mask; Bloom.x: how dark.
float4 PS_Contact(VS_OUTPUT input) : SV_Target
{
	float d = tDepth.SampleLevel(sPoint, input.Uv, 0).r;
	if (d >= 0.99999)
		return float4(1, 1, 1, 1);
	float3 p = ViewPosAt(input.Uv, d);
	// the ray-traced mask filtered over 3 x 3 pixels of about the same depth (one jittered ray per
	// pixel: on a moving object FSR keeps no history, and the raw noise showed as a crawling
	// sawtooth along the shadow's edge, the HD Blacksmith's bellows of 2026-11-09)
	float rt = 0, wsum = 0;
	[unroll] for (int j = -1; j <= 1; j++)
		[unroll] for (int i = -1; i <= 1; i++) {
			float2 uv = input.Uv + float2(i, j) * Texel.xy;
			float z = Proj.w / (tDepth.SampleLevel(sPoint, uv, 0).r - Proj.z);
			float w = (i == 0 && j == 0 ? 2 : 1) * saturate(1 - abs(z - p.z) / (0.02 * p.z + 0.05));
			rt += tRtShadow.SampleLevel(sPoint, uv, 0).r * w;
			wsum += w;
		}
	rt /= max(wsum, 1e-4);
	if (rt <= 0 || Bloom.x <= 0)
		return float4(rt, rt, rt, 1);
	if (p.z > Bloom.z)
		return float4(rt, rt, rt, 1);
	float noise = frac(52.9829189 * frac(dot(input.Pos.xy, float2(0.06711056, 0.00583715))));
	float occluded = 0;
	const int STEPS = 12;
	[loop] for (int i = 0; i < STEPS; i++) {
		float t = (i + noise) / STEPS * Ao.w;
		float3 s = p + Ao.xyz * t;
		float2 uv = float2(s.x * Proj.x / s.z * 0.5 + 0.5, 0.5 - s.y * Proj.y / s.z * 0.5);
		if (any(uv < 0) || any(uv > 1) || s.z <= 0)
			break;
		float z = Proj.w / (tDepth.SampleLevel(sPoint, uv, 0).r - Proj.z);
		float behind = s.z - z;
		if (behind > 0.03 + s.z * 0.002 && behind < Bloom.y) {
			occluded = 1;
			break;
		}
	}
	float fade = saturate((Bloom.z - p.z) / (Bloom.z * 0.3));
	float c = rt * (1 - occluded * Bloom.x * fade);
	return float4(c, c, c, 1);
}

// The scene's filmic curve (the renderers' LookCurve, RenderSettings::hdrLook) and its inverse,
// on the brightest channel: so the composite can add the bloom and the light shafts to the
// light as it was before the curve and roll the sum off over the curve's shoulder again, and the
// bloom take only the light that was over white. (Added after the curve, they were clipped
// channel by channel: with the look's brighter sky over the bloom's threshold the whole sky
// bloomed, and a cloudy sky with the sun on the screen went white: the user's play test 18,
// item L2.) s: the slope through mid-grey.
// (top: the white the shoulder runs to, 1; the HDR10 output's peak above the paper white, the
// same toe and middle)
float LookCurvePost(float m, float s, float top)
{
	const float P = 0.46, X0 = 0.2, X1 = 0.75;
	if (m < X0) {
		const float y0 = P + s * (X0 - P);
		return y0 * pow(m / X0, s * X0 / y0);
	}
	if (m < X1)
		return P + s * (m - P);
	const float y1 = P + s * (X1 - P);
	return top - (top - y1) * exp(-(m - X1) * s / (top - y1));
}
// the composite's top: 1, or the HDR10 output's (Look.z)
float OutWhite()
{
	return Look.z > 1 ? Look.z : 1;
}
// The picture's finish (RenderSettings::vignette, filmGrain), in the last pass that draws the
// picture: the vignette (the corners darker, by the distance from the middle, the screen's shape
// kept) and the film grain (a hash per pixel and frame, most in the middle tones, none in black).
// Nothing at their defaults. (wkbai's own, no outside code.)
float3 FinishPicture(float3 c, float2 uv, float2 pos)
{
	const float top = OutWhite();
	if (Tune2.z > 0) {
		const float aspect = Sizes.z / max(Sizes.w, 1);
		const float r = length((uv - 0.5) * float2(aspect, 1)) / length(float2(aspect, 1) * 0.5); // 1 in the corners
		c *= 1 - Tune2.z * 0.65 * smoothstep(0.35, 1.05, r);
	}
	if (Tune2.w > 0) {
		const float t = frac(Heat.y * 23.17) * 97.3;
		const float g = frac(sin(dot(pos + t, float2(12.9898, 78.233))) * 43758.5453)
			+ frac(sin(dot(pos + t + 17.1, float2(39.3467, 11.135))) * 24634.6345) - 1;
		const float l = saturate(dot(max(c, 0) / top, float3(0.2126, 0.7152, 0.0722)));
		c += g * Tune2.w * 0.09 * sqrt(l) * (1.15 - l) * top;
	}
	return c;
}
float LookCurveInverse(float y, float s)
{
	const float P = 0.46, X0 = 0.2, X1 = 0.75;
	y = min(y, 0.995);
	const float y0 = P + s * (X0 - P), y1 = P + s * (X1 - P);
	if (y < y0)
		return X0 * pow(max(y, 0) / y0, y0 / (s * X0));
	if (y < y1)
		return P + (y - P) / s;
	return X1 - (1 - y1) / s * log((1 - y) / (1 - y1));
}
// the scene's colour as the light before the curve (the brightest channel undone, the others
// scaled with it)
float3 LookUndo(float3 c)
{
	const float m = max(c.r, max(c.g, c.b));
	return m > 1e-5 ? c * (LookCurveInverse(m, 1 + 0.4 * Look.w) / m) : c;
}
// and back through the curve, with its highlights going towards white (as LookColour), up to top
float3 LookRedoTo(float3 c, float top)
{
	c = max(c, 0);
	const float m = max(c.r, max(c.g, c.b));
	if (m < 1e-5)
		return 0;
	const float y = LookCurvePost(m, 1 + 0.4 * Look.w, top);
	const float3 r = c * (y / m);
	const float t = saturate((y - 0.88 * top) / (0.12 * top));
	return lerp(r, y.xxx, t * t * 0.7);
}
float3 LookRedo(float3 c)
{
	return LookRedoTo(c, 1);
}
// the scene's colour as shown: with the HDR pipeline (Look.x 2) tColor holds the light before the
// curve, so through it, for what was measured on the curved colour (the eye's adaptation, the
// crepuscular rays' bright sky)
float3 SceneCurved(float3 c)
{
	return Look.x > 1.5 ? LookRedo(c) : c;
}

float4 PS_Bright(VS_OUTPUT input) : SV_Target
{
	float3 c = tColor.SampleLevel(sLinear, input.Uv, 0).rgb;
	// (the HDR look: only the light that was over white before the curve, from 0.35 over the
	// threshold; a bright blue sky under the curve's shoulder no longer blooms)
	if (Look.x > 0) {
		// (the HDR pipeline: the scene holds the light before the curve already; the bloom
		// target is 8-bit, so the curved colour as before)
		const float3 pre = Look.x > 1.5 ? max(c, 0) : LookUndo(c);
		const float over = max(pre.r, max(pre.g, pre.b));
		const float lw = saturate((over - (Bloom.x + 0.35)) / 0.5);
		return float4((Look.x > 1.5 ? LookRedo(pre) : c) * lw, 1);
	}
	float bright = max(c.r, max(c.g, c.b));
	float w = saturate((bright - Bloom.x) / max(1 - Bloom.x, 1e-3));
	return float4(c * w, 1);
}

float4 PS_Blur(VS_OUTPUT input) : SV_Target
{
	static const float weights[5] = { 0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216 };
	float2 step = Bloom.zw * Texel.zw;
	float3 sum = tBloom.SampleLevel(sLinear, input.Uv, 0).rgb * weights[0];
	[unroll] for (int i = 1; i < 5; i++) {
		sum += tBloom.SampleLevel(sLinear, input.Uv + step * i, 0).rgb * weights[i];
		sum += tBloom.SampleLevel(sLinear, input.Uv - step * i, 0).rgb * weights[i];
	}
	return float4(sum, 1);
}

float FxaaLuma(float2 uv)
{
	return dot(tResolved.SampleLevel(sLinear, uv, 0).rgb, float3(0.299, 0.587, 0.114));
}

float4 PS_Fxaa(VS_OUTPUT input) : SV_Target
{
	float2 uv = input.Uv, px = Texel.xy;
	float3 rgbM = tResolved.SampleLevel(sLinear, uv, 0).rgb;
	float lM = dot(rgbM, float3(0.299, 0.587, 0.114));
	float lN = FxaaLuma(uv + float2(0, -px.y)), lS = FxaaLuma(uv + float2(0, px.y));
	float lW = FxaaLuma(uv + float2(-px.x, 0)), lE = FxaaLuma(uv + float2(px.x, 0));
	float lMax = max(lM, max(max(lN, lS), max(lW, lE))), lMin = min(lM, min(min(lN, lS), min(lW, lE)));
	float range = lMax - lMin;
	if (range < max(0.0312, lMax * 0.125))
		return float4(rgbM, 1);
	float lNW = FxaaLuma(uv + float2(-px.x, -px.y)), lNE = FxaaLuma(uv + float2(px.x, -px.y));
	float lSW = FxaaLuma(uv + float2(-px.x, px.y)), lSE = FxaaLuma(uv + float2(px.x, px.y));
	float edgeH = abs(-2 * lW + lNW + lSW) + 2 * abs(-2 * lM + lN + lS) + abs(-2 * lE + lNE + lSE);
	float edgeV = abs(-2 * lN + lNW + lNE) + 2 * abs(-2 * lM + lW + lE) + abs(-2 * lS + lSW + lSE);
	bool horz = edgeH >= edgeV;
	float l1 = horz ? lN : lW, l2 = horz ? lS : lE;
	float g1 = l1 - lM, g2 = l2 - lM;
	bool steepest1 = abs(g1) >= abs(g2);
	float gScaled = 0.25 * max(abs(g1), abs(g2));
	float stepLen = horz ? px.y : px.x;
	float lLocal = 0.5 * ((steepest1 ? l1 : l2) + lM);
	if (steepest1)
		stepLen = -stepLen;
	float2 cur = uv + (horz ? float2(0, stepLen * 0.5) : float2(stepLen * 0.5, 0));
	float2 off = horz ? float2(px.x, 0) : float2(0, px.y);
	float2 uv1 = cur - off, uv2 = cur + off;
	float e1 = FxaaLuma(uv1) - lLocal, e2 = FxaaLuma(uv2) - lLocal;
	bool done1 = abs(e1) >= gScaled, done2 = abs(e2) >= gScaled;
	static const float steps[10] = { 1, 1, 1, 1, 1.5, 2, 2, 2, 4, 8 };
	[loop] for (int i = 0; i < 10 && !(done1 && done2); i++) {
		if (!done1) { uv1 -= off * steps[i]; e1 = FxaaLuma(uv1) - lLocal; done1 = abs(e1) >= gScaled; }
		if (!done2) { uv2 += off * steps[i]; e2 = FxaaLuma(uv2) - lLocal; done2 = abs(e2) >= gScaled; }
	}
	float d1 = horz ? uv.x - uv1.x : uv.y - uv1.y, d2 = horz ? uv2.x - uv.x : uv2.y - uv.y;
	bool nearer1 = d1 < d2;
	float dist = min(d1, d2), edgeLength = d1 + d2;
	float pixelOffset = 0.5 - dist / edgeLength;
	bool centreSmaller = lM < lLocal;
	bool correct = ((nearer1 ? e1 : e2) < 0) != centreSmaller;
	float offset = correct ? pixelOffset : 0;
	float lAvg = (2 * (lN + lS + lW + lE) + lNW + lNE + lSW + lSE) / 12;
	float sub = saturate(abs(lAvg - lM) / range);
	sub = (-2 * sub + 3) * sub * sub;
	offset = max(offset, sub * sub * 0.75);
	float2 fuv = uv + (horz ? float2(0, offset * stepLen) : float2(offset * stepLen, 0));
	return float4(tResolved.SampleLevel(sLinear, fuv, 0).rgb, 1);
}

float3 ToYCoCg(float3 c)
{
	return float3(dot(c, float3(0.25, 0.5, 0.25)), dot(c, float3(0.5, 0, -0.5)), dot(c, float3(-0.25, 0.5, -0.25)));
}

float3 FromYCoCg(float3 c)
{
	return float3(c.x + c.y - c.z, c.x + c.z, c.x - c.y - c.z);
}

// the history pulled towards the box's centre until it is inside the box
float3 ClipToBox(float3 h, float3 lo, float3 hi)
{
	float3 centre = 0.5 * (lo + hi), extent = 0.5 * (hi - lo) + 1e-4;
	float3 v = h - centre;
	float3 a = abs(v / extent);
	float m = max(a.x, max(a.y, a.z));
	return m > 1 ? centre + v / m : h;
}

float4 PS_Taa(VS_OUTPUT input) : SV_Target
{
	int2 p = int2(input.Pos.xy), last = int2(Sizes.xy) - 1;
	float3 m1 = 0, m2 = 0, cur = 0;
	float closest = 1;
	int2 cp = p;
	[unroll] for (int y = -1; y <= 1; y++)
		[unroll] for (int x = -1; x <= 1; x++) {
			int2 q = clamp(p + int2(x, y), 0, last);
			float3 c = ToYCoCg(tResolved.Load(int3(q, 0)).rgb);
			if (x == 0 && y == 0)
				cur = c;
			m1 += c;
			m2 += c * c;
			float d = tDepth.Load(int3(q, 0)).r;
			if (d < closest) {
				closest = d;
				cp = q;
			}
		}
	if (Taa.x == 0)
		return float4(FromYCoCg(cur), 1);
	// where the nearest point around was in the previous frame
	float2 cuv = (float2(cp) + 0.5) * Texel.xy;
	float3 world = mul(float4(ViewPosAt(cuv, closest), 1), TaaInverseView).xyz;
	float4 prev = mul(float4(world, 1), TaaPrevViewProj);
	float2 puvc = float2(prev.x / prev.w * 0.5 + 0.5, 0.5 - prev.y / prev.w * 0.5);
	float2 motion = puvc - cuv;
	float2 puv = input.Uv + motion;
	if (prev.w <= 0 || any(puv != saturate(puv)))
		return float4(FromYCoCg(cur), 1);
	float3 hist = ToYCoCg(tHistory.SampleLevel(sLinear, puv, 0).rgb);
	float3 mean = m1 / 9, sigma = sqrt(max(m2 / 9 - mean * mean, 0));
	hist = ClipToBox(hist, mean - 1.25 * sigma, mean + 1.25 * sigma);
	// more of the current frame where the picture moves fast (less smearing)
	float speed = length(motion * Sizes.xy);
	float w = lerp(Taa.y, 0.35, saturate(speed / 24));
	return float4(clamp(FromYCoCg(lerp(hist, cur, w)), 0, OutWhite()), 1);
}

// The EASU and RCAS functions below (EasuLoad .. PS_Rcas) are a port of AMD FidelityFX FSR 1
// (ffx_fsr1.h) and are under its MIT licence, not the GPL:
//   Copyright (C) 2024 Advanced Micro Devices, Inc.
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

// FSR 1 EASU (ffx_fsr1.h FsrEasuF), with texel loads instead of gathers
float3 EasuLoad(int2 p)
{
	return tEasu.Load(int3(clamp(p, int2(0, 0), int2(Sizes.xy) - 1), 0)).rgb;
}

float EasuLuma(float3 c)
{
	return c.b * 0.5 + (c.r * 0.5 + c.g);
}

// the direction and length of the edge from one 5-texel cross (a above, b left, c centre, d right,
// e below), weighted by the bilinear weight w of its centre
void EasuSet(inout float2 dir, inout float len, float w, float lA, float lB, float lC, float lD, float lE)
{
	float dc = lD - lC, cb = lC - lB;
	float lenX = max(abs(dc), abs(cb));
	float dirX = lD - lB;
	dir.x += dirX * w;
	lenX = saturate(abs(dirX) / max(lenX, 1e-6));
	len += lenX * lenX * w;
	float ec = lE - lC, ca = lC - lA;
	float lenY = max(abs(ec), abs(ca));
	float dirY = lE - lA;
	dir.y += dirY * w;
	lenY = saturate(abs(dirY) / max(lenY, 1e-6));
	len += lenY * lenY * w;
}

void EasuTap(inout float3 aC, inout float aW, float2 off, float2 dir, float2 len, float lob, float clp, float3 c)
{
	float2 v;
	v.x = off.x * dir.x + off.y * dir.y;
	v.y = off.x * -dir.y + off.y * dir.x;
	v *= len;
	float d2 = min(v.x * v.x + v.y * v.y, clp);
	float wB = 2.0 / 5.0 * d2 - 1;
	float wA = lob * d2 - 1;
	wB *= wB;
	wA *= wA;
	wB = 25.0 / 16.0 * wB - (25.0 / 16.0 - 1.0);
	float w = wB * wA;
	aC += c * w;
	aW += w;
}

float4 PS_Easu(VS_OUTPUT input) : SV_Target
{
	float2 pp = floor(input.Pos.xy) * Easu.xy + Easu.zw;
	float2 fp = floor(pp);
	pp -= fp;
	int2 f = int2(fp);
	//    b c
	//  e f g h
	//  i j k l
	//    n o
	float3 bC = EasuLoad(f + int2(0, -1)), cC = EasuLoad(f + int2(1, -1));
	float3 eC = EasuLoad(f + int2(-1, 0)), fC = EasuLoad(f), gC = EasuLoad(f + int2(1, 0)), hC = EasuLoad(f + int2(2, 0));
	float3 iC = EasuLoad(f + int2(-1, 1)), jC = EasuLoad(f + int2(0, 1)), kC = EasuLoad(f + int2(1, 1)), lC = EasuLoad(f + int2(2, 1));
	float3 nC = EasuLoad(f + int2(0, 2)), oC = EasuLoad(f + int2(1, 2));
	float bL = EasuLuma(bC), cL = EasuLuma(cC), eL = EasuLuma(eC), fL = EasuLuma(fC), gL = EasuLuma(gC), hL = EasuLuma(hC);
	float iL = EasuLuma(iC), jL = EasuLuma(jC), kL = EasuLuma(kC), lL = EasuLuma(lC), nL = EasuLuma(nC), oL = EasuLuma(oC);
	float2 dir = 0;
	float len = 0;
	EasuSet(dir, len, (1 - pp.x) * (1 - pp.y), bL, eL, fL, gL, jL);
	EasuSet(dir, len, pp.x * (1 - pp.y), cL, fL, gL, hL, kL);
	EasuSet(dir, len, (1 - pp.x) * pp.y, fL, iL, jL, kL, nL);
	EasuSet(dir, len, pp.x * pp.y, gL, jL, kL, lL, oL);
	float2 dir2 = dir * dir;
	float dirR = dir2.x + dir2.y;
	bool zro = dirR < 1.0 / 32768.0;
	dirR = zro ? 1 : rsqrt(max(dirR, 1e-20));
	dir.x = zro ? 1 : dir.x;
	dir *= dirR;
	len = len * 0.5;
	len *= len;
	float stretch = (dir.x * dir.x + dir.y * dir.y) / max(abs(dir.x), abs(dir.y));
	float2 len2 = float2(1 + (stretch - 1) * len, 1 - 0.5 * len);
	float lob = 0.5 + ((1.0 / 4.0 - 0.04) - 0.5) * len;
	float clp = 1.0 / lob;
	float3 min4 = min(min(fC, gC), min(jC, kC)), max4 = max(max(fC, gC), max(jC, kC));
	float3 aC = 0;
	float aW = 0;
	EasuTap(aC, aW, float2(0, -1) - pp, dir, len2, lob, clp, bC);
	EasuTap(aC, aW, float2(1, -1) - pp, dir, len2, lob, clp, cC);
	EasuTap(aC, aW, float2(-1, 1) - pp, dir, len2, lob, clp, iC);
	EasuTap(aC, aW, float2(0, 1) - pp, dir, len2, lob, clp, jC);
	EasuTap(aC, aW, float2(0, 0) - pp, dir, len2, lob, clp, fC);
	EasuTap(aC, aW, float2(-1, 0) - pp, dir, len2, lob, clp, eC);
	EasuTap(aC, aW, float2(1, 1) - pp, dir, len2, lob, clp, kC);
	EasuTap(aC, aW, float2(2, 1) - pp, dir, len2, lob, clp, lC);
	EasuTap(aC, aW, float2(2, 0) - pp, dir, len2, lob, clp, hC);
	EasuTap(aC, aW, float2(1, 0) - pp, dir, len2, lob, clp, gC);
	EasuTap(aC, aW, float2(1, 2) - pp, dir, len2, lob, clp, oC);
	EasuTap(aC, aW, float2(0, 2) - pp, dir, len2, lob, clp, nC);
	return float4(min(max4, max(min4, aC / aW)), 1);
}

// FSR 1 RCAS (ffx_fsr1.h FsrRcasF), with its noise removal
float3 RcasLoad(int2 p)
{
	return tSharpen.Load(int3(clamp(p, int2(0, 0), int2(Rcas.yz) - 1), 0)).rgb;
}

float4 PS_Rcas(VS_OUTPUT input) : SV_Target
{
	int2 p = int2(input.Pos.xy);
	//   b
	// d e f
	//   h
	float3 b = RcasLoad(p + int2(0, -1)), d = RcasLoad(p + int2(-1, 0)), e = RcasLoad(p);
	float3 f = RcasLoad(p + int2(1, 0)), h = RcasLoad(p + int2(0, 1));
	float bL = EasuLuma(b), dL = EasuLuma(d), eL = EasuLuma(e), fL = EasuLuma(f), hL = EasuLuma(h);
	float nz = 0.25 * (bL + dL + fL + hL) - eL;
	float range = max(max(max(bL, dL), max(eL, fL)), hL) - min(min(min(bL, dL), min(eL, fL)), hL);
	nz = saturate(abs(nz) / max(range, 1e-5));
	nz = -0.5 * nz + 1.0;
	float3 mn4 = min(min(b, d), min(f, h)), mx4 = max(max(b, d), max(f, h));
	float3 hitMin = mn4 / max(4.0 * mx4, 1e-5);
	float3 hitMax = (1.0 - mx4) / min(4.0 * mn4 - 4.0, -1e-5);
	float3 lobeRGB = max(-hitMin, hitMax);
	float lobe = max(-(0.25 - 1.0 / 16.0), min(max(lobeRGB.r, max(lobeRGB.g, lobeRGB.b)), 0)) * Rcas.x;
	lobe *= nz;
	float3 c = (lobe * (b + d + f + h) + e) / (4.0 * lobe + 1.0);
	if (Tune3.x > 0.5)
		c = FinishPicture(c, input.Uv, input.Pos.xy);
	return float4(saturate(c), 1);
}

// the scene at a point (its ray-traced shadows are in its shading: the depth pre-pass)
float3 SceneLit(float2 uv)
{
	return tColor.SampleLevel(sLinear, uv, 0).rgb;
}

)---" WKB_FOG_AMOUNT_HLSL R"---(
// the fog of war's darkening at a point: what none of the player's units sees is darker (1 on
// the sky and with the fog off)
float FogDarkening(float2 uv)
{
	if (Fog.w <= 0)
		return 1;
	float d = tDepth.SampleLevel(sPoint, uv, 0).r;
	if (d >= 0.99999)
		return 1;
	float z = Proj.w / (d - Proj.z);
	float2 ndc = float2(uv.x * 2 - 1, 1 - uv.y * 2);
	float4 p = float4(ndc.x * z / Proj.x, ndc.y * z / Proj.y, z, 1);
	float2 fuv = float2(dot(p, FogX), dot(p, FogZ)) * Fog.xy;
	float dark = lerp(Fog.z, 1, tFog.SampleLevel(sLinear, fuv, 0).r);
	// none where the map-edge fog hides the ground: there it is the haze, as the sky over it
	// (the land and water past the edge stood darker than the sky, a grey slab, a hard line)
	float2 outside = max(-fuv, fuv - 1) / Fog.xy;
	float edge = saturate((max(outside.x, outside.y) - Taa.z) / max(Taa.w - Taa.z, 1e-3));
	// Nor where the weather's fog, rain or snow hides it: the darkening is the land's, not the
	// air's before it (far unseen hills stood out dark against the fog's sky). By the scene's own
	// fog there; in clear weather (FogCamera.w 0) as it was.
	if (FogCamera.w > 0) {
		float3 world = mul(p, TaaInverseView).xyz;
		dark = lerp(dark, 1, saturate(FogCamera.w * FogAmount(world, distance(world, FogCamera.xyz))));
	}
	// (beyond the map, with Extend map, the texture reaches on over its land, the sight circles
	// over the border, the rest unseen: clamped, the map's own border tiles had stretched out to
	// the horizon in bands, the play test of 2026-11-11)
	return lerp(dark, 1, edge);
}

// A rainbow (RenderSettings::rainbows): the sunlight bent back by the raindrops in a ring round
// the point opposite the sun, the primary bow red outside at 42 degrees to violet at 40.6, the
// secondary fainter with its colours the other way round at 50.4 to 53.4, the sky between them a
// little darker (Alexander's band) and inside the primary a little lighter. Over the sky and the
// land at least some way off (the rain is out there), brighter in some stretches of the arc than
// others, as the rain is patchy. Added light.
float3 RainbowAt(float2 uv, float d)
{
	float3 cam = TaaInverseView[3].xyz;
	float3 wp = mul(float4(ViewPosAt(uv, min(d, 0.9999)), 1), TaaInverseView).xyz;
	float3 dir = normalize(wp - cam);
	float far = d >= 1 ? 1 : smoothstep(60, 400, distance(wp, cam));
	float3 anti = normalize(Rainbow.xyz);
	float th = degrees(acos(clamp(dot(dir, anti), -1, 1)));
	// stretches of the arc: by the angle round the point opposite the sun
	float3 bx = normalize(cross(anti, float3(0, 1, 0)) + float3(1e-4, 0, 0)), by = cross(bx, anti);
	float phi = atan2(dot(dir, bx), dot(dir, by));
	float patchy = 0.55 + 0.45 * sin(phi * 2.3 + 1.1) * sin(phi * 0.9 + 0.4);
	float3 add = 0;
	float t = (th - 40.6) / 1.8;
	float w = smoothstep(-0.35, 0.2, t) * smoothstep(1.35, 0.8, t);
	float h = (1 - saturate(t)) * 0.78; // red (0) outside to violet (0.78) inside
	float3 col = saturate(abs(frac(h + float3(1.0, 2.0 / 3.0, 1.0 / 3.0)) * 6 - 3) - 1);
	add += col * w * 0.16;
	float t2 = (th - 50.4) / 3.0;
	float w2 = smoothstep(-0.3, 0.2, t2) * smoothstep(1.3, 0.8, t2);
	float h2 = saturate(t2) * 0.78; // the other way round
	add += saturate(abs(frac(h2 + float3(1.0, 2.0 / 3.0, 1.0 / 3.0)) * 6 - 3) - 1) * w2 * 0.05;
	add += (1 - smoothstep(25, 40.6, th)) * float3(0.03, 0.03, 0.03); // inside the bow
	return add * Rainbow.w * far * patchy;
}

// The HDR look's composite part (RenderSettings::hdrLook; the shoulder is in the scene's own
// shaders, LookColour): vibrance, the weak colours raised more than the strong ones (the
// saturation by max - min), and a gentle filmic contrast on the brightness alone, an S about the
// middle that leaves black and white where they are (Look.z: its strength, by day only), the
// colour scaled with it so the hue stays. (wkbai's own, no outside code.)
float3 LookPost(float3 c)
{
	c = max(c, 0);
	const float hi = max(c.r, max(c.g, c.b)), lo = min(c.r, min(c.g, c.b));
	const float lum = dot(c, float3(0.2126, 0.7152, 0.0722));
	const float sat = hi > 1e-4 ? (hi - lo) / hi : 0;
	const float boost = Look.y * (1 - sat) * (1 - sat);
	return max(lum + (c - lum) * (1 + boost), 0);
}

// The picture's tuning on the shown colour (RenderSettings::lookShadows, lookMidtones,
// lookHighlights): the midtones' gamma, the highlights' gain, the shadows' lift (the darks only,
// fading out by the middle), on the colour over the output's white (the HDR10 output's highlights
// above the paper white scaled with it); then the finish (FinishPicture) when the composite is
// the last pass that matters. All of them nothing at their defaults. (wkbai's own, no outside code.)
float3 TunePicture(float3 c, float2 uv, float2 pos)
{
	const float top = OutWhite();
	float3 x = max(c, 0) / top;
	if (Tune2.x != 1)
		x = pow(x, Tune2.x);
	x *= Tune2.y;
	if (Tune.w != 0) {
		const float3 dark = saturate(1 - x * 2);
		x += Tune.w * dark * dark;
	}
	c = max(x, 0) * top;
	return Tune3.x > 0.5 ? c : FinishPicture(c, uv, pos);
}

// The eye's adaptation (RenderSettings::eyeAdaptation): the scene's brightness on a grid of
// 64 x 36 (4 taps in each cell) over the whole frame, every cell alike: r the mean log of the
// luma, g the share of taps near white (the brightest channel over 0.92), so the exposure can
// hold back where much of the picture would clip; read back on the CPU a few frames later
// (DiligentPostProcess::sceneLuminance). (Weighted towards the middle of the screen, a low view
// with a dark forest or the grass in the middle raised the exposure and blew out the cloudy sky
// above it: the user's play test 18, item L2, 2026-12-15.)
float2 PS_Lum(VS_OUTPUT input) : SV_Target
{
	const float2 o = float2(0.25 / 64, 0.25 / 36);
	float s = 0, hot = 0;
	[unroll] for (int i = 0; i < 4; i++) {
		const float2 uv = input.Uv + float2((i & 1) ? o.x : -o.x, (i & 2) ? o.y : -o.y);
		const float3 c = SceneCurved(tColor.SampleLevel(sLinear, uv, 0).rgb);
		s += log(max(dot(c, float3(0.299, 0.587, 0.114)), 0.02));
		hot += max(c.r, max(c.g, c.b)) > 0.92 ? 1 : 0;
	}
	return float2(s * 0.25, hot * 0.25);
}

float4 PS_Composite(VS_OUTPUT input) : SV_Target
{
	float fogged = -1; // the fog of war's darkening, when a blur has already averaged it
	float3 c = tColor.SampleLevel(sPoint, input.Uv, 0).rgb;
	// a heatwave's shimmer (RenderSettings::heatShimmer): the image wavering a little, slowly
	// swirling and rising, more the farther off (none close by, where the air is short)
	if (Heat.x > 0) {
		float d0 = tDepth.SampleLevel(sPoint, input.Uv, 0).r;
		float dist = d0 >= 1 ? 2000 : length(ViewPosAt(input.Uv, d0));
		float far = smoothstep(25, 300, dist) * (d0 >= 1 ? 0.35 : 1);
		float tm = Heat.y;
		float2 p = input.Uv * float2(Sizes.x / Sizes.y, 1) * 70;
		float2 o = float2(sin(p.y * 1.3 + tm * 3.1 + sin(p.x * 0.7 - tm * 1.3) * 2.0),
			cos(p.x * 1.1 - tm * 2.6 + sin(p.y * 0.9 + tm * 1.7) * 2.0));
		c = tColor.SampleLevel(sLinear, input.Uv + o * Heat.x * 0.0008 * far, 0).rgb;
	}
	// camera motion blur (RenderSettings::motionBlur): the scene averaged along the way the
	// point moved on the screen since the last frame (from the depth and the last frame's
	// camera), over the shutter's share of it; none where it hardly moved, nor at a cut (a jump
	// across the map)
	if (Blur.x > 0) {
		float d = tDepth.SampleLevel(sPoint, input.Uv, 0).r;
		float3 world = mul(float4(ViewPosAt(input.Uv, d), 1), TaaInverseView).xyz;
		float4 prev = mul(float4(world, 1), TaaPrevViewProj);
		if (prev.w > 0) {
			float2 puv = float2(prev.x / prev.w * 0.5 + 0.5, 0.5 - prev.y / prev.w * 0.5);
			float2 v = (input.Uv - puv) * Blur.x;
			float px = length(v * Sizes.xy);
			if (px > 0.5 && px < Blur.z) {
				v *= min(1, Blur.y / px);
				float jitter = frac(52.9829189 * frac(dot(input.Pos.xy, float2(0.06711056, 0.00583715))));
				float3 sum = 0;
				[unroll] for (int i = 0; i < 8; i++)
					sum += SceneLit(input.Uv + v * ((i + jitter) / 8 - 0.5));
				c = sum / 8;
			}
		}
	}
	// tilt-shift (RenderSettings::tiltShift): a sharp band across the screen a little below its
	// middle, the scene ever more blurred above and below it (a disc, 16 taps in a spiral),
	// so the map looks like a model; Blur.w is the largest radius in pixels
	if (Blur.w > 0) {
		float off = abs(input.Uv.y - 0.55) * 2;
		float r = Blur.w * smoothstep(0.12, 0.95, off);
		if (r > 0.5) {
			float turn = 6.2831853 * frac(52.9829189 * frac(dot(input.Pos.xy, float2(0.06711056, 0.00583715))));
			float3 sum = 0;
			float fogSum = 0;
			[unroll] for (int i = 0; i < 16; i++) {
				float a = i * 2.3999632 + turn;
				float2 o = float2(cos(a), sin(a)) * sqrt((i + 0.5) / 16) * r;
				sum += SceneLit(input.Uv + o * Texel.xy);
				// (the fog of war blurred with it: darkened at each pixel by its own depth it
				// drew the unseen mountains' outlines sharp against the sky again)
				fogSum += FogDarkening(input.Uv + o * Texel.xy);
			}
			c = sum / 16;
			fogged = fogSum / 16;
		}
	}
	float2 h = Texel.zw;
	float ao = (tAo.SampleLevel(sLinear, input.Uv + float2(-h.x, -h.y), 0).r + tAo.SampleLevel(sLinear, input.Uv + float2(h.x, -h.y), 0).r
		+ tAo.SampleLevel(sLinear, input.Uv + float2(-h.x, h.y), 0).r + tAo.SampleLevel(sLinear, input.Uv + float2(h.x, h.y), 0).r) * 0.25;
	c *= lerp(1, ao, Ao.y);
	// (the HDR look: the added light to the light before the curve, the sum through it again)
	if (Look.x > 0 && Look.x < 1.5)
		c = LookUndo(c);
	c += tBloom.SampleLevel(sLinear, input.Uv, 0).rgb * Bloom.y;
	c += tShafts.SampleLevel(sLinear, input.Uv, 0).rgb;
	if (Rainbow.w > 0)
		c += RainbowAt(input.Uv, tDepth.SampleLevel(sPoint, input.Uv, 0).r);
	// the white balance (RenderSettings::lookTemperature, lookTint): on the light, before the curve
	c *= Tune.rgb;
	if (Look.x > 0)
		c = LookRedoTo(c, OutWhite());
	// fog of war: what none of the player's units sees is darker (not on the sky)
	// (nor on a lightning bolt before unseen ground: it was grey below the horizon. During a flash
	// what is near white keeps its light)
	const float glare = Heat.z * smoothstep(0.75, 1, max(c.r, max(c.g, c.b)));
	c *= lerp(fogged >= 0 ? fogged : FogDarkening(input.Uv), 1, glare);
	if (Look.x > 0)
		c = LookPost(c);
	c = TunePicture(c, input.Uv, input.Pos.xy);
	// a dither of the 8-bit output (triangular, +-1 level): the darkening and the added light
	// above would band the sky's and the haze's smooth gradients
	// (interleaved gradient noise, twice)
	float n1 = frac(52.9829189 * frac(dot(input.Pos.xy, float2(0.06711056, 0.00583715))));
	float n2 = frac(52.9829189 * frac(dot(input.Pos.xy + float2(47.3, 19.1), float2(0.00583715, 0.06711056))));
	c += (n1 + n2 - 1) / 255;
	return float4(clamp(c, 0, OutWhite()), 1);
}

// The light shafts (RenderSettings::dynamicClouds 2 and up): the sunlight scattered towards the
// camera along its ray through the air (up to 600 units, 16 jittered steps), as much as the
// clouds let through at each step, mostly when looking towards the sun (Henyey-Greenstein,
// g = 0.6): bright beams between the clouds' shadows. Only under a broken sky (none under a clear
// one, where they were a plain haze, nor under an overcast's even shade). (At 0.18 of the light
// over 0.0018 per unit they were too faint to see, the play test of 2026-11-08.)
// Alpha: the clouds' sunlight left on the surface (CloudShadow, 1 on the sky), for the ray-traced
// shadows (the composite): under a cloud's shadow there is no sun left to cast them.
float4 PS_Shafts(VS_OUTPUT input) : SV_Target
{
	float d = tDepth.SampleLevel(sPoint, input.Uv, 0).r;
	float3 cam = TaaInverseView[3].xyz;
	float3 wp = mul(float4(ViewPosAt(input.Uv, min(d, 0.9999)), 1), TaaInverseView).xyz;
	float surfaceLit = d >= 0.99999 ? 1 : CloudShadow(wp);
	if (CloudSun.w < 2)
		return float4(0, 0, 0, surfaceLit);
	float3 dir = wp - cam;
	float dist = length(dir);
	dir /= max(dist, 1e-3);
	dist = d >= 0.99999 ? 600 : min(dist, 600);
	const int N = 16;
	float jitter = frac(52.9829189 * frac(dot(input.Pos.xy, float2(0.06711056, 0.00583715))));
	// the sky broken or not where each step's sunlight comes through (CloudShadow leaves the
	// clouds' fields there in cShape): along a weather front the cover crosses the broken
	// range between both weathers, the beams' best moment (rain coming in or clearing), also
	// with the camera still under the closed deck (judged at the camera, it showed none)
	float ds = dist / N, lit = 0, litBroken = 0;
	[loop] for (int i = 0; i < N; i++) {
		float s = CloudShadow(cam + dir * ((i + jitter) * ds));
		lit += s;
		litBroken += s * smoothstep(0.08, 0.35, cShape.x) * (1 - smoothstep(0.8, 0.97, cShape.x));
	}
	lit /= N;
	litBroken /= N;
	float mu = dot(dir, normalize(CloudSun.xyz));
	// (g 0.45: beams across the view, not a glare round the sun; over the sky a third, which
	// is bright already)
	const float g = 0.45;
	float phase = (1 - g * g) / pow(1 + g * g - 2 * g * mu, 1.5) * 0.25 + 0.05;
	// (the far ground fading into the sky's share: past the map's edge the hills stood whiter
	// than the sky behind them)
	float air = (1 - exp(-dist * 0.0035)) * (d >= 0.99999 ? 0.35 : lerp(1, 0.35, saturate((dist - 200) / 350)));
	// (the light above the horizon only: none from a sun set or behind the hills)
	float up = smoothstep(-0.02, 0.06, CloudSun.y);
	float3 shafts = CloudSunColour.rgb * (lit * litBroken * phase * air * 0.55 * up * CloudScale.z);
	// Crepuscular rays (a screen-space radial blur, after GPU Gems 3's volumetric light
	// scattering): the bright sky in the gaps between the clouds smeared towards each pixel from
	// the sun's place on the screen, decaying with the distance: beams fanning out of the gaps
	// over the darker air and land, as the photographs (the march above gives the haze, not
	// separate beams). Under a broken sky only (none under a clear one: the sun's halo alone),
	// as strong as the humid air makes the shafts (CloudScale.z), the sun's or the moon's.
	float3 sunV = mul((float3x3)TaaInverseView, normalize(CloudSun.xyz));
	if (sunV.z > 0.05 && up > 0) {
		float2 sunUv = sunV.xy / sunV.z * float2(Proj.x, Proj.y) * float2(0.5, -0.5) + 0.5;
		// (the sun up to about a screen beyond the edge still throws them in)
		float onScreen = saturate(1.6 - 1.1 * length(sunUv - 0.5));
		float3 towardsSun = normalize(float3(CloudSun.x, 0, CloudSun.z));
		CloudAt(cam.xz + towardsSun.xz * 400);
		float broken = smoothstep(0.12, 0.4, cShape.x) * (1 - smoothstep(0.82, 0.97, cShape.x));
		if (onScreen * broken > 0) {
			const int R = 32;
			float2 stepUv = (sunUv - input.Uv) * (0.85 / R);
			float2 uv = input.Uv + stepUv * jitter;
			float illum = 1, acc = 0;
			[loop] for (int i = 0; i < R; i++) {
				uv += stepUv;
				if (all(uv > 0) && all(uv < 1) && tDepth.SampleLevel(sPoint, uv, 0).r >= 0.99999) {
					// the light sources: only the brightest sky, close to the sun (all of the lit
					// cloud deck washed the view white instead of drawing beams)
					float l = dot(SceneCurved(tColor.SampleLevel(sLinear, uv, 0).rgb), float3(0.3, 0.59, 0.11));
					float near = exp(-2.2 * length((uv - sunUv) * float2(Sizes.x / Sizes.y, 1)));
					acc += saturate((l - 0.78) * 4.5) * near * illum;
				}
				illum *= 0.965;
			}
			float rays = acc / R * onScreen * broken;
			// (the same over the sky and the land: less over the sky outlined the far hills white)
			shafts += CloudSunColour.rgb * rays * 1.6 * up * CloudScale.z;
		}
	}
	return float4(shafts, surfaceLit);
}

// FSR 3's motion vectors (UV, the last frame's position minus the current): a moving object's,
// else the camera's, through the depth. The pixel's point is where the unjittered projection
// puts it (the jitter taken off), so a still view has none.
float2 PS_Motion(VS_OUTPUT input) : SV_Target
{
	int2 p = int2(input.Pos.xy);
	float2 object = tObjectMotion.Load(int3(p, 0)).xy;
	if (object.x < Motion.z * 0.5)
		return object;
	float2 uv = input.Uv - Motion.xy;
	float3 world = mul(float4(ViewPosAt(uv, tDepth.Load(int3(p, 0)).r), 1), TaaInverseView).xyz;
	float4 prev = mul(float4(world, 1), TaaPrevViewProj);
	if (prev.w <= 1e-4)
		return float2(0, 0);
	return float2(prev.x / prev.w * 0.5 + 0.5, 0.5 - prev.y / prev.w * 0.5) - uv;
}

float4 PS_Copy(VS_OUTPUT input) : SV_Target
{
	float3 c = tCopy.Load(int3(input.Pos.xy, 0)).rgb;
	if (Tune3.x > 0.5)
		c = FinishPicture(c, input.Uv, input.Pos.xy);
	return float4(clamp(c, 0, OutWhite()), 1);
}

// FSR 3's reactive mask (after the SDK's generated one: the tone-mapped colours' largest
// channel changed by the threshold or more; the opaque scene is the same in every copy)
static const float REACTIVE_THRESHOLD = 0.04, REACTIVE_WATER = 0.6, REACTIVE_TRANSPARENT = 0.9;

float ReactiveChange(float3 a, float3 b)
{
	float3 d = abs(a / (max(a.r, max(a.g, a.b)) + 1) - b / (max(b.r, max(b.g, b.b)) + 1));
	return max(d.r, max(d.g, d.b));
}

float PS_Reactive(VS_OUTPUT input) : SV_Target
{
	int3 p = int3(input.Pos.xy, 0);
	float3 opaque = tOpaque.Load(p).rgb, water = tWater.Load(p).rgb, final = tColor.Load(p).rgb;
	if (ReactiveChange(water, final) >= REACTIVE_THRESHOLD)
		return REACTIVE_TRANSPARENT;
	return ReactiveChange(opaque, water) >= REACTIVE_THRESHOLD ? REACTIVE_WATER : 0;
}
)---";

namespace {
	struct Pass {
		RefCntAutoPtr<IPipelineResourceSignature> signature;
		RefCntAutoPtr<IPipelineState> pipeline;
		RefCntAutoPtr<IShaderResourceBinding> srb;
		std::vector<std::string> textures;
		std::string name; // the pixel shader's, for the per-pass timings
	};
}

struct DiligentPostProcess::Impl {
	IRenderDevice* device;
	TEXTURE_FORMAT colorFormat, depthFormat;
	TEXTURE_FORMAT sceneFormat; // (the scene's targets: colorFormat, or RGBA16F with the HDR pipeline)
	uint32_t width = 0, height = 0;             // the scene's
	uint32_t outputWidth = 0, outputHeight = 0; // the back buffer's
	RefCntAutoPtr<ITexture> color, depth, ao, bloomA, bloomB, resolved;
	// FXAA's result when FSR scales it up; TAA's history (the frame written and the one before
	// swap); FSR's upscaled image, before RCAS
	RefCntAutoPtr<ITexture> aaOut, history[2], upscaled;
	int historyCurrent = 0;
	bool historyValid = false;
	Matrix prevViewProj;
	bool prevValid = false; // prevViewProj is a frame's (motion blur)
	// FSR 3: the moving objects' motion vectors and all of them, the scene before its
	// transparent parts and the reactive mask from it; whether this frame uses FSR 3, has the
	// opaque copy, and whether the last frame used it (else its history is reset)
	RefCntAutoPtr<ITexture> objectMotion, motion, opaque, afterWater, reactive;
	std::unique_ptr<DiligentFsr3> fsr3;
	std::future<std::unique_ptr<DiligentFsr3>> fsr3Pending;
	ITexture* copySource = nullptr;
	bool fsr3Frame = false, opaqueCopied = false, waterCopied = false, fsr3LastFrame = false;
	// fog of war: the tiles' texture, its size, and the version of the data in it
	RefCntAutoPtr<ITexture> fog;
	uint32_t fogWidth = 0, fogHeight = 0, fogVersion = ~0u;
	RefCntAutoPtr<IBuffer> buffer;
	RefCntAutoPtr<IShader> vs;
	Pass aoPass, brightPass, blurPass[2], compositePass, fxaaPass, shaftsPass;
	RefCntAutoPtr<ITexture> shafts;
	// the depth pre-pass's lighting depth (the opaque scene and the water's surfaces) and the
	// ambient occlusion from it
	RefCntAutoPtr<ITexture> lightDepth;
	Pass aoLightPass;
	// the surface depth (snapshotSurfaceDepth); the contact shadows' mask, its pass and the
	// ray-traced mask its binding has
	RefCntAutoPtr<ITexture> surfaceDepth, contact;
	Pass contactPass;
	ITextureView* contactRt = nullptr;
	RefCntAutoPtr<ITexture> noRtShadow; // 1 x 1 white
	IBuffer* shaftsBuffer = nullptr; // what shaftsPass's binding has
	ITextureView* shaftsNoise = nullptr;
	// TAA into history[i]; EASU from aaOut, history[0], history[1], resolved; RCAS from
	// upscaled, history[0], history[1]
	Pass taaPass[2], easuPass[4], rcasPass[3];
	// FSR 3: the motion vectors; the reactive mask after copyOpaque, with copyAfterWater [1] or
	// without [0]; the result into the back buffer
	Pass motionPass, reactivePass[2], copyPass;
	// the eye's adaptation: the scene's log luma on a 64 x 36 grid (PS_Lum), copied into one of
	// three staging textures each frame and read once its fence says the copy is done
	Pass lumPass;
	RefCntAutoPtr<ITexture> lum, lumStaging[3];
	RefCntAutoPtr<IFence> lumFence;
	Uint64 lumSignalled = 0, lumAt[3] = {};
	int lumNext = 0;
	float lumMean = 0.0f, lumHot = 0.0f;
	bool lumFresh = false;

	RefCntAutoPtr<IShader> shader(SHADER_TYPE type, const char* entry)
	{
		ShaderCreateInfo sci;
		sci.SourceLanguage = SHADER_SOURCE_LANGUAGE_HLSL;
		static const std::string source = std::string(g_cloudShaderCode) + postShaderCode;
		sci.Source = source.c_str();
		sci.SourceLength = source.size();
		sci.EntryPoint = entry;
		sci.Desc.ShaderType = type;
		sci.Desc.Name = entry;
		RefCntAutoPtr<IShader> s;
		LoadingCompilingShader(entry); // (the loading screen)
		ShaderCache::CreateShader(device, sci, &s);
		if (!s)
			ferr("Diligent: failed to compile post-processing shader %s", entry);
		return s;
	}

	// one pass: its own signature with only its textures (a target never bound as a texture at
	// the same time), drawing into a target of the format
	void makePass(Pass& pass, const char* entry, std::vector<std::string> textures, TEXTURE_FORMAT target)
	{
		pass.textures = std::move(textures);
		pass.name = strncmp(entry, "PS_", 3) == 0 ? entry + 3 : entry;
		std::vector<PipelineResourceDesc> resources = { { SHADER_TYPE_PIXEL, "PostBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC } };
		for (const std::string& t : pass.textures)
			resources.push_back({ SHADER_TYPE_PIXEL, t.c_str(), 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE });
		const bool clouds = std::find(pass.textures.begin(), pass.textures.end(), "cloudNoise") != pass.textures.end();
		if (clouds)
			resources.push_back({ SHADER_TYPE_PIXEL, "CloudBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE });
		SamplerDesc linear;
		linear.AddressU = linear.AddressV = linear.AddressW = TEXTURE_ADDRESS_CLAMP;
		SamplerDesc point = linear;
		point.MinFilter = point.MagFilter = point.MipFilter = FILTER_TYPE_POINT;
		SamplerDesc wrap;
		wrap.AddressU = wrap.AddressV = wrap.AddressW = TEXTURE_ADDRESS_WRAP;
		const ImmutableSamplerDesc samplers[] = { { SHADER_TYPE_PIXEL, "sLinear", linear }, { SHADER_TYPE_PIXEL, "sPoint", point },
			{ SHADER_TYPE_PIXEL, "cloudNoiseSampler", wrap }, { SHADER_TYPE_PIXEL, "skyOccSampler", linear } };
		PipelineResourceSignatureDesc sigDesc;
		sigDesc.Name = entry;
		sigDesc.Resources = resources.data();
		sigDesc.NumResources = (Uint32)resources.size();
		sigDesc.ImmutableSamplers = samplers;
		sigDesc.NumImmutableSamplers = (Uint32)std::size(samplers);
		device->CreatePipelineResourceSignature(sigDesc, &pass.signature);
		if (!pass.signature)
			ferr("Diligent: could not create the %s signature.", entry);
		pass.signature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "PostBuffer")->Set(buffer);

		RefCntAutoPtr<IShader> ps = shader(SHADER_TYPE_PIXEL, entry);
		GraphicsPipelineStateCreateInfo ci;
		ci.PSODesc.Name = entry;
		ci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
		auto& gp = ci.GraphicsPipeline;
		gp.NumRenderTargets = 1;
		gp.RTVFormats[0] = target;
		gp.DSVFormat = TEX_FORMAT_UNKNOWN;
		gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
		gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
		gp.DepthStencilDesc.DepthEnable = False;
		gp.DepthStencilDesc.DepthWriteEnable = False;
		ci.pVS = vs;
		ci.pPS = ps;
		IPipelineResourceSignature* signatures[] = { pass.signature };
		ci.ppResourceSignatures = signatures;
		ci.ResourceSignaturesCount = 1;
		ShaderCache::CreateGraphicsPipeline(device, ci, &pass.pipeline);
		if (!pass.pipeline)
			ferr("Diligent: could not create the %s pipeline.", entry);
	}

	void bind(Pass& pass, std::vector<ITexture*> textures)
	{
		pass.srb.Release();
		pass.signature->CreateShaderResourceBinding(&pass.srb, true);
		for (size_t i = 0; i < textures.size(); i++)
			pass.srb->GetVariableByName(SHADER_TYPE_PIXEL, pass.textures[i].c_str())->Set(textures[i]->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	}

	RefCntAutoPtr<ITexture> target(const char* name, uint32_t w, uint32_t h, TEXTURE_FORMAT format, BIND_FLAGS bind)
	{
		TextureDesc desc;
		desc.Name = name;
		desc.Type = RESOURCE_DIM_TEX_2D;
		desc.Width = std::max(1u, w);
		desc.Height = std::max(1u, h);
		desc.Format = format;
		desc.BindFlags = bind | BIND_SHADER_RESOURCE;
		RefCntAutoPtr<ITexture> t;
		device->CreateTexture(desc, nullptr, &t);
		if (!t)
			ferr("Diligent: could not create the %s target.", name);
		return t;
	}

	// the fog of war's texture: one byte per tile (1x1 white when there is none)
	void makeFog(uint32_t w, uint32_t h, const uint8_t* data)
	{
		TextureDesc desc;
		desc.Name = "Fog of war";
		desc.Type = RESOURCE_DIM_TEX_2D;
		desc.Width = std::max(1u, w);
		desc.Height = std::max(1u, h);
		desc.Format = TEX_FORMAT_R8_UNORM;
		desc.BindFlags = BIND_SHADER_RESOURCE;
		desc.Usage = USAGE_DEFAULT;
		const uint8_t white = 255;
		TextureSubResData sub;
		sub.pData = data ? data : &white;
		sub.Stride = desc.Width;
		TextureData init{ &sub, 1 };
		fog.Release();
		device->CreateTexture(desc, &init, &fog);
		if (!fog)
			ferr("Diligent: could not create the fog of war texture.");
		fogWidth = w;
		fogHeight = h;
	}

	void bindComposite()
	{
		if (!fog)
			makeFog(0, 0, nullptr);
		bind(compositePass, { color, ao, bloomA, depth, fog, shafts });
	}

	void run(IDeviceContext* ctx, Pass& pass, ITexture* into)
	{
		runInto(ctx, pass, into->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET));
	}

	void runInto(IDeviceContext* ctx, Pass& pass, ITextureView* rtv)
	{
		PROFILE_SCOPE(pass.name.c_str());
		ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->SetViewports(1, nullptr, 0, 0);
		ctx->SetPipelineState(pass.pipeline);
		ctx->CommitShaderResources(pass.srb, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->Draw(DrawAttribs{ 3, DRAW_FLAG_VERIFY_ALL });
	}
};

DiligentPostProcess::DiligentPostProcess(IRenderDevice* device, TEXTURE_FORMAT colorFormat, TEXTURE_FORMAT depthFormat, TEXTURE_FORMAT sceneFormat)
{
	_impl = new Impl;
	_impl->device = device;
	_impl->colorFormat = colorFormat;
	_impl->sceneFormat = sceneFormat != TEX_FORMAT_UNKNOWN ? sceneFormat : colorFormat;
	_impl->depthFormat = depthFormat;
	BufferDesc cb;
	cb.Name = "Post-processing";
	cb.Size = 512; // (PostBuffer: 128 floats)
	cb.BindFlags = BIND_UNIFORM_BUFFER;
	cb.Usage = USAGE_DYNAMIC;
	cb.CPUAccessFlags = CPU_ACCESS_WRITE;
	device->CreateBuffer(cb, nullptr, &_impl->buffer);
	_impl->vs = _impl->shader(SHADER_TYPE_VERTEX, "VS");
	_impl->makePass(_impl->aoPass, "PS_Ao", { "tDepth" }, TEX_FORMAT_R8_UNORM);
	_impl->makePass(_impl->aoLightPass, "PS_Ao", { "tDepth" }, TEX_FORMAT_R8_UNORM);
	_impl->makePass(_impl->contactPass, "PS_Contact", { "tDepth", "tRtShadow" }, TEX_FORMAT_R8_UNORM);
	_impl->makePass(_impl->brightPass, "PS_Bright", { "tColor" }, TEX_FORMAT_RGBA8_UNORM);
	_impl->makePass(_impl->blurPass[0], "PS_Blur", { "tBloom" }, TEX_FORMAT_RGBA8_UNORM);
	_impl->makePass(_impl->blurPass[1], "PS_Blur", { "tBloom" }, TEX_FORMAT_RGBA8_UNORM);
	_impl->makePass(_impl->compositePass, "PS_Composite", { "tColor", "tAo", "tBloom", "tDepth", "tFog", "tShafts" }, colorFormat);
	_impl->makePass(_impl->shaftsPass, "PS_Shafts", { "tDepth", "tColor", "cloudNoise", "cloudCoverMap" }, TEX_FORMAT_RGBA16_FLOAT);
	_impl->makePass(_impl->fxaaPass, "PS_Fxaa", { "tResolved" }, colorFormat);
	for (Pass& pass : _impl->taaPass)
		_impl->makePass(pass, "PS_Taa", { "tResolved", "tHistory", "tDepth" }, TEX_FORMAT_RGBA16_FLOAT);
	for (Pass& pass : _impl->easuPass)
		_impl->makePass(pass, "PS_Easu", { "tEasu" }, colorFormat);
	for (Pass& pass : _impl->rcasPass)
		_impl->makePass(pass, "PS_Rcas", { "tSharpen" }, colorFormat);
	_impl->makePass(_impl->motionPass, "PS_Motion", { "tObjectMotion", "tDepth" }, TEX_FORMAT_RG16_FLOAT);
	for (Pass& pass : _impl->reactivePass)
		_impl->makePass(pass, "PS_Reactive", { "tColor", "tOpaque", "tWater" }, TEX_FORMAT_R8_UNORM);
	_impl->makePass(_impl->copyPass, "PS_Copy", { "tCopy" }, colorFormat);
	_impl->makePass(_impl->lumPass, "PS_Lum", { "tColor" }, TEX_FORMAT_RG32_FLOAT);
	_impl->lum = _impl->target("Scene luminance", 64, 36, TEX_FORMAT_RG32_FLOAT, BIND_RENDER_TARGET);
	for (int i = 0; i < 3; i++) {
		TextureDesc sd = _impl->lum->GetDesc();
		sd.Name = "Scene luminance readback";
		sd.Usage = USAGE_STAGING;
		sd.BindFlags = BIND_NONE;
		sd.CPUAccessFlags = CPU_ACCESS_READ;
		device->CreateTexture(sd, nullptr, &_impl->lumStaging[i]);
	}
	{
		FenceDesc fd;
		fd.Name = "Scene luminance fence";
		device->CreateFence(fd, &_impl->lumFence);
	}
}

DiligentPostProcess::~DiligentPostProcess()
{
	delete _impl;
}

void DiligentPostProcess::resize(uint32_t width, uint32_t height, uint32_t outputWidth, uint32_t outputHeight)
{
	if (width == _impl->width && height == _impl->height && outputWidth == _impl->outputWidth && outputHeight == _impl->outputHeight && _impl->color)
		return;
	_impl->width = width;
	_impl->height = height;
	_impl->outputWidth = outputWidth;
	_impl->outputHeight = outputHeight;
	_impl->historyValid = false;
	const uint32_t hw = (width + 1) / 2, hh = (height + 1) / 2;
	_impl->color = _impl->target("Scene colour", width, height, _impl->sceneFormat, BIND_RENDER_TARGET);
	_impl->depth = _impl->target("Scene depth", width, height, _impl->depthFormat, BIND_DEPTH_STENCIL);
	_impl->ao = _impl->target("Ambient occlusion", hw, hh, TEX_FORMAT_R8_UNORM, BIND_RENDER_TARGET);
	_impl->bloomA = _impl->target("Bloom A", hw, hh, TEX_FORMAT_RGBA8_UNORM, BIND_RENDER_TARGET);
	_impl->bloomB = _impl->target("Bloom B", hw, hh, TEX_FORMAT_RGBA8_UNORM, BIND_RENDER_TARGET);
	_impl->shafts = _impl->target("Light shafts", hw, hh, TEX_FORMAT_RGBA16_FLOAT, BIND_RENDER_TARGET);
	_impl->shaftsBuffer = nullptr;
	_impl->resolved = _impl->target("Scene before FXAA", width, height, _impl->colorFormat, BIND_RENDER_TARGET);
	_impl->bind(_impl->aoPass, { _impl->depth });
	_impl->lightDepth = _impl->target("Lighting depth", width, height, _impl->depthFormat, BIND_DEPTH_STENCIL);
	_impl->bind(_impl->aoLightPass, { _impl->lightDepth });
	_impl->surfaceDepth = _impl->target("Surface depth", width, height, _impl->depthFormat, BIND_DEPTH_STENCIL);
	_impl->contact = _impl->target("Contact shadows", width, height, TEX_FORMAT_R8_UNORM, BIND_RENDER_TARGET);
	_impl->contactRt = nullptr;
	_impl->bind(_impl->brightPass, { _impl->color });
	_impl->bind(_impl->lumPass, { _impl->color });
	_impl->bind(_impl->blurPass[0], { _impl->bloomA });
	_impl->bind(_impl->blurPass[1], { _impl->bloomB });
	_impl->bindComposite();
	_impl->bind(_impl->fxaaPass, { _impl->resolved });
	_impl->aaOut = _impl->target("Scene after FXAA", width, height, _impl->colorFormat, BIND_RENDER_TARGET);
	for (int i = 0; i < 2; i++)
		_impl->history[i] = _impl->target("TAA history", width, height, TEX_FORMAT_RGBA16_FLOAT, BIND_RENDER_TARGET);
	_impl->upscaled = _impl->target("Scene upscaled", outputWidth, outputHeight, _impl->colorFormat, BIND_RENDER_TARGET);
	for (int i = 0; i < 2; i++)
		_impl->bind(_impl->taaPass[i], { _impl->resolved, _impl->history[1 - i], _impl->depth });
	ITexture* easuSources[4] = { _impl->aaOut, _impl->history[0], _impl->history[1], _impl->resolved };
	for (int i = 0; i < 4; i++)
		_impl->bind(_impl->easuPass[i], { easuSources[i] });
	ITexture* rcasSources[3] = { _impl->upscaled, _impl->history[0], _impl->history[1] };
	for (int i = 0; i < 3; i++)
		_impl->bind(_impl->rcasPass[i], { rcasSources[i] });
	_impl->objectMotion = _impl->target("Object motion vectors", width, height, TEX_FORMAT_RG16_FLOAT, BIND_RENDER_TARGET);
	_impl->motion = _impl->target("Motion vectors", width, height, TEX_FORMAT_RG16_FLOAT, BIND_RENDER_TARGET);
	_impl->opaque = _impl->target("Scene before water", width, height, _impl->sceneFormat, BIND_NONE);
	_impl->afterWater = _impl->target("Scene before transparency", width, height, _impl->sceneFormat, BIND_NONE);
	_impl->reactive = _impl->target("Reactive mask", width, height, TEX_FORMAT_R8_UNORM, BIND_RENDER_TARGET);
	_impl->bind(_impl->motionPass, { _impl->objectMotion, _impl->depth });
	_impl->bind(_impl->reactivePass[0], { _impl->color, _impl->opaque, _impl->opaque });
	_impl->bind(_impl->reactivePass[1], { _impl->color, _impl->opaque, _impl->afterWater });
	_impl->copySource = nullptr;
}

bool DiligentPostProcess::sceneLuminance(float& logMean, float& hotShare)
{
	if (!_impl->lumFresh)
		return false;
	_impl->lumFresh = false;
	logMean = _impl->lumMean;
	hotShare = _impl->lumHot;
	return true;
}

bool DiligentPostProcess::fsr3Ready()
{
	if (_impl->fsr3)
		return true;
	if (!_impl->fsr3Pending.valid()) {
		IRenderDevice* device = _impl->device;
		_impl->fsr3Pending = std::async(std::launch::async, [device]() {
			const auto start = std::chrono::steady_clock::now();
			auto made = std::make_unique<DiligentFsr3>(device);
			printf("FSR 3.1: made in %.1f s (on a worker thread)\n", std::chrono::duration<float>(std::chrono::steady_clock::now() - start).count());
			return made;
		});
		return false;
	}
	// (tools/ship_shaders.py: "waitForShaders", its short runs end before the worker does)
	static const bool wait = g_settings.value<bool>("waitForShaders", false);
	if (!wait && _impl->fsr3Pending.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
		return false;
	_impl->fsr3 = _impl->fsr3Pending.get();
	return true;
}

void DiligentPostProcess::beginFrame(IDeviceContext* ctx, bool fsr3)
{
	_impl->fsr3Frame = fsr3;
	_impl->opaqueCopied = _impl->waterCopied = false;
	if (!fsr3)
		return;
	ITextureView* rtv = _impl->objectMotion->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
	const float none[4] = { NO_OBJECT_MOTION, NO_OBJECT_MOTION, 0, 0 };
	ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->ClearRenderTarget(rtv, none, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
}

ITextureView* DiligentPostProcess::objectMotionRTV() const
{
	return _impl->fsr3Frame ? _impl->objectMotion->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET) : nullptr;
}

void DiligentPostProcess::copyOpaque(IDeviceContext* ctx)
{
	if (!_impl->fsr3Frame || _impl->opaqueCopied)
		return;
	ctx->SetRenderTargets(0, nullptr, nullptr, RESOURCE_STATE_TRANSITION_MODE_NONE);
	CopyTextureAttribs copy(_impl->color, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, _impl->opaque, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->CopyTexture(copy);
	_impl->opaqueCopied = true;
}

void DiligentPostProcess::copyAfterWater(IDeviceContext* ctx)
{
	if (!_impl->fsr3Frame || !_impl->opaqueCopied || _impl->waterCopied)
		return;
	ctx->SetRenderTargets(0, nullptr, nullptr, RESOURCE_STATE_TRANSITION_MODE_NONE);
	CopyTextureAttribs copy(_impl->color, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, _impl->afterWater, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->CopyTexture(copy);
	_impl->waterCopied = true;
}

ITextureView* DiligentPostProcess::colorRTV() const
{
	return _impl->color ? _impl->color->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET) : nullptr;
}

ITextureView* DiligentPostProcess::depthDSV() const
{
	return _impl->depth ? _impl->depth->GetDefaultView(TEXTURE_VIEW_DEPTH_STENCIL) : nullptr;
}

ITextureView* DiligentPostProcess::beginLightingDepth(IDeviceContext* ctx)
{
	if (!_impl->lightDepth || !_impl->depth)
		return nullptr;
	ITextureView* dsv = _impl->lightDepth->GetDefaultView(TEXTURE_VIEW_DEPTH_STENCIL);
	ctx->SetRenderTargets(0, nullptr, dsv, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->SetViewports(1, nullptr, 0, 0);
	ctx->ClearDepthStencil(dsv, CLEAR_DEPTH_FLAG, 1.0f, 0, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	return dsv;
}

ITexture* DiligentPostProcess::lightingDepth() const
{
	return _impl->lightDepth;
}

void DiligentPostProcess::snapshotSurfaceDepth(IDeviceContext* ctx)
{
	if (!_impl->lightDepth || !_impl->surfaceDepth)
		return;
	ctx->SetRenderTargets(0, nullptr, nullptr, RESOURCE_STATE_TRANSITION_MODE_NONE);
	CopyTextureAttribs copy(_impl->lightDepth, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, _impl->surfaceDepth, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->CopyTexture(copy);
	ITextureView* dsv = _impl->lightDepth->GetDefaultView(TEXTURE_VIEW_DEPTH_STENCIL);
	ctx->SetRenderTargets(0, nullptr, dsv, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	ctx->SetViewports(1, nullptr, 0, 0);
}

ITexture* DiligentPostProcess::surfaceDepth() const
{
	return _impl->surfaceDepth;
}

ITextureView* DiligentPostProcess::contactShadows(IDeviceContext* ctx, const Matrix& projection, const Matrix& view, const Vector3& sun, ITextureView* rtMask, float strength)
{
	if (!_impl->lightDepth || !_impl->contact)
		return nullptr;
	if (!_impl->noRtShadow) {
		const float one[4] = { 1, 1, 1, 1 };
		_impl->noRtShadow = _impl->target("No ray-traced shadows", 1, 1, TEX_FORMAT_R8_UNORM, BIND_RENDER_TARGET);
		ITextureView* v = _impl->noRtShadow->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		ctx->SetRenderTargets(1, &v, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->ClearRenderTarget(v, one, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	}
	ITextureView* rt = rtMask ? rtMask : _impl->noRtShadow->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE);
	if (rt != _impl->contactRt || !_impl->contactPass.srb) {
		_impl->contactPass.srb.Release();
		_impl->contactPass.signature->CreateShaderResourceBinding(&_impl->contactPass.srb, true);
		_impl->contactPass.srb->GetVariableByName(SHADER_TYPE_PIXEL, "tDepth")->Set(_impl->lightDepth->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
		_impl->contactPass.srb->GetVariableByName(SHADER_TYPE_PIXEL, "tRtShadow")->Set(rt);
		_impl->contactRt = rt;
	}
	// the sun in view space (row vectors: the view's rotation)
	const Vector3 s = sun.normal();
	const float sx = s.x * view._11 + s.y * view._21 + s.z * view._31;
	const float sy = s.x * view._12 + s.y * view._22 + s.z * view._32;
	const float sz = s.x * view._13 + s.y * view._23 + s.z * view._33;
	const uint32_t w = _impl->width, h = _impl->height;
	void* mapped = nullptr;
	ctx->MapBuffer(_impl->buffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
	memset(mapped, 0, 336);
	const float data[16] = {
		projection._11, projection._22, projection._33, projection._43,
		1.0f / w, 1.0f / h, 0.0f, 0.0f,
		sx, sy, sz, 0.9f,     // towards the sun, 0.9 m
		strength, 0.8f, 160.0f, 0.0f, // how dark (75%), at most 0.8 m thick, out to 160 m
	};
	memcpy(mapped, data, sizeof(data));
	ctx->UnmapBuffer(_impl->buffer, MAP_WRITE);
	_impl->run(ctx, _impl->contactPass, _impl->contact);
	return _impl->contact->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE);
}

ITextureView* DiligentPostProcess::lightingAo(IDeviceContext* ctx, const Matrix& projection, float radius)
{
	if (!_impl->lightDepth)
		return nullptr;
	const uint32_t w = _impl->width, h = _impl->height, hw = (w + 1) / 2, hh = (h + 1) / 2;
	void* mapped = nullptr;
	ctx->MapBuffer(_impl->buffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
	memset(mapped, 0, 336);
	const float data[12] = {
		projection._11, projection._22, projection._33, projection._43,
		1.0f / w, 1.0f / h, 1.0f / hw, 1.0f / hh,
		radius, 1.0f, 0.0f, 0.0f,
	};
	memcpy(mapped, data, sizeof(data));
	ctx->UnmapBuffer(_impl->buffer, MAP_WRITE);
	_impl->run(ctx, _impl->aoLightPass, _impl->ao);
	return _impl->ao->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE);
}

void DiligentPostProcess::apply(IDeviceContext* ctx, ITextureView* backBufferRTV, const Matrix& projection, const Settings& settings)
{
	const uint32_t hw = (_impl->width + 1) / 2, hh = (_impl->height + 1) / 2;
	// the fog of war's tiles, into its texture when they changed
	const FogOfWar& fog = settings.fog;
	const bool fogOn = fog.tiles && fog.width > 0 && fog.height > 0;
	if (fogOn && fog.version != _impl->fogVersion) {
		if (fog.width != _impl->fogWidth || fog.height != _impl->fogHeight) {
			_impl->makeFog(fog.width, fog.height, fog.tiles);
			_impl->bindComposite();
		}
		else {
			TextureSubResData sub;
			sub.pData = fog.tiles;
			sub.Stride = fog.width;
			Box box{ 0, fog.width, 0, fog.height };
			ctx->UpdateTexture(_impl->fog, 0, 0, box, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		}
		_impl->fogVersion = fog.version;
	}
	const Matrix& iv = fog.inverseView;
	const uint32_t w = _impl->width, h = _impl->height, ow = _impl->outputWidth, oh = _impl->outputHeight;
	const bool fsr = ow != w || oh != h;
	const bool taa = settings.antiAliasing == 2;
	const bool fxaa = settings.antiAliasing == 1;
	// TAA: the history is good when TAA ran in the last frame at this size (not orthographic)
	const bool taaOn = taa && !settings.ortho;
	Matrix projUnjittered = settings.projection;
	projUnjittered._31 -= settings.jitter[0];
	projUnjittered._32 -= settings.jitter[1];
	const Matrix viewProj = settings.view * projUnjittered;
	const bool historyValid = taaOn && _impl->historyValid;
	const Matrix inverseView = settings.view.getInverse4x3().getTranspose(), prevViewProj = _impl->prevViewProj.getTranspose();
	// RCAS: FSR's sharpness of 0 (sharpest) to 2 stops, by the setting; milder after TAA alone
	const float stops = (1.0f - std::clamp(settings.sharpness, 0.0f, 1.0f)) * 2.0f + (fsr ? 0.0f : 0.5f);
	auto write = [&](float blurX, float blurY, uint32_t sharpenW, uint32_t sharpenH) {
		void* mapped = nullptr;
		ctx->MapBuffer(_impl->buffer, MAP_WRITE, MAP_FLAG_DISCARD, mapped);
		const float data[44] = {
			projection._11, projection._22, projection._33, projection._43,
			1.0f / w, 1.0f / h, 1.0f / hw, 1.0f / hh,
			settings.ssaoRadius, settings.ssao && !settings.aoInShading ? settings.ssaoStrength : 0.0f, 0.0f, 0.0f,
			settings.bloomThreshold, settings.bloom ? settings.bloomIntensity : 0.0f, blurX, blurY,
			iv._11, iv._21, iv._31, iv._41 + 5.0f * fog.pad,
			iv._13, iv._23, iv._33, iv._43 + 5.0f * fog.pad,
			fogOn ? 1.0f / (5.0f * fog.width) : 0.0f, fogOn ? 1.0f / (5.0f * fog.height) : 0.0f, fog.unseenBrightness, fogOn ? 1.0f : 0.0f,
			(float)w / ow, (float)h / oh, 0.5f * w / ow - 0.5f, 0.5f * h / oh - 0.5f,
			(float)w, (float)h, (float)ow, (float)oh,
			std::exp2(-stops), (float)sharpenW, (float)sharpenH, 0,
			historyValid ? 1.0f : 0.0f, 0.1f, settings.fogEdgeStart, settings.fogEdgeOpaque,
		};
		memcpy(mapped, data, sizeof(data));
		memcpy((float*)mapped + 44, &inverseView, sizeof(Matrix));
		memcpy((float*)mapped + 60, &prevViewProj, sizeof(Matrix));
		const float motion[4] = { settings.jitterPixels[0] / w, settings.jitterPixels[1] / h, NO_OBJECT_MOTION, 0 };
		memcpy((float*)mapped + 76, motion, sizeof(motion));
		// (the last frame's camera only when there was one at this size, not orthographic)
		const bool blurOn = settings.motionBlur > 0.0f && _impl->prevValid && !settings.ortho;
		const float blur[4] = { blurOn ? std::clamp(settings.motionBlur, 0.0f, 1.0f) : 0.0f, 48.0f * w / 1920.0f + 8.0f, 0.25f * w, std::clamp(settings.tiltShift, 0.0f, 1.0f) * 14.0f * w / 1920.0f };
		memcpy((float*)mapped + 80, blur, sizeof(blur));
		const float heat[8] = { settings.heatShimmer, settings.clockSeconds, settings.lightningFlash, 0,
			settings.rainbow[0], settings.rainbow[1], settings.rainbow[2], settings.ortho ? 0.0f : settings.rainbow[3] };
		memcpy((float*)mapped + 84, heat, sizeof(heat));
		memcpy((float*)mapped + 92, settings.look, sizeof(settings.look));
		memcpy((float*)mapped + 96, settings.tune, sizeof(settings.tune));
		// (the vignette and the grain after the temporal passes: TAA's, FSR 3's)
		const float late[4] = { taaOn || (settings.fsr3 && !settings.ortho && _impl->fsr3Frame && (_impl->fsr3 || settings.upscalerPlugin)) ? 1.0f : 0.0f, 0, 0, 0 };
		memcpy((float*)mapped + 104, late, sizeof(late));
		memcpy((float*)mapped + 108, settings.sceneFog, sizeof(settings.sceneFog));
		ctx->UnmapBuffer(_impl->buffer, MAP_WRITE);
	};
	write(0, 0, w, h);
	const float white[4] = { 1, 1, 1, 1 }, black[4] = { 0, 0, 0, 1 };
	if (settings.aoInShading) {
		// (made before the scene was shaded, from the lighting depth)
	}
	else if (settings.ssao)
		_impl->run(ctx, _impl->aoPass, _impl->ao);
	else {
		ITextureView* rtv = _impl->ao->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->ClearRenderTarget(rtv, white, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	}
	if (settings.bloom) {
		_impl->run(ctx, _impl->brightPass, _impl->bloomA);
		write(1.5f, 0, w, h);
		_impl->run(ctx, _impl->blurPass[0], _impl->bloomB);
		write(0, 1.5f, w, h);
		_impl->run(ctx, _impl->blurPass[1], _impl->bloomA);
	}
	else {
		ITextureView* rtv = _impl->bloomA->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		ctx->ClearRenderTarget(rtv, black, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	}
	{
		ITextureView* rtv = _impl->shafts->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
		if (settings.lightShafts && settings.cloudBuffer && settings.cloudNoise) {
			if (_impl->shaftsBuffer != settings.cloudBuffer || _impl->shaftsNoise != settings.cloudNoise || !_impl->shaftsPass.srb) {
				_impl->shaftsPass.srb.Release();
				_impl->shaftsPass.signature->CreateShaderResourceBinding(&_impl->shaftsPass.srb, true);
				_impl->shaftsPass.srb->GetVariableByName(SHADER_TYPE_PIXEL, "tDepth")->Set(_impl->depth->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
				_impl->shaftsPass.srb->GetVariableByName(SHADER_TYPE_PIXEL, "tColor")->Set(_impl->color->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
				_impl->shaftsPass.srb->GetVariableByName(SHADER_TYPE_PIXEL, "cloudNoise")->Set(settings.cloudNoise);
				_impl->shaftsPass.srb->GetVariableByName(SHADER_TYPE_PIXEL, "cloudCoverMap")->Set(settings.cloudCoverMap);
				_impl->shaftsPass.srb->GetVariableByName(SHADER_TYPE_PIXEL, "CloudBuffer")->Set(settings.cloudBuffer);
				_impl->shaftsBuffer = settings.cloudBuffer;
				_impl->shaftsNoise = settings.cloudNoise;
			}
			_impl->run(ctx, _impl->shaftsPass, _impl->shafts);
		}
		else {
			ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
			ctx->ClearRenderTarget(rtv, black, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
		}
	}
	// the eye's adaptation: the scene's brightness measured (the 3D scene alone, before the
	// composite's bloom and fog of war) and read back once the GPU has it, a few frames late
	if (settings.measureLuminance && _impl->lumFence && _impl->lumStaging[2]) {
		_impl->run(ctx, _impl->lumPass, _impl->lum);
		// (unbound before the copy below: else Diligent unbinds it itself and says so in the log,
		// every frame)
		ctx->SetRenderTargets(0, nullptr, nullptr, RESOURCE_STATE_TRANSITION_MODE_NONE);
		const int slot = _impl->lumNext;
		_impl->lumNext = (slot + 1) % 3;
		// (the slot's last copy read first, if done, before it is written again)
		const Uint64 done = _impl->lumFence->GetCompletedValue();
		for (int k = 0; k < 3; k++) {
			const int i = (slot + k) % 3;
			if (_impl->lumAt[i] == 0 || _impl->lumAt[i] > done)
				continue;
			MappedTextureSubresource m;
			ctx->MapTextureSubresource(_impl->lumStaging[i], 0, 0, MAP_READ, MAP_FLAG_DO_NOT_WAIT, nullptr, m);
			if (m.pData) {
				double s = 0, hot = 0;
				for (int y = 0; y < 36; y++) {
					const float* row = (const float*)((const uint8_t*)m.pData + (size_t)y * m.Stride);
					for (int x = 0; x < 64; x++) {
						s += row[x * 2];
						hot += row[x * 2 + 1];
					}
				}
				ctx->UnmapTextureSubresource(_impl->lumStaging[i], 0, 0);
				if (std::isfinite(s)) {
					_impl->lumMean = (float)(s / (64 * 36));
					_impl->lumHot = (float)(hot / (64 * 36));
					_impl->lumFresh = true;
				}
			}
			_impl->lumAt[i] = 0;
		}
		CopyTextureAttribs copy{ _impl->lum, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, _impl->lumStaging[slot], RESOURCE_STATE_TRANSITION_MODE_TRANSITION };
		ctx->CopyTexture(copy);
		ctx->EnqueueSignal(_impl->lumFence, ++_impl->lumSignalled);
		_impl->lumAt[slot] = _impl->lumSignalled;
	}
	_impl->historyValid = taaOn;
	_impl->prevViewProj = viewProj;
	_impl->prevValid = !settings.ortho;
	// FSR 3.1: the composite with its motion vectors and reactive mask, anti-aliased and
	// upscaled, copied into the back buffer
	if (settings.fsr3 && !settings.ortho && _impl->fsr3Frame && (_impl->fsr3 || settings.upscalerPlugin)) {
		_impl->run(ctx, _impl->compositePass, _impl->resolved);
		_impl->run(ctx, _impl->motionPass, _impl->motion);
		DiligentFsr3::Frame f;
		if (_impl->opaqueCopied) {
			_impl->run(ctx, _impl->reactivePass[_impl->waterCopied ? 1 : 0], _impl->reactive);
			f.reactive = _impl->reactive;
		}
		f.color = _impl->resolved;
		f.depth = _impl->depth;
		f.motionVectors = _impl->motion;
		f.renderWidth = w;
		f.renderHeight = h;
		f.outputWidth = ow;
		f.outputHeight = oh;
		f.jitterX = settings.jitterPixels[0];
		f.jitterY = settings.jitterPixels[1];
		f.cameraNear = settings.cameraNear;
		f.cameraFar = settings.cameraFar;
		f.fovY = settings.fovY;
		f.frameTimeMs = settings.frameTimeMs;
		f.sharpness = settings.sharpness;
		f.reset = !_impl->fsr3LastFrame;
		ITexture* out = nullptr;
		if (settings.upscalerPlugin) {
			PROFILE_SCOPE("FSR 4");
			out = settings.upscalerPlugin->dispatch(ctx, f);
		}
		// (the plugin failed: FSR 3.1 when made, else this frame's scene just stretched)
		if (!out && _impl->fsr3) {
			PROFILE_SCOPE("FSR 3");
			out = _impl->fsr3->dispatch(ctx, f);
		}
		if (!out)
			out = _impl->resolved;
		if (out != _impl->copySource) {
			_impl->bind(_impl->copyPass, { out });
			_impl->copySource = out;
		}
		_impl->runInto(ctx, _impl->copyPass, backBufferRTV);
		_impl->fsr3LastFrame = true;
		return;
	}
	_impl->fsr3LastFrame = false;
	// the composite straight into the back buffer, without anti-aliasing or upscaling
	if (!fxaa && !taaOn && !fsr) {
		_impl->runInto(ctx, _impl->compositePass, backBufferRTV);
		return;
	}
	_impl->run(ctx, _impl->compositePass, _impl->resolved);
	// the anti-aliased scene at its own size: [0] aaOut, [1] [2] the history, [3] resolved
	int source = 3;
	if (fxaa) {
		if (!fsr) {
			_impl->runInto(ctx, _impl->fxaaPass, backBufferRTV);
			return;
		}
		_impl->run(ctx, _impl->fxaaPass, _impl->aaOut);
		source = 0;
	}
	else if (taaOn) {
		const int cur = _impl->historyCurrent = 1 - _impl->historyCurrent;
		_impl->run(ctx, _impl->taaPass[cur], _impl->history[cur]);
		source = 1 + cur;
	}
	if (fsr) {
		_impl->run(ctx, _impl->easuPass[source], _impl->upscaled);
		write(0, 0, ow, oh);
		_impl->runInto(ctx, _impl->rcasPass[0], backBufferRTV);
	}
	else // TAA alone: sharpened a little (it softens the picture)
		_impl->runInto(ctx, _impl->rcasPass[source], backBufferRTV);
}
