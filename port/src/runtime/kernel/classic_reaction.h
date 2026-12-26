#pragma once

#include "classic_damage.h"
#include <cmath>

namespace tekken_force::classic {

// The first gate reopened 104 simulation ticks after the last finishing
// contact in the standing jab, forward jab and running hit captures. TU3
// retires the actor a tick before the stage consumes its removal. Keep a
// stalled extra's slot reserved even if its native pose had to hide early.
constexpr unsigned defeatTicks = 104;

constexpr bool AdvanceDefeat(unsigned& elapsed, uint32_t life, bool onStage)
{
    if (life) elapsed = 0;
    else if (elapsed < 180) ++elapsed;
    return !onStage && elapsed >= defeatTicks;
}

constexpr bool HideDefeat(unsigned elapsed, bool downed)
{
    return (downed && elapsed >= defeatTicks - 1) || elapsed >= 180;
}

constexpr bool StandingJab(int action, uint32_t fighter, std::string_view move,
                           const Contact& contact, int damage)
{
    if (damage <= 0 || contact.power <= 0 || contact.priorAirHit ||
        (contact.flags & (Contact::guarded | Contact::chip | Contact::airborne))) return false;
    if (action) return action == 295 && move.ends_with("_lp00");
    // Xiaoyu (295, 302) and Jun (8359) have different reaction tables.
    // Both produce the same first eight root steps on a standing Crow.
    return (fighter == 7 && (move == "Fu_lp00" || move == "Fu_lp00F")) ||
           (fighter == 42 && move == "Ju_lp00");
}

// TU3 applies standing LP recoil over eight steps of 150, 150, 75, 75,
// 37.5, 30, 15 and 15. In Expanded the equivalent root moves ~724 units
// (actor +0/+8 measured from the pre-hit +f68/+f70). Preserve the guest
// direction and easing. Stop on any interruption or shortened step. Never
// make up lost travel after a wall, a collision or an animation change.
struct Recoil
{
    uint64_t tick = 0;
    uint32_t fighter = 0, life = 0, move = 0;
    bool doctor = false;
    unsigned applied = 0;

    float Extra(uint64_t now, uint32_t actor, uint32_t hp, uint32_t reaction,
                unsigned frame, float length)
    {
        constexpr float native[] = {150, 150, 75, 75, 37.5f, 30, 15, 15};
        constexpr float expanded[] = {199, 199, 99, 99, 49, 39, 19, 19};
        // In Underground, action 3659 sends the standing victim back
        // 189 + 51*29. TU3 moves 515,365,215,125 then 65 per tick.
        // Match the first eight ticks, fit the remaining horizontal travel
        // into TU3's shorter launch and leave its two 65-unit landing
        // steps alone. Do not alter the vertical trajectory or recovery.
        constexpr float launch[] = {515, 365, 215, 125};
        constexpr float drift = (44.f * 29 - 2 * 65) / (36 - 8);
        const auto age = now - tick;
        if (!fighter || !age || age == applied) return 0;
        const auto duration = doctor ? 36u : unsigned(std::size(native));
        const auto expected = doctor ? (age <= 4 ? launch[age-1] : 65.f) :
            age <= std::size(native) ? native[age-1] : 0.f;
        if (actor != fighter || !hp || !reaction || frame != age || age != applied + 1 ||
            age > duration ||
            (age == 1 ? hp >= life : hp != life || move != reaction) ||
            !(std::abs(length - expected) < 1.0f))
        {
            *this = {};
            return 0;
        }
        life = hp;
        move = reaction;
        applied = frame;
        const float target = doctor ? (age == 1 ? 189.f : age <= 8 ? 29.f : drift) :
            expanded[age - 1];
        if (age == duration) *this = {};
        return target - length;
    }
};

} // namespace tekken_force::classic
