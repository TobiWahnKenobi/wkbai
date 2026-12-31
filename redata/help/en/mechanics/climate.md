---
title: The map's climate
ids: [mechanics/climate, mechanic/climate, mechanic/climates#the-climates, mechanic/climate-from-map#how-the-map-sets-its-climate, mechanic/dry-wet-season#the-dry-and-the-wet-season, mechanic/annual-flood#the-annual-flood, mechanic/fertile-land#the-annual-flood, mechanic/snowmelt#snowmelt-and-forests, mechanic/forest-floods#snowmelt-and-forests, mechanic/original-latitudes#the-original-maps, mechanic/showers#showers-sleet-and-gales, mechanic/sleet#showers-sleet-and-gales, mechanic/gale#showers-sleet-and-gales, mechanic/weather-pace#how-fast-the-weather-changes, mechanic/weather-fronts#weather-in-fronts]
order: 141
---

# The map's climate

With the [seasons](seasons-weather.md) on, a map can have a climate: how long each season lasts, how warm it is, which weather it brings and how the rivers rise. A map's climate comes from where it lies (its [latitude](../ui/editor/latitude.md)) and what is on it. The lobby's [Climate](../ui/frontend/skirmish/weather.md#climate) can choose another, or **Classic**: the game's own four even seasons (about 12, 24, 11 and −3 °C) and their weather, as described on [seasons and weather](seasons-weather.md).

## The climates

| Climate | The year (spring / summer / autumn / winter) | Mean °C | Weather |
|---|---|---|---|
| **Temperate oceanic** (Britain) | even | 9 / 16 / 10 / 4 | rain and fog all year, few storms, little snow |
| **Continental** | 20 / 30 / 20 / 30 % | 9 / 20 / 8 / −8 | cold, dry, snowy winters; summer thunderstorms; high water at the spring thaw |
| **Mediterranean** | 25 / 35 / 20 / 20 % | 15 / 26 / 18 / 10 | dry, hot summers of heatwaves and drought; wet, mild winters, hardly any snow |
| **Steppe** | 20 / 35 / 20 / 25 % | 10 / 24 / 9 / −6 | dry; hot summers, cold snowy winters; low rivers |
| **Hot desert** | 25 / 40 / 20 / 15 % | 24 / 34 / 26 / 16 | clear, heatwaves and drought; rare, violent storms; up to 48 °C |
| **River oasis** | as the desert | as the desert | as the desert, and the river's [annual flood](#the-annual-flood) |
| **Monsoon** | a dry season (60 %) and a wet season (40 %) | 27 / 28 | the dry season clear and hot; the wet season heavy rain and storms day after day |
| **Tropical rainforest** | a drier season (35 %) and a wet season (65 %) | 27 / 26 | rain, thunderstorms and fog all year |
| **Subarctic** | 15 / 15 / 15 / 55 % | 0 / 13 / 0 / −18 | a long winter of snow and blizzards; a short, mild summer |
| **Maritime subarctic** (Iceland, the Faroes, Norway's coast) | 20 / 20 / 25 / 35 % | 2 / 10.5 / 5 / 0.5 | cool summers; winters about 0 °C, with rain, sleet and snow by turns; cloudy, wet and windy all year, with more gales than anywhere; the weather changes every minute or two |

**Mountains:** on a map of high relief, any climate but the monsoon and the rainforest is a mountain climate too: the winter is longer, it is 2 °C colder, it snows and fogs more, and the snowmelt raises the rivers more in spring.

The higher the map stands above the sea, the colder it is (0.65 °C per 100 m); the more sea it has, the milder its seasons, the more fog, the windier and the more changeable its weather; forests bring a little more rain and fog; sand and desert less rain. The maritime subarctic has the sea in its numbers already: the sea makes it no milder and no more changeable.

**The sea upwind** counts too: the air a map gets has crossed the land or sea on the side the prevailing [wind](seasons-weather.md#wind) comes from. A map counts as much sea as the larger of its whole share of open sea and 60 % of the sea on that side (the nearer that edge, the more a tile counts). Sea along the windward edge counts for much more than the same sea on the lee side.

**A warm current** off the coast (like the Gulf Stream), which a map can name in its `map.json` ([the map format](../ui/editor/map-format.md)): the map counts as a coast (at least 25 % sea) when its climate is worked out, its seasons are milder as with more sea, and north or south of 40° its spring, autumn and winter are warmer, at 60° and beyond by 1, 1.5 and 3 °C.

## Showers, sleet and gales

Every climate but Classic has three weathers of its own:

- **Showers:** showers with sunny intervals. Part of each climate's rain comes as showers (30 to 50 %), most often after rain, as the weather clears.
- **Sleet:** rain and snow together, near 0 °C.
- **Gale:** a dry storm of wind, most often in the maritime subarctic and oceanic autumns and winters, rarely in summer.

What each does in play is on [seasons and weather](seasons-weather.md#weather).

## How fast the weather changes

With a climate, a spell of weather lasts as long as a classic one (10 to 35 % of a season, between 45 seconds and 10 minutes) times the climate's pace for the season, but at least 20 seconds and at most 30 minutes. A map with much sea changes up to a quarter faster. The lobby's [Weather changes](../ui/frontend/skirmish/weather.md#weather-changes) scales it again.

| Climate | Pace (spring / summer / autumn / winter) | Wind (spring / summer / autumn / winter) | Fronts |
|---|---|---|---|
| **Temperate oceanic** | 0.5 / 0.6 / 0.5 / 0.45 | 1.2 / 1 / 1.25 / 1.4 | strong |
| **Continental** | 0.9 / 1 / 1 / 2.2 | 1 / 0.85 / 0.95 / 1 | middling |
| **Mediterranean** | 0.9 / 1.8 / 0.8 / 0.7 | 1 / 0.9 / 0.95 / 1.1 | middling |
| **Steppe** | 1 / 1.6 / 1.2 / 2 | 1.2 / 1 / 1.1 / 1.2 | weak |
| **Hot desert** | 2.2 / 2.8 / 2.2 / 2 | 1 / 1 / 0.9 / 0.9 | weak |
| **River oasis** | as the desert | 0.8 | weak |
| **Monsoon** | dry 1.6, wet 1.2 | dry 0.8, wet 1.2 | weak |
| **Tropical rainforest** | drier 0.7, wet 0.6 | 0.6 | weak |
| **Subarctic** | 0.8 / 0.8 / 0.8 / 1.6 | 1 / 0.9 / 1.1 / 1.1 | middling |
| **Maritime subarctic** | 0.3 / 0.35 / 0.3 / 0.25 | 1.5 / 1.25 / 1.6 / 1.8 | strongest |

- **Pace** below 1: shorter spells, so the weather changes more often; above 1: longer, settled spells (a desert's sun, a continental winter's frost).
- **Wind:** the wind's strength by the weather is multiplied by it ([wind](seasons-weather.md#wind)); the sea adds up to a quarter.
- **Fronts:** how strongly the weather runs in fronts (below).

## Weather in fronts

With a climate the next weather follows from the one now. Weathers that are near each other follow each other most often: cloud comes before and after almost anything, rain, heavy rain and showers follow each other, a heatwave gives way to a thunderstorm or a drought; fog seldom turns into a gale. Over a season each weather still comes as often as the climate's mix has it.

On top of that the weather runs in **fronts**: clear, clouding over, rain, showers, clear again, more often than the other way round. A heatwave breaks in a thunderstorm, then it clears. How strongly the weather keeps to this is the climate's (the table above): strongest in the maritime subarctic and by the ocean, weak in deserts and the tropics. When a front passes, the [wind](seasons-weather.md#wind) turns and gusts. Rain and snow announce themselves in the sky a few minutes ahead ([ahead of rain](../options/graphics/sky-weather.md#clouds)).

## The dry and the wet season

The monsoon and the rainforest have no spring and no winter: their year is a **dry season** and a **wet season**, and the [weather line](../ui/hud/top-bar.md#weather-line) names them so.

## How the map sets its climate

A map's `map.json` can name its climate ([the map format](../ui/editor/map-format.md)), or let the game work it out (**From the latitude and the map**):

- **The latitude** gives the base: rainforest near the equator, then monsoon, desert, Mediterranean (or steppe inland), oceanic (or continental inland), and beyond 58° north or south: oceanic on a coast without snow up to 64°, maritime subarctic on a coast further north or with some snow, and subarctic inland or under much snow.
- **The tiles** decide between them: much sand or desert makes a desert, much snow a continental climate, a dry land far from the sea a steppe, and a dry land with a river coming in from beyond the map's edge a river oasis. In the far north a coast is a map with at least 20 % sea, counting the sea upwind (above); a warm current always makes it one.

The [map editor's Climate section](../ui/editor/climate.md) shows what the map says and why.

## The annual flood

In a river oasis the river rises every year from upstream, by up to 2.5 m over late summer and autumn, whatever the weather on the map, and falls again. It covers the low land along the river as a rain flood does ([floods](seasons-weather.md#floods)). The farmland it covered yields **25 % more** for a year after. The AI Generals build off the flood land.

## Snowmelt and forests

- **Snowmelt:** after a snowy winter the rivers rise in spring, the more snow the higher (most in continental, subarctic and mountain climates).
- **Forests hold the rain:** on a well-wooded map the floods rise lower and more slowly, up to half as high.

## The original maps

The original maps have latitudes of wkbai's own: the campaign's provinces from 37° N (Samnos) to 52° N (Angland) by where they lie on the campaign map, the multiplayer maps from 35° N (Battle Of Abbasid) to 62° N (Snow Peak) by their names and look. With the lobby's Climate at **The map's**, they play the climate worked out from that latitude and their tiles (most are temperate oceanic or Mediterranean). wkbai's own map folders without a climate in their `map.json` (from the map editor or the map tools) are worked out from their latitude and tiles in the same way. Other maps without a climate, and games saved before the climates came, keep the classic seasons.

> wkbai: the original game has no seasons and no climate. Choose **Classic** in the lobby for the seasons as they were before the climates came.
