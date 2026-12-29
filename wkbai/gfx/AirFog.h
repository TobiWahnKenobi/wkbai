// wkbai - the air's fog, shared by every shader that fogs (HLSL in a C++ string)
// Licensed under the GNU General Public License 3
#pragma once

// The FogBuffer's fields after FarSun (renderer_diligent.cpp fills them, cc[376..383] and the
// local fog's grid after them, FogKinds.h's FogGridView): every
// shader's FogBuffer declares the whole buffer up to them (the shorter ones padded with the
// fields between).
#define WKB_AIR_FOG_FIELDS \
	"	float4 AirHaze; /* the haze layer at the ground (1/m), 1 / its scale height, the low layer's, 1 / its scale height */\n" \
	"	float4 AirInfo; /* x: on (the air's fog, else the original's linear fog), y: the layers' base height, z: the weather's share of the air, w: the local fog's own colour (LocalFogTint) */\n" \
	"	float4 FogGrid;  /* the local fog's grid (FogKinds.h): x: on, yz: 1 / the area it covers (m), w: its lowest top (height) */\n" \
	"	float4 FogGrid2; /* x: the tops' range, y: the thickest cell's extinction (1/m), z: the height the cloud on the hills starts at, w: its highest top */\n" \
	"	uint4 FogCells[512]; /* 64 x 64 cells of 16 bits: extinction (8), top (7), cloud on the hills (1) */\n"

// FogAmount: how much of a point the fog hides, 0-1, as the original's (its callers mix towards
// FogTint). With the air (AirInfo.x): Koschmieder's law through two exponential height layers,
// the optical depth along the ray in closed form (Quilez, "Better fog"; Unreal's exponential
// height fog), 1 - exp(-tau); the original's linear fog only as a guard before the far clip
// (FogStartDist, FogEndDist: the CPU sets them there), and the map's edge fog as before. Without
// the air the original's fog as it was (the user's own fog distances, fog off, wkbai's weather
// off).
#define WKB_FOG_AMOUNT_HLSL \
	"// the optical depth of an exponential layer (extinction b0 at height base, falling off by k =\n" \
	"// 1 / its scale height) along the ray from c to p, d = |p - c|\n" \
	"float AirLayerDepth(float b0, float k, float3 c, float3 p, float d)\n" \
	"{\n" \
	"	float x = (p.y - c.y) * k; // the height change in scale heights\n" \
	"	// (1 - e^-x) / x, its limit 1 - x / 2 near level rays: no division by zero at the horizon\n" \
	"	float g = abs(x) < 1e-3 ? 1 - 0.5 * x : (1 - exp(-x)) / x;\n" \
	"	return b0 * exp(-(c.y - AirInfo.y) * k) * d * g;\n" \
	"}\n" \
	"// the local fog (morning fog, sea fog, cloud on the hills): a cell's extinction (x), top (y) and\n" \
	"// whether it is a cloud on the hills (z), which hangs over its base and not down to the ground\n" \
	"static const float FOG_GRID_EDGE = 400; // (m past the map, fading out)\n" \
	"float3 FogCell(int2 at)\n" \
	"{\n" \
	"	at = clamp(at, 0, 63);\n" \
	"	uint i = (uint)at.y * 64 + (uint)at.x;\n" \
	"	uint v = FogCells[i >> 3][(i >> 1) & 3] >> ((i & 1) * 16);\n" \
	"	return float3((v & 255) / 255.0, ((v >> 8) & 127) / 127.0, (v >> 15) & 1);\n" \
	"}\n" \
	"float LocalFogDensity(float3 q)\n" \
	"{\n" \
	"	float2 uv = q.xz * FogGrid.yz;\n" \
	"	float2 g = clamp(uv, 0, 1) * 64 - 0.5;\n" \
	"	int2 i = (int2)floor(g);\n" \
	"	float2 f = g - floor(g);\n" \
	"	float3 a = FogCell(i), b = FogCell(i + int2(1, 0)), c = FogCell(i + int2(0, 1)), e = FogCell(i + int2(1, 1));\n" \
	"	// (each cell with its own top, thinning over its last 12 m; a cloud over its last 40 m, and\n" \
	"	// over the 24 m around its base)\n" \
	"	float4 cloud = float4(a.z, b.z, c.z, e.z);\n" \
	"	float4 s = float4(a.x, b.x, c.x, e.x) * saturate((float4(a.y, b.y, c.y, e.y) * FogGrid2.x + FogGrid.w - q.y) / (12 + 28 * cloud))\n" \
	"		* lerp(1, saturate((q.y - FogGrid2.z) / 24 + 0.5), cloud);\n" \
	"	float2 out2 = max(max(-uv, uv - 1), 0) / FogGrid.yz;\n" \
	"	return FogGrid2.y * lerp(lerp(s.x, s.y, f.x), lerp(s.z, s.w, f.x), f.y) * saturate(1 - max(out2.x, out2.y) / FOG_GRID_EDGE);\n" \
	"}\n" \
	"#ifndef LOCAL_FOG_POINTS /* (the composite takes fewer) */\n" \
	"#define LOCAL_FOG_POINTS 8\n" \
	"#endif\n" \
	"float LocalFogDepthN(float3 c, float3 p, float d, int points)\n" \
	"{\n" \
	"	// the part of the ray below the highest top and over the grid's area\n" \
	"	float3 v = p - c;\n" \
	"	float t0 = 0, t1 = 1, high = FogGrid2.w;\n" \
	"	if (min(c.y, p.y) >= high)\n" \
	"		return 0;\n" \
	"	if (c.y > high)\n" \
	"		t0 = (c.y - high) / (c.y - p.y);\n" \
	"	else if (p.y > high)\n" \
	"		t1 = (high - c.y) / (p.y - c.y);\n" \
	"	float2 dir = float2(abs(v.x) < 1e-3 ? 1e-3 : v.x, abs(v.z) < 1e-3 ? 1e-3 : v.z);\n" \
	"	float2 a = (-FOG_GRID_EDGE - c.xz) / dir, b = (1 / FogGrid.yz + FOG_GRID_EDGE - c.xz) / dir;\n" \
	"	float2 lo = min(a, b), hi = max(a, b);\n" \
	"	t0 = max(t0, max(lo.x, lo.y));\n" \
	"	t1 = min(t1, min(hi.x, hi.y));\n" \
	"	if (t1 <= t0)\n" \
	"		return 0;\n" \
	"	// a few points, closer together at both ends (at the eye and at the ground seen)\n" \
	"	float sum = 0;\n" \
	"	[loop] for (int k = 0; k < points; k++)\n" \
	"	{\n" \
	"		float u = (k + 0.5) / points;\n" \
	"		sum += u * (1 - u) * LocalFogDensity(c + v * lerp(t0, t1, u * u * (3 - 2 * u)));\n" \
	"	}\n" \
	"	return sum * (6.0 / points) * (t1 - t0) * d;\n" \
	"}\n" \
	"float LocalFogDepth(float3 c, float3 p, float d) { return LocalFogDepthN(c, p, d, LOCAL_FOG_POINTS); }\n" \
	"float AirDepth(float3 c, float3 p, float d)\n" \
	"{\n" \
	"	float depth = AirLayerDepth(AirHaze.x, AirHaze.y, c, p, d) + AirLayerDepth(AirHaze.z, AirHaze.w, c, p, d);\n" \
	"	[branch] if (FogGrid.x != 0)\n" \
	"		depth += LocalFogDepth(c, p, d);\n" \
	"	return depth;\n" \
	"}\n" \
	"float FogAmount(float3 worldPos, float distanceToCamera)\n" \
	"{\n" \
	"	float distanceFog = clamp((distanceToCamera - FogStartDist) / (FogEndDist - FogStartDist), 0, 1);\n" \
	"	float2 outside = max(-worldPos.xz, worldPos.xz - EdgeFog.xy);\n" \
	"	float edgeFog = saturate((max(outside.x, outside.y) - EdgeFog.z) / max(EdgeFog.w - EdgeFog.z, 1e-3));\n" \
	"	// the haze thickening towards the horizon (the play test of 2026-11-09: with a long view the far\n" \
	"	// sea and land went from the edge fog's full haze to hardly any within a few pixels, its ramp\n" \
	"	// squeezed together at the grazing view, a line under the sky): what is fogged at all fogs\n" \
	"	// faster the nearer its direction lies to the horizontal (within about 2 degrees); the views\n" \
	"	// down onto the map keep their fog\n" \
	"	float f = max(distanceFog, edgeFog);\n" \
	"	float level = 1 - smoothstep(0, 0.035, abs(FogCamera.y - worldPos.y) / max(distanceToCamera, 1));\n" \
	"	f = 1 - pow(1 - f, 1 + 6 * level);\n" \
	"	if (AirInfo.x != 0)\n" \
	"		f = 1 - (1 - f) * exp(-AirDepth(FogCamera.xyz, worldPos, distanceToCamera));\n" \
	"	return f;\n" \
	"}\n"

// The local fog's own colour at dawn and dusk (AirInfo.w: how much of it, 0 by day and at night).
// The haze's colour there is the sky 2 degrees up along the bearing, orange nearly all round: right
// for the far haze, the light's long way through the air, but a thick fog bank near by is lit by the
// whole sky over it, a dim grey-blue (FogHorizon[0..2].w), and warm only towards the sun, whose
// light the droplets scatter forward (2026-12-29: the sea fog was one flat orange), and orange around a sun
// on the horizon seen through the fog (the user, 2026-12-29). haze: FogTintDir's,
// v: from the eye to the point. A rough depth: three points.
#define WKB_LOCAL_FOG_TINT_HLSL \
	"float3 LocalFogTint(float3 haze, float3 v)\n" \
	"{\n" \
	"	[branch] if (FogGrid.x == 0 || AirInfo.w == 0)\n" \
	"		return haze;\n" \
	"	float d = max(length(v), 1e-3);\n" \
	"	float share = AirInfo.w * (1 - exp(-2 * LocalFogDepthN(FogCamera.xyz, FogCamera.xyz + v, d, 3)));\n" \
	"	float h = pow(saturate(0.5 + 0.5 * dot(v, FogSun.xyz) / d), 8);\n" \
	"	float3 c = lerp(float3(FogHorizon[0].w, FogHorizon[1].w, FogHorizon[2].w), haze, 0.6 * h);\n" \
	"	// the sun on the horizon shining through the fog: orange around it, half gone 9 and 20 degrees\n" \
	"	// out; none once it stands over the fog (from 2 to 6 degrees up) or has set (to 3 below)\n" \
	"	float low = (1 - smoothstep(0.035, 0.105, FogSun.y)) * smoothstep(-0.055, -0.01, FogSun.y);\n" \
	"	float h3 = h * h * h;\n" \
	"	float glow = low * saturate(max(FogSunColour.r, max(FogSunColour.g, FogSunColour.b))) * (0.45 * pow(h3, 5) + 0.4 * h3);\n" \
	"	c = lerp(c, float3(1, 0.56, 0.24) * (1.6 * dot(haze, float3(0.3, 0.59, 0.11))), glow);\n" \
	"	return lerp(haze, c, share);\n" \
	"}\n"
