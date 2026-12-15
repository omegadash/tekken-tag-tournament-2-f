#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace tekken_force {
enum class Phase { Fight, Advance, Clear, Lost };

// Native forward run transitions and loops. Move indices vary by fighter.
inline bool BossRun(std::string_view name)
{
    return name == "sRUN__00F" || name == "sRUN__01F" ||
           name == "sRUN__02F" || name == "sRUN__03F";
}

struct Stage
{
    // Slots in gauge order: CPU lead, CPU reserve (boss), player reserve, extra.
    static constexpr unsigned bossSlot = 1;
    static constexpr unsigned bossWave = 4;
    static constexpr std::array<unsigned, 5> totals{2, 3, 4, 4, 1};
    static constexpr float travel = 4500.f;
    unsigned wave = 0;
    unsigned remaining = 0; // Reinforcements that have not entered yet.
    unsigned active = 0;
    unsigned defeated = 0;
    unsigned score = 0;
    unsigned attacks = 0;
    int dropSlot = -1;
    Phase phase = Phase::Fight;
    float gate = 0;

    bool Boss() const { return wave == bossWave; }
    bool Finished() const { return phase == Phase::Lost || phase == Phase::Clear; }
    bool Active(unsigned i) const { return (active & (1u << i)) != 0; }

    void Begin()
    {
        phase = Phase::Fight;
        attacks = 0;
        dropSlot = -1;
        active = Boss() ? 0b0010u : wave == 0 ? 0b1001u : 0b1101u;
        remaining = totals[wave] > 3 ? totals[wave] - 3 : 0;
    }

    // Return slots to spawn. A KO counts only once its removal finishes.
    unsigned Tick(float along, unsigned removed, bool playerKO)
    {
        if (Finished()) return 0;
        if (playerKO)
        {
            phase = Phase::Lost;
            return 0;
        }
        if (phase == Phase::Advance)
        {
            if (along < gate) return 0;
            ++wave;
            Begin();
            return active;
        }
        unsigned spawn = 0;
        for (unsigned i = 0; i < 4; ++i)
        {
            const unsigned bit = 1u << i;
            if (!(removed & active & bit)) continue;
            ++defeated;
            score += Boss() ? 1000 : 100 * (wave + 1);
            if (!Boss() && defeated % 3 == 0) dropSlot = int(i);
            if (remaining)
            {
                --remaining;
                spawn |= bit;
            }
            else active &= ~bit;
        }
        if (!active)
        {
            phase = Boss() ? Phase::Clear : Phase::Advance;
            gate = along + travel;
        }
        return spawn;
    }
};
}
