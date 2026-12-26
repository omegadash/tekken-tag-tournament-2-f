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

// 800447D4..800448A8 credits base power even when the target blocks, or
// has less life than the hit removes. Timed properties include throw damage.
constexpr unsigned HitPoints(int power, int timed = 0)
{
    const unsigned direct = power > 0 && power <= 0x3fff ? unsigned(power) : 0u;
    const unsigned property = timed > 0 && timed <= 0x7fff ? unsigned(timed) : 0u;
    return direct * 10u + property * 20u;
}

} // namespace tekken_force::classic
