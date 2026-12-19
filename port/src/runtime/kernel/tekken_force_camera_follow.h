#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace tekken_force {
enum class FollowMode { Walk, Advance, Pursuit, Hold, Recover };
struct FollowInput
{
    bool sprint = false;
    float accepted = 0, remaining = 0;
    bool combat = false;
};

// Track arena walking and settled combat displacement. A single-frame native
// root spike is not a travel reference; target selection alone supplies none.
struct HorizontalCameraFollow
{
    static constexpr float kHalfDeadZone = 700.0f;
    static constexpr float kMaxStep = 48.0f;
    static constexpr float kMaxAcceleration = 1.5f;
    static constexpr float kChaseStep = 120.0f;
    static constexpr float kChaseAcceleration = 6.0f;
    static constexpr int kRunTicks = 8;
    static constexpr float kAdvanceStep = 62.f;
    static constexpr float kAdvanceAcceleration = 4.5f;
    static constexpr float kRelease = 1050.f;
    FollowMode mode = FollowMode::Walk;
    unsigned advanceTicks = 0;
    bool braking = false, recovering = false;
    float pose = 0.0f, previousPose = 0.0f;
    uint64_t poseTick = ~uint64_t(0);
    int runTicks = 0;
    bool chasing = false;
    float center = 0.0f, reference = 0.0f;
    float velocity = 0.0f;
    float candidate = 0.0f;
    unsigned stableSamples = 0;
    uint64_t lastTick = ~uint64_t(0);
    uint64_t lastCombatTick = ~uint64_t(0);

    void Reset(float along)
    {
        *this = {};
        center = reference = along;
        pose = previousPose = along;
        candidate = along;
    }
    void ObserveWalk(float before, float after)
    {
        if (std::isfinite(after) && std::abs(after-before) > 0.001f)
        {
            reference=candidate=after;
            stableSamples=2;
        }
    }
    void ObserveCombat(float along,uint64_t tick)
    {
        if(tick==lastCombatTick || !std::isfinite(along)) return;
        lastCombatTick=tick;
        stableSamples=std::abs(along-candidate)<=300.0f ? std::min(2u,stableSamples+1) : 1u;
        candidate=along;
        if (stableSamples < 2) return;
        // A combo can commit several hundred millimetres of root motion at
        // once. Ease toward the corrected model between those commits. A
        // distant or stale animation sample must not steer the camera.
        const bool fresh = poseTick == tick || (tick && poseTick == tick - 1);
        if (fresh && std::abs(pose - along) <= 1200.0f)
            reference += (pose - reference) * 0.125f;
        else
            reference = along;
    }
    // Native run animations move the visible fighter even while the root
    // holds still. Sample the corrected pose without steering normal follow.
    void ObservePose(float along, uint64_t tick)
    {
        if (!std::isfinite(along)) return;
        pose = along;
        poseTick = tick;
    }
    float Update(uint64_t tick, float targetOffset = 0.0f, FollowInput input = {})
    {
        if (tick == lastTick) return 0.0f;
        if (tick != lastTick + 1) { runTicks = 0; advanceTicks = 0; }
        lastTick = tick;
        // Only movement actually accepted on the floor can qualify. A blocked
        // run, a diagonal walk or a stale control sample cannot start a pan.
        advanceTicks = input.sprint && input.accepted > kMaxStep &&
            input.accepted <= 55.f ? std::min(advanceTicks + 1, 4u) : 0;
        const bool advance = advanceTicks == 4;
        if (advance) braking = true;
        // A stationary ground projection can round a fraction of a mm
        // forward. Only a real stride can hand braking back to walk easing.
        else if (velocity < 1.f || (input.accepted >= 1.f && velocity <= kMaxStep)) braking = false;
        // Native runs can outrun the walking pan. Count only sustained travel
        // toward a locked opponent. Knockback away from them must not qualify.
        const bool fresh = poseTick == tick || (tick > 0 && poseTick == tick - 1);
        const float stride = pose - previousPose;
        previousPose = pose;
        if (fresh && stride * targetOffset > 0 && std::abs(stride) > kMaxStep && std::abs(stride) <= 300.0f)
            runTicks = stride > 0 ? std::clamp(runTicks + 1, 1, kRunTicks)
                                  : std::clamp(runTicks - 1, -kRunTicks, -1);
        else
            runTicks = 0;
        if (std::abs(runTicks) == kRunTicks && runTicks * (pose-center) > 0.0f &&
            std::abs(pose-center) > 2 * kHalfDeadZone)
            chasing = true;
        else if (!runTicks && std::abs(velocity) <= kMaxStep * 0.5f)
            chasing = false;
        const float offset = (chasing && fresh ? pose : reference) - center;
        // Let an existing release finish across GO -> Fight. A settled
        // exchange can breathe inside the outer band until P1 needs recovery.
        if (std::abs(offset) > kRelease || std::abs(velocity) >= 1.f) recovering = true;
        if (std::abs(offset) <= kHalfDeadZone + 2 && std::abs(velocity) < .1f) recovering = false;
        mode = chasing ? FollowMode::Pursuit : advance ? FollowMode::Advance :
            !input.combat || braking ? FollowMode::Walk :
            recovering ? FollowMode::Recover : FollowMode::Hold;
        const float excess = mode == FollowMode::Hold ? 0.f : offset > kHalfDeadZone ? offset-kHalfDeadZone :
            offset < -kHalfDeadZone ? offset+kHalfDeadZone : 0.0f;
        const float acceleration = chasing ? kChaseAcceleration :
            braking ? kAdvanceAcceleration : kMaxAcceleration;
        // Begin braking while there is still room for the following ticks;
        // clipping only at the boundary would itself introduce a sharp stop.
        const float distance=std::abs(excess);
        const float brakingTicks=std::max(1.0f,std::ceil(
            (std::sqrt(1.0f+8.0f*distance/acceleration)-1.0f)*0.5f));
        const float brakingSpeed=(distance+acceleration*brakingTicks*(brakingTicks-1.0f)*0.5f)/brakingTicks;
        const bool combat = lastCombatTick == tick && !chasing && !braking;
        // Taper the ceiling over the last four strides. Still brake against
        // actual distance, including when the player releases before the gate.
        const float ceiling = advance ? std::clamp(36.f + input.remaining * .11f, 36.f, kAdvanceStep)
                                      : kMaxStep;
        const float speed=std::min({distance * (combat ? 0.055f : 0.20f),
                                    chasing ? kChaseStep : ceiling, brakingSpeed});
        const float desired=std::copysign(speed,excess);
        velocity += std::clamp(desired-velocity,-acceleration,acceleration);
        center += velocity;
        return velocity;
    }
};
}
