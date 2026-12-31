// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include "RenderDevice.h"
#include "DeviceContext.h"
#include "RefCntAutoPtr.hpp"
#include "../util/vecmat.h"

// Post-processing of the 3D scene (enhanced graphics on Diligent; the original has none):
// screen-space ambient occlusion from the depth buffer, bloom, anti-aliasing (FXAA or TAA) and
// AMD FSR 1 upscaling, or AMD FSR 3.1 for both (DiligentFsr3). The scene is drawn into this
// object's colour and depth targets (same formats as the swap chain, so every pipeline fits;
// smaller than the window with upscaling), then apply() writes the result into the back buffer,
// where the HUD is drawn on top.
struct FogGridView; // (FogKinds.h)
struct DiligentPostProcess {
	// the fog of war: per 5 m tile of the playable area (row z, column x), 255 where the player's
	// units see; version: changes with the data
	struct FogOfWar {
		const uint8_t* tiles = nullptr;
		uint32_t width = 0, height = 0, version = 0;
		Matrix inverseView;
		float unseenBrightness = 0.55f;
		uint32_t pad = 0; // tiles beyond the playable area on each side (Extend map)
	};
	struct Settings {
		FogOfWar fog;
		// the map-edge fog's start and opaque distance outside the playable area (SetFogEdge):
		// the fog of war's darkening fades out with it
		float fogEdgeStart = 1e9f, fogEdgeOpaque = 2e9f;
		// the scene's fog, by which the darkening fades out where the weather hides the land: the
		// camera and the weather's share of the fog (0: none), then the FogBuffer's EdgeFog,
		// AirHaze, AirInfo, FogStartDist and FogEndDist (the shader's PostBuffer from FogCamera on)
		float sceneFog[20] = {};
		const FogGridView* sceneFogGrid = nullptr; // and the local fog's grid (null: none)
		bool ssao = true, bloom = true;
		float ssaoRadius = 2.5f;    // world units
		float ssaoStrength = 0.7f;  // 0: none, 1: fully dark where occluded
		float bloomThreshold = 0.72f, bloomIntensity = 0.35f;
		int antiAliasing = 1;   // 0 off, 1 FXAA, 2 TAA (RenderSettings::antiAliasing)
		float sharpness = 0.8f; // FSR's (and TAA's) sharpening, 0-1 (RenderSettings::sharpness)
		// TAA: the camera's view and (jittered) projection, the jitter in the projection (its
		// _31 and _32) and whether it is orthographic (no TAA then)
		Matrix view, projection;
		float jitter[2] = {};
		bool ortho = false;
		// FSR 3.1 instead of the anti-aliasing and FSR 1 (not orthographic): the jitter in render
		// pixels (+y down), the camera's planes and vertical field of view, the frame's time
		bool fsr3 = false;
		// with fsr3: the plugin's upscaler instead of FSR 3.1 (null: FSR 3.1)
		struct UpscalerPlugin* upscalerPlugin = nullptr;
		float jitterPixels[2] = {};
		float cameraNear = 1.0f, cameraFar = 1000.0f, fovY = 0.9f;
		float frameTimeMs = 16.7f;
		// the light shafts between the dynamic clouds' shadows (DiligentClouds): the view rays
		// marched through the air at half resolution, added in the composite
		bool lightShafts = false;
		Diligent::IBuffer* cloudBuffer = nullptr;
		Diligent::ITextureView* cloudNoise = nullptr;
		Diligent::ITextureView* cloudCoverMap = nullptr;
		Diligent::ITextureView* cloudShadowMap = nullptr; // (DiligentClouds' CloudShadow)
		// the ambient occlusion already made by lightingAo (the depth pre-pass) and applied by the
		// scene's shaders to their ambient light: not again in the composite
		bool aoInShading = false;
		// camera motion blur: the shutter, 0 (off) to 1 (the whole frame's motion)
		float motionBlur = 0.0f;
		// tilt-shift: 0 (off) to 1 (the strongest blur above and below the sharp band)
		float tiltShift = 0.0f;
		// a heatwave's shimmer (0 off to 1), a clock for it (seconds); a rainbow: the world
		// direction opposite the sun and its strength (0: none)
		float heatShimmer = 0.0f, clockSeconds = 0.0f;
		// a lightning strike's light (0 to 1): the bolt not darkened by the fog of war
		float lightningFlash = 0.0f;
		float rainbow[4] = { 0, 0, 0, 0 };
		// the HDR look (RenderSettings::hdrLook): unused, vibrance, the output's top (0: 1), the
		// filmic contrast's strength;
		// measure the scene's brightness for the eye's adaptation (sceneLuminance)
		float look[4] = { 0, 0, 0, 0 };
		// the picture's tuning (RenderSettings::lookTemperature ... filmGrain): the white balance's
		// red, green and blue gains (1: none), the shadows' lift; the midtones' gamma (1: none), the
		// highlights' gain (1: none), the vignette, the film grain
		float tune[8] = { 1, 1, 1, 0, 1, 1, 0, 0 };
		bool measureLuminance = false;
	};
	// The object motion vectors' clear value: no moving object drawn there (the camera's
	// motion is computed from the depth instead)
	static constexpr float NO_OBJECT_MOTION = 32768.0f;

	// colorFormat: the composite's and the anti-aliasing's (the back buffer's); sceneFormat: the
	// scene's colour target and its copies (RGBA16F; unknown: colorFormat)
	DiligentPostProcess(Diligent::IRenderDevice* device, Diligent::TEXTURE_FORMAT colorFormat, Diligent::TEXTURE_FORMAT depthFormat,
		Diligent::TEXTURE_FORMAT sceneFormat = Diligent::TEX_FORMAT_UNKNOWN);
	~DiligentPostProcess();
	// the scene's targets at this size, the back buffer's size (larger: FSR upscales to it)
	void resize(uint32_t width, uint32_t height, uint32_t outputWidth, uint32_t outputHeight);
	Diligent::ITextureView* colorRTV() const;
	Diligent::ITextureView* depthDSV() const;
	// FSR 3.1's inputs from the frame's drawing: beginFrame (after resize) clears the motion
	// vectors of moving objects, which the scene renderer draws into objectMotionRTV (RG16F, UV:
	// where the pixel was in the last frame minus where it is); copyOpaque keeps the scene
	// before its water, copyAfterWater before the rest of its transparent parts (waterfalls,
	// particles), for the reactive mask
	void beginFrame(Diligent::IDeviceContext* ctx, bool fsr3);
	// FSR 3.1 made (its shaders take seconds to compile: on a worker thread, started by the first
	// call; until it is made, frames use the other upscaling)
	bool fsr3Ready();
	Diligent::ITextureView* objectMotionRTV() const;
	void copyOpaque(Diligent::IDeviceContext* ctx);
	void copyAfterWater(Diligent::IDeviceContext* ctx);
	// The depth pre-pass's lighting depth (the scene's size and format): cleared; the caller
	// draws the opaque scene's depth and the water's surfaces into it (the returned target); the
	// ray-traced shadows' mask and the ambient occlusion are made from it before the scene is
	// shaded. lightingAo: the ambient occlusion from it (half size, R8; 1 open).
	Diligent::ITextureView* beginLightingDepth(Diligent::IDeviceContext* ctx);
	Diligent::ITexture* lightingDepth() const;
	Diligent::ITextureView* lightingAo(Diligent::IDeviceContext* ctx, const Matrix& projection, float radius);
	// the lighting depth kept as the surface depth (after the ground and the water, before the
	// models: the projected decals lie on it); the lighting depth bound again afterwards
	void snapshotSurfaceDepth(Diligent::IDeviceContext* ctx);
	Diligent::ITexture* surfaceDepth() const;
	// the contact shadows from the lighting depth (a short march towards the sun: sun, towards
	// it, in the world; view: the camera's) times the ray-traced shadows' mask (null: none), into
	// a mask of the frame's size (1 sunlit), or null
	// (strength 0: no contact shadows, the ray-traced mask's filter alone)
	Diligent::ITextureView* contactShadows(Diligent::IDeviceContext* ctx, const Matrix& projection, const Matrix& view, const Vector3& sun,
		Diligent::ITextureView* rtMask, float strength = 0.75f);
	// projection: the camera's (row vectors, D3D style: z_clip = z P33 + P43, w = z)
	void apply(Diligent::IDeviceContext* ctx, Diligent::ITextureView* backBufferRTV, const Matrix& projection, const Settings& settings);
	// the eye's adaptation: the latest measured scene brightness (Settings::measureLuminance),
	// the mean of the log of the graded luma over the whole frame and the share of it near white,
	// a few frames old; false when there is no new one since the last call
	bool sceneLuminance(float& logMean, float& hotShare);

private:
	struct Impl;
	Impl* _impl;
};
