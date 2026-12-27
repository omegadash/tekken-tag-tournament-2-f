#pragma once

#include "classic_damage.h"
#include <cmath>

namespace tekken_force::classic {

// Both Expanded Underground samples start with 3650 from 2617 on
// release. This is a probe, before the Doctor reaches ordinary range.
// Other entries and later attacks keep normal approach checks.
constexpr bool DoctorProbe(unsigned chapter, unsigned attacks, unsigned age, float range)
{
    return chapter == 4 && !attacks && age <= 6 && range > 1856.f && range <= 2750.f;
}

constexpr float DoctorStep(unsigned age)
{
    return age && age <= 18 ? 535.f/18.f : 0.f;
}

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

// The four uninterrupted 300 falls and the 305 in the held-forward
// recordings enter 2556, 157, 185, 209, 214, then walk at +96.
// TU3's normal rise publishes two shapes while it is still getting
// up. Do not mistake that clip for a buffered attack. This only
// extends the CPU's wait, never the guest's movement or input lock.
struct FallRecovery
{
    uint64_t tick = 0;
    uint32_t fighter = 0, life = 0, launch = 0;

    static constexpr bool Matches(int action, std::string_view move, const Contact& hit, int damage)
    {
        return damage > 0 && hit.flags == 0x80400000u && !hit.priorAirHit &&
               ((action == 300 && move == "Ak_lk00" && hit.power == 18) ||
                (action == 305 && move == "Co_jpRlk00F" && hit.power == 20));
    }

    bool Protect(uint64_t now, uint32_t actor, uint32_t hp, uint32_t move, unsigned frame,
                 unsigned posture, unsigned shapes, bool walking)
    {
        if (!fighter || now == tick) return false;
        const auto age = now - tick;
        if (fighter == actor && hp && move && age < 96)
        {
            if (!launch && age == 1 && hp < life && posture == 14 && frame == 1)
            {
                launch = move;
                life = hp;
            }
            if (launch && hp == life)
            {
                // These four motions belong to the same guest move table.
                // A different landing, quick rise or real attack breaks
                // the match immediately, even with the same posture.
                if (age <= 40 && move == launch && posture == 14 && frame == age) return true;
                if (age > 40 && age <= 90 && frame == age - 40)
                {
                    if (age < 44 && posture == 20 && move == launch + 100*112) return true;
                    if (age >= 44 && age < 71 && posture == 14 && move == launch + 101*112) return true;
                    if (age >= 71 && posture == 1 && shapes == 2 && move == launch + 102*112) return true;
                }
                if (age > 90 && walking && !shapes) return true;
            }
        }
        *this = {};
        return false;
    }
};

constexpr bool StandingJab(int action, uint32_t fighter, std::string_view move,
                           const Contact& contact, int damage)
{
    if (damage <= 0 || contact.power <= 0 || contact.priorAirHit ||
        (contact.flags & (Contact::guarded | Contact::chip | Contact::airborne))) return false;
    if (action) return action == 295 && move.ends_with("_lp00");
    // Xiaoyu (295, 302) and Jun (8359) both produced the same first
    // eight root steps on a standing Crow. Other matches require the
    // imported LP power and the same SLUS reaction motion. Hit entries
    // 26 and 24 select 2247 and 2241, both also use 2238 on counter.
    if (fighter == 7) return move == "Fu_lp00" || move == "Fu_lp00F";
    if (fighter == 42) return move == "Ju_lp00";
    if (contact.power == 5)
        return (fighter == 2 && move == "Re_lp00") || (fighter == 10 && move == "Jl_lp00") ||
               (fighter == 13 && move == "He_lp00") || (fighter == 47 && move == "Fl_lp00");
    if (contact.power == 6)
        return (fighter == 3 && move == "Kg_lp00") || (fighter == 9 && move == "Jz_lp00") ||
               (fighter == 12 && move == "Bx_lp00") ||
               ((fighter == 33 || fighter == 58) && move == "Cp_lp00");
    return false;
}

enum class Reaction { None, Jab, Standing, Stationary, RightKick, LowPunch, Stagger, Dive, BearKick, Palm,
                      GuardMid, LowKick, LaunchKick, RetreatKick };

constexpr Reaction ReactionFor(bool fromBoss, int chapter, int action, uint32_t fighter,
                               std::string_view move, const Contact& contact, int damage)
{
    if (!fromBoss && !contact.priorAirHit)
    {
        // The same blocked 296 in Darkness and Fortress has no HP
        // loss. Never use this response for chip, counters or juggles.
        if (action == 296 && move == "Va_t_srpF" && contact.power == 14 &&
            !damage && contact.flags == 0x90000000u) return Reaction::GuardMid;
        if (damage > 0 && contact.flags == 0x80400000u)
        {
            if (action == 355 && move == "Aa_t_slk00" && contact.power == 12) return Reaction::LowKick;
            if (action == 300 && move == "Ak_lk00" && contact.power == 18) return Reaction::LaunchKick;
            if (action == 3812 && move == "Lw_4lrk" && contact.power == 15) return Reaction::RetreatKick;
        }
    }
    if (StandingJab(action, fighter, move, contact, damage)) return Reaction::Jab;
    if (damage <= 0 || contact.priorAirHit || contact.power <= 0) return Reaction::None;
    if (fromBoss)
    {
        // Clean standing hits only. Do not apply the same movement to the
        // player's own version of the attack, a juggle or a paired throw.
        if (contact.flags != 0x80400000) return Reaction::None;
        if (chapter == 4 && fighter == 56)
        {
            if (action == 3659 && move == "Bv_kamikaze" && contact.power == 25) return Reaction::Dive;
            if (action == 3650 && move == "Co_t_slp00" && contact.power == 3) return Reaction::Stagger;
        }
        if (chapter == 1 && fighter == 11 && move == "Km_lk00F" && contact.power == 35)
            return Reaction::BearKick;
        if (chapter == 3 && fighter == 13 && move == "He_Gosyouha" && contact.power == 22)
            return Reaction::Palm;
    }
    if (contact.flags & (Contact::guarded | Contact::chip | Contact::airborne)) return Reaction::None;
    if ((action == 296 && move == "Va_t_srpF" && contact.power == 14) ||
        (action == 301 && (move == "La_t_srkF" || move == "Aa_rk00F") && contact.power == 16) ||
        (action == 353 && move == "Pl_t_slpF" && contact.power == 10))
        return Reaction::Stationary;
    if ((action == 301 && move == "Le_rk00_0") ||
        (action == 353 && move == "Co_t_slp00") ||
        (action == 355 && move == "Aa_t_slk00"))
        return Reaction::Standing;
    return Reaction::None;
}

// A launch across the tilted rear edge of Fortress first compresses
// into the bank, then sheds its normal velocity. Work in stage space.
// The nominal wall in Stage::Constrain has slope -375/1000. The
// additional margin for the fighter origin is not open flying room.
struct BankSlide
{
    float along = 0.f, depth = 0.f;
    static bool Engages(float gap, float along, float depth)
    {
        const auto length = std::hypot(along,depth);
        return gap >= 0.f && gap <= 720.f && length >= 1.f && std::isfinite(length) &&
               along < -.45f*length && depth < -.28f*length;
    }

    static constexpr BankSlide Step(unsigned age)
    {
        if (!age || age > 32) return {};
        if (age == 1) return {-254.f,-282.f};
        const float slide = age == 2 ? 157.f : age == 3 ? 102.f : age == 4 ? 63.f : age == 32 ? 18.f : 31.f;
        return {.375f*slide + (age == 2 ? 88.f : 0.f),-slide};
    }
};

struct Recoil
{
    uint64_t tick = 0;
    uint32_t fighter = 0, life = 0, move = 0;
    Reaction kind = Reaction::Jab;
    unsigned applied = 0;
    float axisX = 0, axisZ = 0;
    bool reverseSlide = false;
    int soldierAction = 0;
    bool banked = false, lowDrift = false;

    bool AwayFromSource() const
    {
        return kind == Reaction::BearKick || kind == Reaction::Palm || kind == Reaction::Stationary;
    }

    unsigned Posture() const
    {
        if (kind == Reaction::GuardMid) return 2;
        if (kind == Reaction::LaunchKick || kind == Reaction::RetreatKick) return 14;
        if (kind == Reaction::Palm) return 12;
        return kind == Reaction::Dive || kind == Reaction::BearKick ? 14 : 1;
    }

    unsigned Duration() const
    {
        // The low reaction travels another ~185 units in 1-1 and 3-1
        // after the initial eight steps, then control begins to return.
        if (lowDrift && kind == Reaction::Stationary && soldierAction == 353) return 25;
        switch (kind)
        {
        case Reaction::LaunchKick:
        case Reaction::BearKick: return 38;
        case Reaction::RetreatKick: return 34;
        case Reaction::Palm: return 40;
        case Reaction::Stagger: return 30;
        case Reaction::Dive: return 36;
        default: return 8;
        }
    }

    // Clean native low punches can pull the target back in on
    // the first step too. The standing right kick can slide sideways
    // by 25 per frame. Only remove these verified animation offsets.
    float ImpulseLength(unsigned frame, float length, float projection) const
    {
        if (kind != Reaction::Stationary) return length;
        if (soldierAction == 301 && length <= 25.05f) return 0;
        if (projection < 0.f)
        {
            if (soldierAction == 353 && length <= (frame == 1 ? 45.f : 200.f)) return 0;
            if (frame > 1 && reverseSlide && std::abs(length-10.f) < 0.05f) return 0;
        }
        return length;
    }

    // On these two standing reactions the native skeleton starts a
    // second full impulse after the last measured floor step. Keep the
    // accepted root only for the same uninterrupted, confirmed stagger.
    bool Settled(uint64_t now, uint32_t hp, uint32_t motion, unsigned frame) const
    {
        // Model publication may already have read the next animation
        // frame before the following simulation tick advances the clock.
        const auto age = now - tick;
        return kind == Reaction::Stationary && (soldierAction == 296 || soldierAction == 301) &&
               applied == Duration() && frame > applied && frame <= 38 && (frame == age || frame == age+1) &&
               hp && hp == life && motion && motion == move;
    }

    bool NativeStep(unsigned frame, float length)
    {
        if (!frame || frame > Duration() || !std::isfinite(length) || length < 0) return false;
        // Accept only the uninterrupted TU3 impulses. A wall, body or
        // another pose can truncate the first step or the entire fall.
        if (kind == Reaction::GuardMid || kind == Reaction::LowKick)
        {
            constexpr float mid[] = {300,200,150,100,50,40,20,20};
            constexpr float low[] = {100,100,50,50,25,20,10,10};
            return std::abs(length - (kind == Reaction::GuardMid ? mid : low)[frame-1]) <
                   (frame == 1 ? 10.f : 1.f);
        }
        if (kind == Reaction::LaunchKick || kind == Reaction::RetreatKick)
        {
            constexpr float impulse[] = {350,250,150,100};
            float step = frame <= 4 ? impulse[frame-1] : 50.f;
            if (kind == Reaction::RetreatKick) step += 20.f;
            return std::abs(length - step) < 1.f;
        }
        // Validate the TU3 push before applying each correction. The two
        // boss falls have skeletal root motion interspersed with pauses.
        // The direct Combot 296/301/353 clips can produce a stationary
        // stagger. The largest incidental root steps we measured were
        // 11.8 on entry, 16.7 on the second tick and 3.1 afterwards.
        if (kind == Reaction::Stationary)
        {
            if (frame > 8) return lowDrift && soldierAction == 353 && length <= 4.f;
            if (frame == 1 && length > 12.f) kind = Reaction::Standing;
            else return length >= 0 && length <= (frame == 1 ? 12.f : frame == 2 ? 17.f : 4.f);
        }
        if (AwayFromSource())
        {
            // The first outward step can free the entire native impulse.
            // Accept the measured clean sequence as well as clipped steps
            // when the native root starts inside the boss's push volume.
            constexpr float fullPalm[] = {420,420,220,220,120,100,60,40};
            constexpr float fullKick[] = {350,250,150,100};
            if (kind == Reaction::Palm && frame <= 8 && std::abs(length-fullPalm[frame-1]) < 1.f) return true;
            if (kind == Reaction::BearKick && frame <= 4 && std::abs(length-fullKick[frame-1]) < 1.f) return true;
            if (frame == 1) return kind == Reaction::Palm ?
                length >= 160 && length <= 310 : length >= 100 && length <= 115;
            constexpr float palmLimit[] = {310, 421, 221, 121, 81, 61};
            if (kind == Reaction::Palm && frame <= 6) return length >= 0 && length <= palmLimit[frame - 1];
            return length >= 0 && length <= (kind == Reaction::Palm ? 42.f : 52.f);
        }
        constexpr float jab[] = {150, 150, 75, 75, 37.5f, 30, 15, 15};
        constexpr float kick[] = {200, 100, 50, 40, 20};
        constexpr float low[] = {200, 200, 100, 30, 20};
        constexpr float launch[] = {515, 365, 215, 125};
        const auto i = frame - 1;
        float expected = 0;
        // Different native clips can resolve the same standing reaction.
        // Recognize the guest impulse, independent of the soldier palette.
        if (kind == Reaction::Standing)
        {
            if (frame == 1 && std::abs(length - 150) < 1.f) kind = Reaction::Jab;
            if (frame == 2 && std::abs(length - 100) < 1.f) kind = Reaction::RightKick;
            if (frame == 4 && std::abs(length - 30) < 1.f) kind = Reaction::LowPunch;
        }
        if (kind == Reaction::Standing) expected = jab[i] * (4.f / 3.f);
        else if (kind == Reaction::Jab) expected = jab[i];
        else if (kind == Reaction::Dive) expected = i < 4 ? launch[i] : 65.f;
        else if (i < 5) expected = kind == Reaction::RightKick ? kick[i] : low[i];
        return std::abs(length - expected) < 1.f;
    }

    float Distance(unsigned frame) const
    {
        // Expanded floor impulses relative to the pre-hit +f68/+f70.
        // Distinguish the two common unguarded responses. Expanded 2333
        // (mid) measures 862..868 at +8, 2318 (low) measures 521..526.
        // Keep the native impulse checks separate from the target travel.
        if (kind == Reaction::Stationary)
        {
            constexpr float mid[] = {391,185,91,94,43,34,14,13};
            constexpr float low[] = {108,78,92,98,52,44,25,27};
            constexpr float right[] = {421,196,94,95,44,34,13,13};
            if (soldierAction == 301) return right[frame-1];
            if (soldierAction == 296) return mid[frame-1];
            if (soldierAction == 353)
            {
                if (frame <= 8) return low[frame-1];
                return lowDrift && frame <= 25 ? (frame <= 15 ? 80.f/7.f : 10.5f) : 0.f;
            }
        }
        constexpr float standing[] = {199, 199, 99, 99, 49, 39, 19, 19};
        constexpr float kick[] = {350, 249, 149, 100};
        constexpr float palm[] = {330, 329, 229, 180, 129, 79, 54, 34};
        switch (kind)
        {
        case Reaction::GuardMid:
        {
            // Shared 2-18 / 3-18 standing guard at +8 is 358 units.
            // The fourth step checks back slightly with the front foot.
            constexpr float steps[] = {170,126,39,-4,20,0,3,4};
            return steps[frame-1];
        }
        case Reaction::LowKick:
        {
            // 3-18, partner 355. Project the diagonal push onto the
            // accepted direction of travel instead of extending reach.
            constexpr float steps[] = {363,170,87,83,38,28,11,13};
            return steps[frame-1];
        }
        case Reaction::LaunchKick:
        case Reaction::RetreatKick:
        {
            // Unobstructed 2-1 and 3-21 launches cover 2606 and 2632
            // units. Fit the latter into its shorter native air time.
            constexpr float steps[] = {434,249,149,100};
            if (frame == 1 && kind == Reaction::RetreatKick) return 468;
            if (frame <= 4) return steps[frame-1];
            return kind == Reaction::RetreatKick ? (2632.f-966.f)/30.f : (2606.f-932.f)/34.f;
        }
        case Reaction::BearKick: // Badlands 304 -> 2556, ~2526 at frame 38.
            return frame <= 4 ? kick[frame - 1] : 49.375f;
        case Reaction::Palm:
            // Fortress 641 -> 2603. The moving root stops around 1712.
            // The final 250 of pose travel transfers at the end of the fall.
            if (frame <= 8) return palm[frame - 1];
            if (frame <= 20) return 29;
            return frame <= 30 ? 0.f : 25.f;
        case Reaction::Stagger:
            // Doctor 3650 -> 2414 then 2409. The torso slides back about
            // 396 in 15 ticks and continues at 40 until TU3 recovers.
            if (frame <= 8) return 24;
            return frame <= 15 ? 29.f : 40.f;
        case Reaction::Dive:
            // 3659 moves 189 + 51*29. Fit the remaining travel into TU3's
            // shorter launch, leaving both native 65-unit landing steps.
            if (frame == 1) return 189;
            return frame <= 8 ? 29.f : (44.f * 29 - 2 * 65) / (36 - 8);
        default:
            return standing[frame - 1];
        }
    }

    bool Advance(uint64_t now, uint32_t actor, uint32_t hp, uint32_t reaction,
                 unsigned frame, float length)
    {
        const auto age = now - tick;
        if (!fighter || !age || age == applied) return false;
        if (actor != fighter || !hp || !reaction || frame != age || age != applied + 1 ||
            frame > Duration() || (age == 1 ? (kind == Reaction::GuardMid ? hp != life : hp >= life)
                                            : hp != life || move != reaction) ||
            !NativeStep(frame, length))
        {
            *this = {};
            return false;
        }
        life = hp;
        move = reaction;
        applied = frame;
        return true;
    }
};

} // namespace tekken_force::classic
