---
title: Anti-aliasing
ids: [ui/frontend/options/quality, option/antiAliasing#anti-aliasing, option/upscaling#upscaling-amd-fsr, option/upscaler#upscaler, option/sharpness#sharpening, option/anisotropy#anisotropic-filtering]
order: 80
---

# Anti-aliasing

Smooth edges, rendering at a lower resolution and scaling up for speed, sharpening, and the sharpness of textures seen at a low angle.

![Graphics > Anti-aliasing](shot:options-quality)

## Anti-aliasing

How jagged edges are smoothed:

- **Off:** no smoothing; edges and thin lines shimmer as the camera moves.
- **FXAA** (the default): a quick pass that softens edges in the finished picture.
- **TAA:** the camera shifts by a fraction of a pixel each frame and the frames are blended; smoother edges with no shimmer, a little softer (Sharpening makes up for it).
- **AMD FSR 3.1:** AMD's temporal anti-aliasing at full resolution, which also follows how things move: the cleanest edges and the least smearing.

Greyed out while Upscaling is on with the FSR 3.1 or FSR 4 upscaler, which smooths edges itself. **Cost:** FXAA and TAA almost nothing; FSR 3.1 at full resolution about 0.5 ms.

## Upscaling (AMD FSR)

Draws the 3D scene at a lower resolution and scales it up to the window, which makes each frame faster. The interface stays sharp at the window's own resolution.

- **Off** (the default): the window's resolution.
- **Ultra quality:** 77 % of the width and height.
- **Quality:** 67 %.
- **Balanced:** 59 %.
- **Performance:** 50 %.

**Cost:** it saves time instead. In one measurement, FSR 3.1 at Quality took 2.2 ms a frame against 2.6 ms with TAA at full resolution; Performance 2.1 ms. The gain is largest on a slow graphics card or a large window.

## Upscaler

With Upscaling on: which AMD FSR does the scaling.

- **FSR 1:** scales the finished, anti-aliased picture up; quick, a little softer.
- **FSR 3.1** (the default): smooths edges and scales up together, using the frames before; sharper and steadier. It takes the place of the Anti-aliasing setting.
- **FSR 4.1** (shown with its version, such as *FSR 4.1.2*): AMD's upscaler that learned from pictures; the finest detail and the steadiest edges, also in motion. Only in the list once you have [added AMD's FSR 4 files](#amd-fsr-4) and your graphics card can run it. Like FSR 3.1, it takes the place of the Anti-aliasing setting.

**Cost** of the upscaler itself, measured on a Radeon RX 6900 XT scaling 1280 × 720 to 1920 × 1080 (Quality): FSR 3.1 about 0.5 ms a frame, FSR 4.1 about 1.9 ms with Direct3D 12 and about 5 ms with Vulkan.

## AMD FSR 4

FSR 4 runs only through AMD's own signed files, which AMD licenses differently from wkbai, so wkbai can't include them. You add them yourself:

1. Download AMD's FSR SDK, version 2.4.0 or later, from [its releases page](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases).
2. From its `Kits\FidelityFX\signedbin` folder, copy these four files into `plugins\fsr4` in wkbai's folder, beside `wkbai_fsr4.dll`:
   - `amd_fidelityfx_loader_dx12.dll` and `amd_fidelityfx_upscaler_dx12.dll` (for Direct3D 12)
   - `amd_fidelityfx_loader_vk.dll` and `amd_fidelityfx_upscaler_vk.dll` (for [Vulkan](../system.md#renderer))
3. Start wkbai, set an **Upscaling** level and choose **FSR 4.1** as the **Upscaler**.

**What it needs:**

- **Radeon RX 9000** (RDNA 4): runs AMD's full model.
- **Radeon RX 7000** (RDNA 3): a lighter model of the same upscaler.
- **Radeon RX 6000** (RDNA 2): the same lighter model, but only with **AMD Software: Adrenalin Edition 26.10.1** (October 2026) or later.
- **Vulkan** and Ryzen processors with Radeon graphics also need Adrenalin 26.10.1 or later.
- Windows 10 or 11.

On any other graphics card AMD's files offer only FSR 3.1, so FSR 4.1 doesn't appear and wkbai's own FSR 3.1 stays.

**If FSR 4.1 doesn't appear:** a file is missing or not signed by AMD, the driver is too old, or the card can't run it. wkbai then keeps FSR 3.1, and if FSR 4 stops working during a game it changes over to FSR 3.1 by itself. To see why, start `wkbai.exe` from a command prompt: its output says what the FSR 4 plugin found.

## Sharpening

With Upscaling on, or Anti-aliasing at TAA or FSR 3.1: how much the picture is sharpened afterwards, 0 (soft) to 1 (sharpest). Default 0.8.

## Anisotropic filtering

Keeps the textures of the ground, the water and the models sharp where you see them at a low angle, as on distant ground: **Off**, **2x**, **4x**, **8x** or **16x** (the default). Takes effect after a restart (or with the next map). **Cost:** very small on today's graphics cards.

> wkbai: the original has no anti-aliasing or upscaling; these are wkbai's own. AMD FidelityFX Super Resolution (FSR) is AMD's technique; FSR 1 and 3.1 are used under their open-source licence. wkbai's FSR 4 plugin is wkbai's own code under the MIT licence; AMD's FSR 4 files are AMD's and not part of wkbai.
