// The two discs. The European and the USA default.xex hold the same code, built from the same
// source, but most functions sit at other addresses. Everything here is written with the European
// addresses; for the USA disc (tools/build.py reads which one it is and sets QT_DISC_USA) this
// turns the hooked functions' names into that program's. Included by game.h.
//
// - Every function hooked or called by name (sub_ / __imp__sub_) under GAME_QT needs a line here.
// - Global data (0x8253.... and up) is at the same address in both.
// - The messages (0x820C....) are 16 bytes lower on the USA disc: qt_text.cpp.
// How the lines were found: docs/HANDOVER.md, "The two discs".
#pragma once
#ifndef QT_DISC_USA
#define QT_DISC_USA 0
#endif

// The languages a disc has, as the settings list them (0 = Windows' language).
#if QT_DISC_USA
inline constexpr int kDiscLanguages[] = { 0, 1, 4 };
#else
inline constexpr int kDiscLanguages[] = { 0, 1, 3, 4, 5, 6 };
#endif
inline constexpr int kDiscLanguageCount = int(sizeof(kDiscLanguages) / sizeof(kDiscLanguages[0]));

#if QT_DISC_USA
// qt_camera.cpp
#define sub_821C07A8 sub_821C0328
#define __imp__sub_821C07A8 __imp__sub_821C0328
#define sub_821C6478 sub_821C5FF8
#define __imp__sub_821C6478 __imp__sub_821C5FF8
#define sub_821C6238 sub_821C5DB8
#define __imp__sub_821C6238 __imp__sub_821C5DB8
#define sub_821C6610 sub_821C6190
#define __imp__sub_821C6610 __imp__sub_821C6190
#define sub_8223EE30 sub_8223F098
#define __imp__sub_8223EE30 __imp__sub_8223F098
// qt_cheats.cpp
#define sub_821AEAC8 sub_821AE600
#define __imp__sub_821AEAC8 __imp__sub_821AE600
#define sub_821E8D30 sub_821E88A8
#define __imp__sub_821E8D30 __imp__sub_821E88A8
// qt_crosshair.cpp
#define sub_82227E30 sub_82227E58
#define __imp__sub_82227E30 __imp__sub_82227E58
// qt_filters.cpp
#define sub_82117668 sub_82117518
#define __imp__sub_82117668 __imp__sub_82117518
#define sub_82117BB8 sub_82117A68
#define __imp__sub_82117BB8 __imp__sub_82117A68
#define sub_82115540 sub_821153F0
#define __imp__sub_82115540 __imp__sub_821153F0
#define sub_82114C30 sub_82114AE0
#define __imp__sub_82114C30 __imp__sub_82114AE0
#define sub_821102C0 sub_82110170
#define __imp__sub_821102C0 __imp__sub_82110170
#define sub_8210E1E0 sub_8210E090
#define __imp__sub_8210E1E0 __imp__sub_8210E090
#define sub_822386E0 sub_82238948
#define __imp__sub_822386E0 __imp__sub_82238948
// qt_fps.cpp
#define sub_8224A0E0 sub_8224A500
#define __imp__sub_8224A0E0 __imp__sub_8224A500
#define sub_8224A940 sub_8224AD60
#define __imp__sub_8224A940 __imp__sub_8224AD60
#define sub_822E85A8 sub_822E86B8
#define __imp__sub_822E85A8 __imp__sub_822E86B8
// qt_hud.cpp
#define sub_82147D40 sub_82147C90
#define __imp__sub_82147D40 __imp__sub_82147C90
#define sub_82224110 sub_82224138
#define __imp__sub_82224110 __imp__sub_82224138
#define sub_822256E0 sub_82225708
#define __imp__sub_822256E0 __imp__sub_82225708
// qt_stick.cpp
#define sub_821E68A8 sub_821E6470
#define __imp__sub_821E68A8 __imp__sub_821E6470
#endif
