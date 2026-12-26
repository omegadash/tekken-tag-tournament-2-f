#pragma once
#include "classic_scripts.h"
#include <cstdint>
#include <iterator>
#include <string_view>

namespace tekken_force::classic {

// The five recurring soldier attacks observed in Backstreets. Associate
// power with the requested action, independent of the Combot's palette.
// A zero-power move (e.g. the grab that starts a throw) must stay harmless.
constexpr int SoldierPower(int action, int power)
{
    if (power <= 0) return power;
    switch (action)
    {
    case 295: return 8;
    case 296: return 14;
    case 300: return 18;
    case 301: return 16;
    case 305: return 20;
    default: return power;
    }
}

// Only exact fighter / animation pairs observed in input replays qualify.
// Guest move names can be shared by unrelated characters and by Combots.
constexpr int FighterPower(uint32_t fighter, std::string_view name, int power)
{
    if (power <= 0) return power;
    if (fighter == 7 && name == "Fu_lp00" && xiaoyuJab[0]) return xiaoyuJab[0];
    if (fighter == 7 && name == "Fu_lp00F" && xiaoyuJab[1]) return xiaoyuJab[1];
    if (fighter == 42 && name == "Ju_lp00" && junJab[0]) return junJab[0];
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

// 800447D4..800448A8 credits base power even when the target blocks, or
// has less life than the hit removes. Timed properties include throw damage.
constexpr unsigned HitPoints(int power, int timed = 0)
{
    const unsigned direct = power > 0 && power <= 0x3fff ? unsigned(power) : 0u;
    const unsigned property = timed > 0 && timed <= 0x7fff ? unsigned(timed) : 0u;
    return direct * 10u + property * 20u;
}

} // namespace tekken_force::classic
