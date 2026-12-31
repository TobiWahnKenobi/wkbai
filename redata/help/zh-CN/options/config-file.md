---
title: 菜单中没有的设置
order: 90
translation-of: 479fcce2e1a5
---

# 菜单中没有的设置 <!-- #settings-without-a-menu -->

所有设置都保存在一个文件里：wkbai 文件夹中的 `wkconfig.json`（[文件与文件夹](../files.md#wkbais-folder)）。wkbai 启动时读取它，你在选项中按“确定”时写入。写入要么全部完成，要么完全不写，所以写入途中崩溃或断电，设置仍保持原样。有几项设置在菜单里没有位置：它们用于特殊环境，或由菜单自己保存。关闭 wkbai 后，可以用文本编辑器在文件里修改。文件中没有写的设置取默认值。

文件是 JSON 格式：名称加引号，后面是冒号和值，各项用逗号隔开，例如 `"introVideo": false,`。

## gamePath <!-- #gamepath -->

*Warrior Kings: Battles* 的安装文件夹，wkbai 从这里读取游戏文件。默认为 `"."`，即 wkbai 运行时所在的文件夹。如果该文件夹没有 `data.bcp`，wkbai 会查找 Steam 版游戏，并把 `gamePath` 设为它的位置（[安装 wkbai](../install.md#the-first-start)）。每个反斜杠都要写两次：`"D:\\Games\\Warrior Kings Battles"`。

## gameVersion <!-- #gameversion -->

文件属于哪个游戏：`2` 是 *Warrior Kings: Battles*，`0` 是最初的 *Warrior Kings*。wkbai 首次启动时自动设置：游戏文件夹里有 *Battles* 的程序或它的 `WKB_Plus.bcp`，就是 *Battles*。如果地面显示为黑色或纹理错误，请检查它是否为 `2`。

## userPath <!-- #userpath -->

你自己的文件夹，存放存档、录像、战役和崩溃报告。不写（默认）就是 `%APPDATA%\wkbai`。见[文件与文件夹](../files.md#your-own-folder)。

## enhancedGraphics <!-- #enhancedgraphics -->

`true`（默认）：使用 wkbai 的增强渲染器，原版没有的图形选项都需要它。`false`：按原版的方式绘制游戏。重启后生效。

## adapterIndex <!-- #adapterindex -->

电脑有多块显卡时使用哪一块，填编号（0、1……）。默认为 `-1`：由系统选择。

## windowWidth 和 windowHeight <!-- #windowwidth-and-windowheight -->

窗口化[显示模式](system.md#display-mode)下的窗口大小，以像素为单位。默认 1280 x 720。

## ssaoRadius <!-- #ssaoradius -->

[环境光遮蔽](graphics/shadows-light.md#ambient-occlusion)的作用范围，以游戏单位计：默认 2.5。它的强度在选项中设置（[环境光遮蔽强度](graphics/shadows-light.md#ambient-occlusion-strength)）。

## fogOfWarBrightness <!-- #fogofwarbrightness -->

已探索、但目前没有任何己方单位看见的土地，在[战争迷雾](help:mechanic/fog-of-war)下有多亮：0（黑色）到 1（与看得见的土地一样亮）。默认 0.55。

## stainedGlass <!-- #stainedglass -->

`true`（默认）：左下面板的彩绘玻璃窗画成能折射光线的真实玻璃。`false`：和原版一样是平面图片。

## skyLight <!-- #skylight -->

`true`（默认）：开启[模型高光](graphics/models.md#model-highlights)时，模型周围的光照和反射带上天空的颜色。

## skyMultiScatterFix <!-- #skymultiscatterfix -->

`true`（默认）：使用[物理天空模型](graphics/sky-weather.md#sky-model)时，正午的天空是浅蓝色，黎明和黄昏更蓝。`false`：早期版本的天空，正午是深藏青色。霞霭、反射和来自天空的光照，两种设置下都相同。

## modelSpecular <!-- #modelspecular -->

开启模型高光时，模型上高光的强度。默认 1。

## terrainOriginalLight <!-- #terrainoriginallight -->

`true`（默认）：背向太阳的山坡至少保留一点亮度，和原版一样。未开启[天空光照](graphics/shadows-light.md#light-from-the-sky)时使用。

## chimneySmoke <!-- #chimneysmoke -->

`true`（默认）：带烟囱的高清模型会冒烟。

## drips <!-- #drips -->

`true`（默认）：带滴水效果的高清模型会滴水。

## forest <!-- #forest -->

`true`（默认）：静止的树木由显卡保存和绘制，在有大片森林的地图上快得多（[树木随风摆动](graphics/terrain-grass.md#trees-in-the-wind)）。`false`：每棵树都按老办法逐棵绘制。

## introVideo <!-- #introvideo -->

`true`（默认）：如果游戏文件夹里有原版的开场动画，就在主菜单之前播放。`false`：直接进入菜单。

## playerName <!-- #playername -->

你在多人游戏中的名字，由[多人游戏界面](../ui/frontend/multiplayer/index.md#name)设置。

## joinAddress <!-- #joinaddress -->

你上次加入的地址，由多人游戏界面的[房主地址](../ui/frontend/multiplayer/index.md#host-address)设置。默认为 `localhost`。

## hostPort <!-- #hostport -->

创建房间时使用的网络端口，也是查找局域网游戏时询问的端口：默认 1234。其他玩家用 `address:port` 加入。

## hostBind <!-- #hostbind -->

创建房间时，如果电脑有多个网络地址，在哪个地址上接受其他玩家。默认：全部。

## modsPath <!-- #modspath -->

[模组管理器](../ui/frontend/mods.md)查找模组文件夹的位置。默认为 `mods`。

## modAllowList <!-- #modallowlist -->

供选择了**模组：仅限房主的模组**的房主使用：除房主自己的模组外，其他玩家还可以使用哪些模组。写成文件夹名或 ID 的列表，例如 `["BetterTrees", "hd-music"]`。

## gfxValidation <!-- #gfxvalidation -->

`true`：图形接口检查每次调用并报告错误，速度慢得多。只用于查找图形错误。默认为 `false`。

## madeSwimAnimations <!-- #madeswimanimations -->

`true`（默认）：没有游泳动画的单位，由 wkbai 用行走动画生成一个，游泳时画在水面上（[游泳](../mechanics/water-and-currents.md#swimming)）。`false`：不生成；游泳的单位播放放慢的行走动画。

## editorSaveFormat <!-- #editorsaveformat -->

[地图编辑器](../ui/editor/saving.md#save-map)的保存格式。不写（默认）：wkbai 自己的地图文件夹，`saved\Maps\<name>.wkbai`。`"original"`：改用原版游戏的文件，即 `.lvl` 关卡和 `.bcm` 地图，和 wkbai 早期版本一样（[原版格式](../ui/editor/saving.md#saving-in-the-original-format)）。

## hiddenWindow <!-- #hiddenwindow -->

`true`：游戏启动时窗口隐藏。它照常绘制，性能测试的截图也照常拍摄，只是屏幕上什么都看不到；供制作地图图片的工具使用。默认为 `false`。

## windowTitle <!-- #windowtitle -->

加在窗口标题里的名称，显示为 `wkbai - <name>`，便于区分同时运行的几个游戏。不写：使用环境变量 `WKBAI_TITLE` 中的名称（如果设置了）；否则标题只有 `wkbai`。

## 由菜单保存的设置 <!-- #kept-by-the-menus -->

文件里还有这些由各自菜单写入的设置：`graphicsPreset` 和 `graphicsPresetVersion`（保存设置时所选的[图形质量](graphics/quality.md)，供以后的更新使用；现在在这里修改不起作用）、`graphicsPresetNote`（更新改动了“极高”之后，质量页还要显示一次的提示）、`keyBindings`（[键盘](controls/keyboard.md)页）、`matchmaking`（[联机](online.md)页；服务器本身见[架设 Nakama 服务器](../multiplayer/nakama-server.md)）、`disabledMods` 和 `modLoadOrder`（[模组界面](../ui/frontend/mods.md)），以及 `agentControl`（[智能体控制](agent-control.md)页）。其他选项都以各自的名称保存；它们的帮助 ID（`option/<name>`）中就包含这个名称。
