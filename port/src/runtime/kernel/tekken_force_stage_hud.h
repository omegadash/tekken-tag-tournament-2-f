#pragma once
#include "tekken_force_stage.h"
#include <algorithm>
#include <mutex>
#include <string>

namespace tekken_force {
// A copy of the visible fields only. The presenter never accesses guest memory.
struct StageHud
{
    unsigned wave = 0, defeated = 0, score = 0, progress = 0;
    Phase phase = Phase::Fight;
    std::string boss;
    int arena = Stage::tulip;
    bool loading = false;
    bool pickup = false;
    float pickupX = 0, pickupY = 0;

    // Movement only changes the destination rectangle or the progress crop.
    bool SameArtwork(const StageHud& other) const
    {
        return wave == other.wave && defeated == other.defeated && score == other.score &&
               phase == other.phase && boss == other.boss && arena == other.arena && loading == other.loading;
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
