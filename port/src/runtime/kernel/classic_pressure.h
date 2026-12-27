#pragma once
#include "classic_ai.h"
#include "classic_scripts.h"
#include <cmath>

namespace tekken_force::classic {

// Expanded's attack table gives the first branch, not the return to
// neutral. Ticks below run from input to the next input or idle pose.
// The live guest must have left the active window in either case.
struct RecoveryWindow { unsigned link, neutral; };

constexpr RecoveryWindow Recovery(int action, bool second, unsigned input = 0)
{
    for (const auto& move : crowAttacks)
    {
        if (move.action != action) continue;
        // The source motion header supplies the return to neutral. Use
        // the first branch unless a measured input or redirect differs.
        unsigned link = unsigned(move.recovery);
        switch (action)
        {
        case 295: link = input == 0x3090 ? 28 : 26; break;
        case 296: link = second ? 42 : 47; break;
        case 301: link = second ? 44 : 48; break;
        case 353: link = 46; break;
        case 372: link = 34; break;
        case 376: link = 13; break; // RK redirect after the last active frame
        case 3811: link = 56; break;
        case 3805:
        case 3812: link = 0; break;
        }
        return {link,unsigned(move.neutral)};
    }
    return {};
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
    bool evaluated = false, link = false, contact = false;
    bool followThrough = false;
    int pendingMiss = 0;

    bool Matches(uint32_t current, unsigned gen, uint32_t hp, unsigned posture) const
    {
        // Posture 25 is also the airborne portion of both running attacks.
        // A launch by the player still changes the animation or health.
        const bool jumpingKick = posture == 25 && (action == 305 || action == 3811);
        return move && move == current && gen == generation && life && hp == life &&
               (posture < 12 || jumpingKick);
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

// A connected kick can leave a string in flight as the victim falls.
// Fortress 3-1 continues 300 with 295, 300. Darkness 2-1 continues
// 305 with 300. None of those three attacks hits the recovering player.
// Only the original attacker can finish. No new approach or target.
constexpr int FallingLink(const SoldierSwing& swing, bool second, unsigned chain, bool landed)
{
    if (swing.followThrough)
        return second && swing.action == 295 && chain == 3 ? 300 : 0;
    if (!landed) return 0;
    if (swing.action == 305 && chain == 1) return 300;
    return second && swing.action == 300 && chain == 2 ? 295 : 0;
}

// The reference walk settles around 1000-1060 against an upright
// soldier in neutral. Consume only the inward part of the stride at
// that limit. Never push the player back or block a step away.
inline constexpr float standingGap = 1024.f;

inline float WalkFraction(float range, float closing)
{
    if (!(closing > 0.f)) return 1.f;
    return std::clamp((range-standingGap)/closing,0.f,1.f);
}

// On a committed standing attack leave space for a neutral guard.
// Do not steer toward a moving victim or change a capsule or hit flag.
constexpr float GuardStep(int action, unsigned age, float reach, float step)
{
    // A blocked 296 used to send the defender nearly 900 units away.
    // With the measured 358-unit recoil, brake the dash into guard
    // and give the retreating kick its room before its active window.
    if (action == 3812 && age && age <= 12 && reach > 0.f)
        return std::min(step, std::clamp((reach-1135.f)/float(13-age),-56.f,0.f));
    const unsigned start = action == 301 ? 16 :
        (action == 296 || action == 353 || action == 354) ? 14 : 0;
    if (!start || !age || age >= start || reach <= 0.f) return step;
    const float gap = 1080.f;
    return std::min(step,std::max(-42.f,(reach-gap)/float(start-age)));
}

// Repeated high-rank partner mids have a second branch after the
// first contact. The ordinary link, timer and heading checks still apply.
constexpr bool PartnerMid(bool second, int rank, int action, unsigned chain,
                          bool hit, unsigned nextMove)
{
    return second && rank >= 2 && action == 296 && chain == 1 && hit && nextMove < 4;
}

// The two Fortress long-kick openings reload with different waits.
// A guard also changes the opening roll relative to a forward walk.
// Rotate the four table indices, retaining their odds and exactly one
// draw per command. Never assign a delay outside the difficulty row.
constexpr unsigned OpeningWait(unsigned draw, unsigned chapter, int rank, bool second,
                               unsigned strikes, bool stationary, int action)
{
    if (chapter == 3 && !second && !strikes && rank >= 2 && action == 3812)
        return (draw + 4u - unsigned(rank)) & 3u;
    // The opening sweep at 3-21 tick 122 reloads the support's
    // private wait to 30 on Normal. Leave the lead's lock intact.
    if (chapter == 3 && second && !strikes && rank == 3 && action == 3808 && !stationary)
        return draw ^ 3u;
    // In 3-1 the second crouching punch reloads the lead's private
    // wait to 60. The following jab keeps that wait through the handoff.
    if (chapter == 3 && !rank && !second && !stationary && strikes == 3 && action == 353)
        return draw ^ 2u;
    if (chapter == 3 && !rank && stationary &&
        ((!second && strikes < 2 && (action == 296 || action == 3812)) ||
         (second && !strikes && action == 355)))
        return draw ^ (second ? 2u : 1u);
    return draw;
}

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

// The jab after the blocked lead kick in Darkness starts along
// the kick's axis at +50. A diagonal guard may push the defender
// outside the stage-horizontal corridor. Require that exact block,
// unchanged facing and a narrow line through the original target.
constexpr bool GuardedKickLine(const SoldierSwing& swing, float side, float range, float projection)
{
    return swing.action == 300 && swing.contact && swing.window.link == 50 &&
           side > 0 && range > 0 && range <= 1500.f && projection >= .95f*range;
}

// A landed diagonal strike can recoil off the camera's horizontal
// axis. Judge a close link against the actual launch direction. Keep
// the same side and stop following once the player leaves a 30° cone.
inline bool RecoilLine(float side, float depth, float range, float projection)
{
    return side > 0 && range > 0 && range <= 1160.f && std::abs(depth) <= 900.f &&
           projection >= 0.8660254f * range;
}

// In the later Darkness pair, a connected repeated right kick
// can redirect into the crouching poke (C090) while the original
// timer is still running. Check the pending move draw without
// consuming it. A missed or guarded kick gets no such redirect.
constexpr bool LowRedirect(bool second, int rank, int action, unsigned chain,
                           bool landed, unsigned nextMove)
{
    return !second && rank >= 2 && action == 301 && chain >= 3 &&
           landed && (nextMove & 1);
}

// A partner may take over during recovery only if it can already
// attack and the current soldier has no immediate link to resolve.
constexpr bool CanPassTurn(bool inReach, unsigned chain, unsigned limit, const SoldierSwing& swing)
{
    return inReach && !swing.link && (swing.evaluated || !swing.window.link || chain >= limit);
}

// Use both the physics origin and the swept pose. A long native
// stride can put a limb within reach while the origin still trails it.
// Never extend the guest capsules or override its vertical or guard test.
struct StrikeLine
{
    float range, forward, across;

    bool Outside(int action) const
    {
        // Include guarded contacts. Expanded jabs reached 1367 units
        // and missed from 1408. Mids reached 1292 on guard.
        // The retreating kick missed repeatedly beyond 1500, including
        // the standing guard. The native kick can reach past that gap.
        const float end = action == 295 ? 1384.f : action == 296 ? 1360.f :
                          action == 3812 ? 1450.f : 0.f;
        // A crouching probe and the front kick share the narrow
        // forward corridor. Do not cap their radial reach. A lateral
        // miss must be clear in both the root and the last swept pose.
        const bool straight = action == 300 || action == 353 || action == 354;
        return (end && range > end) ||
               ((end || straight) && (forward <= 0.f || std::abs(across) > 760.f));
    }
};

inline bool MissedLine(int action, StrikeLine root, StrikeLine swept, bool riseProbe = false)
{
    // A standing probe after the first Darkness launch starts outside
    // jab range. The substitute clip extends the shoulder by ~440.
    // Keep a real step-in or a close pass across the swept pose legal.
    if (riseProbe && action == 295 && root.range > 1384.f && swept.range > 1080.f) return true;
    return root.Outside(action) && swept.Outside(action);
}

// In Expanded either soldier can catch the other's strike. Limit
// the extra native query to a close partner crossing the attack line.
inline bool CrossingPartner(float along, float side, int action)
{
    return (along > 0.f || action == 3812) && std::abs(side) <= 780.f &&
           along*along+side*side <= 1200.f*1200.f;
}

// A waiting body between the attacker and player should sidestep,
// not continually push into its partner. Test against the segment in
// floor coordinates so the same rule works from the back of the lane.
inline float ClearLane(float x, float z, float leadX, float leadZ, float floorDepth,
                       float limit, bool second)
{
    const float distance = std::hypot(leadX,leadZ);
    if (distance < 900.f || distance > 2250.f) return 0;
    const float along = (x*leadX+z*leadZ)/distance;
    const float offset = (z*leadX-x*leadZ)/distance;
    if (along < 100.f || along > distance-260.f || std::abs(offset) >= 690.f) return 0;
    float sign = std::abs(offset) < 50.f ? (second ? 1.f : -1.f) : std::copysign(1.f,offset);
    if (std::abs(floorDepth + sign*leadX/distance*420.f) > limit) sign = -sign;
    return sign/distance;
}

// After a blocked long kick the native idle transition can shove
// the approaching partner back outside the pursuit band. Give a
// running partner the approach while the lead is cooling down.
// This changes pursuit distance only. Strike reach stays unchanged.
constexpr bool ClosingPartner(int previous, bool guarded, unsigned delay, bool walking, float speed)
{
    return previous == 3812 && guarded && delay && walking && speed >= 70.f;
}

// The opening Fortress partner is already moving up beside the
// jab string. A second dash pause here leaves it outside the lane
// for an entire turn. Direction holds and attack locks still apply.
constexpr bool PursueString(unsigned chapter, int rank, unsigned chain, unsigned delay,
                             bool idle, float range)
{
    return chapter == 3 && !rank && chain >= 2 && !delay && !idle &&
           range >= crowRanges[0] && range < 3400.f;
}

// With the lead recoiling from a standing block the second Crow
// approaches a parallel lane (roughly 1200 by 1180 in 3-18). The
// partner lock repeats its last step, so stop before it overshoots.
constexpr float GuardLane(float playerDepth, float halfDepth)
{
    return playerDepth + 1180.f <= halfDepth ? 1180.f : -1180.f;
}

// The second Crow in the neutral Fortress opening plants its low
// at close quarters. Take the closing step before the hit rather
// than tracking recoil. The normal sweep still stops at a body.
constexpr float LowApproach(float start, unsigned age)
{
    if (!age || age > 15 || start < 920.f || start > 1650.f) return 0.f;
    return (start-920.f)/15.f;
}

// The waiting third-rank soldier in Fortress can open more than
// two body widths of space while the lead is attacking. Withdraw
// only the support and release the outside lane for a fresh turn.
constexpr float OutsideGap(int rank, const CpuClock& cpu)
{
    return rank == 3 && (cpu.delay > 18 || cpu.partnerDelay > 20) ? 1500.f : 1130.f;
}

// The rank-two Fortress support crosses behind the player during the
// lead's return. A short sidestep out of the attack line can reverse
// this pass just before a partner hold preserves that direction.
struct OutsidePass
{
    float x = 0.f, z = 0.f;
    bool active = false;

    // A held direction cannot turn. Brake when it would increase
    // the remaining distance, including a last step past the lane.
    constexpr bool Carry(float dx, float dz) const
    {
        return active && 2.f*(dx*x + dz*z) > dx*dx + dz*dz;
    }
};

inline OutsidePass PassBehind(float x, float z, float leadX, float playerDepth, float limit,
                              float previousX = 0.f)
{
    // Use the live bodies, even between turns when a cached support
    // destination can be on the wrong side of the player.
    if (std::abs(leadX) < 450.f || std::hypot(x,z) > 2700.f) return {};
    // Finish the existing stride past the centre line. Stopping one
    // step beyond it lets the next recoil put both enemies back together.
    const bool crossed = x*leadX < 0.f;
    if (crossed && (x*previousX <= 0.f || std::abs(x) >= 1130.f)) return {};
    float lane = std::copysign(1150.f,z);
    if (std::abs(playerDepth+lane) > limit) lane = -lane;
    // Establish clearance before moving through the player's column.
    const float goal = crossed || z*std::copysign(1.f,lane) >= 580.f ? -std::copysign(1130.f,leadX) :
        std::copysign(std::min(std::abs(x),820.f),leadX);
    return {goal-x,lane-z,true};
}

// In the later Fortress fights the lead gives the partner room to
// finish. Stop backing up before the re-entry window. The normal
// approach, reaction and attack clocks still decide when to strike.
constexpr float LeadSpacing(unsigned chapter, int rank, unsigned delay)
{
    // Rank three stays engaged. Backing up there pulled the target
    // lock behind the player in the middle of the lead's string.
    return chapter == 3 && rank == 2 && delay > 18 ? 1650.f : 0.f;
}

// In 2-21 the support stays about 2500 away through the lead's
// fourth strike, then closes on the last part of its private wait.
// Later, let a waiting soldier clear the close band between turns.
// Leave first entries and the opening Fortress crossing alone.
constexpr float ReserveSpacing(unsigned chapter, int rank, bool second, unsigned attacks,
                               unsigned otherAttacks, bool ownsTurn, const CpuClock& clock)
{
    // The 2-1 lead opens space (~1650) after the probing jab.
    // Give it room for a real run once the partner releases the lane.
    if (chapter == 2 && rank == 1 && !second && attacks == 2 && otherAttacks <= 1 &&
        !ownsTurn && clock.delay > 18) return 1490.f;
    if (chapter == 2 && rank == 3 && second && !attacks && otherAttacks >= 3 && clock.delay > 14)
        return 2460.f;
    if (ownsTurn || !attacks || !otherAttacks || (attacks == 1 && otherAttacks == 1) ||
        (clock.delay <= 18 && clock.partnerDelay <= 20)) return 0.f;
    if (chapter == 2 && rank == 3) return 1800.f;
    return chapter == 3 && rank >= 2 ? 1650.f : 0.f;
}

// Alternate CPU ticks can keep a withdrawal going inside strike
// range. Brake once clear. Never create a new direction in a hold.
constexpr bool CarryWithdrawal(float spacing, float range, float projection)
{
    return spacing > range && projection < 0.f;
}

// The second soldier closes during the last part of the shared lock.
// It must still wait for its decision tick and an expired partner timer.
constexpr bool PrepareFlank(const CpuClock& clock, bool canAttack)
{
    return canAttack && clock.partnerHold <= 0 && clock.partnerDelay <= 20 && clock.delay <= 18;
}

// In 3-21 the sweep has recovered but the lead has not yet jabbed.
// Let the support keep its outside stride. Accelerating across the
// player's facing line here turns a forward walk into a guard.
constexpr bool CoverSweep(unsigned chapter, int rank, unsigned attacks, int previous,
                           unsigned leadAttacks)
{
    return chapter == 3 && rank == 3 && attacks == 1 && previous == 3808 && leadAttacks == 1;
}

// 2-1: a missed standing probe drains the private timer during
// recovery (146 at +22 and 77 at +59). Do not unlock its body or
// allow another strike until the original neutral frame.
constexpr bool ProbeRecovery(unsigned chapter, int rank, bool second, unsigned attacks,
                             const SoldierSwing& swing, uint64_t age, bool idle)
{
    return chapter == 2 && rank == 1 && !second && attacks == 2 && !idle &&
           swing.action == 295 && !swing.contact && age > 18 && age > swing.activeEnd;
}

// The first 2-21 partner mid starts from a run (27) at 1111 units.
// Accelerate the approach on the last few private decisions.
// The normal dash, native contact and pressure checks still apply.
constexpr bool RunIntoMid(unsigned chapter, int rank, unsigned attacks, unsigned leadAttacks,
                          float range, unsigned delay)
{
    return chapter == 2 && rank == 3 && !attacks && leadAttacks >= 4 &&
           delay <= 8 && range > 1160.f && range <= 1856.f;
}

inline bool CloseFlank(float along, float depth, float range)
{
    // A fresh attack can turn towards a close flank. During a
    // committed string use the stricter projection along the last blow.
    return range <= 1160.f && std::abs(depth) <= 1020.f && std::abs(along) >= .45f*range;
}

// An approach can jam behind the focused soldier even when that
// soldier is already on a legal close flank. Give the blocked lead a
// chance to finish the approach first. The incoming clock, focus and
// strike checks are still required.
inline bool FlankHandoff(unsigned age, bool focused, float along, float depth, float range)
{
    return age >= 12 && focused && CloseFlank(along,depth,range);
}

// The second soldier in a later Fortress pair can turn almost
// sideways at the end of its crossing run. Only the first attack
// gets this angle. Linked moves still require the committed line.
inline bool CrossingTurn(bool partner, int rank, unsigned attacks, float x, float z, float range)
{
    return partner && rank >= 2 && !attacks && range <= 1160.f && std::abs(z) <= 1090.f &&
           std::abs(x) >= .08f*range;
}

// Short long-kick starts separate the bodies to about 1100 by
// frame 10 before the main retreat. Budget the initial step once
// at launch, so the soldier cannot track the player during startup.
constexpr float KickClearance(float start)
{
    return std::clamp((1160.f-start)/10.f,0.f,56.f);
}

// In the Backstreets solo fight the player stays nearly planted on
// the locked approach in Expanded. Native duel walking closes about
// 800 units over the same startup. Budget a longer backstep from
// very close range, capped at one normal walking step per tick.
// Evaluate distance at launch only. Running can still catch the kick.
constexpr float SoloBackstep(int action, float start, unsigned age)
{
    if (action != 3812 || !age || age > 29 || start <= 0.f) return 0.f;
    return std::clamp((1100.f-start)/3.f,0.f,30.5f);
}

// The retreating end of a long support string starts farther out in
// the Fortress recording. Make room during startup instead of warping
// either actor or suppressing the strike when the player keeps up.
constexpr float BreakOff(int action, unsigned chain, float start, unsigned age)
{
    if (action != 3812 || chain < 5 || !age || age > 22 || start <= 0.f) return 0.f;
    return std::clamp((1525.f-start)/15.f,0.f,34.f);
}

// A low poke from the outside lane leaves a gap. The second
// Fortress soldier finishes the low before yielding to the lead.
constexpr bool CanLinkLow(int action, float range)
{
    return action != 3808 || range <= 1160.f;
}

// The initial mid carries through on the first step, then the rear foot
// catches up after impact. Move along the committed line, never track a
// sidestep or cross another body. Amounts are per simulation tick.
constexpr float StrikeTravel(int action, unsigned age, bool landed, bool running, bool linked,
                             int rank = 0, float start = 0)
{
    // Both Fortress captures back away along the initial facing by
    // about 122 units at tick 18 and 605 by tick 30. The native long
    // kick stays planted. Negative travel moves away from the target.
    if (action == 3812 && start > 0 && age && age <= 12) return -KickClearance(start);
    if (action == 3812 && age >= 13 && age <= 35)
        return age <= 15 ? -10.f : age <= 18 ? -30.f : -40.f;
    if (action == 296)
    {
        if (age <= 12 && (running || linked)) return 68.f;
        // Later Darkness pairs give ground during recoil (about 110
        // units by frame 39) instead of immediately chasing the hit.
        if (landed && age >= 19 && age <= 39) return rank >= 2 ? -5.f : 43.f;
    }
    if (action == 301 && rank >= 2 && linked && age <= 14) return 68.f;
    if (action == 353 && linked && age <= 11) return 79.f;
    // Badlands and Fortress open a further 500-600 units of space
    // after the initial stagger. Leave the player's controls untouched.
    if (action == 353 && landed && age >= 19 && age <= 43) return -21.f;
    if (action == 295 && linked && age <= 8) return 65.f;
    if ((action == 300 || action == 301) && linked && age <= 13) return 46.f;
    return 0;
}

} // namespace tekken_force::classic
