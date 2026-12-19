#pragma once
#include "tekken_force_stage.h"
#include <algorithm>
#include <mutex>
#include <cmath>
#include <string>

namespace tekken_force {
// Follow the corrected body origin in world space. The view can move
// independently. Repeated publications must never advance the filter.
struct LockMarker
{
    uint64_t tick = ~uint64_t(0);
    unsigned generation = 0;
    float x = 0, y = 0, z = 0;
    void Track(uint64_t now, unsigned id, float px, float py, float pz)
    {
        if (generation == id && tick == now) return;
        if (id != generation || now != tick+1)
        {
            x = px; y = py; z = pz;
        }
        else
        {
            // Reject sub-pixel stance noise. Bound lag during fast entries.
            const auto follow = [](float old, float next, float band, float lag) {
                const float delta = next-old;
                if (std::abs(delta) <= band) return old;
                return next - std::clamp(delta*.55f,-lag,lag);
            };
            x = follow(x,px,8,32);
            z = follow(z,pz,8,32);
            y = follow(y,py,20,85);
        }
        tick = now; generation = id;
    }
};

// A copy of the visible fields only. The presenter never accesses guest memory.
struct StageHud
{
    unsigned wave = 0, defeated = 0, score = 0, progress = 0;
    Phase phase = Phase::Fight;
    std::string boss;
    int arena = Stage::tulip;
    bool loading = false;
    int difficultyChoice = -1, pauseChoice = -1;
    Difficulty difficulty = Difficulty::Normal;
    bool pickup = false;
    float pickupX = 0, pickupY = 0;
    bool marked = false;
    float markerX = 0, markerY = 0;
    float selectedGauge = -1;

    // Movement only changes the destination rectangle or the progress crop.
    bool SameArtwork(const StageHud& other) const
    {
        return wave == other.wave && defeated == other.defeated && score == other.score &&
               phase == other.phase && boss == other.boss && arena == other.arena && loading == other.loading &&
               difficultyChoice == other.difficultyChoice && pauseChoice == other.pauseChoice &&
               difficulty == other.difficulty;
    }

    static StageHud Loading(const Run& run)
    {
        StageHud hud;
        hud.loading = true;
        hud.arena = run.arena;
        hud.score = run.entryScore;
        return hud;
    }

    static StageHud From(const Stage& stage, float along, const char* name)
    {
        const float fraction = stage.phase == Phase::Advance
            ? std::clamp(1.f - (stage.gate - along) / Stage::travel, 0.f, 1.f) : 0.f;
        return {stage.wave + 1, stage.defeated, stage.score, unsigned(fraction * 100), stage.phase, name, stage.arena};
    }
};

inline std::mutex hudLock;
inline StageHud currentHud;
}
