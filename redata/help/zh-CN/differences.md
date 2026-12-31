---
title: wkbai 与原版游戏
order: 5
translation-of: bca05b8546e3
---

# wkbai 与原版游戏 <!-- #wkbai-and-the-original-game -->

wkbai 用新引擎运行 *Warrior Kings: Battles*。游戏本身，包括地图、单位、建筑和规则，都来自你自己的那份游戏。本页概述哪些保持不变、wkbai 增加了什么，以及哪些地方仍有差别。每一点都有链接通往相应页面；各页面用“wkbai”注记标明 wkbai 自己的内容。

## 保持不变的部分 <!-- #what-stays-the-same -->

- **规则。** wkbai 运行游戏自己的脚本（游戏数据集）：费用、生命值、伤害、研究、阵营倾向、AI将领的造王者脚本和胜利条件。少数修正以补丁形式放在游戏数据集旁边（[模组](mechanics/mods.md#what-a-mod-can-change)）。
- **游戏模式：** 标准模式和瓦尔哈拉模式的遭遇战、国王棋子、造王者[战役](mechanics/campaign.md)、[教程](ui/frontend/tutorial.md)和多人游戏。
- **界面：** 原版的布局、菜单、按钮、光标和窗口（[游戏内界面](ui/hud/index.md)）。
- **原版的按键，** 作为默认设置（[按键](controls/keys.md)）。
- **存档**采用原版格式，也能载入原版的存档（[存档与录像](mechanics/saves-and-replays.md)）。
- **为原版制作的模组，** 例如 WKB Plus，按原版的方式载入（[模组界面](ui/frontend/mods.md)）。
- **关闭 wkbai 的附加功能后**（没有季节，没有昼夜，使用原版图形设置），玩起来与原版一样。

## wkbai 增加的内容 <!-- #what-wkbai-adds -->

**图形**

- Direct3D 12 或 Vulkan，任意窗口大小，支持高分辨率屏幕（[系统](options/system.md)）。
- 视野可达整张地图，地图边缘之外也有陆地；全新的水面，流动的河流和瀑布，在 wkbai 自己的地图上有沿网格对角线的笔直悬崖（[沿对角线的悬崖](ui/editor/map-format.md#cliffs-across-the-diagonal)）；还有云、草、阴影、火光和天光、光线追踪、抗锯齿和升频（[图形](options/graphics/index.md)）。

**世界**

- [昼夜](mechanics/day-night.md)和[季节与天气](mechanics/seasons-weather.md)：雪、雨、洪水、结冰的河流、闪电和野火；农民夜间睡觉，冬季待在屋内（[农民过夜与过冬](mechanics/peasant-lodging.md)）；雨水能浇灭着火的建筑；还可以选择开启[只笼罩山谷、海岸或山顶的雾](mechanics/seasons-weather.md#the-kinds-of-fog)；[河流水流](mechanics/water-and-currents.md)会冲走单位，迫使它们游泳。这些全都默认关闭，要在大厅中开启。启用季节后，每张地图都有由纬度和地形决定的[气候](mechanics/climate.md)：从海洋性到亚北极，还有沙漠、季风，以及每年泛滥的河流绿洲。
- [风](ui/frontend/skirmish/wind.md)会吹动云、雨、烟、波浪、树木和草，掀起海浪，助长野火，使单位受冻，也会加快或减慢船只。默认开启，可在大厅的相应标签页中关闭。
- 外海的[潮汐涨落](mechanics/tides.md)：低潮时露出滩涂，涨潮时截断单位，船只会搁浅。默认开启，在同一个标签页中。
- 战争迷雾会记住你最后看到的树木（[战争迷雾](mechanics/fog-of-war.md#trees)）。

**玩法**

- 每个按键都能更改，每个操作可设两个按键（[键盘](options/controls/keyboard.md)）。
- 规模更大的对局：每位玩家最多 10,000 人口（[人口上限](ui/frontend/skirmish/settings.md#population-limit)），寻路很快，八人对局也能保持流畅。
- 任意游戏速度：每按一次，速度减半或加倍（[顶栏](ui/hud/top-bar.md)）。
- [单位履历与英雄](mechanics/unit-history.md)、[统计与时间线](ui/hud/chronicle.md)、建筑生命条和英雄名字。
- 整场对局的[录制与录像](ui/hud/replay-controls.md)，进度条会标出战斗。

**对手**

- AI将领的新选择：好战AI、内阁AI 和 Lua AI（[电脑对手](mechanics/ai-opponents.md)）。
- [智能体控制](options/agent-control.md)：你电脑上的程序可以代你操作，所有人都能看到这一点。

**菜单与工具**

- 可自定载入顺序的[模组界面](ui/frontend/mods.md)、[地图编辑器](ui/frontend/map-editor.md)、[AI将领编辑器](ui/frontend/general-editor.md)和本帮助。
- [自己的地图格式](ui/editor/map-format.md)：能保留地图作者手工修改的地图文件夹，任意数量的湖泊和河流流速；还有工具可以导入原版地图、列出地图上可放置的东西、描述一张地图，以及供 AI 助手设计地图的服务器。
- [更多选项](options/index.md)。
- 多人游戏有自己的联机方式、本地游戏列表、密码、观战、中途加入，玩家离开后由 AI 接管（[多人游戏](mechanics/multiplayer.md)）。

## 尚与原版不同之处 <!-- #not-yet-as-in-the-original -->

wkbai 仍在开发中。在这个版本里：

- **联机：** 原版的 GameSpy 服务已经关闭。wkbai 有自己的联机方式，不能与原版游戏对战（[多人游戏](mechanics/multiplayer.md)）。
- **作弊码：** 没有原版的聊天作弊码。wkbai 在遭遇战大厅中另有作弊模式（[作弊模式](ui/frontend/skirmish/weather.md#cheat-mode)）。
- **战役**保存在 wkbai 自己的文件中：无法载入原版的战役档案（[战役](ui/frontend/campaign.md)）。
- **移动：** 所有陆上单位都遵循同样的陆地规则（[移动与地形](mechanics/movement.md)）。
- **语音：** 选中单位时，它们不会应答（[选择](controls/selection.md)）。
- **伪装：** 伪装单位的提示会写出它的真实身份（[伪装与间谍](mechanics/disguises-and-spies.md)）。
- **存档：** AI 正在执行的计划在载入后重新开始（[存档与录像](mechanics/saves-and-replays.md#not-kept-by-a-save)）。
- **大厅默认值：** “清除战争迷雾”默认关闭（[“设置”标签页](ui/frontend/skirmish/settings.md)）。
