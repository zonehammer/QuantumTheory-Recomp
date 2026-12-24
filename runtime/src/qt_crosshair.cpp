// Quantum Theory: crosshair size (crosshair_size in qt.ini, a percentage; 100 = the game's own).
//
// Each weapon has its own crosshair, a small flat model drawn over the 1280x720 screen
// (media/model/screen/weapon/gunsites/weapon_*_gunsite_dsp: 124 or 252 pixels across), and there
// is one for the general dot. sub_82227E30(model) makes a model's vertex buffers: +32 the ".m.gmr"
// (tables: "hbv" vertex buffers, "dbs" the texture names), +36 the ".l.gmr" (the vertices), +56 the
// buffers made. A crosshair is known by its texture names; its corners are then moved in towards,
// or out from, its middle. A scope's full-screen picture is left alone.
// The corners the game loaded are kept, so the size can change at any time. Before each change the
// memory must still hold exactly what was last written there: if not, the game has unloaded that
// crosshair and it is forgotten.
#include "game.h"

#if GAME_QT
#include "log.h"
#include "options.h"
#include "qt_crosshair.h"

#include "ppc_context.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

extern "C" void __imp__sub_82227E30(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kStride = 24;   // position (3 floats), normal, texture coordinates
    constexpr float kScope = 500.0f;   // half as wide as this or wider: a scope's picture

    struct Part
    {
        uint32_t address;              // the first vertex
        std::vector<float> x, y;       // as the game loaded them
        float midX, midY;
        int size;                      // written there now, in percent
    };
    std::mutex s_lock;                 // loading threads and the game's main thread
    std::vector<Part> s_parts;
    int s_applied = 100;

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

    float Sized(float v, float mid, int size) { return size == 100 ? v : mid + (v - mid) * float(size) / 100.0f; }

    // False if something else is in that memory now.
    bool Resize(uint8_t* base, Part& part, int size)
    {
        for (size_t i = 0; i < part.x.size(); i++)
        {
            const uint32_t at = part.address + uint32_t(i) * kStride;
            if (LoadFloat(base, at) != Sized(part.x[i], part.midX, part.size) ||
                LoadFloat(base, at + 4) != Sized(part.y[i], part.midY, part.size))
                return false;
        }
        if (size != part.size)
            for (size_t i = 0; i < part.x.size(); i++)
            {
                const uint32_t at = part.address + uint32_t(i) * kStride;
                StoreFloat(base, at, Sized(part.x[i], part.midX, size));
                StoreFloat(base, at + 4, Sized(part.y[i], part.midY, size));
            }
        part.size = size;
        return true;
    }

    struct Table
    {
        uint32_t count = 0, size = 0, data = 0;
    };
    Table Find(uint8_t* base, uint32_t file, uint32_t tag)
    {
        const uint32_t tables = std::min<uint32_t>(PPC_LOAD_U32(file + 20), 64);
        for (uint32_t i = 0; i < tables; i++)
        {
            const uint32_t at = file + 32 + i * 16;
            if (PPC_LOAD_U32(at) == tag)
                return { PPC_LOAD_U32(at + 4), PPC_LOAD_U32(at + 8), file + PPC_LOAD_U32(at + 12) };
        }
        return {};
    }

    // The 0xA0000000 / 0xC0000000 / 0xE0000000 views of the console's memory, as one address.
    uint32_t Physical(uint32_t address)
    {
        return address >= 0xE0000000 ? address - 0xE0000000 + 0x1000 : address & 0x1FFFFFFF;
    }

    void Collect(uint8_t* base, uint32_t model)
    {
        const uint32_t main = PPC_LOAD_U32(model + 32), local = PPC_LOAD_U32(model + 36);
        const uint32_t made = PPC_LOAD_U32(model + 56), madeEnd = PPC_LOAD_U32(model + 60);
        if (!main || !local || !made || madeEnd <= made)
            return;
        const uint32_t m = PPC_LOAD_U32(main + 8), l = PPC_LOAD_U32(local + 8);
        if (!m || !l)
            return;
        const Table names = Find(base, m, 0x00646273), buffers = Find(base, m, 0x00686276), vertices = Find(base, l, 0x00646276);
        if (!names.data || !buffers.data || !vertices.data || buffers.size != 16 || buffers.count > 8 ||
            buffers.count > (madeEnd - made) / 4 || names.count > 4096)
            return;
        std::string text;
        for (uint32_t i = 0; i < names.count; i++)
            text += char(PPC_LOAD_U8(names.data + i));
        const size_t found = text.find("_gunsite");
        if (found == std::string::npos)
            return;
        size_t from = text.find_last_of(std::string("/\0", 2), found);
        const std::string name = text.substr(from == std::string::npos ? 0 : from + 1, found - (from == std::string::npos ? 0 : from + 1));

        const int size = qt::options::CrosshairSize();
        int resized = 0, scopes = 0, unknown = 0;
        float width = 0;
        std::lock_guard<std::mutex> hold(s_lock);
        for (uint32_t i = 0; i < buffers.count; i++)
        {
            const uint32_t entry = buffers.data + i * 16;
            const uint32_t bytes = PPC_LOAD_U32(entry + 4), offset = PPC_LOAD_U32(entry + 8), count = bytes / kStride;
            const uint32_t object = PPC_LOAD_U32(made + i * 4), buffer = object ? PPC_LOAD_U32(object + 4) : 0;
            if (!buffer || count < 4 || count > 64 || offset + count * kStride > vertices.count * vertices.size)
            {
                unknown++;
                continue;
            }
            // The buffer uses the file's own memory, or a copy of it.
            const uint32_t loaded = vertices.data + offset, drawn = PPC_LOAD_U32(buffer + 24) & ~3u;
            uint32_t address = loaded;
            if (Physical(drawn) != Physical(loaded))
            {
                address = 0xA0000000 | Physical(drawn);
                if (!drawn || std::memcmp(base + address, base + loaded, count * kStride) != 0)
                {
                    unknown++;
                    continue;
                }
            }
            Part part{ address, {}, {}, 0, 0, 100 };
            for (uint32_t v = 0; v < count; v++)
            {
                part.x.push_back(LoadFloat(base, address + v * kStride));
                part.y.push_back(LoadFloat(base, address + v * kStride + 4));
            }
            const auto [x0, x1] = std::minmax_element(part.x.begin(), part.x.end());
            const auto [y0, y1] = std::minmax_element(part.y.begin(), part.y.end());
            if (!std::isfinite(*x0 + *x1 + *y0 + *y1) || *x1 - *x0 < 1 || *x1 - *x0 > 4096)
            {
                unknown++;
                continue;
            }
            if (*x1 - *x0 >= 2 * kScope)
            {
                scopes++;
                continue;
            }
            part.midX = (*x0 + *x1) / 2, part.midY = (*y0 + *y1) / 2;
            width = *x1 - *x0;
            s_parts.erase(std::remove_if(s_parts.begin(), s_parts.end(), [&](const Part& p) { return p.address == address; }), s_parts.end());
            if (Resize(base, part, size))
            {
                s_parts.push_back(std::move(part));
                resized++;
            }
        }
        qt::Log("Crosshair: %s, %.0f pixels across: %d parts at %d%%, %d scope pictures left alone, %d not understood",
                name.c_str(), width, resized, size, scopes, unknown);
    }
}

PPC_FUNC(sub_82227E30)
{
    const uint32_t model = ctx.r3.u32;
    __imp__sub_82227E30(ctx, base);
    if (model)
        Collect(base, model);
}

void qt::crosshair::OnFrame(uint8_t* base)
{
    const int size = qt::options::CrosshairSize();
    if (size == s_applied)   // game thread only
        return;
    s_applied = size;
    std::lock_guard<std::mutex> hold(s_lock);
    const size_t before = s_parts.size();
    s_parts.erase(std::remove_if(s_parts.begin(), s_parts.end(), [&](Part& p) { return !Resize(base, p, size); }), s_parts.end());
    qt::Log("Crosshair: size %d%%, %zu parts changed, %zu unloaded since", size, s_parts.size(), before - s_parts.size());
}
#endif
