// Quantum Theory's button icons, redrawn sharply for an Xbox controller, a PlayStation
// controller or the keyboard and mouse. Plain functions with no runtime dependencies (prompts.cpp
// calls them, and they can be tried on the disc's textures without the game).
//
// The icons are in three kinds of texture, each the same in every language:
//   button.gsr        128x512 DXT5, two 64x32 cells a row: menus, HUD and captions
//   padconfig_cur.gsr 1024x512 DXT5: the list beside the Controls screen's picture
//   tips<n>_base.gsr  1024x512 DXT1: the tutorial pages, with icons painted in
// They are recognised by a hash of their blocks (untiled, byte-swapped). The whole
// texture is enlarged, then each icon is taken out and the new one drawn there, so
// everything else stays the game's own.
#pragma once
#include "prompt_art.h"

#include <functional>

namespace qt::qt_icons
{
    using prompt_art::Label;
    using prompt_art::Rgba;
    using prompt_art::Seg;

    enum class Style { Xbox, PlayStation, Keyboard };

    enum class Sym { A, B, X, Y, LB, RB, LT, RT, Back, Start, LPress, RPress, LUp, RUp, LStick, RStick,
                     LDown, LAround, DNone, DUpLeftRight, Plus, DAll, DLeftRight, DUpDown, DDown, DUp, DLeft, DRight };

    struct Icon
    {
        Sym sym;
        float x0, y0, x1, y1;   // the Xbox icon's box, in the texture's pixels
    };

    struct Sheet
    {
        const char* name;
        uint64_t hash;
        uint32_t format, w, h, scale;
        std::vector<Icon> icons;
        float widest = 0;   // the widest key there is room for (0: any)
    };

    inline const std::vector<Sheet>& Sheets()
    {
        auto disc = [](Sym s, float cx, float cy, float r) { return Icon{ s, cx - r, cy - r, cx + r, cy + r }; };
        static const std::vector<Sheet> sheets = {
            { "button sheet", 0x048B388501DB93E2ull, 20, 128, 512, 4,
              { disc(Sym::B, 32.3f, 16.5f, 12.7f), disc(Sym::A, 96.2f, 16.5f, 12.7f),
                disc(Sym::Y, 32.3f, 48.4f, 12.7f), disc(Sym::X, 96.2f, 48.4f, 12.7f),
                { Sym::LB, 15, 71, 49, 88.5f }, { Sym::RB, 79, 71, 114, 88.5f },
                { Sym::LT, 25, 97, 39.5f, 126.5f }, { Sym::RT, 89, 97, 103.5f, 126.5f },
                { Sym::DAll, 17, 129, 47, 159 }, { Sym::DLeftRight, 81, 132, 111, 156 },
                { Sym::DUpDown, 20, 161, 44, 191 }, { Sym::DDown, 84, 164, 108, 191 },
                { Sym::DUp, 20, 192, 44, 220 }, { Sym::DLeft, 81, 196, 108, 220 },
                { Sym::DRight, 20, 228, 47, 252 }, { Sym::DNone, 84, 228, 108, 252 },
                { Sym::Start, 17.5f, 258, 47.5f, 287 }, { Sym::Back, 81, 258, 111, 287 },
                { Sym::LPress, 21, 289, 44, 318 }, { Sym::RPress, 80, 289, 103, 318 },
                { Sym::LUp, 21, 320, 44, 350 }, { Sym::RUp, 85, 320, 108, 350 }, { Sym::Plus, 25.7f, 361, 37.7f, 373 },
                { Sym::LB, 2, 394, 24, 408 }, { Sym::RB, 26, 394, 48, 408 },
                { Sym::LT, 73, 387, 85, 413 }, { Sym::RT, 96, 387, 108, 413 },
                { Sym::LStick, 21, 420, 44, 443 }, { Sym::RStick, 85, 420, 108, 443 } } },
            { "Controls screen", 0x108F57E34DDFCC65ull, 20, 1024, 512, 2,
              { disc(Sym::A, 24.1f, 24.8f, 13), disc(Sym::Y, 24.8f, 90.7f, 13), disc(Sym::X, 23.9f, 155.8f, 13),
                disc(Sym::B, 23.7f, 221.8f, 13), { Sym::RB, 15, 282, 45, 297 }, { Sym::RT, 23, 347, 36.5f, 376 },
                { Sym::LB, 14.3f, 414, 44.3f, 429 }, { Sym::LT, 312, 15, 326, 44 },
                { Sym::LB, 306, 455, 336, 470 }, { Sym::LT, 358.3f, 449, 372, 478 },
                { Sym::DUpLeftRight, 303, 77, 344, 117 }, { Sym::DDown, 307, 139, 340, 176 }, disc(Sym::LStick, 318, 223.7f, 13.3f),
                { Sym::LPress, 304.5f, 252, 331.5f, 284 }, disc(Sym::RStick, 318, 347.8f, 13.3f),
                { Sym::RPress, 304.5f, 376, 331.5f, 408 } }, 31 },
            { "tutorial page 1", 0x251C5FCCB68C6A9Bull, 18, 1024, 512, 2, { disc(Sym::A, 598, 306.3f, 18.6f) } },
            { "tutorial page 2", 0x0D7BCEF9732D7C74ull, 18, 1024, 512, 2, { disc(Sym::A, 511.3f, 408.3f, 18.6f) } },
            { "tutorial page 3", 0x301E59B37125BA6Cull, 18, 1024, 512, 2,
              { { Sym::LT, 352, 79, 371.5f, 121 }, { Sym::RT, 438.5f, 79, 458, 121 }, { Sym::RT, 375, 276, 395, 318 } } },
            { "tutorial page 4", 0xAF1ECB88599AB8CAull, 18, 1024, 512, 2,
              { { Sym::LAround, 354.5f, 87, 418, 142 }, disc(Sym::A, 475.3f, 117.5f, 18.6f),
                { Sym::LDown, 364, 325, 411, 379 }, disc(Sym::A, 477, 348.5f, 18.6f) } },
            { "tutorial page 5", 0xF3499F86E8D4EAECull, 18, 1024, 512, 2, { { Sym::LT, 497, 164, 517.3f, 206 } } },
            { "tutorial page 7", 0xE2357A62EFDAE210ull, 18, 1024, 512, 2, { disc(Sym::B, 510.3f, 229.7f, 18.6f) } },
            { "tutorial page 9", 0x85AB16B8BE907941ull, 18, 1024, 512, 2, { { Sym::LB, 464, 215, 508.5f, 238 } } },
            { "tutorial page 11", 0xDA4B06338FA7403Cull, 18, 1024, 512, 2,
              { disc(Sym::Y, 504, 160.3f, 18.6f), disc(Sym::X, 592, 160.3f, 18.6f),
                disc(Sym::Y, 708.3f, 449.3f, 18.6f), disc(Sym::X, 796.3f, 449.3f, 18.6f) } },
            { "tutorial page 12", 0x51C35273374DF803ull, 18, 1024, 512, 2,
              { disc(Sym::X, 290.7f, 189, 20.7f), disc(Sym::Y, 627, 224, 20.7f), disc(Sym::Y, 730, 224, 20.7f),
                disc(Sym::X, 626.7f, 314.3f, 20.7f), disc(Sym::X, 730, 314, 20.7f) } },
            { "tutorial page 13", 0x03FA86EBA33BC125ull, 18, 1024, 512, 2,
              { { Sym::RT, 443, 300, 463, 342 }, { Sym::RB, 917, 309.5f, 961, 332.5f } } },
            { "tutorial page 14", 0x4C29E03140AB1C44ull, 18, 1024, 512, 2, { { Sym::RPress, 489.5f, 151, 531, 201 } } },
        };
        return sheets;
    }

    inline const Sheet* Find(uint32_t format, uint32_t w, uint32_t h, uint64_t hash)
    {
        for (auto& s : Sheets())
            if (s.hash == hash && s.format == format && s.w == w && s.h == h)
                return &s;
        return nullptr;
    }

    // What a pad button or stick direction is on the keyboard / mouse ("A", "LB",
    // "DPAD_UP", "MOVE_UP", "LOOK"); false when nothing is bound to it.
    using Keys = std::function<bool(const char*, Label&)>;

    struct Canvas
    {
        int w = 0, h = 0;
        float s = 1;   // canvas pixels per texture pixel
        std::vector<uint8_t> px;

        void Over(int x, int y, float r, float g, float b, float a)
        {
            if (x < 0 || y < 0 || x >= w || y >= h || a <= 0.002f)
                return;
            a = std::min(a, 1.f);
            uint8_t* d = &px[(size_t(y) * w + x) * 4];
            float da = d[3] / 255.f, oa = a + da * (1 - a);
            const float c[3] = { r, g, b };
            for (int i = 0; i < 3; i++)
                d[i] = uint8_t(std::clamp((c[i] * a + d[i] * da * (1 - a)) / oa + 0.5f, 0.f, 255.f));
            d[3] = uint8_t(std::min(255.f, oa * 255 + 0.5f));
        }
    };

    // The guest texture enlarged (bilinear, alpha-weighted).
    inline Canvas Enlarge(const std::vector<Rgba>& src, int w, int h, int scale)
    {
        Canvas c;
        c.w = w * scale;
        c.h = h * scale;
        c.s = float(scale);
        c.px.resize(size_t(c.w) * c.h * 4);
        for (int y = 0; y < c.h; y++)
        {
            float fy = (y + 0.5f) / scale - 0.5f;
            int y0 = int(std::floor(fy));
            float ty = fy - y0;
            for (int x = 0; x < c.w; x++)
            {
                float fx = (x + 0.5f) / scale - 0.5f;
                int x0 = int(std::floor(fx));
                float tx = fx - x0, acc[4] = {};
                for (int j = 0; j < 2; j++)
                    for (int i = 0; i < 2; i++)
                    {
                        const Rgba& p = src[size_t(std::clamp(y0 + j, 0, h - 1)) * w + std::clamp(x0 + i, 0, w - 1)];
                        float a = p.a * (i ? tx : 1 - tx) * (j ? ty : 1 - ty);
                        acc[0] += p.r * a; acc[1] += p.g * a; acc[2] += p.b * a; acc[3] += a;
                    }
                uint8_t* d = &c.px[(size_t(y) * c.w + x) * 4];
                for (int k = 0; k < 3; k++)
                    d[k] = acc[3] > 0 ? uint8_t(std::min(255.f, acc[k] / acc[3] + 0.5f)) : 0;
                d[3] = uint8_t(std::min(255.f, acc[3] + 0.5f));
            }
        }
        return c;
    }

    // Takes the Xbox icon out: each row of its box runs from what is left of the
    // box to what is right of it. `clear`: to nothing, in the button sheet. `flat`:
    // just what is right of it (the Controls screen's plain panels, whose edge is on the left).
    inline void Erase(Canvas& c, const Icon& icon, float margin, bool clear, bool flat)
    {
        int x0 = std::max(0, int((icon.x0 - margin) * c.s)), x1 = std::min(c.w - 1, int((icon.x1 + margin + 1) * c.s));
        int y0 = std::max(0, int((icon.y0 - margin) * c.s)), y1 = std::min(c.h - 1, int((icon.y1 + margin + 1) * c.s));
        for (int y = y0; y <= y1; y++)
        {
            uint8_t l[4], r[4];
            std::memcpy(l, &c.px[(size_t(y) * c.w + x0) * 4], 4);
            std::memcpy(r, &c.px[(size_t(y) * c.w + x1) * 4], 4);
            if (clear)
                l[3] = r[3] = 0;
            if (flat)
                std::memcpy(l, r, 4);
            for (int x = x0; x <= x1; x++)
            {
                float t = x1 > x0 ? float(x - x0) / (x1 - x0) : 0;
                for (int k = 0; k < 4; k++)
                    c.px[(size_t(y) * c.w + x) * 4 + k] = uint8_t(l[k] + (r[k] - l[k]) * t + 0.5f);
            }
        }
    }

    // Worn metal: smooth noise, 0 .. 1.
    inline float Grain(float x, float y)
    {
        auto at = [](int i, int j) {
            uint32_t n = uint32_t(i) * 374761393u + uint32_t(j) * 668265263u;
            n = (n ^ (n >> 13)) * 1274126177u;
            return ((n ^ (n >> 16)) & 1023) / 1023.f;
        };
        int i = int(std::floor(x)), j = int(std::floor(y));
        float u = x - i, v = y - j;
        return (at(i, j) * (1 - u) + at(i + 1, j) * u) * (1 - v) + (at(i, j + 1) * (1 - u) + at(i + 1, j + 1) * u) * v;
    }

    // Distance to a box with its own left and right corner radii (negative inside).
    inline float BoxDist(float x, float y, float x0, float y0, float x1, float y1, float rl, float rr)
    {
        float cx = (x0 + x1) / 2, cy = (y0 + y1) / 2, r = x < cx ? rl : rr;
        float qx = std::fabs(x - cx) - (x1 - x0) / 2 + r, qy = std::fabs(y - cy) - (y1 - y0) / 2 + r;
        float ox = std::max(qx, 0.f), oy = std::max(qy, 0.f);
        return std::sqrt(ox * ox + oy * oy) + std::min(std::max(qx, qy), 0.f) - r;
    }

    // Calls f(x, y, px, py) for each canvas pixel of a box (texture pixels).
    template <typename F>
    void Each(Canvas& c, float x0, float y0, float x1, float y1, F&& f)
    {
        for (int y = std::max(0, int(y0 * c.s)); y <= std::min(c.h - 1, int(y1 * c.s) + 1); y++)
            for (int x = std::max(0, int(x0 * c.s)); x <= std::min(c.w - 1, int(x1 * c.s) + 1); x++)
                f(x, y, (x + 0.5f) / c.s, (y + 0.5f) / c.s);
    }

    // How much of a pixel a shape covers, from its distance in texture pixels.
    inline float Cover(const Canvas& c, float dist) { return std::clamp(0.5f - dist * c.s, 0.f, 1.f); }

    // A plate of light worn metal, as the game's shoulder buttons.
    inline void Plate(Canvas& c, float x0, float y0, float x1, float y1, float rl, float rr)
    {
        const float u = std::min(x1 - x0, y1 - y0) / 16;   // the plate's own unit
        Each(c, x0 - 3 * u, y0 - 3 * u, x1 + 4 * u, y1 + 4 * u, [&](int x, int y, float px, float py) {
            float shadow = BoxDist(px - 1.1f * u, py - 1.1f * u, x0, y0, x1, y1, rl, rr);
            c.Over(x, y, 0, 0, 0, 0.6f * std::clamp(1 - shadow / (2.4f * u), 0.f, 1.f));
            float d = BoxDist(px, py, x0, y0, x1, y1, rl, rr);
            c.Over(x, y, 22, 22, 22, Cover(c, d));
            float in = d + 0.9f * u, t = std::clamp((py - y0) / (y1 - y0), 0.f, 1.f);
            float v = 226 - 74 * t + 34 * (Grain(px * 0.55f / u, py * 0.55f / u) - 0.5f) +
                      16 * (Grain(px * 1.7f / u, py * 1.7f / u) - 0.5f);
            float edge = std::clamp(1 + in / (1.6f * u), 0.f, 1.f);   // the bevel
            v += edge * (34 - 86 * std::clamp((t - 0.2f) / 0.6f, 0.f, 1.f));
            c.Over(x, y, v, v, v * 0.985f, Cover(c, in));
        });
    }

    inline void Strokes(Canvas& c, const std::vector<Seg>& segs, const std::vector<prompt_art::Box>& fills, float width,
                        float x0, float y0, float x1, float y1, float r, float g, float b, float a = 1, float dx = 0, float dy = 0)
    {
        Each(c, x0 + dx, y0 + dy, x1 + dx, y1 + dy, [&](int x, int y, float px, float py) {
            float d = 1e9f;
            for (auto& s : segs)
                d = std::min(d, prompt_art::SegDist(px - dx, py - dy, s) - width / 2);
            for (auto& f : fills)
                d = std::min(d, BoxDist(px - dx, py - dy, f.x0, f.y0, f.x1, f.y1, 0, 0));
            c.Over(x, y, r, g, b, a * Cover(c, d));
        });
    }

    // Two letters in the game's own serif style ("LB"), side by side or one above
    // the other, as its LB and LT are.
    inline void Serif(Canvas& c, const char* text, float x0, float y0, float x1, float y1, bool stacked)
    {
        const float bw = x1 - x0, bh = y1 - y0;
        const float th = stacked ? bh * 0.33f : bh * 0.58f, cw = th * 0.62f, gap = stacked ? th * 0.32f : th * 0.36f;
        std::vector<Seg> thick, thin;
        for (int i = 0; i < 2; i++)
        {
            float ox = stacked ? (x0 + x1 - cw) / 2 : (x0 + x1) / 2 + (i ? gap / 2 : -gap / 2 - cw);
            float oy = stacked ? (y0 + y1) / 2 + (i ? gap / 2 : -gap / 2 - th) : (y0 + y1 - th) / 2;
            prompt_art::Glyph(text[i], ox, oy, th, th, thick);
            auto serif = [&](float x, float y, float half) {
                thin.push_back({ ox + (x - half) * th, oy + y * th, ox + (x + half) * th, oy + y * th });
            };
            if (text[i] == 'L') { serif(0, 0, 0.17f); serif(-0.04f, 1, 0.13f); thin.push_back({ ox + 0.62f * th, oy + th, ox + 0.62f * th, oy + 0.76f * th }); }
            if (text[i] == 'R') { serif(-0.03f, 0, 0.14f); serif(0, 1, 0.17f); serif(0.7f, 1, 0.1f); }
            if (text[i] == 'B') { serif(-0.05f, 0, 0.12f); serif(-0.05f, 1, 0.12f); }
            if (text[i] == 'T')
            {
                serif(0.31f, 1, 0.2f);
                for (float x : { -0.03f, 0.65f })
                    thin.push_back({ ox + x * th, oy, ox + x * th, oy + 0.24f * th });
            }
            if (text[i] == '1') serif(0.34f, 1, 0.24f);
            if (text[i] == '2') thin.push_back({ ox + 0.66f * th, oy + th, ox + 0.66f * th, oy + 0.8f * th });
        }
        (void)bw;
        Strokes(c, thick, {}, th * 0.19f, x0, y0, x1, y1, 16, 16, 16);
        Strokes(c, thin, {}, th * 0.1f, x0, y0, x1, y1, 16, 16, 16);
    }

    // A glass button: dark with a coloured symbol (PlayStation), or coloured with its
    // letter (Xbox).
    inline void Face(Canvas& c, Sym sym, float cx, float cy, float r, bool xbox)
    {
        using prompt_art::Symbol;
        const Symbol s = sym == Sym::A ? Symbol::Cross : sym == Sym::B ? Symbol::Circle
                       : sym == Sym::X ? Symbol::Square : Symbol::Triangle;
        const int which = s == Symbol::Cross ? 0 : s == Symbol::Circle ? 1 : s == Symbol::Square ? 2 : 3;
        static const float kSymbol[4][3] = { { 118, 168, 240 }, { 240, 84, 92 }, { 236, 134, 200 }, { 72, 212, 170 } };
        static const float kGlass[4][3] = { { 84, 158, 34 }, { 190, 34, 44 }, { 34, 104, 182 }, { 206, 158, 28 } };
        static const float kLetter[4][3] = { { 226, 250, 196 }, { 255, 214, 214 }, { 208, 234, 255 }, { 255, 244, 196 } };
        const float* col = xbox ? kLetter[which] : kSymbol[which];
        const float* glass = kGlass[which];
        float width = r * 0.21f, ring = 0;
        std::vector<Seg> segs;
        if (xbox)
        {
            float th = r * 1.02f;
            prompt_art::Glyph("ABXY"[which], cx - th * 0.31f, cy - th * 0.5f, th, th, segs);
        }
        else
        {
            segs = prompt_art::SymbolStrokes(s, cx, cy, r * 1.06f, width, ring);
            width *= 0.92f;
        }
        Each(c, cx - r * 1.3f, cy - r * 1.3f, cx + r * 1.4f, cy + r * 1.4f, [&](int x, int y, float px, float py) {
            float dx = px - cx, dy = py - cy, d = std::sqrt(dx * dx + dy * dy);
            float sd = std::sqrt((dx - r * 0.09f) * (dx - r * 0.09f) + (dy - r * 0.09f) * (dy - r * 0.09f));
            c.Over(x, y, 0, 0, 0, 0.6f * std::clamp(1 - (sd - r) / (r * 0.2f), 0.f, 1.f));
            // The metal rim: light towards the top left and the bottom right.
            float light = (dx + dy) / (r * 1.414f);
            float rim = 96 + 120 * light * light + 14 * (Grain(px * 6 / r, py * 6 / r) - 0.5f);
            c.Over(x, y, rim, rim, rim, Cover(c, d - r));
            float in = r * 0.88f, t = std::clamp(d / in, 0.f, 1.f), low = std::clamp((dy + dx * 0.5f) / in * 0.5f + 0.5f, 0.f, 1.f);
            if (xbox)
            {
                float v = 0.5f + 0.62f * low + 0.12f * (Grain(px * 5 / r, py * 5 / r) - 0.5f) - 0.28f * t * t * t * (1 - low);
                c.Over(x, y, glass[0] * v, glass[1] * v, glass[2] * v, Cover(c, d - in));
            }
            else
            {
                float v = 26 + 40 * low * t + 9 * (Grain(px * 5 / r, py * 5 / r) - 0.5f);
                c.Over(x, y, v, v, v * 1.06f, Cover(c, d - in));
            }
        });
        // The symbol, slightly raised: a dark edge below it and light along its top.
        auto draw = [&](float w, float ox, float oy, float cr, float cg, float cb, float a) {
            Each(c, cx - r, cy - r, cx + r, cy + r, [&](int x, int y, float px, float py) {
                px -= ox;
                py -= oy;
                float d = 1e9f;
                if (ring > 0)
                    d = std::fabs(std::sqrt((px - cx) * (px - cx) + (py - cy) * (py - cy)) - ring) - w / 2;
                for (auto& sg : segs)
                    d = std::min(d, prompt_art::SegDist(px, py, sg) - w / 2);
                c.Over(x, y, cr, cg, cb, a * Cover(c, d));
            });
        };
        draw(width * 1.35f, r * 0.05f, r * 0.05f, 0, 0, 0, xbox ? 0.5f : 0.75f);
        draw(width, 0, 0, col[0], col[1], col[2], 1);
        draw(width * 0.32f, -r * 0.02f, -r * 0.03f, 255, 255, 255, 0.35f);
        // The glass: a soft shine at the top, a small bright spot top left.
        Each(c, cx - r, cy - r, cx + r, cy + r, [&](int x, int y, float px, float py) {
            float dx = (px - cx) / r, dy = (py - cy) / r;
            float e = std::sqrt(dx * dx / 0.52f + (dy + 0.52f) * (dy + 0.52f) / 0.085f);
            c.Over(x, y, 255, 255, 255, 0.22f * std::clamp((1 - e) * 2.2f, 0.f, 1.f));
            float q = std::sqrt((dx + 0.42f) * (dx + 0.42f) + (dy + 0.62f) * (dy + 0.62f));
            c.Over(x, y, 255, 255, 255, 0.8f * std::clamp((0.13f - q) / 0.07f, 0.f, 1.f));
        });
    }

    // A white triangle with a dark edge, its tip at (tx, ty) pointing (ux, uy).
    inline void Arrow(Canvas& c, float tx, float ty, float ux, float uy, float len, float half, float edge)
    {
        const float m = len + half + 2 * edge, n = std::sqrt(len * len + half * half);
        Each(c, tx - m, ty - m, tx + m, ty + m, [&](int x, int y, float px, float py) {
            float along = -((px - tx) * ux + (py - ty) * uy), side = std::fabs((px - tx) * uy - (py - ty) * ux);
            float d = std::max((side * len - along * half) / n, along - len);
            c.Over(x, y, 18, 18, 18, Cover(c, d - edge));
            float v = 252 - 40 * std::clamp(along / len, 0.f, 1.f);
            c.Over(x, y, v, v, v, Cover(c, d));
        });
    }

    // A round metal pad: its shadow, dark edge and rim, and the bowl inside.
    inline void Disc(Canvas& c, float cx, float cy, float r, float rimWidth, float bowlTop, float bowlBottom)
    {
        Each(c, cx - r * 1.3f, cy - r * 1.3f, cx + r * 1.4f, cy + r * 1.4f, [&](int x, int y, float px, float py) {
            float dx = px - cx, dy = py - cy, d = std::sqrt(dx * dx + dy * dy);
            float sd = std::sqrt((dx - r * 0.09f) * (dx - r * 0.09f) + (dy - r * 0.09f) * (dy - r * 0.09f));
            c.Over(x, y, 0, 0, 0, 0.6f * std::clamp(1 - (sd - r) / (r * 0.2f), 0.f, 1.f));
            c.Over(x, y, 22, 22, 22, Cover(c, d - r));
            float t = std::clamp(dy / r * 0.5f + 0.5f, 0.f, 1.f), grain = Grain(px * 6 / r, py * 6 / r) - 0.5f;
            float v = 214 - 104 * t + 26 * grain;
            c.Over(x, y, v, v, v * 0.985f, Cover(c, d - r * 0.93f));
            float in = r * (0.93f - rimWidth);
            c.Over(x, y, 24, 24, 24, 0.8f * Cover(c, d - in - r * 0.035f));
            v = bowlTop + (bowlBottom - bowlTop) * std::clamp(dy / in * 0.5f + 0.5f, 0.f, 1.f) + 16 * grain;
            c.Over(x, y, v, v, v * 0.985f, Cover(c, d - in));
        });
    }

    inline void Stick(Canvas& c, char letter, float cx, float cy, float r, float drop = 0)
    {
        Disc(c, cx, cy, r, 0.17f, 40, 104);
        cy += drop * r;
        std::vector<Seg> segs;
        float th = r * 0.92f;
        prompt_art::Glyph(letter, cx - th * (letter == 'L' ? 0.29f : 0.33f), cy - th / 2, th, th, segs);
        Strokes(c, segs, {}, r * 0.36f, cx - r, cy - r, cx + r, cy + r, 14, 14, 14, 0.8f, r * 0.03f, r * 0.03f);
        Strokes(c, segs, {}, r * 0.19f, cx - r, cy - r, cx + r, cy + r, 240, 240, 236);
    }

    inline void DPad(Canvas& c, float cx, float cy, float r)
    {
        Disc(c, cx, cy, r, 0.07f, 44, 78);
        Each(c, cx - r, cy - r, cx + r, cy + r, [&](int x, int y, float px, float py) {
            float l = r * 0.8f, w = r * 0.29f, e = r * 0.07f;
            float d = std::min(BoxDist(px, py, cx - l, cy - w, cx + l, cy + w, e, e),
                               BoxDist(px, py, cx - w, cy - l, cx + w, cy + l, e, e));
            c.Over(x, y, 18, 18, 18, Cover(c, d - r * 0.055f));
            float t = std::clamp((py - cy) / l * 0.5f + 0.5f, 0.f, 1.f), edge = std::clamp(1 + d / (r * 0.12f), 0.f, 1.f);
            float v = 206 - 66 * t + 24 * (Grain(px * 6 / r, py * 6 / r) - 0.5f) + edge * (30 - 64 * t);
            float mid = std::sqrt((px - cx) * (px - cx) + (py - cy) * (py - cy)) / (r * 0.2f);   // the dip in the middle
            v -= 34 * std::clamp(1.3f - mid, 0.f, 1.f);
            c.Over(x, y, v, v, v * 0.985f, Cover(c, d));
        });
    }

    // Start / Back (Select): the word over an oval button with an arrow.
    inline void WordButton(Canvas& c, const char* word, bool right, const Icon& icon)
    {
        const float cx = (icon.x0 + icon.x1) / 2, h = 15, w = 29, y0 = icon.y0 + 12.2f, cy = y0 + h / 2;
        Plate(c, cx - w / 2, y0, cx + w / 2, y0 + h, h / 2, h / 2);
        Arrow(c, cx + (right ? 4.4f : -4.4f), cy, right ? 1.f : -1.f, 0, 7.6f, 4.4f, 1.0f);
        std::vector<Seg> segs;
        const float n = float(std::strlen(word)), th = 7.4f, adv = th * 0.88f;
        const float ox = cx - (adv * n - th * 0.26f) / 2, oy = icon.y0 + 1.6f;
        for (int i = 0; word[i]; i++)
            prompt_art::Glyph(word[i], ox + i * adv, oy, th, th, segs);
        const float x0 = ox - 2, x1 = ox + adv * n + 2;
        Strokes(c, segs, {}, 3.4f, x0, icon.y0 - 1, x1, oy + th + 2, 20, 20, 20);
        Strokes(c, segs, {}, 1.35f, x0, icon.y0 - 1, x1, oy + th + 2, 232, 232, 228);
    }

    // A controller's icon, Xbox or PlayStation (the old one is already out).
    inline void Pad(Canvas& c, const Icon& icon, bool ps)
    {
        const float cx = (icon.x0 + icon.x1) / 2, cy = (icon.y0 + icon.y1) / 2;
        const float bw = icon.x1 - icon.x0, bh = icon.y1 - icon.y0;
        const char* plate = nullptr;
        // An arrow just outside a disc, pointing away from it.
        auto arrow = [&](float x, float y, float r, float ux, float uy) {
            Arrow(c, x + ux * r * 1.32f, y + uy * r * 1.32f, ux, uy, r * 0.46f, r * 0.4f, r * 0.09f);
        };
        switch (icon.sym)
        {
        case Sym::A: case Sym::B: case Sym::X: case Sym::Y:
            Face(c, icon.sym, cx, cy, bw / 2 + 0.4f, !ps);
            return;
        case Sym::LB: plate = ps ? "L1" : "LB"; break;
        case Sym::RB: plate = ps ? "R1" : "RB"; break;
        case Sym::LT: plate = ps ? "L2" : "LT"; break;
        case Sym::RT: plate = ps ? "R2" : "RT"; break;
        case Sym::Start: WordButton(c, "START", true, icon); return;
        case Sym::Back: WordButton(c, ps ? "SELECT" : "BACK", false, icon); return;
        case Sym::LStick: Stick(c, 'L', cx, cy, bw / 2); return;
        case Sym::RStick: Stick(c, 'R', cx, cy, bw / 2); return;
        case Sym::LPress: case Sym::RPress:
        {
            float r = std::min(bw / 2, bh * 0.4f), y = icon.y1 - r;
            Stick(c, icon.sym == Sym::LPress ? 'L' : 'R', cx, y, r, 0.1f);
            std::vector<Seg> v;   // two chevrons pressing on it
            for (float top : { icon.y0 - r * 0.02f, icon.y0 + r * 0.29f })
            {
                v.push_back({ cx - r * 0.5f, top, cx, top + r * 0.26f });
                v.push_back({ cx, top + r * 0.26f, cx + r * 0.5f, top });
            }
            Strokes(c, v, {}, r * 0.33f, cx - r, icon.y0 - r * 0.3f, cx + r, icon.y0 + r, 18, 18, 18);
            Strokes(c, v, {}, r * 0.14f, cx - r, icon.y0 - r * 0.3f, cx + r, icon.y0 + r, 246, 246, 242);
            return;
        }
        case Sym::LUp: case Sym::RUp:
        {
            float r = bw / 2, y = icon.y1 - r;
            Stick(c, icon.sym == Sym::LUp ? 'L' : 'R', cx, y, r);
            Arrow(c, cx, icon.y0 + r * 0.12f, 0, -1, r * 0.5f, r * 0.46f, r * 0.09f);
            return;
        }
        case Sym::LDown:
        {
            float r = bw * 0.46f, y = icon.y0 + r;
            Stick(c, 'L', cx, y, r);
            arrow(cx, y, r, 0, 1);
            return;
        }
        case Sym::LAround:
        {
            float r = bw * 0.35f, y = icon.y1 - r;
            Stick(c, 'L', cx, y, r);
            arrow(cx, y, r, 0, -1);
            arrow(cx, y, r, -1, 0);
            arrow(cx, y, r, 1, 0);
            return;
        }
        case Sym::Plus:
        {
            std::vector<Seg> v = { { icon.x0 + 1, cy, icon.x1 - 1, cy }, { cx, icon.y0 + 1, cx, icon.y1 - 1 } };
            Strokes(c, v, {}, 3.4f, icon.x0 - 1, icon.y0 - 1, icon.x1 + 1, icon.y1 + 1, 18, 18, 18, 0.8f);
            Strokes(c, v, {}, 1.7f, icon.x0 - 1, icon.y0 - 1, icon.x1 + 1, icon.y1 + 1, 246, 246, 242);
            return;
        }
        default:   // the D-pad
        {
            const Sym s = icon.sym;
            const bool up = s == Sym::DAll || s == Sym::DUpDown || s == Sym::DUp || s == Sym::DUpLeftRight;
            const bool down = s == Sym::DAll || s == Sym::DUpDown || s == Sym::DDown;
            const bool left = s == Sym::DAll || s == Sym::DLeftRight || s == Sym::DLeft || s == Sym::DUpLeftRight;
            const bool right = s == Sym::DAll || s == Sym::DLeftRight || s == Sym::DRight || s == Sym::DUpLeftRight;
            // The side of the box without an arrow is the disc's own edge.
            float r = left && right ? bw * 0.373f : std::min(bw, bh) * 0.467f;
            float x = left == right ? cx : left ? icon.x1 - r * 1.07f : icon.x0 + r * 1.07f;
            float y = up == down ? cy : up ? icon.y1 - r * 1.07f : icon.y0 + r * 1.07f;
            DPad(c, x, y, r);
            if (up) arrow(x, y, r, 0, -1);
            if (down) arrow(x, y, r, 0, 1);
            if (left) arrow(x, y, r, -1, 0);
            if (right) arrow(x, y, r, 1, 0);
            return;
        }
        }
        const bool tall = bh > bw, isLeft = plate[0] == 'L';
        const float round = tall ? bw * 0.24f : bh * 0.46f, square = tall ? round : bh * 0.06f;
        Plate(c, icon.x0, icon.y0, icon.x1, icon.y1, isLeft ? round : square, isLeft ? square : round);
        Serif(c, plate, icon.x0, icon.y0, icon.x1, icon.y1, tall);
    }

    // A key: the same metal, with what is printed on it.
    inline void Key(Canvas& c, const Label& label, float cx, float cy, float w, float h)
    {
        float x0 = cx - w / 2, y0 = cy - h / 2, x1 = cx + w / 2, y1 = cy + h / 2, width = 1;
        Plate(c, x0, y0, x1, y1, h * 0.2f, h * 0.2f);
        std::vector<Seg> segs;
        std::vector<prompt_art::Box> fills;
        bool mouse = label.kind == Label::Kind::Mouse;
        prompt_art::LabelStrokes(label, cx, cy, w * (mouse ? 1 : 0.94f), h * (mouse ? 0.94f : 0.96f), segs, fills, width);
        width = std::max(width * (mouse ? 0.8f : 1), h * 0.055f);
        Strokes(c, segs, fills, width, x0, y0, x1, y1, 18, 18, 18);
    }

    inline float KeyWidth(const Label& label, float h)
    {
        size_t n = label.text.size();
        if (label.kind == Label::Kind::Mouse || n <= 1)
            return h;
        return h * (n == 2 ? 1.25f : n == 3 ? 1.6f : 1.95f);
    }

    // One icon in a style.
    inline void Draw(Canvas& c, const Icon& icon, Style style, const Keys& keys, bool clear, float widest)
    {
        const float cx = (icon.x0 + icon.x1) / 2, cy = (icon.y0 + icon.y1) / 2;
        const float bw = icon.x1 - icon.x0, bh = icon.y1 - icon.y0;
        const bool face = icon.sym <= Sym::Y;
        if (style != Style::Keyboard)
            return Pad(c, icon, style == Style::PlayStation);
        // Keyboard and mouse.
        std::vector<const char*> ids;
        switch (icon.sym)
        {
        case Sym::A: ids = { "A" }; break;
        case Sym::B: ids = { "B" }; break;
        case Sym::X: ids = { "X" }; break;
        case Sym::Y: ids = { "Y" }; break;
        case Sym::LB: ids = { "LB" }; break;
        case Sym::RB: ids = { "RB" }; break;
        case Sym::LT: ids = { "LT" }; break;
        case Sym::RT: ids = { "RT" }; break;
        case Sym::Back: ids = { "BACK" }; break;
        case Sym::Start: ids = { "START" }; break;
        case Sym::LPress: ids = { "LTHUMB" }; break;
        case Sym::RPress: ids = { "RTHUMB" }; break;
        case Sym::LUp: ids = { "MOVE_UP" }; break;
        case Sym::LDown: ids = { "MOVE_DOWN" }; break;
        case Sym::RUp: case Sym::RStick: ids = { "LOOK" }; break;
        case Sym::LStick: case Sym::LAround: ids = { "MOVE_UP", "MOVE_LEFT", "MOVE_DOWN", "MOVE_RIGHT" }; break;
        case Sym::DAll: ids = { "DPAD_UP", "DPAD_LEFT", "DPAD_DOWN", "DPAD_RIGHT" }; break;
        case Sym::DLeftRight: ids = { "DPAD_LEFT", "DPAD_RIGHT" }; break;
        case Sym::DUpDown: ids = { "DPAD_UP", "DPAD_DOWN" }; break;
        case Sym::DDown: ids = { "DPAD_DOWN" }; break;
        case Sym::DUp: ids = { "DPAD_UP" }; break;
        case Sym::DLeft: ids = { "DPAD_LEFT" }; break;
        case Sym::DRight: ids = { "DPAD_RIGHT" }; break;
        case Sym::DUpLeftRight: ids = { "DPAD_UP", "DPAD_LEFT", "DPAD_RIGHT" }; break;
        case Sym::DNone: case Sym::Plus: return Pad(c, icon, false);
        }
        std::vector<Label> labels(ids.size());
        for (size_t i = 0; i < ids.size(); i++)
            if (!keys(ids[i], labels[i]))
                return Pad(c, icon, false);   // no key does it: the controller's button
        if (labels.size() >= 3)   // as the keys sit: one above the others
        {
            float k = std::min(bw / 2.5f, bh / 2.02f), step = k * 1.06f;
            Key(c, labels[0], cx, cy - step / 2, k, k);
            Key(c, labels[1], cx - step, cy + step / 2, k, k);
            if (labels.size() == 4)
                Key(c, labels[2], cx, cy + step / 2, k, k);
            Key(c, labels.back(), cx + step, cy + step / 2, k, k);
            return;
        }
        if (labels.size() == 2)
        {
            float k = std::max(bw, bh) * 0.56f, w0 = KeyWidth(labels[0], k), w1 = KeyWidth(labels[1], k), gap = k * 0.1f;
            float x = cx - (w0 + w1 + gap) / 2;
            Key(c, labels[0], x + w0 / 2, cy, w0, k);
            Key(c, labels[1], x + w0 + gap + w1 / 2, cy, w1, k);
            return;
        }
        const bool half = bw < 23 && bh < 27;   // half of the sheet's LB RB / LT RT pairs: no room beside it
        float k = half ? 15 : std::clamp(std::min(std::max(bw, bh), std::min(bw, bh) * 1.5f) * 0.92f, 15.f, clear ? 23.f : 46.f);
        float w = KeyWidth(labels[0], k);
        if (half && w > 22)
        {
            k *= 22 / w;
            w = 22;
        }
        if (face)
            k = std::max(k, bh * (clear ? 0.96f : 1.02f)), w = KeyWidth(labels[0], k);
        if (face && clear)   // the menus' words start right beside it
            w = std::min(w, 37.f);
        if (widest > 0 && w > widest)
        {
            k = std::max(k * widest / w, face ? bh * 0.8f : 0.f);
            w = widest;
        }
        Key(c, labels[0], cx, cy, w, k);
    }

    // The whole texture, RGBA, `scale` times its size.
    inline Canvas Redraw(const Sheet& sheet, const std::vector<Rgba>& src, int scale, Style style, const Keys& keys)
    {
        Canvas c = Enlarge(src, int(sheet.w), int(sheet.h), scale);
        const bool clear = sheet.w == 128;
        for (auto& icon : sheet.icons)   // all of them first: the new ones' shadows reach further
        {
            // On a tutorial page a new face button or key covers the old one.
            if (icon.sym <= Sym::Y && !clear && sheet.widest == 0)
                continue;
            Icon old = icon;
            if (icon.sym == Sym::Start || icon.sym == Sym::Back)   // their words are wider
                old.x0 -= 5, old.x1 += 5;
            Erase(c, old, std::max(1.5f, std::min(icon.x1 - icon.x0, icon.y1 - icon.y0) * 0.12f), clear, sheet.widest > 0);
        }
        for (auto& icon : sheet.icons)
            Draw(c, icon, style, keys, clear, sheet.widest);
        return c;
    }
}
