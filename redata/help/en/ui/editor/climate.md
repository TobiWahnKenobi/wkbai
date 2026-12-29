---
title: Climate
ids: [ui/editor/climate, ui/editor/climate/class#class, ui/editor/climate/measure#measure-again, ui/editor/climate/year#the-year, ui/editor/climate/chart#the-chart, ui/editor/climate/floods#floods-snowmelt-and-forest]
order: 86
---

# Climate

The **Climate** section sets the map's [climate](../../mechanics/climate.md): the seasons' lengths, temperatures and weather, and how its rivers rise, in games with the seasons on. It is shown in every mode of the [map editor](index.md), under [Sun and latitude](latitude.md); click its title to open it. The lobby can choose another climate for a game ([Climate](../frontend/skirmish/weather.md#climate)).

## Class

- **From the latitude and the map:** the game works the climate out from the latitude and the map's tiles each time the map is played, so it follows your changes.
- **Classic (the game's own seasons):** four even seasons of about 12, 24, 11 and −3 °C and the game's own weather, as the original game played. It stays Classic in the saved map.
- **One of the ten climates** (Temperate oceanic to Subarctic, and Maritime subarctic): that climate, whatever the map says.

**The map says** names the climate the latitude and the tiles give, and why: for example "The map says: Mediterranean (38.0 N: 31% sea, 4% forest, 6% desert, 0% snow, relief 45 m)", with ", mountain" after the climate on a map of high relief and "a river from beyond" where one runs in from the edge.

## Measure again

Measures the map's tiles again (its sea, water, forest, sand and snow, its height and slopes, a river from the edge) after you have changed them, and updates what the map says.

## The year

A bar of the year: each season's share of it and its mean temperature. The monsoon and the rainforest show a dry and a wet season.

## The chart

The year as a chart: **orange** the mean temperature, **blue** how wet each season is, and **cyan** the [annual flood](../../mechanics/climate.md#the-annual-flood) where the climate has one. The lines mark midsummer and midwinter.

## Floods, snowmelt and forest

Under the chart, what the climate does to the water:

- **The annual flood** (a river oasis): how far the river rises from upstream every year, and that the farmland it covered yields 25 % more for a year.
- **Snowmelt:** how much high water a snowy winter brings in spring.
- **The forest** holds the rain: how much lower and slower the floods are.

## Saving

[Save](saving.md#save-map) writes the climate into the map's `map.json`, as `environment.climate` ([wkbai's map format](map-format.md)): Classic as `classic`, **From the latitude and the map** as `auto`. A map folder without the key plays as `auto` too.

On an original map, the editor takes the map's latitude from wkbai's table of the originals ([the original maps](../../mechanics/climate.md#the-original-maps)).

> wkbai: the original game has no climate.
