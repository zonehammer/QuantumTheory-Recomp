// Quantum Theory: stick aiming without the build-up (stick_aim in qt.ini: 0 = the game's own,
// 1 = smooth, 2 = linear). Found in the game's code and its media/config/global/client.bin.
//
// What feels like acceleration is three things in the game, one after the other:
// - sub_82318580 ignores the first 30% of each axis and calls 70% full, so the view snaps to the
//   axes and 40% of the travel does all the work;
// - sub_821576B0 bends what is left into a steep curve: half way gives 12% of the speed, 90% 53%;
// - sub_821E68A8 lets the speed grow for as long as the stick is held (sight +2660, in 1/30 s,
//   times "rotary_acceleration"): over half a second to full speed while aiming.
//
// sub_821E68A8(sight, angles, stick, type, build up) turns the stick into angles for a 1/30 s step,
// in radians: +0 up / down (down is positive), +4 left / right (left is positive), +8 roll. The type
// is what the player is doing (0 = not aiming, 1 = aiming, 2 = a scope...), 76 bytes each at +1664:
// +52 / +56 the lowest and highest speed left / right in degrees a step, +60 / +64 up / down, +68 /
// +72 how far the sight may move before the view does (0 for every type). The caller multiplies the
// angles by the game's sensitivity and the real time step. Only the player's own look asks for the
// build-up; the script's use of the function doesn't, and is left alone.
//
// Here the stick itself (input.cpp LookPad) goes in: one round dead zone, the direction as held, and
// the same highest speeds. The mouse, when it plays as the right stick, keeps the game's own way.
#include "game.h"

#if GAME_QT
#include "input.h"
#include "log.h"
#include "options.h"

#include "ppc_context.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>

extern "C" void __imp__sub_821E68A8(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kTypes = 1664, kTypeSize = 76;
    constexpr uint32_t kLookLeft = 0x82594E08, kLookRight = 0x82594E0C, kLookUp = 0x82594E10, kLookDown = 0x82594E14;
    constexpr uint32_t kInvertX = 0x825A14FC, kInvertY = 0x825A14F8;
    constexpr double kRad = 3.14159265358979 / 180.0;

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

    // How far the stick is pushed towards one of the game's inputs: 32-35 are the left stick's left,
    // right, up and down, 36-39 the right stick's. False for anything else (a button).
    bool Pushed(const qt::HostPadState& pad, uint32_t input, double& amount)
    {
        const int16_t axes[4] = { pad.lx, pad.ly, pad.rx, pad.ry };
        if (input < 32 || input > 39)
            return false;
        const bool vertical = (input & 2) != 0, positive = vertical ? (input & 1) == 0 : (input & 1) != 0;
        const double v = axes[(input >= 36 ? 2 : 0) + (vertical ? 1 : 0)] / 32767.0;
        amount = std::clamp(positive ? v : -v, 0.0, 1.0);
        return true;
    }
}

PPC_FUNC(sub_821E68A8)
{
    const uint32_t sight = ctx.r3.u32, angles = ctx.r4.u32, type = ctx.r6.u32;
    const int feel = qt::options::StickAim();
    qt::HostPadState pad;
    if (feel == 0 || ctx.r7.u32 == 0 || type > 11 || !qt::LookPad(pad))
    {
        __imp__sub_821E68A8(ctx, base);
        return;
    }
    const uint32_t of = sight + kTypes + type * kTypeSize;
    double left, right, up, down;
    if (!Pushed(pad, PPC_LOAD_U32(kLookLeft), left) || !Pushed(pad, PPC_LOAD_U32(kLookRight), right) ||
        !Pushed(pad, PPC_LOAD_U32(kLookUp), up) || !Pushed(pad, PPC_LOAD_U32(kLookDown), down) ||
        PPC_LOAD_U32(of + 68) != 0 || PPC_LOAD_U32(of + 72) != 0)
    {
        static std::atomic<bool> s_told{ false };
        if (!s_told.exchange(true))
            qt::Log("Stick: the look isn't on a stick (%u %u %u %u) or the sight moves by itself (type %u): the game's own way",
                    PPC_LOAD_U32(kLookLeft), PPC_LOAD_U32(kLookRight), PPC_LOAD_U32(kLookUp), PPC_LOAD_U32(kLookDown), type);
        __imp__sub_821E68A8(ctx, base);
        return;
    }
    double x = right - left, y = up - down;
    if (PPC_LOAD_U32(kInvertX) != 0)
        x = -x;
    if (PPC_LOAD_U32(kInvertY) != 0)
        y = -y;

    // The player's own dead zone (input.cpp) replaces this one. Few sticks reach the very edge.
    const double dead = qt::options::StickDeadzoneRight() > 0 ? 0.0 : 0.12;
    const double held = std::hypot(x, y), travel = std::clamp((held - dead) / (0.95 - dead), 0.0, 1.0);
    const double speed = feel == 1 ? travel * std::sqrt(travel) : travel;
    const double slowX = LoadFloat(base, of + 52), fastX = LoadFloat(base, of + 56);
    const double slowY = LoadFloat(base, of + 60), fastY = LoadFloat(base, of + 64);

    float turnX = 0, turnY = 0;
    if (speed > 0)
    {
        const double towardsX = x / held, towardsY = y / held;
        turnX = float(-towardsX * (slowX + speed * (fastX - slowX)) * kRad);
        turnY = float(-towardsY * (slowY + speed * (fastY - slowY)) * kRad);
    }
    StoreFloat(base, angles, turnY);
    StoreFloat(base, angles + 4, turnX);
    StoreFloat(base, angles + 8, 0.0f);
    ctx.r3.u64 = turnX != 0 || turnY != 0;

    // One line for each thing the player can be doing, once the stick is well over.
    static std::atomic<uint32_t> s_seen{ 0 };
    const uint32_t bit = 1u << type;
    if (travel > 0.8 && !(s_seen.fetch_or(bit) & bit))
        qt::Log("Stick: %s, type %u: up to %.2f / %.2f degrees a step, no build-up (the game's: %.2f a step for each step held); "
                "stick %.2f %.2f, speed %.0f%%", feel == 1 ? "smooth" : "linear", type, fastX, fastY,
                LoadFloat(base, of + 40), x, y, speed * 100);
}
#endif
