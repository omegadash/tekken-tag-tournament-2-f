#pragma once
#include <cstdint>

namespace tekken_force {
enum class Difficulty : unsigned { Easy, Normal, Hard, VeryHard };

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
