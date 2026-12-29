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

- The launcher's Add DLC: no DLC package has been tried.
- "black frame" lines in the log (27 in a 470 s run on 24 Dec 2026, none reported by the player): the detector reads 9
  points, so a dark scene can set it off. The line now gives the brightest of them: 0 is a truly black frame.
- The game's own messages say "controller" and "online" instead of the console's names (`qt_text.cpp`, 42 strings in memory),
  and so do the F1 menu and the launcher (player's wish, as in Gundam 3). Only what tells people which disc they need
  still names the console: README, Setup, the package's text.
- `N_meat_01` and `N_blood05` (effect models) are asked for but aren't among the disc's files; the game carries on.
- Cheats (`qt_cheats.cpp`): god mode, infinite ammo, one-hit kills; all three played 24 Dec 2026. Mounted guns
  and thrown weapons aren't covered.

## The game's packs and button icons

`media/pack/EU/header/<area>.pkmn` lists the files of each pack (`NMKP` blocks: 32 bytes a file, +4 offset, +8 size,
+12 name; the names are a tree). `media/pack/EU/pkmn/<pack>.pkmn` holds them at those offsets: 16 KB, piece count,
full size, each piece's packed size, then the pieces (zlib). `.gsr` is one texture: format, width and height at
0x1000, data at 0x2000.

`qt_prompt_icons.h` knows the 14 textures with buttons in them by hash and draws matching Xbox, PlayStation or keyboard ones at 2 or
4 times the size (`ReplaceTexture` in `prompts.cpp`; log lines start "Prompts:"). Changing the option, the
controller or a key applies at once.

The Controls screen's picture (`padconfig_parts.gsr`, 512x512) holds the controller and the lines to the words round
it; the words are separate. `qt_pad_picture.h` draws the whole texture again: the lines' outer ends must stay where they are.

## The game's script functions

About 980 of the game's functions are given to its Lua scripts by name in sub_821CC6B8, sub_82270ED0 and sub_822810F8
(name and address stored side by side), such as exp_set_invincible = sub_8227C308 and exp_set_bullet_full =
sub_8227CBC0. Look a feature up there first: the function shows the fields it uses.

## The camera

Played and confirmed on 24 Dec 2026 (field of view and native mouse aim).

Found with F7 (needs QT_DEBUG_KEYS=1; `camscan.cpp`: camera finder, then projection finder; resolve the exe offsets with the map).
The camera on screen is at [0x825A1344]: +2548 eye, +2560 look-at, +2608 vertical angle (radians), +2612 aspect,
+2616 near, +2620 far, +4304 mode (10 and 11: scenes). `sub_8223EE30` builds view, projection and culling from it.
The player is at [0x825A0FDC]: +2544 up / down (down positive), +2548 left / right against the body (left positive),
+3320 state, +3356 stance, +3332 aiming. `sub_821C6478(player, angles)` adds to them; `sub_821C07A8` applies the limits.

On a mounted gun (player +3440 = 2) `sub_821C07A8` copies the gun's up / down angle over the player's, so the mouse has to
turn the gun itself: `sub_821C6238(player, angles)`, the stick's own way (29 Dec 2026, `TurnGun` in `qt_camera.cpp`, log
lines "Mouse: mounted gun"). Only the look (right stick) turns a gun; the movement stick has no part in it. **Played 29 Dec 2026 on the European disc; not yet on the USA disc.**

## Ultrawide (`ultrawide`, `ultrawide_scenes` in qt.ini)

0 = 16:9, 1 = as the screen or window (default), 2 = 21:9, 3 = 32:9; the method is Afro Samurai's. The game still draws
1280x720; the picture is shown stretched, with more pixels across, and `sub_8223EE30` gets an aspect (+2612) that much
wider for each camera whose own is 16:9. Without the 3D camera for 0.3 s (films, loading) the picture is 16:9.
Through a scope it is 16:9 too: the scope's picture has a round hole and was made for that shape. Log lines start "Ultrawide:".

The HUD, crosshair and menus (`qt_hud.cpp`) stay in the middle 16:9. Everything flat uses one projection, camera +4728
(0..1280, 0..-720), set through `sub_82224110(1, matrix)`; it is narrowed there. `sub_822256E0` draws one part of a model:
a part that comes out 1200 or more across (menu backgrounds, scene bars, "game over") gets the full projection back. In the
disc's files such parts are 1280 across and the next widest 1024. Fades (`sub_82118148`) have their own matrices.
`sub_82147D40` is the game's "world point to screen", given to scripts as well (`sub_82264900`); its x is spread out again so
that markers stay on their target. QT_WIDE_HUD=1 leaves the HUD stretched, to compare. **Not played yet.**

## Stick aiming (`stick_aim` in qt.ini)

0 = the game's own, 1 = smooth (default), 2 = linear; `qt_stick.cpp`, log lines start "Stick:". The game's feel comes from a
30% dead zone for each axis that is full at 70% (`sub_82318580`), a steep curve (`sub_821576B0`: half way = 12% of the speed),
and a speed that builds up while the stick is held (`sub_821E68A8`, sight 0x825A0FF8 +2660). The numbers are in
`media/config/global/client.bin`, `sight\type(n)`: aiming is 2.2 / 2.0 degrees a 1/30 s step, building up by 0.12 a step.
The hook takes the stick straight from `input.cpp` and keeps the top speeds, the game's sensitivity and its invert settings.
The hook was compared with the game's own function off the PC (same directions and top speed). **Not played yet.**

## The game's own colour filter and effects (`game_look`, `effect_*` in qt.ini)

`qt_filters.cpp`, the Effects page of the launcher and F1 menu, log lines start "Filters:" and "Effects:". Defaults are the
game's own; each strength is scaled only for the call that draws it.

- Colour filter: `sub_82117668`, seven words at 0x8259407C: contrast, brightness, saturation (0 = unchanged, -1 = grey), red,
  green, blue, blend (0-20, shaders in `adjustimagequality`; 7 = soft light, 5 = overlay). `sub_8211BCE0` fills them from the
  level's environment (`ldm*.bin` in the packs). `exp_set_saturation` (`sub_82262C48`) drains the colour at "game over".
- Warm tone: `sub_82117BB8`, nine floats at 0x82594058 (shadow, gamma, highlight for red, green, blue), read once from
  `client.bin`, `scenegraph_common(2)`. The disc also has (1) with 1.13 / 1.0 / 0.9 and (0) with 1 / 1 / 1; the game uses neither.
- Glow: `sub_82115540`, object +1644; star glare: `sub_82114C30`, +1656 (same slider).
- Depth of field: `sub_821102C0`, 0x82593F48. Motion blur of the camera: `sub_8210E1E0`, 0x82593E24. The radial blur of
  some moves is something else and is left alone.
- Camera shake: `sub_822386E0` starts one; +36 to +104 are its distances and angles. `sub_82238890` plays it.

The looks were previewed off the PC with the shader's own formula. **Not played yet.**

## How the game times itself

`sub_8224A940` returns each frame's step in 30 FPS frames, from the real time of the last frame (0x825A14F4), but
never less than 1.0 unless in slow motion: twice the speed at 60 FPS (played 24 Dec 2026). `qt_fps.cpp` removes
that floor above 30 FPS and times slow motion and the loading movie's fades in real frames. Its log lines start
"Game speed:"; "Game clock: 100%" in the performance log is the right speed (99.75% at 120 FPS on 24 Dec 2026).
- Crosshairs: one flat model per weapon (`media/model/screen/weapon/gunsites/weapon_*_gunsite_dsp`, 124 or 252 pixels across at 1280x720). `sub_82227E30` makes a model's vertex buffers; `qt_crosshair.cpp` resizes the corners there and on a change (played 24 Dec 2026).
- Aiming: player +3332 aiming, +3336 = 1 through a scope; the camera switches to an entry of its own (140 bytes, +80 angle, +88 on the distances, `sub_8223C1A0`). `aim_view` widens it (`qt_camera.cpp`, played 24 Dec 2026).
- V-Sync: 40 FPS at 240 Hz held each frame for exactly 6 refreshes (24 Dec 2026 log). The switch used to need a restart; `renderer::SetVsync` now makes the swap chain again (played 24 Dec 2026).
- Startup logo movie (`S_0000*.wmv`, 6 seconds): no button ends it. Object at 825A1538, movie 825A153C, state 825A1540; `sub_82287610` plays it. `qt_fps.cpp` (`SkipLogoMovie`) ends it at its first picture when skip_intro is on (played 24 Dec 2026).

## The title screen's message box

After Start, with no save, the game shows a console message box ("There is no save data...") and asks again for
as long as the answer is "Select storage device". `XamShowMessageBoxUI` therefore shows a real box (`textentry.h`,
drawn by `DrawMessageBox` in `xenia_bridge.cpp`) and waits for the player.

## The menus' look

The F1 menu (`xenia_bridge.cpp`) follows the game's own Options screen, from the user's pictures: scratched metal,
rusty edges, molten tears (`Metal`, `Torn`), a gold title, flared capitals (Palatino Linotype), a dark red band on the
chosen row, red and bronze bars, one arrow beside On / Off. The launcher (`launcher/menu_ui.h`) is still the earlier
look, over the user's artwork.

## Pictures

`launcher/game.ico`, `launcher/launcher_banner.png` and `docs/banner.jpg` are the user's own
pictures, from `Quantum_Theory_Square_Icons_Corrected.zip` (29 Dec 2026): the Syd icon (just the face at 32
pixels and below, clear corners), and the banner. The launcher's page is that banner without its title, the title
again at the top right, and the Living Tower icon's picture, blurred, below.

## The two discs

The European disc (media ID 33FF9E9E, 2,252 files, `pack/EU`) and the USA disc (En,Fr; 5B7729FE, 2,219 files,
`pack/OTHER`) hold the same game: files both have are the same size, and the two `default.xex` are one source linked
twice. 10,763 of 10,792 `.pdata` functions are the same instructions at other addresses (the rest are small
helpers and two library functions). Global data (0x8253.... up) is at the same addresses, the messages are 16
bytes lower, and other constants move by a few bytes.

- `tools/build.py` reads the entry point from `game/extracted/default.xex` (`disc_version`) and passes
  `-DQT_DISC=usa` or `europe`. That picks `config/QT_config_usa.toml` + `QT_switch_tables_usa.toml` and defines
  `QT_DISC_USA`. A build is for one disc; `module.cpp` refuses the other's `default.xex`.
- `runtime/src/qt_disc.h` renames the hooked functions. Write hooks with the European addresses and **add a line there
  for every new `sub_` the runtime hooks or calls**, or the USA build links to nothing or, worse, to another function.
- The game picks its folder from XGetGameRegion (European sub_82147A28): 0xFF gives `OTHER` with English / French,
  0xFFFF (what the European build answers) gives `EU`. So the USA build answers 0xFF, and lists only its languages.
- How the addresses were found: compare each `.pdata` function with its branch targets and `lis`-pair offsets masked,
  first in order, then through the call targets of matched pairs (no pair disagreed). Data: the same `lis` pair in both
  copies. The USA switch tables are the European ones moved; the two finder tools on the USA program give the same 115,
  the 116th is the one done by hand.
- Any other version (Japan): XenonRecomp looks for the register save/restore helpers at the config's addresses before it
  translates anything (`ConfigMatchesImage` in the patch), and `build.py` turns a miss into the "WRONG DISC:" message
  that Setup shows. `prepare_game.py` prints the disc's region, media ID and hash into the log.
- Issue 1 (26 Dec 2026) came from a disc with 2,219 files, 7.25 GB, so the USA one.
