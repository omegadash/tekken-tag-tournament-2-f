#pragma once
#include "tekken_force_difficulty.h"
#include <array>
#include <cstdint>
#include <string_view>

namespace tekken_force {
enum class Phase { Fight, Advance, Clear, Lost };

// Native forward run transitions and loops. Move indices vary by fighter.
inline bool ForwardRun(std::string_view name)
{
    return name == "sRUN__00F" || name == "sRUN__01F" ||
           name == "sRUN__02F" || name == "sRUN__03F";
}

// Keep reset chords separate from the fresh continue press.
inline bool FreshContinue(bool& armed, uint16_t buttons)
{
    const bool pressed = armed && (buttons & 0x1000u) && !(buttons & 0x0030u);
    armed = !(buttons & 0x1030u);
    return pressed;
}

inline uint32_t PickupLife(uint32_t life, uint32_t full, float distance)
{
    if (!life || life >= full || !(distance <= 550.f)) return life;
    constexpr uint32_t bonus = 30u << 16;
    return full-life <= bonus ? full : life+bonus;
}

struct Stage
{
    static constexpr int tulip = 46, secondArena = 15;
    int arena = tulip;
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
    bool CanContinue() const { return arena == tulip && phase == Phase::Clear; }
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

// Only the stage-entry checkpoint survives Practice's position resets.
// The native roster (including its boss draw) stays loaded on a retry.
struct Run
{
    int arena = Stage::tulip;
    unsigned entryScore = 0;
    uint32_t carriedLife = 0;
    Difficulty difficulty = Difficulty::Normal;

    void Restart()
    {
        arena = Stage::tulip;
        entryScore = carriedLife = 0;
    }

    bool Advance(const Stage& stage, uint32_t life)
    {
        if (arena != Stage::tulip || !stage.CanContinue() || !life) return false;
        arena = Stage::secondArena;
        entryScore = stage.score;
        carriedLife = life;
        return true;
    }

    // Native life is 16.16 fixed point. Consume the bonus once, on spawn.
    uint32_t Enter(Stage& stage, uint32_t full)
    {
        stage = {};
        stage.arena = arena;
        stage.score = entryScore;
        stage.Begin();
        const uint32_t life = carriedLife;
        carriedLife = 0;
        constexpr uint32_t bonus = 30u << 16;
        return life && life < full && full - life > bonus ? life + bonus : full;
    }
};
}
