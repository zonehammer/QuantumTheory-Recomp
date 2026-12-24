// Quantum Theory's cheats (F1 > Cheats and the launcher): god mode, infinite ammo and one-hit
// kills. All off by default, and all work at once, in the middle of a fight too.
//
//   sub_821AEAC8(lives, r4 = part, r5 = damage)   the one place damage takes life off. `lives` is
//       +3672 in the character it belongs to: 36 bytes a part from [+4] to [+8]; +4 full, +8 how
//       much of the damage counts, +24 left, +32 the part (-2 the life itself, -3 not identified,
//       0 and up armour).
//   sub_821E8D30(weapon, r4 = shooter, ...)       fires one shot: 1 if it did. Weapon +2668 loaded,
//       +2664 spare, +2632 its settings.
//
// The player is [0x825A0FDC] and a character's team is +2540 (exp_get_actor_team).
//
// The game has invincibility of its own (character +3196, exp_set_invincible), which its scripts
// switch on and off for scenes. It is not used: it also drops the hit itself, which scenes can wait
// for. Here a hit still lands and staggers, it just takes no life. A death that isn't damage
// (falling out of the level) still kills.
#include "game.h"

#if GAME_QT
#include "log.h"
#include "options.h"

#include "ppc_context.h"

#include <atomic>
#include <cstring>

extern "C" void __imp__sub_821AEAC8(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_821E8D30(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kPlayer = 0x825A0FDC;
    constexpr uint32_t kLives = 3672, kTeam = 2540;
    constexpr uint32_t kPartSize = 36, kPartLeft = 24, kPartId = 32;
    constexpr uint32_t kSpare = 2664, kLoaded = 2668;
    constexpr int kLife = -2;
    constexpr uint32_t kPlenty = 1000000;   // more life than anything has

    float LifeLeft(uint8_t* base, uint32_t lives)
    {
        const uint32_t end = PPC_LOAD_U32(lives + 8);
        for (uint32_t at = PPC_LOAD_U32(lives + 4), n = 0; at != end && n < 32; at += kPartSize, n++)
            if (int(PPC_LOAD_U32(at + kPartId)) == kLife)
            {
                const uint32_t bits = PPC_LOAD_U32(at + kPartLeft);
                float v;
                std::memcpy(&v, &bits, sizeof(v));
                return v;
            }
        return -1;
    }

    // The first few times only, so the log shows that a cheat works without filling up.
    bool Say(std::atomic<int>& said) { return said.load(std::memory_order_relaxed) < 5 && said.fetch_add(1) < 5; }
}

PPC_FUNC(sub_821AEAC8)
{
    const uint32_t lives = ctx.r3.u32, character = lives - kLives, damage = ctx.r5.u32;
    const int part = ctx.r4.s32;
    const uint32_t player = PPC_LOAD_U32(kPlayer);
    const char* what = nullptr;
    if (player && character == player)
    {
        if (qt::options::GodMode())
        {
            static std::atomic<int> s_said{ 0 };
            if (Say(s_said))
                qt::Log("Cheats: god mode, %u damage to part %d turned away, life %.0f", damage, part, LifeLeft(base, lives));
            return;
        }
    }
    else if (player && qt::options::OneHitKills() && damage &&
             PPC_LOAD_U32(character + kTeam) != PPC_LOAD_U32(player + kTeam))
    {
        what = "one-hit kills";
        ctx.r5.u64 = kPlenty;
    }
    const float before = what ? LifeLeft(base, lives) : 0;
    __imp__sub_821AEAC8(ctx, base);
    static std::atomic<int> s_said{ 0 };
    if (what && Say(s_said))
        qt::Log("Cheats: %s, part %d of %08X, life %.0f -> %.0f", what, part, character, before, LifeLeft(base, lives));
}

PPC_FUNC(sub_821E8D30)
{
    const uint32_t weapon = ctx.r3.u32, shooter = ctx.r4.u32;
    const bool keep = qt::options::InfiniteAmmo() && shooter && shooter == PPC_LOAD_U32(kPlayer);
    const uint32_t loaded = PPC_LOAD_U32(weapon + kLoaded), spare = PPC_LOAD_U32(weapon + kSpare);
    __imp__sub_821E8D30(ctx, base);
    if (!keep || !ctx.r3.u32)
        return;
    PPC_STORE_U32(weapon + kLoaded, loaded);
    PPC_STORE_U32(weapon + kSpare, spare);
    static std::atomic<int> s_said{ 0 };
    if (Say(s_said))
        qt::Log("Cheats: infinite ammo, a shot taken back (%d loaded, %d spare)", int(loaded), int(spare));
}
#endif
