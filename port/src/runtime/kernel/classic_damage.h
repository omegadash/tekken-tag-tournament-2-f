#pragma once
#include "classic_scripts.h"
#include <cstdint>
#include <iterator>
#include <string_view>

namespace tekken_force::classic {

// The requested action identifies Crow's move independently of the Combot
// palette. A zero-power move (e.g. the start of a throw) stays harmless.
constexpr int SoldierPower(int action, int power)
{
    if (power <= 0 || power >= 0x4000) return power;
    for (auto& attack : crowAttacks)
        if (attack.action == action) return attack.power;
    return power;
}

// Only the specific CPU commands for the Doctor's crouching strikes use
// proxies. His player's own inputs and unrelated attacks remain native.
constexpr int FighterPower(uint32_t fighter, std::string_view name, int power, int action = 0)
{
    if (power <= 0 || power >= 0x4000) return power;
    if (fighter == 56 && ((action == 3650 && name == "Co_t_slp00" && power == 5) ||
                          (action == 336 && name == "Co_t_slk00B" && power == 10)))
        for (auto& attack : doctorAttacks)
            if (attack.action == action) return attack.power;
    // Imported by command path. Gate on the live fighter, animation AND
    // native power in case a costume or move variant shares the name.
    for (auto& attack : fighterAttacks)
    {
        if (attack.fighter > fighter) break;
        if (attack.fighter == fighter && attack.native == power && attack.name == name)
            return attack.power;
    }
    return power;
}

// TU3's two contact records use these fields (822E7100 / 822E63E8).
// The move's power and the damage that comes off the health bar are separate.
struct Contact
{
    int power = 0;
    unsigned region = 0;
    uint32_t flags = 0;
    int defendingPower = 0;
    int defendingFrame = 0;
    int defendingStartup = 0;
    bool specialCounter = false;
    bool priorAirHit = false;

    static constexpr uint32_t guarded = 0x10000000;
    static constexpr uint32_t chip = 0x00800000;
    static constexpr uint32_t counter = 0x00200000;
    static constexpr uint32_t airborne = 0x00040000;

    // SLUS-00402 80044BD8..80044E08, 80045038. Truncation between
    // operations is intentional. Never treat TTT2's Rage or tag flags as
    // the original game's random critical-hit flag.
    constexpr int Damage(int native) const
    {
        if (power <= 0 || power > 0x3fff || region >= std::size(hurtPercent) ||
            native <= 0) return native; // Includes blocked and invulnerable contacts.
        if (flags & guarded) return (flags & chip) ? power / 10 + 2 : 0;
        int damage = power * hurtPercent[region] / 100;
        if (flags & counter)
        {
            int rival = defendingPower >= -0x3fff && defendingPower <= 0x3fff ? defendingPower : 0;
            if (rival < 0) rival = -rival;
            int bonus = rival * 3 / 10;
            if (!specialCounter)
            {
                bonus = bonus * 3 / 10;
                if (defendingStartup > 0 && defendingFrame >= 0 && defendingFrame < defendingStartup)
                    bonus = int(int64_t(bonus) * defendingFrame / defendingStartup);
            }
            damage = damage * 12 / 10 + bonus;
        }
        if (flags & airborne)
            damage = priorAirHit ? damage / 2 : damage * 80 / 100;
        return damage;
    }
};

// Expanded's 3659 hit the torso (region 4) in both Underground
// recordings, including the counter. The standing TU3 substitute
// can resolve that same dive against regions 8 or 9. Translate only
// that proxy for damage. Keep the guest's actual contact and pose.
constexpr unsigned DamageRegion(unsigned region, uint32_t fighter, int action,
                                std::string_view animation, int power, uint32_t flags,
                                unsigned advancingChain = 0)
{
    // All seven unblocked 300 contacts in the paired recordings hit
    // region 8. The guest kick can clip region 10 on its way there.
    // Do not change lower hits, guards, counters or airborne contacts.
    if (region == 10 && (fighter == 98 || fighter == 99) && action == 300 &&
        animation == "Ak_lk00" && power == 25 &&
        !(flags & (Contact::guarded | Contact::airborne | Contact::counter))) return 8;
    // The three unguarded right kicks in Darkness 2-21 and the lead
    // in Fortress 3-20 all struck region 3 (14 off 16 power). TU3
    // sometimes catches region 7 (19) instead. Keep other contacts,
    // including the torso hits observed on a close or rear approach.
    if (region == 7 && (fighter == 98 || fighter == 99) && action == 301 &&
        animation == "Aa_rk00F" && power == 14 && flags == 0x80400000u) return 3;
    // Darkness 2-21. The advancing lead's second right kick and
    // crouching punch meet the same region as its first right kick.
    // Exclude individual pokes, short strings and the other slot.
    if (advancingChain >= 3 && (fighter == 98 || fighter == 99) && flags == 0x80400000u)
    {
        if (action == 301 && region == 4 && animation == "Aa_rk00F" && power == 14) return 3;
        if (action == 353 && region == 8 && animation == "Pl_t_slpF" && power == 13) return 3;
    }
    if ((region == 8 || region == 9) && fighter == 56 && action == 3659 && animation == "Bv_kamikaze" &&
        power == 25 && !(flags & (Contact::guarded | Contact::airborne))) return 4;
    return region;
}

// For the standing defender, map the part of the body touched by
// the substitute clip. Crouches, throws, counters, air hits, guards
// and other banks must retain their native contact metadata.
constexpr unsigned SoldierRegion(unsigned region, unsigned actor, int action, std::string_view clip,
                                  int raw, uint32_t flags, int chapter, int rank, bool support,
                                  unsigned count, unsigned chain)
{
    if ((actor != 98 && actor != 99) || flags != 0x80400000u || !count || !chain) return region;
    // All unguarded standing jabs in 0-1, 1-1, 2-1 and 3-20 hit 8.
    if (action == 295 && clip == "Kz_lp00" && raw == 7 && region == 9) return 8;
    // Badlands opens low (3) then rises to 8. The same 353 in the
    // late Fortress string contacts 3, not the high jab's 8.
    if (!support && action == 353 && clip == "Pl_t_slpF" && raw == 13 && region == 8 &&
        ((chapter == 1 && rank == 0) || (chapter == 3 && rank == 3 && count > 2))) return 3;
    if (action == 296 && clip == "Va_t_srpF" && raw == 16 && !rank)
    {
        if (!support && chapter == 1 && chain == 2 && region == 4) return 8;
        if (support && chapter == 3 && count == 1 && region == 12) return 8;
    }
    // The far leg catches the first low probe in 3-21 (region 5).
    if (support && chapter == 3 && rank == 3 && count == 1 && action == 3808 &&
        clip == "Va_t_slk00B" && raw == 10 && region == 12) return 5;
    return region;
}

// 800447D4..800448A8 credits base power even when the target blocks, or
// has less life than the hit removes. Timed properties include throw damage.
constexpr unsigned HitPoints(int power, int timed = 0)
{
    const unsigned direct = power > 0 && power <= 0x3fff ? unsigned(power) : 0u;
    const unsigned property = timed > 0 && timed <= 0x7fff ? unsigned(timed) : 0u;
    return direct * 10u + property * 20u;
}

} // namespace tekken_force::classic
