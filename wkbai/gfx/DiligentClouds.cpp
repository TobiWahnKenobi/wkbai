// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "DiligentClouds.h"
#include "ShaderCache.h"
#include "../util/LoadingProgress.h"
#include "renderer_diligent.h"
#include "RenderSettings.h"
#include "../Camera.h"
#include "../util/util.h"
#include "../Environment.h"
#include "../Wind.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <iterator>
#include <string>
#include <vector>
#include <functional>
#include <thread>
#include <cstdio>
#include <SDL3/SDL_timer.h>

using namespace Diligent;

const char* const g_cloudShaderCode = R"---(
cbuffer CloudBuffer
{
	float4 CloudWind;       // the base layer's UV offset (xy), the detail layer's (zw)
	float4 CloudShape;      // cover 0-1, edge softness, the layer's base altitude, its thickness
	float4 CloudSun;        // the direction to the sun, w: mode (0 off, 1 shadows, 2 light shafts, 3 the clouds in the sky)
	float4 CloudSunColour;  // the sun's colour, w: the share of the sunlight a full cloud takes
	float4 CloudScale;      // UV per world unit of the base and the detail layer, light shaft strength, a clock (s)
	float4 CloudSkyUp;      // the sky's colour above (the clouds' ambient light and the sky light); w: the ground's Fresnel
	float4 CloudSkyHorizon; // and at the horizon; w: their mean brightness
	float4 SkyOccRegion;    // the sky light's map: its corner x, z, 1 / its size, w: on
	float4 SkyOccLight;     // the sky light's share of the light, the bounce's strength, the sun's light left in a static shadow, the top-down depth's range
	float4 SkyOccTerrain;   // the height grid's vertices across and down, the map edge in tiles, the top-down view's height
	// the weather's cloud preset (UpdateCloudBuffer): x stratus (flat sheets), y storm (towers,
	// anvils, dark bases), z density, w the light on the clouds
	float4 CloudWeather;
	float4 CloudFlash;      // lightning inside the clouds: its position, w its strength now
	// the high clouds (the sky's pass, HighClouds): x cirrus, y altocumulus, z the altocumulus'
	// form (0 floccus: scattered tufts, 1 stratiformis: a sheet of cells)
	float4 CloudHigh;
	// A weather front (UpdateCloudBuffer): the old weather, still ahead of it (the fields above
	// are the new one, behind it): its cover, base, thickness, shadow share; its stratus, storm,
	// density, light; its cirrus, altocumulus, their form. CloudFront: the wind's direction (xy),
	// the front's position along it (z: the new weather where dot(xz, wind) < z), the blend's
	// half width (w; 0: no front).
	float4 CloudFromShape;
	float4 CloudFromWeather;
	float4 CloudFromHigh;
	float4 CloudFront;
	// Dynamic global illumination (RenderSettings::dynamicGI, DiligentGI): the bounce map's
	// corner x, z, 1 / its size, w: 0 off, 1 Low, 2 High, 3 Ultra; GIParams: x the bounce's strength
	float4 GIRegion;
	float4 GIParams; // (y, z: CloudDrift's)
	// the clouds' own light (SunState::cloudDirection: the true sun until it is 4 degrees below
	// the horizon, then the moon): its direction (w: 1), its colour; the ground's cloud shadows
	// keep CloudSun
	float4 CloudLightDir;
	float4 CloudLightColour;
	// the cumulonimbus' life (StormStage): x 0 none to 1 grown, y 1 growing, 0 decaying, z and w
	// the storm layer's base and thickness
	float4 CloudStorm;
	// the clouds in the water's mirror (WaterCloudsAlong; RenderSettings::cloudReflections, the
	// sky renderer's g_cloudReflect): the rings' cloud colour lit by the sun (rgb, for its
	// forward scattering) and the cover they were greyed by (w); the true sun (xyz) and the cloud
	// colour's share of the sky's own (w); CloudLightColour.w: 1 on
	float4 CloudReflSun;
	float4 CloudReflDir;
	// the night's lights (Ultra's emitter lights, the window pools; RenderSettings::nightLightDistance):
	// LightRegion the lights' own grid (giLightGrid): its corner x, z, 1 / its size (w: the cloud cover's
	// unevenness, CloudCover's banks: 1 the plain strength, WeatherBanksFor); LightFade the
	// point the camera looks at (x, z), where the lights begin to fade (z) and are gone (w)
	float4 LightRegion;
	float4 LightFade;
	// the sunlight under the clouds as a map (cloudShadowMap, CloudShadow): the point it lies around
	// (xy, less the clouds' drift), z: 1 to be read, 0 not drawn (worked out at every point instead),
	// -1 no cloud anywhere; w: 1 through the clouds as drawn, 0 by the cover alone (Cloud quality Low, Medium)
	float4 CloudMap;
	// the wind with height: how far the high clouds have drifted (xy, world units), by their own wind,
	// 25 degrees to the right of the low one and faster; how far a low cloud leans downwind (zw,
	// units a unit of height over its base)
	float4 CloudAloft;
	// the clouds' layers (the user, 2026-12-26: all clouds at one height): x how far the kinds of cloud
	// with low tops, the flocks, are lifted off the common base (a share of the layer's thickness:
	// CloudDensity, a second level of cloud inside the layer); y the middle layer's height (the
	// altocumulus': 800, lower as a sheet closes ahead of rain); z the grey middle sheet ahead of rain
	// (altostratus, 0-1: HighClouds); w: 1 the clouds are drawn for a camera above them too
	// (RenderSettings::cloudsFromAbove)
	float4 CloudLayers;
	// the scene's depth to a distance (PS_CloudsOver: where the land ends the clouds' march): the
	// projection's m33 and m43
	float4 CloudView;
};
// how far the low clouds have drifted (world units, x and z): (6, 2) a second without the lobby's
// wind (Wind.h), else along it by its mean speed (UpdateCloudBuffer)
float2 CloudDrift() { return GIParams.yz; }
SamplerState cloudNoiseSampler; // wrapping, linear
SamplerState skyOccSampler;     // clamped, linear
Texture2D cloudCoverMap; // the clouds' cover by kind and their tops (CloudCover)
Texture2D cloudNoise;   // r: the base layer, g: the detail, b: cells for the clouds' edges, a: the high clouds' smooth noise (tiling)
Texture2D skyOccTexture; // r: how much of the sky the ground sees, g: the ground's height, b: the casters' top
// the bounce map (DiligentGI): rgb the light leaving the ground, the roofs and the units seen
// from above (before the colour grade), a the height it leaves from; mips down to 1 x 1
Texture2D giTexture;
// the light the models give off seen from above (DiligentGI: their emissive maps', lit windows
// at night), over the bounce map's square; mips
Texture2D giEmitTexture;
// Ultra's lights of the emissive maps (ShadowEnvironment::giLights, giLightGrid): per light its
// position and radius, its colour and softening (about its size squared), the way it faces and
// how much it faces that way (0: all round, a fire; 1: a window); the grid over the bounce map's
// square, per cell the count and the lights reaching it
StructuredBuffer<float4> giLights;
StructuredBuffer<uint> giLightGrid;
static const int GI_LIGHT_CELLS = 32, GI_CELL_SLOTS = 32;

// The weather at a point (CloudAt): the new weather's behind a passing front, the old one's ahead
// of it, blended over the front's width; its edge ragged by a broad noise (lobes up to ~600 units
// ahead or behind), so the change doesn't come as a straight line. cShape, cWeather, cHigh and
// cShadow are CloudShape, CloudWeather, CloudHigh and CloudSunColour.w there.
static float4 cShape, cWeather, cHigh;
static float cShadow;

float CloudFrontBlend(float2 xz)
{
	float2 f = xz - CloudFront.xy * CloudFront.z; // (the edge's pattern travels with the front)
	float n = cloudNoise.SampleLevel(cloudNoiseSampler, f * (CloudScale.x * 0.35) + float2(0.71, 0.29), 1).r
		+ 0.5 * cloudNoise.SampleLevel(cloudNoiseSampler, f * (CloudScale.x * 1.3) + float2(0.13, 0.57), 1).g;
	float d = CloudFront.z - dot(xz, CloudFront.xy) + (n - 0.76) * 1600;
	return smoothstep(-CloudFront.w, CloudFront.w, d);
}

void CloudAt(float2 xz)
{
	cShape = CloudShape;
	cWeather = CloudWeather;
	cHigh = CloudHigh;
	cShadow = CloudSunColour.w;
	if (CloudFront.w > 0) {
		float t = CloudFrontBlend(xz);
		cShape = lerp(float4(CloudFromShape.x, CloudShape.y, CloudFromShape.yz), CloudShape, t);
		cWeather = lerp(CloudFromWeather, CloudWeather, t);
		cHigh = lerp(CloudFromHigh, CloudHigh, t);
		cShadow = lerp(CloudFromShape.w, CloudSunColour.w, t);
	}
}

// How cloudy the sky is above a point of the map (0-1; CloudAt(xz) first): two noise layers drifting with the wind
// (the broad one mostly), ramped softly around the cover. The volumetric clouds take it as their
// coverage, the 3D shape giving the detail (a sharp, detailed cover made thin columns as tall as
// the layer); the ground shadows and the light shafts take the same, so they match the clouds.
// (2026-12-22, the user: "add more cloud variety. Some clouds are long streaks, some are more round,
// some are consisting of a lot of small clouds, some are huge") The broad layer is the cover map
// (CreateCloudResources): 9 km of it with the kinds by region, streets along the wind, flocks of small
// puffs, round cumulus, huge heaps, and how high each one's top reaches (cTop); two such skies (rg,
// ba), one going over into the other with the sky's style (CloudHigh.w). One look at it, as the plain
// noise took: the same kinds worked out here point by point doubled the clouds' time.
static float cTop = 0.75;
float CloudCover(float2 xz, float lod)
{
	const float2 dp = xz - CloudDrift(), axis = float2(sin(GIParams.w), cos(GIParams.w)); // (the wind's way when the game began)
	const float4 m = cloudCoverMap.SampleLevel(cloudNoiseSampler, float2(dot(dp, axis), dot(dp, float2(-axis.y, axis.x))) / 9000, max(lod - 0.6, 0));
	const float style = smoothstep(0.25, 0.75, CloudHigh.w);
	cTop = lerp(m.g, m.a, style);
	// (halfway the two average: their contrast kept)
	float b = 0.516 + (lerp(m.r, m.b, style) - 0.516) / sqrt(style * style + (1 - style) * (1 - style));
	float d = cloudNoise.SampleLevel(cloudNoiseSampler, xz * CloudScale.y + CloudWind.zw, lod).g;
	float n = b * 0.85 + d * 0.15;
	// Above a cover of 0.62 the ramp would be 1 everywhere (a uniform deck without relief): it
	// stays at 0.62's, and the cover beyond lifts a floor under it instead, so an overcast keeps
	// thinner and thicker parts. No cover: none at all (the soft ramp would leave the noise's
	// highest peaks).
	// Banks and gaps (2026-12-29, the user: "It would be more realistic if the cloud cover was not
	// uniform"): the weather's cover was one number for the whole sky, half cloudy the same out to
	// the horizon. A broad noise (32 km a tile, features of about 8 and 3 km, drifting with the clouds) raises and
	// lowers it by region, around the weather's own as the mean: fuller banks here, nearly open sky
	// there. (First at 25 km and stronger: the clouds are drawn out to about 6 km, so the whole sky sat
	// in one gap, empty, or in one bank.) In proportion to a thin cover (no banks out of a clear sky), none from a cover of 0.8 (rain, snow
	// and every overcast are exactly as before: closed, no rain out of gaps); by the spell's own strength (LightRegion.w, WeatherBanksFor:
	// some skies even, some banked); none in a fog's sheet or
	// a storm, which stay what the weather says. The ground shadows take this function too.
	float amount = cShape.x;
	{
		const float2 bp = dp / 32000;
		const float bank = cloudNoise.SampleLevel(cloudNoiseSampler, bp + float2(0.37, 0.81), 2).a * 0.65
			+ cloudNoise.SampleLevel(cloudNoiseSampler, bp * 2.9 + float2(0.12, 0.45), 2).a * 0.35;
		amount = saturate(amount + (smoothstep(0.15, 0.85, bank) - 0.5) * 2 * min(0.18, amount * 0.45) * LightRegion.w * (1 - smoothstep(0.62, 0.8, amount))
			* (1 - saturate((cWeather.x - 0.6) * 4)) * (1 - saturate(cWeather.y * 2)));
	}
	float cover = min(amount, 0.62);
	float c = saturate((n - (1 - cover) + cShape.y) / (2.5 * cShape.y)) * saturate(amount * 12);
	// (a fog's sheet, stratus over 0.75, stays even)
	return lerp(c, 1, saturate((amount - 0.62) / 0.38) * lerp(0.45, 0.85, saturate((cWeather.x - 0.75) * 6.7)));
}

// A storm's cumulonimbus (CloudWeather.y): a few huge cells of a much broader noise of their
// own, about one per 3 km square, each about a kilometre across; the noise's value there, 0.65
// and over a tower's core. lod: the cumulus cover's mip level (this noise is coarser).
float StormCell(float2 xz, float lod)
{
	return cloudNoise.SampleLevel(cloudNoiseSampler, xz * (CloudScale.x * 0.12) + CloudWind.xy + float2(0.53, 0.19), max(lod - 2, 0)).r;
}

// x: the towers (h: the height in the layer, 0-1; a little wider at the middle, narrower up,
// their sides bulging by a noise that changes with the height: billows, not a cylinder), y: the
// anvils' reach (wider than the towers, carried downwind with height)
// widen: the cell threshold lowered (wider towers: a growing tower's head, a dying one's spread)
float2 StormCells(float2 xz, float h, float lod, float widen)
{
	float n = StormCell(xz, lod);
	float bulge = cloudNoise.SampleLevel(cloudNoiseSampler, xz / 3000 + float2(h * 0.09, h * 0.05), max(lod - 1, 0)).g - 0.5;
	float tower = saturate((n - (0.65 + 0.015 * h - 0.02 * sin(saturate(h) * 3.14159) + bulge * 0.06 - widen)) / 0.12);
	float a = StormCell(xz - CloudFront.xy * (saturate(h - 0.7) * 2500), lod);
	return float2(tower, saturate((a - 0.625) / 0.05)); // only the strong cells' anvils
}

// The cumulonimbus' stage now (CloudStorm; the play test of 2026-11-17: they came and went as a
// spiky mess, the towers fading in and out at their full height). Growing: a low heap that
// shoots up, its head swelling wider than the stem (a rising thermal's cap), the anvil spreading
// only once it has reached the top. Decaying: the anvil thinning out first, the tower sinking
// and spreading flat, then gone. x: the height the towers reach (a share of the storm layer), y:
// how much of them stands, z: the anvils' share, w: the spread (decaying), 1 growing in .y's sign
float4 StormStage()
{
	float life = CloudStorm.x;
	if (CloudStorm.y > 0.5)
		return float4(lerp(0.12, 1.0, smoothstep(0.0, 0.75, life)), smoothstep(0.0, 0.08, life), smoothstep(0.7, 1.0, life), 0);
	return float4(lerp(0.22, 1.0, smoothstep(0.1, 0.85, life)), smoothstep(0.0, 0.3, life), smoothstep(0.4, 0.9, life), 1 - life);
}

// where the towers stand: growing, where the storm's weather has come (behind its front);
// decaying, wherever they are (the front took the storm's weather away, they melt after it)
float StormRegion(float storm)
{
	return CloudStorm.y > 0.5 && CloudStorm.y < 1.5 ? saturate(storm * 2.5) : 1; // (y 2: steady, or the test hook's: anywhere)
}

// The sunlight under the clouds, where the sun's rays cross the cloud layer (CloudPlane): one map for
// all that the clouds shade (terrain, models, water, waterfalls, the bounce map, the light shafts),
// drawn by the sky renderer (PS_CloudShadowMap). x: the light left, y: how broken the sky is there
// (the light shafts'). Two squares around the camera, 4 km at 4 units a texel and 16 km at 16. It
// moves with the clouds' drift and wraps round (a place's texel stays the same as the camera moves),
// so it is drawn a strip a frame: the outer part, where strips may not have come round yet, is not read.
Texture2DArray<float2> cloudShadowMap;
static const float CLOUD_MAP_NEAR = 4096, CLOUD_MAP_FAR = 16384;

// Where the sun's ray through a point crosses the cloud layer's middle
float2 CloudPlane(float3 p)
{
	float h = CloudShape.z + CloudShape.w * 0.35;
	return p.xz + CloudSun.xz * (max(h - p.y, 0) / max(CloudSun.y, 0.2));
}

// How broken the sky is under the weather at hand (CloudAt first)
float CloudsBroken()
{
	return smoothstep(0.08, 0.35, cShape.x) * (1 - smoothstep(0.8, 0.97, cShape.x));
}

// The light left there by the cover alone, a little blurred (the clouds' depth softens their
// shadows' edges)
float CloudCoverLight(float2 xz)
{
	CloudAt(xz);
	// the clouds form only where the cover is well over half (the 3D shape cuts the rest): as
	// much shadow, so the sun reaches the ground between broken clouds (an overcast's cover is
	// over 0.75 everywhere: shadow all over)
	// (from a cover of 0.55 to 0.8 back to the plain cover: an overcast shades evenly)
	float cc = CloudCover(xz, 1.5);
	float c = lerp(smoothstep(0.35, 0.75, cc), cc, saturate((cShape.x - 0.55) / 0.25));
	c = lerp(c, saturate(cc * 1.4), cWeather.y); // the storm's low deck: its thin parts shade too
	if (CloudStorm.x > 0) { // the towers and anvils as they stand now (StormStage)
		float4 st = StormStage();
		float2 cb = StormCells(xz, 0.9, 1.5, st.w * 0.05);
		c = max(c, max(cb.x, cb.y * 0.75 * st.z) * st.y * StormRegion(cWeather.y));
	}
	return 1 - cShadow * c;
}

// The sunlight under the clouds at a point of their layer (CloudPlane): the map's, or worked out here
// where there is none
float2 CloudShadowAt(float2 xz)
{
	if (CloudMap.z < 0)
		return float2(1, 0);
	const float2 at = xz - CloudDrift(), d = abs(at - CloudMap.xy);
	const float away = max(d.x, d.y);
	[branch] if (CloudMap.z == 0 || away > CLOUD_MAP_FAR * 0.46) {
		const float light = CloudCoverLight(xz);
		return float2(light, CloudsBroken());
	}
	float2 r = 0;
	const float toFar = smoothstep(CLOUD_MAP_NEAR * 0.32, CLOUD_MAP_NEAR * 0.38, away);
	if (toFar < 1)
		r = cloudShadowMap.SampleLevel(cloudNoiseSampler, float3(at / CLOUD_MAP_NEAR, 0), 0);
	if (toFar > 0)
		r = lerp(r, cloudShadowMap.SampleLevel(cloudNoiseSampler, float3(at / CLOUD_MAP_FAR, 1), 0), toFar);
	return r;
}

// The light the clouds leave at a point
float CloudShadow(float3 p)
{
	return CloudShadowAt(CloudPlane(p)).x;
}

// How much of the sky a point sees (0-1). Ground: the map's value. Models (model true): from
// the ground's value at their foot up to all of the sky at the top of what stands there, or 8
// units above the ground. Towards the map's edge (beyond the camera's surroundings) its detail
// fades over the outer 40% into the local mean (mip 5: about 35 units around), and beyond the
// edge, over as far again, into the mean of the whole map (the last mip): no square around the
// camera's target (a constant there made the open ground inside lighter than outside).
float SkyVisibility(float3 p, bool model)
{
	if (SkyOccRegion.w == 0)
		return 1;
	float2 uv = (p.xz - SkyOccRegion.xy) * SkyOccRegion.z;
	float4 s = skyOccTexture.SampleLevel(skyOccSampler, uv, 0);
	float2 e2 = abs(uv - 0.5) * 2;
	float e = max(e2.x, e2.y);
	float r = s.r;
	if (e > 0.6) {
		float local = skyOccTexture.SampleLevel(skyOccSampler, uv, 5).r;
		float mean = skyOccTexture.SampleLevel(skyOccSampler, float2(0.5, 0.5), 9).r;
		r = lerp(r, lerp(local, mean, smoothstep(1, 2, e)), smoothstep(0.6, 1, e));
	}
	if (model) // (the heights only inside the map)
		r = lerp(r, 1, saturate((p.y - s.g) / max(s.b - s.g, 8)) * (1 - smoothstep(0.9, 1.1, e)));
	return r;
}

// The sky's light on a surface facing n, of mean brightness 1: the colour above, at the
// horizon below that
float3 SkyAmbient(float3 n)
{
	float3 c = lerp(CloudSkyHorizon.rgb, CloudSkyUp.rgb, saturate(n.y * 0.5 + 0.5));
	return c / max(CloudSkyHorizon.w, 0.05);
}

// The light bounced onto a point facing n (DiligentGI; 0 with the dynamic GI off): what the
// surface sees of the ground and the roofs around it, from the bounce map. Its share of the
// view: the half below its horizon ((1 - n.y) / 2, walls and the undersides) and of the half
// above, the sky the terrain and the buildings hide (1 - vis: hollows, the foot of walls). The
// map's light there is averaged over a footprint that grows with the height above what's below
// (the mips) and shifted towards where the surface faces, so a wall takes the colour of the
// meadow in front of it and the ground beside a sunlit wall its roof's. High adds a wider ring.
// Towards the map's edge it fades into the mean of the whole map.
// The light out of the lit windows around (giEmitTexture) onto a point facing n: it falls out
// and down, a pool on the ground about a building, less on the walls and units (which way they
// face from the windows is not known: half); averaged over about 8, 16 and 64 units around
// (mips 2, 3 and 5), the nearer more: bright by the walls, a faint glow over the town. Its own
// building's upper walls and roof little: it fades from 3 to 12 units over the ground (the sky
// light's map's heights)
// Ultra: from the lights where the glowing texels are (giLights): each falls off with the
// square of the distance (softened by its size, faded out by its radius), out of the side its
// texels face (a window into the street, not through its wall) and onto what faces it (a little
// wrapped round), unshadowed
// The night's lights by their distance from the point the camera looks at (LightFade): 1 near,
// easing to 0 over the last 30% of the night light distance (RenderSettings::nightLightDistance).
// A light came on at full strength when the bounce map's square, snapped in 64 unit steps, moved
// over it (the user's play test 18 of 17.9, 2026-12-13: "Moving towards a light makes it pop
// into existance. Please fade in gracefully.")
float NightLightFade(float2 xz)
{
	float2 d = xz - LightFade.xy;
	return 1 - smoothstep(LightFade.z, LightFade.w, sqrt(dot(d, d)));
}

float3 EmitterLight(float3 p, float3 n, float2 uv)
{
	int2 c = int2(floor(uv * GI_LIGHT_CELLS));
	if (any(c < 0) || any(c >= GI_LIGHT_CELLS))
		return float3(0, 0, 0);
	uint base = (uint)(c.y * GI_LIGHT_CELLS + c.x) * GI_CELL_SLOTS;
	uint count = min(giLightGrid[base], (uint)(GI_CELL_SLOTS - 1));
	float3 sum = float3(0, 0, 0);
	for (uint i = 0; i < count; i++) {
		uint k = giLightGrid[base + 1 + i] * 3;
		float4 at = giLights[k];
		float3 d = at.xyz - p;
		float d2 = dot(d, d);
		float r2 = at.w * at.w;
		if (d2 >= r2)
			continue;
		// (faded out by its distance from the point the camera looks at: gone before the lights'
		// grid can drop it, NightLightFade)
		float far = NightLightFade(at.xz);
		if (far <= 0)
			continue;
		float4 colour = giLights[k + 1];
		float4 facing = giLights[k + 2];
		float3 l = d * rsqrt(max(d2, 1e-4));
		float outward = lerp(1, saturate(0.1 - dot(l, facing.xyz) * 0.9), facing.w);
		float onto = saturate(dot(n, l)) * 0.75 + 0.25;
		float fade = 1 - d2 / r2;
		sum += colour.rgb * (outward * onto * fade * fade * far / (d2 + colour.w));
	}
	return sum;
}

float3 WindowLight(float3 p, float3 n, float2 uv)
{
	if (any(uv < 0) || any(uv > 1))
		return float3(0, 0, 0);
	float2 cuv = float2(uv.x, 1 - uv.y); // (drawn from above: v the other way round)
	// Ultra: of the pools only the faint glow over the town (the lights themselves: DirectWindowLight)
	if (GIRegion.w > 2.5)
		return giEmitTexture.SampleLevel(skyOccSampler, cuv, 5).rgb * (0.15 * (0.5 + 0.5 * saturate(n.y)));
	float3 e = giEmitTexture.SampleLevel(skyOccSampler, cuv, 2).rgb * 0.45 + giEmitTexture.SampleLevel(skyOccSampler, cuv, 3).rgb * 0.4
		+ giEmitTexture.SampleLevel(skyOccSampler, cuv, 5).rgb * 0.15;
	float h = 0;
	if (SkyOccRegion.w != 0)
		h = p.y - skyOccTexture.SampleLevel(skyOccSampler, (p.xz - SkyOccRegion.xy) * SkyOccRegion.z, 0).g;
	return e * ((0.5 + 0.5 * saturate(n.y)) * saturate(1 - (h - 3) / 9));
}

// Ultra's lights where the glowing texels are (EmitterLight), times the bounce's strength; 0
// below Ultra. Direct light from a lamp, a window, a fire, as the fire lights: the callers add it
// after the ambient occlusion (the screen's and the material's), which is for the light from the
// open sky and the surroundings; a lamp inside a smithy's bay lights the bay's dark floor
float3 DirectWindowLight(float3 p, float3 n)
{
	if (GIRegion.w < 2.5)
		return float3(0, 0, 0);
	if (LightRegion.z <= 0)
		return float3(0, 0, 0);
	return EmitterLight(p, n, (p.xz - LightRegion.xy) * LightRegion.z) * GIParams.x;
}

float3 BounceLight(float3 p, float3 n, float vis)
{
	if (GIRegion.w == 0)
		return float3(0, 0, 0);
	float2 uv = (p.xz - GIRegion.xy) * GIRegion.z;
	float2 e2 = abs(uv - 0.5) * 2;
	float edge = smoothstep(0.8, 1.0, max(e2.x, e2.y));
	// the windows' pools (below Ultra) and the town's faint glow (Ultra) fade by the night light
	// distance and towards the square's edge, as the bounce does: they had ended at its edge
	// and come on as it stepped over them
	float3 windows = WindowLight(p, n, uv) * (GIParams.x * (1 - edge) * NightLightFade(p.xz));
	float view = saturate(0.5 - 0.5 * n.y) + (1 - vis) * saturate(0.5 + 0.5 * n.y);
	float3 mean = giTexture.SampleLevel(skyOccSampler, float2(0.5, 0.5), 8).rgb;
	float3 b = mean;
	if (edge < 1) {
		float below = giTexture.SampleLevel(skyOccSampler, uv, 2).a;
		float h = clamp(p.y - below, 0, 80);
		float texels = 1 / (GIRegion.z * 256); // world units per texel (GI_SIZE)
		float lod = clamp(log2((5 + h) / texels), 1, 6);
		float2 shift = n.xz * ((3 + 0.7 * h) * GIRegion.z);
		float3 nearL = giTexture.SampleLevel(skyOccSampler, uv + shift, lod).rgb;
		b = nearL;
		if (GIRegion.w > 1.5) {
			float3 farL = giTexture.SampleLevel(skyOccSampler, uv + shift * 3, lod + 2).rgb;
			b = lerp(nearL, farL, 0.35);
		}
		b = lerp(b, mean, edge);
	}
	return b * (view * GIParams.x) + windows;
}
)---";

// The sky light's map from the terrain's heights and the casters seen from above
static const char skyOccShaderCode[] = R"---(
Texture2D<float> heightTexture; // the terrain's vertex heights
Texture2D<float> skyDepth;      // the static shadow casters from straight above
SamplerState heightSampler;
SamplerState depthSampler;

struct VS_OUTPUT
{
	float4 Pos : SV_POSITION;
};

VS_OUTPUT VS(uint id : SV_VertexID)
{
	VS_OUTPUT o;
	float2 p = float2((id << 1) & 2, id & 2) * 2 - 1;
	o.Pos = float4(p, 0, 1);
	return o;
}

float GroundHeight(float2 xz)
{
	float2 g = xz / 5 + SkyOccTerrain.z;
	return heightTexture.SampleLevel(heightSampler, (g + 0.5) / SkyOccTerrain.xy, 0);
}

// the ground, or the top of a caster on it
float TopHeight(float2 xz)
{
	float h = GroundHeight(xz);
	float2 duv = (xz - SkyOccRegion.xy) * SkyOccRegion.z;
	duv.y = 1 - duv.y;
	if (all(duv >= 0) && all(duv <= 1)) {
		float d = skyDepth.SampleLevel(depthSampler, duv, 0);
		if (d < 1)
			h = max(h, SkyOccTerrain.w - d * SkyOccLight.w);
	}
	return h;
}

// Per texel: the horizon in 16 directions out to ~46 units (steps growing by half each time),
// the sky above it cosine-weighted for a level surface: cos^2 of the horizon's elevation
float4 PS(VS_OUTPUT input) : SV_Target
{
	float2 uv = input.Pos.xy / 512; // ShadowEnvironment::SKY_OCC_SIZE
	float2 xz = SkyOccRegion.xy + uv / SkyOccRegion.z;
	float ground = GroundHeight(xz);
	float top = TopHeight(xz);
	float h0 = ground + 0.4;
	float vis = 0;
	[loop] for (int k = 0; k < 16; k++) {
		float a = (k + 0.5) * 0.39269908;
		float2 dir = float2(cos(a), sin(a));
		float horizon = 0;
		float r = 0.7;
		[loop] for (int s = 0; s < 11; s++) {
			horizon = max(horizon, (TopHeight(xz + dir * r) - h0) / r);
			r *= 1.5;
		}
		vis += 1 / (1 + horizon * horizon);
	}
	return float4(vis / 16, ground, top, 1);
}
)---";

namespace {
// tiling gradient noise of period p (lattice cells) at x, y in cells
float Hash(int x, int y, int p, int seed)
{
	x = ((x % p) + p) % p;
	y = ((y % p) + p) % p;
	uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)seed * 2246822519u;
	h = (h ^ (h >> 13)) * 1274126177u;
	h ^= h >> 16;
	return (h & 0xFFFFFF) / (float)0xFFFFFF;
}

float Gradient(float x, float y, int p, int seed)
{
	const int x0 = (int)std::floor(x), y0 = (int)std::floor(y);
	const float fx = x - x0, fy = y - y0;
	auto dotGrid = [&](int ix, int iy) {
		const float a = Hash(ix, iy, p, seed) * 6.2831853f;
		return std::cos(a) * (x - ix) + std::sin(a) * (y - iy);
	};
	auto fade = [](float t) { return t * t * t * (t * (t * 6 - 15) + 10); };
	const float u = fade(fx), v = fade(fy);
	const float a = dotGrid(x0, y0) + (dotGrid(x0 + 1, y0) - dotGrid(x0, y0)) * u;
	const float b = dotGrid(x0, y0 + 1) + (dotGrid(x0 + 1, y0 + 1) - dotGrid(x0, y0 + 1)) * u;
	return a + (b - a) * v; // about -0.7..0.7
}

float Fbm(float u, float v, int basePeriod, int octaves, int seed)
{
	float sum = 0, amp = 0.5f, norm = 0;
	int p = basePeriod;
	for (int o = 0; o < octaves; o++, p *= 2, amp *= 0.5f) {
		sum += amp * Gradient(u * p, v * p, p, seed + o);
		norm += amp;
	}
	return std::clamp(0.5f + sum / norm * 0.9f, 0.0f, 1.0f);
}

// 1 - the distance to the nearest of one random point per cell (tiling), 0-1
float Cells(float u, float v, int p, int seed)
{
	const float x = u * p, y = v * p;
	const int cx = (int)std::floor(x), cy = (int)std::floor(y);
	float best = 2.0f;
	for (int j = -1; j <= 1; j++)
		for (int i = -1; i <= 1; i++) {
			const float px = cx + i + Hash(cx + i, cy + j, p, seed), py = cy + j + Hash(cx + i, cy + j, p, seed + 17);
			best = std::min(best, (px - x) * (px - x) + (py - y) * (py - y));
		}
	return std::clamp(1.0f - std::sqrt(best), 0.0f, 1.0f);
}

// the same with a period of its own along each axis (tiling), its gradients from a table: the cover
// map's million texels took seconds with a sine and a cosine for every corner
float Fbm2(float u, float v, int pu, int pv, int octaves, int seed)
{
	static const std::array<std::array<float, 2>, 256> way = []() {
		std::array<std::array<float, 2>, 256> w{};
		for (int i = 0; i < 256; i++)
			w[i] = { std::cos(i * 6.2831853f / 256), std::sin(i * 6.2831853f / 256) };
		return w;
	}();
	float sum = 0, amp = 0.5f, norm = 0;
	for (int o = 0; o < octaves; o++, pu *= 2, pv *= 2, amp *= 0.5f) {
		const float x = u * pu, y = v * pv;
		// (u and v within 0 to 1, a little over with the streets' bend)
		const int x0 = (int)(x + pu) - pu, y0 = (int)(y + pv) - pv;
		const float fx = x - x0, fy = y - y0;
		auto wrap = [](int i, int p) { return (uint32_t)(i < 0 ? i + p : i >= p ? i - p : i); };
		const uint32_t cx[2] = { wrap(x0, pu), wrap(x0 + 1, pu) }, cy[2] = { wrap(y0, pv), wrap(y0 + 1, pv) };
		auto grad = [&](int i, int j) {
			uint32_t h = cx[i] * 374761393u + cy[j] * 668265263u + (uint32_t)(seed + o) * 2246822519u;
			h = (h ^ (h >> 13)) * 1274126177u;
			const auto& w = way[(h ^ (h >> 16)) & 255];
			return w[0] * (fx - i) + w[1] * (fy - j);
		};
		auto fade = [](float t) { return t * t * t * (t * (t * 6 - 15) + 10); };
		const float a = std::lerp(grad(0, 0), grad(1, 0), fade(fx)), b = std::lerp(grad(0, 1), grad(1, 1), fade(fx));
		sum += amp * std::lerp(a, b, fade(fy));
		norm += amp;
	}
	return std::clamp(0.5f + sum / norm * 0.9f, 0.0f, 1.0f);
}

// Cells with their points worked out once
struct CellMap
{
	int p;
	std::vector<std::array<float, 2>> points;
	CellMap(int period, int seed) : p(period), points((size_t)period * period)
	{
		for (int y = 0; y < p; y++)
			for (int x = 0; x < p; x++)
				points[(size_t)y * p + x] = { Hash(x, y, p, seed), Hash(x, y, p, seed + 17) };
	}
	float at(float u, float v) const
	{
		const float x = u * p, y = v * p;
		const int cx = (int)x, cy = (int)y;
		float best = 2.0f;
		for (int j = -1; j <= 1; j++)
			for (int i = -1; i <= 1; i++) {
				const auto& q = points[(size_t)((cy + j + p) % p) * p + (cx + i + p) % p];
				const float dx = cx + i + q[0] - x, dy = cy + j + q[1] - y;
				best = std::min(best, dx * dx + dy * dy);
			}
		return std::clamp(1.0f - std::sqrt(best), 0.0f, 1.0f);
	}
};

// The clouds' cover map (CloudCover in the shaders): 9 km of sky, tiling, its kinds of cloud by
// region: streets (long rolls along u, the wind), flocks of small puffs, round cumulus and huge
// heaps; the cover in r and b, the clouds' tops (a share of the layer) in g and a, two different
// skies. Every kind's cover brought to the plain noise's mean and spread, so a cover means the same
// everywhere, and the whole gathered in fields and clearings.
void MakeCoverMap(DiligentGfx* gfx)
{
	const uint64_t start = SDL_GetTicksNS();
	constexpr int N = 1024, KINDS = 4;
	std::vector<float> field((size_t)N * N * KINDS); // one sky's kinds
	std::vector<uint16_t> pixels((size_t)N * N * 4);
	auto rows = [&](const std::function<void(int)>& row) {
		const int threads = std::clamp((int)std::thread::hardware_concurrency() / 2, 1, 12);
		std::vector<std::thread> pool;
		for (int t = 0; t < threads; t++)
			pool.emplace_back([&, t]() { for (int y = t; y < N; y += threads) row(y); });
		for (std::thread& t : pool)
			t.join();
	};
	auto step = [](float a, float b, float x) { const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f); return t * t * (3 - 2 * t); };
	for (int sky = 0; sky < 2; sky++) {
		const int s = 211 + sky * 400;
		const CellMap round(36, s + 9), puffs(60, s + 50), heaps(15, s + 80);
		// the broad fields (the kinds' regions, the clearings, the streets' winding) on a grid of every
		// eighth texel, smooth between: they turn over dozens of texels
		constexpr int B = N / 8;
		std::vector<std::array<float, 4>> grid((size_t)B * B);
		for (int y = 0; y < B; y++)
			for (int x = 0; x < B; x++) {
				const float u = (float)x / B, v = (float)y / B;
				grid[(size_t)y * B + x] = { Fbm2(u, v, 3, 3, 3, s + 90), Fbm2(u, v, 3, 3, 3, s + 100), Fbm2(u, v, 5, 5, 3, s + 110), Fbm2(u, v, 5, 5, 2, s + 20) };
			}
		auto broad = [&](int x, int y, int k) {
			const float gx = (x + 0.5f) / 8, gy = (y + 0.5f) / 8;
			const int x0 = (int)gx, y0 = (int)gy, x1 = (x0 + 1) % B, y1 = (y0 + 1) % B;
			const float a = std::lerp(grid[(size_t)y0 * B + x0][k], grid[(size_t)y0 * B + x1][k], gx - x0);
			return std::lerp(a, std::lerp(grid[(size_t)y1 * B + x0][k], grid[(size_t)y1 * B + x1][k], gx - x0), gy - y0);
		};
		rows([&](int y) {
			for (int x = 0; x < N; x++) {
				const float u = (x + 0.5f) / N, v = (y + 0.5f) / N;
				float* f = &field[((size_t)y * N + x) * KINDS];
				f[0] = Fbm2(u, v, 18, 18, 5, s) * 0.7f + round.at(u, v) * 0.3f; // round cumulus, 500 units
				// streets: rolls about 300 units across and a few kilometres long, a little winding and beaded
				const float bend = (broad(x, y, 3) - 0.5f) * 0.03f;
				f[1] = Fbm2(u, v + bend, 4, 30, 2, s + 30) * 0.7f + Fbm2(u, v, 40, 40, 3, s + 40) * 0.3f;
				// flocks: puffs about 150 units apart
				f[2] = puffs.at(u, v) * 0.6f + Fbm2(u, v, 60, 60, 2, s + 60) * 0.3f + Fbm2(u, v, 14, 14, 2, s + 65) * 0.35f; // (gathered in groups)
				f[3] = Fbm2(u, v, 7, 7, 6, s + 70) * 0.75f + heaps.at(u, v) * 0.25f; // heaps over a kilometre across
			}
		});
		float gain[KINDS], mean[KINDS];
		for (int k = 0; k < KINDS; k++) {
			double a = 0, b = 0;
			for (size_t i = k; i < field.size(); i += KINDS) { a += field[i]; b += (double)field[i] * field[i]; }
			a /= (double)N * N;
			mean[k] = (float)a;
			gain[k] = (float)(1.0 / std::sqrt(std::max(b / ((double)N * N) - a * a, 1e-9)));
		}
		rows([&](int y) {
			for (int x = 0; x < N; x++) {
				const float u = (x + 0.5f) / N, v = (y + 0.5f) / N;
				const float* f = &field[((size_t)y * N + x) * KINDS];
				const float a = broad(x, y, 0), b = broad(x, y, 1), c = broad(x, y, 2);
				float w[KINDS];
				w[1] = step(0.50f, 0.68f, a);
				w[2] = step(0.50f, 0.36f, b) * (1 - w[1]);
				w[3] = step(0.51f, 0.65f, b) * (1 - w[1]);
				w[0] = 1 - w[1] - w[2] - w[3];
				float n = 0, norm = 0;
				for (int k = 0; k < KINDS; k++) { n += w[k] * (f[k] - mean[k]) * gain[k]; norm += w[k] * w[k]; }
				n = n / std::sqrt(norm) * 0.093f + (c - 0.5f) * 0.3f; // (fields and clearings)
				const float tv = Fbm2(u, v, 34, 34, 3, s + 120);
				const float plainTop = 0.5f + 0.5f * std::clamp((tv - 0.5f) * 2.6f + 0.5f, 0.0f, 1.0f);
				const float top = w[0] * plainTop + w[1] * (0.45f + 0.35f * plainTop) + w[2] * (0.25f + 0.25f * plainTop) + w[3] * (0.65f + 0.35f * plainTop);
				uint16_t* p = &pixels[((size_t)y * N + x) * 4 + sky * 2];
				p[0] = (uint16_t)std::lround(std::clamp(0.516f + n, 0.0f, 1.0f) * 65535);
				p[1] = (uint16_t)std::lround(std::clamp(top, 0.0f, 1.0f) * 65535);
			}
		});
	}
	auto& env = gfx->shadows;
	TextureDesc desc;
	desc.Name = "Cloud cover map";
	desc.Type = RESOURCE_DIM_TEX_2D;
	desc.Width = desc.Height = N;
	desc.MipLevels = 0;
	desc.Format = TEX_FORMAT_RGBA16_UNORM;
	desc.BindFlags = BIND_SHADER_RESOURCE | BIND_RENDER_TARGET;
	desc.MiscFlags = MISC_TEXTURE_FLAG_GENERATE_MIPS;
	gfx->device->CreateTexture(desc, nullptr, &env.cloudCoverMap);
	if (!env.cloudCoverMap)
		ferr("Diligent: could not create the cloud cover map.");
	TextureSubResData sub{ pixels.data(), (Uint64)N * 8 };
	gfx->ctx->UpdateTexture(env.cloudCoverMap, 0, 0, Box{ 0, (Uint32)N, 0, (Uint32)N }, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	gfx->ctx->GenerateMips(env.cloudCoverMap->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	printf("Cloud cover map made in %.0f ms\n", (SDL_GetTicksNS() - start) / 1e6);
}

// 3D tiling noise for the volumetric clouds' shape (Schneider, "The Real-time Volumetric
// Cloudscapes of Horizon Zero Dawn", SIGGRAPH 2015): gradient noise and Worley cells of
// period p lattice cells in each axis
uint32_t Hash3(int x, int y, int z, int p, uint32_t seed)
{
	x = ((x % p) + p) % p;
	y = ((y % p) + p) % p;
	z = ((z % p) + p) % p;
	uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)z * 3266489917u + seed * 2246822519u;
	h = (h ^ (h >> 13)) * 1274126177u;
	return h ^ (h >> 16);
}

float Gradient3(float x, float y, float z, int p, uint32_t seed)
{
	static const float g[12][3] = { {1,1,0},{-1,1,0},{1,-1,0},{-1,-1,0},{1,0,1},{-1,0,1},{1,0,-1},{-1,0,-1},{0,1,1},{0,-1,1},{0,1,-1},{0,-1,-1} };
	const int x0 = (int)std::floor(x), y0 = (int)std::floor(y), z0 = (int)std::floor(z);
	const float fx = x - x0, fy = y - y0, fz = z - z0;
	auto fade = [](float t) { return t * t * t * (t * (t * 6 - 15) + 10); };
	const float u = fade(fx), v = fade(fy), w = fade(fz);
	float c[2][2][2];
	for (int k = 0; k < 2; k++)
		for (int j = 0; j < 2; j++)
			for (int i = 0; i < 2; i++) {
				const float* gr = g[Hash3(x0 + i, y0 + j, z0 + k, p, seed) % 12];
				c[k][j][i] = gr[0] * (fx - i) + gr[1] * (fy - j) + gr[2] * (fz - k);
			}
	auto lerp = [](float a, float b, float t) { return a + (b - a) * t; };
	const float a = lerp(lerp(c[0][0][0], c[0][0][1], u), lerp(c[0][1][0], c[0][1][1], u), v);
	const float b = lerp(lerp(c[1][0][0], c[1][0][1], u), lerp(c[1][1][0], c[1][1][1], u), v);
	return lerp(a, b, w); // about -1..1
}

// 1 - the distance to the nearest of one random point per cell, 0-1 (billows: high in a cell's middle)
float Worley3(float x, float y, float z, int p, uint32_t seed)
{
	const int cx = (int)std::floor(x), cy = (int)std::floor(y), cz = (int)std::floor(z);
	float best = 3.0f;
	for (int k = -1; k <= 1; k++)
		for (int j = -1; j <= 1; j++)
			for (int i = -1; i <= 1; i++) {
				const uint32_t h = Hash3(cx + i, cy + j, cz + k, p, seed);
				const float px = cx + i + (h & 1023) / 1023.0f, py = cy + j + ((h >> 10) & 1023) / 1023.0f, pz = cz + k + ((h >> 20) & 1023) / 1023.0f;
				best = std::min(best, (px - x) * (px - x) + (py - y) * (py - y) + (pz - z) * (pz - z));
			}
	return std::clamp(1.0f - std::sqrt(best), 0.0f, 1.0f);
}

// three octaves of Worley cells from f cells across, 0.625 / 0.25 / 0.125
float WorleyFbm(float u, float v, float w, int f, uint32_t seed)
{
	return Worley3(u * f, v * f, w * f, f, seed) * 0.625f + Worley3(u * f * 2, v * f * 2, w * f * 2, f * 2, seed + 1) * 0.25f
		+ Worley3(u * f * 4, v * f * 4, w * f * 4, f * 4, seed + 2) * 0.125f;
}

// a 3D RGBA8 texture of n^3 texels with its mip chain (box filtered), from texel(u, v, w, out[4]),
// the slices made on all cores
RefCntAutoPtr<ITexture> Make3D(DiligentGfx* gfx, const char* name, int n, const std::function<void(float, float, float, float*)>& texel)
{
	// (16 bits a channel: the high clouds' altocumulus cells steepen it in narrow smoothsteps, and
	// 8 bits drew its levels as rings, contour lines in the drought's sky, the user's play test 18
	// of 17.9, 2026-12-11: "there is still moire in the cirrus clouds"; as the 2D noise's, play test 17)
	std::vector<uint16_t> level((size_t)n * n * n * 4);
	const unsigned threads = std::max(1u, std::min(16u, std::thread::hardware_concurrency()));
	std::vector<std::thread> pool;
	for (unsigned t = 0; t < threads; t++)
		pool.emplace_back([&, t]() {
			for (int z = (int)t; z < n; z += (int)threads)
				for (int y = 0; y < n; y++)
					for (int x = 0; x < n; x++) {
						float out[4];
						texel((x + 0.5f) / n, (y + 0.5f) / n, (z + 0.5f) / n, out);
						uint16_t* p = &level[(((size_t)z * n + y) * n + x) * 4];
						for (int c = 0; c < 4; c++)
							p[c] = (uint16_t)std::lround(std::clamp(out[c], 0.0f, 1.0f) * 65535);
					}
		});
	for (auto& th : pool)
		th.join();
	int mips = 1;
	while ((n >> mips) >= 1)
		mips++;
	TextureDesc desc;
	desc.Name = name;
	desc.Type = RESOURCE_DIM_TEX_3D;
	desc.Width = desc.Height = desc.Depth = n;
	desc.MipLevels = mips;
	desc.Format = TEX_FORMAT_RGBA16_UNORM;
	desc.BindFlags = BIND_SHADER_RESOURCE;
	desc.Usage = USAGE_IMMUTABLE;
	std::vector<std::vector<uint16_t>> levels;
	levels.push_back(std::move(level));
	for (int m = 1, s = n / 2; m < mips; m++, s /= 2) {
		const std::vector<uint16_t>& src = levels.back();
		const int ss = s * 2;
		std::vector<uint16_t> dst((size_t)s * s * s * 4);
		for (int z = 0; z < s; z++)
			for (int y = 0; y < s; y++)
				for (int x = 0; x < s; x++)
					for (int c = 0; c < 4; c++) {
						uint32_t sum = 0;
						for (int k = 0; k < 8; k++)
							sum += src[((((size_t)(2 * z + (k >> 2))) * ss + (2 * y + ((k >> 1) & 1))) * ss + (2 * x + (k & 1))) * 4 + c];
						dst[(((size_t)z * s + y) * s + x) * 4 + c] = (uint16_t)((sum + 4) / 8);
					}
		levels.push_back(std::move(dst));
	}
	std::vector<TextureSubResData> subs(mips);
	for (int m = 0; m < mips; m++) {
		const Uint64 s = std::max(1, n >> m);
		subs[m] = TextureSubResData{ levels[m].data(), s * 8, s * s * 8 };
	}
	TextureData init{ subs.data(), (Uint32)mips };
	RefCntAutoPtr<ITexture> tex;
	gfx->device->CreateTexture(desc, &init, &tex);
	if (!tex)
		ferr("Diligent: could not create the %s.", name);
	return tex;
}
}

void CreateCloudResources(DiligentGfx* gfx)
{
	auto& env = gfx->shadows;
	IRenderDevice* device = gfx->device;
	// the volumetric clouds' 3D noise: the shape (r: Perlin-Worley, g/b/a: Worley at 4, 8, 16
	// cells) and the erosion's detail (r/g/b: Worley at 4, 8, 16 cells)
	{
		const uint64_t start = SDL_GetTicksNS();
		env.cloudShape = Make3D(gfx, "Cloud shape noise", 64, [](float u, float v, float w, float* out) {
			float perlin = 0, amp = 0.5f, norm = 0;
			for (int o = 0, p = 4; o < 4; o++, p *= 2, amp *= 0.5f) {
				perlin += amp * Gradient3(u * p, v * p, w * p, p, 101 + o);
				norm += amp;
			}
			perlin = std::clamp(0.5f + perlin / norm * 0.9f, 0.0f, 1.0f);
			const float cells = WorleyFbm(u, v, w, 4, 7);
			// Perlin-Worley: the Perlin noise remapped from (cells - 1, 1): billowy, connected
			out[0] = std::clamp((perlin - (cells - 1)) / (2 - cells), 0.0f, 1.0f);
			out[1] = cells;
			out[2] = WorleyFbm(u, v, w, 8, 17);
			out[3] = WorleyFbm(u, v, w, 16, 27);
		});
		env.cloudDetail = Make3D(gfx, "Cloud detail noise", 32, [](float u, float v, float w, float* out) {
			out[0] = WorleyFbm(u, v, w, 2, 37);
			out[1] = WorleyFbm(u, v, w, 4, 47);
			out[2] = WorleyFbm(u, v, w, 8, 57);
			out[3] = 1;
		});
		printf("Cloud 3D noise made in %.0f ms\n", (SDL_GetTicksNS() - start) / 1e6);
	}
	constexpr int N = 256;
	// (16 bits a channel: the high clouds' smoothsteps steepen their noise up to 20 times, and
	// 8 bits drew each of its 256 levels as a ring: concentric contour lines in the cirrus, the
	// user's play test 17 of 17.9, 2026-12-08, in a heatwave's sky)
	std::vector<uint16_t> pixels((size_t)N * N * 4);
	for (int y = 0; y < N; y++)
		for (int x = 0; x < N; x++) {
			const float u = (x + 0.5f) / N, v = (y + 0.5f) / N;
			// the base: billows of a few cells with the cells' rims eating into them
			const float base = Fbm(u, v, 3, 5, 11) * 0.75f + Cells(u, v, 6, 5) * 0.25f;
			const float detail = Fbm(u, v, 8, 4, 41);
			const float cells = Cells(u, v, 8, 77) * 0.65f + Fbm(u, v, 16, 3, 91) * 0.35f;
			// the high clouds' noise: smooth gradient noise of 6 octaves from 4 cells, its contrast
			// stretched (a plain Fbm keeps to 0.35-0.65), for their regions, warps and streaks
			const float high = std::clamp(0.5f + (Fbm(u, v, 4, 6, 123) - 0.5f) * 2.2f, 0.0f, 1.0f);
			uint16_t* p = &pixels[((size_t)y * N + x) * 4];
			p[0] = (uint16_t)std::lround(std::clamp(base, 0.0f, 1.0f) * 65535);
			p[1] = (uint16_t)std::lround(std::clamp(detail, 0.0f, 1.0f) * 65535);
			p[2] = (uint16_t)std::lround(std::clamp(cells, 0.0f, 1.0f) * 65535);
			p[3] = (uint16_t)std::lround(high * 65535);
		}
	TextureDesc desc;
	desc.Name = "Cloud noise";
	desc.Type = RESOURCE_DIM_TEX_2D;
	desc.Width = desc.Height = N;
	desc.MipLevels = 0;
	desc.Format = TEX_FORMAT_RGBA16_UNORM;
	desc.BindFlags = BIND_SHADER_RESOURCE | BIND_RENDER_TARGET;
	desc.MiscFlags = MISC_TEXTURE_FLAG_GENERATE_MIPS;
	device->CreateTexture(desc, nullptr, &env.cloudNoise);
	if (!env.cloudNoise)
		ferr("Diligent: could not create the cloud noise.");
	TextureSubResData sub{ pixels.data(), (Uint64)N * 8 };
	gfx->ctx->UpdateTexture(env.cloudNoise, 0, 0, Box{ 0, (Uint32)N, 0, (Uint32)N }, sub, RESOURCE_STATE_TRANSITION_MODE_TRANSITION, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	gfx->ctx->GenerateMips(env.cloudNoise->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	MakeCoverMap(gfx);

	BufferDesc cb;
	cb.Name = "Clouds";
	cb.Size = 480;
	cb.BindFlags = BIND_UNIFORM_BUFFER;
	cb.Usage = USAGE_DEFAULT; // written with UpdateBuffer, kept between frames (the sky draws first)
	const std::vector<float> zeros(cb.Size / 4, 0.0f); // off until the scene renderer writes it
	BufferData cbData{ zeros.data(), cb.Size };
	device->CreateBuffer(cb, &cbData, &env.cloudBuffer);
	if (!env.cloudBuffer)
		ferr("Diligent: could not create the cloud buffer.");

	// the sunlight under the clouds (CloudShadow), drawn by the sky renderer
	TextureDesc sm;
	sm.Name = "Cloud shadows";
	sm.Type = RESOURCE_DIM_TEX_2D_ARRAY;
	sm.Width = sm.Height = DiligentGfx::ShadowEnvironment::CLOUD_MAP_SIZE;
	sm.ArraySize = 2;
	sm.MipLevels = 1;
	sm.Format = TEX_FORMAT_RG16_UNORM;
	sm.BindFlags = BIND_SHADER_RESOURCE | BIND_RENDER_TARGET;
	device->CreateTexture(sm, nullptr, &env.cloudShadowMap);
	if (!env.cloudShadowMap)
		ferr("Diligent: could not create the clouds' shadow map.");
	for (Uint32 i = 0; i < 2; i++) {
		TextureViewDesc vd;
		vd.Name = "Cloud shadows' square";
		vd.ViewType = TEXTURE_VIEW_RENDER_TARGET;
		vd.TextureDim = RESOURCE_DIM_TEX_2D_ARRAY;
		vd.FirstArraySlice = i;
		vd.NumArraySlices = 1;
		env.cloudShadowMap->CreateView(vd, &env.cloudShadowRtv[i]);
		if (!env.cloudShadowRtv[i])
			ferr("Diligent: could not create the clouds' shadow map's views.");
	}

	// the sky light's map, and the casters from above
	TextureDesc occ;
	occ.Name = "Sky light occlusion";
	occ.Type = RESOURCE_DIM_TEX_2D;
	occ.Width = occ.Height = DiligentGfx::ShadowEnvironment::SKY_OCC_SIZE;
	occ.Format = TEX_FORMAT_RGBA16_FLOAT;
	occ.BindFlags = BIND_SHADER_RESOURCE | BIND_RENDER_TARGET;
	occ.MipLevels = 0; // the full chain (SkyVisibility's means towards the edge), made every frame
	occ.MiscFlags = MISC_TEXTURE_FLAG_GENERATE_MIPS;
	device->CreateTexture(occ, nullptr, &env.skyOcc);
	TextureDesc dd;
	dd.Name = "Sky light casters from above";
	dd.Type = RESOURCE_DIM_TEX_2D;
	dd.Width = dd.Height = DiligentGfx::ShadowEnvironment::SKY_OCC_SIZE * 2;
	dd.Format = TEX_FORMAT_D32_FLOAT;
	dd.BindFlags = BIND_SHADER_RESOURCE | BIND_DEPTH_STENCIL;
	device->CreateTexture(dd, nullptr, &env.skyDepth);
	if (!env.skyOcc || !env.skyDepth)
		ferr("Diligent: could not create the sky light's maps.");
	const float white[4] = { 1, 1, 1, 1 };
	ITextureView* rtv = env.skyOcc->GetDefaultView(TEXTURE_VIEW_RENDER_TARGET);
	gfx->ctx->SetRenderTargets(1, &rtv, nullptr, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	gfx->ctx->ClearRenderTarget(rtv, white, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	gfx->ctx->SetRenderTargets(0, nullptr, nullptr, RESOURCE_STATE_TRANSITION_MODE_NONE);
	gfx->ctx->GenerateMips(env.skyOcc->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));

	const PipelineResourceDesc resources[] = {
		{ SHADER_TYPE_PIXEL, "CloudBuffer", 1, SHADER_RESOURCE_TYPE_CONSTANT_BUFFER, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "skyDepth", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_STATIC },
		{ SHADER_TYPE_PIXEL, "heightTexture", 1, SHADER_RESOURCE_TYPE_TEXTURE_SRV, SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE },
	};
	SamplerDesc linear;
	linear.AddressU = linear.AddressV = linear.AddressW = TEXTURE_ADDRESS_CLAMP;
	SamplerDesc point = linear;
	point.MinFilter = point.MagFilter = point.MipFilter = FILTER_TYPE_POINT;
	const ImmutableSamplerDesc samplers[] = { { SHADER_TYPE_PIXEL, "heightSampler", linear }, { SHADER_TYPE_PIXEL, "depthSampler", point },
		{ SHADER_TYPE_PIXEL, "cloudNoiseSampler", linear }, { SHADER_TYPE_PIXEL, "skyOccSampler", linear } };
	PipelineResourceSignatureDesc sig;
	sig.Name = "Sky light occlusion";
	sig.Resources = resources;
	sig.NumResources = (Uint32)std::size(resources);
	sig.ImmutableSamplers = samplers;
	sig.NumImmutableSamplers = (Uint32)std::size(samplers);
	device->CreatePipelineResourceSignature(sig, &env.skyOccSignature);
	if (!env.skyOccSignature)
		ferr("Diligent: could not create the sky light occlusion signature.");
	env.skyOccSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "CloudBuffer")->Set(env.cloudBuffer);
	env.skyOccSignature->GetStaticVariableByName(SHADER_TYPE_PIXEL, "skyDepth")->Set(env.skyDepth->GetDefaultView(TEXTURE_VIEW_SHADER_RESOURCE));
	const std::string source = std::string(g_cloudShaderCode) + skyOccShaderCode;
	auto shader = [&](SHADER_TYPE type, const char* entry) {
		ShaderCreateInfo sci;
		sci.SourceLanguage = SHADER_SOURCE_LANGUAGE_HLSL;
		sci.Source = source.c_str();
		sci.SourceLength = source.size();
		sci.EntryPoint = entry;
		sci.Desc.ShaderType = type;
		sci.Desc.Name = "Sky light occlusion";
		RefCntAutoPtr<IShader> s;
		LoadingCompilingShader(entry); // (the loading screen)
		ShaderCache::CreateShader(device, sci, &s);
		if (!s)
			ferr("Diligent: failed to compile the sky light occlusion shader %s", entry);
		return s;
	};
	RefCntAutoPtr<IShader> vs = shader(SHADER_TYPE_VERTEX, "VS"), ps = shader(SHADER_TYPE_PIXEL, "PS");
	GraphicsPipelineStateCreateInfo ci;
	ci.PSODesc.Name = "Sky light occlusion";
	ci.PSODesc.PipelineType = PIPELINE_TYPE_GRAPHICS;
	auto& gp = ci.GraphicsPipeline;
	gp.NumRenderTargets = 1;
	gp.RTVFormats[0] = TEX_FORMAT_RGBA16_FLOAT;
	gp.DSVFormat = TEX_FORMAT_UNKNOWN;
	gp.PrimitiveTopology = PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	gp.RasterizerDesc.CullMode = CULL_MODE_NONE;
	gp.DepthStencilDesc.DepthEnable = False;
	gp.DepthStencilDesc.DepthWriteEnable = False;
	ci.pVS = vs;
	ci.pPS = ps;
	IPipelineResourceSignature* sigs[] = { env.skyOccSignature };
	ci.ppResourceSignatures = sigs;
	ci.ResourceSignaturesCount = 1;
	ShaderCache::CreateGraphicsPipeline(device, ci, &env.skyOccPipeline);
	if (!env.skyOccPipeline)
		ferr("Diligent: could not create the sky light occlusion pipeline.");
}

// The cloud presets per weather (in the order of the seasons' weather, EnvWeather: clear,
// cloudy, rain, heavy rain, thunderstorm, fog, snow, blizzard, heatwave, drought, and the climates'
// own: showers, sleet, a gale, which had borrowed the rain's, the snow's and the cloudy day's)
const CloudPreset g_cloudPresets[CLOUD_WEATHER_COUNT] = {
	//  cover  base  thick  stratus storm density shadow light  cirrus alto  alto's sheet
	{ 0.00f, 245, 120, 0.0f, 0.0f, 1.0f, 0.55f, 1.00f, 0.0f, 0.0f, 0.0f }, // clear: none at all
	{ 0.55f, 230, 150, 0.1f, 0.0f, 1.0f, 0.62f, 1.00f, 0.50f, 0.30f, 0.0f }, // cloudy: broken cumulus; cirrus and altocumulus above in some skies (highCirrus)
	{ 0.80f, 205, 200, 0.45f, 0.15f, 1.3f, 0.78f, 0.88f, 0.0f, 0.0f, 0.0f }, // rain: low, grey, flatter
	{ 0.90f, 195, 260, 0.55f, 0.35f, 1.15f, 0.85f, 0.72f, 0.0f, 0.0f, 0.0f }, // heavy rain: nimbostratus
	// thunderstorm: cumulonimbus (StormCells: towers to the top, flat anvils spreading under it,
	// dark bases) over ragged low clouds
	{ 0.60f, 170, 1300, 0.05f, 1.0f, 1.8f, 0.88f, 0.72f, 0.0f, 0.0f, 0.0f },
	{ 0.90f, 200, 70, 0.9f, 0.0f, 1.2f, 0.70f, 1.1f, 0.0f, 0.0f, 0.0f }, // fog: a low flat sheet
	{ 0.85f, 210, 180, 0.60f, 0.10f, 1.1f, 0.72f, 1.22f, 0.0f, 0.0f, 0.0f }, // snow: pale overcast
	{ 0.93f, 190, 240, 0.70f, 0.30f, 1.1f, 0.82f, 0.78f, 0.0f, 0.0f, 0.0f }, // blizzard
	{ 0.00f, 265, 100, 0.0f, 0.0f, 0.8f, 0.50f, 1.05f, 0.48f, 0.28f, 0.0f }, // heatwave: cirrus, altocumulus floccus
	{ 0.00f, 260, 110, 0.0f, 0.0f, 0.8f, 0.50f, 1.05f, 0.45f, 0.70f, 1.0f }, // drought: altocumulus stratiformis, some cirrus
	{ 0.55f, 215, 260, 0.10f, 0.0f, 1.25f, 0.74f, 0.92f, 0.35f, 0.15f, 0.0f }, // showers: tall heaps with dark bases, blue between
	{ 0.87f, 190, 210, 0.65f, 0.10f, 1.2f, 0.78f, 0.95f, 0.0f, 0.0f, 0.0f }, // sleet: a low wet deck, darker than the snow's
	{ 0.55f, 190, 125, 0.25f, 0.0f, 1.15f, 0.68f, 0.88f, 0.45f, 0.10f, 0.0f }, // gale: low torn cloud under streaks of cirrus
};

static float s_cloudBanks = 1.0f; // the cover's unevenness now (LightRegion.w)
static float s_veils = 0.0f; // the veils ahead of the next weather now (EnvironmentView::veils, eased)
// the air behind a rain or a snow (the weather's course, its end): 1 as the dry weather's front sets
// out, gone over three minutes of the game; the cumulus that follow stand taller for it
static float s_afterRain = 0.0f;
static bool stormTestAnywhere = false; // (WKBAI_STORM_LIFE's growing 2)
// the way a weather front comes: the wind's (Wind.h) as it was when the front set out (a veering
// wind doesn't swing a front already on its way)
static Vector3 s_frontDir(WIND_DEFAULT_X, 0.0f, WIND_DEFAULT_Z);
// the clouds' offsets with the lobby's wind (base layer xy, detail zw, in noise UV): its way and
// mean speed integrated, so a change of the wind never jumps them
static double s_cloudUV[4] = {}, s_cloudDrift[2] = {}, s_aloftDrift[2] = {}; // (the high clouds': CloudAloft)
void CloudDriftNow(double out[2])
{
	out[0] = s_cloudDrift[0];
	out[1] = s_cloudDrift[1];
}
static float s_cloudTime = -1.0f;
constexpr float ALOFT_TURN = 0.4363f; // (25 degrees, as HighClouds' wind)
// the cover map's streets lie along the wind as it was when the game began (kept: turning it with the
// wind would swing the whole sky round)
static float s_streetAngle = 0.0f;
float g_cloudReflect[8] = {};
bool g_cloudReflectOn = false;

void UpdateCloudBuffer(DiligentGfx* gfx, const Camera& camera, const Vector3& sunDirection, uint32_t sunColour)
{
	auto& env = gfx->shadows;
	if (!env.cloudBuffer)
		return;
	const RenderSettings& rs = g_renderSettings;
	const float time = env.time;
	const Vector3 sun = sunDirection.normal();
	env.sunDirection = sun;
	// wind: the base layer drifts at 6 units a second, the detail a little faster and across
	constexpr float BASE_SCALE = 1.0f / 1500.0f, DETAIL_SCALE = 1.0f / 420.0f;
	auto wrap = [](float v) { return v - std::floor(v); };
	const float r = ((sunColour >> 16) & 255) / 255.0f, g = ((sunColour >> 8) & 255) / 255.0f, b = (sunColour & 255) / 255.0f;
	env.clouds = rs.dynamicClouds;
	env.cloudShadowsDrawn = true;
	// The weather's preset (RenderSettings::cloudWeather: 0 the cover slider's own cumulus, else a
	// weather; with the seasons' weather, its current kind). A change of the kind comes as a front
	// moving in downwind: it starts FRONT_START units upwind of where the camera looks and moves at
	// FRONT_SPEED units a second of game time; behind it the new weather (cloudTo), ahead of it the
	// old (cloudFrom, the weather at the camera when the change came). Its edge is ragged by
	// noise in the shaders (CloudFrontBlend). The weather at the camera (cloudPreset: the sky
	// light, the haze, the lightning) follows the front's passing. Other changes (the cover
	// slider) are approached over about 15 seconds everywhere.
	// Test hook: WKBAI_CLOUD_FRONT="from,offset,speed" (from: a cloudWeather 1-10) starts a front
	// from that weather to the setting's at the first frame, offset units downwind of the camera's
	// point (negative: still upwind), moving at speed units a second (0: held there).
	{
		// (the user's play test: the rain came long before its clouds; a front now arrives in
		// about 6 seconds and the rain, snow and lightning wait for it, g_cloudFrontArrival)
		constexpr float FRONT_START = 1100, FRONT_HALF_WIDTH = 350;
		static float frontSpeed = 120;
		if (!env.frontActive)
			s_frontDir = g_wind.on ? g_wind.dir : Vector3(WIND_DEFAULT_X, 0.0f, WIND_DEFAULT_Z);
		const Vector3 wind = s_frontDir; // (as the clouds' drift: (6, 2) without the lobby's wind)
		const Vector3 look = camera.position + camera.direction.normal() * 400.0f;
		const float lookAlong = look.dot(wind);
		CloudPreset target = g_cloudPresets[1];
		const bool gameSky = env.cloudGameWeather >= 0;
		target.cover = gameSky ? env.cloudGameCover : rs.cloudCover;
		const int kind = env.cloudWeatherKind >= 0 ? env.cloudWeatherKind : (gameSky ? env.cloudGameWeather : rs.cloudWeather) - 1;
		if (kind >= 0 && kind < CLOUD_WEATHER_COUNT)
			target = g_cloudPresets[kind];
		// the seasons' weather: this spell's own cover (random around the kind's, or the debug
		// panel's); eased in over 15 s like any change of the same weather
		if (env.cloudWeatherKind >= 0 && g_environment.weatherCover >= 0.0f)
			target.cover = g_environment.weatherCover;
		const uint64_t now = SDL_GetTicksNS();
		const float dt = env.cloudPresetTicks != 0 ? std::min((now - env.cloudPresetTicks) / 1e9f, 1.0f) : 0.0f;
		env.cloudPresetTicks = now;
		// what the weather does by itself (a front's way, a storm's growing and melting, the clouds' own
		// flashes) goes by the game's time: it waits while the game is paused and keeps up with a
		// faster game. Real time where there is no game (the menus, the editor); the debug panel's
		// values are eased by real time, seen while paused too
		static float gameTimeWas = -1.0f;
		const bool inGame = env.cloudWeatherKind >= 0 || env.cloudGameWeather >= 0;
		const float gameDt = !inGame || CloudOld(13) ? dt : gameTimeWas >= 0.0f ? std::clamp(time - gameTimeWas, 0.0f, 1.0f) : 0.0f;
		gameTimeWas = time;
		static double weatherClock = 0.0; // (seconds of it)
		weatherClock += gameDt;
		static_assert(sizeof(CloudPreset) == 11 * sizeof(float) && sizeof(env.cloudPreset) == sizeof(CloudPreset), "the presets' fields");
		float* to = &env.cloudTo.cover;
		float* from = &env.cloudFrom.cover;
		float* at = &env.cloudPreset.cover;
		const float* tgt = &target.cover;
		bool firstWeather = false;
		if (env.cloudKindNow == -2) { // the first frame: the weather at once
			firstWeather = true;
			s_streetAngle = std::atan2(wind.x, wind.z);
			memcpy(to, tgt, sizeof(CloudPreset));
			memcpy(from, tgt, sizeof(CloudPreset));
			env.cloudKindNow = kind;
			env.frontActive = false;
			if (const char* test = getenv("WKBAI_CLOUD_FRONT")) {
				int fromKind = 0;
				float offset = 0, speed = 0;
				if (sscanf(test, "%d,%f,%f", &fromKind, &offset, &speed) >= 1 && fromKind >= 1 && fromKind <= CLOUD_WEATHER_COUNT) {
					memcpy(from, &g_cloudPresets[fromKind - 1], sizeof(CloudPreset));
					env.frontActive = true;
					env.frontPos = lookAlong + offset;
					frontSpeed = speed;
				}
			}
		}
		else if (kind != env.cloudKindNow) { // a new weather: a front
			{
				const auto fell = [](int k) { return k == WEATHER_RAIN || k == WEATHER_HEAVY_RAIN || k == WEATHER_SNOW || k == WEATHER_BLIZZARD || k == WEATHER_SLEET || k == WEATHER_THUNDERSTORM; };
				if (fell(env.cloudKindNow) && !fell(kind) && !CloudOld(19))
					s_afterRain = 1.0f;
				else if (fell(kind))
					s_afterRain = 0.0f;
			}
			memcpy(from, at, sizeof(CloudPreset));
			memcpy(to, tgt, sizeof(CloudPreset));
			env.cloudKindNow = kind;
			env.frontActive = true;
			env.frontPos = lookAlong - FRONT_START;
		}
		else {
			const float k = 1.0f - std::exp(-dt / 15.0f);
			for (int i = 0; i < 11; i++)
				to[i] += (tgt[i] - to[i]) * k;
		}
		// how uneven the cover is (CloudCover's banks and gaps): the spell's own (WeatherBanksFor),
		// or the debug panel's, eased like the cover
		{
			const float banks = env.cloudWeatherKind >= 0 ? g_environment.weatherBanks : 1.0f;
			s_cloudBanks = firstWeather ? banks : s_cloudBanks + (banks - s_cloudBanks) * (1.0f - std::exp(-dt / 15.0f));
			// and the veils ahead of the next weather: they come over minutes by themselves; eased for
			// the debug panel's value and for their end (the weather they came ahead of arrives as a
			// front below them: gone at once, the sky cleared for a moment before the rain's deck closed)
			s_afterRain = std::max(0.0f, s_afterRain - gameDt / 180.0f);
			const float veils = env.cloudWeatherKind >= 0 && !CloudOld(19) ? g_environment.veils : 0.0f;
			s_veils = firstWeather ? veils : s_veils + (veils - s_veils) * (1.0f - std::exp(-dt / 12.0f));
		}
		float tCam = 1;
		if (env.frontActive) {
			env.frontPos += frontSpeed * gameDt;
			const float d = env.frontPos - lookAlong;
			const float x = std::clamp((d + FRONT_HALF_WIDTH) / (2 * FRONT_HALF_WIDTH), 0.0f, 1.0f);
			tCam = x * x * (3 - 2 * x);
			if (d > FRONT_START) { // passed: the new weather everywhere
				env.frontActive = false;
				memcpy(from, to, sizeof(CloudPreset));
				tCam = 1;
			}
		}
		for (int i = 0; i < 11; i++)
			at[i] = from[i] + (to[i] - from[i]) * tCam;
		g_cloudFrontArrival = tCam;
		g_cloudFrontArrivalTicks = now;
		// The cumulonimbus' life (the play test of 2026-11-17: a storm's coming and going was a
		// spiky mess, its towers fading in and out at their full height with the front's blend):
		// it follows the storm at the camera over the game's time, growing in about 12 seconds (a low
		// heap shooting up, its head swelling, the anvil spreading last) and decaying in about 15
		// (sinking and spreading flat, the anvil thinning out); at once on the first frame (the
		// play test's next round: 70 and 120 seconds held up quick weather changes)
		// Test hook: WKBAI_STORM_LIFE="life,growing" holds it (0-1; 1 growing, 0 decaying, 2 growing
		// anywhere, not only where the storm's weather is: the towers seen over a cumulus sky).
		{
			const float target = std::clamp(env.cloudPreset.storm, 0.0f, 1.0f);
			// (steady, grown or at a rain's share: the towers stand everywhere, not only where
			// the storm's weather is: the next weather took them away in a blink upwind, where its
			// front starts, before they began to melt at the camera, the play test's next round)
			env.stormSteady = true;
			if (firstWeather)
				env.stormLife = target;
			else if (target > env.stormLife + 1e-4f) {
				env.stormGrowing = true;
				env.stormSteady = false;
				env.stormLife = std::min(target, env.stormLife + gameDt / 12.0f);
			}
			else if (target < env.stormLife - 1e-4f) {
				env.stormGrowing = false;
				env.stormSteady = false;
				env.stormLife = std::max(target, env.stormLife - gameDt / 15.0f);
			}
			if (const char* hold = getenv("WKBAI_STORM_LIFE")) {
				float life = 1, growing = 1;
				if (sscanf(hold, "%f,%f", &life, &growing) >= 1) {
					env.stormLife = std::clamp(life, 0.0f, 1.0f);
					env.stormGrowing = growing >= 0.5f;
					stormTestAnywhere = growing >= 1.5f;
				}
			}
			const DiligentGfx::ShadowEnvironment::CloudPresetState* layer = env.cloudTo.storm > 0.01f ? &env.cloudTo : env.cloudFrom.storm > 0.01f ? &env.cloudFrom : nullptr;
			if (layer) {
				env.stormBase = layer->base;
				env.stormThickness = layer->thickness;
			}
		}
		env.frontHalfWidth = env.frontActive ? FRONT_HALF_WIDTH : 0.0f;
		// lightning inside the storm's clouds (with the seasons' weather, its strikes): flashes
		// every 4 to 14 seconds, flickering out over a quarter of a second
		const float stormNow = env.cloudPreset.storm;
		if (env.cloudFlashOverride >= 0)
			env.cloudFlash[3] = env.cloudFlashOverride;
		else if (stormNow > 0.5f) {
			const float t = (float)weatherClock;
			if (t >= env.cloudFlashNext) {
				const uint32_t r = (uint32_t)(now >> 10) * 2654435761u;
				const float a = (r & 1023) / 1023.0f * 6.2831853f, d = 150.0f + ((r >> 10) & 1023) / 1023.0f * 650.0f;
				const Vector3 at = camera.position + camera.direction.normal() * 400.0f;
				env.cloudFlash[0] = at.x + std::cos(a) * d;
				env.cloudFlash[1] = g_cloudBaseDrawn + 30.0f; // (as the weather's strikes)
				env.cloudFlash[2] = at.z + std::sin(a) * d;
				env.cloudFlashStart = t;
				env.cloudFlashNext = t + 4.0f + ((r >> 20) & 1023) / 1023.0f * 10.0f;
			}
			const float age = t - env.cloudFlashStart;
			env.cloudFlash[3] = age < 0.25f ? (1 - age / 0.25f) * (0.6f + 0.4f * std::abs(std::sin(age * 60.0f))) * stormNow : 0.0f;
		}
		else
			env.cloudFlash[3] = 0.0f;
	}
	// the buffer's weather: the new one (the old one in the front's fields)
	DiligentGfx::ShadowEnvironment::CloudPresetState preset = env.cloudTo, old = env.cloudFrom;
	// The air's humidity within the weather's range (Environment::humidityShift: the season, the
	// dew of the morning, the wet ground against the weather's usual): moist air's clouds denser
	// (less translucent), their base lower (the condensation level), a little more of them; dry
	// air's thinner, higher and fewer. A clear sky stays clear (the user, 2026-12-17: the
	// humidity to drive the clouds' density). And they grow taller in moist air, flatter in dry
	// (up to about a quarter; the cumulonimbus reach the top of the weather anyway), so their bases go
	// greyer and whiter with it (the shader's `deep`; the user, 2026-12-22)
	if (g_environment.active) {
		const float hs = std::clamp(g_environment.humidityShift, -0.3f, 0.3f);
		for (auto* p : { &preset, &old }) {
			p->density *= 1.0f + 0.8f * hs;
			// the heaps' base and height by the air and the hour (EnvironmentView::cloudBase, cloudGrowth):
			// cumulus wholly, a rain's or a snow's sheet hardly (its base is the rain's own; by the
			// humidity a little), a storm's not; held in the debug panel: every low cloud's
			const float heaps = std::clamp((0.5f - p->stratus) / 0.35f, 0.0f, 1.0f) * (1.0f - std::clamp(p->storm * 2.0f, 0.0f, 1.0f)) * (CloudOld(16) ? 0.0f : 1.0f);
			const float byAir = g_environment.weather < 0 ? 0.0f : g_environment.cloudBaseHeld ? 1.0f : heaps;
			const float byHour = g_environment.weather < 0 ? 0.0f : g_environment.cloudGrowthHeld ? 1.0f : heaps;
			if (p->storm < 0.5f) {
				p->thickness *= 1.0f + 0.8f * hs;
				p->thickness *= 1.0f + (g_environment.cloudGrowth - 1.0f) * byHour;
				// (behind a rain the heaps tall and broken in the unstable air: the new weather's only)
				if (p == &preset)
					p->thickness *= 1.0f + 0.35f * s_afterRain * heaps;
			}
			p->base -= 80.0f * hs;
			p->base += (g_environment.cloudBase - p->base) * byAir;
			if (p->cover > 0.0f)
				p->cover = std::clamp(p->cover + 0.35f * hs, 0.0f, 1.0f);
		}
	}
	// the storm's towers on the same base as their weather's low deck (the humidity moved the deck
	// alone, up to 24 units off its towers), and the base overhead for the lightning
	const float stormBase = env.stormBase + (CloudOld(14) ? 0.0f : preset.storm > 0.01f ? preset.base - env.cloudTo.base : old.storm > 0.01f ? old.base - env.cloudFrom.base : 0.0f);
	g_cloudBaseDrawn = CloudOld(14) ? 170.0f : env.stormLife > 0.05f ? stormBase : old.base + (preset.base - old.base) * g_cloudFrontArrival;
	// the sky light's map: around the point the camera looks at, snapped to its texels
	const float size = 2.0f * DiligentGfx::ShadowEnvironment::SKY_OCC_RADIUS;
	const float texel = size / DiligentGfx::ShadowEnvironment::SKY_OCC_SIZE;
	const Vector3 target = camera.position + camera.direction.normal() * (DiligentGfx::ShadowEnvironment::SKY_OCC_RADIUS * 0.7f);
	env.skyOccOrigin[0] = std::round((target.x - size * 0.5f) / texel) * texel;
	env.skyOccOrigin[1] = std::round((target.z - size * 0.5f) / texel) * texel;
	const bool skyOn = rs.skyGI && env.skyOcc && env.terrainHeights;
	// the bounce map (DiligentGI): around the same point, snapped to GI_SNAP so that its mips'
	// texels stay put as the camera moves; with the sky light only
	{
		using Env = DiligentGfx::ShadowEnvironment;
		env.giMode = (skyOn && env.giRadiance && env.giPipeline) ? std::clamp(rs.dynamicGI, 0, 3) : 0;
		env.giOrigin[0] = std::round((target.x - Env::GI_EXTENT * 0.5f) / Env::GI_SNAP) * Env::GI_SNAP;
		env.giOrigin[1] = std::round((target.z - Env::GI_EXTENT * 0.5f) / Env::GI_SNAP) * Env::GI_SNAP;
		// drawn again every few frames, at once when the square moves or the mode changes; the
		// shaders read the map where it was drawn
		const int every = env.giMode >= 2 ? Env::GI_REFRESH_HIGH : Env::GI_REFRESH_LOW;
		env.giRefresh = env.giMode > 0 && (env.giMode != env.giMapMode || env.giOrigin[0] != env.giMapOrigin[0]
			|| env.giOrigin[1] != env.giMapOrigin[1] || ++env.giFrames >= every);
		if (env.giRefresh) {
			env.giFrames = 0;
			env.giMapMode = env.giMode;
			env.giMapOrigin[0] = env.giOrigin[0];
			env.giMapOrigin[1] = env.giOrigin[1];
		}
		if (env.giMode == 0)
			env.giMapMode = 0;
		// The night's lights (RenderSettings::nightLightDistance): full strength out to 70% of the
		// distance from the point the camera looks at, gone at it (NightLightFade). Ultra's lights
		// in their own square around that point, as wide as the distance and a light's reach (24)
		// and a cell more each way, snapped to its cells: at the default (200) about the bounce
		// map's 512 and its cells, the same cost; further, wider cells with more lights each.
		const float reach = std::clamp(rs.nightLightDistance, 100.0f, 600.0f);
		const float cell = std::ceil(2.0f * (reach + 24.0f) / (Env::GI_LIGHT_CELLS - 2));
		env.lightExtent = cell * Env::GI_LIGHT_CELLS;
		env.lightOrigin[0] = std::round((target.x - env.lightExtent * 0.5f) / cell) * cell;
		env.lightOrigin[1] = std::round((target.z - env.lightExtent * 0.5f) / cell) * cell;
		env.lightFade[0] = target.x;
		env.lightFade[1] = target.z;
		env.lightFade[2] = reach * 0.7f;
		env.lightFade[3] = reach;
	}
	const float* up = env.skyLightValid ? env.skyLight[0] : nullptr;
	const float* horizon = env.skyLightValid ? env.skyLight[1] : nullptr;
	const float grey[3] = { 0.62f, 0.68f, 0.75f }, greyH[3] = { 0.7f, 0.74f, 0.78f };
	if (!up) { up = grey; horizon = greyH; }
	// (SkyAmbient's divisor: the sky light's mean brightness, and with wkbai's day and night the
	// moon's share of the night sky's light, SunState::skyLightScale: a moonless night's sky light
	// on the ground, the models and the bounce about half a full moon's; the grade alone had
	// darkened the night, the same whatever the phase, the play test of 2026-11-10)
	const float skyScale = g_environment.active ? std::clamp(g_environment.sun.skyLightScale, 0.2f, 2.0f) : 1.0f;
	const float horizonLum = (0.299f * (up[0] + horizon[0]) * 0.5f + 0.587f * (up[1] + horizon[1]) * 0.5f + 0.114f * (up[2] + horizon[2]) * 0.5f) / skyScale;
	// The high clouds come and go: the game's time in skies of 10 minutes (the change eased over
	// the last 2), each with its own amount of cirrus and altocumulus and its own style (which of
	// the cirrus types, HighTypes, are where). In cloudy weather (and the cover slider's cumulus)
	// about half the skies have none; in the weathers made of high cloud (heatwave, drought) their
	// amount varies. HIGH_CLOUD_SKY: a test hook, a sky's number instead of the time's.
	float highCirrus = 1, highAlto = 1, highStyle = 0.5f;
	{
		auto hash01 = [](uint32_t x) {
			x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16;
			return (x & 0xffffff) / 16777215.0f;
		};
		const bool variable = env.cloudKindNow == WEATHER_CLOUDY || env.cloudKindNow == WEATHER_SHOWERS || env.cloudKindNow == WEATHER_GALE || env.cloudKindNow < 0;
		auto sky = [&](uint32_t s, float* c, float* a, float* st) {
			if (variable) {
				*c = hash01(s * 4 + 1) < 0.45f ? 0.0f : 0.55f + 0.65f * hash01(s * 4 + 2);
				*a = hash01(s * 4 + 3) < 0.6f ? 0.0f : 0.5f + 0.7f * hash01(s * 4 + 4);
			}
			else {
				*c = 0.6f + 0.55f * hash01(s * 4 + 1);
				*a = 0.7f + 0.6f * hash01(s * 4 + 3);
			}
			*st = hash01(s * 4 + 5);
		};
		static const char* fixedSky = getenv("HIGH_CLOUD_SKY");
		const float slots = fixedSky ? (float)atoi(fixedSky) : std::max(time, 0.0f) / 600.0f;
		const uint32_t s0 = (uint32_t)std::floor(slots);
		const float fr = slots - std::floor(slots);
		const float w = fr < 0.8f ? 0.0f : (fr - 0.8f) / 0.2f;
		const float e = w * w * (3 - 2 * w);
		float c0, a0, st0, c1, a1, st1;
		sky(s0, &c0, &a0, &st0);
		sky(s0 + 1, &c1, &a1, &st1);
		highCirrus = c0 + (c1 - c0) * e;
		highAlto = a0 + (a1 - a0) * e;
		highStyle = st0 + (st1 - st0) * e;
	}
	Vector3 lightDir = sun;
	float lightCol[3] = { r, g, b };
	if (g_cloudSunValid) {
		lightDir = g_cloudSunDirection.normal();
		for (int c = 0; c < 3; c++)
			lightCol[c] = ((g_cloudSunColor >> (16 - 8 * c)) & 255) / 255.0f;
		g_cloudSunValid = false; // (set again by the next frame's environment)
	}
	// the lobby's wind (Wind.h): the clouds move along it (the noise sampled against it), at 6.3
	// units a second for the reference speed by its mean (no gusts up there), the detail layer
	// 7.6 a second, 27.5 degrees to the right of it, as the fixed drift's two layers
	float cloudUV[4] = { wrap(time * 6.0f * BASE_SCALE), wrap(time * 2.0f * BASE_SCALE), wrap(time * 7.5f * DETAIL_SCALE), wrap(-time * 1.2f * DETAIL_SCALE) };
	if (g_wind.on) {
		const float dtc = s_cloudTime >= 0.0f ? std::clamp(time - s_cloudTime, 0.0f, 0.5f) : 0.0f;
		const float k = std::min(g_wind.speed, 30.0f) / WIND_REFERENCE_SPEED;
		const float cs = std::cos(-0.4804f), sn = std::sin(-0.4804f);
		const float dx = g_wind.dir.x * cs - g_wind.dir.z * sn, dz = g_wind.dir.x * sn + g_wind.dir.z * cs;
		s_cloudDrift[0] += g_wind.dir.x * 6.3246f * k * dtc;
		s_cloudDrift[1] += g_wind.dir.z * 6.3246f * k * dtc;
		s_cloudUV[0] = -s_cloudDrift[0] * BASE_SCALE;
		s_cloudUV[1] = -s_cloudDrift[1] * BASE_SCALE;
		s_cloudUV[2] -= dx * 7.5954f * k * dtc * DETAIL_SCALE;
		s_cloudUV[3] -= dz * 7.5954f * k * dtc * DETAIL_SCALE;
		for (int i = 0; i < 4; i++) {
			s_cloudUV[i] -= std::floor(s_cloudUV[i]);
			cloudUV[i] = (float)s_cloudUV[i];
		}
	}
	else {
		s_cloudDrift[0] = time * 6.0;
		s_cloudDrift[1] = time * 2.0;
	}
	// the wind with height (CloudAloft): stronger up there and turned to the right of the wind below
	// (the ground's drag turns that to the left, north of the equator); the low clouds lean with it,
	// a gale's half over, a calm's upright
	const Vector3 windWay = g_wind.on ? g_wind.dir : Vector3(WIND_DEFAULT_X, 0.0f, WIND_DEFAULT_Z);
	const float windSpeed = g_wind.on ? std::min(g_wind.speed, 30.0f) : WIND_REFERENCE_SPEED;
	const float lean = CloudOld(17) ? 0.0f : 0.5f * std::clamp(windSpeed / 20.0f, 0.0f, 1.0f);
	{
		const float dtc = s_cloudTime >= 0.0f ? std::clamp(time - s_cloudTime, 0.0f, 0.5f) : 0.0f;
		const float cs = std::cos(ALOFT_TURN), sn = std::sin(ALOFT_TURN);
		const float speed = 6.3246f * (0.5f + 0.5f * windSpeed / WIND_REFERENCE_SPEED); // (never quite still up there)
		s_aloftDrift[0] += (windWay.x * cs + windWay.z * sn) * speed * dtc;
		s_aloftDrift[1] += (windWay.z * cs - windWay.x * sn) * speed * dtc;
	}
	s_cloudTime = time;
	// (test hook WKBAI_CLOUD_REFLECT_TEST: WaterCloudsAlong draws the clouds' cover it finds in false colours)
	static const bool cloudReflectTest = getenv("WKBAI_CLOUD_REFLECT_TEST") != nullptr;
	// the map of the sunlight under the clouds: around what the camera looks at, moved to where the
	// sun's rays to it cross the clouds; read while the sky renderer keeps drawing it
	const auto noCover = [](const auto& w) { return w.cover < 1.5e-4f && w.storm < 1e-3f; };
	env.cloudsNone = noCover(preset) && (!env.frontActive || noCover(old)) && env.stormLife <= 0.0f;
	{
		const float reach = 0.5f * (preset.base + preset.thickness * 0.35f) / std::max(sun.y, 0.2f);
		env.cloudMapCentre[0] = camera.position.x + camera.direction.normal().x * 400.0f + sun.x * reach - (float)s_cloudDrift[0];
		env.cloudMapCentre[1] = camera.position.z + camera.direction.normal().z * 400.0f + sun.z * reach - (float)s_cloudDrift[1];
	}
	// The weather's course in the high clouds (a warm front's: the cirrus thickens, then a middle sheet
	// closes under it and lowers, then the rain's deck comes as the front): the first half of the veils
	// brings the cirrus whatever the sky's own was, the second the altocumulus as a closed sheet, lower,
	// and the grey altostratus over it
	const auto ramp = [](float a, float b, float x) { const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f); return t * t * (3 - 2 * t); };
	const float veilCirrus = 0.95f * ramp(0.0f, 0.5f, s_veils), veilSheet = ramp(0.45f, 1.0f, s_veils);
	float high[2][3];
	{
		const DiligentGfx::ShadowEnvironment::CloudPresetState* both[2] = { &preset, &old };
		for (int i = 0; i < 2; i++) {
			high[i][0] = std::max(std::min(both[i]->cirrus * highCirrus, 1.0f), veilCirrus);
			high[i][1] = std::max(std::min(both[i]->alto * highAlto, 1.0f), veilSheet);
			high[i][2] = both[i]->altoSheet + (1.0f - both[i]->altoSheet) * veilSheet;
		}
	}
	const float cloudMapOn = CloudOld(7) ? 0.0f : env.cloudsNone ? -1.0f : env.cloudMapWhole && gfx->FrameIndex() <= env.cloudMapFrame + 1 ? 1.0f : 0.0f;
	const float data[120] = {
		cloudUV[0], cloudUV[1], cloudUV[2], cloudUV[3],
		std::clamp(preset.cover, 0.0f, 1.0f), 0.22f, preset.base, preset.thickness,
		sun.x, sun.y, sun.z, rs.cloudShadows ? (float)rs.dynamicClouds : 0.0f,
		r, g, b, preset.shadow,
		BASE_SCALE, DETAIL_SCALE, rs.lightShaftStrength * (g_environment.active ? 0.35f + 1.5f * g_environment.humidity : 1.0f), time, // (moist air: stronger)
		up[0], up[1], up[2], std::clamp(rs.terrainFresnel, 0.0f, 1.0f),
		horizon[0], horizon[1], horizon[2], horizonLum,
		env.skyOccOrigin[0], env.skyOccOrigin[1], 1.0f / size, skyOn ? 1.0f : 0.0f,
		0.4f, 0.5f, 0.3f, DiligentGfx::ShadowEnvironment::SKY_OCC_RANGE,
		(float)env.terrainGrid[0], (float)env.terrainGrid[1], (float)env.terrainGrid[2], DiligentGfx::ShadowEnvironment::SKY_OCC_TOP,
		preset.stratus, preset.storm, preset.density, preset.light,
		env.cloudFlash[0], env.cloudFlash[1], env.cloudFlash[2], env.cloudFlash[3],
		high[0][0], high[0][1], high[0][2], highStyle,
		std::clamp(old.cover, 0.0f, 1.0f), old.base, old.thickness, old.shadow,
		old.stratus, old.storm, old.density, old.light,
		high[1][0], high[1][1], high[1][2], highStyle,
		s_frontDir.x, s_frontDir.z, env.frontPos, env.frontHalfWidth,
		env.giMapOrigin[0], env.giMapOrigin[1], 1.0f / DiligentGfx::ShadowEnvironment::GI_EXTENT, (float)env.giMode,
		std::clamp(rs.dynamicGIStrength, 0.0f, 3.0f), (float)s_cloudDrift[0], (float)s_cloudDrift[1], s_streetAngle,
		lightDir.x, lightDir.y, lightDir.z, 1.0f,
		lightCol[0], lightCol[1], lightCol[2], g_cloudReflectOn && rs.cloudReflections ? (cloudReflectTest ? 2.0f : 1.0f) : 0.0f,
		env.stormLife, env.stormGrowing ? (stormTestAnywhere || env.stormSteady ? 2.0f : 1.0f) : 0.0f, stormBase, env.stormThickness,
		g_cloudReflect[0], g_cloudReflect[1], g_cloudReflect[2], g_cloudReflect[3],
		g_cloudReflect[4], g_cloudReflect[5], g_cloudReflect[6], g_cloudReflect[7],
		env.lightOrigin[0], env.lightOrigin[1], env.giMode >= 3 ? 1.0f / env.lightExtent : 0.0f, std::clamp(s_cloudBanks, 0.0f, 2.0f),
		env.lightFade[0], env.lightFade[1], env.lightFade[2], env.lightFade[3],
		env.cloudMapCentre[0], env.cloudMapCentre[1], cloudMapOn, rs.cloudQuality >= 2 ? 1.0f : 0.0f,
		(float)s_aloftDrift[0], (float)s_aloftDrift[1], windWay.x * lean, windWay.z * lean,
		CloudOld(18) || !rs.cloudLevels ? 0.0f : 0.42f, 800.0f - 260.0f * veilSheet, ramp(0.6f, 1.0f, s_veils), rs.cloudsAbove() ? 1.0f : 0.0f,
		camera.projMatrix._33, camera.projMatrix._43, 0.0f, 0.0f,
	};
	static_assert(sizeof(data) <= 480, "the cloud buffer's size (CreateCloudResources)");
	gfx->ctx->UpdateBuffer(env.cloudBuffer, 0, sizeof(data), data, RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
	env.skyOccOn = skyOn;
}
