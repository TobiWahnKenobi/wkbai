---
title: 抗锯齿
order: 80
translation-of: 1a9266bccc36
---

# 抗锯齿 <!-- #anti-aliasing -->

平滑边缘、以较低分辨率渲染再放大以提速、锐化，以及低角度下纹理的清晰度。

![图形 > 抗锯齿](shot:options-quality)

## 抗锯齿 <!-- #anti-aliasing -->

如何平滑锯齿状的边缘：

- **关闭：** 不做平滑；镜头移动时，边缘和细线会闪烁。
- **FXAA**（默认）：快速处理一遍，把成品画面中的边缘变柔和。
- **TAA：** 镜头每帧偏移不到一个像素，再把各帧混合起来；边缘更平滑，不闪烁，画面略微偏软（可用“锐化”弥补）。
- **AMD FSR 3.1：** AMD 的时域抗锯齿，以完整分辨率运行，还会跟踪物体的运动：边缘最干净，拖影最少。

开启“升频”并使用 FSR 3.1 或 FSR 4 升频器时，此项变灰，因为升频器自己会平滑边缘。**开销：** FXAA 和 TAA 几乎没有；完整分辨率的 FSR 3.1 约 0.5 毫秒。

## 升频（AMD FSR） <!-- #upscaling-amd-fsr -->

以较低分辨率绘制 3D 场景，再放大到窗口大小，让每一帧更快完成。界面仍按窗口自身的分辨率显示，保持清晰。

- **关闭**（默认）：使用窗口的分辨率。
- **超高质量：** 宽和高的 77%。
- **质量：** 67%。
- **平衡：** 59%。
- **性能：** 50%。

**开销：** 不但没有，反而省时间。在一次测量中，“质量”档的 FSR 3.1 每帧用时 2.2 毫秒，完整分辨率的 TAA 则为 2.6 毫秒；“性能”档为 2.1 毫秒。显卡越慢或窗口越大，收益越明显。

## 升频器 <!-- #upscaler -->

开启“升频”时，由哪个版本的 AMD FSR 负责放大。

- **FSR 1：** 把抗锯齿处理后的成品画面放大；速度快，略微偏软。
- **FSR 3.1**（默认）：利用之前的帧，同时平滑边缘和放大；更清晰、更稳定。它会取代“抗锯齿”设置。
- **FSR 4.1**（显示时带完整版本号，例如 *FSR 4.1.2*）：AMD 通过学习大量图像训练出的升频器；细节最精细，边缘最稳定，运动中也是如此。只有[添加了 AMD 的 FSR 4 文件](#amd-fsr-4)，且显卡支持，它才会出现在列表中。和 FSR 3.1 一样，它会取代“抗锯齿”设置。

升频器本身的**开销**，在 Radeon RX 6900 XT 上把 1280 × 720 放大到 1920 × 1080（质量）时测得：FSR 3.1 每帧约 0.5 毫秒；FSR 4.1 使用 Direct3D 12 时约 1.9 毫秒，使用 Vulkan 时约 5 毫秒。

## AMD FSR 4 <!-- #amd-fsr-4 -->

FSR 4 只能通过 AMD 自己签名的文件运行，而这些文件的许可证与 wkbai 不同，所以 wkbai 不能附带。你需要自己添加：

1. 从 [AMD FSR SDK 的发布页面](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases)下载 2.4.0 或更高版本。
2. 从其中的 `Kits\FidelityFX\signedbin` 文件夹，把以下四个文件复制到 wkbai 文件夹里的 `plugins\fsr4`，与 `wkbai_fsr4.dll` 放在一起：
   - `amd_fidelityfx_loader_dx12.dll` 和 `amd_fidelityfx_upscaler_dx12.dll`（用于 Direct3D 12）
   - `amd_fidelityfx_loader_vk.dll` 和 `amd_fidelityfx_upscaler_vk.dll`（用于 [Vulkan](../system.md#renderer)）
3. 启动 wkbai，设好**升频**档位，再把**升频器**选为 **FSR 4.1**。

**所需条件：**

- **Radeon RX 9000**（RDNA 4）：运行 AMD 的完整模型。
- **Radeon RX 7000**（RDNA 3）：运行同一升频器的轻量模型。
- **Radeon RX 6000**（RDNA 2）：同样是轻量模型，但必须安装 **AMD Software: Adrenalin Edition 26.10.1**（2026 年 10 月）或更高版本。
- **Vulkan** 和带 Radeon 显示核心的 Ryzen 处理器，也需要 Adrenalin 26.10.1 或更高版本。
- Windows 10 或 11。

在其他显卡上，AMD 的文件只提供 FSR 3.1，因此不会出现 FSR 4.1，继续使用 wkbai 自带的 FSR 3.1。

**如果没有出现 FSR 4.1：** 可能是缺少文件、文件没有 AMD 签名、驱动程序太旧，或显卡不支持。这时 wkbai 会继续使用 FSR 3.1；如果 FSR 4 在游戏途中停止工作，也会自动切换到 FSR 3.1。想知道原因，请从命令提示符启动 `wkbai.exe`，输出内容会说明 FSR 4 插件检测到了什么。

## 锐化 <!-- #sharpening -->

开启“升频”，或“抗锯齿”设为 TAA 或 FSR 3.1 时可用：之后对画面锐化的程度，从 0（柔和）到 1（最锐利）。默认 0.8。

## 各向异性过滤 <!-- #anisotropic-filtering -->

以低角度观看时（例如远处的地面），让地面、水面和模型的纹理保持清晰：**关闭**、**2x**、**4x**、**8x** 或 **16x**（默认）。重启后（或从下一张地图起）生效。**开销：** 在如今的显卡上非常小。

> wkbai：原版没有抗锯齿和升频，这些都是 wkbai 自己加入的。AMD FidelityFX Super Resolution（FSR）是 AMD 的技术；FSR 1 和 3.1 依照其开源许可证使用。wkbai 的 FSR 4 插件是 wkbai 自己的代码，采用 MIT 许可证；AMD 的 FSR 4 文件归 AMD 所有，不属于 wkbai。
