#pragma once

#include "classic_ai_data.h"
#include "tekken_force_difficulty.h"
#include <algorithm>
#include <cstdint>

namespace tekken_force::classic {

// 80061488 caps difficulty at Hard, including Expanded's arcade choices.
// The fourth TTT2 menu option uses its own faster positioning below.
constexpr const CpuPace& Pace(Difficulty level, unsigned chapter)
{
    return cpuRows[std::min(unsigned(level),2u)][std::min(chapter,4u)];
}

// The low bits supply the two choices at 800589D0 and 8005E2F4. Isolate
// this stream from the game's native RNG so the host tests can replay it.
struct CpuRandom
{
    uint32_t state = 0;
    uint32_t moveState = 0;

    constexpr void Start(unsigned chapter)
    {
        // The first unobstructed normal openings refill with draws
        // 0,3,0,1 and 2. Subsequent decisions use the shared slot stream.
        constexpr unsigned opening[] = {0,3,0,1,2};
        state = opening[std::min(chapter,4u)];
        moveState = chapter * 0x9e3779b9u;
    }

    // Native attack candidates are a different set from the PS1 records.
    // A separate stream keeps move choice independent of partner lock rolls.
    constexpr unsigned MoveDraw()
    {
        const auto choice = moveState >> 29;
        moveState = moveState * 1664525u + 1013904223u;
        return choice;
    }

    constexpr unsigned Draw(unsigned mask)
    {
        const auto value = state & mask;
        state = state * 5 + 3;
        return value;
    }
};

// These timers follow the two CPU slots across reuse, including a period
// with no living enemy. They are initialized once per stage (800595D0).
struct CpuClock
{
    unsigned delay = 0, strikes = 0;
    int partnerDelay = -1, partnerHold = -1;
    unsigned rate = 0;
    bool decision = false;

    constexpr void Start(const CpuPace& pace)
    {
        *this = {};
        delay = pace.delay[0];
    }

    // 80059B58..59BC8: CPU 2 carries direction on odd ticks. The two
    // partner counters keep aging on these ticks, unlike the private one.
    // 80059EE0..5A0D4: one tick outside the close band, two inside it,
    // three when the bodies press together. Attack clips suspend this.
    constexpr void Tick(bool second, uint64_t tick, float range, bool contact,
                        bool attacking, bool hit, bool spawn = false)
    {
        rate = 0;
        decision = !spawn && !(second && (tick & 1)) && partnerHold <= 0;
        // The script installs a new occupant after this tick's input pass.
        // Even the partner locks stay unchanged until the next tick.
        if (spawn) return;
        if (decision && !attacking)
            rate = range >= crowRanges[0] ? 1u : contact ? 3u : 2u;
        // 80061168 runs after the hold / attack branches. A hit that
        // interrupts an attack still advances the wait (5-2 tick 407).
        if (hit) rate += 3;
        delay -= std::min(delay,rate);
        if (partnerDelay >= 0) --partnerDelay;
        if (partnerHold >= 0) --partnerHold;
    }

    // The same helper is used for a primary attack and a native follow-up.
    // 80058A2C refreshes the other slot's attack lock, but only starts a
    // new input hold when the old one has expired past zero.
    constexpr void Strike(const CpuPace& pace, unsigned draw, CpuClock& partner)
    {
        ++strikes;
        delay = pace.base + pace.delay[draw & 3];
        partner.partnerDelay = int(pace.partnerDelay);
        if (partner.partnerHold < 0) partner.partnerHold = int(pace.partnerHold);
    }

    constexpr bool CanStart(const CpuPace& pace, bool focused, unsigned roll) const
    {
        return decision && !delay && partnerDelay < 0 && (focused || roll >= pace.offTarget);
    }
};

// The source reads nonzero displacement on either body (80059F08).
// TTT2's sweep can report a block for an entire stand-off, so only
// count the compressed part of its body cycle as active pressure.
constexpr bool Pressing(float range) { return range < 715.f; }

constexpr unsigned Anticipation(Difficulty level, unsigned chapter = 0, bool boss = false)
{
    // Bosses and the Fortress's first pair commit directly out of walk.
    // Retain a short window for the native guard and wake checks.
    if (boss || chapter == 3) return level == Difficulty::VeryHard ? 1u : 2u;
    return level == Difficulty::VeryHard ? 4u : level == Difficulty::Hard ? 8u : 12u;
}

// 8005DB10 and 8005DE84 check the string counter against +468.
// Native fighters do not share the original branch graph. At neutral
// only, use the two continuation thresholds for a hit or a defended move.
constexpr bool ContinueAttack(const CpuPace& pace, unsigned count, bool hit, unsigned roll)
{
    return count && count < pace.chainLimit && roll < pace.chainRoll[hit ? 0 : 1];
}

// Movement is in TTT2 floor units per simulation tick. In the Backstreets
// reference the first Crow turns, bursts forward, then slows at close range.
// Use steering instead of replaying root positions from the reference clip.
constexpr float EntrySpeed(unsigned age, float range, bool boss, unsigned chapter = 0)
{
    if (boss)
    {
        // Doctor 3650 slides about 535 units in its first 18 ticks.
        // The gate bosses instead wait for the player, then walk (21)
        // at about 2200 separation. Bound the wait for a stationary P1.
        if (chapter == 4) return 30.f;
        // The banked Fortress starts farther apart in TU3. Leave the
        // waiting stance earlier to reach the original attack distance.
        if (age < (chapter == 3 ? 14u : 55u) && range > 2250.f) return 0.f;
        return range >= crowRanges[2] ? 72.f : 38.f;
    }
    if (age <= 12) return 19.f;
    if (age <= 20) return 5.f;
    // If the player stops advancing, the first Crow's dash (move 27)
    // ends short. It checks the distance before a second burst. No such
    // pause is needed when the player has already reached close range.
    if (age >= 38 && range >= crowRanges[0])
        return age < 68 ? 0.f : 80.f;
    return range >= crowRanges[1] ? 96.f : 44.f;
}

constexpr float CloseSpeed(Difficulty level, float range)
{
    if (range >= crowRanges[2]) return 72.f;
    if (range >= crowRanges[0]) return 38.f;
    return level == Difficulty::VeryHard ? 30.f : 24.f;
}

// Native attack records differ between games. Use the corresponding
// punch/kick inputs from the live Crow decisions, preferring the rear-hand
// strike. The fifth TTT2 actor supports only a direct native jab.
constexpr int CrowMove(float range, unsigned draw, unsigned chapter = 0, bool opening = false)
{
    // First unobstructed decisions in the four Normal right-hold probes.
    // Replacements keep their CPU slot's history and use the regular pool.
    if (opening)
    {
        constexpr int first[] = {296,353,300,296};
        return first[std::min(chapter,3u)];
    }
    if (range > 1100.f) return (draw & 1) ? 305 : 296;
    // Move 3812 appears at close quarters in all four chapters. The
    // running kick (305) remains in the longer-range branch above.
    constexpr int moves[] = {296,295,300,296,301,353,295,3812};
    return moves[draw & 7];
}

// TU3 Doctor's neutral 3+4 charges a battery. Use the standing 25-power
// lunge for the original's 3659, the quick crouching poke for 3650 and
// a low kick for 336. Command timing and contact stay with the guest.
constexpr int DoctorMove(unsigned count, unsigned draw)
{
    if (!count) return 3650;
    if (count == 1) return 3659;
    constexpr int moves[] = {3650,3659,336,3650,3659,3650,336,3650};
    return moves[draw & 7];
}

constexpr unsigned BossCommand(unsigned fighter, unsigned count, unsigned draw)
{
    // Xiaoyu's four gate probes start with 2, f+3, d/b+1+2 and b+1+2.
    // Select by actual opponent so other routes retain their own commands.
    if (!count)
    {
        if (fighter == 2) return 0x8000; // Lei
        if (fighter == 11 || fighter == 43) return 0x1008; // bears
        if (fighter == 9) return 0xc006; // Jin
        // Heihachi's 641 is a 12-frame palm. TU3 puts the matching
        // He_Gosyouha on neutral 1+2 and a slower attack on b+1+2.
        if (fighter == 13) return 0xc000;
    }
    // Preserve the type of pressure observed after the opening, while
    // choosing each attack separately. The bears alternate a long kick
    // with short crouching punches. Don't repeat the kick immediately.
    if (fighter == 11 || fighter == 43)
    {
        constexpr unsigned bear[] = {0x1008,0x4002,0x400a,0x8002,0x4002,0x1008,0x400a,0x8000};
        return count == 1 ? 0x4002 : bear[draw & 7];
    }
    // Jin's 398/440 exchanges use short low strikes. Neutral 1+2 in
    // TU3 launches an automatic string, so prefer individual low punches.
    if (fighter == 9)
    {
        constexpr unsigned jin[] = {0xc006,0x8002,0x400a,0x8000,0xc006,0x400a,0x8002,0x4006};
        return jin[draw & 7];
    }
    if (fighter == 13)
    {
        // The Fortress probe repeatedly returned to the standing palm.
        constexpr unsigned heihachi[] = {0xc000,0x400a,0xc000,0x8000,0xc000,0x4008,0xc000,0x8008};
        return heihachi[draw & 7];
    }
    constexpr unsigned commands[] = {0x4000,0x8000,0x1008,0x400a,0x2000,0xc000,0x4000,0x8008};
    return commands[draw & 7];
}

constexpr unsigned NativeCommand(int move)
{
    switch (move)
    {
        case 296: return 0x8000u;
        case 300: return 0x1000u;
        case 301: return 0x2000u;
        case 305: return 0x2008u;
        case 353: return 0x400au;
        case 3812: return 0x3004u; // b+3+4 selects Combot's slower mid
        case 3650: return 0x4006u;
        case 3659: return 0x6008u;
        case 336: return 0x1002u;
        default: return 0x4000u;
    }
}

} // namespace tekken_force::classic
