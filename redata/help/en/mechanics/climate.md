---
title: The map's climate
ids: [mechanics/climate, mechanic/climate, mechanic/climates#the-climates, mechanic/climate-from-map#how-the-map-sets-its-climate, mechanic/dry-wet-season#the-dry-and-the-wet-season, mechanic/annual-flood#the-annual-flood, mechanic/fertile-land#the-annual-flood, mechanic/snowmelt#snowmelt-and-forests, mechanic/forest-floods#snowmelt-and-forests, mechanic/original-latitudes#the-original-maps]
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

**Mountains:** on a map of high relief, any climate but the monsoon and the rainforest is a mountain climate too: the winter is longer, it is 2 °C colder, it snows and fogs more, and the snowmelt raises the rivers more in spring.

The higher the map stands above the sea, the colder it is (0.65 °C per 100 m); the more sea it has, the milder its seasons and the more fog; forests bring a little more rain and fog; sand and desert less rain.

## The dry and the wet season

The monsoon and the rainforest have no spring and no winter: their year is a **dry season** and a **wet season**, and the [weather line](../ui/hud/top-bar.md#weather-line) names them so.

## How the map sets its climate

A map's `map.json` can name its climate ([the map format](../ui/editor/map-format.md)), or let the game work it out (**From the latitude and the map**):

- **The latitude** gives the base: rainforest near the equator, then monsoon, desert, Mediterranean (or steppe inland), oceanic (or continental inland) and subarctic in the far north and south.
- **The tiles** decide between them: much sand or desert makes a desert, much snow a continental climate, a dry land far from the sea a steppe, and a dry land with a river coming in from beyond the map's edge a river oasis.

The [map editor's Climate section](../ui/editor/climate.md) shows what the map says and why.

## The annual flood

In a river oasis the river rises every year from upstream, by up to 2.5 m over late summer and autumn, whatever the weather on the map, and falls again. It covers the low land along the river as a rain flood does ([floods](seasons-weather.md#floods)). The farmland it covered yields **25 % more** for a year after. The AI Generals build off the flood land.

## Snowmelt and forests

- **Snowmelt:** after a snowy winter the rivers rise in spring, the more snow the higher (most in continental, subarctic and mountain climates).
- **Forests hold the rain:** on a well-wooded map the floods rise lower and more slowly, up to half as high.

## The original maps

The original maps have latitudes of wkbai's own: the campaign's provinces from 37° N (Samnos) to 52° N (Angland) by where they lie on the campaign map, the multiplayer maps from 35° N (Battle Of Abbasid) to 62° N (Snow Peak) by their names and look. With the lobby's Climate at **The map's**, they play the climate worked out from that latitude and their tiles (most are temperate oceanic or Mediterranean). Maps of your own without a climate, and games saved before, keep the classic seasons.

> wkbai: the original game has no seasons and no climate. Choose **Classic** in the lobby for the seasons as they were before the climates came.
