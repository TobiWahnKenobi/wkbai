---
title: Quality
ids: [ui/frontend/options/preset, option/graphicsPreset#graphics-quality, ui/frontend/options/preset/benchmark#benchmark, option/benchmarkTargetFps#benchmark, option/graphicsPresetChosen#on-the-first-start]
order: 5
---

# Quality

The first graphics page. One choice sets the graphics as a whole, from the original game's look to everything wkbai can draw; the benchmark finds the highest your computer keeps smooth.

![Graphics > Quality](shot:options-preset)

## Graphics quality

Six levels. Each sets the settings of the other graphics pages (the view distance and fog, water, clouds, light, shadows, grass, the terrain, the effects and the anti-aliasing) to fit together:

| | Original | Low | Medium | High | Very high | Ultra |
|---|---|---|---|---|---|---|
| [View distance](view-fog.md#view-distance) | 350 (the original's) | 500 | 700 | 1000 | 5000 | Whole map |
| [Fog](view-fog.md) | The original's | From half way | From half way | From 60 % | From 70 % | None on the map |
| [Weather haze](shadows-light.md#weather-haze-air-fog) | Off | On | On | On | On | On |
| [Fog banks](shadows-light.md#fog-banks-kinds-of-fog) | Off | Off | Off | On | On | On |
| [Water](water.md#water) | Original | Low | Medium | High | Very high | Ultra |
| [Waterfalls](water.md) | Off | Low | Medium | High | High | Ultra |
| [Clouds](sky-weather.md) | Original | Moving shadows | Volumetric | Volumetric | Volumetric | Volumetric |
| Cloud quality / detail | - | - | Low / Medium | Medium / High | High / Very high | Ultra / Ultra |
| [Two levels of cloud](sky-weather.md#two-levels-of-cloud) | - | - | Off | Off | On | On |
| Fire | Original | Low | Low | High | High | High |
| Weather and season effects | Low | Low | Medium | High | High | Ultra |
| Snow / ice quality | Low / Low | Low / Low | Medium / Medium | Medium / Medium | High / High | Ultra / High |
| Wet surfaces in rain | Off | Off | Low | High | High | High |
| Model lighting | Per corner (original) | Per pixel, sky light | Per pixel, sky light | Per pixel, sky light | Per pixel, sky light | Per pixel, sky light |
| Light from the sky / bounced light | Off / Off | Off / Off | On / Off | On / Low | On / High | On / Ultra |
| Reflections on buildings and units | Low | Low | Low | High | High | Ultra (ray-traced) |
| Ray-traced shadows and water reflections | Off | Off | Off | Off | Off | On |
| Building shadow detail | Original | Original | Original | High | Very high | Very high |
| Wall shadows, real character shadows | Off | Walls | Both | Both | Both | Both |
| Contact shadows | Off | Off | Off | On | On | On |
| Tree ground shadows | Off | On | On | On | On | On |
| Grass (density, distance) | Off | Off | 1.5, 60 | 3, 80 | 4, 120 | 6, 200 |
| Trees in the wind | Off | Sway | Sway and leaves | Sway and leaves | Sway and leaves | Sway and leaves |
| Terrain tessellation | Off | Off | Low | Medium | Medium | High |
| Parallax (terrain / models) | Off / Off | Off / Off | Off / Low | Off / High | Medium / High | High / High |
| [Extend map](terrain-grass.md) | Off | Off | Off | Near | Far | Horizon, detail Ultra |
| Far land textures, trees and tree shadows | - | - | - | - | On | On |
| Ambient occlusion, bloom | Off | Off | On | On | On | On |
| [Anti-aliasing](anti-aliasing.md#anti-aliasing) | Off | FXAA | TAA | AMD FSR 3.1 | AMD FSR 3.1 | AMD FSR 3.1 |
| Anisotropic filtering | Off | 4x | 8x | 16x | 16x | 16x |
| Rainbows, light from fires, light through leaves | Off | On | On | On | On | On |
| Night light distance | 240 | 240 | 240 | 240 | 300 | 400 |
| [HDR look](picture.md#hdr-look), ground Fresnel | Off | On | On | On | On | On |

The Fog row is where the distance fog begins, as a part of the distance where it ends. In a game with the lobby's [day and night or seasons](../../ui/frontend/skirmish/weather.md) on, the weather haze takes its place, and the distance fog is only a short band before the end of the view.

**Original** is the original game's look: its view distance and fog, its water, fire and cloud shadows, no HDR look, models lit at their corners as in the original, no grass and no effects after the picture.

**Ultra** shows what wkbai can do: nearly every setting at its highest, the whole map in view and the land to the horizon, without the distance fog. Only the [weather's haze](shadows-light.md#weather-haze-air-fog) is left: on a clear day you see to the horizon, rain, snow and mist close the view in. (To see through those too, turn on [Fog off](view-fog.md#fog-off).) The first time a map loads, its far land takes up to about 12 seconds more to build; after that it comes from the disk. Ultra needs a graphics card with [ray tracing](index.md#ray-tracing) for its ray-traced shadows and reflections; without one it keeps Very high's shadows and reflections and the rest of Ultra.

Change any of these settings on another page afterwards and the quality shows **Custom**: your own mix. Choosing a level again sets them all once more.

The view distance, the fog, the weather haze, the HDR look and the ground Fresnel are set by a level too, but you can change them without losing it: the page then says, for example, that you play High **with your own view distance and fog**. The fog banks can be changed without losing the level as well; the page doesn't mention that.

A level leaves alone what is a matter of taste or of your screen: the [picture](picture.md)'s sliders, the field of view, the upscaling, the motion blur and tilt-shift, V-sync and the display mode.

**When it takes effect:** at once, except **building shadow detail** and **anisotropic filtering**, which take effect from the next map, and **Extend map**, whose land is built when you press OK (it takes a few seconds).

**After an update** a level can mean other settings than before. Settings saved on a level are brought up to it when wkbai starts, and stay on that level; your own view distance, fog and HDR look are kept. Your own mix (Custom) is never changed. If an update brings Ultra up to a heavier one, this page tells you so once: when it runs too slowly, Very high is the lighter choice.

## On the first start

The first time wkbai starts, with a new settings file, it chooses a level for your graphics card and writes it into the settings file (`graphicsPresetChosen` records which and why). It never changes settings you have already made. The rules:

- **Integrated graphics** (in the processor): Low; the strong ones (such as the Radeon 780M and 890M, Radeon 8060S, Arc 140V, Apple M Pro, Max and Ultra): Medium.
- **A graphics card** by its own memory: under 3 GB Low, under 6 GB Medium, under 10 GB High, more Very high. A card without ray tracing (an older generation) gets at most High.
- **Ultra** only for the GeForce RTX 5090 (the desktop card; its laptop version gets Very high). Every other card starts on Very high at most: Ultra is yours to choose.
- A card wkbai can't tell: Medium.

The rules are a first guess; the benchmark below measures your own computer.

## Benchmark

Finds the highest level your computer keeps smooth. Start it from the main menu's Options (in a game, the button is greyed out): it leaves the Options screen, undoing changes you have not saved with OK, and plays a short scene, the original level *4 Peaks* paused, the camera turning once round.

It tries the levels in turn from Low up, a few seconds each, while a window shows which one and how far it is (**Cancel** stops it). Before Very high and Ultra the picture can stand still for several seconds while their far land is built. It stops at the first level that misses the target: **60 frames a second for 95 % of the frames**, at your window's resolution, with V-sync off while it runs. If even Low misses, it tries Original. Then it shows each level's frame time and suggests the highest that held:

- **Accept** sets the graphics quality to that level and saves it.
- **Cancel** keeps your settings exactly as they were. Nothing is saved while the benchmark runs, so closing wkbai or leaving the scene keeps them too.

Afterwards the Options screen opens again at this page.

Building shadow detail and anisotropic filtering only change with the next map, so the benchmark measures them as you have them set. The upscaling is yours too: with upscaling on, every level is measured with it, and a higher one may hold.

A different target can be set in the [settings file](../config-file.md): `"benchmarkTargetFps": 30` (20 to 360) for 30 frames a second, or 144 for a fast display.
