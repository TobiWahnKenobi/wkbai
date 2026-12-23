---
title: Quality
ids: [ui/frontend/options/preset, option/graphicsPreset#graphics-quality, ui/frontend/options/preset/benchmark#benchmark, option/benchmarkTargetFps#benchmark, option/graphicsPresetChosen#on-the-first-start]
order: 5
---

# Quality

The first graphics page. One choice sets the graphics as a whole, from the original game's look to everything wkbai can draw; the benchmark finds the highest your computer keeps smooth.

![Graphics > Quality](shot:options-preset)

## Graphics quality

Six levels. Each sets the settings of the other graphics pages (water, clouds, light, shadows, grass, the terrain, the effects and the anti-aliasing) to fit together:

| | Original | Low | Medium | High | Very high | Ultra |
|---|---|---|---|---|---|---|
| [Water](water.md#water) | Original | Low | Medium | High | Very high | Ultra |
| [Waterfalls](water.md) | Off | Low | Medium | High | High | Ultra |
| [Clouds](sky-weather.md) | Original | Moving shadows | Volumetric | Volumetric | Volumetric | Volumetric |
| Cloud quality / detail | - | - | Low / Medium | Medium / Medium | High / Medium | Ultra / High |
| Fire | Original | Low | Low | High | High | High |
| Weather and season effects | Low | Low | Medium | High | High | Ultra |
| Snow and ice quality | Low | Low | Medium | Medium | High | High |
| Model lighting | Per corner (original) | Per pixel, sky light | Per pixel, sky light | Per pixel, sky light | Per pixel, sky light | Per pixel, sky light |
| Light from the sky / bounced light | Off / Off | Off / Off | On / Off | On / Low | On / High | On / Ultra |
| Reflections on buildings and units | Low | Low | Low | High | High | Ultra (ray-traced) |
| Ray-traced shadows and water reflections | Off | Off | Off | Off | Off | On |
| Building shadow detail | Original | Original | Original | High | Very high | Very high |
| Wall shadows, real character shadows | Off | Walls | Both | Both | Both | Both |
| Contact shadows | Off | Off | Off | On | On | On |
| Tree ground shadows | Off | On | On | On | On | On |
| Grass (density, distance) | Off | Off | 1.5, 60 | 3, 80 | 3, 120 | 4, 160 |
| Trees in the wind | Off | Sway | Sway and leaves | Sway and leaves | Sway and leaves | Sway and leaves |
| Terrain tessellation | Off | Off | Low | Medium | Medium | High |
| Parallax (terrain / models) | Off / Off | Off / Off | Off / Low | Off / High | Medium / High | High / High |
| [Extend map](terrain-grass.md) | Off | Off | Off | Off | Near | Far (with far land textures, trees and tree shadows) |
| Ambient occlusion, bloom | Off | Off | On | On | On | On |
| [Anti-aliasing](anti-aliasing.md#anti-aliasing) | Off | FXAA | TAA | AMD FSR 3.1 | AMD FSR 3.1 | AMD FSR 3.1 |
| Anisotropic filtering | Off | 4x | 8x | 16x | 16x | 16x |
| Rainbows, light from fires | Off | On | On | On | On | On |

**Original** is the original game's look: its water, fire and cloud shadows, models lit at their corners as in the original, no grass and no effects after the picture.

**Ultra** needs a graphics card with [ray tracing](index.md#ray-tracing) for its ray-traced shadows and reflections; without one it keeps Very high's shadows and reflections and the rest of Ultra.

Change any of these settings on another page afterwards and the quality shows **Custom**: your own mix. Choosing a level again sets them all once more.

A level leaves alone what is a matter of taste or of your screen: the [picture](picture.md) controls, the [view distance and fog](view-fog.md), the field of view, the upscaling, the motion blur and tilt-shift, V-sync and the display mode.

**When it takes effect:** at once, except **building shadow detail** and **anisotropic filtering**, which take effect from the next map, and **Extend map**, whose land is built when you press OK (it takes a few seconds).

## On the first start

The first time wkbai starts, with a new settings file, it chooses a level for your graphics card and writes it into the settings file (`graphicsPresetChosen` records which and why). It never changes settings you have already made. The rules:

- **Integrated graphics** (in the processor): Low; the strong ones (such as the Radeon 780M and 890M, Radeon 8060S, Arc 140V, Apple M Pro, Max and Ultra): Medium.
- **A graphics card** by its own memory: under 3 GB Low, under 6 GB Medium, under 10 GB High, more Very high. A card without ray tracing (an older generation) gets at most High.
- **Ultra** only for the fastest cards with ray tracing and 12 GB or more (GeForce RTX 4080, 4090, 5080, 5090, Radeon RX 7900, RX 9070 XT).
- A card wkbai can't tell: Medium.

The rules are a first guess; the benchmark below measures your own computer.

## Benchmark

Finds the highest level your computer keeps smooth. Start it from the main menu's Options (in a game, the button is greyed out): it leaves the Options screen, undoing changes you have not saved with OK, and plays a short scene, the original level *4 Peaks* paused, the camera turning once round.

It tries the levels in turn from Low up, a few seconds each, while a window shows which one and how far it is (**Cancel** stops it). It stops at the first level that misses the target: **60 frames a second for 95 % of the frames**, at your window's resolution, with V-sync off while it runs. If even Low misses, it tries Original. Then it shows each level's frame time and suggests the highest that held:

- **Accept** sets the graphics quality to that level and saves it.
- **Cancel** keeps your settings exactly as they were. Nothing is saved while the benchmark runs, so closing wkbai or leaving the scene keeps them too.

Afterwards the Options screen opens again at this page.

Building shadow detail and anisotropic filtering only change with the next map, so the benchmark measures them as you have them set. The upscaling is yours too: with upscaling on, every level is measured with it, and a higher one may hold.

A different target can be set in the [settings file](../config-file.md): `"benchmarkTargetFps": 30` (20 to 360) for 30 frames a second, or 144 for a fast display.
