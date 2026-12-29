---
title: Installing and starting wkbai
order: 2
translation-of: 42aa9ded49f7
---

# Installing and starting wkbai <!-- #installing-and-starting-wkbai -->

wkbai is a new engine for *Warrior Kings: Battles*. It brings no game of its own: it reads the maps, models, sounds and rules from your copy of the game.

## What you need <!-- #what-you-need -->

- **Your own copy of *Warrior Kings: Battles*.** wkbai needs its file `data.bcp`. wkbai never changes the game's folder; it only reads from it.
- **64-bit Windows.** wkbai runs only on Windows for now.
- **A graphics card and driver for Direct3D 12 or Vulkan.** wkbai draws with one of them (see [Renderer](options/system.md#renderer)).
- **For ray tracing (optional):** a graphics card that can trace rays from its shaders. Without one, the ray-traced settings fall back to the ordinary way ([ray tracing](options/graphics/index.md#ray-tracing)).

## What's in the package <!-- #whats-in-the-package -->

wkbai comes with an installer. It asks where your game is and suggests the Steam copy if it finds one. It installs wkbai for your Windows user only, without administrator rights, normally into `%LOCALAPPDATA%\Programs\wkbai`; it refuses the game's own folder. The Start menu then has **wkbai** and **wkbai help** (these pages in your web browser).

wkbai's folder holds:

- `wkbai.exe`, the program, and the DLL files it needs;
- the `redata` folder: the menus, the interface scripts, the Lua AIs and this help;
- `LICENSE`, `README.md`, `THIRD-PARTY-NOTICES.md`, the `licenses` folder and `SOURCE.txt`: the licences and where the source code is ([about wkbai](about.md)).

If you got wkbai as a zip file instead, unpack it into a folder of its own that you can write to, for example in your documents, and start it from there. Either way, keep all these files together.

## The first start <!-- #the-first-start -->

Start **wkbai** from the Start menu, or `wkbai.exe` in its folder. On the first start wkbai:

1. **Looks for the game.** If the folder named in its settings has no `data.bcp`, it looks for the Steam installation of *Warrior Kings: Battles*, in Steam's own folder and in every Steam library folder. When it finds it, it remembers that folder.
2. **Finds out which game it is.** A folder with the *Battles* program or its `WKB_Plus.bcp` counts as *Warrior Kings: Battles*.
3. **Writes its settings file** `wkconfig.json` in the folder it was started from ([settings without a menu](options/config-file.md)).
4. **Makes your own folder,** `%APPDATA%\wkbai`, for saves, replays, campaigns and crash reports ([files and folders](files.md)).
5. **Plays the game's intro video**, if it is in the game folder, then shows the [main menu](ui/frontend/main.md). Esc, Space, Enter or a left click skips the video.

### The language <!-- #the-language -->

A wkbai that came with more than one language takes Windows' language on a new installation, if its translation is complete. Otherwise **Choose the language** comes before the main menu: click one. Those marked "Not complete: parts are in English" are still being translated. You can change it at any time in [Options > System > Language](options/system.md#language). Releases have English only so far, so they don't ask.

### Graphics and shaders <!-- #graphics-and-shaders -->

On the first start wkbai also chooses a [graphics quality](options/graphics/quality.md#on-the-first-start) for your graphics card; the [benchmark](options/graphics/quality.md#benchmark) in the Options finds the best one by measuring.

The first start, and the first time you load a map, take longer: wkbai prepares its shaders for your graphics card. It keeps them, so later starts are much quicker. After a driver update it prepares them once more.

Along with the game window, a text window opens. It shows what wkbai is doing (its log). Leave it open; closing it closes wkbai.

Then set up the game the way you like it in the [Options](options/index.md), or go straight to [your first skirmish](getting-started.md).

## When wkbai can't find the game <!-- #when-wkbai-cant-find-the-game -->

If the game isn't in a Steam folder, wkbai says that it can't find `data.bcp`, and closes. Then tell it where the game is:

1. Close wkbai.
2. Open `wkconfig.json` (in wkbai's folder) with a text editor, such as Notepad.
3. Set `gamePath` to the game's folder, the one that holds `data.bcp`. Write every backslash twice: `"gamePath": "D:\\Games\\Warrior Kings Battles",`
4. Save the file and start wkbai again.

You can also copy `data.bcp` (with the rest of the game's folder) into wkbai's own folder: the default `gamePath` is wkbai's folder itself.

## Updating wkbai <!-- #updating-wkbai -->

Run the new version's installer and keep the folder it suggests: your settings and the game's folder stay as they are. With a zip file, unpack the new version over the old one or into a new folder. Your saves, replays, campaigns and armies stay in your own folder and are found by every version. Copy `wkconfig.json` across if you unpack into a new folder and want to keep your settings.

> wkbai: the original game comes with a launcher, "Game Starter.exe". wkbai doesn't need it: its main menu has all the options and the [mod manager](ui/frontend/mods.md).
