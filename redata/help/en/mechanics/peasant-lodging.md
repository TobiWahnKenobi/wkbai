---
title: Peasants at night and in winter
ids: [mechanics/peasant-lodging, mechanic/peasant-lodging, mechanic/peasants-sleep, mechanic/farmers-winter, mechanic/winter-crafts, mechanic/night-alarm#woken-by-the-enemy]
order: 35
---

# Peasants at night and in winter

> **wkbai.** All of this is wkbai's own. The original game has no day, night or seasons. It only happens when the lobby's *Seasons & Weather* tab turns it on ([the weather tab](../ui/frontend/skirmish/weather.md)).

Two switches decide it:

| Switch | Needs | Lobby default |
|---|---|---|
| **Peasants sleep at night** | day and night on | on |
| **Farmers winter indoors** | seasons on | on |

## Night

- **At dusk** (when daylight falls below half) every peasant walks to the nearest shelter of its own: a house, a village, the Manor, a Keep, Castle or Palace. A foundation doesn't count, nor a building below 10% of its strength. The departures are spread over half a minute.
- **On the way and inside** the peasant can't be selected or given orders. Enemies can still attack it on the way.
- **Builders, repairers, fire-fighters** and peasants on their way to become militia finish their job first, then go in.
- **At dawn** they come out and go back to the job they had: the same tree, mine, farm or shop, or the nearest one of its kind within 40 m if that is gone.
- **No gathering at night.** A peasant indoors brings in nothing.
- **Seen on the building:** under the health bar of each of your shelters with peasants inside, a badge shows a moon (the night) or a snowflake (the winter) and how many are in. Select the building and its panel says, for example, "4 peasants asleep inside" or "3 peasants inside for the winter". They still count in your statistics.
- **Walks are hurried.** The way in and out is sped up (up to twice the speed) so that it takes at most a twentieth of the day.
- **No shelter:** a peasant whose player has none stops where it stands until one is built.
- **Shelter lost:** if its building drops below 10% or is destroyed, the peasant comes out and looks for the next shelter (or goes to work, by day).
- **Fire:** when a shelter burns, its sleepers and those on their way in come out to put the fire out, then repair the building. Done, they go back in if it is still night, else back to their work. Nobody goes into a burning shelter.
- **The alarm:** at night or in winter, an enemy soldier within 30 m of a shelter wakes the peasants asleep in that building, and only those. Peasants on their way to it go to another shelter ([woken by the enemy](#woken-by-the-enemy)).
- **Settlement removed:** when a village or town is removed, the peasants asleep in it go to another of your settlements and walk to the next shelter, instead of being lost with it.

## Woken by the enemy

Peasants woken by an enemy at their door do the first of these that they can:

1. **Put out a fire** in one of your shelters within 60 m.
2. **Repair** a damaged shelter within 60 m, if at least five of its peasants are there for each enemy soldier at it.
3. **Flee** to the nearest safe shelter and sleep on there. A safe shelter has no enemy near it and isn't burning.
4. **Run** from the enemy, if there is no safe shelter. They go back to bed when the enemy is gone.

**They don't work at night.** Peasants who are awake at night, because of an enemy or a fire, refuse to farm, cut wood, mine, work in a shop or put up new buildings until dawn, even when you order it. You can still move them, have them put out fires and make repairs, and call them to the militia. Farmers woken in winter refuse work in the same way.

## Winter

- **Farmers** go in at winter's first dusk and come out at spring's first dawn. Other peasants keep their normal day.
- **Support goes on.** A farmer indoors still counts towards your food support, scaled for the winter as every farmer is ([fields in winter](seasons-weather.md#fields-in-winter)).
- **Winter crafts.** Each farmer indoors adds **0.2%** to the wood and gold your peasants deliver, at most **5%** (25 farmers). Stone gets it too, as materials. Food doesn't. The top bar shows it, for example "Crafts +1.4%".

## What it means for you

- Your income stops at night. Gather by day what the night won't bring, and keep food stored for winter.
- A sleeping town's fields and mines are empty: night is a good time to raid, for you and for your enemies. A raid on one house or village doesn't wake the rest of the town, so keep soldiers near your outlying shelters.
- Idle-peasant counts leave out peasants who are going in, inside or waiting.

![Peasants walking home to a village at dusk](shot:mech-peasants-dusk)
