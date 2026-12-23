---
name: wkbai-map-authoring
description: Make or change a wkbai (Warrior Kings Battles) map with the wkbai-author MCP tools. Use it when the user wants a new skirmish map, a map from a description, a real place or a sketch, a desert river map with a Nile-like flood, or changes to an existing map (coasts, rivers, ground, forests, bases, ruins).
---

# wkbai map authoring

## 1. Connect the tools

The wkbai-author MCP server is `authoring\wkbai_author_mcp.py` beside `wkbai.exe` in a release, or
`tools/agent/wkbai_author_mcp.py` in the source. It needs Python 3.10 or later and no other package.
Register it once, with the user's Warrior Kings: Battles folder:

```
claude mcp add wkbai-author -- python "<wkbai folder>\authoring\wkbai_author_mcp.py" --game-path "<Warrior Kings Battles folder>" --user-path "%APPDATA%\wkbai"
```

`--user-path` makes the maps go into the player's own saved Maps, so the skirmish list shows them.

## 2. Follow the rules

Read `MAP_AUTHORING.md` (beside the server; the server also sends it when you connect) and follow
every rule. In short:
- Ask the user first (section 1 of the rules): the reference, the size (suggest sizes by the number
  of players; never choose it yourself), the players and their starts, the latitude (as example
  regions), the climate, the water's character.
- Draw coasts as lines, never a rectangle.
- Every stream starts from springs and ends in water, along its valley. The one exception: a great
  river from beyond the map in a dry land, with its annual flood (river oasis), built as the rules'
  section 3 says, only when the user asks for one.
- Run `check` and look at in-game `preview` shots of every feature, in more than one season and
  weather, before handing the map over.
- Then fix everything the user reports.

## 3. Start from an example

`examples\` (beside the server) holds whole maps as recipes of tool calls: `fallen_city.json` (3
players, coasts, mountain streams and falls, a lake, a delta, a ruined city) and `nile_valley.json` (2
players, a desert river from beyond the map with its flood). Read the nearest one and its `.md` before
you plan: they show working shapes and numbers. `run_recipe.py` builds one under a new name:

```
python "<wkbai folder>\authoring\run_recipe.py" "<wkbai folder>\authoring\examples\nile_valley.json" --game-path "<Warrior Kings Battles folder>" --user-path "%APPDATA%\wkbai" --name "My Nile"
```

## 4. Turning the user's words into a plan

Before any tool, write the plan back to the user in a few lines and get a yes:
- **From a description** ("three kingdoms round a fallen city, cliffs in the west..."): list each
  feature with where it goes on the map (north, the middle, the south-east corner), the size, the
  latitude and climate, the starts. Ask about anything the words leave open.
- **From a real place** ("the Isle of Skye", "the Nile at Luxor"): the latitude from the place; the
  land from `import_elevation` (it names the elevation tiles needed: ask before each download) or
  drawn from what the place is known for; the climate the place has; say what is simplified.
- **From a sketch** (a picture): read its coasts, rivers, hills and starts into features with metre
  positions; `import_heightmap` if it is a height picture.
- **A Nile-like map**: say the conditions it needs (a desert or steppe latitude, a river at least 40 m
  wide entering and leaving over the edges, a flood plain) and that the river is the map's lifeline:
  fords, farmland on the plain, desert beyond.

## 5. The tools, in the order a map is made

1. `catalog`: what can go on a map.
2. `new_map`, `set_map`: the map, its size, players, description and climate.
3. `plan_terrain`: the land and the rivers.
4. `set_material_rules`: the ground.
5. `set_water`: the seas, lakes, falls and far land.
6. `set_bases`, `set_scatter`: the bases, resources, forests and ruins.
7. `check`, `describe_map` (the climate it derives), `water_report`, `objects_report`, `preview`: the
   checks and the pictures.
8. `live_open` / `live_op` / `live_close`: edits in the running game.

Each tool's description lists its keys. Keep your own calls as a recipe file
(`{"name", "about", "calls": [[tool, args], ...]}`, `{map}` for the map's name) so the map can be built
again after every fix.
