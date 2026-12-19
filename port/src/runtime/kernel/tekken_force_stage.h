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

// These automatic run branches bypass Force attack ownership. Boss
// move numbers differ across rosters (e.g. Asuka 272, Miguel 279).
inline bool AutomaticRunAttack(std::string_view name)
{
    return name == "Co_runspA00" || name == "Co_runsp_01" ||
           name == "Co_runchop" || name == "Co_runrk00";
}

// The floor posture can end before the player can move. A buffered
// standing attack can also skip neutral entirely. Button presses alone
// do not establish that the guest actually started an attack.
struct WakeProtection
{
    bool waiting = false;

    void Sample(unsigned posture, bool canWalk, unsigned attackShapes)
    {
        if (posture == 12 || posture == 14 || posture == 20)
            waiting = true;
        else if (canWalk || (posture == 1 && attackShapes > 0 && attackShapes <= 4))
            waiting = false;
    }
};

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

// The fifth actor can stall in its last hit reaction. Request the native
// fall only once, then retire a stuck pose without restarting it each tick.
struct ExtraDefeat
{
    unsigned move = 0, frame = 0, held = 0;
    bool requested = false;
    enum Action { Continue, Fall, Remove };

    Action Tick(unsigned current, unsigned position, bool down, bool idle)
    {
        held = current == move && position == frame ? held + 1 : 0;
        move = current;
        frame = position;
        if (!requested && !down && (idle || held >= 3))
        {
            requested = true;
            held = 0;
            return Fall;
        }
        return held >= (requested ? 3u : 6u) ? Remove : Continue;
    }
};

struct Stage
{
    static constexpr int tulip = 46, secondArena = 15;
    int arena = tulip;
    // Slots in gauge order: CPU lead, CPU reserve (boss), player reserve, extra.
    static constexpr unsigned bossSlot = 1;
    static constexpr unsigned bossWave = 4;
    // Slot masks separate timed entries from replacements earned by a KO.
    struct WavePlan
    {
        unsigned opening, delayed, delayTicks, replacements;
    };
    static constexpr WavePlan tulipPair{0b0001, 0b1000, 72, 0};
    static constexpr std::array<WavePlan,5> waves{{
        {0b1001, 0, 0, 0}, {0b1100, 0b0001, 90, 0}, {0b1101, 0, 0, 1},
        {0b1101, 0, 0, 1}, {0b0010, 0, 0, 0}
    }};
    struct Entry { float side, depth, extraDistance; };
    static constexpr std::array<Entry,4> entries{{
        {-1, 0, 0}, {1, 0, 0}, {1, 800, 1400}, {1, -650, 0}
    }};
    WavePlan Plan() const { return arena == tulip && wave == 0 ? tulipPair : waves[wave]; }
    static constexpr unsigned replacementDelay = 42;
    Entry EntryFor(unsigned i) const
    {
        // Rear is behind rightward GO travel, independent of aim or facing.
        static constexpr std::array<Entry,4> flanks{{
            {-1, -800, 0}, {1, 0, 0}, {1, 0, 1700}, {1, 800, 0}
        }};
        static constexpr std::array<Entry,4> rearPair{{
            {-1, 700, 0}, {1, 0, 0}, {-1, -700, 1400}, {1, 0, 0}
        }};
        Entry e = wave == 2 ? flanks[i] : wave == 3 ? rearPair[i] : entries[i];
        if (replacement & (1u << i))
            e = {-e.side, e.depth == 0 ? -800.f : -e.depth, 1100};
        return e;
    }
    static constexpr float travel = 4500.f;
    unsigned wave = 0;
    unsigned remaining = 0; // KO replacements only.
    unsigned pending = 0, entryTicks = 0;
    unsigned replacement = 0, replacementTicks = 0;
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
        const auto plan = Plan();
        active = plan.opening;
        pending = plan.delayed;
        entryTicks = plan.delayTicks;
        remaining = plan.replacements;
        replacement = replacementTicks = 0;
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
        // Start counting on the tick after removal. Keep the slot hidden
        // until all old KO flags have been processed on its return tick.
        unsigned spawn = replacementTicks && --replacementTicks == 0 ? replacement : 0;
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
                replacement = bit;
                replacementTicks = replacementDelay;
            }
            active &= ~bit;
        }
        // Publish after removals so an inactive model's stale KO cannot
        // count on the same tick it enters. A fast KO must not skip the pair.
        if (pending && (!entryTicks || --entryTicks == 0))
        {
            spawn |= pending;
            pending = 0;
        }
        active |= spawn;
        if (!active && !pending && !replacementTicks)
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
