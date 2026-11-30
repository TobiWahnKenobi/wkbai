---
title: Tides
ids: [ui/editor/tides, ui/editor/tides/range#the-range, ui/editor/tides/lag#time-of-high-water, ui/editor/tides/regions#each-regions-own-range, ui/editor/tides/preview#preview-high-and-low-water, ui/editor/tides/report#the-report]
order: 86
---

# Tides

The **Tides** section sets how far the open sea falls at low tide on your map, in games with the lobby's [Ebb and tide](../frontend/skirmish/wind.md#ebb-and-tide). It is shown in every mode of the [map editor](index.md), under [Sun and latitude](latitude.md); click its title to open it.

The map's water line is the spring high water: the tide only lowers the sea from there, by the range at springs and by 37 % of it at neaps ([Ebb and tide](../../mechanics/tides.md)). Lakes and rivers have no tide.

## The range

- **Automatic range** (on at first): the game works the range out from the map: 1.5 m on an open coast, less in a sea mostly closed in by land, more over shallow shelves and in bays (at most 3 m).
- **Open coast's spring range:** with the automatic range off, the range of an open coast at springs, 0 to 3 m. Shelves and bays still get more than it.

## Time of high water

When in the day the high waters come, as a share of a half day (0 to 0.99). The tide's two highs a day move by this much.

## Each region's own range

When the map has more than one sea region ([sea regions](water.md#sea-regions-wind)), each has a line with its letter (A to H) and name: tick **own range** to give that region a range of its own with the slider beside it. Unticked, it takes the map's.

## Preview high and low water

- **Preview high water** and **Preview low water** switch the tides on in the editor, at springs, and set the hour to that high or low water, so you see where the flats open and which water boats lose.
- **Tides off** puts the sea back at the map's line.

## The report

Under the buttons, for each sea region: its spring and neap range (and "(enclosed)" for a sea closed in by land), and what spring low water does on the map: how many tiles of flats it opens (too deep to wade at high water, wadeable at low), how much sea bed it leaves dry and where boats lose their water. A map without open sea says it has no tides.

## Saving

[Save](saving.md#save-map) writes the tides into the map's `map.json`, as `environment.tides` ([wkbai's map format](map-format.md)), once you have changed them.

> wkbai: the original game has no tides.
