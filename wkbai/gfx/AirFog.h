// wkbai - the air's fog, shared by every shader that fogs (HLSL in a C++ string)
// Licensed under the GNU General Public License 3
#pragma once

// The FogBuffer's fields after FarSun (renderer_diligent.cpp fills them, cc[376..383]): every
// shader's FogBuffer declares the whole buffer up to them (the shorter ones padded with the
// fields between).
#define WKB_AIR_FOG_FIELDS \
	"	float4 AirHaze; /* the haze layer at the ground (1/m), 1 / its scale height, the low layer's, 1 / its scale height */\n" \
	"	float4 AirInfo; /* x: on (the air's fog, else the original's linear fog), y: the layers' base height, zw: free */\n"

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
	"float AirDepth(float3 c, float3 p, float d)\n" \
	"{\n" \
	"	return AirLayerDepth(AirHaze.x, AirHaze.y, c, p, d) + AirLayerDepth(AirHaze.z, AirHaze.w, c, p, d);\n" \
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
