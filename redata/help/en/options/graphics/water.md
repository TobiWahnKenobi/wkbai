---
title: Water
ids: [ui/frontend/options/water, option/waterQuality#water, option/waterSetting#water, option/waterFlow#flowing-rivers, option/waterfalls#waterfalls, option/ssReflections#screen-space-water-reflections, option/rtReflections#ray-traced-water-reflections, option/cloudReflections#clouds-in-the-water]
order: 40
---

# Water

Seas, lakes and rivers, and the waterfalls and cascades where rivers drop.

![Graphics > Water](shot:options-water)

## Water

How the water is drawn. A click takes the next level.

- **Original:** the original's water: two layers of the map's water texture scrolling over each other.
- **Off:** a plain colour.
- **Very low:** the water texture with rippling waves and the sun's glint.
- **Low:** also the sky reflected in it (with [volumetric clouds](sky-weather.md#clouds), the clouds' own shapes and storm cells too, on lakes, the sea and the ice; off with [Clouds in the water](#clouds-in-the-water)), deeper water darker, cloud shadows, foam along the shores, different looks for rivers and the sea, and short reflections of the land.
- **Medium:** the open sea's look of High on a flat surface, with longer reflections.
- **High** (the default): the surface itself moves with waves, with foam on the crests and in the surf. Needs a graphics card that can tessellate; without one it looks as Medium.

  Whitecaps go by the wind: none up to a gentle breeze, more the stronger it blows, more on the last 150 m before a shore the waves run onto and fewer out at sea. A breaking crest is white in its middle, with a web of torn threads of foam behind it. Its brightness follows the light, so it doesn't glow at night.
- **Very high:** between High and Ultra.
- **Ultra:** finer waves further out, and the longest reflections. Twelve waves of unrelated lengths run round the wind's direction, so no repeating pattern shows.

**Cost:** on a view with a large river and a waterfall, Original took 4.8 ms a frame, High 5.4 and Ultra 5.7 (water and waterfalls together, Radeon RX 6900 XT); Ultra's waves have since become about a third faster. The first start of a new version of wkbai can take several minutes with Ultra water while its shader is prepared for your graphics card; later starts use the saved one.

**The far sea:** with [Extend map](terrain-grass.md#extend-map), the sea beyond the map's edge has waves and roughness by the wind's strength and direction out to the horizon: in a calm it mirrors the land, in a strong wind the mirror image breaks up. The near water goes over into it by distance, so there is no edge or rectangle where the map ends, and far-off water doesn't turn into a mirror.

## Flowing rivers

With Water at Low or above; on by default. Rivers flow downstream instead of rippling in place, following the map's own rivers. **Cost:** none to measure. Working out the flow takes a moment when a map with many rivers loads.

## Waterfalls

The waterfalls and the cascades where painted rivers drop, and the rapids, cascades and falls of a map folder's sloped rivers ([rivers with water](../../ui/editor/map-format.md#the-land-from-a-plan)):

Rapids are drawn as flowing water: white heads, threads of foam along the flow and clear tongues between them.

- **Off:** none (the original has none either).
- **Low:** the falling sheet of water and the cascades.
- **Medium:** also foam on the water below and some mist.
- **High** (the default): also the view through the sheet, which tears into strands that speed up as they fall, more mist and spray. The see-through sheet needs Water at Low or above.
- **Ultra:** the finest detail, a swaying sheet, rings spreading from its foot, all the mist and spray.

**Cost:** part of the water's cost above; only where a waterfall is in view.

## Screen-space water reflections

With Water at Low or above; on by default. The water mirrors the land, the buildings and the units above it, as far as they are on the screen. Off: it mirrors the sky alone (and the ray-traced reflections, if on).

## Ray-traced water reflections

With Water at Low or above; off by default. Buildings, trees and units are mirrored even where they are off the screen or hidden, by tracing rays. The screen-space reflections still show the land. Needs a graphics card with ray tracing; see [Graphics](index.md#ray-tracing). **Cost:** about 0.3 to 0.4 ms, most of it building the scene for the rays each frame. With Ray-traced shadows on as well, the two together cost less, since the shadow map isn't drawn any more.

## Clouds in the water

With Water at Low or above and the Volumetric clouds; on by default. Lakes, the sea and the ice mirror the clouds' own shapes and a storm's towers, drifting with the clouds in the sky; the waves break them up. Off: the water mirrors the sky's colours alone, greyed evenly by the cloud cover. **Cost:** about 0.1 ms.

> wkbai: the original's water is the Original level. Everything above it, the flow and the waterfalls are wkbai's own.
