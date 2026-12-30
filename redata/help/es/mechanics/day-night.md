---
title: Day and night
order: 130
translation-of: 9f27cdafb18e
---

# Day and night <!-- #day-and-night -->

> **wkbai.** Day and night are wkbai's own. The original game is always at noon. They are off unless the lobby's *Seasons & Weather* tab turns them on ([the weather tab](../ui/frontend/skirmish/weather.md)), and the campaign never has them.

![A day and night: sight range and the peasants' day](../../img/mechanics/day-night.svg)

## The clock <!-- #the-clock -->

- **Day length:** a whole day and night lasts 2 to 240 minutes of game time (20 by default).
- **Start hour:** 0 to 23 (8 in the morning by default). The clock stands until the map has fully loaded on your screen, however long that takes, so a new game begins at its start hour on day 1; a pause asked for while it loads is kept. A loaded save goes on at its saved time.
- **The sun** rises in the east and sets in the west, at the height of the map's latitude: the map's own ([Sun and latitude](../ui/editor/latitude.md)), an original map's from wkbai's table ([the original maps](climate.md#the-original-maps)), else 47° north; the lobby can set another ([Latitude](../ui/frontend/skirmish/weather.md#latitude)). Without seasons it stands as at the equinox (12 hours of daylight). With seasons, a summer day is longer (about 16 hours of 24) and a winter day shorter (about 8): with a 20-minute day, about 13 and 7 minutes of daylight.
- **Shadows** follow the sun all day. After dark, lit windows glow in the houses near the camera.
- The HUD shows the time of day ([the top bar](../ui/hud/top-bar.md)).

## Night sight <!-- #night-sight -->

At night units see less, unless the place they look at is lit. The rule is the same for every player, the AI included.

- **Away from light** a sight range shrinks at dusk and grows back at dawn. How far depends on [the moon](#the-moon): to **0.40** of its daytime length on a night without moonlight, and up to **0.70** under a full moon high in a clear sky.
- **Clouds** hide the moon: with a full moon it is about 0.55 on a cloudy night, and less under a closed sky.
- **Fog, rain and snow** cut it further, by night as by day ([sight in bad weather](seasons-weather.md#sight-in-bad-weather)), and so do morning fog, sea fog and cloud on the hills where they lie, with the lobby's [kinds of fog](seasons-weather.md#the-kinds-of-fog) on. It never goes below 0.3, or 0.25 in a fog with the kinds of fog on. With them off, a foggy night is down to 0.3 without a moon, and about 0.35 with a full one.
- **Light:** a target within 20 m of any built building, or within 40 m of a burning one, is seen at the full range.
- **Missile range** isn't shortened: an archer can shoot as far at night, but only at what it sees.
- The fog of war on your screen follows the same rule ([fog of war](fog-of-war.md)).

## The moon <!-- #the-moon -->

- **Natural** (the default): the moon goes through its phases over a month of 29.5 game days, starting from the phase it had on the first day of the starting season.
- **A fixed phase:** one of the eight phases all game.
- **Its light** falls on the land and lengthens [night sight](#night-sight): the more of its disc is lit and the higher it stands, the further everyone sees. A new moon, a moon that has not risen or has set, and a moon behind thick cloud give next to nothing.

## What night does to play <!-- #what-night-does-to-play -->

- **Peasants sleep** indoors at night if that switch is on, and bring nothing in until dawn: see [peasants at night and in winter](peasant-lodging.md).
- **Raids** are easier: enemies see less of what comes, most of all on a moonless or foggy night, and a sleeping town's fields stand empty.
- **The AI** knows the night: wkbai's AI can hold its waves for the dark or send them then.

![The same town at noon and at midnight under a full moon](shot:mech-night-town)
