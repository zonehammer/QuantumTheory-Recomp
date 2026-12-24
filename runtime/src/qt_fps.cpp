// Quantum Theory above 30 FPS: the right game speed at any frame rate.
//
// The main loop (sub_8224A0E0) moves the game once per frame by a step counted in
// 30 FPS frames. sub_8224A940 works the step out from the real time of the last frame:
//   step = speed (825708EC) * 30 / rate (82570C30, 30.0) * seconds (825A14F4) * 30
// (825A1528 set: without the seconds) and then holds it between 1.0 and 1.5, unless the
// game is in slow motion (speed below 1). So a frame shorter than 1/30 s still moves the
// game a whole 1/30 s: twice the speed at 60 FPS. Above 30 the lower limit goes, and the
// game takes the smaller steps it already takes in slow motion.
//
// Two things count frames instead of using the step:
//   82575828 +16 speed, +20 slow motion running (-1: no), +24 / +28 / +32 frames left of
//   its three parts (ease in, hold, ease out): 1 is taken off the running part per frame.
//   sub_822E85A8 moves a movie's fades by f1; the loading screen's thread passes 1.0.
#include "game.h"

#if GAME_QT
#include "log.h"
#include "options.h"
#include "os.h"
#include "qt_crosshair.h"

#include "ppc_context.h"

#include <algorithm>
#include <atomic>
#include <cstring>

extern "C" void __imp__sub_8224A0E0(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_8224A940(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_822E85A8(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kSpeed = 0x825708EC;         // 1.0, below it in slow motion
    constexpr uint32_t kRate = 0x82570C30;          // 30.0
    constexpr uint32_t kFrameSeconds = 0x825A14F4;  // the last frame's real time
    constexpr uint32_t kSlowMotion = 0x82575828;
    constexpr double kLongestStep = 1.5;            // the game's own: 20 FPS

    std::atomic<double> s_gameSeconds{ 0 }, s_realSeconds{ 0 };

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

    bool AboveThirty() { return qt::options::Fps() > 30; }

    // The last frame's length in 30 FPS frames.
    double RealStep(uint8_t* base)
    {
        double step = double(LoadFloat(base, kFrameSeconds)) * 30.0;
        if (!(step > 0))   // nothing measured yet
            step = 30.0 / qt::options::Fps();
        return std::clamp(step, 0.02, kLongestStep);
    }
}

namespace qt::options
{
    double GameSpeed()
    {
        double game = s_gameSeconds.exchange(0), real = s_realSeconds.exchange(0);
        return real > 0 ? game / real : 0;
    }
}

// The step for this frame, in f1.
PPC_FUNC(sub_8224A940)
{
    if (!AboveThirty())
    {
        __imp__sub_8224A940(ctx, base);
        return;
    }
    double speed = LoadFloat(base, kSpeed), rate = LoadFloat(base, kRate);
    double step = speed * 30.0 / (rate > 0 ? rate : 30.0) * RealStep(base);
    if (speed >= 1.0)
        step = std::min(step, kLongestStep);
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = double(float(step));
    static std::atomic<bool> logged{ false };
    if (!logged.exchange(true))
        qt::Log("Game speed: steps follow the real frame time (first one %.3f of a 30 FPS frame at %d FPS, speed %.2f, rate %.1f)",
                step, qt::options::Fps(), speed, rate);
}

// The main loop's body, once per frame.
PPC_FUNC(sub_8224A0E0)
{
    static uint64_t last = 0;   // game thread only
    uint64_t now = qt::os::MonotonicNs();
    bool above = AboveThirty();
    double step = above ? RealStep(base) : std::clamp(double(LoadFloat(base, kFrameSeconds)) * 30.0, 1.0, kLongestStep);
    double frame = last ? double(now - last) / 1e9 : 0;
    if (frame > 0 && frame < 0.05)   // (not across loading)
    {
        s_gameSeconds = s_gameSeconds + step / 30.0;
        s_realSeconds = s_realSeconds + frame;
    }
    last = now;
    qt::crosshair::OnFrame(base);

    float before[3];
    for (int i = 0; i < 3; i++)
        before[i] = LoadFloat(base, kSlowMotion + 24 + i * 4);
    __imp__sub_8224A0E0(ctx, base);
    if (!above)
        return;
    // Slow motion lasts as long as at 30 FPS: only this frame's share comes off.
    float unit = LoadFloat(base, kSlowMotion + 16);
    for (int i = 0; i < 3; i++)
    {
        uint32_t address = kSlowMotion + 24 + i * 4;
        if (unit > 0 && before[i] > 0 && LoadFloat(base, address) == before[i] - unit)
        {
            StoreFloat(base, address, float(before[i] - unit * step));
            static bool logged = false;
            if (!logged)
            {
                logged = true;
                qt::Log("Game speed: slow motion timed in real frames (%.1f frames left)", before[i]);
            }
        }
    }
}

// Skip intro movies: the logos at startup are one movie (S_0000, 6 seconds), and no button
// ends it. Its own thread (sub_82287610) plays it over the loading, by a state: 1 = opened,
// 2 = playing, 3 = over. The main loop shows the title screen once it is over, so at
// "playing" this does what that thread does after the last picture: it asks the movie to
// close itself (+40, done by its next update) and sets the state to "over".
// It waits for the movie's first picture (+64), so it never closes a half-opened one.
namespace
{
    void SkipLogoMovie(uint8_t* base, uint32_t movie)
    {
        constexpr uint32_t kLogoMovie = 0x825A153C, kLogoState = 0x825A1540;
        static std::atomic<bool> done{ false };
        if (done || !movie || PPC_LOAD_U32(kLogoMovie) != movie || PPC_LOAD_U32(kLogoState) != 2)
            return;
        if (!qt::options::SkipIntro())
        {
            done = true;
            qt::Log("Skip intro: off, the logo movie plays");
            return;
        }
        uint32_t player = PPC_LOAD_U32(movie + 100);
        if (!player || !PPC_LOAD_U32(movie + 64))
            return;
        done = true;
        uint32_t stream = PPC_LOAD_U32(player);
        if (stream && PPC_LOAD_U32(stream))
        {
            uint32_t playing = PPC_LOAD_U32(stream + 68);
            if (playing == 2 || playing == 3)
                PPC_STORE_U32(stream + 68, 4);
        }
        PPC_STORE_U32(movie + 48, 0);
        PPC_STORE_U32(movie + 40, 1);
        PPC_STORE_U32(kLogoState, 3);
        qt::Log("Skip intro: logo movie ended at its first picture");
    }
}

// A movie's update; f1 = the step for its fades.
PPC_FUNC(sub_822E85A8)
{
    if (ctx.f1.f64 == 1.0 && AboveThirty())   // the loading screen's thread
        ctx.f1.f64 = double(float(30.0 / qt::options::Fps()));
    uint32_t movie = ctx.r3.u32;
    __imp__sub_822E85A8(ctx, base);
    SkipLogoMovie(base, movie);
}
#endif
