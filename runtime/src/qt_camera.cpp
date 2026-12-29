// Quantum Theory: field of view (field_of_view in qt.ini) and native mouse aim (mouse_native).
// Found with the F7 camera finder and the projection finder (camscan.cpp), 24 Dec 2026.
//
// Field of view. The camera on screen (825A1344) keeps its projection at +2608: vertical angle in
// radians, +2612 aspect, +2616 near, +2620 far; +4304 is its mode. sub_8223EE30(camera) builds the
// view, the projection (sub_82317688, a right-handed one) and the culling planes from them once a
// frame. The angle is widened for that call only and put back, so nothing adds up from frame to
// frame and aiming keeps its zoom relative to the wider view.
//
// View while aiming (aim_view). Holding aim (player +3332; +3336 is 1 while looking through a
// scope) changes to a camera of its own, closer and with its own angle. The view is widened by
// aim_view percent for as long as aim is held without the scope, eased in and out in real time.
//
// Ultrawide (ultrawide, ultrawide_scenes). The game still draws a 1280x720 picture; it is shown
// stretched to the wider shape, so every camera with a 16:9 picture gets an aspect (+2612) that
// much wider for the same call. That makes the culling wider too, so nothing is missing at the sides.
// Through a scope the picture is 16:9: the scope's own picture has a round hole and was made for that shape.
// The HUD and menus: qt_hud.cpp.
//
// Mouse aim. The player (825A0FDC) keeps where they look, relative to the body, in radians:
// +2544 up / down (down is positive), +2548 left / right (left is positive), +2552 roll. The play
// camera (sub_8223A3E0) is placed from those angles. sub_821C6478(player, angles) turns by three
// angles, and is what the game itself uses. sub_821C07A8, in the player's update, then applies the
// up / down limits and turns the body after the look. The mouse's angle goes in just before that:
// one mouse count is always the same angle, with no stick dead zone, curve or turn speed limit.
// Where this doesn't run (menus, scenes) the mouse goes back to the right stick after 300 ms
// (input.cpp NativeLookActive). QT_NO_NATIVE_LOOK=1 turns it off.
//
// Mounted guns. On one (player +3440 = 2) sub_821C07A8 only copies the gun's own up / down angle to
// the player, so angles added to the player are lost. The gun is +20 of the entry of type 2 (+8) in
// the player's list at +3788; +2908 its angle up / down, +2912 left / right, +2648 its settings:
// +2632 turning speed, +2636 up, +2640 down, +2644 left and +2648 right limit in degrees.
// sub_821C6238(player, angles) is how the stick turns it: it checks that the player may look now,
// divides the angles by the player's look speed (sub_821C6610), and sub_8229CF70 multiplies them by
// the gun's speed and applies the limits. The mouse goes the same way, with both speeds taken out.
#include "game.h"

#if GAME_QT
#include "gpu/renderer.h"
#include "input.h"
#include "log.h"
#include "options.h"

#include "ppc_context.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>

extern "C" void __imp__sub_8223EE30(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_821C07A8(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_821C6478(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_821C6238(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_821C6610(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kCameraPtr = 0x825A1344, kPlayerPtr = 0x825A0FDC;
    constexpr uint32_t kFovY = 2608, kAspect = 2612, kMode = 4304, kPitch = 2544, kYaw = 2548;
    constexpr uint32_t kAiming = 3332, kScope = 3336;
    constexpr uint32_t kMounted = 3440, kHeldFirst = 3788, kHeldEnd = 3792;
    constexpr uint32_t kGunPitch = 2908, kGunYaw = 2912, kGunSettings = 2648, kGunSpeed = 2632;
    constexpr double kPi = 3.14159265358979, kRad = kPi / 180.0;
    // The play camera is 51.57 degrees high: 81.3 wide at 16:9, shown as 81 (kGameCameraFov).
    const double kGameTanX = 0.858766;

    float LoadFloat(uint8_t* base, uint32_t address)
    {
        uint32_t bits = PPC_LOAD_U32(address);
        float v;
        std::memcpy(&v, &bits, sizeof(v));
        return v;
    }
    void StoreFloat(uint8_t* base, uint32_t address, float v)
    {
        uint32_t bits;
        std::memcpy(&bits, &v, sizeof(bits));
        PPC_STORE_U32(address, bits);
    }

    // How much wider than the game's the view is for aiming, now (game thread only).
    double s_aimWider = 1;
    double AimWider(uint8_t* base, bool scene)
    {
        static std::chrono::steady_clock::time_point s_last;
        static double s_weight = 0;   // 0 = not aiming, 1 = aiming
        const auto now = std::chrono::steady_clock::now();
        const double seconds = std::min(std::chrono::duration<double>(now - s_last).count(), 0.1);
        s_last = now;
        const uint32_t player = PPC_LOAD_U32(kPlayerPtr);
        const bool aiming = !scene && player && PPC_LOAD_U32(player + kAiming) != 0;
        const bool scope = aiming && PPC_LOAD_U32(player + kScope) == 1;
        s_weight = scene ? 0 : std::clamp(s_weight + (aiming && !scope ? seconds : -seconds) / 0.15, 0.0, 1.0);
        const double ease = s_weight * s_weight * (3 - 2 * s_weight);
        return 1 + (qt::options::AimView() / 100.0 - 1) * ease;
    }

    bool SaneAngle(float v) { return std::isfinite(v) && v > 0.02f && v < 3.0f; }

    // The mounted gun the player is on, 0 if there is none.
    uint32_t MountedGun(uint8_t* base, uint32_t player)
    {
        if (PPC_LOAD_U32(player + kMounted) != 2)
            return 0;
        const uint32_t end = PPC_LOAD_U32(player + kHeldEnd);
        for (uint32_t at = PPC_LOAD_U32(player + kHeldFirst), n = 0; at != end && n < 32; at += 4, n++)
            if (const uint32_t held = PPC_LOAD_U32(at); held && PPC_LOAD_U32(held + 8) == 2)
                return PPC_LOAD_U32(held + 20);
        return 0;
    }

    // Turns the mounted gun by these angles (radians; down and left are positive).
    void TurnGun(PPCContext& ctx, uint8_t* base, uint32_t player, uint32_t gun, double down, double left)
    {
        const uint32_t settings = PPC_LOAD_U32(gun + kGunSettings);
        if (!settings)
            return;
        PPCContext call = ctx;
        __imp__sub_821C6610(call, base);
        const double look = call.f1.f64, speed = LoadFloat(base, settings + kGunSpeed);
        const bool turns = std::isfinite(look) && std::isfinite(speed) && look > 1e-4 && speed > 1e-4;
        const float pitch = LoadFloat(base, gun + kGunPitch), yaw = LoadFloat(base, gun + kGunYaw);
        bool allowed = false;
        if (turns)
        {
            // A stack frame of our own, with the angles in it: the function calls others.
            call = ctx;
            const uint32_t frame = (ctx.r1.u32 - 256) & ~15u, angles = frame + 128;
            PPC_STORE_U32(frame, ctx.r1.u32);
            StoreFloat(base, angles, float(down * look / speed));
            StoreFloat(base, angles + 4, float(left * look / speed));
            StoreFloat(base, angles + 8, 0.0f);
            call.r1.u64 = frame;
            call.r3.u64 = player;
            call.r4.u64 = angles;
            __imp__sub_821C6238(call, base);
            ctx.fpscr = call.fpscr;   // it follows the processor's own setting
            allowed = call.r3.u32 != 0;
        }

        // One line for each gun when the mouse first turns it, and one when it may not (game thread only).
        static uint32_t s_turned = 0, s_refused = 0;
        uint32_t& told = allowed ? s_turned : s_refused;
        if (told == gun)
            return;
        told = gun;
        const uint32_t camera = PPC_LOAD_U32(kCameraPtr);
        qt::Log("Mouse: mounted gun %08X %s: asked %.2f down, %.2f left, went from %.2f / %.2f to %.2f / %.2f degrees "
                "(look speed %.3f, the gun's %.3f, limits %.0f up, %.0f down, %.0f left, %.0f right, camera mode %d)",
                gun, allowed ? "turned" : turns ? "may not turn now" : "has no speed", down / kRad, left / kRad,
                pitch / kRad, yaw / kRad, LoadFloat(base, gun + kGunPitch) / kRad, LoadFloat(base, gun + kGunYaw) / kRad,
                look, speed, LoadFloat(base, settings + 2636), LoadFloat(base, settings + 2640),
                LoadFloat(base, settings + 2644), LoadFloat(base, settings + 2648),
                camera ? int(PPC_LOAD_U32(camera + kMode)) : -1);
    }
}

PPC_FUNC(sub_8223EE30)
{
    const uint32_t camera = ctx.r3.u32, mode = PPC_LOAD_U32(camera + kMode);
    const float angle = LoadFloat(base, camera + kFovY);
    // Modes 10 and 11 play the game's scenes: they keep their framing.
    const bool scene = mode == 10 || mode == 11;
    const int fov = qt::options::CameraFov();
    // (Another camera, such as a mirror's, has no part in the easing.)
    if (camera == PPC_LOAD_U32(kCameraPtr))
    {
        s_aimWider = AimWider(base, scene);
        qt::renderer::NoteStoryScene(scene);
        const uint32_t player = PPC_LOAD_U32(kPlayerPtr);
        qt::renderer::NoteScope(!scene && player && PPC_LOAD_U32(player + kAiming) != 0 && PPC_LOAD_U32(player + kScope) == 1);
        qt::renderer::NoteGameplayView();
    }
    const bool widen = !scene && (fov != qt::options::kGameCameraFov || s_aimWider != 1) && SaneAngle(angle);

    // What aiming does to the camera, once for aiming and once for a scope.
    if (const uint32_t player = PPC_LOAD_U32(kPlayerPtr); player && PPC_LOAD_U32(player + kAiming) != 0)
    {
        static int s_frames[2] = {};
        const int scope = PPC_LOAD_U32(player + kScope) == 1;
        if (++s_frames[scope] == 60)   // once it has settled
            qt::Log("FOV: %s, mode %u: %.2f degrees high (51.57 when not aiming), view while aiming %d%%, now x%.2f",
                    scope ? "looking through a scope" : "aiming", mode, angle / kRad, qt::options::AimView(), s_aimWider);
    }

    static std::atomic<uint32_t> s_modes{ 0 };
    const uint32_t bit = 1u << (mode & 31);
    if (!(s_modes.fetch_or(bit) & bit))
        qt::Log("FOV: camera %08X, mode %u: %.2f degrees high%s", camera, mode, angle / kRad, scene ? " (a scene, left alone)" : "");
    static std::atomic<int> s_logged{ 0 };
    if (widen && s_logged.exchange(fov) != fov)
        qt::Log("FOV: widened to %d (the game's own is %d)", fov, qt::options::kGameCameraFov);

    if (widen)
    {
        const double wider = std::tan(fov * kRad / 2) / kGameTanX * s_aimWider;
        // (at most 110 degrees high: a wide field of view and a wide aim view together)
        StoreFloat(base, camera + kFovY, float(std::min(2 * std::atan(std::tan(angle / 2.0) * wider), 110 * kRad)));
    }
    const float aspect = LoadFloat(base, camera + kAspect), across = qt::renderer::PictureWide();
    const bool shape169 = std::fabs(aspect - 16.0f / 9) < 0.02f;
    if (across > 1.01f)
    {
        static std::atomic<int> s_told[2]{};
        if (s_told[shape169].exchange(int(across * 100)) != int(across * 100))
            qt::Log("Ultrawide: camera %08X has aspect %.3f: %s (picture x%.2f)", camera, aspect,
                    shape169 ? "widened" : "left alone", across);
        if (shape169)
            StoreFloat(base, camera + kAspect, aspect * across);
    }
    __imp__sub_8223EE30(ctx, base);
    if (across > 1.01f && shape169)
        StoreFloat(base, camera + kAspect, aspect);
    if (widen)
        StoreFloat(base, camera + kFovY, angle);
}

// The player's look for this frame: limits, and turning the body after it.
PPC_FUNC(sub_821C07A8)
{
    static const bool s_off = std::getenv("QT_NO_NATIVE_LOOK") != nullptr;
    const uint32_t player = ctx.r3.u32;
    double dx, dy;
    if (!s_off && player == PPC_LOAD_U32(kPlayerPtr) && qt::options::MouseAim() && qt::options::MouseNative() &&
        qt::TakeLookDelta(dx, dy) && (dx != 0 || dy != 0))
    {
        // Zoomed in (aiming), a count turns less, by as much as the picture is closer.
        double zoom = 1;
        if (const uint32_t camera = PPC_LOAD_U32(kCameraPtr))
            if (const float angle = LoadFloat(base, camera + kFovY); SaneAngle(angle))
                zoom = std::clamp(std::tan(angle / 2.0) * (16.0 / 9.0) / kGameTanX * s_aimWider, 0.05, 1.0);
        // Sensitivity 50 (the default) = 0.066 degrees a count, as in our other games.
        const double perCount = 0.066 * qt::options::MouseSensitivity() / 50.0 * kRad * zoom;
        constexpr double kMax = 1.2;   // radians in one frame (a stall, a jump of the cursor)
        const double right = std::clamp(dx * perCount, -kMax, kMax);
        double down = std::clamp(dy * perCount, -kMax, kMax);
        if (qt::options::MouseInvertY())
            down = -down;

        if (const uint32_t gun = MountedGun(base, player))
        {
            TurnGun(ctx, base, player, gun, down, -right);
            __imp__sub_821C07A8(ctx, base);   // the player's angle follows the gun's
            return;
        }

        PPCContext call = ctx;   // leaf function: its angles go below this frame's stack
        const uint32_t angles = (ctx.r1.u32 - 256) & ~15u;
        StoreFloat(base, angles, float(down));
        StoreFloat(base, angles + 4, float(-right));
        StoreFloat(base, angles + 8, 0.0f);
        call.r4.u64 = angles;
        const float yaw = LoadFloat(base, player + kYaw), pitch = LoadFloat(base, player + kPitch);
        __imp__sub_821C6478(call, base);

        // One line for each state the player is in, to see which ones the mouse has been through.
        const uint32_t state = PPC_LOAD_U32(player + 3320), stance = PPC_LOAD_U32(player + 3356);
        static std::atomic<uint32_t> s_seen[8];
        const uint32_t seen = 1u << (state & 31);
        if (!(s_seen[stance & 7].fetch_or(seen) & seen))
            qt::Log("Mouse: turns the view itself (state %u, stance %u, aiming %u, turning %u): %.2f right, %.2f down, "
                    "from %.1f / %.1f degrees, zoom x%.2f, sensitivity %d",
                    state, stance, PPC_LOAD_U32(player + 3332), PPC_LOAD_U32(player + 3632), right / kRad, down / kRad,
                    yaw / kRad, pitch / kRad, zoom, qt::options::MouseSensitivity());
    }
    __imp__sub_821C07A8(ctx, base);
}
#endif
