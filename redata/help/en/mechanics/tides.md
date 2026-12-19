---
title: Ebb and tide
ids: [mechanics/tides, mechanic/tides, mechanic/tide, mechanic/ebb-and-tide, mechanic/tide-cycle#the-tides-day-and-month, mechanic/tidal-range#where-the-tide-runs, mechanic/tidal-flats#flats-and-crossings, mechanic/cut-off#cut-off-by-the-flood, mechanic/aground#boats-aground, mechanic/tide-look#how-it-looks]
order: 106
---

# Ebb and tide

With the lobby's [Ebb and tide](../ui/frontend/skirmish/wind.md#ebb-and-tide) on (on at first), the open sea falls and rises twice a game day, the same for every player. The water on the map, as its maker drew it, is the highest the tide ever comes: the tide only falls below it, so the land, the buildings and the docks on the shore never flood.

## The tide's day and month

- **Two high waters and two low waters a game day.** With the 20-minute day, a high water comes about every 10 minutes. The moon rises a little later every day, and the high waters come a little later with it.
- **Springs and neaps:** at new and full moon the tide is at its largest (springs): from the map's water line down to the full range. At the half moons it is at its smallest (neaps): about a third of the range (37 %), so even its high water stays a little below the line.
- The [weather line](../ui/hud/top-bar.md#weather-line) shows the tide, for example "Tide rising, high in 1.5 h (springs)" (game hours).

## Where the tide runs

- **Only the open sea** has a tide: the sea that reaches the map's edge. Lakes, rivers and enclosed water have none. Up a river mouth the tide dies away over a few tiles, so the water has no step.
- **The range** (from high to low water at springs) is about 1.5 m on an open coast. Shallow shelves and bays get more, up to 3 m; a sea mostly closed in by land gets less, down to a quarter of a metre.
- A map can set its own ranges and the hour of its high water, per sea region ([the editor's Tides panel](../ui/editor/tides.md)).
- The tide ends at the map's edge: the sea drawn beyond it stays at the map's line.

## Flats and crossings

- Units wade sea water up to 1.5 m deep, as they wade fords. At low tide the flats and sandbanks off the shore open up: units walk over them, and their paths take them where that is shorter.
- At high tide the flats are sea again. While the tide is rising, paths over the flats are avoided; while it falls, they are taken.

## Cut off by the flood

A unit still out on the flats when the water comes back over 1 m (the undead 0.5 m) is in deep water. It loses 5 % of its hit points a second (the undead 10 %; siege machines sink) and swims to the nearest land it can stand on, as in a [flood](seasons-weather.md). Bring your units in before the tide turns.

## Boats aground

A boat needs 0.8 m of water. Where the falling tide leaves less, it runs aground: it can't move until the water comes back (to 0.9 m), and it is an easy target meanwhile. Boats' paths keep off water that is too shallow. A dock in shallow water may be out of a boat's reach at low tide for a while ([ships](naval.md)).

## The AI Generals

The AI knows the tide: it brings its units off the flats before the water comes back, holds an attack across the flats until the ebb (at most 4 minutes), and lands troops only where the water will stay deep enough.

## How it looks

- The sea's surface sinks with the tide, and the sea bed and the flats show.
- The ground the water has left is dark and wet with pools in its hollows, with a sheen of sky and sun on it; the band just above the falling water is the wettest.
- When snow lies, it lies down to the water as the tide stands: the flats the ebb leaves are white like the land, not dark.

> wkbai: the original game has no tides. With Ebb and tide off, or on a map without open sea, the sea stays at the map's line. Saves and recordings keep the tide's settings; the level itself follows from the game's clock, so every computer sees the same tide.
