#pragma once
#include <cstdint>
#include <cstddef>
#include <cmath>

namespace tekken_force::classic {

// Distances are a piecewise linear fit to Expanded's opening walk,
// second forward tap and running loop. Sample once per simulation step.
// Unlike a fixed speed this leaves a short plant at each change of foot.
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
        if (!frame || tick != last + 1 || sprint != running) frame = 0;
        running = sprint;
        last = tick;
        ++frame;
        if (sprint)
        {
            constexpr Knot launch[] = {{1,20},{3,82},{6,120},{8,118},{12,33}};
            if (frame <= 12) return Speed(frame, launch);
            constexpr Knot run[] = {{1,93},{8,98},{12,103},{17,98},{20,94}};
            return Speed(1+(frame-13)%20, run);
        }
        constexpr Knot start[] = {{1,5},{4,44},{8,53},{12,38},{15,22},{20,20}};
        if (frame <= 20) return Speed(frame, start);
        constexpr Knot walk[] = {{1,25},{7,47},{11,34},{17,12},{20,21}};
        return Speed(1+(frame-21)%20, walk);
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
                if (armed && tick - pressed <= 9)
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

    int held = 0, step = 0;
    uint64_t pressed = 0, end = 0;
    bool armed = false;
};

// Expanded actions 283 / 285 travel most of the step in nine frames.
// Keep a slower continuous strafe if the player holds the second input.
struct LateralStride
{
    float Step(uint64_t tick, int depth)
    {
        if (depth != direction || last + 1 != tick) frame = 0;
        last = tick;
        direction = depth;
        using Knot = AdvanceStride::Knot;
        constexpr Knot up[] = {{1,29},{3,82},{6,96},{8,100},{9,92},{11,24}};
        constexpr Knot down[] = {{1,38},{4,82},{6,80},{9,88},{11,24}};
        ++frame;
        return depth < 0 ? AdvanceStride::Speed(frame,up) : AdvanceStride::Speed(frame,down);
    }

    // Both steps bend toward the initial target by about three degrees
    // per tick. Keep the original side even when the opponent crosses.
    // Ease out of the turn if the second tap is held for a long strafe.
    void Turn(float& x, float& z, float side) const
    {
        if (!frame || frame >= 18) return;
        const float angle = 0.055f * float(frame > 9 ? 18-frame : frame) *
                            float(direction) * side;
        const float s = std::sin(angle), c = std::cos(angle);
        const float initial = x;
        x = c*x + s*z;
        z = c*z - s*initial;
    }

    uint64_t last = 0;
    int direction = 0;
    unsigned frame = 0;
};

} // namespace tekken_force::classic
