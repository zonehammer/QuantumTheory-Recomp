<p align="center"><img src="docs/banner.jpg" alt="Quantum Theory Recompiled, native PC port" width="100%"></p>

<h1 align="center">Quantum Theory Recompiled</h1>

<p align="center">A native Windows port of <b>Quantum Theory</b> (Xbox 360), built from your own disc.</p>

<p align="center">
  <a href="https://github.com/zonehammer/QuantumTheory-Recomp/releases/latest"><img src="https://img.shields.io/github/v/release/zonehammer/QuantumTheory-Recomp?label=release&color=c8431f" alt="Latest release"></a>
  <a href="https://github.com/zonehammer/QuantumTheory-Recomp/actions/workflows/windows.yml"><img src="https://img.shields.io/github/actions/workflow/status/zonehammer/QuantumTheory-Recomp/windows.yml?branch=main&label=build" alt="Build status"></a>
  <img src="https://img.shields.io/badge/Windows-10%20%7C%2011-3c3c40" alt="Windows 10 and 11">
  <a href="LICENSE"><img src="https://img.shields.io/badge/licence-MIT-b8862e" alt="MIT licence"></a>
</p>

<p align="center">
  <a href="https://github.com/zonehammer/QuantumTheory-Recomp/releases/latest"><b>Download</b></a> ·
  <a href="#screenshots">Screenshots</a> ·
  <a href="#features">Features</a> ·
  <a href="#installing-windows-1011-64-bit">Installing</a> ·
  <a href="https://github.com/zonehammer/QuantumTheory-Recomp/issues">Report a problem</a>
</p>

<p align="center">
  <a href="https://ko-fi.com/zonehammer"><img src="docs/ko-fi.svg" alt="Brought back a favourite? These ports are free. If you're having fun, buy me a coffee and help fuel the next one: ko-fi.com/zonehammer" width="100%"></a>
</p>

> [!IMPORTANT]
> **This repository contains no game data.** You need your own copy of Quantum Theory
> for Xbox 360. Setup extracts your disc and builds the game on your PC.

## Screenshots

| | |
|:---:|:---:|
| <img src="docs/screenshots/fight.jpg" alt="Aiming down a ruined street"> | <img src="docs/screenshots/crimson.jpg" alt="A close fight among red embers and a wrecked car"> |
| <img src="docs/screenshots/street.jpg" alt="Soldiers behind wrecked cars in the city"> | <img src="docs/screenshots/towers.jpg" alt="Two beams guarding a tower"> |
| <img src="docs/screenshots/alley.jpg" alt="A cobbled street with a fire at its end"> | <img src="docs/screenshots/ruins.jpg" alt="The ruins below the tower"> |

Taken with F12 at 1440p, with a field of view of 110 degrees.

## Features

| | |
|---|---|
| **Frame rate** | 30 (the game's own), 40, 60, 120 and up to your monitor's rate, at the right game speed |
| **Resolution** | 720p, 1440p or 4K |
| **Field of view** | 60 to 110 degrees (the game's own is 81), changes straight away |
| **View while aiming** | See 80 to 200% of what the game shows while you hold aim, for less (or more) zoom |
| **Ultrawide** | 21:9, 32:9 or the shape of your screen: a wider view, with the HUD and menus unstretched in the middle |
| **Stick aiming** | Turns at once instead of building up speed. Smooth, Linear or the game's Original |
| **Crosshair** | 25 to 150% of its own size |
| **V-Sync and pacing** | Each frame is shown for the same number of screen refreshes when the frame rate divides evenly into your monitor's; V-Sync can be switched while you play |
| **Mouse aim** | The mouse turns the camera directly, not through a pretend stick; or play with WASD and your own key bindings |
| **Button prompts** | A B X Y, PlayStation or keyboard / mouse, in the menus, the HUD, the tutorials and the Controls screen, with a picture of the matching controller or your own keys; picked automatically or by you |
| **Picture** | FXAA and SMAA, AMD FSR and CAS, NVIDIA NIS, 16x texture filtering, brightness, contrast, gamma, colour and screen filters |
| **The game's own look** | Its colour filter as you like it: each level's own, off, or one of eight looks from the game everywhere; and sliders for its warm tone, glow, depth of field, motion blur and camera shake |
| **Controls** | Controllers with adjustable stick dead zones, vibration, and a controller test |
| **Cheats** | God mode, infinite ammo and one-hit kills, all off unless you turn them on |
| **Launcher and F1 menu** | In the game's own style; both work with a controller (Back + Start opens the F1 menu) |
| **DLC** | Adds your own downloadable content from your console's package files |
| **Saves** | Backed up when you start the game; import them from Xenia or another PC |
| **Languages** | European disc: English, German, French, Spanish and Italian. USA disc: English and French |

## Status

**Playable, and still early.** It starts, plays its movies, loads and saves, and the opening of the game
runs at the right speed at 120 FPS in 4K. Nobody has played it from start to finish yet, so please
[report](https://github.com/zonehammer/QuantumTheory-Recomp/issues) what you find.

Not tested yet: the later chapters, the USA disc past the opening, how the HUD looks on 21:9 and 32:9, DLC, and
handheld PCs. There is no online play.

## What's new in 0.0.3

- The mouse now aims turrets (mounted guns), left, right, up and down.
- A new icon, launcher picture and banner.

New in 0.0.2: the USA disc, ultrawide, stick aiming without the build-up of speed, and the Effects page.

## Installing (Windows 10/11, 64-bit)

You need your own Quantum Theory disc image, or the folder of an already extracted disc: the **European** version
(English, French, German, Spanish and Italian) or the **USA** version (English and French). Setup sees which one it is.
The Japanese version has a different program and doesn't build. You also need about 12 GB of free space (the extracted
disc takes 7 GB of it), besides the disc image itself.

1. Download **QTSetup.exe** from the
   [latest release](https://github.com/zonehammer/QuantumTheory-Recomp/releases/latest).
2. Run it, choose your disc image (or extracted folder) and a folder to install to, and press
   **Install**. It downloads the build tools it needs (Git, CMake, Ninja, Clang, Python),
   gets this source code, extracts your disc and builds the game on your PC. The first build
   takes a while (10-30 minutes).
3. Start **Quantum Theory Recompiled** from the desktop shortcut: the launcher has the settings,
   then press **Play**. In game, F1 (or Back + Start on a controller) opens the settings overlay.

The launcher's **Check for updates** / **Update now** gets and builds new releases; your
saves and settings stay.

## Building by hand

1. Install [Python 3](https://www.python.org/downloads/) (tick "Add python.exe to PATH"),
   [Git for Windows](https://git-scm.com), CMake and Ninja (`pip install cmake ninja`) and
   the latest **llvm-mingw** release (`llvm-mingw-<date>-ucrt-x86_64.zip` from
   [github.com/mstorsjo/llvm-mingw/releases](https://github.com/mstorsjo/llvm-mingw/releases)),
   unzipped with its `bin` folder on your `PATH`.
2. Build:

   ```bat
   git clone --recursive https://github.com/zonehammer/QuantumTheory-Recomp.git
   cd QuantumTheory-Recomp
   python tools\build.py --iso "D:\path\to\QuantumTheory.iso"
   ```

   This extracts the disc into `game\extracted`, recompiles `default.xex` into
   `generated\ppc` and builds everything.
3. Run `build\runtime\QTLauncher.exe` (settings, then Play) or
   `build\runtime\QTRecomp.exe`. Problems: include `qt.log` (next to the exe).

## How it works

The game is made native by **static recompilation**: its PowerPC code is translated to C++ and compiled
for x64, then run on a small runtime that plays the part of the console.

1. `tools/prepare_game.py` extracts the disc into `game/extracted/`.
2. A patched XenonRecomp translates `default.xex` into C++ files in `generated/ppc/`,
   guided by `config/QT_config.toml` and `config/QT_switch_tables.toml`
   (`tools/fix_switch_bounds.py` sizes functions whose jump tables run past the
   analyser's estimate).
3. `runtime/` provides what the console did: guest memory, threads and synchronisation,
   files, input, achievements and the kernel/XAM functions.
4. The GPU commands the game submits run through Xenia's command processor and shader
   translator; XMA audio is decoded by Xenia's decoder and played with XAudio2.

## Credits

- [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) (hedge-dev): the recompiler.
- [Xenia Canary](https://github.com/xenia-canary/xenia-canary): the resolve readback /
  downscale and the reference for host occlusion queries.
- [FNC Reborn](https://github.com/whompay/FNCReborn): fixes carried over from Fight Night
  (vector multiply-add rounding, EDRAM ranges).
- [Xenia](https://github.com/xenia-project/xenia): GPU and audio emulation, and the
  reference for the console's behaviour.
- [SDL2](https://www.libsdl.org/), [Dear ImGui](https://github.com/ocornut/imgui),
  [FFmpeg](https://ffmpeg.org/), [NVIDIA Image Scaling](https://github.com/NVIDIAGameWorks/NVIDIAImageScaling).

It is built on the runtime, launcher and tools of the earlier recomps:
[Dynasty Warriors: Gundam 3](https://github.com/zonehammer/DWGundam3-Recomp),
[Lost Planet 2](https://github.com/zonehammer/LostPlanet2-Recomp),
[Stranglehold](https://github.com/zonehammer/Stranglehold-recomp),
[Fracture](https://github.com/zonehammer/Fracture-recomp),
[Dark Sector](https://github.com/zonehammer/darksector-recomp),
[Fight Night Champion](https://github.com/zonehammer/fightnight-recomp),
[Conan](https://github.com/zonehammer/conan-recomp) and
[WET](https://github.com/zonehammer/wet-recomp).

## Legal

Quantum Theory Recompiled's own code is released under the [MIT licence](LICENSE); the third-party projects
keep their own licences. This project contains no game code or assets, and the icon, launcher background and
banner aren't taken from the game's files. It is intended for people who own a legitimate copy of Quantum
Theory. It is not affiliated with or endorsed by Koei Tecmo or Team Tachyon. Quantum Theory is a trademark
of its respective owner.
