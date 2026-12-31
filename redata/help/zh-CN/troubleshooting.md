---
title: 疑难解答
order: 910
translation-of: ecdfc1ca4ff0
---

# 疑难解答 <!-- #troubleshooting -->

wkbai 无法启动、画面异常、运行缓慢或崩溃时该怎么办。

## wkbai 无法启动 <!-- #wkbai-doesnt-start -->

- **“找不到文件‘data.bcp’”：** wkbai 不知道游戏在哪里。在 `wkconfig.json` 中设定 `gamePath`（[安装 wkbai](install.md#when-wkbai-cant-find-the-game)）。
- **“wkconfig.json Parsing Error”：** 设置文件有错误，常见的是编辑后漏了逗号、引号或大括号。消息会说明位置。改正它，或删除 `wkconfig.json`：wkbai 会以默认设置启动，并写一个新文件。你的设置和按键会丢失，wkbai 会重新寻找游戏。
- **没有任何提示就立即关闭：** 查看文本窗口中的[日志](#the-log)，并按上面的方法检查 `wkconfig.json` 有没有错误。
- **用错了显卡，** 或更改[渲染器](options/system.md#renderer)后无法启动：打开 `wkconfig.json`，设定 `"diligentBackend": "d3d12"`（或 `"vulkan"`）来选择渲染器，设定 `adapterIndex` 来选择显卡（[菜单中没有的设置](options/config-file.md#adapterindex)）。

## 画面问题 <!-- #graphics-problems -->

- **“GPU 设备丢失”：** 显卡停止了工作（驱动程序重置或显卡卡死），wkbai 无法继续绘制，于是给出提示并关闭，而不是崩溃。日志会写明 Windows 给出的原因。如果再次发生，请调低图形设置或更新显卡驱动程序。（Direct3D 12。）
- **某个渲染器有问题**（黑块、闪烁、载入地图时崩溃）：在[选项 > 系统](options/system.md#renderer)中切换 Direct3D 12 和 Vulkan，然后重新启动。同时更新显卡驱动程序。
- **地面纹理发黑或错误：** wkbai 可能把游戏当成了最初的 *Warrior Kings*。在 `wkconfig.json` 中设定 `"gameVersion": 2`（[gameVersion](options/config-file.md#gameversion)）。
- **高分辨率屏幕上画面模糊：** 开启[完整屏幕分辨率（高 DPI）](options/system.md#full-display-resolution-high-dpi)；如果界面因此变得太小，再调整[界面大小](options/system.md#interface-size)。
- **画面撕裂：** 开启[垂直同步](options/system.md#v-sync)。
- **有些地方看起来与原版不同：** 把 [enhancedGraphics](options/config-file.md#enhancedgraphics) 设为 `false`，就会像原版那样绘制游戏，不带 wkbai 的效果。

## 游戏运行缓慢 <!-- #the-game-runs-slowly -->

- 开启[显示 FPS](options/system.md#show-fps)查看帧率。
- 先调低最耗性能的图形设置：[电脑较慢时](options/graphics/index.md#on-a-slower-computer)按顺序列出了它们。[升频](options/graphics/anti-aliasing.md#upscaling-amd-fsr)代价最小，收效最大。
- **第一次启动和第一次载入地图很慢：** wkbai 会为你的显卡准备一次着色器，更新驱动程序或 wkbai 之后会再准备一次；水体设为“极高”时可能要几分钟。以后启动快得多。
- **载入某张地图很久：** [扩展地图](options/graphics/terrain-grass.md#extend-map)会生成地图边缘之外的陆地，设为“极高”时最多约 12 秒。[将远景陆地保存在硬盘上](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)能让同一张地图下次载入更快。
- **游戏本身变慢**（单位移动缓慢，速度栏显示的速度低于你选择的）：电脑跟不上模拟计算。即使有八名玩家也很少发生；减少AI将领会有帮助。

## wkbai 崩溃时 <!-- #when-wkbai-crashes -->

wkbai 会写一份崩溃报告，并告诉你位置：你自己文件夹的 `crashes` 文件夹 `%APPDATA%\wkbai\crashes` 中的 `crash-<date>-<time>.dmp` 文件（[文件与文件夹](files.md#your-own-folder)）。

报告崩溃的步骤：

1. 写下你当时在做什么：地图、界面、最后一道命令。
2. 附上 `.dmp` 文件和[日志](#the-log)。
3. 发送给 wkbai 项目；`wkbai.exe` 旁边的 `SOURCE.txt` 写明了地址。

报告记录程序崩溃时的状态，供程序员用调试器查看。其中不含游戏文件。

## 日志 <!-- #the-log -->

随 wkbai 打开的文本窗口显示它的日志：载入了什么，使用哪个游戏文件夹和哪些模组，匹配服务的消息，以及错误。关闭这个窗口就会关闭 wkbai。

要把完整日志存成文件，请在 wkbai 文件夹中打开命令提示符，这样启动 wkbai：

```
wkbai.exe > wkbai-log.txt
```

日志就会写入 `wkbai-log.txt`，而不是显示在窗口中，一直记录到崩溃为止。

## 其他问题 <!-- #other-problems -->

- **某个模组有问题：** 在[模组界面](ui/frontend/mods.md)中停用它，或改回**原始顺序**。
- **按键不起应有的作用：** 使用“键盘”页面上的[全部恢复默认](options/controls/keyboard.md#reset-all-to-defaults)。
- **战役过场中无法点击或移动镜头：** 关卡在过场期间锁定了界面（[界面锁定时](ui/hud/index.md#when-the-interface-is-locked)）。点击过场窗口中的按钮即可解除；Esc 仍能打开菜单。
- **其他玩家无法加入你的对局：** 创建的房间使用网络端口 1234，UDP（[hostPort](options/config-file.md#hostport)）。防火墙必须放行 wkbai。如果通过互联网又不使用匹配服务，端口必须能到达你的电脑，可能需要在路由器上转发。见[多人游戏](ui/frontend/multiplayer/index.md)和[联机](options/online.md)选项。
- **有玩家从大厅掉线：** 房主只能看到对方的连接中断。对方电脑上的[日志](#the-log)会写明原因，那一行以 `Lobby: left it:` 开头（按了“返回”按钮、未下载房主的地图、被拒绝）。
- **帮助显示空框而不是截图：** 你的电脑上还没有截取这些图片（[使用帮助](using-help.md#the-help-window)）。
