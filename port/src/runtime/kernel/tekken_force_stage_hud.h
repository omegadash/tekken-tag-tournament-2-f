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
    bool clockFull = false, unlocked = false;
    unsigned warningTicks = 0;
    float WarningWidth() const { return 160.f * std::min(warningTicks,600u)/600.f; }
    // These counters move cached strips. Only the actual amount awarded
    // changes the text, so presentation cannot advance the simulation.
    unsigned rewardTicks = 0, resultTicks = 0;
    float RewardFraction() const { return std::min(rewardTicks,45u)/45.f; }
    float AwardFraction(unsigned column) const
    {
        constexpr unsigned edges[] = {0,30,60,120};
        if (column >= 3 || resultTicks <= edges[column]) return 0;
        const unsigned length = edges[column+1]-edges[column];
        return float(std::min(length,resultTicks-edges[column]))/length;
    }
    static unsigned ResultStep(unsigned ticks)
    {
        return ticks >= 120 ? 3 : ticks >= 60 ? 2 : ticks >= 30 ? 1 : 0;
    }
    unsigned keys = 0, lifeBonus = 0, timeBonus = 0, resultStep = 0;
    bool saveFailed = false, next = false;
    bool loading = false;
    int difficultyChoice = -1, pauseChoice = -1;
    Difficulty difficulty = Difficulty::Normal;
    struct Marker { bool live = false; float x = 0, y = 0; };
    std::array<Marker,2> pickups{};
    Marker chicken{};
    std::array<Marker,2> feet{};
    // World movement affects presentation only. Neither scrolling nor
    // fighter projections should invalidate the artwork cache.
    struct Scenery
    {
        float left = 0, right = 0, seconds = 0, scroll = 0;

        void Begin(uint64_t tick, float position)
        {
            left = right = .19f;
            seconds = float(tick) / 60.f;
            scroll = position;
        }
        void Protect(float x, bool extended)
        {
            // Reserve a full-height corridor, wider on a strike or fall.
            // This also protects an actor entering across either edge.
            if (!std::isfinite(x)) { left = right = 0; return; }
            const float pad = extended ? .27f : .18f;
            left = std::clamp(x-pad,0.f,left);
            right = std::clamp(1.f-x-pad,0.f,right);
        }
    } scenery;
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
               seconds == other.seconds && timeGain == other.timeGain && clockFull == other.clockFull &&
               timedOut == other.timedOut && unlocked == other.unlocked &&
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
        hud.rewardTicks = std::min(stage.timeFlash,45u);
        hud.timeGain = hud.rewardTicks ? stage.timeGain : 0;
        // The rank award can be clipped by the 99-second limit.
        hud.clockFull = hud.timeGain && stage.frames + (45-hud.rewardTicks) >= Stage::maxFrames;
        hud.keys = keys;
        hud.saveFailed = saveFailed;
        hud.next = stage.CanContinue();
        hud.lifeBonus = stage.bonusLife;
        // Report the difference between the two displayed clocks. A
        // 43-second nominal award may add only ten seconds near the cap.
        hud.timeBonus = hud.seconds - (stage.frames - std::min(stage.creditedFrames,stage.frames) + 59)/60;
        if (!stage.Finished() && !hud.timeGain && stage.frames <= 600)
            hud.warningTicks = stage.frames;
        // Rebuild the result panel only as each award becomes visible.
        hud.resultTicks = stage.resultTicks;
        hud.resultStep = ResultStep(stage.resultTicks);
        return hud;
    }
};

inline std::mutex hudLock;
inline StageHud currentHud;
}
