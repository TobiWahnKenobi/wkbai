# Licences and third-party notices

## wkbai itself

wkbai is licensed under the **GNU General Public License, version 3** ([LICENSE](LICENSE)).

wkbai is a **modified version** of [wkbre2](https://github.com/AdrienTD/wkbre2) by AdrienTD
(GPL-3.0), forked from upstream commit `1b39df6` and changed since 2026-10-25 (renamed to wkbai on
2026-10-31). The git history records every change. Files that still carry AdrienTD's header
("(C) AdrienTD, Licensed under the GNU General Public License 3") are wkbre2's files, many of them
since modified; files without a header, or with a wkbai header, were added by the fork. Both are
under the GPL-3.0 unless this file names another licence for them below.

**Source code:** <https://github.com/TobiWahnKenobi/wkbai>. A release zip names its commit in
`SOURCE.txt`; the source of that commit, with the dependency versions below, is its Corresponding
Source.

Every component below is under a licence compatible with the GPL-3.0. Their full texts are in the
files named here, and a release zip carries them in its `licenses/` folder (`tools/package.py`).

## Code inside this repository under other licences

| Path | Component | Licence | Full text |
|---|---|---|---|
| `wkbai/imgui/` | Dear ImGui 1.92.4, (c) 2014-2025 Omar Cornut | MIT | `wkbai/imgui/LICENSE.txt` |
| `wkbai/imgui/imstb_*.h` | stb_rectpack, stb_textedit, stb_truetype (Sean Barrett), as bundled with Dear ImGui | Public domain or MIT, at your choice | at the end of each file |
| `wkbai/FidelityFX/` | AMD FidelityFX SDK 1.1.4 shaders (FSR 3.1 upscaler, FSR 1, SPD), (c) 2024 Advanced Micro Devices, Inc. | MIT | `wkbai/FidelityFX/LICENSE.txt` |
| `wkbai/gfx/DiligentPostProcess.cpp`: `EasuSet`, `EasuTap`, `PS_Easu`, `PS_Rcas` and their helpers | port of FidelityFX FSR 1 (`ffx_fsr1.h`), (c) 2024 Advanced Micro Devices, Inc. | MIT | `wkbai/FidelityFX/LICENSE.txt` |
| `wkbai/gfx/DiligentSkyRenderer.cpp`: `Hash33` | "Hash without Sine", (c) 2014 David Hoskins | MIT | in the file, above the function |
| `wkbai/util/bcdec.h` | bcdec (BC1-BC7 decoder), (c) 2022 Sergii Kudlai | MIT or the Unlicense, at your choice | at the end of the file |
| `wkbai/lzrw3.c`, `wkbai/lzrw_headers.h` | LZRW3, Ross Williams (1991) | Public domain | in the files |
| `wkbai/matchmaking/wkbai_mm_plugin.h`, `plugins/eos/` | wkbai's matchmaking plugin interface and its EOS plugin (wkbai's own code) | MIT (so a plugin may use a closed SDK) | in the files |
| `wkbai/gfx/wkbai_upscaler_plugin.h`, `plugins/fsr4/fsr4_plugin.cpp` | wkbai's upscaler plugin interface and its AMD FSR 4 plugin (wkbai's own code) | MIT (so a plugin may drive AMD's closed DLLs) | `plugins/fsr4/LICENSE.txt` |
| `plugins/fsr4/ffx/` | AMD FSR API headers from the AMD FSR SDK 2.4.0 (`ffx_api.h`, `ffx_api_types.h`, `ffx_api_dx12.h`, `ffx_api_vk.h`, `ffx_upscale.h`), (c) 2026 Advanced Micro Devices, Inc. | MIT | in each file, and `plugins/fsr4/LICENSE.txt` |

## Libraries built into or shipped with wkbai.exe

Fetched by CMake (`wkbai/CMakeLists.txt`), linked statically into `wkbai.exe`:

| Component | Version | Licence | Licence file in its source |
|---|---|---|---|
| [Diligent Engine Core](https://github.com/DiligentGraphics/DiligentCore) | commit `cd2329b` | Apache-2.0 | `License.txt` |
| [SPIRV-Tools](https://github.com/KhronosGroup/SPIRV-Tools) (via Diligent) | as pinned by that commit | Apache-2.0 | `ThirdParty/SPIRV-Tools/LICENSE` |
| [SPIRV-Cross](https://github.com/KhronosGroup/SPIRV-Cross) (via Diligent) | as pinned | Apache-2.0 | `ThirdParty/SPIRV-Cross/LICENSE` |
| [SPIRV-Headers](https://github.com/KhronosGroup/SPIRV-Headers) (via Diligent) | as pinned | MIT-style (Khronos) | `ThirdParty/SPIRV-Headers/LICENSE` |
| [glslang](https://github.com/KhronosGroup/glslang) (via Diligent) | as pinned | BSD-3-Clause, BSD-2-Clause, MIT, Apache-2.0, GPL-3.0-or-later with the Bison exception (per file) | `ThirdParty/glslang/LICENSE.txt` |
| [Vulkan-Headers](https://github.com/KhronosGroup/Vulkan-Headers) (via Diligent) | as pinned | Apache-2.0 or MIT | `ThirdParty/Vulkan-Headers/LICENSE.md` |
| [volk](https://github.com/zeux/volk) (via Diligent) | as pinned | MIT | `ThirdParty/volk/LICENSE.md` |
| [xxHash](https://github.com/Cyan4973/xxHash) (via Diligent) | as pinned | BSD-2-Clause | `ThirdParty/xxHash/LICENSE` |
| GPUOpen Shader Utils, `DXBCChecksum` (via Diligent) | as pinned | MIT | `ThirdParty/GPUOpenShaderUtils/License.txt` |
| [NVIDIA NVAPI](https://github.com/NVIDIA/nvapi) (via Diligent, `nvapi64.lib`) | as fetched by Diligent | MIT | `License.txt` |
| [Tracy Profiler](https://github.com/wolfpld/tracy) client | v0.14.1 | BSD-3-Clause | `LICENSE` |

From vcpkg (`vcpkg.json`, baseline `817892b`); each port's licence is installed as
`vcpkg_installed/<triplet>/share/<port>/copyright`:

| Component | Version | Licence | How wkbai uses it |
|---|---|---|---|
| [SDL](https://libsdl.org) | 3.4.18 | Zlib | `SDL3.dll` |
| [OpenAL Soft](https://github.com/kcat/openal-soft) | 1.25.2 | LGPL-2.0-or-later | `OpenAL32.dll`, dynamically linked. Built from the overlay port in `vcpkg-overlays/ports/openal-soft`: the vcpkg port plus one patch of ours for MSVC 14.52 (same licence as OpenAL Soft) |
| [mpg123](https://mpg123.org) | 1.33.7 | LGPL-2.1 | `mpg123.dll`, dynamically linked |
| [{fmt}](https://github.com/fmtlib/fmt) | 12.2.0 | MIT | `fmt.dll` (OpenAL Soft's dependency) |
| [Lua](https://www.lua.org) | 5.5.1 | MIT | `lua.dll` |
| [bzip2](https://sourceware.org/bzip2/) | 1.0.8 | bzip2 licence (BSD-style) | `bz2.dll` |
| [ENet](https://github.com/lsalzman/enet) | 1.3.18 | MIT | static |
| [libsodium](https://libsodium.org) | 1.0.22 | ISC | `libsodium.dll`: the spectator relay's password checks (Argon2id, BLAKE2b) and random numbers (`relay/RelayCrypto.cpp`), in `wkbai.exe` and `wkbai-relay` |
| [nlohmann/json](https://github.com/nlohmann/json) | 3.12.0 | MIT | header-only |
| [sol2](https://github.com/ThePhD/sol2) | 3.5.0 | MIT | header-only |
| [stb](https://github.com/nothings/stb) | 2026-08-02 | Public domain or MIT, at your choice | header-only (`gfx/bitmap.cpp`) |
| [MD4C](https://github.com/mity/md4c) | 0.6.0 | MIT | `md4c.dll`: the help's Markdown parser (`wkbai/help/HelpView.cpp`) |
| [lunasvg](https://github.com/sammycage/lunasvg) | 3.5.0 | MIT | `lunasvg.dll`: the help's SVG diagrams (`wkbai/help/HelpView.cpp`) |
| [plutovg](https://github.com/sammycage/plutovg) | 1.3.3 | MIT | `plutovg.dll`: lunasvg's 2D renderer |

The two LGPL libraries stay separate DLLs, so they can be replaced by other builds of the same
version. Their sources are at the links above (the vcpkg ports name the exact archives).

`wkbai-relay` (the spectator relay, `relay/`) is wkbai's own program under the same GPL-3.0; it
uses ENet, libsodium and nlohmann/json from the table above and nothing else. Its Windows
downloads (x64, ARM64) link vcpkg's static builds of the three and the static Microsoft C runtime
(redistributable under Visual Studio's licence); its Linux and macOS
downloads (`.github/workflows/build-relay.yml`) have ENet and libsodium linked in: ENet 1.3.18
built from its source (Ubuntu has no static ENet; the macOS program, one for arm64 and x86_64,
needs both architectures) and libsodium 1.0.22 built from its source, and on Linux GCC's C++
runtime
(under the GCC Runtime Library Exception); each archive carries LICENSE, this file and the three
libraries' licences in `licenses/`.

## Fonts (`redata/fonts/`)

For the letters the original game's own menu fonts lack (Cyrillic, Chinese, Japanese, further Latin ones).
Each is under the **SIL Open Font License 1.1**, which lets a font be distributed with a program
under another licence; the fonts themselves stay under the OFL. They are unchanged copies. "Forum"
is a Reserved Font Name: a changed copy (a subset too) must have another name.

| File | Font | Copyright | From | Full text |
|---|---|---|---|---|
| `NotoSans-Regular.ttf` | Noto Sans 2.015 | Copyright 2022 The Noto Project Authors (https://github.com/notofonts/latin-greek-cyrillic) | [notofonts.github.io](https://github.com/notofonts/notofonts.github.io) `1409e18`, `fonts/NotoSans/hinted/ttf` | `packaging/licenses/NotoSans-OFL.txt` |
| `Forum-Regular.ttf` | Forum 1.000 | Copyright (c) 2011, Denis Masharov, with Reserved Font Name "Forum" | [google/fonts](https://github.com/google/fonts) `ba5b6e5`, `ofl/forum` | `packaging/licenses/Forum-OFL.txt` |
| `NotoSansSC-Regular.otf` | Noto Sans SC 2.004 | (c) 2014-2021 Adobe (http://www.adobe.com/) | [noto-cjk](https://github.com/notofonts/noto-cjk) `f8d1575`, `Sans/SubsetOTF/SC` | `packaging/licenses/NotoSansSC-OFL.txt` |
| `NotoSansJP-Regular.otf` | Noto Sans JP 2.004 | (c) 2014-2021 Adobe (http://www.adobe.com/) | [noto-cjk](https://github.com/notofonts/noto-cjk) `f8d1575`, `Sans/SubsetOTF/JP` | `packaging/licenses/NotoSansJP-OFL.txt` |

## Microsoft's DirectX Shader Compiler (`dxcompiler.dll`)

Windows releases carry `dxcompiler.dll` beside `wkbai.exe`; it compiles the ray-traced shadows'
and reflections' shaders. It is Microsoft's own signed x64 build, **unmodified**, version
1.9.2602.17, from `dxc_2026_02_20.zip` of
<https://github.com/microsoft/DirectXShaderCompiler/releases/tag/v1.9.2602>; its source is
<https://github.com/microsoft/DirectXShaderCompiler/tree/v1.9.2602>. wkbai loads it at run time.
`tools/package.py` checks its SHA-256.

| Part | Licence | Full text in `licenses/` |
|---|---|---|
| `dxcompiler.dll` (the package's `LICENSE-LLVM.txt`) | University of Illinois/NCSA | `DirectXShaderCompiler-binary.txt` |
| its source: LLVM, Clang, Miniz and the other parts named there | NCSA, MIT, BSD-style and others, per file | `DirectXShaderCompiler.txt`, `DirectXShaderCompiler-ThirdPartyNotices.txt` |
| [SPIRV-Tools](https://github.com/KhronosGroup/SPIRV-Tools), commit `fbe4f3a` | Apache-2.0 | `DirectXShaderCompiler-SPIRV-Tools.txt` |
| [SPIRV-Headers](https://github.com/KhronosGroup/SPIRV-Headers), commit `04f10f6` | MIT-style (Khronos) | `DirectXShaderCompiler-SPIRV-Headers.txt` |
| [DirectX-Headers](https://github.com/microsoft/DirectX-Headers), commit `980971e` | MIT | `DirectXShaderCompiler-DirectX-Headers.txt` |

The same package also holds `dxil.dll`. It is **not shipped**: earlier packages put it under
`LICENSE-MS.txt`, Microsoft's closed terms, which do not fit the GPL. It is not needed either: since
version 1.8.2505 the compiler always uses its built-in validator.

## The Windows installer

The installer (`packaging/wkbai.nsi`, built by `packaging/make_installer.py`) holds the same files
as a release zip, plus:

- **NSIS** (<https://nsis.sourceforge.io>, version 3): the installer's and uninstaller's own code is
  NSIS's, under the zlib/libpng licence; its LZMA compression module is under the Common Public
  License 1.0, whose exception lets other code link to it without coming under the CPL. Licence:
  `licenses/NSIS.txt` (NSIS's `COPYING`). NSIS is only the installer; wkbai links nothing of it.
- **Microsoft Visual C++ runtime** (`msvcp140*.dll`, `vcruntime140*.dll`, `concrt140.dll`): copied
  beside `wkbai.exe` from Visual Studio's redistributable folder, as Visual Studio's licence allows
  (its `redist.txt`). They are the compiler's runtime library (the GPL-3.0's "System Libraries");
  they are not wkbai's and not under the GPL.

## Not part of wkbai

- **Epic Online Services SDK**: closed, not included and not shipped. `plugins/eos/` builds a stub
  without it; a build with the SDK is for the builder's own use (see the note in `plugins/eos/`).
- **AMD's signed FSR DLLs** (`amd_fidelityfx_loader_dx12.dll`, `amd_fidelityfx_upscaler_dx12.dll`,
  `amd_fidelityfx_loader_vk.dll`, `amd_fidelityfx_upscaler_vk.dll`, from the AMD FSR SDK's
  `Kits/FidelityFX/signedbin`): not included and not shipped. FSR Upscaling 4 runs only through
  them: AMD requires applications to use its signed DLLs, and the AMD driver's upgrades work only
  with them. Players who want FSR 4 copy them into `plugins/fsr4/` themselves
  (`plugins/fsr4/README.md`), where `wkbai_fsr4.dll` loads them at run time after checking AMD's
  signature. The SDK 2.4.0's `Kits/FidelityFX/docs/license.md` lists these DLLs among the files
  under MIT, but AMD publishes no source for them, and the files it does not list fall under an
  AMD licence for binaries only that forbids reverse engineering. wkbai is GPL-3 and must offer the
  source of what it ships, so it ships none of them. Release packages (`tools/package.py`) carry
  `plugins/fsr4/wkbai_fsr4.dll` and never an `amd_*` file.
- **Nakama** (`server/`): a separate server program (Apache-2.0) run from its own Docker image; the
  repository holds only its configuration.
- **Warrior Kings: Battles** game data and executable: never included. Players need their own copy.
