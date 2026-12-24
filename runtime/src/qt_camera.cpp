// Quantum Theory: field of view (field_of_view in qt.ini) and native mouse aim (mouse_native).
// Found with the F7 camera finder and the projection finder (camscan.cpp), 24 Dec 2026.
//
// Field of view. The camera on screen (825A1344) keeps its projection at +2608: vertical angle in
// radians, +2612 aspect, +2616 near, +2620 far; +4304 is its mode. sub_8223EE30(camera) builds the
// view, the projection (sub_82317688, a right-handed one) and the culling planes from them once a
// frame. The angle is widened for that call only and put back, so nothing adds up from frame to
// frame and aiming keeps its zoom relative to the wider view.
//
// Mouse aim. The player (825A0FDC) keeps where they look, relative to the body, in radians:
// +2544 up / down (down is positive), +2548 left / right (left is positive), +2552 roll. The play
// camera (sub_8223A3E0) is placed from those angles. sub_821C6478(player, angles) turns by three
// angles, and is what the game itself uses. sub_821C07A8, in the player's update, then applies the
// up / down limits and turns the body after the look. The mouse's angle goes in just before that:
// one mouse count is always the same angle, with no stick dead zone, curve or turn speed limit.
// Where this doesn't run (menus, scenes) the mouse goes back to the right stick after 300 ms
// (input.cpp NativeLookActive). QT_NO_NATIVE_LOOK=1 turns it off.
#include "game.h"

#if GAME_QT
#include "input.h"
#include "log.h"
#include "options.h"

#include "ppc_context.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>

extern "C" void __imp__sub_8223EE30(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_821C07A8(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_821C6478(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kCameraPtr = 0x825A1344, kPlayerPtr = 0x825A0FDC;
    constexpr uint32_t kFovY = 2608, kMode = 4304, kPitch = 2544, kYaw = 2548;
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

    bool SaneAngle(float v) { return std::isfinite(v) && v > 0.02f && v < 3.0f; }
}

PPC_FUNC(sub_8223EE30)
{
    const uint32_t camera = ctx.r3.u32, mode = PPC_LOAD_U32(camera + kMode);
    const float angle = LoadFloat(base, camera + kFovY);
    // Modes 10 and 11 play the game's scenes: they keep their framing.
    const bool scene = mode == 10 || mode == 11;
    const int fov = qt::options::CameraFov();
    const bool widen = !scene && fov != qt::options::kGameCameraFov && SaneAngle(angle);

    static std::atomic<uint32_t> s_modes{ 0 };
    const uint32_t bit = 1u << (mode & 31);
    if (!(s_modes.fetch_or(bit) & bit))
        qt::Log("FOV: camera %08X, mode %u: %.2f degrees high%s", camera, mode, angle / kRad, scene ? " (a scene, left alone)" : "");
    static std::atomic<int> s_logged{ 0 };
    if (widen && s_logged.exchange(fov) != fov)
        qt::Log("FOV: widened to %d (the game's own is %d)", fov, qt::options::kGameCameraFov);

    if (widen)
    {
        const double wider = std::tan(fov * kRad / 2) / kGameTanX;
        StoreFloat(base, camera + kFovY, float(2 * std::atan(std::tan(angle / 2.0) * wider)));
    }
    __imp__sub_8223EE30(ctx, base);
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
                zoom = std::clamp(std::tan(angle / 2.0) * (16.0 / 9.0) / kGameTanX, 0.05, 1.0);
        // Sensitivity 50 (the default) = 0.066 degrees a count, as in our other games.
        const double perCount = 0.066 * qt::options::MouseSensitivity() / 50.0 * kRad * zoom;
        constexpr double kMax = 1.2;   // radians in one frame (a stall, a jump of the cursor)
        const double right = std::clamp(dx * perCount, -kMax, kMax);
        double down = std::clamp(dy * perCount, -kMax, kMax);
        if (qt::options::MouseInvertY())
            down = -down;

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
