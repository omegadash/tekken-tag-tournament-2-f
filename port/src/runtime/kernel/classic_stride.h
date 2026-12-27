#pragma once
#include <cstdint>
#include <cstddef>
#include <cmath>

namespace tekken_force::classic {

// Sample once per simulation tick. Expanded's forward walk has a
// stationary plant in the 20-tick loop. The transition into the running
// loop also briefly slows before the next foot takes the weight.
struct AdvanceStride
{
    struct Knot { unsigned frame; float speed; };
    template<std::size_t N>
    static float Speed(unsigned frame, const Knot (&points)[N])
    {
        for (std::size_t i = 1; i < N; ++i)
        {
            const auto a = points[i-1], b = points[i];
            if (frame <= b.frame)
                return a.speed + (b.speed-a.speed) * float(frame-a.frame) / float(b.frame-a.frame);
        }
        return points[N-1].speed;
    }

    float Step(uint64_t tick, bool sprint)
    {
        if (sprint != running || (tick != last && tick != last+1)) frame = 0;
        if (!frame || tick != last) ++frame;
        running = sprint;
        last = tick;
        if (sprint)
        {
            constexpr float launch[] = {20,59,80,96,116,118,123,118,100,70,49,35};
            if (frame <= 12) return launch[frame-1];
            constexpr Knot run[] = {{1,90},{2,94},{5,94},{6,96},{7,96},{8,100},{10,104},
                                    {11,104},{13,100},{16,100},{20,94}};
            return Speed(1+(frame-13)%20, run);
        }
        constexpr float start[] = {5,19,29,45,42,47,51,53,51,49,43,39,29,26,23,20,25,22,21,18};
        if (frame <= 20) return start[frame-1];
        constexpr float walk[] = {24,29,36,37,41,41,47,45,36,39,33,32,27,23,18,24,0,15,22,21};
        return walk[(frame-21)%20];
    }

    uint64_t last = 0;
    unsigned frame = 0;
    bool running = false;
};

// Accept the fast part of a native planted walk (up to 54 units) only
// on a consecutive frame with matching stick direction. Clip changes,
// cancelled inputs and animation resets keep the stricter offset filter.
inline bool WalkDelta(float length, float along, int intent, bool consecutive)
{
    return length <= 48 || (consecutive && length <= 56 && along * intent > 0);
}

// A short vertical press starts the evasive step on release, as in
// Expanded. One simulation tick may be sampled by several guest hooks.
// Consuming a direction in a command disarms it until the stick centres.
struct DepthTap
{
    static constexpr unsigned tapTicks = 9;

    int Sample(uint64_t tick, int depth, bool available)
    {
        if (!available)
        {
            held = depth;
            armed = false;
            step = 0;
            return 0;
        }
        if (depth != held)
        {
            if (!depth)
            {
                if (armed && tick - pressed <= tapTicks)
                {
                    step = held;
                    end = tick + 9;
                }
                armed = false;
            }
            else
            {
                armed = !held;
                step = 0;
                pressed = tick;
            }
            held = depth;
        }
        if (tick >= end) step = 0;
        return step;
    }

    // Down enters a crouch (59 to 40) after ten startup frames in
    // Backstreets. A release inside the tap window still evades.
    bool Crouch(uint64_t tick) const
    {
        return armed && held > 0 && tick - pressed > tapTicks;
    }

    int held = 0, step = 0;
    uint64_t pressed = 0, end = 0;
    bool armed = false;
};

// Expanded actions 283 / 285 travel most of the step in nine frames.
// Keep a slower continuous strafe if the player holds the second input.
struct LateralStride
{
    float Step(uint64_t tick, int depth, unsigned generation = 0)
    {
        if (depth != direction || (last != tick && last + 1 != tick)) frame = 0;
        if (!frame) target = generation;
        if (!frame || last != tick) ++frame;
        last = tick;
        direction = depth;
        // The two directions have different plants. In three separate
        // Up steps (283) the penultimate stride reached 123 units.
        if (target && frame <= 9)
        {
            constexpr float up[] = {28,51,82,82,94,96,87,123,95};
            constexpr float down[] = {38,50,65,84,74,81,88,90,89};
            return depth < 0 ? up[frame-1] : down[frame-1];
        }
        using Knot = AdvanceStride::Knot;
        constexpr Knot up[] = {{1,29},{3,82},{6,96},{8,100},{9,92},{11,24}};
        constexpr Knot down[] = {{1,38},{4,82},{6,80},{9,88},{11,24}};
        return depth < 0 ? AdvanceStride::Speed(frame,up) : AdvanceStride::Speed(frame,down);
    }

    // Keep the last accepted perpendicular if a switch or crossing
    // would redirect the gesture. Even at the steepest turn (0.291 rad)
    // the step must still move in the requested screen-depth direction.
    bool Track(unsigned generation, float along, float range) const
    {
        return frame && frame <= 9 && target && target == generation &&
               along > 50.f && along > .35f * range;
    }

    // In Expanded, travel starts on action frame two. The angle from
    // the live perpendicular grows by about 1.67 degrees per frame.
    // Ease back into a straight strafe on a held second tap.
    void Turn(float& x, float& z, float side) const
    {
        if (!frame || frame >= 18) return;
        const float arc = float(frame > 9 ? 18-frame : frame);
        const float turn = target ? .0291f * (arc+1.f) : .055f * arc;
        const float angle = turn * float(direction) * side;
        const float s = std::sin(angle), c = std::cos(angle);
        const float initial = x;
        x = c*x + s*z;
        z = c*z - s*initial;
    }

    // A held second tap keeps moving in screen depth. The initial
    // nine-tick arc plants on a moving target's perpendicular, which
    // can be nearly horizontal after a crossing. Unwind that basis
    // as well as the turn so long holds no longer drift along the stage.
    void Straighten(float& x, float& z, float rightX, float rightZ) const
    {
        if (!target || frame <= 9) return;
        const float blend = frame >= 18 ? 1.f : float(frame-9)/9.f;
        x += (-rightZ * direction - x) * blend;
        z += ( rightX * direction - z) * blend;
        const float length = std::hypot(x,z);
        if (length > 0.f) { x /= length; z /= length; }
    }

    uint64_t last = 0;
    int direction = 0;
    unsigned frame = 0, target = 0;
};

} // namespace tekken_force::classic
