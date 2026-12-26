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
        state = chapter;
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
    unsigned delay = 0;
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
                        bool attacking, bool hit)
    {
        decision = !(second && (tick & 1)) && partnerHold <= 0;
        rate = 0;
        if (decision && !attacking)
        {
            rate = range >= crowRanges[0] ? 1u : contact ? 3u : 2u;
            if (hit) rate += 3; // 80061168, committed damage at normal settings
            delay -= std::min(delay,rate);
        }
        if (partnerDelay >= 0) --partnerDelay;
        if (partnerHold >= 0) --partnerHold;
    }

    // The same helper is used for a primary attack and a native follow-up.
    // 80058A2C refreshes the other slot's attack lock, but only starts a
    // new input hold when the old one has expired past zero.
    constexpr void Strike(const CpuPace& pace, unsigned draw, CpuClock& partner)
    {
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

constexpr unsigned Anticipation(Difficulty level)
{
    return level == Difficulty::VeryHard ? 4u : level == Difficulty::Hard ? 8u : 12u;
}

// Movement is in TTT2 floor units per simulation tick. In the Backstreets
// reference the first Crow turns, bursts forward, then slows at close range.
// Use steering instead of replaying root positions from the reference clip.
constexpr float EntrySpeed(unsigned age, float range, bool boss)
{
    if (age <= 12) return 19.f;
    if (age <= 20) return 5.f;
    // If the player stops advancing, the first Crow's dash (move 27)
    // ends short. It checks the distance before a second burst. No such
    // pause is needed when the player has already reached close range.
    if (!boss && age >= 38 && range >= crowRanges[0])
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
constexpr int CrowMove(float range, unsigned draw)
{
    if (range > 1100.f) return (draw & 1) ? 305 : 296;
    constexpr int moves[] = {296,295,300,296,301,296,295,305};
    return moves[draw & 7];
}

constexpr unsigned NativeCommand(int move)
{
    switch (move)
    {
        case 296: return 0x8000u;
        case 300: return 0x1000u;
        case 301: return 0x2000u;
        case 305: return 0x2008u;
        default: return 0x4000u;
    }
}

} // namespace tekken_force::classic
