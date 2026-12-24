// The picture in the middle of Quantum Theory's Controls screen (padconfig_parts.gsr, 512x512
// DXT5), drawn for an Xbox controller, a PlayStation controller or the keyboard and mouse.
//
// The texture holds the controller and the lines from its buttons to the words around it. The
// words are separate, so each line keeps its outer end exactly where the game has it; where it
// goes from there is ours. Plain functions with no runtime dependencies, as qt_prompt_icons.h.
#pragma once
#include "qt_prompt_icons.h"

namespace qt::qt_icons
{
    inline constexpr uint64_t kPadPictureHash = 0xB321F7D946EEF4EFull;
    inline constexpr uint32_t kPadPictureSize = 512;

    struct Pt { float x, y; };

    // A closed outline of straight lines and curves, in the texture's pixels.
    struct Outline
    {
        std::vector<Pt> p;
        Outline(float x, float y) : p{ { x, y } } {}
        Outline& L(float x, float y) { p.push_back({ x, y }); return *this; }
        Outline& C(float x1, float y1, float x2, float y2, float x, float y)
        {
            const Pt a = p.back();
            for (int i = 1; i <= 14; i++)
            {
                float t = i / 14.f, u = 1 - t;
                float k0 = u * u * u, k1 = 3 * u * u * t, k2 = 3 * u * t * t, k3 = t * t * t;
                p.push_back({ k0 * a.x + k1 * x1 + k2 * x2 + k3 * x, k0 * a.y + k1 * y1 + k2 * y2 + k3 * y });
            }
            return *this;
        }
        // The left half given from top to bottom: adds the right half.
        Outline& Mirror(float axis)
        {
            for (size_t n = p.size(); n-- > 0;)
                p.push_back({ 2 * axis - p[n].x, p[n].y });
            return *this;
        }
        Outline Flipped(float axis) const
        {
            Outline o = *this;
            for (auto& q : o.p)
                q.x = 2 * axis - q.x;
            return o;
        }
    };

    // Coverage 0..1 of part of the canvas, so that lines that meet or cross don't show.
    struct Mask
    {
        int x0, y0, w, h;
        std::vector<float> a;
        Mask(const Canvas& c, float l, float t, float r, float b)
        {
            x0 = std::max(0, int(l * c.s)), y0 = std::max(0, int(t * c.s));
            w = std::max(0, std::min(c.w, int(r * c.s) + 1) - x0);
            h = std::max(0, std::min(c.h, int(b * c.s) + 1) - y0);
            a.assign(size_t(w) * h, 0.f);
        }
        static Mask Around(const Canvas& c, const std::vector<Pt>& p, float margin)
        {
            float l = 1e9f, t = 1e9f, r = -1e9f, b = -1e9f;
            for (auto& q : p)
                l = std::min(l, q.x), t = std::min(t, q.y), r = std::max(r, q.x), b = std::max(b, q.y);
            return Mask(c, l - margin, t - margin, r + margin, b + margin);
        }

        void Fill(const Canvas& c, const std::vector<Pt>& p)
        {
            constexpr int kRows = 4;
            std::vector<float> xs;
            for (int y = 0; y < h; y++)
                for (int k = 0; k < kRows; k++)
                {
                    const float py = (y0 + y + (k + 0.5f) / kRows) / c.s;
                    xs.clear();
                    for (size_t i = 0; i < p.size(); i++)
                    {
                        const Pt &m = p[i], &n = p[(i + 1) % p.size()];
                        if ((m.y <= py) != (n.y <= py))
                            xs.push_back((m.x + (n.x - m.x) * (py - m.y) / (n.y - m.y)) * c.s - x0);
                    }
                    std::sort(xs.begin(), xs.end());
                    for (size_t i = 0; i + 1 < xs.size(); i += 2)
                    {
                        const float l = std::clamp(xs[i], 0.f, float(w)), r = std::clamp(xs[i + 1], 0.f, float(w));
                        for (int x = int(l); x < w && x < r; x++)
                            a[size_t(y) * w + x] += std::max(0.f, std::min(r, x + 1.f) - std::max(l, float(x))) / kRows;
                    }
                }
        }

        void Line(const Canvas& c, const Seg& s, float width)
        {
            const float m = width / 2 + 1 / c.s;
            const int l = std::max(0, int((std::min(s.x0, s.x1) - m) * c.s) - x0), t = std::max(0, int((std::min(s.y0, s.y1) - m) * c.s) - y0);
            const int r = std::min(w, int((std::max(s.x0, s.x1) + m) * c.s) + 1 - x0), b = std::min(h, int((std::max(s.y0, s.y1) + m) * c.s) + 1 - y0);
            for (int y = t; y < b; y++)
                for (int x = l; x < r; x++)
                {
                    float& v = a[size_t(y) * w + x];
                    v = std::max(v, Cover(c, prompt_art::SegDist((x0 + x + 0.5f) / c.s, (y0 + y + 0.5f) / c.s, s) - width / 2));
                }
        }
        void Around(const Canvas& c, const std::vector<Pt>& p, float width, bool closed)
        {
            for (size_t i = 0; i + (closed ? 0 : 1) < p.size(); i++)
                Line(c, { p[i].x, p[i].y, p[(i + 1) % p.size()].x, p[(i + 1) % p.size()].y }, width);
        }

        // Softer: `radius` canvas pixels each way, twice.
        void Blur(int radius)
        {
            std::vector<float> line;
            auto pass = [&](size_t start, size_t step, int n) {
                line.resize(n);
                float sum = 0;
                for (int i = 0; i < n; i++)
                    line[i] = a[start + i * step];
                for (int i = 0; i < std::min(radius, n); i++)
                    sum += line[i];
                for (int i = 0; i < n; i++)
                {
                    if (i + radius < n) sum += line[i + radius];
                    if (i - radius - 1 >= 0) sum -= line[i - radius - 1];
                    a[start + i * step] = std::max(0.f, sum / (2 * radius + 1));
                }
            };
            for (int k = 0; k < 2; k++)
            {
                for (int y = 0; y < h; y++) pass(size_t(y) * w, 1, w);
                for (int x = 0; x < w; x++) pass(x, w, h);
            }
        }

        void Paint(Canvas& c, float top, float bottom, float alpha = 1) const
        {
            for (int y = 0; y < h; y++)
            {
                const float v = top + (bottom - top) * y / std::max(1, h - 1);
                for (int x = 0; x < w; x++)
                    if (float k = std::min(1.f, a[size_t(y) * w + x]); k > 0)
                        c.Over(x0 + x, y0 + y, v, v, v, k * alpha);
            }
        }
    };

    // A shape in the picture's own style: shaded from top to bottom, with a black outline.
    inline void Shape(Canvas& c, const Outline& o, float top, float bottom, float line = 1.3f, float ink = 18)
    {
        Mask fill = Mask::Around(c, o.p, 2);
        fill.Fill(c, o.p);
        fill.Paint(c, top, bottom);
        Mask edge = Mask::Around(c, o.p, 2);
        edge.Around(c, o.p, line, true);
        edge.Paint(c, ink, ink);
    }
    inline void Shadow(Canvas& c, const Outline& o)
    {
        Mask m = Mask::Around(c, o.p, 14);
        m.Fill(c, o.p);
        m.Blur(int(4 * c.s));
        m.Paint(c, 0, 0, 0.6f);
    }
    inline void Curve(Canvas& c, const Outline& o, float width, float ink, float alpha = 1)
    {
        Mask m = Mask::Around(c, o.p, 2);
        m.Around(c, o.p, width, false);
        m.Paint(c, ink, ink, alpha);
    }
    inline Outline Ellipse(float cx, float cy, float rx, float ry)
    {
        const float k = 0.5523f;
        Outline o(cx - rx, cy);
        o.C(cx - rx, cy - ry * k, cx - rx * k, cy - ry, cx, cy - ry).C(cx + rx * k, cy - ry, cx + rx, cy - ry * k, cx + rx, cy);
        o.C(cx + rx, cy + ry * k, cx + rx * k, cy + ry, cx, cy + ry).C(cx - rx * k, cy + ry, cx - rx, cy + ry * k, cx - rx, cy);
        return o;
    }
    inline Outline Round(float x0, float y0, float x1, float y1, float r)
    {
        const float q = r * 0.4477f;
        Outline o(x0 + r, y0);
        o.L(x1 - r, y0).C(x1 - q, y0, x1, y0 + q, x1, y0 + r).L(x1, y1 - r).C(x1, y1 - q, x1 - q, y1, x1 - r, y1);
        o.L(x0 + r, y1).C(x0 + q, y1, x0, y1 - q, x0, y1 - r).L(x0, y0 + r).C(x0, y0 + q, x0 + q, y0, x0 + r, y0);
        return o;
    }
    inline void Words(Canvas& c, const char* text, float cx, float cy, float height, float width)
    {
        const float adv = height * 0.86f, n = float(std::strlen(text)), ox = cx - (adv * n - height * 0.24f) / 2;
        std::vector<Seg> segs;
        for (int i = 0; text[i]; i++)
            prompt_art::Glyph(text[i], ox + i * adv, cy - height / 2, height, height, segs);
        Strokes(c, segs, {}, width, ox - 2, cy - height, ox + adv * n + 2, cy + height, 40, 40, 40);
    }

    // A line from the words (its first point) to a button (its last).
    using Lines = std::vector<std::vector<Pt>>;
    inline void Callouts(Canvas& c, const Lines& lines, const std::vector<Pt>& dots)
    {
        const float all = float(kPadPictureSize);
        auto draw = [&](float width, float ring, float shift, float top, float alpha, int blur) {
            Mask m(c, 0, 0, all, all);
            for (auto line : lines)
            {
                for (auto& q : line)
                    q.x += shift, q.y += shift;
                m.Around(c, line, width, false);
            }
            for (auto& d : dots)
                m.Line(c, { d.x + shift, d.y + shift, d.x + shift, d.y + shift }, ring);
            if (blur)
                m.Blur(blur);
            m.Paint(c, top, top, alpha);
        };
        draw(3.4f, 9.4f, 0.8f, 0, 0.55f, int(c.s * 0.5f));
        draw(3.3f, 9.2f, 0, 30, 1, 0);
        draw(1.8f, 7.4f, 0, 226, 1, 0);
        for (auto& d : dots)
            Shape(c, Ellipse(d.x, d.y, 1.9f, 1.9f), 96, 60, 0.6f, 50);
    }

    // The game's own thumbstick, from above and in front.
    inline void PadStick(Canvas& c, float cx, float cy, float r)
    {
        Shape(c, Ellipse(cx, cy - r * 0.18f, r, r * 0.98f), 52, 40);
        Shape(c, Ellipse(cx, cy + r * 0.05f, r, r * 0.96f), 126, 88);
        Shape(c, Ellipse(cx, cy + r * 0.07f, r * 0.74f, r * 0.7f), 84, 116, 0.8f, 52);
    }

    inline constexpr float kPadAxis = 233.5f;

    // The lines at the bottom, for sticks at (x, y) and mirrored.
    inline void StickLines(Lines& lines, std::vector<Pt>& dots, Pt l, Pt r)
    {
        lines.push_back({ { 213, 477 }, { 222, 477 }, { 222, 350 }, { l.x, 350 }, l });
        lines.push_back({ { 186, 381 }, { 186, 350 } });
        lines.push_back({ { 251, 477 }, { 242, 477 }, { 242, 350 }, { r.x, 350 }, r });
        lines.push_back({ { 281, 381 }, { 281, 350 } });
        dots.push_back(l);
        dots.push_back(r);
    }

    inline void Shoulders(Canvas& c, const char* const names[4], float triggerTop)
    {
        // Behind the body: a trigger and the button below it, on each side.
        Outline trigger(117, 176);
        trigger.C(118, 160, 120, triggerTop + 2, 129, triggerTop).L(141, triggerTop).C(149, triggerTop + 1, 151, 160, 152, 176);
        Outline bumper(90, 200);
        bumper.C(92, 184, 100, 170, 118, 169).L(146, 169).C(154, 169, 158, 176, 158, 190).L(158, 204);
        for (int side = 0; side < 2; side++)
        {
            const float at = side ? 2 * kPadAxis - 134.5f : 134.5f, low = side ? 2 * kPadAxis - 140 : 140;
            Shape(c, side ? trigger.Flipped(kPadAxis) : trigger, 250, 206);
            Words(c, names[side], at, 163, 6.4f, 1.1f);
            Shape(c, side ? bumper.Flipped(kPadAxis) : bumper, 252, 222);
            Words(c, names[2 + side], low, 177.5f, 6.4f, 1.1f);
        }
    }

    inline void XboxPicture(Canvas& c)
    {
        Outline body(kPadAxis, 185);
        body.L(178, 185).C(166, 185, 160, 183, 150, 183).C(128, 182, 98, 183, 89, 202).C(75, 232, 67, 272, 68, 303);
        body.C(69, 332, 91, 345, 110, 343).C(142, 340, 156, 316, 194, 315).L(kPadAxis, 315).Mirror(kPadAxis);
        Shadow(c, body);
        Shape(c, Round(195, 163, 272, 196, 8), 252, 226);
        Shape(c, Round(212, 166.5f, 255, 172.5f, 3), 236, 250, 0.9f);
        static const char* const names[4] = { "LT", "RT", "LB", "RB" };
        Shoulders(c, names, 143);
        Shape(c, body, 255, 226);
        Outline seam(98, 206);
        seam.C(126, 198, 144, 199, 158, 203).C(174, 208, 190, 213, 204, 213).L(kPadAxis, 213).Mirror(kPadAxis);
        Curve(c, seam, 0.9f, 110, 0.8f);
        // The big button in the middle.
        Shape(c, Ellipse(kPadAxis, 245, 20.5f, 20.5f), 206, 176);
        Shape(c, Ellipse(kPadAxis, 245, 16.5f, 16.5f), 232, 170, 0.8f, 90);
        {
            const float r = 9.2f;
            Mask m(c, kPadAxis - 14, 231, kPadAxis + 14, 259);
            m.Line(c, { kPadAxis - r, 245 - r, kPadAxis + r, 245 + r }, 4.2f);
            m.Line(c, { kPadAxis + r, 245 - r, kPadAxis - r, 245 + r }, 4.2f);
            for (int y = 0; y < m.h; y++)
                for (int x = 0; x < m.w; x++)
                    c.Over(m.x0 + x, m.y0 + y, 96, 158, 44, m.a[size_t(y) * m.w + x]);
        }
        Shape(c, Ellipse(191.5f, 246, 9.5f, 7), 240, 214, 1.1f);
        Shape(c, Ellipse(275.5f, 246, 9.5f, 7), 240, 214, 1.1f);
        Arrow(c, 187.3f, 246, -1, 0, 6, 3.4f, 0.8f);
        Arrow(c, 279.7f, 246, 1, 0, 6, 3.4f, 0.8f);
        Shape(c, Ellipse(132, 244, 32, 27.5f), 236, 252);
        PadStick(c, 132, 252, 23);
        Shape(c, Ellipse(181, 291, 36, 29), 236, 252);
        DPad(c, 181, 294, 26);
        Shape(c, Ellipse(281, 292, 32, 27), 236, 252);
        PadStick(c, 281, 300, 23);
        Face(c, Sym::X, 310, 244, 13, true);
        Face(c, Sym::Y, 338, 220, 13, true);
        Face(c, Sym::B, 366, 244, 13, true);
        Face(c, Sym::A, 338, 268, 13, true);
        Lines lines = {
            { { 325, 47 }, { 325, 152 } },
            { { 431, 47 }, { 431, 66 }, { 352, 66 }, { 352, 178 } },
            { { 413, 97 }, { 366, 97 }, { 366, 234 } },
            { { 413, 194 }, { 310, 194 }, { 310, 234 } },
            { { 413, 259 }, { 388, 259 }, { 388, 214 }, { 346, 214 } },
            { { 413, 318 }, { 338, 318 }, { 338, 278 } },
            { { 53, 119 }, { 134, 119 }, { 134, 152 } },
            { { 53, 178 }, { 115, 178 } },
            { { 53, 302 }, { 181, 302 } },
        };
        std::vector<Pt> dots;
        for (auto& l : lines)
            dots.push_back(l.back());
        StickLines(lines, dots, { 132, 258 }, { 281, 306 });
        Callouts(c, lines, dots);
    }

    inline void PlayStationPicture(Canvas& c)
    {
        Outline body(kPadAxis, 187);
        body.L(170, 187).C(164, 185, 156, 183, 148, 183).L(112, 183).C(96, 184, 86, 192, 81, 212);
        body.C(71, 248, 58, 300, 62, 332).C(65, 354, 90, 361, 104, 342).C(114, 328, 120, 316, 140, 315);
        body.L(kPadAxis, 315).Mirror(kPadAxis);
        Shadow(c, body);
        static const char* const names[4] = { "L2", "R2", "L1", "R1" };
        Shoulders(c, names, 145);
        Shape(c, body, 255, 226);
        // The dark middle, with the sticks in it.
        Outline middle(kPadAxis, 240);
        middle.L(182, 240).C(176, 252, 168, 258, 160, 264).C(148, 276, 148, 300, 158, 310).C(166, 320, 186, 322, 206, 320);
        middle.L(kPadAxis, 320).Mirror(kPadAxis);
        Shape(c, middle, 92, 52);
        Outline pad(kPadAxis, 190);
        pad.L(184, 190).C(179, 190, 177, 193, 178, 198).L(184, 243).C(185, 249, 188, 252, 194, 252).L(kPadAxis, 252).Mirror(kPadAxis);
        Shape(c, pad, 250, 232);
        Shape(c, Round(163, 198, 168, 212, 2.5f), 220, 196, 0.9f);
        Shape(c, Round(299, 198, 304, 212, 2.5f), 220, 196, 0.9f);
        Shape(c, Ellipse(kPadAxis, 268, 6, 6), 206, 150, 1);
        Shape(c, Round(kPadAxis - 9, 284, kPadAxis + 9, 288, 2), 40, 40, 0.7f);
        Shape(c, Ellipse(120, 234, 31, 31), 238, 250, 0.9f, 120);
        DPad(c, 120, 234, 26);
        Shape(c, Ellipse(347, 236, 42, 42), 238, 250, 0.9f, 120);
        Face(c, Sym::Y, 347, 209, 12.5f, false);
        Face(c, Sym::X, 320, 236, 12.5f, false);
        Face(c, Sym::B, 374, 236, 12.5f, false);
        Face(c, Sym::A, 347, 263, 12.5f, false);
        for (float x : { 186.f, 281.f })
        {
            Shape(c, Ellipse(x, 287, 26, 26), 40, 70);
            PadStick(c, x, 287, 21);
        }
        Lines lines = {
            { { 325, 47 }, { 325, 152 } },
            { { 431, 47 }, { 431, 66 }, { 352, 66 }, { 352, 178 } },
            { { 413, 97 }, { 374, 97 }, { 374, 227 } },
            { { 413, 194 }, { 320, 194 }, { 320, 227 } },
            { { 413, 259 }, { 394, 259 }, { 394, 205 }, { 355, 205 } },
            { { 413, 318 }, { 347, 318 }, { 347, 272 } },
            { { 53, 119 }, { 134, 119 }, { 134, 152 } },
            { { 53, 178 }, { 115, 178 } },
            { { 53, 302 }, { 120, 302 }, { 120, 236 } },
        };
        std::vector<Pt> dots;
        for (auto& l : lines)
            dots.push_back(l.back());
        StickLines(lines, dots, { 186, 292 }, { 281, 292 });
        Callouts(c, lines, dots);
    }

    // The keys as they are set now, each at the end of its line, and a mouse.
    inline void KeyboardPicture(Canvas& c, const Keys& keys)
    {
        const Outline board = Round(66, 142, 401, 342, 12);
        Shadow(c, board);
        Shape(c, board, 250, 214);
        Shape(c, Round(71, 147, 396, 337, 8), 226, 244, 0.8f, 130);
        // The mouse and its cable.
        Outline cable(281, 226);
        cable.C(281, 200, 236, 214, 236, 190).C(236, 176, 236, 160, 236, 148);
        Curve(c, cable, 3.2f, 40);
        Outline mouse(281, 222);
        mouse.C(262, 222, 254, 234, 253, 252).C(251, 276, 250, 322, 281, 324).Mirror(281);
        Shape(c, mouse, 126, 66);
        Curve(c, Outline(253, 256).C(266, 264, 296, 264, 309, 256), 1.1f, 18);
        Curve(c, Outline(281, 222).L(281, 261), 1.1f, 18);
        Shape(c, Round(277.5f, 231, 284.5f, 248, 3.5f), 200, 130, 1);

        Lines lines = {
            { { 325, 47 }, { 325, 118 }, { 296, 118 }, { 296, 160 } },
            { { 431, 47 }, { 431, 66 }, { 334, 66 }, { 334, 160 } },
            { { 413, 97 }, { 371, 97 }, { 371, 160 } },
            { { 413, 194 }, { 368, 194 } },
            { { 413, 259 }, { 368, 259 } },
            { { 413, 318 }, { 368, 318 } },
            { { 53, 119 }, { 134, 119 }, { 134, 160 } },
            { { 53, 178 }, { 95, 178 } },
            { { 53, 302 }, { 72, 302 } },
        };
        std::vector<Pt> dots;
        StickLines(lines, dots, { 186, 280 }, { 281, 300 });
        dots.erase(dots.begin());
        Callouts(c, lines, dots);

        // The keys over the lines' ends.
        auto one = [&](const char* id, float cx, float cy, float h, float widest) {
            Label label;
            if (!keys(id, label))
                label.text = "-";
            Key(c, label, cx, cy, std::min(KeyWidth(label, h), widest), h);
        };
        one("RT", 296, 163, 28, 35);
        one("RB", 334, 163, 28, 35);
        one("B", 371, 163, 28, 35);
        one("X", 368, 200, 28, 48);
        one("Y", 368, 259, 30, 48);
        one("A", 368, 312, 30, 48);
        one("LT", 134, 163, 28, 50);
        one("LB", 95, 178, 30, 32);
        auto four = [&](const char* up, const char* left, const char* down, const char* right, float cx, float cy, float k) {
            const float step = k * 1.08f;
            one(up, cx, cy - step / 2, k, k);
            one(left, cx - step, cy + step / 2, k, k);
            one(down, cx, cy + step / 2, k, k);
            one(right, cx + step, cy + step / 2, k, k);
        };
        four("MOVE_UP", "MOVE_LEFT", "MOVE_DOWN", "MOVE_RIGHT", 186, 262, 28);
        four("DPAD_UP", "DPAD_LEFT", "DPAD_DOWN", "DPAD_RIGHT", 106, 291, 20);
    }

    inline Canvas PadPicture(Style style, uint32_t scale, const Keys& keys)
    {
        Canvas c;
        c.w = c.h = int(kPadPictureSize * scale);
        c.s = float(scale);
        c.px.assign(size_t(c.w) * c.h * 4, 0);
        style == Style::Xbox ? XboxPicture(c) : style == Style::PlayStation ? PlayStationPicture(c) : KeyboardPicture(c, keys);
        return c;
    }
}
