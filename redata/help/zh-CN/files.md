---
title: 文件与文件夹
order: 3
translation-of: 436a4a06c693
---

# 文件与文件夹 <!-- #files-and-folders -->

wkbai 使用三个文件夹：从游戏的文件夹读取，把设置放在自己旁边，其他一切都写入你自己的文件夹。

## 游戏的文件夹 <!-- #the-games-folder -->

你的 *Warrior Kings: Battles* 所在的文件夹，里面有 `data.bcp`。wkbai 只从中读取，从不写入。对应的设置是 `gamePath`（[安装 wkbai](install.md#when-wkbai-cant-find-the-game)）。

与原版游戏一样，`data.bcp` 旁边的压缩包（`.bcp`）和游戏的 `data` 文件夹会作为模组读取（[模组界面](ui/frontend/mods.md)）。游戏自己 `saved` 文件夹中的存档也能载入。

## wkbai 的文件夹 <!-- #wkbais-folder -->

安装 wkbai 的文件夹，通常是 `%LOCALAPPDATA%\Programs\wkbai`，或你解压到的文件夹（严格地说，是启动 wkbai 时所在的文件夹）：

- **`wkconfig.json`：** 你的全部设置，包括按键（[菜单中没有的设置](options/config-file.md)）。
- **`mods`：** 你的模组文件夹，每个都有自己的 `mod.json`。可以用设置 `modsPath` 指向别的文件夹。
- **`redata`：** wkbai 自己的菜单、界面脚本、Lua AI 和本帮助。不要改动它：更新时会整个替换。

## 你自己的文件夹 <!-- #your-own-folder -->

`%APPDATA%\wkbai`：把它输入 Windows 资源管理器的地址栏即可打开。wkbai 写入的一切都在这里：

| 文件夹或文件 | 内容 |
|---|---|
| `saved\Save_Games` | 你的存档（[游戏另存为](ui/frontend/save.md)） |
| `saved\Recordings` | 录制的对局，每局一个文件夹（[存档与录像](mechanics/saves-and-replays.md)） |
| `saved\Campaigns` | 你的战役（[战役](ui/frontend/campaign.md)），以及自制战役，各有自己的文件夹（`saved\Campaigns\<id>\campaign.json`，[制作战役与任务](mechanics/campaigns-and-missions.md)） |
| `saved\Armies` | 你保存的瓦尔哈拉军队（[军队招募](ui/frontend/skirmish/army.md)） |
| `saved\Warrior Kings Game Set\AI Generals` | 你制作的AI将领（[AI将领编辑器](ui/frontend/general-editor.md)） |
| `saved\Unlocked Levels.txt` | 战役中已解锁的关卡 |
| `saved` 中的其他文件夹 | 你在地图编辑器中制作的地图，以及替换游戏文件的文件（见下文） |
| `crashes` | 崩溃报告（[疑难解答](troubleshooting.md#when-wkbai-crashes)） |
| `shadercache` | 为你的显卡准备的着色器；可以放心删除，wkbai 会重新生成 |
| `farlandcache` | 地图边缘之外的陆地，保存在硬盘上（[扩展地图](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)）；可以放心删除 |
| `mapcache` | 每张地图的水域、海岸和会被淹的土地，计算一次后保存，下次载入更快；最多 512 MB，90 天没玩过的地图会被清除；可以放心删除，wkbai 会重新生成（在 `wkconfig.json` 中设 `"mapDataCache": false` 可关闭） |
| `help\shots` | 本帮助显示的截图（截取之后才有） |
| `HostMods` | 多人游戏房主发给你的模组，只供那一局使用；对局结束后 wkbai 会删除它们 |
| `chronicles` | 你导出为 Markdown 或网页的时间线（[导出](ui/hud/chronicle.md#export)） |
| `exported` | 为制作模组而导出的模型（[模组](mechanics/mods.md#replacing-models-and-textures)） |
| `plugins` | 你自己的匹配插件和升频器插件（如果有）；用于 [FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4) 的 AMD 文件则放在 wkbai 文件夹的 `plugins\fsr4` 中 |
| `agent` | 通过[智能体控制](options/agent-control.md)操作的程序截取的画面 |
| `matchmaking.json` | 本机用于在线匹配的 ID |

**`saved` 中的文件会替换游戏中路径相同的文件，** 前提是游戏和模组中都没有它。模组也会用到这一点。

**换个位置：** `wkconfig.json` 中的设置 `userPath` 可以把你自己的文件夹移到别处，例如 `"userPath": "D:\\wkbai-files",`。此后 wkbai 使用那个文件夹，不再查看 `%APPDATA%\wkbai`。

**从 wkbre2 而来：** wkbai 以前叫 wkbre2。第一次启动时，wkbai 会把旧的 `%APPDATA%\wkbre2` 文件夹复制到 `%APPDATA%\wkbai`。旧文件夹保持原样。

## 备份 <!-- #backing-up -->

要保住你的对局，请复制你自己文件夹中的 `saved` 文件夹，以及 wkbai 文件夹中的 `wkconfig.json`。其他都不需要备份：那些文件夹会自动重新生成。
