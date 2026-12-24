# Quantum Theory recomp: handover notes

Short name: **QT** (switches `QT_*`, `qt.ini`, `qt.log`, `QTRecomp.exe`, `QTLauncher.exe`, `QTSetup.exe`,
`GAME_QT` in `runtime/src/game.h`).

## Where it came from

Copied on 24 Dec 2026 from the Dynasty Warriors: Gundam 3 recomp 0.2.1 (the newest then), names changed.
That game's own files (`dwg3_*.cpp`) were left out; its other hooks stay behind `GAME_DWG3`, which is 0.

## Status

- [x] Phase 1: project set up. No CI run yet (nothing is pushed until the user says so; all builds on their PC).
- [x] Phase 2: disc extracted and checked, `default.xex` unpacked and checked against its page hashes.
- [x] Phase 3: recompiled with no unknown instructions; 21 function sizes are in the config.
- [x] Phase 4: builds, boots, plays its movies and music, reaches the menus and the game, saves (24 Dec 2026).
- [ ] Phase 5: graphics, sound and controls played through. Only the first minutes have been played.
- [ ] Phase 6: polish. The launcher and F1 menu have their own look (below); the user hasn't approved it yet.

## The disc

- Quantum Theory (Europe) (En,Fr,De,Es,It), title ID **544307DC**, XEX version 6. XDVDFS partition at
  0xFD90000 (XGD2): 2,252 files, 7.17 GB. Everything is under `media/` (`pack/EU/*.pkmn`, `filelist/EU`,
  `sound/stream`, `shader`, `script/*.lua.bin`, `video/stream/*.wmv`), plus `nxeart`, `AvatarAssetPack`, `$SystemUpdate`.
- `default.xex` is AES + LZX compressed: `tools/xex_unpack.py` here has an LZX decoder (the other recomps' copies don't).
- Image 0x680000 bytes at 0x82000000, entry 0x823540F0. `.text` 0x820F0000-0x824D2D2C, then eight `.embsec_`
  sections that are code too, `.pdata` 0x820D8C00 (10,792 functions). WMV player linked in (`.XBMOVIE`).
- Imports: 206 functions, 12 variables. Not in the runtime yet (5, logging stubs for now): XamShowFriendRequestUI,
  XamInputRawState, XamUserGetDeviceContext, NetDll_XNetInAddrToXnAddr, NetDll_shutdown.

## Recompile notes

- setjmp 0x824C9030 (no direct callers), longjmp 0x824C8D10 (3 callers).
- 116 switch tables: 113 find_jump_tables.py, 2 find_inline_tables.py, 1 by hand (0x82349E08: its bounds check
  comes after the table code). All other `bctr` sites were classified: import thunks, virtual calls, function pointers.
- `functions` has 21 entries, one per real function. fix_switch_bounds.py proposed 126: 80 were pieces inside those
  21, and 25 started 8 bytes before a `.pdata` function (exception data). An entry there would hide the real
  function, so don't add them; the "// ERROR" lines in those 8-bytes-early copies are harmless (nothing calls them).
- Windows Defender quarantined `XenonRecomp.exe` (Trojan, a generic verdict) about a minute after it finished on
  24 Dec 2026. Source checked: upstream commit ddd128b plus our patch, nothing else.

## Not checked yet

- How the game times itself. It holds 30 FPS on a 60 Hz vblank; above 30 it may run too fast (untested).
- Field of view, direct mouse look, cheats and the game's own button prompts have no Quantum Theory hooks yet.
  The launcher hides the field of view slider until there is one. F7 in the game runs the camera finder
  (`camscan.cpp`), the first step for mouse look and field of view.

## The title screen's message box

After Start, with no save, the game shows a console message box ("There is no save data...") and asks again for
as long as the answer is "Select storage device". `XamShowMessageBoxUI` therefore shows a real box (`textentry.h`,
drawn by `DrawMessageBox` in `xenia_bridge.cpp`) and waits for the player.

## The menus' look

Near-black, steel and ember red, from the user's artwork: carved small capitals (Palatino Linotype), the ring and
star of the banners, thorns at the panels' corners. The launcher (`launcher/menu_ui.h`) and the F1 menu
(`xenia_bridge.cpp`) have the same shapes under the same names (`Emblem`, `Ember`, `Thorn`, `Plate`, `Carved`).
It was made before any picture of the game's own menus was at hand.

## Pictures

`launcher/game.ico`, `launcher/launcher_banner.png` and `docs/banner.jpg` are the user's own
pictures (icon 03, artwork 03, artwork 03).
