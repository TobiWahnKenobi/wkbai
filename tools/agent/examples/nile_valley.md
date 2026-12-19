# 2 Player Nile Valley: a great river from beyond the map

`nile_valley.json` shows the one deliberate exception to "every stream from a spring": a great river
that rises far outside the map, crosses it and floods its plain once a year, as the Nile does. Build
this when a player asks for a Nile-like map, a desert river, an oasis kingdom, or names such a place.

## What makes the game treat it as a river oasis
The climate is worked out from the land (`describe_map`: `climate.derived`). It becomes **river oasis**
when all of these hold:
1. **A dry land:** the latitude and ground make it desert or steppe. Here 26 N (Luxor) with the `dry`
   preset and sand beyond the plain: 75% desert ground.
2. **A river crossing the map's edge** that is not open sea (`climate.inputs.riverFromEdge`).
3. **Enough river:** more than 2% of the map under river water (`waterShare` minus `seaShare`; here 4%).
The map also stores `"climate": "river oasis"` (`set_map`), so the class holds even if the ground is
changed later. With it the game runs the desert's weather and the annual flood: `annualFloodM` 2.5 m,
rising in summer over the flood plain and leaving the fields fertile for a year.

## The land
- **A `valley`** 620 m wide along the river, its floor 24 m falling to 20 m northwards and 75% flat:
  the flood plain.
- **The river** drawn from 140 m beyond the south edge to 140 m beyond the north edge (in the edge
  band, so it enters and leaves at full width), 46 m wide, `depth` 4.5, `waterDepth` 2.8, a light
  `meander`, `bars`, and 2 `fords`: the only ways across, the map's choke points (the check reports a
  10 m way by land: wanted here).
- **Sandstone escarpments** (`plateau`, `cliffs` 0.85) close the valley east and west, each with two
  ramps up to the desert top, where the extra gold and stone are.
- **The bases** each on a `flat` on its own bank, the same distance from the river.

## Water and far land
`set_water` points river hints at the two exits, which `water_report` gives as `riverExits` on the
map's outer border (z -150 and 1430 here, not 0 and 1280), and plain land to east and west. Extend map
then carries the river on into the far land both ways.

## Ground and objects
- Farmland and grass within a few river half-widths (`river` [1.2, 5] and [1.0, 7]), meadow on the
  banks, sandstone on the escarpment faces, sand beyond; the two bases each get grass round them, so
  their farmable ground is fair (the check's `farmableTiles` ratio).
- Base gold, stone and wood `near: bases`, the wood `fair`; trees along the plain kept 260 m from the
  bases so they don't tip the wood ratio.

## Checks
0 errors, 0 water faults, fairness ratios met. About 11 tile seams stay where sand, earth and rock
meet on the escarpments' corners (the tile solver's limit). Look at the river in summer (the flood)
and the plain in a heatwave.
