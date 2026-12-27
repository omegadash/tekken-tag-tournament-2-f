#pragma once
#include "tekken_force_difficulty.h"
#include "classic_scripts.h"
#include "classic_camera.h"
#include <algorithm>
#include <array>
#include <cmath>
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


// Coordinates are local to the player's first floor position. The event cursor,
// scroll and gate count belong to the simulation, never to a render pass.
struct Stage
{
    // Heavenly Garden's foreground hides the whole Underground duel
    // from the Force camera. Use the open lower level for that fight.
    // Chapter, spawn, opponent and reward still use the fifth route.
    static constexpr int arenas[] = {11, 5, 17, 15, 17};
    static constexpr int firstArena = arenas[0];
    static constexpr unsigned bossSlot = 1;
    static constexpr unsigned maxFrames = 99*60, fullLife = 130u << 16;
    static constexpr float length = 30720;
    // The underground duel starts centred on the two fighters. The other
    // four courses begin at the player's X before any introductory pan.
    static constexpr float StartX(int chapter) { return chapter == 4 ? -1000.f : 0.f; }
    int chapter = 0, arena = firstArena;
    Phase phase = Phase::Advance;
    unsigned score = 0, defeated = 0, attacks = 0, wave = 0;
    unsigned frames = 3600, bossFrames = 0, resultTicks = 0, bonusTime = 0, bonusLife = 0;
    unsigned creditedFrames = 0; // Presentation only. The nominal award can exceed the clock cap.
    unsigned active = 0, spawned = 0;
    int cursor = 0, mode = 0, wait = 0, sequence = -1, until = 0;
    float origin = 0, scroll = 0, bossOrigin = 0, gate = 0;
    classic::CameraTrack camera;
    bool extra = false, timedOut = false;
    struct Entry { float along, depth; int rank, model; uint32_t life; bool credited = false; };
    std::array<Entry,4> actors{};
    struct Food { float x, z; bool live; };
    std::array<Food,2> food{};
    unsigned eating = 0, timeFlash = 0, timeGain = 0;
    float eatX = 0, eatZ = 0;

    bool Boss() const { return mode == 2; }
    bool Active(unsigned i) const { return (active & (1u << i)) != 0; }
    bool Finished() const { return phase == Phase::Lost || phase == Phase::Clear; }
    bool CanContinue() const { return phase == Phase::Clear && resultTicks >= 120 &&
                                     (chapter < 3 || (chapter == 3 && extra)); }
    void Points(unsigned points) { score = std::min(99999990u, score + points); }
    void SetMode(int next)
    {
        mode = next;
        if (Boss()) bossOrigin = scroll;
    }
    // Expanded's 16:9 walls add 915 units at either side. Z points away
    // from the viewer. Keep these limits in the script's coordinate space.
    void Constrain(float& x, float& z, bool enemy = false) const
    {
        // 800B2AB4 sets signed slopes in thousandths. SLUS 80043288
        // selects the slanted foreground on stage 18 only.
        const bool banked = camera.Fortress(chapter);
        const float wall = float(camera.WallCenter(chapter,int(scroll)));
        const float nearZ = banked ? float(-2285 - 259 * int(x - wall) / 1000) : -2200.f;
        z = std::clamp(z,std::clamp(nearZ,-2300.f,2300.f),2300.f);
        // The CPU uses the wider, depth-independent 80043314 limit.
        if (enemy)
        {
            x = std::clamp(x,wall-4200.f,wall+4200.f);
            return;
        }
        const float left = float(banked ? -2445 - 375 * int(z) / 1000 : -2553 - 323 * int(z) / 1000);
        const float right = float(banked ? 2175 + 333 * int(z) / 1000 : 1971 + 329 * int(z) / 1000);
        x = std::clamp(x,wall+left-915.f,wall+right+915.f);
    }
    void Camera(float x, float z)
    {
        // The final gate is a crossing, like every other scripted position.
        // Preserve the excess travel when the boss window opens.
        scroll += float(camera.Advance(chapter, mode, int(x) - int(scroll), int(z)));
        if (Boss()) scroll = std::clamp(scroll, bossOrigin-5000, bossOrigin+5000);
    }
    void Spawn(unsigned i, float dx, float z, int rank, int model)
    {
        actors[i] = {origin+scroll+dx, -z, rank, model, uint32_t(classic::hp[chapter][rank])<<16};
        spawned |= 1u<<i;
        active |= 1u<<i;
    }
    bool Mob(float dx, float z, int rank, int model)
    {
        // The native CPU lead and the alternate Combot have independent
        // palettes. The CPU reserve stays hidden until its scripted duel.
        for (unsigned i : {0u,3u}) if (!Active(i))
        {
            Spawn(i, dx, z, rank%5, model);
            return true;
        }
        return false;
    }
    void Events()
    {
        if (chapter == 4)
        {
            // The Doctor moves during his entrance. Start at the release
            // pose measured at the first playable Expanded tick.
            if (!Boss()) { SetMode(2); Spawn(bossSlot, 1617, 36, 4, 0); }
        }
        else if (!Boss())
        {
            using namespace classic;
            if (wait < 0 && !active) wait = 0;
            while (!wait && cursor < counts[chapter])
            {
                const auto& e = scripts[chapter][cursor];
                if (e.x > scroll) break;
                ++cursor;
                switch (e.type)
                {
                case 0: SetMode(e.arg); break;
                case 1: Mob(float(e.dx),float(e.z),e.variant,e.arg); break;
                case 2: sequence = e.arg; until = e.variant; break;
                case 3: wait = e.arg; break;
                case 4:
                    for (auto& f : food) if (!f.live)
                    {
                        f = {scroll+e.dx,float(e.z),true};
                        break;
                    }
                    break;
                case 6: Spawn(bossSlot,4096,0,4,0); break;
                }
                if (e.type == 3 || e.type == 6 || e.type == 7) break;
            }
            if (sequence >= 0)
            {
                if (scroll >= until || Boss() || sequence >= int(std::size(spawns)) || spawns[sequence].model == 99)
                    sequence = -1;
                else if (Mob(5000,0,spawns[sequence].rank,spawns[sequence].model)) ++sequence;
            }
            gate = origin + (cursor < counts[chapter] ? float(scripts[chapter][cursor].x) : length);
        }
        if (spawned) { ++wave; attacks = 0; }
        phase = active || wait || mode ? Phase::Fight : Phase::Advance;
    }
    uint32_t Collect(float x, float z, uint32_t life, bool available)
    {
        for (auto& f : food)
        {
            if (f.x < scroll-5000) f.live = false;
            if (!available || !f.live || !life || Finished() ||
                std::abs(x-f.x)>500 || std::abs(z-f.z)>500) continue;
            f.live = false;
            eating = 60;
            eatX = f.x;
            eatZ = f.z;
            life = std::min(fullLife, life+(50u<<16));
        }
        return life;
    }
    void Results()
    {
        if (resultTicks >= 120) return;
        ++resultTicks;
        if (resultTicks == 30) Points(classic::stageBonus[chapter]);
        if (resultTicks == 60) Points(bonusLife);
        if (resultTicks == 120)
        {
            const unsigned target = classic::stageSeconds[chapter]*60;
            bonusTime = target > bossFrames ? target-bossFrames : 0;
            const unsigned before = frames;
            frames = std::min(maxFrames, frames+bonusTime);
            creditedFrames = frames-before;
        }
    }
    void Tick(float x, float z, uint32_t life, unsigned removed, const std::array<uint32_t,4>& hp)
    {
        spawned = 0;
        if (phase == Phase::Clear) { Results(); return; }
        if (Finished()) return;
        if (!life) { phase = Phase::Lost; return; }
        if (eating) --eating;
        if (timeFlash) --timeFlash;
        if (!Boss() || actors[bossSlot].life)
        {
            if (frames) --frames;
            if (Boss()) ++bossFrames;
        }
        for (unsigned i=0;i<4;++i) if (Active(i))
        {
            auto& a = actors[i];
            // The contact hook pays raw power before HP clamps. Only use HP
            // loss for native actions without contact or timed damage credit.
            if (hp[i] < a.life)
            {
                if (!a.credited) Points(10*((a.life>>16)-(hp[i]>>16)));
                a.life = hp[i];
                if (!a.life)
                {
                    ++defeated;
                    if (!Boss())
                    {
                        timeGain = classic::koSeconds[a.rank];
                        timeFlash = 45;
                        frames = std::min(maxFrames, (frames/60+timeGain)*60+59);
                    }
                }
            }
            a.credited = false;
            if ((removed & (1u<<i)) && !a.life)
            {
                active &= ~(1u<<i);
                if (wait > 0) --wait;
            }
        }
        if (!frames && (!Boss() || actors[bossSlot].life))
        {
            timedOut = true;
            phase = Phase::Lost;
            return;
        }
        if (Boss() && !active)
        {
            bonusLife = (life>>16)*100;
            phase = Phase::Clear;
            return;
        }
        Camera(x,z);
        Events();
    }
};

// Progress values 0..3 count keys. Four means the Underground duel was won.
// Snapshot at entry so retrying the last stage cannot award duplicate keys.
struct Run
{
    int chapter = 0, arena = Stage::firstArena;
    unsigned entryScore = 0, entryFrames = 3600, progress = 0, initialProgress = 0;
    Difficulty difficulty = Difficulty::Normal;
    bool awarded = false, saveFailed = false;
    void Restart()
    {
        chapter = 0;
        arena = Stage::firstArena;
        entryScore = 0;
        entryFrames = 3600;
        initialProgress = progress;
        awarded = false;
    }
    bool Reward(const Stage& stage)
    {
        if (stage.chapter != chapter || awarded || stage.phase != Phase::Clear) return false;
        if ((chapter == 3 && initialProgress < 3) || (chapter == 4 && initialProgress == 3))
        {
            progress = initialProgress+1;
            awarded = true;
            return true;
        }
        return false;
    }
    bool Advance(const Stage& stage, uint32_t life)
    {
        if (chapter != stage.chapter || !stage.CanContinue() || !life) return false;
        arena = Stage::arenas[++chapter];
        entryScore = stage.score;
        entryFrames = chapter == 4 ? 3600u : stage.frames;
        return true;
    }
    void Enter(Stage& stage, float origin) const
    {
        stage = {};
        stage.origin = origin - Stage::StartX(chapter);
        // Fortress pans during the entrance, then locks at the first wave.
        // Applying the offset after Events would strand both initial spawns.
        stage.scroll = chapter == 3 ? 680.f : 0.f;
        stage.camera.pitchGoal = classic::CameraTrack::initialPitch - 728;
        stage.chapter = chapter;
        stage.arena = arena;
        stage.score = entryScore;
        stage.frames = entryFrames;
        stage.extra = initialProgress == 3;
        stage.Events();
    }
};
}
