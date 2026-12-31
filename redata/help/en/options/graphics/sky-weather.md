---
title: Sky and weather
ids: [ui/frontend/options/sky, option/sky#sky, option/skyModel#sky-model, option/cloudShadows#cloud-shadows, option/dynamicClouds#clouds, option/cloudQuality#cloud-quality, option/cloudDetail#cloud-detail, option/cloudLevels#two-levels-of-cloud, option/cloudReuse#faster-cloud-drawing, option/cloudsFromAbove#clouds-from-above, option/weatherEffects#weather-and-season-effects, option/snowQuality#snow-quality, option/iceQuality#ice-quality, option/wetSurfaces#wet-surfaces-in-rain, option/rainbows#rainbows, option/heatShimmer#heat-shimmer-in-a-heatwave]
order: 20
---

# Sky and weather

The sky and its clouds, and how much of the weather is drawn. Which weather a game has, and whether its clouds are fair or stormy, is chosen in the lobby's [Seasons & Weather tab](../../ui/frontend/skirmish/weather.md); this page only decides how it looks.

![Graphics > Sky and weather](shot:options-sky)

## Sky

On (the default): the sky is drawn. Off: no sky is drawn behind the landscape, and Sky model is greyed out.

## Sky model

How the sky behind the volumetric clouds is drawn:

- **Normal:** the original's painted sky.
- **Physical** (the default): a sky worked out from the sun's place: the blue overhead (a light blue at noon), the haze at the horizon in the sky's own colours, warmer towards a low sun, and the earth's shadow rising after sunset. At dawn and dusk the sky runs from the sun's yellow through turquoise to blue, and opposite the sun the dark band of the earth's shadow rises with a pink band above it. Near the horizon the sun and the moon look up to half as wide again.

Needs Sky on and Clouds set to Volumetric. **Cost:** none to speak of.

## Cloud shadows

On (the default): the shadows of clouds pass over the land. Off: no cloud shadows, and the Clouds settings below are greyed out.

## Clouds

How the clouds are made. Needs Cloud shadows.

- **Original:** the original's cloud shadows, a pattern scrolling over the ground.
- **Moving shadows:** a field of clouds drifting with the wind; its shadows fall where the sun puts them.
- **Light shafts:** the same, with shafts of sunlight through the air between the shadows.
- **Volumetric** (the default): real clouds in the sky as well, lit through their depth, with bright edges towards the sun. Their edges look soft close up and firmer far away. The sky holds several kinds of cloud by region: long streets of cloud lying along the wind (as it blew when the game began), flocks of small puffs, round cumulus and huge heaps over a kilometre across. They form, drift and change with the weather. Their undersides are grey by how much cloud stands above them: a thin sheet stays white to its base, a tall heap goes grey underneath and a deep rain cloud dark. In moist air the clouds grow taller, in dry air they stay flatter.

**Banks and gaps:** the last three kinds don't spread the clouds evenly out to the horizon. Fuller banks and more open gaps, a few kilometres across, drift with the clouds, and the shadows on the land follow them. How strong this is differs from one spell of weather to the next: one cloudy day is nearly even, the next broken into banks. Showers and gales are always broken. Rain, snow and sleet keep a closed sky, with at most faint gaps when the cloud is at its thinnest, fog its even sheet and a thunderstorm its own towers. This is only the look: it changes nothing in the weather itself.

**By the weather, the hour and the wind:** with the game's seasons and weather on, heaps of cloud hang low on a damp morning and rise as the day warms. They are flattest before dawn and tallest in the middle of the afternoon, most of all in summer. The closed decks of rain and snow hardly follow this, a thunderstorm's cloud not at all. Showers bring tall heaps with dark bases and blue sky between them, sleet a low, wet deck darker than the snow's, and a gale low, torn cloud under high streaks. The low clouds lean with the wind, more the stronger it blows; the high wisps drift faster, and a little to the right of the wind below. This, too, is only the look.

**Ahead of rain and after it:** in a game with a [climate](../../mechanics/climate.md), the sky shows what is coming. Over the last two and a half minutes before rain, sleet or snow, high wisps thicken over the sky; then a grey sheet closes below them and sinks lower, and the sun is only a pale disc through it. Before a gale or a thunderstorm only the wisps come. There is no such sign while it already rains, snows, storms or is foggy, nor with the classic weather. For about three minutes after rain, snow or a thunderstorm has given way to drier weather, the heaps of cloud stand taller. This, too, is only the look.

**Sunset and dawn:** with the [Physical sky model](#sky-model), while the sun is a few degrees over the horizon or just under it, the clouds' ridges and the flanks towards the sun burn gold, orange and then red as it sinks, against violet-grey bodies; the clouds away from the sun take a pink tinge, the high wisps glow last of all, and the low sky turns orange all round. Under a storm, rain or snow, or a closed overcast, there is little or none of it: the dusk stays a slate blue-grey.

**Cost:** the first three cost almost nothing (about 0.1 ms). What Volumetric costs depends on [Cloud quality](#cloud-quality).

## Cloud quality

With Volumetric clouds: how finely the clouds are worked out.

- **Low:** at a quarter of the screen's size, the fewest steps.
- **Medium** (the default): at half size.
- **High:** at full size, more steps.
- **Ultra:** at full size, the most steps and finer light.

Low and Medium are drawn up to the screen's size smoothly, without blocky edges.

On High and Ultra a cloud's shadow on the land has the cloud's own shape. On Low and Medium it only follows how much cloud there is overhead.

With [Faster cloud drawing](#faster-cloud-drawing) on, High and Ultra work out a quarter of the clouds' pixels anew in each frame and carry the others over from the frames before, moved with the camera and the wind. That takes about a third of the time of working out all of them. On a very fast turn the soft edges of small clouds can show a faint pattern for a moment.

**Cost:** one of the heaviest graphics settings. With much cloud in view, the sky and its clouds take about 1 ms a frame on Low, 3 ms on High and 4 ms on Ultra (up to 6.5 ms when the sky fills the view), measured at 1280 x 720 on a Radeon RX 6900 XT; Medium lies between Low and High. A larger picture costs more. No time goes on sky hidden behind the land or below the horizon.

## Cloud detail

With Volumetric clouds: how detailed the clouds' shapes are.

Every level has billows that bulge the clouds' surface in and out, with darker creases between them.

- **Low:** one even density through the cloud layer.
- **Medium** (the default): thick and thin clouds; a cloud deck with denser and thinner parts.
- **High:** also storm clouds as towers under wide anvils.
- **Very high:** also the billows shading each other, more steps through the cloud, and light reflected up from the ground below.
- **Ultra:** also the light scattered many times inside the cloud, by how dense it is there: the thick middles of the clouds a little brighter and softer.

**Cost:** the higher levels add texture reads for each pixel of sky, and Very high and Ultra take a quarter more steps through the clouds. Ultra costs no more than Very high to speak of.

From High up a thunderhead is built of a tall middle falling to lower shoulders, with domes and overhangs up its sides, and an anvil of fibres combed along the wind with pouches hanging under it. Its towering clouds live their own life: when the storm comes, a low heap shoots up within about 12 seconds, its head swelling wider than its stem and an anvil spreading at the top. When it has passed, they melt over about 15 seconds: the anvil thins, the tower sinks and spreads, holes open and its edges fray into wisps. Their shadows on the ground follow. All of this goes by the game's time, so it stands still while the game is paused.

> wkbai: before this version, Ultra was what Very high is now.

## Two levels of cloud

With Volumetric clouds. On: flocks of small clouds float higher than the flat undersides of the big heaps, so the low clouds stand at two heights. A closed cloud deck and a storm stay in one piece. Off: all low clouds have their undersides at one height. The [quality levels](quality.md) switch it on from Very high; you can change it without losing your level. **Cost:** about 0.1 to 0.3 ms.

## Faster cloud drawing

With Volumetric clouds at High or Ultra [cloud quality](#cloud-quality) and [Cloud shadows](#cloud-shadows) on; greyed out otherwise. On (the default): each frame draws a quarter of the clouds' pixels anew and takes the others from the frames before. Off: every frame draws all of them anew. Turn it off if you see clouds smear or flicker, for example on very fast turns. No quality level changes it, and you can change it without losing your level. **Cost:** with much cloud in view, the sky and its clouds take about 3 ms a frame on High and 4 ms on Ultra with it on, and about 7.6 and 11.2 ms with it off (1280 x 720, Radeon RX 6900 XT).

## Clouds from above

With Volumetric clouds; off by default, and no quality level changes it. Off: the clouds fade away as the camera rises through them, and the land below stays clear to play on. On: with the camera above the clouds you see them from above, lying over the land, with hills standing in front of them. This is meant for screenshots and films, since the clouds hide the land and everything on it. **Cost:** about 5 to 8.5 ms a frame while the camera is above the clouds, nothing while it is below them.

## Weather and season effects

How much of the weather is drawn, when the game has [seasons and weather](../../ui/frontend/skirmish/weather.md#seasons-and-weather):

- **Low:** a third of the rain and snow.
- **Medium:** two thirds; snow on roofs and models, wet models darker.
- **High** (the default): all of it; footprints in snow and mud.
- **Ultra:** half as much rain and snow again, and more footprints that last longer.

Floods, the snow and ice on the ground and the light of day and night are drawn at every level: they are part of the game, not decoration. **Cost:** mostly on the processor, in heavy rain or snow.

## Snow quality

How lying snow looks:

- **Low:** plain white patches.
- **Medium** (the default): softer patches that keep their cover far into the distance, bluer where the snow is thin.
- **High:** also the sun glinting in the snow.
- **Ultra:** also on buildings, trees and units the snow settles by their surfaces' own relief: on the tops of the bricks and stones, the ridges of the bark and the leaves turned up, and as it deepens it fills the hollows of what faces up.

**Cost:** very small up to High; Ultra costs a little more on the models in snow (a few more texture reads a pixel).

## Ice quality

How frozen water looks:

- **Low:** a plain grey-blue.
- **Medium** (the default): lit, mirroring the sky, with cracks.
- **High:** also a glossy highlight, glittering frost and bubbles frozen in.

At Medium and High the ice is a pale grey-white, lit like the open land round it. When snow lies, a dusting covers the ice with broader drifts, and the shallow ice along the shores lies under the snow.

Holes that artillery breaks into the ice ([breaking the ice](../../mechanics/seasons-weather.md#breaking-the-ice)) show as broken plates and floes at every level, lit flat at Low.

**Cost:** very small.

## Wet surfaces in rain

How the land and everything on it looks wet, in rain and until it has dried:

- **Off:** the wet ground and models are only darker.
- **Low:** also glossy: the ground, the buildings and units and the blades of grass mirror the sky and the sun.
- **High** (the default): also puddles on the flatter ground, with the rain's drops ringing in them.

## Rainbows

On (the default): a rainbow can appear opposite the sun when the sun is low and shines while rain falls or has just fallen.

## Heat shimmer in a heatwave

On (the default): in a heatwave, the air over the distance shimmers very slightly by day.

> wkbai: the original has a painted sky and a scrolling cloud shadow, which Original keeps. Everything else on this page is wkbai's own.
