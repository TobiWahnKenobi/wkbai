---
title: Mods
order: 230
translation-of: dc624d97d3bb
---

# Mods <!-- #mods -->

A mod adds to or replaces the game's files. wkbai reads the rules from the game set, so a mod can change nearly every rule on these pages. How to switch mods on and off is in [the Mods screen](help:ui/frontend/mods).

## What a mod can change <!-- #what-a-mod-can-change -->

| Kind | What it changes |
|---|---|
| **The game set** (`Warrior Kings Game Set\*.cpp`, `.gsf`) | the rules: units, buildings, costs, hit points, damage, research, upkeep, alignment, victory, the AI's scripts |
| **Maps and levels** | new maps, campaign levels, scenarios; also wkbai's own [map folders](../ui/editor/map-format.md) in the mod's `Maps` folder |
| **Models, textures, sounds, music** | how things look and sound (wkbai also takes `.png`, `.dds` and `.ktx2` textures of any size in place of the originals) |
| **Lua scripts** | the menus and the in-game interface; new menu entries and screens |
| **Campaigns** (`Campaigns\<id>\campaign.json`, format 3) | new campaigns beside Kingmaker, or Kingmaker changed ([making campaigns and missions](campaigns-and-missions.md)) |
| **Texts** (`Languages\Add\<name>.txt`, format 3) | new lines of the game's texts, or lines changed, by key (below) |
| **Lua AIs** (`LuaAI\<name>.lua`) | new computer players, chosen per position in the lobby ([AI opponents](ai-opponents.md)) |

- A mod ships only its own files. A file with the same path as a game file replaces it.
- The help's tables of costs and hit points read the loaded game set, so they show a mod's own numbers.
- **wkbai's own fixes to the game set** are kept in a folder of patches (`Warrior Kings Game Set\wkbai patches`) that loads after the game set. A mod can replace a patch with its own copy, or add patches of its own. The current patches fix the King of the Hill ending, make lightning only scratch buildings, add the winter crafts bonus, and let snow on a roof protect a building from fire (`Snow and Fire.cpp`, [rain and snow on burning buildings](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- WKB.exe knows a few dozen script keywords that no shipped script uses. wkbai supports all of them, so mods written for the original that use them work.

## Replacing models and textures <!-- #replacing-models-and-textures -->

wkbai reads more kinds of model and texture than the original, so a mod can bring new art without the game's old tools.

- **glTF models:** a file `X.glb` or `X.gltf` beside a game model `X.mesh3`, at the same path, is drawn in its place. It may be in a mod, or in the `saved` folder of [your own folder](../files.md#your-own-folder). A glTF model has at most 65,535 vertices and no animation of its own, and keeps the original model's attachment points (flags, smoke, the place where new units appear).
- **Exporting the game's models:** `"exportGltf": ["Warrior Kings Game Set\\Buildings\\Manor"]` in `wkconfig.json` writes each model of that folder and its subfolders (or a single `.mesh3` named there) as a `.glb` file into the `exported` folder of your own folder, at its own path. wkbai then closes. Take the setting out again afterwards. Edit an exported model and put it into `saved` at the same path to try it, for example `saved\Warrior Kings Game Set\Buildings\Manor\Fully Built\DEFAULT.glb`.
- **Material maps:** beside a texture `T.tga`, the files `T_albedo`, `T_normal`, `T_orm` (ambient occlusion, roughness and metalness) and `T_emissive` (light of its own, such as lit windows), each `.png`, `.tga`, `.dds` or `.ktx2`, give the enhanced renderer more detail for every model that uses that texture. They show best with [Model highlights](../options/graphics/models.md#model-highlights) on. A `T_height` map adds relief ([parallax occlusion mapping](../options/graphics/models.md#parallax-occlusion-mapping-models)).

When a mod's rules name a mouse pointer picture the mod doesn't bring, wkbai uses the game's normal pointer and says so in its log.

## Material maps for the ground <!-- #material-maps-for-the-ground -->

The ground's pictures (`Maps\Map_Textures\<name>`, each an atlas of 4 x 4 cells) can have material maps too, beside a mod's replacement picture in the same folder; any of them may be missing:

- **`<name>_normal`:** the surface's bumps as a normal map (+z out, the DirectX layout). Without it, the game's own bump map is used as before.
- **`<name>_orm`:** occlusion, roughness and metalness, so the ground catches the sun and the sky as the models do. Without it, the ground is lit as before.
- **`<name>_height`:** the relief for [parallax occlusion mapping](../options/graphics/terrain-grass.md#parallax-occlusion-mapping-terrain): white is the surface, black 12 cm below it.

The maps cover the whole atlas in the picture's own layout, cell for cell. Blur and make mipmaps within each cell, never across a cell's edge, since the cells are unrelated pictures. They are read as linear data, not sRGB, and the normal map should match the height map's slopes.

The ground's [generated transitions](../ui/editor/map-format.md#generated-transitions) are blended from the pictures as loaded, a mod's included, and made again on the next load when a mod changes one of them. To make them all anew, delete `saved\Maps\Map_Textures\Generated` in your user folder.

## Levels that name what the game set lacks <!-- #levels-that-name-what-the-game-set-lacks -->

A level made for another game set, or for a mod that isn't on, can give its objects orders or tasks that the game set you play with doesn't have. wkbai still loads it:

- **An order the game set doesn't have** is left out.
- **A task it doesn't have** is replaced by the order's own task where there is one, else left out.

An order with no tasks at all, which a mod's game set could define, is refused when it is given.

Each one writes a line starting with `WARNING:` to the game's log (the console window, see [the log](../troubleshooting.md#the-log)), with the object and the name. If a map behaves oddly, look there first: it often means a mod the map needs is off ([the Mods screen](../ui/frontend/mods.md)).

## Load order <!-- #load-order -->

- **Original order** (the default): as in the original game, the newest copy of each file wins, whichever mod or archive holds it. Mods like WKB Plus rely on this.
- **Your own order:** move a mod up or down on the Mods screen; then mods lower in the list override those above them.
- A mod's `mod.json` can name the mods it needs. A missing one is shown in red; the mod still loads.

## Mod format 3 <!-- #mod-format-3 -->

A mod's `mod.json` says which format it is made for (`"wkbai": 3`). Format 3 adds two things:

- **Campaigns:** `Campaigns\<id>\campaign.json` in the mod, with its missions ([making campaigns and missions](campaigns-and-missions.md)). The Mods screen names a mod's campaigns, and the campaign screen lists them.
- **Texts by key:** a file `Languages\Add\<name>.txt`, written as the game's `Language.txt` (`KEY "text"`), is merged into the game's texts: new keys are added, and a key the game has is replaced. Name the file after your mod, since files of the same name replace each other as any game file does. A file that is valid UTF-8 throughout is read as UTF-8, any other as the game's own text is.

Mods of format 1 or 2, or with no format, load as before. A mod of a newer format than your wkbai reads is marked "made for a newer wkbai" and still loads.

## Mods in multiplayer <!-- #mods-in-multiplayer -->

Every computer loads the game set and the map itself, and by default runs the whole game too ([lockstep](multiplayer.md)), so the rules must match:

- **Logic mods** (game set scripts, maps, levels and saves) must be the same as the host's.
- **Looks-only mods** (models, textures, sounds, interface scripts) are free: each player may use their own.
- **The host's choice** (lobby settings): the same logic as the host (default), the host sends its logic mods to guests for this game, no mods at all, or only the host's mods. A guest who doesn't fit is told why. When the host sends its mods, a guest whose computer can't write one of them (a full disk, say) is not let in with half of them: the lobby's refusal says "The host's mods can't be used" and which file. The mods left over from an earlier game are cleared first.

![The Mods screen with two mods enabled](shot:mech-mods-screen)
