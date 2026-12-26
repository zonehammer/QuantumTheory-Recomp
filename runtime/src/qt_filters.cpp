// Quantum Theory: the game's own colour filter and picture effects, as options (effect_* and game_look in qt.ini).
//
// The colour filter. Every level gives the game a look: contrast, brightness, saturation, a blend (0-20, soft light
// almost everywhere) and a colour. sub_82117668 lays it over the 3D picture each frame from the seven words at
// 0x8259407C, and leaves it out when they are all 0. The looks offered here are the ones the levels on the disc have
// (ldm*.bin), so any of them can be had anywhere. "Game over" drains the colour through the same words; that still works.
//
// The warm tone. After it, sub_82117BB8 corrects the levels of red, green and blue: a gamma of 1.41, 1.25 and 1.13 (from
// client.bin, scenegraph_common). The slider brings the three together at the same brightness.
//
// The effects. Each is one pass (or one start of a shake) with its strength in a variable; it is scaled for that call and
// put back, so whatever the levels and scenes ask for keeps its proportions.
#include "game.h"

#if GAME_QT
#include "log.h"
#include "options.h"

#include "ppc_context.h"

#include <algorithm>
#include <cstring>

extern "C" void __imp__sub_82117668(PPCContext& ctx, uint8_t* base);   // the colour filter
extern "C" void __imp__sub_82117BB8(PPCContext& ctx, uint8_t* base);   // the level correction
extern "C" void __imp__sub_82115540(PPCContext& ctx, uint8_t* base);   // glow
extern "C" void __imp__sub_82114C30(PPCContext& ctx, uint8_t* base);   // the star-shaped glare round lights
extern "C" void __imp__sub_821102C0(PPCContext& ctx, uint8_t* base);   // depth of field
extern "C" void __imp__sub_8210E1E0(PPCContext& ctx, uint8_t* base);   // motion blur of the camera
extern "C" void __imp__sub_822386E0(PPCContext& ctx, uint8_t* base);   // a camera shake starts

namespace
{
    namespace options = qt::options;

    constexpr uint32_t kLook = 0x8259407C;       // contrast, brightness, saturation, red, green, blue, blend
    constexpr uint32_t kLevels = 0x82594058;     // red, green, blue: shadow, gamma, highlight
    constexpr uint32_t kGlow = 1644, kGlare = 1656;   // in the glow's object
    constexpr uint32_t kDofStrength = 0x82593F48, kBlurStrength = 0x82593E24;
    constexpr uint32_t kShakeFirst = 36, kShakeLast = 104;   // how far it moves and turns, steady and random parts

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

    struct Look
    {
        float contrast, brightness, saturation, colour[3];
        uint32_t blend;
    };
    constexpr uint32_t kOverlay = 5, kSoftLight = 7;
    // From option 2 on (options.h kLookNames; 0 is the level's own and 1 none).
    constexpr Look kLooks[] = {
        { 0.18f, 0, -0.1f, { 0.30f, 0.37f, 0.38f }, kSoftLight },   // Cold stone: ldm1A01
        { 0.05f, 0, -0.1f, { 0.24f, 0.30f, 0.29f }, kSoftLight },   // Murky green: ldm2A01
        { 0.12f, 0, -0.1f, { 0.28f, 0.28f, 0.30f }, kSoftLight },   // Ash grey: ldm4A01
        { 0.05f, 0, -0.1f, { 0.40f, 0.37f, 0.35f }, kSoftLight },   // Warm dusk: ldm5C01
        { 0.05f, 0, -0.1f, { 0.30f, 0.25f, 0.10f }, kSoftLight },   // Old gold: ldm3C01
        { 0, 0.05f, -0.1f, { 0.10f, 0.09f, 0.03f }, kSoftLight },   // Dark amber: ldm2C05
        { 0.10f, 0, -0.2f, { 0.60f, 0.63f, 0.65f }, kOverlay },     // Pale light: ldm6A01
        { 0, 0, -1, { 0, 0, 0 }, 0 },                               // Old photograph: game over (brown with the warm tone, black and white without)
    };
    static_assert(std::size(kLooks) + 2 == options::kLookCount);
    constexpr float kLevelDrain = -0.2f;   // no level drains more colour than this; "game over" goes on to -1

    // The colour that changes nothing with each blend (sub_82117668's shaders), -1 where there is none.
    float Neutral(uint32_t blend)
    {
        switch (blend)
        {
        case 1: case 2: case 4: case 11: case 12: case 16: case 17: case 18: return 0;
        case 3: case 13: case 14: case 15: return 1;
        case 5: case 6: case 7: case 8: case 9: case 10: case 19: return 0.5f;
        default: return -1;
        }
    }

    // Scales a float for as long as this lives.
    class Scaled
    {
    public:
        Scaled(uint8_t* base, uint32_t address, float by) : base(base), m_address(address), m_own(PPC_LOAD_U32(address))
        {
            if (by != 1)
                StoreFloat(base, address, LoadFloat(base, address) * by);
        }
        ~Scaled() { PPC_STORE_U32(m_address, m_own); }

    private:
        uint8_t* base;
        uint32_t m_address, m_own;
    };

    float Strength(options::Effect effect) { return float(options::EffectValue(effect)) / 100; }

    // One line for each effect, the first time the game draws it.
    void Seen(options::Effect effect, float own)
    {
        static bool s_seen[options::kEffectCount] = {};
        if (s_seen[effect])
            return;
        s_seen[effect] = true;
        qt::Log("Effects: %s in use, the game's own strength %.3f, shown at %d%%", options::kEffects[effect].key, own,
                options::EffectValue(effect));
    }
}

PPC_FUNC(sub_82117668)
{
    const int pick = options::EffectValue(options::kGameLook);
    const float strength = pick == 1 ? 0 : Strength(options::kLookStrength);
    static int s_logged = -1;
    if (s_logged != pick)
    {
        s_logged = pick;
        qt::Log("Filters: game look %d (%s) at %.0f%%; the level's own is contrast %.2f, brightness %.2f, saturation %.2f, "
                "colour %.2f %.2f %.2f, blend %u", pick, options::kLookNames[pick], strength * 100, LoadFloat(base, kLook),
                LoadFloat(base, kLook + 4), LoadFloat(base, kLook + 8), LoadFloat(base, kLook + 12), LoadFloat(base, kLook + 16),
                LoadFloat(base, kLook + 20), PPC_LOAD_U32(kLook + 24));
    }
    if (pick == 0 && strength == 1)
    {
        __imp__sub_82117668(ctx, base);
        return;
    }

    uint32_t own[7];
    for (uint32_t i = 0; i < 7; i++)
        own[i] = PPC_LOAD_U32(kLook + i * 4);
    const float ownSaturation = LoadFloat(base, kLook + 8);
    Look look;
    if (pick >= 2)
        look = kLooks[pick - 2];
    else
        look = { LoadFloat(base, kLook), LoadFloat(base, kLook + 4), std::max(ownSaturation, kLevelDrain),
                 { LoadFloat(base, kLook + 12), LoadFloat(base, kLook + 16), LoadFloat(base, kLook + 20) }, own[6] };
    const float neutral = Neutral(look.blend);
    if (strength == 0)
        look.blend = 0;
    StoreFloat(base, kLook, look.contrast * strength);
    StoreFloat(base, kLook + 4, look.brightness * strength);
    // What the game drains beyond any level's look is "game over", and stays.
    const float drained = std::min(ownSaturation - kLevelDrain, 0.0f);
    StoreFloat(base, kLook + 8, std::max(look.saturation * strength + drained, -1.0f));
    for (uint32_t i = 0; i < 3; i++)
        StoreFloat(base, kLook + 12 + i * 4, neutral < 0 ? look.colour[i] : neutral + (look.colour[i] - neutral) * strength);
    PPC_STORE_U32(kLook + 24, look.blend);
    __imp__sub_82117668(ctx, base);
    for (uint32_t i = 0; i < 7; i++)
        PPC_STORE_U32(kLook + i * 4, own[i]);
}

PPC_FUNC(sub_82117BB8)
{
    const float strength = Strength(options::kWarmTone);
    const float gamma[3] = { LoadFloat(base, kLevels + 4), LoadFloat(base, kLevels + 16), LoadFloat(base, kLevels + 28) };
    Seen(options::kWarmTone, gamma[0]);
    if (strength == 1)
    {
        __imp__sub_82117BB8(ctx, base);
        return;
    }
    const float grey = gamma[0] * 0.299f + gamma[1] * 0.587f + gamma[2] * 0.114f;
    for (uint32_t i = 0; i < 3; i++)
        StoreFloat(base, kLevels + 4 + i * 12, grey + (gamma[i] - grey) * strength);
    __imp__sub_82117BB8(ctx, base);
    for (uint32_t i = 0; i < 3; i++)
        StoreFloat(base, kLevels + 4 + i * 12, gamma[i]);
}

PPC_FUNC(sub_82115540)
{
    const uint32_t strength = ctx.r3.u32 + kGlow;
    Seen(options::kBloom, LoadFloat(base, strength));
    Scaled scaled(base, strength, Strength(options::kBloom));
    __imp__sub_82115540(ctx, base);
}

PPC_FUNC(sub_82114C30)
{
    Scaled scaled(base, ctx.r3.u32 + kGlare, Strength(options::kBloom));
    __imp__sub_82114C30(ctx, base);
}

PPC_FUNC(sub_821102C0)
{
    Seen(options::kDepthOfField, LoadFloat(base, kDofStrength));
    Scaled scaled(base, kDofStrength, Strength(options::kDepthOfField));
    __imp__sub_821102C0(ctx, base);
}

PPC_FUNC(sub_8210E1E0)
{
    Seen(options::kMotionBlurStrength, LoadFloat(base, kBlurStrength));
    Scaled scaled(base, kBlurStrength, Strength(options::kMotionBlurStrength));
    __imp__sub_8210E1E0(ctx, base);
}

// (shake, id, where, kind): copies the kind's numbers into the shake, which then plays until it dies down.
PPC_FUNC(sub_822386E0)
{
    const uint32_t shake = ctx.r3.u32;
    __imp__sub_822386E0(ctx, base);
    Seen(options::kShakeStrength, LoadFloat(base, shake + kShakeFirst));
    const float strength = Strength(options::kShakeStrength);
    if (strength != 1)
        for (uint32_t at = kShakeFirst; at <= kShakeLast; at += 4)
            StoreFloat(base, shake + at, LoadFloat(base, shake + at) * strength);
}
#endif
