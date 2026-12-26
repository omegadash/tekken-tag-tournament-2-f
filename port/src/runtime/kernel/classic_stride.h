#pragma once
#include <cstdint>
#include <cstddef>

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

} // namespace tekken_force::classic
