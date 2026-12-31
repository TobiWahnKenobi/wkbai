---
title: 关于 wkbai
order: 950
translation-of: ae0a4af35fb5
---

# 关于 wkbai <!-- #about-wkbai -->

wkbai 是即时战略游戏 *Warrior Kings: Battles*（2003）的新引擎。它是独立的爱好者项目，借助 AI 开发，并以对原版游戏运行方式的研究为基础。

## 无关联声明 <!-- #not-affiliated -->

wkbai 与 Black Cactus Games，以及 *Warrior Kings* 和 *Warrior Kings: Battles* 的制作者、发行商或权利人没有任何关联，也未获其认可。它与 wkbre2 及其作者 AdrienTD 同样没有关联。*Warrior Kings* 是其所有者的商标。

wkbai 不含游戏的任何部分：没有程序代码、地图、模型、纹理、声音或文本。你需要自己拥有一份 *Warrior Kings: Battles*，由 wkbai 读取（[安装 wkbai](install.md)）。帮助中的截图是在你自己的电脑上用你的游戏截取的，从不随程序发布。

## 许可证 <!-- #the-licence -->

wkbai 是自由软件，采用 **GNU 通用公共许可证第 3 版**（GPL-3）。全文见 `wkbai.exe` 旁边的 `LICENSE` 文件。简单来说：

- 你可以把 wkbai 用于任何目的，也可以把副本送给任何人。
- 你可以修改它。如果你分发修改版，必须采用同样的许可证，并附上源代码。
- wkbai 不提供任何担保。

## 源代码 <!-- #the-source-code -->

`wkbai.exe` 旁边的 `SOURCE.txt` 文件写明你这份程序由哪个确切版本的源代码构建，以及在哪里可以免费获取。

wkbai 是 **wkbre2** 的修改版。wkbre2 是 AdrienTD 为 *Warrior Kings* 和 *Warrior Kings: Battles* 制作的开源引擎，同样采用 GPL-3。wkbre2 的全部功劳归于 AdrienTD 及其贡献者。

## 他人的成果 <!-- #other-peoples-work -->

wkbai 还使用了其他自由软件，它们各有自己的许可证，全部与 GPL-3 兼容。`THIRD-PARTY-NOTICES.md` 列出这些软件及其版本，`licenses` 文件夹存放许可证全文。其中包括：

| 组件 | 在 wkbai 中的作用 | 许可证 |
|---|---|---|
| Diligent Engine | 用 Direct3D 12 和 Vulkan 绘制游戏 | Apache-2.0 |
| SDL | 窗口、键盘和鼠标 | Zlib |
| OpenAL Soft | 3D 音效 | LGPL-2.0 或更高版本 |
| mpg123 | 播放音乐 | LGPL-2.1 |
| Lua | 菜单和界面的脚本、Lua AI | MIT |
| Dear ImGui | 绘制菜单和窗口的图形与文字，以及开发者工具 | MIT |
| AMD FidelityFX | FSR 升频和抗锯齿 | MIT |
| AMD FSR API headers | 让 wkbai 的 FSR 4 插件能调用 AMD 的文件 | MIT |
| ENet | 联机 | MIT |
| MD4C、lunasvg | 本帮助的页面和图解 | MIT |

两个 LGPL 库是单独的 DLL 文件，可以换成同一版本的其他构建。

**不属于 wkbai 的部分：** AMD 签名的 FSR 4 文件，你可以自行添加（[AMD FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4)）；使用这些文件的插件是 wkbai 自己的代码，采用 MIT 许可证。用于联机对局的 Nakama 游戏服务器，你可以自行运行；它是 Heroic Labs 的独立程序，采用 Apache-2.0 许可证（[架设 Nakama 服务器](multiplayer/nakama-server.md)）。

## 制作人员 <!-- #credits -->

主菜单中的[制作人员](ui/frontend/credits.md)界面先列出 *Warrior Kings: Battles* 的制作者，再列出 wkbai 的。
