---
title: 选项
order: 30
translation-of: 67ac7608e9a7
---

# 选项 <!-- #options -->

wkbai 的设置：图形、操作和按键、界面、声音、显示、联机和智能体控制。这些页面为每项设置单独列出条目，说明它的作用、范围和默认值；图形设置还会说明性能开销。

![选项界面，图形 > 视野与雾](shot:options-view)

> wkbai：wkbai 的其他窗口（统计、时间线、地图编辑器的面板、环境面板和开发者窗口）都采用 Warrior Kings 的配色：深棕色窗口，青铜色的标题栏、标签和按钮，金色的勾选标记和滑块，羊皮纸色的文字。

## 打开选项 <!-- #opening-the-options -->

- **在主菜单：** 选项。
- **在游戏中：** 按 Esc 再选“选项”，或随时按 **F10**（按键 [`openOptions`](help:key/openOptions) 可以更改）。游戏在后面保持打开，大多数更改立刻就能看到。

## 标签 <!-- #the-tabs -->

最上面一排标签是各个分组；图形、操作和声音还有第二排，列出它们的页面。

| 标签 | 页面 |
|---|---|
| **图形** | [质量](graphics/quality.md)、[视野与雾](graphics/view-fog.md)、[天空与天气](graphics/sky-weather.md)、[阴影与光照](graphics/shadows-light.md)、[水体](graphics/water.md)、[地形与草地](graphics/terrain-grass.md)、[模型](graphics/models.md)、[画面](graphics/picture.md)、[抗锯齿](graphics/anti-aliasing.md)、[特效](graphics/effects.md) |
| **操作** | [键盘](controls/keyboard.md)、[鼠标](controls/mouse.md)、[镜头](controls/camera.md) |
| **界面** | [界面](interface.md) |
| **声音** | [常规](sound.md)、[环境音](ambience.md) |
| **系统** | [系统](system.md) |
| **联机** | [联机](online.md) |
| **智能体控制** | [智能体控制](agent-control.md) |

每个分组都会记住你上次打开的页面。有些设置在菜单里根本没有，见[菜单中没有的设置](config-file.md)。

## 设置的种类 <!-- #the-kinds-of-setting -->

- **开 / 关闭：** 切换该设置的按钮。
- **选择：** 按钮显示当前选项；每次点击换到下一个，最后一个之后又回到第一个。
- **滑块：** 拖动滑钮，数值显示在后面。
- **文本：** 可以输入的文本框；为空时显示灰色提示，并使用默认值。
- **变灰：** 在其他设置的当前状态下，这项设置不起作用（它的条目会说明需要什么）。
- **（重启后）：** 按“确定”时保存，但要到 wkbai 下次启动才生效。
- **一页放不下：** 页面右边缘会出现滚动条：拖动它，点击滑轨直接跳转，或使用鼠标滚轮。

## 确定和取消 <!-- #ok-and-cancel -->

- **确定**把所有更改保存到设置文件 `wkconfig.json`，并应用需要这一步的更改，例如音量、扩展地图和联机设置。
- **取消**（或 Esc）把所有设置恢复到打开选项时的样子，按键也一样。

## 默认 <!-- #default -->

除质量页外，每个图形页面左下角都有**默认**按钮，可把该页设置恢复为 wkbai 的默认值。这些默认值并不是你所选[图形质量](graphics/quality.md)的设置：要恢复那些设置，请重新选择一次质量。其他页面保持不变。按“确定”保留更改，按“取消”则连同其他更改一起撤销。

## 图形设置从哪里入手 <!-- #where-to-start-with-graphics -->

[图形](graphics/index.md)说明了每个页面的作用、哪些设置开销最大，以及电脑较慢时该调低什么。

> wkbai：原版的选项只有寥寥几页、少量设置。wkbai 的选项是自己的，数量多出许多倍，用原版的滑块和按钮绘制。原版中仍有意义的开关（镜头快速跳转、单击选中所有单位、3D 音效）也都在这里。
