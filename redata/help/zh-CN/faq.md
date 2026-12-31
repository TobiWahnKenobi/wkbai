---
title: 常见问题
order: 920
translation-of: aec137de788a
---

# 常见问题 <!-- #questions-and-answers -->

常见问题的简短回答，每条都附有详细说明的链接。

## 入门 <!-- #getting-started -->

**我需要原版游戏吗？**
需要。wkbai 不含 *Warrior Kings: Battles* 的任何部分；它读取你自己那份游戏的文件（[安装 wkbai](install.md)）。

**wkbai 会改动我的游戏文件夹吗？**
不会，它只读取。存档、设置和其他一切都放在 wkbai 的文件夹和你自己的文件夹中（[文件与文件夹](files.md)）。

**能在 Linux 或 Mac 上运行吗？**
还不能：wkbai 目前只支持 64 位 Windows。

**为什么第一次启动这么慢？**
wkbai 会为你的显卡准备一次着色器，并保存下来。以后启动就快得多（[疑难解答](troubleshooting.md#the-game-runs-slowly)）。

**怎样恢复默认设置？**
关闭 wkbai，删除它文件夹中的 `wkconfig.json`。你的按键设置也会丢失，wkbai 会重新寻找游戏（[疑难解答](troubleshooting.md#wkbai-doesnt-start)）。

## 游玩 <!-- #playing -->

**我该从哪里开始？**
从[你的第一场遭遇战](getting-started.md)或[教程](ui/frontend/tutorial.md)开始。

**怎样查看某个按钮或单位的帮助？**
把光标指向它并按 F1，或右键点击它并选择“帮助”（[使用帮助](using-help.md)）。

**可以更改按键吗？**
可以，全部都能改，每个操作可设两个按键（[键盘](options/controls/keyboard.md)）。

**能载入原版游戏的存档吗？**
能。wkbai 以原版格式读写存档（[存档与录像](mechanics/saves-and-replays.md)）。

**能继续我在原版游戏中开始的战役吗？**
不能。wkbai 把战役保存在自己的文件中，无法读取原版的档案（[战役](ui/frontend/campaign.md)）。

**为什么是夜里？为什么我的农田光秃秃的？**
你在大厅的[“季节与天气”标签页](ui/frontend/skirmish/weather.md)中开启了昼夜或季节。它们默认关闭。见[昼夜](mechanics/day-night.md)和[季节与天气](mechanics/seasons-weather.md)。

**为什么我的农民到晚上就不干活了？**
开启昼夜后，他们可能会在夜间进屋睡觉，农夫也可能在屋内过冬（[农民过夜与过冬](mechanics/peasant-lodging.md)）。

**有作弊功能吗？**
没有原版的聊天作弊码。遭遇战可以开启[作弊模式](ui/frontend/skirmish/weather.md#cheat-mode)，从而使用[开发者与作弊工具](controls/developer-tools.md)。多人游戏中始终不可用。

**能让游戏变快或变慢吗？**
能，用小键盘的 + 和 −：每按一次，速度加倍或减半（[顶栏](ui/hud/top-bar.md)）。

**能重看一场对局吗？**
开始前在大厅设置中开启“录制对局”，之后打开“载入游戏 > 录像”（[存档与录像](mechanics/saves-and-replays.md#recordings)）。

## 对手与多人游戏 <!-- #opponents-and-multiplayer -->

**AI将领太被动，或者太难对付，能改什么？**
在大厅中更改他们的级别，或选用好战AI、内阁AI、Lua AI（[电脑对手](mechanics/ai-opponents.md)）。

**能和使用原版游戏的人对战吗？**
不能。wkbai 有自己的联机方式；原版的在线服务 GameSpy 已经关闭（[多人游戏](mechanics/multiplayer.md)）。

**怎样通过互联网一起玩？**
创建房间，把你的地址告诉朋友，或使用匹配服务器（[多人游戏](ui/frontend/multiplayer/index.md)、[联机选项](options/online.md)、[架设 Nakama 服务器](multiplayer/nakama-server.md)）。

## 模组与画面 <!-- #mods-and-the-look -->

**能用 WKB Plus 之类的模组吗？**
能。wkbai 按原版的方式载入它们，还可以在“模组”界面中启用、停用和排列顺序（[模组](ui/frontend/mods.md)）。

**画面能和原版一样吗？**
能。在 `wkconfig.json` 中把 `enhancedGraphics` 设为 `false`（[菜单中没有的设置](options/config-file.md#enhancedgraphics)），或把图形选项都设为“原版”（[图形](options/graphics/index.md)）。

**我的电脑很慢，该调低什么？**
[电脑较慢时](options/graphics/index.md#on-a-slower-computer)按效果大小列出了各项设置，效果最明显的在前。

## 问题 <!-- #problems -->

**wkbai 崩溃了，怎么办？**
它保存了崩溃报告，并告诉了你位置。见[wkbai 崩溃时](troubleshooting.md#when-wkbai-crashes)。

**wkbai 是游戏原制作者做的吗？**
不是。它是独立的爱好者项目，与 Black Cactus Games 和 *Warrior Kings* 的权利人没有关联（[关于 wkbai](about.md)）。
