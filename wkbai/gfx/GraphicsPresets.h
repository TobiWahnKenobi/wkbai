// wkbai - graphics presets (quality tiers), the first start's tier from the graphics card
// Licensed under the GNU General Public License 3

#pragma once

#include <string>
#include <vector>

struct RenderSettings;

// The graphics quality tiers of the Options screen (Graphics > Quality). A tier sets the quality
// settings of RenderSettings (GraphicsPresetFields: the water, clouds, light, shadows, grass, ...),
// never the picture controls, the view distance and fog, the camera, the sound, the display mode
// or V-sync. Changing one of its settings afterwards makes it "Custom" (DetectGraphicsPreset).
enum GraphicsPreset {
	PRESET_CUSTOM = -1,
	PRESET_ORIGINAL = 0, // the original game's look (its water, fire, clouds, per-vertex model light)
	PRESET_LOW,
	PRESET_MEDIUM,
	PRESET_HIGH,
	PRESET_VERYHIGH,
	PRESET_ULTRA,
	PRESET_COUNT
};

// "Original", "Low", ..., "Ultra"; "Custom" for PRESET_CUSTOM
const char* GraphicsPresetName(int preset);
// the tier's settings put into rs (the other settings stay). rayTracing: the GPU has inline ray
// tracing; without it Ultra keeps Very high's shadows and reflections (no ray tracing)
void ApplyGraphicsPreset(RenderSettings& rs, int preset, bool rayTracing);
// the tier whose settings rs has, or PRESET_CUSTOM
int DetectGraphicsPreset(const RenderSettings& rs, bool rayTracing);
// the setting ids (as RenderSettings' wkconfig.json keys) a tier sets: for the help and tests
const std::vector<std::string>& GraphicsPresetFields();
// whether a and b agree in every field a tier sets
bool SamePresetFields(const RenderSettings& a, const RenderSettings& b);

// The graphics card, as the renderer found it (renderer_diligent.cpp fills g_gpuInfo; the
// other renderers leave it unknown)
struct GpuInfo {
	bool known = false;
	std::string name;             // the adapter's description ("AMD Radeon RX 6900 XT")
	unsigned vendorId = 0;        // PCI vendor: 0x1002 AMD, 0x10DE NVIDIA, 0x8086 Intel, 0x106B Apple
	unsigned deviceId = 0;
	unsigned long long vramMB = 0; // the adapter's own (device-local) memory
	enum Type { UNKNOWN, INTEGRATED, DISCRETE, SOFTWARE } type = UNKNOWN;
	bool rayTracing = false;      // inline ray tracing (the ray-traced shadows and reflections)
	bool tessellation = false;
	std::string backend;          // "Direct3D 12", "Vulkan"
};
extern GpuInfo g_gpuInfo;

// The first start's tier for a graphics card (documented in the help, options/graphics/quality):
//  - unknown card: Medium
//  - software renderer: Original
//  - integrated graphics: Low; a strong integrated GPU of the known list (Radeon 780M/880M/890M,
//    Radeon 8060S, Arc 140V, Apple M Pro/Max/Ultra): Medium
//  - a discrete card by its memory: under 3 GB Low, under 6 GB Medium, under 10 GB High, else
//    Very high; without ray tracing at most High (cards of the generations before it)
//  - Ultra: a card with ray tracing, 12 GB or more and on the known list of the fastest
//    (GeForce RTX 4080/4090/5080/5090, Radeon RX 7900/9070 XT)
// why: the rule that decided, for the log
int GpuPresetTier(const GpuInfo& gpu, std::string* why = nullptr);

// At the first start (wkconfig.json has none of the graphics settings yet and is the player's,
// not a test's: FirstStartPresetDue), the tier for this graphics card applied and saved, and
// logged ("GRAPHICS first start: ..."). Never changes a player's settings.
void ApplyFirstStartPreset();
bool FirstStartPresetDue();
// test runs: the "benchmark" of wkconfig.json with "preset": "<name>" (and "rayTracing": false as
// on a card without it): that tier set for the run, not saved (the measuring script,
// tools/measure_presets.py)
void ApplyBenchmarkPreset();
// a tier by its name ("Very high", case and spaces ignored); PRESET_CUSTOM if none
int GraphicsPresetByName(const std::string& name);
