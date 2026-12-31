---
title: Wind & Tides tab
ids: [ui/frontend/skirmish/wind, ui/frontend/mphost/wind, ui/frontend/mpguest/wind, ui/frontend/skirmish/wind/wind#wind, ui/frontend/skirmish/wind/windFrom#from, ui/frontend/skirmish/wind/windStrength#strength, ui/frontend/skirmish/wind/windVeers#changes-direction, ui/frontend/skirmish/wind/windEffects#effects-on-the-game, ui/frontend/skirmish/wind/tides#ebb-and-tide]
order: 35
---

# Wind & Tides

wkbai's own: a wind that blows over the whole map, and the sea's ebb and tide, the same for every player. The left half of the tab sets the wind and the tides; the right half lists what the wind does in the game.

![The Wind & Tides tab with the wind on](shot:frontend-skirmish-wind)

## Wind

On at first. The wind has a direction and a strength, and both change as the game goes on. The clouds, the rain and the snow, smoke and flames, the sea's waves, the grass, the banners and the trees all move with it. Off: everything looks as before, with a light, steady breeze, and the wind changes nothing in the game.

The settings below appear when it is on.

## From

Where the wind comes from. A click takes the next choice, round the compass.

- **Random (mostly westerly)** (at first): chosen anew for each game, somewhere on the western side of the compass (from south-south-east round to north-north-west), like the westerly winds over Europe. With the seasons and a [climate](../../../mechanics/climate.md), each spell of weather brings its own wind instead, mostly the one that prevails at the map's latitude (the trade winds, the westerlies or the polar easterlies), now and then from anywhere ([wind](../../../mechanics/seasons-weather.md#wind)).
- **North**, **North-north-east**, **North-east**, **East-north-east**, **East** and so on round the compass, the 16 points to **North-north-west**: from that side all game. North is the top of the minimap.

## Strength

How strong the wind blows. A click takes the next choice.

- **By the weather** (at first): the weather sets it. Calm in fog, light in a heatwave, a breeze in clear or cloudy weather, fresh in rain, sleet, showers and droughts, strong in heavy rain, a gale in thunderstorms, blizzards and gales. A climate makes it windier or calmer, and fronts gust it. When the weather changes, the wind rises or falls to match over about 40 seconds, faster when a storm comes in. Without the seasons, the sky chosen on the [Seasons & Weather tab](weather.md#clouds) sets it.
- **Calm**, **Light**, **Breeze**, **Strong**, **Gale**: about that strength all game.

Either way it rises and falls a little as it goes, and it gusts.

## Changes direction

On at first. The wind veers slowly, up to 35 degrees either way of where it comes from, and faster in storms. Off: it keeps its direction all game, except that with a climate a passing front still turns it for a few minutes.

## Effects on the game

On at first. Off: the wind is only seen. On, it does this:

- **Wildfires:** with the [seasons](weather.md#seasons-and-weather), in a heatwave or a drought, fires on the land break out more often in a wind. They spread faster and further, mostly downwind, burn hotter and burn out sooner, and set buildings alight more often. In a strong wind they throw embers well ahead of the flames.
- **Wind chill:** with the seasons, a wind makes the cold bite harder: about 1.5 degrees colder in a gentle breeze, 5 in a gale. Units in the open freeze sooner, most of all in a blizzard. In the heat it cools them a little.
- **Boats:** they sail faster with the wind behind them and slower into it ([ships](../../../mechanics/naval.md#sailing-and-the-wind)).

The wind also raises the sea's waves: higher and longer the stronger it blows and the more open water lies upwind, low on a lake, none in a calm, and running the way the wind blows. The surf breaks on the shores the waves run onto; on a shore sheltered from the wind the water only laps. Without the wind the waves are as in the original.

## Ebb and tide

On at first. The open sea falls and rises twice a game day: most at new and full moon (springs), least at the half moons (neaps). At low tide units wade over the flats; the rising water cuts off those still out there; boats run aground. Lakes and rivers have no tide, and the map's water line is the highest the tide comes. It works with or without the wind. See [Ebb and tide](../../../mechanics/tides.md). Off: the sea stays at the map's line.

How the trees and the grass move in the wind is a graphics setting of your own: Options, Terrain and grass, [Trees in the wind](help:option/windTrees) and [Grass in the wind](help:option/grassWind). The [wind gauge](../../hud/top-bar.md#wind-gauge) shows the wind during the game.

> wkbai: the original game has no wind and no tides. With both off, the game plays as before. The campaign has neither.
