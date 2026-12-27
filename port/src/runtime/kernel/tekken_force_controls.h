#pragma once
#include <cstdint>

namespace tekken_force {
enum class TargetAction { None, Cycle, Nearest, Release };

// Host-time gesture recognition. Sampling twice in one game frame is safe:
// edges and deadlines, rather than a per-call counter, drive every gesture.
struct PlayerControls
{
    static constexpr uint64_t kDoubleTapMs = 250;
    static constexpr uint64_t kStepMs = 180;
    static constexpr uint64_t kTargetHoldMs = 300;

    bool freeMovement = false;
    int depthMotion = 0;
    bool nativeVerticalHold = false;
    bool running = false;

    bool Steering() const { return running || entryWalk_; }

    void LeaveAdvance(bool rb, bool carry = false, bool walk = false)
    {
        *this = {};
        // Expanded's second forward tap keeps its run through the first
        // nine enemy ticks, before the automatic close-range action.
        // Going from a corridor into the first locked walk leaves two
        // samples before native root deltas are available. Keep the same
        // walking loop across that gap (1,655 -> 1,687 -> 1,714).
        entryRun_ = carry;
        entryTicks_ = carry ? 9 : walk ? 2 : 0;
        // An RB sprint carried across the gate must not unlock the new fight.
        rbHeld_ = holdUsed_ = rb;
    }

    // Called once per fight tick, after reacquiring a live opponent.
    // A brake or command permanently hands this approach to native combat.
    void EnterFight(int horizontal, int depth, bool interrupt, bool clear, unsigned generation = 0)
    {
        if (horizontal <= 0 || depth || interrupt || !clear || freeMovement ||
            (entryTarget_ && entryTarget_ != generation)) entryTicks_ = 0;
        running = entryTicks_ && entryRun_;
        entryWalk_ = entryTicks_ && !entryRun_;
        if (entryTicks_)
        {
            entryTarget_ = generation;
            --entryTicks_;
        }
    }

    // A hit can interrupt a held sidestep. Consume that gesture without
    // changing the stick or native wake-up/guard commands. A second input
    // during recovery must not restart the old step on the first free tick.
    void InterruptStep()
    {
        tapDirection_ = stepDirection_ = depthMotion = 0;
        released_ = false;
    }

    // A combat crouch consumes the first Down. Its release must not
    // turn a later Down into the second half of a sidestep gesture.
    void BeginCrouch()
    {
        nativeVerticalHold = true;
        released_ = false;
        tapDirection_ = 0;
    }

    // Only the empty GO corridor owns this gesture. In combat the native
    // command history must still receive ordinary dashes and running attacks.
    void SampleAdvance(uint64_t now, int horizontal, bool attack, bool rb = false)
    {
        if (attack || horizontal < 0)
        {
            running = doubleRun_ = forwardHeld_ = forwardTapped_ = false;
            return;
        }
        if (horizontal && !forwardHeld_)
        {
            doubleRun_ = forwardTapped_ && now - forwardAt_ <= kDoubleTapMs;
            forwardAt_ = now;
            forwardTapped_ = !doubleRun_;
        }
        forwardHeld_ = horizontal > 0;
        if (!forwardHeld_) doubleRun_ = false;
        running = forwardHeld_ && (doubleRun_ || rb);
    }

    TargetAction Sample(uint64_t now, bool rb, int depth, bool attack)
    {
        TargetAction action = TargetAction::None;
        if (rb && !rbHeld_) { rbAt_ = now; holdUsed_ = false; }
        if (rb && !holdUsed_ && now - rbAt_ >= kTargetHoldMs)
        {
            freeMovement = true;
            holdUsed_ = true;
            action = TargetAction::Release;
        }
        if (!rb && rbHeld_ && !holdUsed_)
        {
            if (now - rbAt_ >= kTargetHoldMs)
            {
                freeMovement = true;
                action = TargetAction::Release;
            }
            else if (freeMovement)
            {
                freeMovement = false;
                action = TargetAction::Nearest;
            }
            else action = TargetAction::Cycle;
        }
        rbHeld_ = rb;
        // A cycle changes who we face, not the held screen-depth gesture.
        if (action == TargetAction::Release || action == TargetAction::Nearest) ClearDepth();

        if (freeMovement)
        {
            depthMotion = depth;
            nativeVerticalHold = false;
            return action;
        }
        if (depth != previousDepth_)
        {
            nativeVerticalHold = false;
            if (previousDepth_ && tapDirection_ == previousDepth_)
                released_ = now - tapAt_ <= kDoubleTapMs;
            if (depth)
            {
                if (stepDirection_ && depth != stepDirection_) stepDirection_ = 0;
                if (!attack && released_ && tapDirection_ == depth && now - tapAt_ <= kDoubleTapMs)
                {
                    stepDirection_ = depth;
                    stepUntil_ = now + kStepMs;
                    tapDirection_ = 0;
                    released_ = false;
                }
                else
                {
                    tapDirection_ = attack ? 0 : depth;
                    tapAt_ = now;
                    released_ = false;
                }
                heldAt_ = now;
            }
            previousDepth_ = depth;
        }
        if (attack)
        {
            tapDirection_ = stepDirection_ = 0;
            released_ = false;
        }
        if (stepDirection_ && depth != stepDirection_ && now >= stepUntil_) stepDirection_ = 0;
        depthMotion = stepDirection_;
        nativeVerticalHold = depth && !depthMotion && (nativeVerticalHold || now - heldAt_ >= kDoubleTapMs);
        return action;
    }

private:
    unsigned entryTicks_ = 0, entryTarget_ = 0;
    bool entryRun_ = false, entryWalk_ = false;
    uint64_t forwardAt_ = 0;
    bool forwardHeld_ = false, forwardTapped_ = false, doubleRun_ = false;
    bool rbHeld_ = false, holdUsed_ = false, released_ = false;
    int previousDepth_ = 0, tapDirection_ = 0, stepDirection_ = 0;
    uint64_t rbAt_ = 0, tapAt_ = 0, heldAt_ = 0, stepUntil_ = 0;

    void ClearDepth()
    {
        previousDepth_ = tapDirection_ = stepDirection_ = depthMotion = 0;
        released_ = nativeVerticalHold = false;
        tapAt_ = heldAt_ = stepUntil_ = 0;
    }
};
}
