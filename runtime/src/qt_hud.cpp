// Quantum Theory: the HUD, crosshair and menus on an ultrawide picture (ultrawide in qt.ini).
//
// Everything flat is drawn over a 1280x720 screen with one projection, kept at camera +4728 (made by
// sub_82239230, set by sub_8211BE80 for the screen pass and by sub_8223DE70). sub_82224110(index,
// matrix) sets a transform: 0 view, 1 projection, 10 world. When the picture is shown wider, the
// flat projection is narrowed by as much, so what it draws keeps its shape in the middle 16:9.
//
// What was made to cover the screen from side to side (the dark behind a menu, the bars of a scene,
// "game over") must still do so. All of it is small flat parts, a few corners each, and only those
// are 1280 across; tips and pictures stop at 1024. sub_822256E0(part) draws one part of a model and
// sets its world transform on the way: if the part then comes out about as wide as the screen, it
// gets the full projection, and the next part the narrow one again. (Fades are drawn with their own
// matrices by sub_82118148 and cover the wide picture as they are. While a scope is used the
// picture is 16:9: qt_camera.cpp.)
//
// sub_82147D40(out, point) is where a point of the 3D world is on the 1280x720 screen: the scripts
// put markers there. The markers are drawn narrowed as well, so the answer is spread out again.
//
// QT_WIDE_HUD=1 leaves the HUD stretched, to compare.
#include "game.h"

#if GAME_QT
#include "gpu/renderer.h"
#include "log.h"

#include "ppc_context.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>

extern "C" void __imp__sub_82224110(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_822256E0(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_82147D40(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kCameraPtr = 0x825A1344, kFlat = 4728;
    constexpr uint32_t kStride = 24, kMaxCorners = 64;   // position (3 floats), normal, texture coordinates
    constexpr float kFullWidth = 1200;                    // of 1280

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

    // The game's drawing thread only.
    float s_narrowed = 1;                 // the flat projection is set, and by how much it is narrowed (1 = not)
    bool s_part = false, s_full = false;  // a part is being drawn; it has the full projection
    float s_partWidth = 0, s_partHeight = 0;

    // Sets the flat projection, `narrow` times narrower.
    void SetFlat(PPCContext& ctx, uint8_t* base, uint32_t matrix, float narrow)
    {
        PPCContext call = ctx;
        call.r1.u32 = (ctx.r1.u32 - 512) & ~15u;   // clear of what the caller keeps below its frame
        const uint32_t copy = call.r1.u32 + 128;
        std::memcpy(base + copy, base + matrix, 64);
        // Rows are what is multiplied: +0 scales x, +48 moves it, in units of half the picture.
        StoreFloat(base, copy, LoadFloat(base, matrix) / narrow);
        StoreFloat(base, copy + 48, LoadFloat(base, matrix + 48) / narrow);
        call.r3.u64 = 1;
        call.r4.u64 = copy;
        __imp__sub_82224110(call, base);
        ctx.fpscr = call.fpscr;   // the host's rounding state goes with it
    }

    bool IsFlat(uint8_t* base, uint32_t matrix)
    {
        const uint32_t camera = PPC_LOAD_U32(kCameraPtr);
        return camera && std::memcmp(base + matrix, base + camera + kFlat, 64) == 0 &&
               std::fabs(LoadFloat(base, matrix) * 640 - 1) < 0.01f;
    }

    // How wide and high a part is, if it is a small flat one.
    bool Measure(PPCContext& ctx, uint8_t* base, uint32_t part, float& width, float& height)
    {
        PPCContext call = ctx;
        call.r1.u32 = (ctx.r1.u32 - 512) & ~15u;
        call.r3.u64 = part;
        const uint32_t get = PPC_LOAD_U32(PPC_LOAD_U32(part) + 52);
        {
            PPCContext& ctx = call;
            PPC_CALL_INDIRECT_FUNC(get);   // the model it belongs to
        }
        ctx.fpscr = call.fpscr;
        const uint32_t model = call.r3.u32;
        const uint32_t parts = model ? PPC_LOAD_U32(model + 212) : 0, streams = model ? PPC_LOAD_U32(model + 348) : 0;
        const uint32_t buffers = model ? PPC_LOAD_U32(model + 56) : 0, buffersEnd = model ? PPC_LOAD_U32(model + 60) : 0;
        if (!parts || !streams || !buffers)
            return false;
        const uint32_t of = parts + PPC_LOAD_U32(part + 28) * 36;
        if (PPC_LOAD_U16(of + 28) != 1)   // one stream of vertices
            return false;
        const uint32_t stream = streams + PPC_LOAD_U16(of + 26) * 4, index = PPC_LOAD_U16(stream + 2);
        if (PPC_LOAD_U16(stream) != kStride || index >= (buffersEnd - buffers) / 4)
            return false;
        const uint32_t object = PPC_LOAD_U32(buffers + index * 4), buffer = object ? PPC_LOAD_U32(object + 4) : 0;
        if (!buffer)
            return false;
        // The console's vertex fetch constant: the address, and the size in bytes above two flag bits.
        const uint32_t at = PPC_LOAD_U32(buffer + 24) & ~3u, count = (PPC_LOAD_U32(buffer + 28) & 0x03FFFFFC) / kStride;
        if (!at || count < 3 || count > kMaxCorners)
            return false;
        // As qt_crosshair.cpp: any view of the memory, as the 0xA0000000 one.
        const uint32_t address = 0xA0000000 | (at >= 0xE0000000 ? at - 0xE0000000 + 0x1000 : at & 0x1FFFFFFF);
        float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
        for (uint32_t i = 0; i < count; i++)
        {
            const float x = LoadFloat(base, address + i * kStride), y = LoadFloat(base, address + i * kStride + 4);
            x0 = std::min(x0, x), x1 = std::max(x1, x), y0 = std::min(y0, y), y1 = std::max(y1, y);
        }
        width = x1 - x0, height = y1 - y0;
        return std::isfinite(width) && std::isfinite(height) && width >= 0 && width < 10000 && height >= 0 && height < 10000;
    }
}

PPC_FUNC(sub_82224110)
{
    static const bool s_off = std::getenv("QT_WIDE_HUD") != nullptr;
    const uint32_t index = ctx.r3.u32, matrix = ctx.r4.u32;
    if (index == 1)
    {
        const float across = qt::renderer::PictureWide();
        if (!s_off && across > 1.01f && IsFlat(base, matrix))
        {
            static std::atomic<int> s_told{ 0 };
            if (s_told.exchange(int(across * 100)) != int(across * 100))
                qt::Log("Ultrawide: HUD and menus kept 16:9 in the middle (picture x%.2f)", across);
            s_narrowed = across;
            SetFlat(ctx, base, matrix, across);
            return;
        }
        s_narrowed = 1;
    }
    else if (index == 10 && s_part && !s_full)
    {
        const float width = s_partWidth * std::fabs(LoadFloat(base, matrix)) + s_partHeight * std::fabs(LoadFloat(base, matrix + 16));
        if (width >= kFullWidth)
        {
            static std::atomic<int> s_logged{ 0 };
            if (s_logged.fetch_add(1) == 0)
                qt::Log("Ultrawide: a part %.0f x %.0f, drawn %.0f across, covers the whole picture", s_partWidth, s_partHeight, width);
            s_full = true;
            SetFlat(ctx, base, PPC_LOAD_U32(kCameraPtr) + kFlat, 1);
        }
    }
    __imp__sub_82224110(ctx, base);
}

PPC_FUNC(sub_822256E0)
{
    s_part = s_narrowed != 1 && Measure(ctx, base, ctx.r3.u32, s_partWidth, s_partHeight);
    s_full = false;
    __imp__sub_822256E0(ctx, base);
    if (s_full && s_narrowed != 1)
        SetFlat(ctx, base, PPC_LOAD_U32(kCameraPtr) + kFlat, s_narrowed);
    s_part = s_full = false;
}

PPC_FUNC(sub_82147D40)
{
    static const bool s_off = std::getenv("QT_WIDE_HUD") != nullptr;
    const uint32_t out = ctx.r3.u32;
    __imp__sub_82147D40(ctx, base);
    const float across = qt::renderer::PictureWide();
    if (s_off || across <= 1.01f || ctx.r3.u32 == 0)
        return;
    StoreFloat(base, out, 640 + (LoadFloat(base, out) - 640) * across);
    static std::atomic<bool> s_told{ false };
    if (!s_told.exchange(true))
        qt::Log("Ultrawide: points of the 3D view found for the HUD (picture x%.2f)", across);
}
#endif
