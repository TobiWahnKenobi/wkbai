---
name: wkbai-map-authoring
description: Make or change a wkbai (Warrior Kings Battles) map with the wkbai-author MCP tools. Use it when the user wants a new skirmish map, a map from a description, a real place or a sketch, or changes to an existing map (coasts, rivers, ground, forests, bases, ruins).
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
- Ask the user for the reference, the size (with suggestions by the number of players), the players,
  the latitude (as example regions) and the climate before building anything.
- Draw coasts as lines, never a rectangle.
- Every stream starts from springs and ends in water, along its valley.
- Run `check` and look at in-game `preview` shots of every feature before handing the map over.
- Then fix everything the user reports.

## 3. The tools, in the order a map is made

1. `catalog`: what can go on a map.
2. `new_map`, `set_map`: the map, its size and players.
3. `plan_terrain`: the land and the rivers.
4. `set_material_rules`: the ground.
5. `set_water`: the seas, lakes and far land.
6. `set_bases`, `set_scatter`: the bases, resources, forests and ruins.
7. `check`, `preview`, `water_report`, `objects_report`: the checks and the pictures.
8. `live_open` / `live_op` / `live_close`: edits in the running game.

Each tool's description lists its keys.
