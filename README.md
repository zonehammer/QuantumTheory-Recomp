<p align="center"><img src="docs/banner.jpg" alt="Quantum Theory Recompiled, native PC port" width="100%"></p>

<h1 align="center">Quantum Theory Recompiled</h1>

<p align="center">A native Windows port of <b>Quantum Theory</b> (Xbox 360), built from your own disc.</p>

> [!IMPORTANT]
> **This repository contains no game data.** You need your own copy of Quantum Theory for Xbox 360.

## Status

**Early work.** It starts, plays its movies and music, and reaches the menus and the game itself at a
steady 30 FPS, at up to 4K, and it saves. Only the first minutes have been played so far.

Not there yet: a field of view option, PlayStation button prompts in the game itself, and tested frame
rates above 30.

## Building by hand

1. Install [Python 3](https://www.python.org/downloads/) (tick "Add python.exe to PATH"),
   [Git for Windows](https://git-scm.com), CMake and Ninja (`pip install cmake ninja`) and
   the latest **llvm-mingw** release (`llvm-mingw-<date>-ucrt-x86_64.zip` from
   [github.com/mstorsjo/llvm-mingw/releases](https://github.com/mstorsjo/llvm-mingw/releases)),
   unzipped with its `bin` folder on your `PATH`.
2. In the repository folder:

   ```bat
   python tools\build.py --iso "D:\path\to\QuantumTheory.iso"
   ```

   This extracts the disc into `game\extracted`, recompiles `default.xex` into `generated\ppc` and
   builds everything into `build\runtime`.

## Credits

[XenonRecomp](https://github.com/hedge-dev/XenonRecomp), [Xenia](https://github.com/xenia-project/xenia),
[Xenia Canary](https://github.com/xenia-canary/xenia-canary), [SDL2](https://www.libsdl.org/),
[Dear ImGui](https://github.com/ocornut/imgui), [FFmpeg](https://ffmpeg.org/) and
[NVIDIA Image Scaling](https://github.com/NVIDIAGameWorks/NVIDIAImageScaling).
Built on the runtime, launcher and tools of the earlier recomps, most recently
[Dynasty Warriors: Gundam 3](https://github.com/zonehammer/DWGundam3-Recomp).

## Legal

This project's own code is released under the [MIT licence](LICENSE); the third-party projects keep their
own licences. It contains no game code or assets and is intended for people who own a legitimate copy of
Quantum Theory. It is not affiliated with or endorsed by the game's makers. Quantum Theory is a trademark
of its owners.
