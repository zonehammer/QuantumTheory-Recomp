// Quantum Theory's button icons, redrawn for a PlayStation controller or for the
// keyboard and mouse. Plain functions with no runtime dependencies (prompts.cpp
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

    enum class Style { PlayStation, Keyboard };

    enum class Sym { A, B, X, Y, LB, RB, LT, RT, Back, Start, LPress, RPress, LUp, RUp, LStick, RStick,
                     LDown, LAround, DAll, DLeftRight, DUpDown, DDown, DUp, DLeft, DRight };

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
                { Sym::DRight, 20, 228, 47, 252 },
                { Sym::Start, 14, 258, 47, 287 }, { Sym::Back, 81, 258, 111, 287 },
                { Sym::LPress, 21, 289, 44, 318 }, { Sym::RPress, 80, 289, 103, 318 },
                { Sym::LUp, 21, 320, 44, 350 }, { Sym::RUp, 85, 320, 108, 350 },
                { Sym::LB, 2, 394, 24, 408 }, { Sym::RB, 26, 394, 48, 408 },
                { Sym::LT, 73, 387, 85, 413 }, { Sym::RT, 96, 387, 108, 413 },
                { Sym::LStick, 21, 420, 44, 443 }, { Sym::RStick, 85, 420, 108, 443 } } },
            { "Controls screen", 0x108F57E34DDFCC65ull, 20, 1024, 512, 2,
              { disc(Sym::A, 24.1f, 24.8f, 13), disc(Sym::Y, 24.8f, 90.7f, 13), disc(Sym::X, 23.9f, 155.8f, 13),
                disc(Sym::B, 23.7f, 221.8f, 13), { Sym::RB, 15, 282, 45, 297 }, { Sym::RT, 23, 347, 36.5f, 376 },
                { Sym::LB, 14.3f, 414, 44.3f, 429 }, { Sym::LT, 312, 15, 326, 44 },
                { Sym::LB, 306, 455, 336, 470 }, { Sym::LT, 358.3f, 449, 372, 478 },
                { Sym::DDown, 307, 139, 340, 176 }, disc(Sym::LStick, 318, 223.7f, 13.3f),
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
    // box to what is right of it. `clear`: to nothing, in the button sheet.
    inline void Erase(Canvas& c, const Icon& icon, float margin, bool clear)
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

    // Two letters in the game's own serif style ("L1"), side by side or one above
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
            if (text[i] == '1') serif(0.34f, 1, 0.24f);
            if (text[i] == '2') thin.push_back({ ox + 0.66f * th, oy + th, ox + 0.66f * th, oy + 0.8f * th });
        }
        (void)bw;
        Strokes(c, thick, {}, th * 0.19f, x0, y0, x1, y1, 16, 16, 16);
        Strokes(c, thin, {}, th * 0.1f, x0, y0, x1, y1, 16, 16, 16);
    }

    // A dark glass button with a coloured PlayStation symbol.
    inline void Face(Canvas& c, Sym sym, float cx, float cy, float r)
    {
        using prompt_art::Symbol;
        const Symbol s = sym == Sym::A ? Symbol::Cross : sym == Sym::B ? Symbol::Circle
                       : sym == Sym::X ? Symbol::Square : Symbol::Triangle;
        static const float kColour[4][3] = { { 118, 168, 240 }, { 240, 84, 92 }, { 236, 134, 200 }, { 72, 212, 170 } };
        const float* col = kColour[s == Symbol::Cross ? 0 : s == Symbol::Circle ? 1 : s == Symbol::Square ? 2 : 3];
        float width, ring;
        std::vector<Seg> segs = prompt_art::SymbolStrokes(s, cx, cy, r * 1.06f, width, ring);
        width *= 0.92f;
        Each(c, cx - r * 1.3f, cy - r * 1.3f, cx + r * 1.4f, cy + r * 1.4f, [&](int x, int y, float px, float py) {
            float dx = px - cx, dy = py - cy, d = std::sqrt(dx * dx + dy * dy);
            float sd = std::sqrt((dx - r * 0.09f) * (dx - r * 0.09f) + (dy - r * 0.09f) * (dy - r * 0.09f));
            c.Over(x, y, 0, 0, 0, 0.6f * std::clamp(1 - (sd - r) / (r * 0.2f), 0.f, 1.f));
            // The metal rim: light towards the top left and the bottom right.
            float light = (dx + dy) / (r * 1.414f);
            float rim = 96 + 120 * light * light + 14 * (Grain(px * 6 / r, py * 6 / r) - 0.5f);
            c.Over(x, y, rim, rim, rim, Cover(c, d - r));
            float in = r * 0.88f, t = std::clamp(d / in, 0.f, 1.f), low = std::clamp((dy + dx * 0.5f) / in * 0.5f + 0.5f, 0.f, 1.f);
            float v = 26 + 40 * low * t + 9 * (Grain(px * 5 / r, py * 5 / r) - 0.5f);
            c.Over(x, y, v, v, v * 1.06f, Cover(c, d - in));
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
        draw(width * 1.35f, r * 0.05f, r * 0.05f, 0, 0, 0, 0.75f);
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

    // One icon in a style; false leaves the game's own (which must still be there).
    inline bool Draw(Canvas& c, const Icon& icon, Style style, const Keys& keys, bool clear, float widest)
    {
        const float cx = (icon.x0 + icon.x1) / 2, cy = (icon.y0 + icon.y1) / 2;
        const float bw = icon.x1 - icon.x0, bh = icon.y1 - icon.y0;
        const float margin = std::max(1.5f, std::min(bw, bh) * 0.12f);
        const bool face = icon.sym <= Sym::Y;
        if (style == Style::PlayStation)
        {
            if (face)
            {
                Face(c, icon.sym, cx, cy, bw / 2 + 0.4f);   // covers the old one
                return true;
            }
            const char* text = icon.sym == Sym::LB ? "L1" : icon.sym == Sym::RB ? "R1" : icon.sym == Sym::LT ? "L2"
                             : icon.sym == Sym::RT ? "R2" : nullptr;
            if (text)
            {
                Erase(c, icon, margin, clear);
                bool tall = bh > bw, left = text[0] == 'L';
                float round = tall ? bw * 0.24f : bh * 0.46f, square = tall ? round : bh * 0.06f;
                Plate(c, icon.x0, icon.y0, icon.x1, icon.y1, left ? round : square, left ? square : round);
                Serif(c, text, icon.x0, icon.y0, icon.x1, icon.y1, tall);
                return true;
            }
            if (icon.sym == Sym::Back)   // SELECT over the same button
            {
                Icon word = icon;
                word.x0 -= 8; word.x1 += 8;
                word.y1 = icon.y0 + 9.6f;
                Erase(c, word, 0.8f, clear);
                std::vector<Seg> segs;
                Label label;
                label.text = "SELECT";
                float th = 7.4f, adv = th * 0.88f, ox = cx - (adv * 6 - th * 0.26f) / 2 - 0.4f, oy = icon.y0 + 1.4f;
                for (int i = 0; i < 6; i++)
                    prompt_art::Glyph(label.text[i], ox + i * adv, oy, th, th, segs);
                Strokes(c, segs, {}, 3.4f, word.x0 - 2, icon.y0 - 2, word.x1 + 2, word.y1 + 3, 20, 20, 20);
                Strokes(c, segs, {}, 1.3f, word.x0 - 2, icon.y0 - 2, word.x1 + 2, word.y1 + 3, 214, 214, 214);
                return true;
            }
            return false;   // the sticks, the D-pad and Start are the same there
        }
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
        }
        std::vector<Label> labels(ids.size());
        for (size_t i = 0; i < ids.size(); i++)
            if (!keys(ids[i], labels[i]))
                return false;
        if (clear || !face)   // (on a page the key covers the old button)
            Erase(c, icon, margin, clear);
        if (labels.size() == 4)   // as the keys sit: one above three
        {
            float k = std::min(bw / 2.5f, bh / 2.02f), step = k * 1.06f;
            Key(c, labels[0], cx, cy - step / 2, k, k);
            Key(c, labels[1], cx - step, cy + step / 2, k, k);
            Key(c, labels[2], cx, cy + step / 2, k, k);
            Key(c, labels[3], cx + step, cy + step / 2, k, k);
            return true;
        }
        if (labels.size() == 2)
        {
            float k = std::max(bw, bh) * 0.56f, w0 = KeyWidth(labels[0], k), w1 = KeyWidth(labels[1], k), gap = k * 0.1f;
            float x = cx - (w0 + w1 + gap) / 2;
            Key(c, labels[0], x + w0 / 2, cy, w0, k);
            Key(c, labels[1], x + w0 + gap + w1 / 2, cy, w1, k);
            return true;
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
        if (widest > 0 && w > widest)
        {
            k = std::max(k * widest / w, face ? bh * 0.8f : 0.f);
            w = widest;
        }
        Key(c, labels[0], cx, cy, w, k);
        return true;
    }

    // The whole texture, RGBA, `scale` times its size.
    inline Canvas Redraw(const Sheet& sheet, const std::vector<Rgba>& src, int scale, Style style, const Keys& keys, int& drawn)
    {
        Canvas c = Enlarge(src, int(sheet.w), int(sheet.h), scale);
        drawn = 0;
        for (auto& icon : sheet.icons)
            drawn += Draw(c, icon, style, keys, sheet.w == 128, sheet.widest);
        return c;
    }
}
