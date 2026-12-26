#pragma once
#include "classic_ai.h"
#include "classic_scripts.h"
#include <cmath>

namespace tekken_force::classic {

// Expanded's attack table gives the first branch, not the return to
// neutral. Ticks below run from input to the next input or idle pose.
// The live guest must have left the active window in either case.
struct RecoveryWindow { unsigned link, neutral; };

constexpr RecoveryWindow Recovery(int action, bool second)
{
    switch (action)
    {
    case 295: return {28,37};
    case 296: return {second ? 42u : 47u,53};
    case 300: return {44,55};
    case 301: return {44,54};
    case 305: return {43,43};
    case 353: return {46,48};
    case 354: return {36,52};
    case 355: return {45,60};
    case 3808: return {49,65};
    // Use the source branch threshold for the rarer actions. Zero
    // neutral means the guest still owns its complete return animation.
    case 356: return {42,0};
    case 372: return {33,0};
    case 3811: return {55,0};
    // Every observed long kick passes into the 3813 return, then
    // locomotion. The recovery can release the partner, never a link.
    case 3812: return {0,60};
    default: return {};
    }
}

// Model the direction + button variant of a continuing attack. Some
// variants in the Expanded recordings leave the existing timers running.
// These are source commands, never sent to the guest as controller input.
constexpr unsigned ChainInput(int previous, int action, unsigned draw)
{
    if (action == 353 && (previous == 295 || previous == 296)) return 0x4090;
    if (action == 353 && previous == 301) return 0xc090;
    if (action == 295 && previous == 353) return 0x8090;
    if (action == 295 && previous == 296) return (draw & 3) ? 0x3090 : 0x2090;
    if (action == 300 && previous == 295) return 0x2040;
    if (action == 3812 && previous == 301) return 0x8060;
    return 0;
}

// This state belongs to one direct Combot clip only. A reused slot,
// interrupted attack, different move or changed life invalidates it.
struct SoldierSwing
{
    uint32_t move = 0, generation = 0, life = 0;
    int action = 0;
    unsigned activeEnd = 0;
    RecoveryWindow window{};
    bool evaluated = false, link = false;

    bool Matches(uint32_t current, unsigned gen, uint32_t hp, unsigned posture) const
    {
        return move && move == current && gen == generation && life && hp == life && posture < 12;
    }

    bool Released(uint64_t age, unsigned frame, unsigned shapes) const
    {
        return move && activeEnd && frame > activeEnd && age > activeEnd &&
               // +890 counts shapes throughout the whole clip, including
               // recovery. The verified single active window ends at +104.
               shapes <= 4 && frame <= age + 1 && frame + 2 >= age;
    }

    // The 3813 return no longer holds the attack clock. A launched
    // player also allows the attacker's private timer to drain.
    bool HoldsClock(uint64_t age, bool playerDown) const
    {
        return !playerDown && (action != 3812 || age <= 35);
    }
};

// The two later Fortress leads brake before their opening long
// kick. Measured command distances were 2057 and 2083 floor units.
constexpr bool LongProbe(unsigned chapter, unsigned slot, int rank, unsigned attacks)
{
    return chapter == 3 && !slot && rank >= 2 && !attacks;
}

inline bool LongLine(float along, float depth, float range, float originalSide)
{
    return along*originalSide > 0 && range <= 2110.f && std::abs(depth) <= 1050.f &&
           std::abs(depth) < std::abs(along);
}

// Force starts attacks out of a dash and chains before the feet touch.
// This is only a command corridor. The native contact test is unchanged.
inline bool PressureLine(float along, float depth, float range, float originalSide)
{
    return along * originalSide > 0 && range <= crowRanges[1] &&
           std::abs(depth) <= 850.f && std::abs(depth) <= std::abs(along);
}

// A landed diagonal strike can recoil off the camera's horizontal
// axis. Judge a close link against the actual launch direction. Keep
// the same side and stop following once the player leaves a 30° cone.
inline bool RecoilLine(float side, float depth, float range, float projection)
{
    return side > 0 && range > 0 && range <= 1160.f && std::abs(depth) <= 900.f &&
           projection >= 0.8660254f * range;
}

// A partner may take over during recovery only if it can already
// attack and the current soldier has no immediate link to resolve.
constexpr bool CanPassTurn(bool inReach, unsigned chain, unsigned limit, const SoldierSwing& swing)
{
    return inReach && !swing.link && (swing.evaluated || !swing.window.link || chain >= limit);
}

// The second soldier closes during the last part of the shared lock.
// It must still wait for its decision tick and an expired partner timer.
constexpr bool PrepareFlank(const CpuClock& clock, bool canAttack)
{
    return canAttack && clock.partnerHold <= 0 && clock.partnerDelay <= 20 && clock.delay <= 18;
}

inline bool CloseFlank(float along, float depth, float range)
{
    return range <= 1160.f && std::abs(depth) <= 800.f && std::abs(depth) < std::abs(along);
}

// The initial mid carries through on the first step, then the rear foot
// catches up after impact. Move along the committed line, never track a
// sidestep or cross another body. Amounts are per simulation tick.
constexpr float StrikeTravel(int action, unsigned age, bool landed, bool running, bool linked)
{
    // Both Fortress captures back away along the initial facing by
    // about 122 units at tick 18 and 605 by tick 30. The native long
    // kick stays planted. Negative travel moves away from the target.
    if (action == 3812 && age >= 13 && age <= 35)
        return age <= 15 ? -10.f : age <= 18 ? -30.f : -40.f;
    if (action == 296)
    {
        if (age <= 12 && (running || linked)) return 68.f;
        if (landed && age >= 19 && age <= 39) return 43.f;
    }
    if (action == 353 && linked && age <= 11) return 79.f;
    if (action == 295 && linked && age <= 8) return 65.f;
    if ((action == 300 || action == 301) && linked && age <= 13) return 46.f;
    return 0;
}

} // namespace tekken_force::classic
