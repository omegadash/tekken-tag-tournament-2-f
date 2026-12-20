#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string_view>

namespace tekken_force
{
// Experimental only. No setting, empty strings and unknown values retain
// the stock fallback. Zero explicitly requests strict contact.
inline int SecondaryAllowance(std::string_view value)
{
    return value == "strict" ? 0 : value == "10mm" ? 10 : -1;
}

struct ProjectedPoint
{
    float across, height;
};

// Clip the original attack segment to the hurt cylinder's vertical span.
// Ignore depth only. A positive result is daylight along the camera right axis.
inline float ProjectedGap(ProjectedPoint a, ProjectedPoint b, ProjectedPoint center,
                          float halfHeight, float radius)
{
    constexpr float miss = std::numeric_limits<float>::infinity();
    if (!(halfHeight > 0 && radius > 0)) return miss;
    if (a.height > b.height) std::swap(a, b);
    const float low = center.height - halfHeight, high = center.height + halfHeight;
    if (a.height > high || b.height < low) return miss;
    float left = a.across, right = b.across;
    if (b.height > a.height)
    {
        const float dy = b.height - a.height, dx = b.across - a.across;
        if (a.height < low) left += dx * ((low - a.height) / dy);
        if (b.height > high) right -= dx * ((b.height - high) / dy);
    }
    if (left > right) std::swap(left, right);
    return std::max({0.0f, left - center.across, center.across - right}) - radius;
}

// Keep the identity of a lost target for consecutive queries in this move
// only. Never restore the HUD lock or carry it into a fresh unlocked attack.
struct SecondaryTarget
{
    unsigned target = 0, move = 0, frame = 0, life = 0;
    std::uint64_t tick = 0;

    unsigned Observe(unsigned selected, unsigned currentMove, unsigned currentFrame,
                     unsigned currentLife, std::uint64_t now)
    {
        if (!selected && target && currentMove && move == currentMove && life == currentLife &&
            now - tick <= 1 && currentFrame >= frame && currentFrame - frame <= 1)
            selected = target;
        *this = {selected, currentMove, currentFrame, currentLife, now};
        return selected;
    }
};
}
