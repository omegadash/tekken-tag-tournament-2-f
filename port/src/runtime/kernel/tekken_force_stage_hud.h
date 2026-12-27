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
    int chapter = 0, arena = Stage::firstArena;
    bool bossFight = false, movingFight = false, timedOut = false;
    unsigned seconds = 0, timeGain = 0;
    unsigned keys = 0, lifeBonus = 0, timeBonus = 0, resultStep = 0;
    bool saveFailed = false, next = false;
    bool loading = false;
    int difficultyChoice = -1, pauseChoice = -1;
    Difficulty difficulty = Difficulty::Normal;
    struct Marker { bool live = false; float x = 0, y = 0; };
    std::array<Marker,2> pickups{};
    Marker chicken{};
    std::array<Marker,2> feet{};
    // Only the GO arrows move. Pause and cover do not run this clock.
    unsigned advanceTick = 0;
    float ArrowShift() const
    {
        const int beat = int(advanceTick % 40);
        return float(20 - std::abs(beat-20)) * .5f;
    }
    bool marked = false;
    float markerX = 0, markerY = 0;
    float selectedGauge = -1;
    // Indices into the four cached rank badges. Match the native gauge
    // order even when the lead slot is vacant or has just been reused.
    std::array<int,2> ranks{-1,-1};

    // Movement only changes the destination rectangle or the progress crop.
    bool SameArtwork(const StageHud& other) const
    {
        return defeated == other.defeated && score == other.score &&
               chapter == other.chapter && bossFight == other.bossFight && movingFight == other.movingFight &&
               seconds == other.seconds && timeGain == other.timeGain && timedOut == other.timedOut &&
               keys == other.keys && saveFailed == other.saveFailed && next == other.next &&
               resultStep == other.resultStep && lifeBonus == other.lifeBonus && timeBonus == other.timeBonus &&
               phase == other.phase && boss == other.boss && arena == other.arena && loading == other.loading &&
               difficultyChoice == other.difficultyChoice && pauseChoice == other.pauseChoice &&
               difficulty == other.difficulty;
    }

    static StageHud Loading(const Run& run)
    {
        StageHud hud;
        hud.loading = true;
        hud.chapter = run.chapter;
        hud.arena = run.arena;
        hud.score = run.entryScore;
        hud.keys = run.progress;
        hud.saveFailed = run.saveFailed;
        return hud;
    }

    static StageHud From(const Stage& stage, float /*along*/, const char* name,
                         unsigned keys = 0, bool saveFailed = false)
    {
        StageHud hud;
        hud.chapter = stage.chapter;
        hud.arena = stage.arena;
        hud.phase = stage.phase;
        hud.wave = stage.wave + 1;
        hud.defeated = stage.defeated;
        hud.score = stage.score;
        hud.progress = unsigned(std::clamp(stage.scroll / Stage::length, 0.f, 1.f) * 100);
        hud.bossFight = stage.Boss();
        if (stage.phase == Phase::Fight && !hud.bossFight)
        {
            for (unsigned i : {0u,3u})
                if (stage.Active(i) && stage.actors[i].life && unsigned(stage.actors[i].rank) < 4)
                    hud.ranks[i == 3] = stage.actors[i].rank;
        }
        hud.boss = name;
        hud.movingFight = !stage.mode && stage.phase == Phase::Fight;
        hud.timedOut = stage.timedOut;
        hud.seconds = (stage.frames + 59) / 60;
        hud.timeGain = stage.timeFlash ? stage.timeGain : 0;
        hud.keys = keys;
        hud.saveFailed = saveFailed;
        hud.next = stage.CanContinue();
        hud.lifeBonus = stage.bonusLife;
        hud.timeBonus = (stage.bonusTime + 59) / 60;
        // Rebuild the result panel only as each award becomes visible.
        hud.resultStep = stage.resultTicks >= 120 ? 3 : stage.resultTicks >= 60 ? 2 :
                         stage.resultTicks >= 30 ? 1 : 0;
        return hud;
    }
};

inline std::mutex hudLock;
inline StageHud currentHud;
}
