---
title: 安装与启动 wkbai
order: 2
translation-of: b524ee2ffbae
---

# 安装与启动 wkbai <!-- #installing-and-starting-wkbai -->

wkbai 是 *Warrior Kings: Battles* 的新引擎。它本身不带游戏：地图、模型、声音和规则都从你自己的那份游戏中读取。

## 你需要什么 <!-- #what-you-need -->

- **你自己的一份 *Warrior Kings: Battles*。** wkbai 需要其中的 `data.bcp` 文件。wkbai 从不改动游戏文件夹，只从中读取。
- **64 位 Windows。** wkbai 目前只能在 Windows 上运行。
- **支持 Direct3D 12 或 Vulkan 的显卡和驱动程序。** wkbai 用其中一种来绘制画面（见[渲染器](options/system.md#renderer)）。
- **光线追踪（可选）：** 需要能在着色器中追踪光线的显卡。如果没有，光线追踪设置会退回普通方式（[光线追踪](options/graphics/index.md#ray-tracing)）。

## 安装包里有什么 <!-- #whats-in-the-package -->

wkbai 带有安装程序。它会询问游戏在哪里，找到 Steam 版时会直接建议使用。它只为你的 Windows 用户安装，不需要管理员权限，通常装到 `%LOCALAPPDATA%\Programs\wkbai`；它拒绝装进游戏自己的文件夹。安装后，开始菜单中会有 **wkbai** 和 **wkbai 帮助**（在网页浏览器中打开这些页面）。

wkbai 的文件夹里有：

- 程序 `wkbai.exe` 及其所需的 DLL 文件；
- `redata` 文件夹：菜单、界面脚本、Lua AI 和本帮助；
- `LICENSE`、`README.md`、`THIRD-PARTY-NOTICES.md`、`licenses` 文件夹和 `SOURCE.txt`：许可证，以及源代码在哪里（[关于 wkbai](about.md)）。

如果你拿到的是 zip 文件，请解压到一个你有写入权限的单独文件夹，例如放在“文档”中，再从那里启动。不论哪种方式，这些文件都要放在一起。

## 第一次启动 <!-- #the-first-start -->

从开始菜单启动 **wkbai**，或启动它文件夹中的 `wkbai.exe`。第一次启动时，wkbai 会：

1. **寻找游戏。** 如果设置中指定的文件夹没有 `data.bcp`，它会在 Steam 自己的文件夹和每个 Steam 库文件夹中寻找 *Warrior Kings: Battles*。找到后会记住那个文件夹。
2. **判断是哪款游戏。** 含有 *Battles* 程序或 `WKB_Plus.bcp` 的文件夹会视为 *Warrior Kings: Battles*。
3. **写入设置文件** `wkconfig.json`，放在启动时所在的文件夹中（[菜单中没有的设置](options/config-file.md)）。
4. **建立你自己的文件夹** `%APPDATA%\wkbai`，用来存放存档、录像、战役和崩溃报告（[文件与文件夹](files.md)）。
5. **播放游戏的片头视频**（如果游戏文件夹里有），然后显示[主菜单](ui/frontend/main.md)。按 Esc、空格、Enter 或点击左键可跳过视频。

### 语言 <!-- #the-language -->

如果 wkbai 附带不止一种语言，新安装时会采用 Windows 的语言，前提是该语言的翻译已经完成。否则，主菜单之前会先出现**选择语言**：点击其中一种。标有“尚未完成：部分内容为英文”的语言仍在翻译中。以后随时可以在[选项 > 系统 > 语言](options/system.md#language)中更改。

### 图形与着色器 <!-- #graphics-and-shaders -->

第一次启动时，wkbai 还会为你的显卡选择[画质](options/graphics/quality.md#on-the-first-start)；选项中的[性能测试](options/graphics/quality.md#benchmark)会通过实测找出最合适的一档。

第一次启动，以及第一次载入地图，会花更长时间：wkbai 正在为你的显卡准备着色器。它会保存下来，所以以后启动快得多。更新驱动程序后会再准备一次。

除了游戏窗口，还会打开一个文本窗口，显示 wkbai 正在做什么（它的日志）。让它开着；关闭它就会关闭 wkbai。

接着在[选项](options/index.md)中按喜好调整游戏，或直接开始[你的第一场遭遇战](getting-started.md)。

## wkbai 找不到游戏时 <!-- #when-wkbai-cant-find-the-game -->

如果游戏不在 Steam 文件夹中，wkbai 会提示找不到 `data.bcp`，然后关闭。这时要告诉它游戏在哪里：

1. 关闭 wkbai。
2. 用记事本之类的文本编辑器打开 `wkconfig.json`（在 wkbai 的文件夹中）。
3. 把 `gamePath` 设为游戏的文件夹，也就是 `data.bcp` 所在的文件夹。每个反斜杠都要写两遍：`"gamePath": "D:\\Games\\Warrior Kings Battles",`
4. 保存文件，重新启动 wkbai。

你也可以把 `data.bcp`（连同游戏文件夹中的其他内容）复制到 wkbai 自己的文件夹：默认的 `gamePath` 就是 wkbai 的文件夹。

## 更新 wkbai <!-- #updating-wkbai -->

每个版本的 wkbai 都有两种安装程序：

- **更新版**（`…-update-x64.exe`）很小：不包含你已经有的声音文件。它会自己找到已安装的 wkbai。如果无法更新，它会说明原因，并且不做任何改动。
- **完整版**（`…-setup-x64.exe`）适合所有人。保留它建议的文件夹即可。

请先关闭 wkbai。不论用哪一种，你的设置和游戏的文件夹都保持不变。

wkbai 可以[检查新版本](options/system.md#look-for-new-versions-once-a-day)，并在主菜单中告诉你。

如果你用的是 zip 文件，更新版不适用：把新版本解压覆盖旧版本，或解压到新文件夹。你的存档、录像、战役和军队都在你自己的文件夹中，每个版本都能找到。如果解压到新文件夹又想保留设置，请把 `wkconfig.json` 复制过去。

> wkbai：原版游戏带有启动器“Game Starter.exe”。wkbai 不需要它：主菜单中就有全部选项和[模组管理](ui/frontend/mods.md)。
