# AMD FSR 4 for wkbai

This folder holds wkbai's plugin for **AMD FSR Upscaling 4**. wkbai's built-in upscaler is AMD
FSR 3.1. FSR 4 is AMD's machine-learning upscaler. It runs only through AMD's own signed DLLs,
which wkbai does not ship. You add them yourself, and then **FSR 4** appears under Options >
Graphics > Upscaler.

## Installing

1. Download AMD's FSR SDK, version 2.4.0 or later, from
   <https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases>.
2. From its `Kits\FidelityFX\signedbin` folder, copy these four files into this folder
   (`plugins\fsr4`, beside `wkbai_fsr4.dll`):
   - `amd_fidelityfx_loader_dx12.dll` and `amd_fidelityfx_upscaler_dx12.dll` (Direct3D 12)
   - `amd_fidelityfx_loader_vk.dll` and `amd_fidelityfx_upscaler_vk.dll` (Vulkan)
3. Start wkbai. In Options > Graphics, set an Upscaling level and choose **FSR 4** as the
   Upscaler.

The plugin uses AMD's DLLs only if AMD has signed them. If a file is missing, unsigned, or FSR 4
can't run on your graphics card, wkbai keeps FSR 3.1. Its console output says why: start
`wkbai.exe` from a command prompt to see it.

## Where it runs

- Radeon RX 9000 (RDNA 4), RX 7000 (RDNA 3) and RX 6000 (RDNA 2) graphics cards, and some Ryzen
  processors with Radeon graphics.
- On RX 6000 cards, on Vulkan and on processors with built-in graphics it needs AMD Software:
  Adrenalin Edition 26.10.1 or later.
- Windows 10 or 11.

On other graphics cards, AMD's DLLs only offer FSR 3.1, so the plugin doesn't offer itself and
wkbai's own FSR 3.1 stays.

## Licences

`wkbai_fsr4.dll` (`fsr4_plugin.cpp`) and the interface it implements
(`wkbai/gfx/wkbai_upscaler_plugin.h`) are wkbai's own code under the MIT licence. They use the AMD
FSR API headers in `ffx/`, which are MIT too (see `LICENSE.txt`). The DLLs you add are AMD's, under
AMD's licence. They are not part of wkbai: wkbai is GPL-3 and does not distribute them.
