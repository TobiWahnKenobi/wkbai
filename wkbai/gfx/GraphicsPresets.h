// wkbai - graphics presets (quality tiers), the first start's tier from the graphics card
// Licensed under the GNU General Public License 3

#pragma once

#include <string>
#include <vector>

struct RenderSettings;

// The graphics quality tiers of the Options screen (Graphics > Quality). A tier sets the quality
// settings of RenderSettings (GraphicsPresetFields: the water, clouds, light, shadows, grass, ...),
// never the picture controls, the camera, the sound, the display mode or V-sync. Changing one of
// its settings afterwards makes it "Custom" (DetectGraphicsPreset). It also sets the view distance
// and the fog, and the HDR look and the ground's sheen: a player's own choice of those afterwards
// leaves the tier as it is (OwnPresetChoices).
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
// what the player has set differently from the tier without its being Custom: bits of PresetOwn
enum PresetOwn : unsigned {
	PRESET_OWN_VIEW = 1, // the view distance, the fog and the weather's haze
	PRESET_OWN_LOOK = 2, // the HDR look, the ground's Fresnel
};
unsigned OwnPresetChoices(const RenderSettings& rs, int preset, bool rayTracing);
// The tiers' values changed (a tier in a saved file is then recognised by the old ones): counted
// up. wkconfig.json's "graphicsPresetVersion"; 1: none in the file (until 2026-12-26)
constexpr int PRESET_VERSION = 2;
// at the start: a file saved on a tier of an older version gets that tier's settings of today
// instead of showing Custom; the player's own view, fog and other choices stay. Returns the tier,
// PRESET_CUSTOM: nothing done (today's version, the player's own mix, a test's file). From Ultra,
// "graphicsPresetNote" is left in the file: the Quality page tells once that it needs more now
int UpgradeSavedPreset();
// RenderSettings::save: the tier's name and the version ("graphicsPreset", "graphicsPresetVersion")
void NoteGraphicsPreset(const RenderSettings& rs);
// the setting ids (as RenderSettings' wkconfig.json keys) that make a tier: for the help and tests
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
//  - Ultra: only the GeForce RTX 5090 (the desktop card, with ray tracing); the next fastest
//    (GeForce RTX 4080/4090/5080, Radeon RX 7900/9070 XT, the RTX 5090 Laptop GPU): Very high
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
