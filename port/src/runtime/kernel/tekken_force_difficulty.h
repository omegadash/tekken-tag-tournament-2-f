#pragma once
#include <array>
#include <cstdint>

namespace tekken_force {
enum class Difficulty : unsigned { Easy, Normal, Hard, VeryHard };

struct EnemyTiming
{
    float approach;
    unsigned opening, pause, windup, recovery;
};

// Pressure increases with scroll progress, up to tier 4 for the boss. Keep the same
// progression within each setting and never change reach or damage.
constexpr EnemyTiming Timing(Difficulty level, unsigned wave)
{
    constexpr std::array<EnemyTiming,4> base{{
        {11.f, 72, 36, 24, 72},
        {14.f, 45, 24, 18, 54},
        {16.f, 36, 20, 16, 48},
        {18.f, 27, 16, 14, 42}
    }};
    auto t = base[unsigned(level)];
    if (wave > 4) wave = 4;
    t.pause -= 3 * wave;
    t.windup -= wave;
    t.recovery -= 5 * wave;
    return t;
}

struct DifficultyMenu
{
    Difficulty selected = Difficulty::Normal;
    bool armed = false;

    // Require neutral before the first action and between actions. The
    // character confirmation (including a held A) must never accept this menu.
    bool Sample(uint16_t buttons)
    {
        const bool prev = buttons & 0x0005; // up or left
        const bool next = buttons & 0x000a; // down or right
        const bool confirm = buttons & 0x1000;
        if (!prev && !next && !confirm) { armed = true; return false; }
        if (!armed) return false;
        armed = false;
        if (confirm) return !prev && !next;
        if (prev != next)
            selected = Difficulty((unsigned(selected) + (prev ? 3 : 1)) % 4);
        return false;
    }
};
}
